#pragma once

#include "opengl.h"
#include "interface/swapchain.hpp"

namespace ngal_impl {
namespace opengl {

class Window;

class Swapchain : public ngal::Swapchain {
public:
	Swapchain(const CreateInfo& info);
	~Swapchain();

	//! Presents image.
	virtual const ngal::Image* image() const override { return nullptr; }
	virtual ngal::Extent extent() const override
	{
		GLint dims[4] = {0};
		glGetIntegerv(GL_VIEWPORT, dims);
		GLint w = dims[2];
		GLint h = dims[3];
		return ngal::Extent(1680, 1050);
	}
	virtual uint32_t images_count() const override { return 1; }

	virtual bool acquire_next_image() override { return true; }
	virtual void draw(ngal::CommandBuffer* commands) override;
	virtual bool present() override;

	virtual uint32_t current_image_index() const override
	{ return 0; }

	virtual void recreate() override {} 

#if 0
	//! Set FPS limit (0 for unlimited).
	virtual void set_fps_limit(float limit) override { m_fps_limit = limit; };
	//! Returns current FPS limit (0 for unlimited).
	virtual float fps_limit() const noexcept override { return m_fps_limit; }
	//! Returns current FPS.
	virtual float fps() const noexcept override { return 0; }

	//! Returns delta time.
	virtual float delta() const noexcept override { return m_delta; }

	virtual int width() const noexcept override { return 0; }
	virtual int height() const noexcept override { return 0; }
#endif

private:
	Window* p_window;
	float m_fps_limit = 0;
	float m_delta = 0;
};

}}
