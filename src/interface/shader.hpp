#pragma once

#include <string>

namespace tgal {

enum class SourceLang {
	GLSL, HLSL, SPIRV
};


class ShaderModule {
public:
	struct CreateInfo {
		SourceLang src_lang;
		const char* data;
		size_t size;
		std::string path;
	};

	virtual ~ShaderModule() {}
};

struct ShaderStage {
	enum Stage {
		Vert = 0x00000001,
		Tesc = 0x00000002,
		Tese = 0x00000004,
		Geom = 0x00000008,
		Frag = 0x00000010,
		Comp = 0x00000020
	};

	ShaderModule* module;
	Stage stage;
	std::string entry;

	ShaderStage(ShaderModule* module, Stage stage, const std::string &entry)
		: module(module), stage(stage), entry(entry) {}
};

}
