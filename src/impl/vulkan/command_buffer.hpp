#pragma once

#include <vector>

#include "interface/command_buffer.hpp"
#include "device.hpp"

namespace ngal_impl {
namespace vulkan {

class CommandBuffer : public ngal::CommandBuffer {
public:
	CommandBuffer(
		Device* device,
		const CreateInfo& info,
		const VkCommandPool& pool
	);
	~CommandBuffer();

	virtual void begin() override;
	virtual void end() override;

	virtual void begin_render_pass(const ngal::RenderPassInfo& info) override;
	virtual void end_render_pass() override;

	virtual void bind_pipeline(ngal::Pipeline* pipeline) override;

	virtual void copy_buffer(
		ngal::Buffer* src, ngal::Buffer* dest, uint32_t size) override;

	virtual void bind_index_buffer(
		ngal::Buffer* index_buffer, ngal::IndexType type, uint32_t offset) override;

	virtual void bind_vertex_buffer(
		ngal::Buffer* vertex_buffer, uint32_t offset) override;

	virtual void bind_descriptor_sets(
		ngal::Pipeline* pipeline, size_t count, ngal::DescriptorSet** sets) override;

	virtual void set_viewport(ngal::Viewport viewport) override;
	virtual void set_scissor(ngal::Rect2D scissor) override;

	virtual void draw(
		uint32_t vertex_count,
		uint32_t instance_count,
		uint32_t first_vertex,
		uint32_t first_instance
	) override;

	virtual void draw_indexed(
		uint32_t index_count,
		uint32_t instance_count,
		uint32_t first_index,
		uint32_t vertex_offset,
		uint32_t first_instance
	) override;

	VkCommandBuffer vk_object(uint32_t index = 0) const { return m_buffers[index]; }

private:
	void allocate_buffers();
	void create_buffer(VkCommandBuffer* buffer);

private:
	Device* p_device;
	VkDevice m_vk_device;
	VkCommandPool m_pool;
	std::vector<VkCommandBuffer> m_buffers;
	bool m_one_time;
};

}}
