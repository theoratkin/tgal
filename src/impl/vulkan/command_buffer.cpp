#include <stdexcept>
#include <iostream>

#include "command_buffer.hpp"
#include "pipeline.hpp"
#include "swapchain.hpp"
#include "render_pass.hpp"
#include "buffer.hpp"
#include "descriptor_set.hpp"
#include "framebuffer.hpp"

namespace ngal_impl {
namespace vulkan {

CommandBuffer::CommandBuffer(
	Device* device,
	const CreateInfo& info,
	const VkCommandPool& pool
) :
	SwapchainDependant(info.swapchain),
	m_info(info),
	p_device(device),
	m_vk_device(device->vk_object()),
	m_pool(pool),
	m_one_time_submit(info.one_time_submit)
{
	create(info);
}

void CommandBuffer::recreate(Swapchain* swapchain)
{
	// Don't recreate if the swapchain has the same number of images.
#if 0
	if (swapchain->images_count() == m_buffers_count)
		return;
#endif
	destroy();
	create(m_info);
}

void CommandBuffer::destroy()
{
	vkFreeCommandBuffers(
		m_vk_device,
		m_pool,
		static_cast<uint32_t>(m_buffers.size()),
		m_buffers.data()
	);
}

CommandBuffer::~CommandBuffer()
{
	destroy();
}

void CommandBuffer::create(const CreateInfo& info)
{
	m_buffers_count = 1;
	if (info.swapchain != nullptr)
		m_buffers_count = info.swapchain->images_count();
	m_buffers.resize(m_buffers_count);
	allocate_buffers();
}

void CommandBuffer::allocate_buffers()
{
	VkCommandBufferAllocateInfo alloc_info = {};
	alloc_info.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO;
	alloc_info.commandPool = m_pool;
	alloc_info.level = VK_COMMAND_BUFFER_LEVEL_PRIMARY;
	alloc_info.commandBufferCount = m_buffers_count;

	int res = vkAllocateCommandBuffers(
		m_vk_device, &alloc_info,
		m_buffers.data()
	);
	if (res != VK_SUCCESS) {
		throw std::runtime_error("Failed to allocate command buffers!");
	}
}

void CommandBuffer::begin()
{
	for (auto& buffer : m_buffers) {
		VkCommandBufferBeginInfo begin_info = {};
		begin_info.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO;
		if (m_one_time_submit)
			begin_info.flags = VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT;
		else
			begin_info.flags = VK_COMMAND_BUFFER_USAGE_SIMULTANEOUS_USE_BIT;
		begin_info.pInheritanceInfo = nullptr;

		int res = vkBeginCommandBuffer(buffer, &begin_info);
		if (res != VK_SUCCESS) {
			throw std::runtime_error("Failed to begin recording command buffer!");
		}
	}
}

void CommandBuffer::end()
{
	for (auto& buffer : m_buffers) {
		if (vkEndCommandBuffer(buffer) != VK_SUCCESS) {
			throw std::runtime_error("Failed to record command buffer!");
		}
	}
}

void CommandBuffer::begin_render_pass(const ngal::RenderPass::BeginInfo& info)
{
	for (uint32_t i = 0; i < m_buffers.size(); ++i) {
		VkRenderPassBeginInfo render_pass_info = {};
		render_pass_info.sType = VK_STRUCTURE_TYPE_RENDER_PASS_BEGIN_INFO;
		render_pass_info.renderPass
			= static_cast<const RenderPass*>(info.render_pass)->vk_object();
		render_pass_info.framebuffer
			= static_cast<const Framebuffer*>(info.framebuffer)->vk_object(i);
		render_pass_info.renderArea.offset = {0, 0};
		render_pass_info.renderArea.extent = { info.extent.w, info.extent.h };
		std::array<VkClearValue, 2> clear_values = {};
		clear_values[0].color = {
			info.clear_color.r,
			info.clear_color.b,
			info.clear_color.g,
			info.clear_color.a
		};
		clear_values[1].depthStencil = {1.0f, 0};
		render_pass_info.clearValueCount = clear_values.size();
		render_pass_info.pClearValues = clear_values.data();

		vkCmdBeginRenderPass(
			m_buffers[i],
			&render_pass_info,
			VK_SUBPASS_CONTENTS_INLINE
		);
	}
}

void CommandBuffer::end_render_pass()
{
	for (auto& buffer : m_buffers) {
		vkCmdEndRenderPass(buffer);
	}
}

void CommandBuffer::bind_pipeline(ngal::Pipeline* pipeline)
{
	for (auto& buffer : m_buffers) {
		vkCmdBindPipeline(
			buffer,
			VK_PIPELINE_BIND_POINT_GRAPHICS,
			static_cast<Pipeline*>(pipeline)->vk_object()
		);
	}
}

void CommandBuffer::copy_buffer(ngal::Buffer* src, ngal::Buffer* dest, uint32_t size)
{
	VkBufferCopy copy_region = {};
	copy_region.srcOffset = 0;
	copy_region.dstOffset = 0;
	copy_region.size = size;
	for (auto& buffer : m_buffers) {
		vkCmdCopyBuffer(
			buffer,
			static_cast<Buffer*>(src)->vk_object(),
			static_cast<Buffer*>(dest)->vk_object(),
			1, &copy_region
		);
	}
}

void CommandBuffer::bind_index_buffer(
	ngal::Buffer* index_buffer, ngal::IndexType type, uint32_t offset)
{
	VkIndexType vk_type;
	switch (type) {
		case ngal::IndexType::UInt16:
			vk_type = VK_INDEX_TYPE_UINT16;
			break;
		case ngal::IndexType::UInt32:
			vk_type = VK_INDEX_TYPE_UINT32;
			break;
	}

	for (auto& buffer : m_buffers) {
		vkCmdBindIndexBuffer(
			buffer,
			static_cast<Buffer*>(index_buffer)->vk_object(),
			offset, vk_type
		);
	}
}

void CommandBuffer::bind_vertex_buffer(
	ngal::Buffer* vertex_buffer, uint32_t offset)
{
	for (auto& buffer : m_buffers) {
		VkBuffer vertex_buffers[] = {
			static_cast<Buffer*>(vertex_buffer)->vk_object()
		};
		VkDeviceSize offsets[] = {offset};
		vkCmdBindVertexBuffers(buffer, 0, 1, vertex_buffers, offsets);
	}
}

void CommandBuffer::bind_descriptor_sets(
	ngal::Pipeline* pipeline, size_t count, ngal::DescriptorSet** sets)
{
	// Pipeline layout.
	VkPipelineLayout layout
		= static_cast<Pipeline*>(pipeline)->pipeline_layout();

	// Vulkan sets vector.
	std::vector<VkDescriptorSet> vk_sets(count);
	for (uint32_t i = 0; i < m_buffers.size(); ++i) {

		// Get each set of current image.
		for (uint32_t j = 0; j < count; ++j) {
			vk_sets[j] = static_cast<DescriptorSet*>(sets[j])->vk_object(i);
		}

		// Bind the sets.
		vkCmdBindDescriptorSets(
			m_buffers[i],
			VK_PIPELINE_BIND_POINT_GRAPHICS,
			layout,
			0, count, vk_sets.data(),
			0, nullptr
		);
	}
}

void CommandBuffer::set_viewport(ngal::Viewport viewport)
{
	VkViewport vk_viewport;
	vk_viewport.x = viewport.x;
	vk_viewport.y = viewport.y;
	vk_viewport.width = viewport.w;
	vk_viewport.height = viewport.h;
	vk_viewport.minDepth = 0.0f;
	vk_viewport.maxDepth = 1.0f;

	for (auto& buffer : m_buffers) {
		vkCmdSetViewport(
			buffer,
			0, 1,
			&vk_viewport
		);
	}
}

void CommandBuffer::set_scissor(ngal::Rect2D scissor)
{
	VkRect2D vk_scissor;
	vk_scissor.offset.x = scissor.offset.x;
	vk_scissor.offset.y = scissor.offset.y;
	vk_scissor.extent.width = scissor.extent.w;
	vk_scissor.extent.height = scissor.extent.h;

	for (auto& buffer : m_buffers) {
		vkCmdSetScissor(
			buffer,
			0, 1,
			&vk_scissor
		);
	}
}

void CommandBuffer::draw(
	uint32_t vertex_count,
	uint32_t instance_count,
	uint32_t first_vertex,
	uint32_t first_instance)
{
	for (auto& buffer : m_buffers) {
		vkCmdDraw(
			buffer,
			vertex_count,
			instance_count,
			first_vertex,
			first_instance
		);
	}
}

void CommandBuffer::draw_indexed(
	uint32_t index_count,
	uint32_t instance_count,
	uint32_t first_index,
	uint32_t vertex_offset,
	uint32_t first_instance)
{
	for (auto& buffer : m_buffers) {
		vkCmdDrawIndexed(
			buffer,
			index_count,
			instance_count,
			first_index,
			vertex_offset,
			first_instance
		);
	}
}

}}
