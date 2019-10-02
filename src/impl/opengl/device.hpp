#pragma once

#include "interface/device.hpp"

namespace ngal {
namespace opengl {

class Device : public ngal::Device {
public:
	Device();

	/* Creation methods */

	virtual ngal::Swapchain* create_swapchain(
		const Swapchain::CreateInfo& info) override;

	virtual ngal::ShaderModule* create_shader_module(
		const ShaderModule::CreateInfo& info) override;

	virtual ngal::RenderPass* create_render_pass(
		const RenderPass::CreateInfo& info) override { return nullptr; }

	virtual ngal::Framebuffer* create_framebuffer(
		const Framebuffer::CreateInfo& info) override { return nullptr; }

	virtual ngal::DescriptorSetLayout* create_descriptor_set_layout(
		const DescriptorSetLayout::CreateInfo& info) override;

	virtual ngal::DescriptorSet* create_descriptor_set(
		const DescriptorSet::CreateInfo& info) override;

	virtual ngal::Pipeline* create_pipeline(
		const Pipeline::CreateInfo& info) override;

	virtual ngal::CommandBuffer* create_command_buffer(
		const CommandBuffer::CreateInfo& info) override;

	virtual ngal::Buffer* create_buffer(
		const Buffer::CreateInfo& info) override;

	virtual ngal::Image* create_image(
		const Image::CreateInfo& info) override;

	virtual void wait_idle() override {}

	virtual void submit_single_time_commands(
		ngal::CommandBuffer* buffer) override { }
};

}}
