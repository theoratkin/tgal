#pragma once

#include <vulkan/vulkan.h>

#include "interface/types.hpp"

namespace ngal {
namespace vulkan {
namespace utils {

VkFormat get_vk_format(Format format) noexcept;

}}}
