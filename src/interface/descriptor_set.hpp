#pragma once

#include <vector>
#include "buffer.hpp"
#include "image.hpp"

namespace ngal {

struct DescriptorBufferInfo {
	ngal::Buffer* buffer;
	uint32_t offset;
	uint32_t range;

	DescriptorBufferInfo(ngal::Buffer* buffer, uint32_t offset, uint32_t range)
		: buffer(buffer), offset(offset), range(range) {}
};

struct DescriptorImageInfo {
	ngal::Image* image;
};

struct DescriptorWrite {
	DescriptorBufferInfo* buffer_info = nullptr;
	DescriptorImageInfo* image_info = nullptr;

	DescriptorWrite(DescriptorBufferInfo& buffer_info)
		: buffer_info(&buffer_info) {}
	DescriptorWrite(DescriptorImageInfo& image_info)
		: image_info(&image_info) {}
};

struct DescriptorSet {
	struct CreateInfo {
		std::vector<DescriptorWrite> writes;
	};

	virtual ~DescriptorSet() {}
};

}
