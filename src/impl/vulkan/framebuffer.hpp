#include <vulkan/vulkan.hpp>
#include "interface/framebuffer.hpp"

namespace ngal_impl {
namespace vulkan {

class Device;

class Framebuffer : public ngal::Framebuffer {
public:
	Framebuffer(Device* device, const CreateInfo& info);
	~Framebuffer();

	VkFramebuffer vk_object(size_t i = 0) const { return m_framebuffers[i]; }

private:
	VkFramebuffer create_framebuffers(const CreateInfo& info);

private:
	Device* p_device;
	VkDevice m_vk_device;
	size_t m_buffers_count;

	std::vector<VkFramebuffer> m_framebuffers;
};

}}
