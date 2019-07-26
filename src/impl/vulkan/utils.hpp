#pragma once

#include <vulkan/vulkan.h>
#include "vk_mem_alloc.h"

#include "interface/types.hpp"

namespace ngal_impl {
namespace vulkan {
namespace utils {

VkFormat get_vk_format(ngal::Format format) noexcept;

VmaMemoryUsage get_vma_memory_usage(ngal::MemoryAccess access) noexcept;

}}}
