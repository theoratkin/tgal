#pragma once

#include <string>
#include "opengl.h"
#include "interface/shader.hpp"

namespace ngal_impl {
namespace opengl {

class ShaderModule : public ngal::ShaderModule {
public:
	ShaderModule(const CreateInfo& info) : m_info(info) {}

	const CreateInfo& info() const noexcept { return m_info; }

	static GLenum get_gl_stage(ngal::ShaderStage::Stage stage);

private:
	CreateInfo m_info;
};

}}
