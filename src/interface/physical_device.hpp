#pragma once

#include "device.hpp"

namespace ngal {

class IPhysicalDevice {
public:
	virtual ~IPhysicalDevice() {}
	virtual IDevice* create_device() = 0;
	virtual const char* name() const = 0; 
};

}
