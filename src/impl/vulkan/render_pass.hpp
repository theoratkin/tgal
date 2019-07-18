#pragma once

#include <vector>
#include <vulkan/vulkan.h>

#include "interface/render_pass.hpp"
#include "device.hpp"
#include "image.hpp"

namespace ngal_impl {
namespace vulkan {

class RenderPass : public ngal::RenderPass {
public:
	RenderPass(Device* device, CreateInfo info);
	~RenderPass();

	VkRenderPass vk_object() const { return m_render_pass; }

	std::vector<const ImageImpl*> attachments() const
	{ return m_attachments; };

private:
	Device* p_device;
	VkRenderPass m_render_pass;

	std::vector<const ImageImpl*> m_attachments;
};

}}
