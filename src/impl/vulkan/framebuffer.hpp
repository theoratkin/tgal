#include <vulkan/vulkan.hpp>
#include "interface/framebuffer.hpp"

namespace ngal {
namespace vulkan {

class Device;

class Framebuffer : public IFramebuffer {
public:
	Framebuffer(Device* device, const CreateInfo& info);
	~Framebuffer();

private:
	VkFramebuffer create_framebuffer(const CreateInfo& info);

private:
	Device* p_device;
	VkDevice m_vk_device;
};

}}
