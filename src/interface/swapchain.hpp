#pragma once

#include "types.hpp"
#include "window.hpp"
#include "image.hpp"

namespace ngal {

class CommandBuffer;
class RenderPass;

class Swapchain {
public:
	struct CreateInfo {
		Window* window;
	};

	virtual ~Swapchain() {}

	virtual Extent extent() const = 0;
	virtual uint32_t images_count() const = 0;

	virtual void create_framebuffers(RenderPass* render_pass, Image* depth_image) = 0;
	virtual void destroy_framebuffers() = 0;

	virtual bool acquire_next_image() = 0;
	virtual void draw(CommandBuffer* commands) = 0;
	virtual bool present() = 0;

	virtual uint32_t current_image_index() const = 0;
};

}
