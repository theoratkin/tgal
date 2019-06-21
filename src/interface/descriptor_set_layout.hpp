#pragma once

#include <vector>
#include "shader.hpp"

namespace ngal {

enum DescriptorType {
    Sampler = 0,
    CombinedImageSampler = 1,
    SampledImage = 2,
    StorageImage = 3,
    UniformTexelBuffer = 4,
    StorageTexelBuffer = 5,
    UniformBuffer = 6,
    StorageBuffer = 7,
    UniformBufferDynamic = 8,
    StorageBufferDynamic = 9,
    InputAttachment = 10,
    InlineUniformBlockExt = 1000138000,
    AccelerationStructureNV = 1000165000
};

struct Descriptor {
	uint32_t binding;
	uint32_t count;
	DescriptorType type;
	ShaderStage::Stage stages;

	Descriptor() {}
	Descriptor(
		uint32_t binding,
		uint32_t count,
		DescriptorType type,
		ShaderStage::Stage stages
	) :
		binding(binding),
		count(count),
		type(type),
		stages(stages)
	{}
};

struct IDescriptorSetLayout {
	struct CreateInfo {
		std::vector<Descriptor> descriptors;
	};

	virtual ~IDescriptorSetLayout() {}

	virtual uint32_t descriptors_count() const = 0;
	virtual Descriptor descriptor(uint32_t index) const = 0;
};

}
