#include <iostream>
#include <stdexcept>

#include "driver_selector.hpp"

#include "impl/vulkan/instance.hpp"
#include "impl/vulkan/window.hpp"

namespace ngal {

DriverSelector::DriverSelector(DriverType type)
	: m_type(type)
{
}

void DriverSelector::set_driver(DriverType type)
{
	m_type = type;
}

Window* DriverSelector::create_window(
	const Window::CreateInfo& info) const
{
	switch (m_type) {
		case DriverType::Vulkan:
			return new ngal_impl::vulkan::Window(info);
		case DriverType::OpenGL:
			std::cerr << "OpenGL backend not currently supported\n";
			return nullptr;
	}

	throw std::runtime_error("Unknow backend selected.");
}

Instance* DriverSelector::create_instance(
	const Instance::CreateInfo& info) const
{
	Instance* instance;
	switch (m_type) {
		case DriverType::Vulkan:
			instance = new ngal_impl::vulkan::Instance();
			instance->initialize(info);
			return instance;
		case DriverType::OpenGL:
			std::cerr << "OpenGL backend not currently supported\n";
			return nullptr;
	}

	throw std::runtime_error("Unknow backend selected.");
}

}
