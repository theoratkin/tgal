#pragma once

#include "format.hpp"
#include "image.hpp"

namespace ngal {

class Swapchain;

class RenderPass {
public:
	struct CreateInfo {
		std::vector<const Image*> attachments;
	};

	virtual ~RenderPass() {}
};

}
