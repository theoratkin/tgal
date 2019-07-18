#include "framebuffer.hpp"
#include "render_pass.hpp"

namespace ngal_impl {
namespace vulkan {

Framebuffer::Framebuffer(Device* device, const CreateInfo& info)
	:
	p_device(device),
	m_vk_device(device->vk_object()),
	m_buffers_count(info.count)
{
	m_framebuffers.resize(m_buffers_count);
	create_framebuffers(info);
}

Framebuffer::~Framebuffer()
{
	for (auto& framebuffer : m_framebuffers) {
		vkDestroyFramebuffer(m_vk_device, framebuffer, nullptr);
	}
}

VkFramebuffer Framebuffer::create_framebuffers(const CreateInfo& info)
{
	auto render_pass = static_cast<RenderPass*>(info.render_pass);

	for (size_t i = 0; i < m_buffers_count; ++i) {

		std::vector<VkImageView> attachments;
		for (auto attachment : render_pass->attachments()) {
			attachments.push_back(attachment->vk_image_view(i));
		}

		VkFramebufferCreateInfo framebuffer_info = {};
		framebuffer_info.sType = VK_STRUCTURE_TYPE_FRAMEBUFFER_CREATE_INFO;
		framebuffer_info.renderPass = render_pass->vk_object();
		framebuffer_info.attachmentCount = attachments.size();
		framebuffer_info.pAttachments = attachments.data();
		framebuffer_info.width = info.width;
		framebuffer_info.height = info.height;
		framebuffer_info.layers = 1;

		int res = vkCreateFramebuffer(
			m_vk_device,
			&framebuffer_info,
			nullptr, &m_framebuffers[i]
		);
		if (res != VK_SUCCESS) {
			throw std::runtime_error("Failed to create framebuffer!");
		}
	}
}

}}
