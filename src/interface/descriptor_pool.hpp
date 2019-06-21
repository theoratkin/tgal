#pragma once

#include "descriptor_set_layout.hpp"
#include "descriptor_set.hpp"

namespace ngal {

struct IDescriptorPool {
	struct CreateInfo {
		IDescriptorSetLayout* layout;
		uint32_t count;
	};

	virtual ~IDescriptorPool() {}

	virtual IDescriptorSet* create_descriptor_set(
		const IDescriptorSet::CreateInfo& info) = 0;
};

}
