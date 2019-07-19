#include <stdexcept>
#include <iostream>

#include "descriptor_set.hpp"
#include "descriptor_set_layout.hpp"
#include "device.hpp"
#include "buffer.hpp"
#include "image.hpp"

namespace ngal_impl {
namespace vulkan {

DescriptorSet::DescriptorSet(
	Device* device,
	const CreateInfo& info
) :
	p_device(device),
	m_vk_device(device->vk_object()),
	m_layout(info.layout),
	m_count(info.count)
{
	create_descriptor_pool(info);
	create_descriptor_set(info);
}

DescriptorSet::~DescriptorSet()
{
	vkDestroyDescriptorPool(m_vk_device, m_descriptor_pool, nullptr);
}

void DescriptorSet::create_descriptor_pool(const CreateInfo& info)
{
	uint32_t bindings_count = m_layout->descriptors_count();

	std::vector<VkDescriptorPoolSize> pool_sizes(bindings_count);

	for (size_t i = 0; i < bindings_count; ++i) {
		pool_sizes[i].type = static_cast<VkDescriptorType>(m_layout->descriptor(i).type);
		pool_sizes[i].descriptorCount = info.count;
	}

	VkDescriptorPoolCreateInfo pool_info = {};
	pool_info.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO;
	pool_info.poolSizeCount = pool_sizes.size();
	pool_info.pPoolSizes = pool_sizes.data();
	pool_info.maxSets = info.count;

	int res = vkCreateDescriptorPool(
		m_vk_device, &pool_info,
		nullptr, &m_descriptor_pool
	);

	if (res != VK_SUCCESS) {
		throw std::runtime_error("Failed to create descriptor pool!");
	}
}

void DescriptorSet::create_descriptor_set(
	const ngal::DescriptorSet::CreateInfo& info)
{
	auto layout = static_cast<DescriptorSetLayout*>(m_layout);
	std::vector<VkDescriptorSetLayout> layouts(m_count, layout->vk_object());

	VkDescriptorSetAllocateInfo alloc_info = {};
	alloc_info.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO;
	alloc_info.descriptorPool = m_descriptor_pool;
	alloc_info.descriptorSetCount = m_count;
	alloc_info.pSetLayouts = layouts.data();

	m_sets.resize(m_count);
	int res = vkAllocateDescriptorSets(m_vk_device, &alloc_info, m_sets.data());
	if (res != VK_SUCCESS) {
		throw std::runtime_error("Failed to allocate descriptor sets!");
	}

	for (uint32_t i = 0; i < m_sets.size(); ++i)
		create_writes(info, m_sets[i], i);
}

void DescriptorSet::create_writes(
	const CreateInfo& info, const VkDescriptorSet& set, uint32_t buffer_index)
{
	std::vector<VkWriteDescriptorSet> descriptor_writes(info.writes.size());
	VkDescriptorBufferInfo buffer_info = {};
	VkDescriptorImageInfo image_info = {};

	for (uint32_t i = 0; i < info.writes.size(); ++i) {
		auto& write = info.writes[i];
		descriptor_writes[i] = {};
		descriptor_writes[i].sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET;
		descriptor_writes[i].dstSet = set;
		descriptor_writes[i].dstBinding = i;
		descriptor_writes[i].dstArrayElement = 0;
		descriptor_writes[i].descriptorCount = 1;

		if (write.buffer_info) {
			auto buffer = static_cast<Buffer*>(write.buffer_info->buffer);

			buffer_info.buffer = buffer->vk_object(buffer_index);
			buffer_info.offset = write.buffer_info->offset;
			buffer_info.range = write.buffer_info->range;

			descriptor_writes[i].descriptorType = VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER;
			descriptor_writes[i].pBufferInfo = &buffer_info;
		}
		else if (write.image_info) {
			auto image = static_cast<Image*>(write.image_info->image);

			image_info.imageLayout = VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL;
			image_info.imageView = image->vk_image_view();
			image_info.sampler = image->sampler();

			descriptor_writes[i].descriptorType = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER;
			descriptor_writes[i].pImageInfo = &image_info;
		}
		else {
			throw std::runtime_error("All descriptor writes are null!");
		}
	}

	vkUpdateDescriptorSets(
		m_vk_device,
		descriptor_writes.size(), descriptor_writes.data(),
		0, nullptr
	);
}

}}
