#pragma once

#include "../version.hpp"

#include "window.hpp"
#include "physical_device.hpp"

namespace ngal {

class IInstance {
public:
	struct CreateInfo {
		// App info.
		const char* application_name;
		Version     application_version;
		const char* engine_name;
		Version     engine_version;

		// Window info.
		IWindow::CreateInfo window;
	};

	virtual ~IInstance() {}

	virtual bool initialize(const CreateInfo& info) = 0;
	virtual IPhysicalDevice* pick_physical_device() = 0;

	virtual IWindow* window() const = 0;
};

}
