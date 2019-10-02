#pragma once

#include "interface/command_buffer.hpp"

namespace ngal_impl {
namespace opengl {

class Pipeline;

class CommandBuffer : public ngal::CommandBuffer {
public:
	struct Command {
		virtual ~Command() {}
		virtual void execute() = 0;
	};

	~CommandBuffer();

	virtual void begin() override;
	virtual void end() override;

	virtual void begin_render_pass(const ngal::RenderPass::BeginInfo& info) override;
	virtual void end_render_pass() override;

	virtual void bind_pipeline(ngal::Pipeline* pipeline) override;

	virtual void bind_index_buffer(ngal::Buffer* buffer, ngal::IndexType type) override;

	virtual void bind_vertex_buffers(
		uint32_t first_binding,
		uint32_t binding_count,
		ngal::Buffer* buffer
	) override;

	virtual void bind_descriptor_sets(
		uint32_t first_set, size_t count, ngal::DescriptorSet* sets) override;

	virtual void set_viewport(ngal::Viewport viewport) override { }
	virtual void set_scissor(ngal::Rect2D scissor) override { }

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

	void execute();

	void set_current_pipeline(Pipeline* pipeline) noexcept { p_current_pipeline = pipeline; }
	Pipeline* current_pipeline() const noexcept { return p_current_pipeline; }

private:
	Pipeline* p_current_pipeline;
	std::vector<Command*> m_recorded_commands;
};

}}
