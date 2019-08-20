#pragma once

#include "swapchain.hpp"

namespace ngal {

class RenderPass;

// Represents a single or multiple identical frambuffers.
class Framebuffer {
public:
	struct CreateInfo {
		RenderPass* render_pass;
		uint32_t width, height;
		Swapchain* swapchain = nullptr;
	};

	virtual ~Framebuffer() {}
};

}
