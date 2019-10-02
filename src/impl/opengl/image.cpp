#include "image.hpp"
#include "format.hpp"

namespace ngal_impl {
namespace opengl {

Image::Image(const CreateInfo& info)
{
	m_target = GL_TEXTURE_2D;

	// Creating new texture.
	glGenTextures(1, &m_texture_id);
	// Binding the texture.
	glBindTexture(m_target, m_texture_id);

	// Choosing format.
	FormatInfo format_info = get_format_info(info.format);
	GLint intern_format = format_info.intern_format;
	GLint format = format_info.format;

	// Loading texture.
	glTexImage2D(
		m_target,                // Target
		0,                       // Level
		intern_format,           // Internal format
		info.width, info.height, // Size
		0,                       // Border
		format,                  // Format
		GL_UNSIGNED_BYTE,        // Type
		info.pixels              // Pixel data
	);

	// Enable filtering.
	// TODO: Control it by a boolean.
#if 0
	glTexParameteri(m_target, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
	glTexParameteri(m_target, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
#else
	glTexParameteri(m_target, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
	glTexParameteri(m_target, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
#endif
}

Image::~Image()
{
	glDeleteTextures(1, &m_texture_id);
}

}}
