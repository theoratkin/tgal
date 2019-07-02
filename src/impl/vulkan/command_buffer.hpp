#pragma once

#include <vector>

#include "interface/command_buffer.hpp"
#include "device.hpp"

namespace ngal {
namespace vulkan {

class CommandBuffer : public ICommandBuffer {
public:
	CommandBuffer(
		Device* device,
		const CreateInfo& info,
		const VkCommandPool& pool
	);
	~CommandBuffer();

	virtual void begin() override;
	virtual void end() override;

	virtual void begin_render_pass(const RenderPassInfo& info) override;
	virtual void end_render_pass() override;

	virtual void bind_pipeline(IPipeline* pipeline) override;

	virtual void copy_buffer(IBuffer* src, IBuffer* dest, uint32_t size) override;

	virtual void bind_index_buffer(
			IBuffer* index_buffer, IndexType type, uint32_t offset) override;

	virtual void bind_vertex_buffer(
			IBuffer* vertex_buffer, uint32_t offset) override;

	virtual void bind_descriptor_sets(
		IPipeline* pipeline, size_t count, IDescriptorSet** sets) override;

	virtual void set_viewport(Viewport viewport) override;
	virtual void set_scissor(Rect2D scissor) override;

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
