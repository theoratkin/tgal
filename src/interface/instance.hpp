#pragma once

#include "../version.hpp"

#include "window.hpp"
#include "physical_device.hpp"

namespace ngal {

class Instance {
public:
	struct CreateInfo {
		// App info.
		const char* application_name;
		Version     application_version;
		const char* engine_name;
		Version     engine_version;

		// Window info.
		Window::CreateInfo window;
	};

	virtual ~Instance() {}

	virtual bool initialize(const CreateInfo& info) = 0;
	virtual PhysicalDevice* pick_physical_device() = 0;

	virtual Window* window() const = 0;
};

}
