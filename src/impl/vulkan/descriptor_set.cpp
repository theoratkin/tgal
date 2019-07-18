#include <stdexcept>
#include <iostream>

#include "descriptor_pool.hpp"
#include "descriptor_set.hpp"
#include "device.hpp"
#include "buffer.hpp"
#include "image.hpp"

namespace ngal_impl {
namespace vulkan {

DescriptorSet::DescriptorSet(
	Device* device,
	const std::vector<VkDescriptorSet>& sets,
	const CreateInfo& info
) :
	m_vk_device(device->vk_object()),
	m_sets(sets)
{
	//VkPhysicalDeviceProperties props;
	//vkGetPhysicalDeviceProperties(device->physical_device()->vk_object(), &props);
	//std::cout << props.limits.minUniformBufferOffsetAlignment << '\n';

	for (uint32_t i = 0; i < sets.size(); ++i)
		create_writes(info, sets[i], i);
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
