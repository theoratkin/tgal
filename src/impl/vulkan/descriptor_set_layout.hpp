#pragma once

#include <vulkan/vulkan.h>
#include "interface/descriptor_set_layout.hpp"

namespace ngal_impl {
namespace vulkan {

class Device;

class DescriptorSetLayout : public ngal::DescriptorSetLayout {
public:
	DescriptorSetLayout(Device* device, const CreateInfo& info);
	~DescriptorSetLayout();

	virtual uint32_t descriptors_count() const
	{ return m_descriptors.size(); };
	virtual ngal::Descriptor descriptor(uint32_t index) const
	{ return m_descriptors[index]; }

	VkDescriptorSetLayout vk_object() const
	{ return m_descriptor_set_layout; }

private:
	VkDevice m_vk_device;
	VkDescriptorSetLayout m_descriptor_set_layout;
	std::vector<ngal::Descriptor> m_descriptors;
};

}}
