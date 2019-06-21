#pragma once

#include "types.hpp"
#include "window.hpp"

namespace ngal {

class ICommandBuffer;
class IRenderPass;

class ISwapchain {
public:
	struct CreateInfo {
		IWindow* window;
	};

	virtual ~ISwapchain() {}

	virtual Extent extent() const = 0;
	virtual uint32_t images_count() const = 0;

	virtual void create_framebuffers(IRenderPass* render_pass) = 0;
	virtual void destroy_framebuffers() = 0;

	virtual bool acquire_next_image() = 0;
	virtual void draw(ICommandBuffer* commands) = 0;
	virtual bool present() = 0;

	virtual uint32_t current_image_index() const = 0;
};

}
