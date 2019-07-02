#pragma once

#include <SDL2/SDL.h>

#include "swapchain.hpp"
#include "shader.hpp"
#include "window.hpp"
#include "pipeline.hpp"
#include "command_buffer.hpp"
#include "descriptor_set_layout.hpp"
#include "descriptor_pool.hpp"
#include "image.hpp"
#include "framebuffer.hpp"

namespace ngal {

/*! \brief Interface for logical devices.
 * 
 * Logical device represents a subset of physical device with its own features,
 * extensions, queue families and validation layers. It is a context in which
 * rendering pipelines operate.
 *
 * This is an API-agnostic interface.
 */
class IDevice {
public:
	virtual ~IDevice() {}

	virtual ISwapchain* create_swapchain(
		const ISwapchain::CreateInfo& info) = 0;
	
	virtual IShaderModule* create_shader_module(
		const IShaderModule::CreateInfo& info) = 0;

	virtual IRenderPass* create_render_pass(
		const IRenderPass::CreateInfo& info) = 0;

	virtual IFramebuffer* create_framebuffer(
		const IFramebuffer::CreateInfo& info) = 0;

	virtual IDescriptorSetLayout* create_descriptor_set_layout(
		const IDescriptorSetLayout::CreateInfo& info) = 0;

	virtual IDescriptorPool* create_descriptor_pool(
		const IDescriptorPool::CreateInfo& info) = 0;

	virtual IPipeline* create_pipeline(
		const IPipeline::CreateInfo& info) = 0;

	virtual ICommandBuffer* create_command_buffer(
		const ICommandBuffer::CreateInfo& info) = 0;

	virtual IBuffer* create_buffer(
		const IBuffer::CreateInfo& info) = 0;

	virtual IImage* create_image(
		const IImage::CreateInfo& info) = 0;

#if 0
	virtual IImageView* create_image_view(
		const IImageView::CreateInfo& info) = 0;

	virtual ISampler* create_sampler(
		const ISampler::CreateInfo& info) = 0;
#endif

	/* Device methods */

	virtual void wait_idle() = 0;
	virtual void submit_single_time_commands(ICommandBuffer* buffer) = 0;
};

}
