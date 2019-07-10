#pragma once

#include "interface/instance.hpp"
#include "interface/window.hpp"

namespace ngal {

enum class DriverType {
	Vulkan,
	OpenGL
};

class DriverSelector {
public:
	DriverSelector(DriverType type);

	Window* create_window(const Window::CreateInfo& info);
	Instance* create_instance(const Instance::CreateInfo& info);

private:
	DriverType m_type;
};

}
