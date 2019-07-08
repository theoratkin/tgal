#include "framebuffer.hpp"

namespace ngal_impl {
namespace vulkan {

Framebuffer::Framebuffer(Device* device, const CreateInfo& info)
{
}

Framebuffer::~Framebuffer()
{
}

VkFramebuffer Framebuffer::create_framebuffer(const CreateInfo& info)
{
#if 0
	VkImageView attachments[] = { m_image_views[i] };
	VkFramebufferCreateInfo framebuffer_info = {};
	framebuffer_info.sType = VK_STRUCTURE_TYPE_FRAMEBUFFER_CREATE_INFO;
	framebuffer_info.renderPass
		= static_cast<RenderPass*>(info.render_pass)->vk_object();
	framebuffer_info.attachmentCount = 1;
	framebuffer_info.pAttachments = attachments;
	framebuffer_info.width = info.width;
	framebuffer_info.height = info.height;
	framebuffer_info.layers = 1;

	VkFramebuffer framebuffer;
	int res = vkCreateFramebuffer(
		m_vk_device(),
		&framebuffer_info,
		nullptr, &framebuffer
	);
	if (res != VK_SUCCESS) {
		throw std::runtime_error("Failed to create framebuffer!");
	}

	return framebuffer;
#endif
}

}}
