#pragma once

namespace ngal {

class ISwapchain;

class IRenderPass {
public:
	struct CreateInfo {
		ISwapchain* swapchain;
	};

	virtual ~IRenderPass() {}
};

}
