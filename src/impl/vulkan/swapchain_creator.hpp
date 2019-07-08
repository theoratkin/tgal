#pragma once

#include <vector>
#include <vulkan/vulkan.h>
#include <SDL2/SDL.h>

#include "physical_device.hpp"
#include "window.hpp"
#include "swapchain.hpp"

namespace ngal_impl {
namespace vulkan {

class Device;

struct SwapchainSupportDetails {
	VkSurfaceCapabilitiesKHR capabilities;
	std::vector<VkSurfaceFormatKHR> formats;
	std::vector<VkPresentModeKHR> present_modes;
};

class SwapchainCreator {
public:
	SwapchainCreator(
		Device* device
	);

	Swapchain* create_swapchain(Window* window);

	VkSurfaceFormatKHR choose_surface_format(
			const std::vector<VkSurfaceFormatKHR>& available_formats);

	VkPresentModeKHR choose_present_mode(
			const std::vector<VkPresentModeKHR> available_present_modes);

	VkExtent2D choose_extent(
		Window* window,
		const VkSurfaceCapabilitiesKHR& capabilities
	);

	static SwapchainSupportDetails query_support(
			const VkPhysicalDevice& device, const VkSurfaceKHR& surface);


private:
	VkPhysicalDevice m_physical_device;
	Device* p_device;
	VkDevice m_device;
	QueueFamilyIndices m_queue_families;
};

}}
