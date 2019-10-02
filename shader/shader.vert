#version 450
#extension GL_ARB_separate_shader_objects : enable

layout(location = 0) in vec3 inPosition;
layout(location = 1) in vec3 normal;
layout(location = 2) in vec2 texCoord;

layout(location = 0) out vec2 pass_texCoord;

layout(binding = 0) uniform UniformBuffer {
	mat4 transform;
} ubo;

void main()
{
    gl_Position = ubo.transform * vec4(inPosition, 1.0);
	pass_texCoord = texCoord;
}
