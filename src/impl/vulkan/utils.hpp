#pragma once

#include <vulkan/vulkan.h>

#include "interface/types.hpp"

namespace ngal::vulkan::utils {

VkFormat get_vk_format(Format format) noexcept;

}
