#pragma once

#include <vulkan/vulkan.h>
#include "interface/descriptor_pool.hpp"
#include "device.hpp"

namespace ngal {
namespace vulkan {

class DescriptorPool : public IDescriptorPool {
public:
	DescriptorPool(Device* device, const CreateInfo& info);
	~DescriptorPool();

	virtual IDescriptorSet* create_descriptor_set(
		const IDescriptorSet::CreateInfo& info) override;

private:
	Device* p_device;
	VkDevice m_vk_device;
	VkDescriptorPool m_descriptor_pool;
	IDescriptorSetLayout* m_layout;
	uint32_t m_count;
};

}}
