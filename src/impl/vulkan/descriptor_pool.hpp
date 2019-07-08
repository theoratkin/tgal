#pragma once

#include <vulkan/vulkan.h>
#include "interface/descriptor_pool.hpp"
#include "device.hpp"

namespace ngal_impl {
namespace vulkan {

class DescriptorPool : public ngal::DescriptorPool {
public:
	DescriptorPool(Device* device, const CreateInfo& info);
	~DescriptorPool();

	virtual ngal::DescriptorSet* create_descriptor_set(
		const ngal::DescriptorSet::CreateInfo& info) override;

private:
	Device* p_device;
	VkDevice m_vk_device;
	VkDescriptorPool m_descriptor_pool;
	ngal::DescriptorSetLayout* m_layout;
	uint32_t m_count;
};

}}
