#pragma once

#include "interface/device.hpp"

namespace tgal {
namespace opengl {

class Device : public tgal::Device {
public:
	Device();

	/* Creation methods */

	virtual tgal::Swapchain* create_swapchain(
		const Swapchain::CreateInfo& info) override;

	virtual tgal::ShaderModule* create_shader_module(
		const ShaderModule::CreateInfo& info) override;

	virtual tgal::RenderPass* create_render_pass(
		const RenderPass::CreateInfo& info) override { return nullptr; }

	virtual tgal::Framebuffer* create_framebuffer(
		const Framebuffer::CreateInfo& info) override { return nullptr; }

	virtual tgal::DescriptorSetLayout* create_descriptor_set_layout(
		const DescriptorSetLayout::CreateInfo& info) override;

	virtual tgal::DescriptorSet* create_descriptor_set(
		const DescriptorSet::CreateInfo& info) override;

	virtual tgal::Pipeline* create_pipeline(
		const Pipeline::CreateInfo& info) override;

	virtual tgal::CommandBuffer* create_command_buffer(
		const CommandBuffer::CreateInfo& info) override;

	virtual tgal::Buffer* create_buffer(
		const Buffer::CreateInfo& info) override;

	virtual tgal::Image* create_image(
		const Image::CreateInfo& info) override;

	virtual void wait_idle() override {}

	virtual void submit_single_time_commands(
		tgal::CommandBuffer* buffer) override { }

	virtual void draw(tgal::CommandBuffer* commands) override;
};

}}
