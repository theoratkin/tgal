#pragma once

#include <string>
#include <vulkan/vulkan.h>

#include "interface/device.hpp"
#include "interface/shader.hpp"

#include "swapchain_creator.hpp"

#include "vk_mem_alloc.h"

namespace ngal_impl {
namespace vulkan {

class PhysicalDevice;
class CommandBuffer;

class Device : public ngal::Device {
public:
	Device(
		PhysicalDevice* physical_device,
		VkDevice device,
		VkQueue graphics_queue,
		VkQueue present_queue
	);
	~Device();

	/* Interface */

	virtual ngal::Swapchain* create_swapchain(
		const ngal::Swapchain::CreateInfo& info) override;

	virtual ngal::ShaderModule* create_shader_module(
		const ngal::ShaderModule::CreateInfo& info) override;

	virtual ngal::RenderPass* create_render_pass(
		const ngal::RenderPass::CreateInfo& info) override;

	virtual ngal::Framebuffer* create_framebuffer(
		const ngal::Framebuffer::CreateInfo& info) override;

	virtual ngal::Pipeline* create_pipeline(
		const ngal::Pipeline::CreateInfo& info) override;

	virtual ngal::CommandBuffer* create_command_buffer(
		const ngal::CommandBuffer::CreateInfo& info) override;

	CommandBuffer* begin_single_time_commands();

	virtual void submit_single_time_commands(ngal::CommandBuffer* buffer) override;

	virtual ngal::Buffer* create_buffer(
		const ngal::Buffer::CreateInfo& info) override;

	virtual ngal::Image* create_image(
		const ngal::Image::CreateInfo& info) override;

	virtual ngal::DescriptorSetLayout* create_descriptor_set_layout(
		const ngal::DescriptorSetLayout::CreateInfo& info) override;

	virtual ngal::DescriptorSet* create_descriptor_set(
		const ngal::DescriptorSet::CreateInfo& info) override;

	virtual void wait_idle() override { vkDeviceWaitIdle(m_device); };

	/* Public methods */

	VkImageView create_image_view(
		VkImage image,
		VkFormat format,
		VkImageAspectFlags aspect_mask,
		uint32_t mip_levels
	);
	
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
