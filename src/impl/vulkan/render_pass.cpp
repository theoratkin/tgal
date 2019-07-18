#include <iostream>
#include "render_pass.hpp"
#include "utils.hpp"

namespace ngal_impl {
namespace vulkan {

RenderPass::RenderPass(Device* device, CreateInfo info)
	: p_device(device)
{
	// Create attachments.
	std::vector<VkAttachmentDescription> attachments;
	std::vector<VkAttachmentReference> color_attachments_ref;
	bool has_depth_attachment;
	VkAttachmentReference depth_attachment_ref = {};

	for (size_t i = 0; i < info.attachments.size(); ++i) {
		auto image = dynamic_cast<const ImageImpl*>(info.attachments[i]);
		m_attachments.push_back(image);

		bool depth_stencil
			= image->usage() == ngal::ImageUsage::DepthStencilAttachment;

		VkAttachmentDescription attachment_desc = {};
		attachment_desc.format = image->vk_format();
		attachment_desc.samples = VK_SAMPLE_COUNT_1_BIT;
		attachment_desc.loadOp = VK_ATTACHMENT_LOAD_OP_CLEAR;

		attachment_desc.storeOp = VK_ATTACHMENT_STORE_OP_STORE;
		if (depth_stencil)
			attachment_desc.storeOp = VK_ATTACHMENT_STORE_OP_DONT_CARE;

		attachment_desc.stencilLoadOp = VK_ATTACHMENT_LOAD_OP_DONT_CARE;
		attachment_desc.stencilStoreOp = VK_ATTACHMENT_STORE_OP_DONT_CARE;
		attachment_desc.initialLayout = VK_IMAGE_LAYOUT_UNDEFINED;

		attachment_desc.finalLayout = VK_IMAGE_LAYOUT_PRESENT_SRC_KHR;
		if (depth_stencil)
			attachment_desc.finalLayout = VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL;

		attachments.push_back(attachment_desc);

		if (depth_stencil)
		{
			depth_attachment_ref.attachment = i;
			depth_attachment_ref.layout = VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL;
			has_depth_attachment = true;
		}
		else
		{
			VkAttachmentReference color_attachment_ref = {};
			color_attachment_ref.attachment = i;
			color_attachment_ref.layout = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL;
			color_attachments_ref.push_back(color_attachment_ref);
		}
	}

	// Subpass.
	VkSubpassDescription subpass = {};
	subpass.pipelineBindPoint = VK_PIPELINE_BIND_POINT_GRAPHICS;
	subpass.colorAttachmentCount = color_attachments_ref.size();
	subpass.pColorAttachments = color_attachments_ref.data();
	if (has_depth_attachment)
		subpass.pDepthStencilAttachment = &depth_attachment_ref;

	// Dependency.
	VkSubpassDependency dependency = {};
	dependency.srcSubpass = VK_SUBPASS_EXTERNAL;
	dependency.dstSubpass = 0;
	dependency.srcStageMask = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT;
	dependency.srcAccessMask = 0;
	dependency.dstStageMask = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT;
	dependency.dstAccessMask =
		VK_ACCESS_COLOR_ATTACHMENT_READ_BIT |
		VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT;

	// Render pass.
	VkRenderPassCreateInfo render_pass_info = {};
	render_pass_info.sType = VK_STRUCTURE_TYPE_RENDER_PASS_CREATE_INFO;
	render_pass_info.attachmentCount = attachments.size();
	render_pass_info.pAttachments = attachments.data();
	render_pass_info.subpassCount = 1;
	render_pass_info.pSubpasses = &subpass;
	render_pass_info.dependencyCount = 1;
	render_pass_info.pDependencies = &dependency;

	// Creating the render pass.
	int res = vkCreateRenderPass(
		device->vk_object(),
		&render_pass_info,
		nullptr,
		&m_render_pass
	);

	if (res != VK_SUCCESS) {
		throw std::runtime_error("Failed to create render pass!");
	}
}

RenderPass::~RenderPass()
{
	vkDestroyRenderPass(p_device->vk_object(), m_render_pass, nullptr);
}

}}
