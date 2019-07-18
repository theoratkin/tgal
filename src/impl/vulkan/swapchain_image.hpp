#pragma once

#include "image.hpp"

namespace ngal_impl {
namespace vulkan {

class Swapchain;

class SwapchainImage : public ImageImpl {
public:
	SwapchainImage(const Swapchain* swapchain) : m_swapchain(swapchain) {}

	virtual VkFormat vk_format() const override { return m_vk_format; }
	virtual ngal::ImageUsage usage() const override
	{ return ngal::ImageUsage::ColorAttachment; }

	virtual VkImageView vk_image_view(size_t i = 0) const override
	{ return m_image_views[i]; }

private:
	friend class Swapchain;

	const Swapchain* m_swapchain;

	VkFormat m_vk_format;
	std::vector<VkImage> m_images;
	std::vector<VkImageView> m_image_views;
};

}}
