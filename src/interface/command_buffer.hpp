#pragma once

#include "pipeline.hpp"
#include "types.hpp"
#include "buffer.hpp"
#include "descriptor_set.hpp"

namespace ngal {

class ISwapchain;

struct RenderPassInfo {
	IRenderPass* render_pass;
	ISwapchain* swapchain;
	Color clear_color;
};

enum class IndexType { UInt16, UInt32 };

// Manage a buffer or multiple identical buffers.
class ICommandBuffer {
public:
	struct CreateInfo {
		uint32_t count;
		bool one_time = false;
	};

	virtual ~ICommandBuffer() {}

	virtual void begin() = 0;
	virtual void end() = 0;

	virtual void begin_render_pass(const RenderPassInfo& info) = 0;
	virtual void end_render_pass() = 0;

	virtual void bind_pipeline(IPipeline* pipeline) = 0;

	virtual void copy_buffer(IBuffer* src, IBuffer* dest, uint32_t size) = 0;

	virtual void bind_index_buffer(
		IBuffer* index_buffer, IndexType type, uint32_t offset) = 0;

	virtual void bind_vertex_buffer(
		IBuffer* vertex_buffer, uint32_t offset) = 0;

	virtual void bind_descriptor_sets(
		IPipeline* pipeline, size_t count, IDescriptorSet** sets) = 0;

	virtual void set_viewport(Viewport viewport) = 0;
	virtual void set_scissor(Rect2D scissor) = 0;

	virtual void draw(
		uint32_t vertex_count,
		uint32_t instance_count,
		uint32_t first_vertex,
		uint32_t first_instance
	) = 0;

	virtual void draw_indexed(
		uint32_t index_count,
		uint32_t instance_count,
		uint32_t first_index,
		uint32_t vertex_offset,
		uint32_t first_instance
	) = 0;
};

}
