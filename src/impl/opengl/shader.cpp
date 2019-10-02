#include "shader.hpp"

namespace ngal_impl {
namespace opengl {

GLenum ShaderModule::get_gl_stage(ngal::ShaderStage::Stage stage)
{
	switch (stage) {
		case ngal::ShaderStage::Vert:
			return GL_VERTEX_SHADER;
		case ngal::ShaderStage::Tesc:
			return GL_TESS_CONTROL_SHADER;
		case ngal::ShaderStage::Tese:
			return GL_TESS_EVALUATION_SHADER;
		case ngal::ShaderStage::Geom:
			return GL_GEOMETRY_SHADER;
		case ngal::ShaderStage::Frag:
			return GL_FRAGMENT_SHADER;
		case ngal::ShaderStage::Comp:
			return GL_COMPUTE_SHADER;
	}

	return 0;
}

}}
