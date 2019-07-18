#pragma once

#include <vulkan/vulkan.h>
#include "vk_mem_alloc.h"

#include "interface/image.hpp"
#include "device.hpp"

namespace ngal_impl {
namespace vulkan {

class Image : public ngal::Image {
public:
	Image(Device* device, const CreateInfo& info);
	~Image();

	void create_image(
		uint32_t width, uint32_t height,
		VkFormat format,
		VkImageUsageFlagBits usage,
		ngal::MemoryAccess access,
		VkImage* image, VmaAllocation* alloc
	);

	VkImageView image_view() const { return m_view; }
	VkSampler sampler() const { return m_sampler; }

private:
	void transition_image_layout(
		const VkImage& image, VkFormat format,
		VkImageLayout old_layout, VkImageLayout new_layout
	);
	void copy_buffer_to_image(
		VkBuffer buffer, VkImage image, uint32_t width, uint32_t height);

	void create_sampler();

	bool need_staging_buffer(const CreateInfo& info);

	bool has_stencil_component(VkFormat format);

	VkImageUsageFlagBits get_vk_usage(ngal::ImageUsage usage) const noexcept;

private:
	Device* p_device;
	VkDevice m_vk_device;
	VmaAllocator m_allocator;
	VmaAllocation m_allocation;
	VkFormat m_format;
	VkImage m_image;
	VkImageView m_view;
	VkSampler m_sampler;
};

}}
