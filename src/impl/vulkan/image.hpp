#pragma once

#include <vulkan/vulkan.h>
#include "vk_mem_alloc.h"

#include "interface/image.hpp"

namespace ngal_impl {
namespace vulkan {

class Device;

class ImageImpl : public ngal::Image {
public:
	virtual VkFormat vk_format() const = 0;
	virtual VkImageView vk_image_view(size_t i = 0) const = 0;
};

class Image : public ImageImpl {
public:
	Image(Device* device, const CreateInfo& info);
	~Image();

	virtual ngal::ImageUsage usage() const override { return m_usage; }

	void create_image(
		uint32_t width, uint32_t height,
		VkFormat format,
		VkImageUsageFlagBits usage,
		ngal::MemoryAccess access,
		uint32_t mip_levels,
		VkImage* image, VmaAllocation* alloc
	);

	virtual VkFormat vk_format() const override { return m_format; }
	virtual VkImageView vk_image_view(size_t i = 0) const override { return m_view; }
	VkSampler sampler() const { return m_sampler; }

private:
	void transition_image_layout(
		const VkImage& image, VkFormat format,
		VkImageLayout old_layout, VkImageLayout new_layout,
		uint32_t mip_levels
	);
	void copy_buffer_to_image(
		VkBuffer buffer, VkImage image, uint32_t width, uint32_t height);

	void generate_mipmaps(
		VkImage& image, VkFormat format,
		uint32_t w, uint32_t h, uint32_t mip_levels);

	void create_sampler(const CreateInfo& info);

	bool need_staging_buffer(const CreateInfo& info);

	bool has_stencil_component(VkFormat format);

	VkImageUsageFlagBits get_vk_usage(ngal::ImageUsage usage) const noexcept;

private:
	Device* p_device;
	VkDevice m_vk_device;
	ngal::ImageUsage m_usage;
	VmaAllocator m_allocator;
	VmaAllocation m_allocation;
	VkFormat m_format;
	VkImage m_image;
	VkImageView m_view;
	VkSampler m_sampler;
};

}}
