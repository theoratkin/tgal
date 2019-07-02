#include <stdexcept>

#include "device.hpp"
#include "shader.hpp"
#include "physical_device.hpp"
#include "render_pass.hpp"
#include "framebuffer.hpp"
#include "pipeline.hpp"
#include "command_buffer.hpp"
#include "buffer.hpp"
#include "image.hpp"

#include "descriptor_set_layout.hpp"
#include "descriptor_pool.hpp"
#include "descriptor_set.hpp"

namespace ngal {
namespace vulkan {

Device::Device(
	PhysicalDevice* physical_device_obj,
	VkDevice device,
	VkQueue graphics_queue,
	VkQueue present_queue
) :
	p_physical_device(physical_device_obj),
	m_device(device),
	m_graphics_queue(graphics_queue),
	m_present_queue(present_queue),
	m_swapchain_creator(this)
{
	create_command_pools();

	// Memory allocator.

	VmaAllocatorCreateInfo allocator_info = {};
	allocator_info.physicalDevice = p_physical_device->vk_object();
	allocator_info.device = m_device;

	vmaCreateAllocator(&allocator_info, &m_allocator);
}

Device::~Device()
{
	vmaDestroyAllocator(m_allocator);
	vkDestroyCommandPool(m_device, m_graphics_command_pool, nullptr);
	vkDestroyDevice(m_device, nullptr);
}

/* Interface */

ISwapchain* Device::create_swapchain(const ISwapchain::CreateInfo& info)
{
	return m_swapchain_creator.create_swapchain(static_cast<Window*>(info.window));
}

IShaderModule* Device::create_shader_module(
	const IShaderModule::CreateInfo& info)
{
	return new ShaderModule(this, info);
}

IRenderPass* Device::create_render_pass(const IRenderPass::CreateInfo& info)
{
	return new RenderPass(this, info);
}

IFramebuffer* Device::create_framebuffer(const IFramebuffer::CreateInfo& info)
{
	return new Framebuffer(this, info);
}

IPipeline* Device::create_pipeline(const IPipeline::CreateInfo& info)
{
	return new Pipeline(this, info);
}

ICommandBuffer*
Device::create_command_buffer(const ICommandBuffer::CreateInfo& info)
{
	return new CommandBuffer(this, info, m_graphics_command_pool);
}

CommandBuffer* Device::begin_single_time_commands()
{
	ICommandBuffer::CreateInfo info;
	info.count = 1;
	info.one_time = true;

	return new CommandBuffer(this, info, m_graphics_command_pool);
}

void Device::submit_single_time_commands(ICommandBuffer* buffer)
{
	VkSubmitInfo submit_info = {};
	submit_info.sType = VK_STRUCTURE_TYPE_SUBMIT_INFO;
	submit_info.commandBufferCount = 1;
	VkCommandBuffer vk_cmd_buffer = static_cast<CommandBuffer*>(buffer)->vk_object();
	submit_info.pCommandBuffers = &vk_cmd_buffer;

	vkQueueSubmit(m_graphics_queue, 1, &submit_info, VK_NULL_HANDLE);
	vkQueueWaitIdle(m_graphics_queue);
}

IBuffer* Device::create_buffer(const IBuffer::CreateInfo& info)
{
	return new Buffer(this, info);
}

IImage* Device::create_image(const IImage::CreateInfo& info)
{
	return new Image(this, info);
}

IDescriptorSetLayout* Device::create_descriptor_set_layout(
	const IDescriptorSetLayout::CreateInfo& info)
{
	return new DescriptorSetLayout(this, info);
}

IDescriptorPool* Device::create_descriptor_pool(
	const IDescriptorPool::CreateInfo& info)
{
	return new DescriptorPool(this, info);
}

/* Public methods */

VkImageView Device::create_image_view(VkImage image, VkFormat format)
{
	// Create info.
	VkImageViewCreateInfo view_info = {};
	view_info.sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO;
	view_info.image = image;
	view_info.viewType = VK_IMAGE_VIEW_TYPE_2D;
	view_info.format = format;
	view_info.subresourceRange.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
	view_info.subresourceRange.baseMipLevel = 0;
	view_info.subresourceRange.levelCount = 1;
	view_info.subresourceRange.baseArrayLayer = 0;
	view_info.subresourceRange.layerCount = 1;

	// Creating the image view.
	VkImageView image_view;
	int res = vkCreateImageView(m_device, &view_info, nullptr, &image_view);
	if (res != VK_SUCCESS) {
		throw std::runtime_error("failed to create texture image view!");
	}

	return image_view;
}

/* Private methods */

void Device::create_command_pools()
{
	QueueFamilyIndices families = p_physical_device->queue_families();
	VkCommandPoolCreateInfo pool_info = {};
	pool_info.sType = VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO;
	pool_info.queueFamilyIndex = families.graphics;
	pool_info.flags = 0;

	int res = vkCreateCommandPool(
		m_device,
		&pool_info,
		nullptr,
		&m_graphics_command_pool
	);

	if (res != VK_SUCCESS) {
		throw std::runtime_error("failed to create command pool!");
	}
}

}}
