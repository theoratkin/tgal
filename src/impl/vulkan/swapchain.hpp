#pragma once

#include <vector>
#include <vulkan/vulkan.hpp>

#include "interface/swapchain.hpp"
#include "swapchain_image.hpp"

namespace ngal_impl {
namespace vulkan {

class Device;
class SwapchainCreator;

class Swapchain : public ngal::Swapchain {
public:
	Swapchain(
		Device* device,
		const VkSwapchainKHR& swapchain,
		VkExtent2D m_extent,
		VkFormat m_image_format
	);

	~Swapchain();

	/* Interface */

	virtual const ngal::Image* image() const override
	{ return &m_image; }
	virtual ngal::Extent extent() const override
	{ return ngal::Extent(m_extent.width, m_extent.height); }
	virtual uint32_t images_count() const override
	{ return m_image.m_images.size(); }

	// Rendering.

	virtual bool acquire_next_image() override;
	virtual void draw(ngal::CommandBuffer* commands) override;
	virtual bool present() override;

	virtual uint32_t current_image_index() const override
	{ return m_current_image_index; };

	/* Getters */

	VkFormat vk_image_format() const { return m_image.m_vk_format; }
	VkExtent2D vk_extent() const { return m_extent; }

private:
	void create_image_views();
	void create_sync_objects();

private:
	// Swapchain creator needs to fill private fields.
	friend class SwapchainCreator;

	/* Device objects */

	Device* p_device;
	VkDevice m_vk_device;

	VkQueue m_graphics_queue;
	VkQueue m_present_queue;

	/* Swapchain objects */

	VkSwapchainKHR m_swapchain;

	SwapchainImage m_image;
	VkExtent2D m_extent;

	uint32_t m_current_image_index = 0;

	/* Sync objects */

	std::vector<VkSemaphore> m_image_available_semaphores;
	std::vector<VkSemaphore> m_render_finished_semaphores;
	std::vector<VkFence> m_in_flight_fences;

	/* Frames in-flight */

	const uint32_t m_max_frames_in_flight = 3;
	uint32_t m_current_frame = 0;

	/* Resize */

	bool m_framebuffer_resized = false;
};

}}
