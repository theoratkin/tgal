#pragma once

#include <SDL2/SDL.h>
#include <vulkan/vulkan.h>

#include "interface/window.hpp"

namespace ngal {
namespace vulkan {

class Window : public IWindow {
public:
	SDL_Window* window;
	VkSurfaceKHR surface;

	Window(const IWindow::CreateInfo& info);
	~Window();

	void create_surface(const VkInstance& instance);

	void destroy_surface();

private:
	void print_sdl_info();
	SDL_Window* initialize_sdl(const IWindow::CreateInfo& info);

private:
	VkInstance m_instance;
};

}}
