#pragma once

#include <vulkan/vulkan.h>

#include "interface/render_pass.hpp"
#include "device.hpp"

namespace ngal_impl {
namespace vulkan {

class RenderPass : public ngal::RenderPass {
public:
	RenderPass(Device* device, CreateInfo info);
	~RenderPass();

	VkRenderPass vk_object() const { return m_render_pass; }

private:
	Device* p_device;
	VkRenderPass m_render_pass;
};

}}
