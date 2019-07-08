#pragma once

#include "descriptor_set_layout.hpp"
#include "descriptor_set.hpp"

namespace ngal {

struct DescriptorPool {
	struct CreateInfo {
		DescriptorSetLayout* layout;
		uint32_t count;
	};

	virtual ~DescriptorPool() {}

	virtual DescriptorSet* create_descriptor_set(
		const DescriptorSet::CreateInfo& info) = 0;
};

}
