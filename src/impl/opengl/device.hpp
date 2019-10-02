#pragma once

#include "interface/device.hpp"

namespace ngal_impl {
namespace opengl {

class Device : public ngal::Device {
public:
	Device();

	/* Creation methods */

	virtual ngal::Swapchain* create_swapchain(
		const ngal::Swapchain::CreateInfo& info) override;

	virtual ngal::ShaderModule* create_shader_module(
		const ngal::ShaderModule::CreateInfo& info) override;

	virtual ngal::RenderPass* create_render_pass(
		const ngal::RenderPass::CreateInfo& info) override { return nullptr; }

	virtual ngal::Framebuffer* create_framebuffer(
		const ngal::Framebuffer::CreateInfo& info) override { return nullptr; }

	virtual ngal::DescriptorSetLayout* create_descriptor_set_layout(
		const ngal::DescriptorSetLayout::CreateInfo& info) override;

	virtual ngal::DescriptorSet* create_descriptor_set(
		const ngal::DescriptorSet::CreateInfo& info) override;

	virtual ngal::Pipeline* create_pipeline(
		const ngal::Pipeline::CreateInfo& info) override;

	virtual ngal::CommandBuffer* create_command_buffer(
		const ngal::CommandBuffer::CreateInfo& info) override;

	virtual ngal::Buffer* create_buffer(
		const ngal::Buffer::CreateInfo& info) override;

	virtual ngal::Image* create_image(
		const ngal::Image::CreateInfo& info) override;

	virtual void wait_idle() override {}

	virtual void submit_single_time_commands(
		ngal::CommandBuffer* buffer) override { }
};

}}
