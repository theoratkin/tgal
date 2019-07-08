#pragma once

namespace ngal {

class Swapchain;

class RenderPass {
public:
	struct CreateInfo {
		Swapchain* swapchain;
	};

	virtual ~RenderPass() {}
};

}
