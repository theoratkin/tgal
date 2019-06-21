#pragma once

#include "render_pass.hpp"

namespace ngal {

// Represents a single or multiple identical frambuffers.
class IFramebuffer {
public:
	struct CreateInfo {
		IRenderPass* render_pass;
		uint32_t width, height;
	};

	virtual ~IFramebuffer() {}
};

}
