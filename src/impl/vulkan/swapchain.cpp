#include <limits>

#include "swapchain.hpp"
#include "device.hpp"
#include "render_pass.hpp"
#include "command_buffer.hpp"
#include "image.hpp"

namespace ngal_impl {
namespace vulkan {

Swapchain::Swapchain(
	Device* device,
	const VkSwapchainKHR& swapchain,
	VkExtent2D extent,
	VkFormat image_format
) :
	p_device(device),
	m_vk_device(device->vk_object()),
	m_graphics_queue(device->graphics_queue()),
	m_present_queue(device->present_queue()),
	m_swapchain(swapchain),
	m_extent(extent),
	m_image_format(image_format)
{
	// Get swap chain images.
	uint32_t image_count;
	vkGetSwapchainImagesKHR(m_vk_device, swapchain, &image_count, nullptr);
	m_images.resize(image_count);
	vkGetSwapchainImagesKHR(m_vk_device, swapchain, &image_count, m_images.data());

	// Creating image views.
	create_image_views();

	// TODO: Move it do Device.
	create_sync_objects();
}

Swapchain::~Swapchain()
{
	for (auto image_view : m_image_views) {
		vkDestroyImageView(m_vk_device, image_view, nullptr);
	}

	vkDestroySwapchainKHR(m_vk_device, m_swapchain, nullptr);

	for (size_t i = 0; i < m_max_frames_in_flight; ++i) {
		vkDestroySemaphore(m_vk_device, m_image_available_semaphores[i], nullptr);
		vkDestroySemaphore(m_vk_device, m_render_finished_semaphores[i], nullptr);
		vkDestroyFence(m_vk_device, m_in_flight_fences[i], nullptr);
	}
}

void Swapchain::create_framebuffers(ngal::RenderPass* render_pass, ngal::Image* depth_image)
{
	m_framebuffers.resize(m_image_views.size());

	for (size_t i = 0; i < m_image_views.size(); ++i) {
		std::array<VkImageView, 2> attachments = {
			m_image_views[i],
			static_cast<Image*>(depth_image)->image_view()
		};
		VkFramebufferCreateInfo framebuffer_info = {};
		framebuffer_info.sType = VK_STRUCTURE_TYPE_FRAMEBUFFER_CREATE_INFO;
		framebuffer_info.renderPass
			= static_cast<RenderPass*>(render_pass)->vk_object();
		framebuffer_info.attachmentCount = attachments.size();
		framebuffer_info.pAttachments = attachments.data();
		framebuffer_info.width = m_extent.width;
		framebuffer_info.height = m_extent.height;
		framebuffer_info.layers = 1;

		int res = vkCreateFramebuffer(
			p_device->vk_object(),
			&framebuffer_info,
			nullptr, &m_framebuffers[i]
		);
		if (res != VK_SUCCESS) {
			throw std::runtime_error("Failed to create framebuffer!");
		}
	}
}

void Swapchain::destroy_framebuffers()
{
	for (auto& framebuffer : m_framebuffers) {
		vkDestroyFramebuffer(m_vk_device, framebuffer, nullptr);
	}
}

void Swapchain::create_image_views()
{
	m_image_views.resize(m_images.size());

	for (size_t i = 0; i < m_images.size(); ++i) {
		m_image_views[i]
			= p_device->create_image_view(m_images[i], m_image_format);
	}
}

void Swapchain::create_sync_objects()
{
	m_image_available_semaphores.resize(m_max_frames_in_flight);
	m_render_finished_semaphores.resize(m_max_frames_in_flight);
	m_in_flight_fences.resize(m_max_frames_in_flight);

	VkSemaphoreCreateInfo semaphore_info = {};
	semaphore_info.sType = VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO;

	VkFenceCreateInfo fence_info = {};
	fence_info.sType = VK_STRUCTURE_TYPE_FENCE_CREATE_INFO;
	fence_info.flags = VK_FENCE_CREATE_SIGNALED_BIT;

	VkDevice device = p_device->vk_object();

	for (size_t i = 0; i < m_max_frames_in_flight; ++i) {
		int img_sem_res = vkCreateSemaphore(
			device, &semaphore_info,
			nullptr, &m_image_available_semaphores[i]);

		int render_sem_res = vkCreateSemaphore(
			device, &semaphore_info,
			nullptr, &m_render_finished_semaphores[i]);

		int fence_res = vkCreateFence(
			device, &fence_info,
			nullptr, &m_in_flight_fences[i]);

		if (img_sem_res    != VK_SUCCESS ||
			render_sem_res != VK_SUCCESS ||
			fence_res      != VK_SUCCESS)
		{
			throw std::runtime_error("Failed to create sync objects!");
		}
	}
}

bool Swapchain::acquire_next_image()
{
	// Waiting for fences.
	vkWaitForFences(
		p_device->vk_object(),
		1, &m_in_flight_fences[m_current_frame],
		VK_TRUE,
		std::numeric_limits<uint64_t>::max()
	);

	// Aquiring swapchain images.
	VkResult result = vkAcquireNextImageKHR(
		p_device->vk_object(),
		m_swapchain,
		std::numeric_limits<uint64_t>::max(),
		m_image_available_semaphores[m_current_frame],
		VK_NULL_HANDLE,
		&m_current_image_index
	);

	if (result == VK_ERROR_OUT_OF_DATE_KHR) {
		return false;
	}
	else if (result != VK_SUCCESS && result != VK_SUBOPTIMAL_KHR) {
		throw std::runtime_error("Failed to acquire swap chain image!");
	}

	return true;
}

void Swapchain::draw(ngal::CommandBuffer* commands)
{
	VkSubmitInfo submit_info = {};
	submit_info.sType = VK_STRUCTURE_TYPE_SUBMIT_INFO;
	VkSemaphore wait_semaphores[] = {m_image_available_semaphores[m_current_frame]};
	VkPipelineStageFlags waitStages[] = {VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT};
	submit_info.waitSemaphoreCount = 1;
	submit_info.pWaitSemaphores = wait_semaphores;
	submit_info.pWaitDstStageMask = waitStages;
	submit_info.commandBufferCount = 1;
	auto vk_buffer = static_cast<CommandBuffer*>(commands)->vk_object(m_current_image_index);
	submit_info.pCommandBuffers = &vk_buffer;
	VkSemaphore signal_semaphores[] = {m_render_finished_semaphores[m_current_frame]};
	submit_info.signalSemaphoreCount = 1;
	submit_info.pSignalSemaphores = signal_semaphores;

	vkResetFences(p_device->vk_object(), 1, &m_in_flight_fences[m_current_frame]);

	int res = vkQueueSubmit(
		m_graphics_queue,
		1, &submit_info,
		m_in_flight_fences[m_current_frame]
	);

	if (res != VK_SUCCESS) {
		throw std::runtime_error("Failed to submit draw command buffer!");
	}
}

bool Swapchain::present()
{
	VkPresentInfoKHR present_info = {};
	present_info.sType = VK_STRUCTURE_TYPE_PRESENT_INFO_KHR;
	present_info.waitSemaphoreCount = 1;
	VkSemaphore signal_semaphores[] = {m_render_finished_semaphores[m_current_frame]};
	present_info.pWaitSemaphores = signal_semaphores;
	VkSwapchainKHR swap_chains[] = {m_swapchain};
	present_info.swapchainCount = 1;
	present_info.pSwapchains = swap_chains;
	present_info.pImageIndices = &m_current_image_index;
	present_info.pResults = nullptr;

	int result = vkQueuePresentKHR(m_present_queue, &present_info);

	bool need_recreate = false;
	if (result == VK_ERROR_OUT_OF_DATE_KHR ||
		result == VK_SUBOPTIMAL_KHR ||
		m_framebuffer_resized)
	{
		m_framebuffer_resized = false;
		need_recreate = true;
	}
	else if (result != VK_SUCCESS) {
		throw std::runtime_error("Failed to present swap chain image!");
	}

	m_current_frame = (m_current_frame + 1) % m_max_frames_in_flight;
	return !need_recreate;
}

}}
