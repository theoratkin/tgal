#include <stdexcept>

#include "device.hpp"
#include "image.hpp"
#include "buffer.hpp"
#include "command_buffer.hpp"
#include "utils.hpp"

namespace ngal_impl {
namespace vulkan {

Image::Image(Device* device, const CreateInfo& info)
	:
	p_device(device),
	m_vk_device(device->vk_object()),
	m_usage(info.usage),
	m_allocator(device->allocator()),
	m_format(utils::get_vk_format(info.format))
{
	uint32_t image_size = info.width * info.height * 4;

	uint32_t usage = get_vk_usage(info.usage);
	if (need_staging_buffer(info))
		usage |= VK_BUFFER_USAGE_TRANSFER_DST_BIT;

	create_image(
		info.width, info.height,
		m_format, static_cast<VkImageUsageFlagBits>(usage), info.access,
		&m_image, &m_allocation
	);

	if (info.usage == ngal::ImageUsage::DepthStencilAttachment) {
		transition_image_layout(
			m_image, m_format, 
			VK_IMAGE_LAYOUT_UNDEFINED,
			VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL
		);
	}
	else if (info.usage == ngal::ImageUsage::Sampled &&
			need_staging_buffer(info))
	{
		VkBuffer staging_buffer;
		VmaAllocation staging_buffer_alloc;

		Buffer::create_staging_buffer(
			p_device, 
			image_size, info.data,
			&staging_buffer, &staging_buffer_alloc
		);

		transition_image_layout(
			m_image,
			m_format,
			VK_IMAGE_LAYOUT_UNDEFINED,
			VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL
		);
		copy_buffer_to_image(
			staging_buffer, m_image,
			info.width, info.height
		);
		transition_image_layout(
			m_image,
			m_format,
			VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL,
			VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL
		);

		vmaDestroyBuffer(m_allocator, staging_buffer, staging_buffer_alloc);
	}

	m_view = p_device->create_image_view(m_image, m_format);
	create_sampler();
}

Image::~Image()
{
	vkDestroySampler(m_vk_device, m_sampler, nullptr);
	vkDestroyImageView(m_vk_device, m_view, nullptr);
	vmaDestroyImage(m_allocator, m_image, m_allocation);
}

void Image::create_image(
	uint32_t width, uint32_t height,
	VkFormat format,
	VkImageUsageFlagBits usage,
	ngal::MemoryAccess access,
	VkImage* image, VmaAllocation* alloc)
{
	VkImageCreateInfo image_info = {};
	image_info.sType = VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO;
	image_info.imageType = VK_IMAGE_TYPE_2D;
	image_info.extent.width = width;
	image_info.extent.height = height;
	image_info.extent.depth = 1;
	image_info.mipLevels = 1;
	image_info.arrayLayers = 1;
	image_info.format = format;
	image_info.tiling = VK_IMAGE_TILING_OPTIMAL;
	image_info.initialLayout = VK_IMAGE_LAYOUT_UNDEFINED;
	image_info.usage = usage;
	image_info.sharingMode = VK_SHARING_MODE_EXCLUSIVE;
	image_info.samples = VK_SAMPLE_COUNT_1_BIT;

	VmaAllocationCreateInfo alloc_info = {};
	switch (access) {
		case ngal::MemoryAccess::GpuOnly:
			alloc_info.usage = VMA_MEMORY_USAGE_GPU_ONLY;
			break;
		case ngal::MemoryAccess::CpuOnly:
			alloc_info.usage = VMA_MEMORY_USAGE_CPU_ONLY;
			break;
		case ngal::MemoryAccess::CpuToGpu:
			alloc_info.usage = VMA_MEMORY_USAGE_CPU_TO_GPU;
			break;
		case ngal::MemoryAccess::GpuToCpu:
			alloc_info.usage = VMA_MEMORY_USAGE_GPU_TO_CPU;
			break;
		default:
			alloc_info.usage = VMA_MEMORY_USAGE_UNKNOWN;
	}

	vmaCreateImage(
		m_allocator,
		&image_info,
		&alloc_info,
		image,
		alloc,
		nullptr
	);
}

void Image::transition_image_layout(
	const VkImage& image, VkFormat format,
	VkImageLayout old_layout, VkImageLayout new_layout)
{
	CommandBuffer* single_time_cmd = p_device->begin_single_time_commands();
	single_time_cmd->begin();

	VkImageMemoryBarrier barrier = {};
	barrier.sType = VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER;
	barrier.oldLayout = old_layout;
	barrier.newLayout = new_layout;
	barrier.srcQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
	barrier.dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
	barrier.image = image;

	// Determening the aspect mask.
	if (new_layout == VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL) {
		barrier.subresourceRange.aspectMask = VK_IMAGE_ASPECT_DEPTH_BIT;
		if (has_stencil_component(format)) {
			barrier.subresourceRange.aspectMask |= VK_IMAGE_ASPECT_STENCIL_BIT;
		}
	}
	else {
		barrier.subresourceRange.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
	}

	barrier.subresourceRange.baseMipLevel = 0;
	barrier.subresourceRange.levelCount = 1;
	barrier.subresourceRange.baseArrayLayer = 0;
	barrier.subresourceRange.layerCount = 1;

	VkPipelineStageFlags source_stage;
	VkPipelineStageFlags destination_stage;

	// Determining access masks and pipeline stages.

	if (old_layout == VK_IMAGE_LAYOUT_UNDEFINED &&
		new_layout == VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL)
	{
		barrier.srcAccessMask = 0;
		barrier.dstAccessMask = VK_ACCESS_TRANSFER_WRITE_BIT;

		source_stage = VK_PIPELINE_STAGE_TOP_OF_PIPE_BIT;
		destination_stage = VK_PIPELINE_STAGE_TRANSFER_BIT;
	}
	else if (old_layout == VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL &&
			new_layout == VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL)
	{
		barrier.srcAccessMask = VK_ACCESS_TRANSFER_WRITE_BIT;
		barrier.dstAccessMask = VK_ACCESS_SHADER_READ_BIT;

		source_stage = VK_PIPELINE_STAGE_TRANSFER_BIT;
		destination_stage = VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT;
	}
	else if (old_layout == VK_IMAGE_LAYOUT_UNDEFINED &&
			new_layout == VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL)
	{
		barrier.srcAccessMask = 0;
		barrier.dstAccessMask =
			VK_ACCESS_DEPTH_STENCIL_ATTACHMENT_READ_BIT |
			VK_ACCESS_DEPTH_STENCIL_ATTACHMENT_WRITE_BIT;

		source_stage = VK_PIPELINE_STAGE_TOP_OF_PIPE_BIT;
		destination_stage = VK_PIPELINE_STAGE_EARLY_FRAGMENT_TESTS_BIT;
	}
	else {
		throw std::invalid_argument("Unsupported layout transition!");
	}

	// Creating the barrier.
	vkCmdPipelineBarrier(
		single_time_cmd->vk_object(),
		source_stage, destination_stage,
		0,
		0, nullptr,
		0, nullptr,
		1, &barrier
	);

	single_time_cmd->end();
	p_device->submit_single_time_commands(single_time_cmd);
	delete single_time_cmd;
}

void Image::copy_buffer_to_image(
	VkBuffer buffer, VkImage image, uint32_t width, uint32_t height)
{
	CommandBuffer* single_time_cmd = p_device->begin_single_time_commands();
	single_time_cmd->begin();

	VkBufferImageCopy region = {};
	region.bufferOffset = 0;
	region.bufferRowLength = 0;
	region.bufferImageHeight = 0;

	region.imageSubresource.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
	region.imageSubresource.mipLevel = 0;
	region.imageSubresource.baseArrayLayer = 0;
	region.imageSubresource.layerCount = 1;

	region.imageOffset = {0, 0, 0};
	region.imageExtent = {
		width,
		height,
		1
	};

	vkCmdCopyBufferToImage(
		single_time_cmd->vk_object(),
		buffer,
		image,
		VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL,
		1,
		&region
	);

	single_time_cmd->end();
	p_device->submit_single_time_commands(single_time_cmd);
	delete single_time_cmd;
}

bool Image::need_staging_buffer(const CreateInfo& info)
{
	return info.access != ngal::MemoryAccess::CpuOnly;
}

bool Image::has_stencil_component(VkFormat format)
{
    return format == VK_FORMAT_D32_SFLOAT_S8_UINT ||
	       format == VK_FORMAT_D24_UNORM_S8_UINT;
}

VkImageUsageFlagBits Image::get_vk_usage(ngal::ImageUsage usage) const noexcept
{
	return static_cast<VkImageUsageFlagBits>(usage);
}

void Image::create_sampler()
{
	VkSamplerCreateInfo sampler_info = {};
	sampler_info.sType = VK_STRUCTURE_TYPE_SAMPLER_CREATE_INFO;
	sampler_info.magFilter = VK_FILTER_LINEAR;
	sampler_info.minFilter = VK_FILTER_LINEAR;
	sampler_info.addressModeU = VK_SAMPLER_ADDRESS_MODE_REPEAT;
	sampler_info.addressModeV = VK_SAMPLER_ADDRESS_MODE_REPEAT;
	sampler_info.addressModeW = VK_SAMPLER_ADDRESS_MODE_REPEAT;
	sampler_info.anisotropyEnable = VK_TRUE;
	sampler_info.maxAnisotropy = 16;
	sampler_info.borderColor = VK_BORDER_COLOR_INT_OPAQUE_BLACK;
	sampler_info.unnormalizedCoordinates = VK_FALSE;
	sampler_info.compareEnable = VK_FALSE;
	sampler_info.compareOp = VK_COMPARE_OP_ALWAYS;
	sampler_info.mipmapMode = VK_SAMPLER_MIPMAP_MODE_LINEAR;
	sampler_info.mipLodBias = 0.0f;
	sampler_info.minLod = 0.0f;
	sampler_info.maxLod = 0.0f;

	int res = vkCreateSampler(
		m_vk_device, &sampler_info, nullptr, &m_sampler);
	if (res != VK_SUCCESS) {
		throw std::runtime_error("Failed to create texture sampler!");
	}
}

}}
