#pragma once

#include <vector>
#include <vulkan/vulkan.h>
#include "interface/descriptor_set.hpp"

namespace ngal_impl {
namespace vulkan {

class DescriptorPool;
class Device;

class DescriptorSet : public ngal::DescriptorSet {
public:
	DescriptorSet(
		Device* device,
		const std::vector<VkDescriptorSet>& sets,
		const CreateInfo& info
	);

	VkDescriptorSet vk_object(uint32_t index) const { return m_sets[index]; }

private:
	void create_writes(const CreateInfo& info, const VkDescriptorSet& set, uint32_t buffer_index);

private:
	VkDevice m_vk_device;
	std::vector<VkDescriptorSet> m_sets;
};

}}
