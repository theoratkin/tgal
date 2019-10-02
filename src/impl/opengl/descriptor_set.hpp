#pragma once

#include "interface/descriptor_set.hpp"

namespace ngal_impl {
namespace opengl {

struct DescriptorSet : public ngal::DescriptorSet {
	DescriptorSet(const CreateInfo& info)
		: m_info(info) {}

	const std::vector<ngal::DescriptorWrite>& writes() const
	{ return m_info.writes; }

private:
	CreateInfo m_info;
};

}}
