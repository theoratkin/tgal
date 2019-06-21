#pragma once

#include <vector>
#include "buffer.hpp"
#include "image.hpp"

namespace ngal {

struct DescriptorBufferInfo {
	IBuffer* buffer;
	uint32_t offset;
	uint32_t range;

	DescriptorBufferInfo(IBuffer* buffer, uint32_t offset, uint32_t range)
		: buffer(buffer), offset(offset), range(range) {}
};

struct DescriptorImageInfo {
	IImage* image;
};

struct DescriptorWrite {
	DescriptorBufferInfo* buffer_info = nullptr;
	DescriptorImageInfo* image_info = nullptr;

	DescriptorWrite(DescriptorBufferInfo& buffer_info)
		: buffer_info(&buffer_info) {}
	DescriptorWrite(DescriptorImageInfo& image_info)
		: image_info(&image_info) {}
};

struct IDescriptorSet {
	struct CreateInfo {
		std::vector<DescriptorWrite> writes;
	};

	virtual ~IDescriptorSet() {}
};

}
