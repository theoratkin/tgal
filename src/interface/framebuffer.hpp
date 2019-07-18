#pragma once

#include "render_pass.hpp"

namespace ngal {

// Represents a single or multiple identical frambuffers.
class Framebuffer {
public:
	struct CreateInfo {
		RenderPass* render_pass;
		uint32_t width, height;
		size_t count;
	};

	virtual ~Framebuffer() {}
};

}
