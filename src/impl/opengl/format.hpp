#pragma once

#include "interface/format.hpp"
#include "opengl.h"

namespace ngal_impl {
namespace opengl {

struct FormatInfo {
	int format;
	int intern_format;
	unsigned size;
	GLenum type;
	bool normalized;

	FormatInfo() {}
	FormatInfo(
		int format,
		int intern_format,
		unsigned size,
		GLenum type,
		bool normalized
	) :
		format(format),
		intern_format(intern_format),
		size(size),
		type(type),
		normalized(normalized)
	{}
};

FormatInfo get_format_info(ngal::Format format);
int get_gl_format(ngal::Format format);

}}
