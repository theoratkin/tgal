#include <stdexcept>
#include <iostream>

#include "command_buffer.hpp"
#include "pipeline.hpp"
#include "swapchain.hpp"
#include "render_pass.hpp"
#include "buffer.hpp"
#include "descriptor_set.hpp"
#include "framebuffer.hpp"
#include "commands.hpp"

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
	for (auto command : m_recorded_commands)
		delete command;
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
	for (auto command : m_recorded_commands) {
		command->record();
	}
	for (auto& buffer : m_buffers) {
		if (vkEndCommandBuffer(buffer) != VK_SUCCESS) {
			throw std::runtime_error("Failed to record command buffer!");
		}
	}
}

void CommandBuffer::begin_render_pass(const ngal::RenderPass::BeginInfo& info)
{
	m_recorded_commands.push_back(new Commands::BeginRenderPass(this, info));
}

void CommandBuffer::end_render_pass()
{
	m_recorded_commands.push_back(new Commands::EndRenderPass(this));
}

void CommandBuffer::bind_pipeline(ngal::Pipeline* pipeline)
{
	auto vk_pipeline = static_cast<Pipeline*>(pipeline);
	m_recorded_commands.push_back(
		new Commands::BindPipeline(this, vk_pipeline));
}

void CommandBuffer::copy_buffer(
	ngal::Buffer* src, ngal::Buffer* dest, uint32_t size)
{
	m_recorded_commands.push_back(new Commands::CopyBuffer(
		this,
		static_cast<Buffer*>(src),
		static_cast<Buffer*>(dest),
		size
	));
}

void CommandBuffer::bind_index_buffer(
	ngal::Buffer* index_buffer, ngal::IndexType type, uint32_t offset)
{
	m_recorded_commands.push_back(new Commands::BindIndexBuffer(
		this,
		static_cast<Buffer*>(index_buffer),
		type,
		offset
	));
}

void CommandBuffer::bind_vertex_buffer(
	ngal::Buffer* vertex_buffer, uint32_t offset)
{
	m_recorded_commands.push_back(new Commands::BindVertexBuffer(
		this,
		static_cast<Buffer*>(vertex_buffer),
		offset
	));
}

void CommandBuffer::bind_descriptor_sets(
	ngal::Pipeline* pipeline, size_t count, ngal::DescriptorSet** sets)
{
	m_recorded_commands.push_back(new Commands::BindDescriptorSets(
		this,
		static_cast<Pipeline*>(pipeline),
		count,
		sets
	));
}

void CommandBuffer::set_viewport(ngal::Viewport viewport)
{
	m_recorded_commands.push_back(new Commands::SetViewport(this, viewport));
}

void CommandBuffer::set_scissor(ngal::Rect2D scissor)
{
	m_recorded_commands.push_back(new Commands::SetScissor(this, scissor));
}

void CommandBuffer::draw(
	uint32_t vertex_count,
	uint32_t instance_count,
	uint32_t first_vertex,
	uint32_t first_instance)
{
	m_recorded_commands.push_back(new Commands::Draw(
		this,
		vertex_count,
		instance_count,
		first_vertex,
		first_instance
	));
}

void CommandBuffer::draw_indexed(
	uint32_t index_count,
	uint32_t instance_count,
	uint32_t first_index,
	uint32_t vertex_offset,
	uint32_t first_instance)
{
	m_recorded_commands.push_back(new Commands::DrawIndexed(
		this,
		index_count,
		instance_count,
		first_index,
		vertex_offset,
		first_instance
	));
}

}}
