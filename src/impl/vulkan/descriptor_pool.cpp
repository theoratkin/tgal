#include <stdexcept>
#include "descriptor_pool.hpp"
#include "descriptor_set_layout.hpp"
#include "descriptor_set.hpp"

namespace ngal_impl {
namespace vulkan {

DescriptorPool::DescriptorPool(Device* device, const CreateInfo& info) :
	p_device(device),
	m_vk_device(device->vk_object()),
	m_layout(info.layout),
	m_count(info.count)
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
		device->vk_object(), &pool_info,
		nullptr, &m_descriptor_pool
	);

	if (res != VK_SUCCESS) {
		throw std::runtime_error("Failed to create descriptor pool!");
	}
}

DescriptorPool::~DescriptorPool()
{
	vkDestroyDescriptorPool(m_vk_device, m_descriptor_pool, nullptr);
}

ngal::DescriptorSet* DescriptorPool::create_descriptor_set(
	const ngal::DescriptorSet::CreateInfo& info)
{
	auto layout = static_cast<DescriptorSetLayout*>(m_layout);
	std::vector<VkDescriptorSetLayout> layouts(m_count, layout->vk_object());

	VkDescriptorSetAllocateInfo alloc_info = {};
	alloc_info.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO;
	alloc_info.descriptorPool = m_descriptor_pool;
	alloc_info.descriptorSetCount = m_count;
	alloc_info.pSetLayouts = layouts.data();

	std::vector<VkDescriptorSet> descriptor_sets(m_count);
	int res = vkAllocateDescriptorSets(m_vk_device, &alloc_info, descriptor_sets.data());
	if (res != VK_SUCCESS) {
		throw std::runtime_error("Failed to allocate descriptor sets!");
	}

	return new DescriptorSet(p_device, descriptor_sets, info);
}

}}
