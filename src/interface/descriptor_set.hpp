#pragma once

#include <vector>
#include "buffer.hpp"
#include "image.hpp"
#include "swapchain.hpp"
#include "descriptor_set_layout.hpp"

namespace ngal {

struct DescriptorBufferInfo {
	Buffer* buffer;
	uint32_t offset;
	uint32_t range;

	DescriptorBufferInfo(Buffer* buffer, uint32_t offset, uint32_t range)
		: buffer(buffer), offset(offset), range(range) {}
};

struct DescriptorImageInfo {
	Image* image;

	DescriptorImageInfo(Image* image) : image(image) {}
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
		DescriptorSetLayout* layout;
		std::vector<DescriptorWrite> writes;
		Swapchain* swapchain = nullptr;
	};

	virtual ~DescriptorSet() {}
};

}
