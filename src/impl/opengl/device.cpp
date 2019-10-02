#include "device.hpp"
#include "opengl.h"

#include "swapchain.hpp"
#include "pipeline.hpp"
#include "buffer.hpp"
#include "image.hpp"
#include "shader.hpp"
#include "command_buffer.hpp"
#include "descriptor_set_layout.hpp"
#include "descriptor_set.hpp"

namespace ngal {
namespace opengl {

Device::Device()
{
	glEnable(GL_DEPTH_TEST);
}

/* Creation methods */

ngal::Swapchain* Device::create_swapchain(const Swapchain::CreateInfo& info)
{
	return new Swapchain(info);
}

ngal::Buffer* Device::create_buffer(const Buffer::CreateInfo& info)
{
	return new Buffer(info);
}

ngal::Image* Device::create_image(
	const Image::CreateInfo& info)
{
	return new Image(info);
}

ngal::ShaderModule* Device::create_shader_module(const ShaderModule::CreateInfo& info)
{
	return new ShaderModule(info);
}

ngal::Pipeline* Device::create_pipeline(const Pipeline::CreateInfo& info)
{
	return new Pipeline(this, info);
}

ngal::DescriptorSetLayout* Device::create_descriptor_set_layout(
	const DescriptorSetLayout::CreateInfo& info)
{
	return new DescriptorSetLayout(info);
}

ngal::DescriptorSet* Device::create_descriptor_set(
	const DescriptorSet::CreateInfo& info)
{
	return new DescriptorSet(info);
}

ngal::CommandBuffer* Device::create_command_buffer(
	const CommandBuffer::CreateInfo& info)
{
	return new CommandBuffer();
}

}}
