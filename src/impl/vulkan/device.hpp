#pragma once

#include <string>
#include <vulkan/vulkan.h>

#include "interface/device.hpp"
#include "interface/shader.hpp"

#include "swapchain_creator.hpp"

#include "vk_mem_alloc.h"

namespace ngal {
namespace vulkan {

class PhysicalDevice;
class CommandBuffer;

class Device : public IDevice {
public:
	Device(
		PhysicalDevice* physical_device,
		VkDevice device,
		VkQueue graphics_queue,
		VkQueue present_queue
	);
	~Device();

	/* Interface */

	virtual ISwapchain* create_swapchain(
		const ISwapchain::CreateInfo& info) override;

	virtual IShaderModule* create_shader_module(
		const IShaderModule::CreateInfo& info) override;

	virtual IRenderPass* create_render_pass(
		const IRenderPass::CreateInfo& info) override;

	virtual IFramebuffer* create_framebuffer(
		const IFramebuffer::CreateInfo& info) override;

	virtual IPipeline* create_pipeline(
		const IPipeline::CreateInfo& info) override;

	virtual ICommandBuffer* create_command_buffer(
		const ICommandBuffer::CreateInfo& info) override;

	CommandBuffer* begin_single_time_commands();

	virtual void submit_single_time_commands(ICommandBuffer* buffer) override;

	virtual IBuffer* create_buffer(
		const IBuffer::CreateInfo& info) override;

	virtual IImage* create_image(
		const IImage::CreateInfo& info) override;

	virtual IDescriptorSetLayout* create_descriptor_set_layout(
		const IDescriptorSetLayout::CreateInfo& info) override;

	virtual IDescriptorPool* create_descriptor_pool(
		const IDescriptorPool::CreateInfo& info) override;

	virtual void wait_idle() override { vkDeviceWaitIdle(m_device); };

	/* Public methods */

	VkImageView create_image_view(VkImage image, VkFormat format);
	
	/* Getters */

	PhysicalDevice* physical_device() const { return p_physical_device; }
	VkDevice vk_object() const { return m_device; }

	VkQueue graphics_queue() const { return m_graphics_queue; }
	VkQueue present_queue() const { return m_present_queue; }

	VmaAllocator allocator() const { return m_allocator; }

private:
	void create_command_pools();

private:
	PhysicalDevice* p_physical_device;
	VkDevice m_device;
	VkQueue m_graphics_queue;
	VkQueue m_present_queue;

	SwapchainCreator m_swapchain_creator;
	VkCommandPool m_graphics_command_pool;

	VmaAllocator m_allocator;
};

}}
