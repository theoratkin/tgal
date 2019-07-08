#pragma once

#include <vulkan/vulkan.h>

#include "interface/types.hpp"

namespace ngal_impl {
namespace vulkan {
namespace utils {

VkFormat get_vk_format(ngal::Format format) noexcept;

}}}
