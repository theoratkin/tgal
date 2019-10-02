#pragma once

#include <SDL2/SDL.h>
#include "interface/instance.hpp"

namespace ngal_impl {
namespace opengl {

class Device;
class Window;
class PhysicalDevice;

class Instance : public ngal::Instance {
public:
	Instance(const CreateInfo& info);
	~Instance();

	virtual ngal::PhysicalDevice* pick_physical_device() override;

	virtual ngal::Window* window() const override;

private:
	void set_gl_attributes();
	void init_gl_context();

private:
	SDL_GLContext m_context;
	Window* p_window;
	PhysicalDevice* p_physical_device;
};

}}
