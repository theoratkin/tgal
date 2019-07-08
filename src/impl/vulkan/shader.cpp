#include <iostream>
#include <SPIRV/GlslangToSpv.h>
#include "dir_stack_file_includer.hpp"

#include "shader.hpp"

namespace ngal_impl {
namespace vulkan {

bool ShaderModule::glslang_initialized = false;

ShaderModule::ShaderModule(Device* device, const CreateInfo& info) :
	p_device(device) {}

ShaderModule::~ShaderModule()
{
	vkDestroyShaderModule(p_device->vk_object(), m_shader_module, nullptr);
}

void ShaderModule::load(const std::string& path)
{
	auto spirv = glsl_to_spirv(path);
	create_module(spirv);
}

void ShaderModule::create_module(const std::vector<uint32_t>& spirv)
{
	VkShaderModuleCreateInfo create_info = {};
	create_info.sType = VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO;
	create_info.codeSize = spirv.size() * sizeof(uint32_t);
	create_info.pCode = spirv.data();

	int res = vkCreateShaderModule(
		p_device->vk_object(), &create_info, nullptr, &m_shader_module);

	if (res != VK_SUCCESS) {
		throw std::runtime_error("Failed to create shader module!");
	}
}

std::vector<uint32_t> ShaderModule::read_spirv_file(const std::string& path) const
{
	std::cout << "Loading " << path << '\n';

	std::ifstream file(path, std::ios::ate | std::ios::binary);

	if (!file.is_open()) {
		throw std::runtime_error(path + ": Failed to open file!");
	}

	size_t file_size = (size_t) file.tellg();
	std::vector<uint32_t> buffer(file_size);

	file.seekg(0);
	file.read(reinterpret_cast<char*>(buffer.data()), file_size);

	file.close();
	return buffer;
}

static std::string dirname(const std::string& str)
{
	size_t found = str.find_last_of("/\\");
	return str.substr(0, found);
}

static std::string suffix(const std::string& name)
{
	const size_t pos = name.rfind('.');
	return (pos == std::string::npos) ? "" : name.substr(pos + 1);
}

EShLanguage ShaderModule::get_shader_stage(const std::string& stage) const
{
	if (stage == "vert")
		return EShLangVertex;
	else if (stage == "tesc")
		return EShLangTessControl;
	else if (stage == "tese")
		return EShLangTessEvaluation;
	else if (stage == "geom")
		return EShLangGeometry;
	else if (stage == "frag")
		return EShLangFragment;
	else if (stage == "comp")
		return EShLangCompute;

	return EShLangCount;
}

VkShaderStageFlagBits ShaderModule::vk_shader_stage(ngal::ShaderStage::Stage stage)
{
	if (stage == ngal::ShaderStage::Comp)
		return VK_SHADER_STAGE_COMPUTE_BIT;
	else if (stage == ngal::ShaderStage::Vert)
		return VK_SHADER_STAGE_VERTEX_BIT;
	else if (stage == ngal::ShaderStage::Tesc)
		return VK_SHADER_STAGE_TESSELLATION_CONTROL_BIT;
	else if (stage == ngal::ShaderStage::Tese)
		return VK_SHADER_STAGE_TESSELLATION_EVALUATION_BIT;
	else if (stage == ngal::ShaderStage::Geom)
		return VK_SHADER_STAGE_GEOMETRY_BIT;
	else if (stage == ngal::ShaderStage::Frag)
		return VK_SHADER_STAGE_FRAGMENT_BIT;

	return VK_SHADER_STAGE_FLAG_BITS_MAX_ENUM;
}

std::vector<uint32_t> ShaderModule::glsl_to_spirv(const std::string& path) const
{
	std::cout << "Compiling " << path << "\n\n";

	// Initialize glslang.
	if (!glslang_initialized)
	{
		glslang::InitializeProcess();
		glslang_initialized = true;
	}

	// Load GLSL source into a string.
	std::ifstream file(path);

	if (!file.is_open()) 
	{
		std::cout << "Failed to load shader: " << path << std::endl;
		throw std::runtime_error("Failed to open file: " + path);
	}

	std::string input_glsl((std::istreambuf_iterator<char>(file)),
				 		   std::istreambuf_iterator<char>());

	file.close();

	const char* input_cstr = input_glsl.c_str();

	EShLanguage shader_type = get_shader_stage(suffix(path));
	glslang::TShader shader(shader_type);
	shader.setStrings(&input_cstr, 1);

	// Set up Vulkan/Spir-V environment.
	int client_input_semantics_version = 100; // maps to, say, #define VULKAN 100
	glslang::EShTargetClientVersion vulkan_client_version = glslang::EShTargetVulkan_1_0;  // would map to, say, Vulkan 1.0
	glslang::EShTargetLanguageVersion target_version = glslang::EShTargetSpv_1_0;	// maps to, say, SPIR-V 1.0

	shader.setEnvInput(glslang::EShSourceGlsl, shader_type, glslang::EShClientVulkan, client_input_semantics_version);
	shader.setEnvClient(glslang::EShClientVulkan, vulkan_client_version);
	shader.setEnvTarget(glslang::EShTargetSpv, target_version);

	TBuiltInResource resources = default_tbuiltin_resource;
	EShMessages messages = (EShMessages) (EShMsgSpvRules | EShMsgVulkanRules);

	const int default_version = 100;

	DirStackFileIncluder includer;
	
	// Get directory.
	std::string dir = dirname(path);
	includer.pushExternalLocalDirectory(dir);

	std::string preprocessed_glsl;

	if (!shader.preprocess(&resources, default_version, ENoProfile, false, false, messages, &preprocessed_glsl, includer)) 
	{
		std::cout << "GLSL Preprocessing Failed for: " << path << std::endl;
		std::cout << shader.getInfoLog() << std::endl;
		std::cout << shader.getInfoDebugLog() << std::endl;
	}

	const char* preprocessed_cstr = preprocessed_glsl.c_str();
	shader.setStrings(&preprocessed_cstr, 1);

	if (!shader.parse(&resources, 100, false, messages))
	{
		std::cout << "GLSL Parsing Failed for: " << path << std::endl;
		std::cout << shader.getInfoLog() << std::endl;
		std::cout << shader.getInfoDebugLog() << std::endl;
	}

	glslang::TProgram program;
	program.addShader(&shader);

	if(!program.link(messages))
	{
		std::cout << "GLSL Linking Failed for: " << path << std::endl;
		std::cout << shader.getInfoLog() << std::endl;
		std::cout << shader.getInfoDebugLog() << std::endl;
	}

	// if (!Program.mapIO())
	// {
	// 	std::cout << "GLSL Linking (Mapping IO) Failed for: " << path << std::endl;
	// 	std::cout << Shader.getInfoLog() << std::endl;
	// 	std::cout << Shader.getInfoDebugLog() << std::endl;
	// }

	std::vector<unsigned int> spirv;
	spv::SpvBuildLogger logger;
	glslang::SpvOptions spv_options;
	glslang::GlslangToSpv(*program.getIntermediate(shader_type), spirv, &logger, &spv_options);

	// Output the resulting binary.
	//glslang::OutputSpvBin(spirv, (path + ".spv").c_str());

	if (logger.getAllMessages().length() > 0)
	{
		std::cout << logger.getAllMessages() << std::endl;
	}

	//glslang::FinalizeProcess();

	return spirv;
}

}}
