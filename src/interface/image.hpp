#pragma once

#include "types.hpp"
#include "enum_flag_operators.hpp"

namespace ngal {

enum class ImageUsage {
    Sampled = 0x00000004,
    Storage = 0x00000008,
    ColorAttachment = 0x00000010,
    DepthStencilAttachment = 0x00000020,
    TransientAttachment = 0x00000040,
    InputAttachment = 0x00000080,
    ShadingRateImageNV = 0x00000100,
    FragmentDensityMap = 0x00000200
}; DEFINE_ENUM_FLAG_OPERATORS(ImageUsage)

class Image {
public:
	struct CreateInfo {
		uint32_t width;
		uint32_t height;
		Format format;
		const void* data;
		ImageUsage usage;
		MemoryAccess access;
	};

	virtual ~Image() {}

	virtual ImageUsage usage() const = 0;
};

}
