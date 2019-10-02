#pragma once

#include "interface/physical_device.hpp"
#include "interface/device.hpp"

namespace ngal_impl {
namespace opengl {

class PhysicalDevice : public ngal::PhysicalDevice {
public:
	virtual ngal::Device* create_device() override;
	virtual const char* name() const noexcept override
	{ return "Default"; }
};
	
}}
