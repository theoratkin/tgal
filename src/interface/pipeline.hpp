#pragma once

#include <vector>

#include "types.hpp"
#include "shader.hpp"
#include "swapchain.hpp"
#include "descriptor_set_layout.hpp"
#include "render_pass.hpp"

namespace ngal {

struct VertexInput {
	enum class Rate { Vertex, Instance };

	struct BindingDesc {
		uint32_t binding;
		uint32_t stride;
		Rate rate;

		BindingDesc() {}
		BindingDesc(uint32_t binding, uint32_t stride, Rate rate)
			: binding(binding), stride(stride), rate(rate) {}
	};

	struct AttributeDesc {
		uint32_t binding;
		uint32_t location;
		Format format;
		uint32_t offset;

		AttributeDesc() {}
		AttributeDesc(
			uint32_t binding,
			uint32_t loc,
			Format format,
			uint32_t offset
		) :
			binding(binding),
			location(loc),
			format(format),
			offset(offset)
		{}
	};

	std::vector<BindingDesc> bindings;
	std::vector<AttributeDesc> attributes;
};

enum class PrimitiveTopology {
	PointList,

	LineList,
	LineStrip,

	TriangleList,
	TriangleStrip,
	TriangleFan,

	LineListAdj,
	LineStripAdj,
	TriangleListAdj,
	TriangleStripAdj,

	PatchList
};

struct InputAssembly {
	PrimitiveTopology topology;
	bool primitive_restart;

	InputAssembly() {}
	InputAssembly(PrimitiveTopology topology, bool primitive_restart)
		: topology(topology), primitive_restart(primitive_restart) {}
};

struct Rasterization {

	enum class PolygonMode { Fill, Line, Point };
	enum class CullMode {
		None = 0,
		Back = 0x00000001,
		Front = 0x00000002,
		BackAndFront = 0x00000003
	};

	PolygonMode polygon_mode;
	CullMode cull_mode;
	float line_width = 1.0f;
};

struct PipelineLayout {
	IDescriptorSetLayout* layout;
};

class IPipeline {
public:
	struct CreateInfo {
		// Shader stages.
		std::vector<ShaderStage> stages;
		// Vertex input.
		VertexInput vertex_input;
		// Input assembly.
		InputAssembly input_assembly;
		// Viewport.
		Viewport viewport;
		// Scissors.
		Rect2D scissor;
		// Rasterization.
		Rasterization rasterization;
		// Pipeline layout.
		PipelineLayout layout;
		// Render pass.
		IRenderPass* render_pass;

		CreateInfo() {}
	};

	virtual ~IPipeline() {}
};

}
