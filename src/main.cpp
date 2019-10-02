#include <stdexcept>
#include <iostream>
#include <vector>
#include <chrono>
#include <unordered_map>

#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>

#define GLM_FORCE_RADIANS
#define GLM_FORCE_DEPTH_ZERO_TO_ONE
#define GLM_ENABLE_EXPERIMENTAL
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtx/hash.hpp>

#define TINYOBJLOADER_IMPLEMENTATION
#include "tiny_obj_loader.h"

#include "ngal.hpp"

using namespace ngal;

struct Vertex {
	glm::vec3 pos;
	glm::vec3 normal;
	glm::vec2 texcoord;

	bool operator==(const Vertex& other) const {
		return pos == other.pos &&
			normal == other.normal &&
			texcoord == other.texcoord;
	}
};

namespace std {
    template<> struct hash<Vertex> {
        size_t operator()(Vertex const& vertex) const {
            return ((hash<glm::vec3>()(vertex.pos) ^
                   (hash<glm::vec3>()(vertex.normal ) << 1)) >> 1) ^
                   (hash<glm::vec2>()(vertex.texcoord) << 1);
        }
    };
}

struct UniformBufferObject {
	alignas(16) glm::mat4 transform;
};


class Application {
public:
	/* Initialization */

	Application(DriverType type) : driver_type(type)
	{
	}

	void initialize()
	{
		// Selector.
		selector = new DriverSelector(driver_type);

		// Window.
		Window::CreateInfo window_info; {
			window_info.title  = "NGal Test";
			window_info.w      = 1024;
			window_info.h      = 768;
			window_info.x      = SDL_WINDOWPOS_CENTERED;
			window_info.y      = SDL_WINDOWPOS_CENTERED;
			window_info.flags  = SDL_WINDOW_RESIZABLE;
		}
		window = selector->create_window(window_info);

		// Instance.
		Instance::CreateInfo instance_info; {
			instance_info.application_name    = "NGal Test";
			instance_info.application_version = Version(0, 1, 0);
			instance_info.engine_name         = "NGal Test Engine";
			instance_info.engine_version      = Version(0, 1, 0);
			instance_info.window              = window;
		}
		instance = selector->create_instance(instance_info);

		// Physical device.
		physical_dev = instance->pick_physical_device();
		// Logical device.
		device = physical_dev->create_device();
	}

	void create_swapchain()
	{
		Swapchain::CreateInfo info; {
			info.window = instance->window();
		}
		swapchain = device->create_swapchain(info);
	}

	void create_depth_image()
	{
		Image::CreateInfo info; {
			info.format = Format::D32SF;
			info.usage = ImageUsage::DepthStencilAttachment;
			info.access = MemoryAccess::GpuOnly;
			info.swapchain = swapchain;
		}
		depth_image = device->create_image(info);
	}

	void create_render_pass()
	{
		RenderPass::CreateInfo info; {
			info.attachments = { swapchain->image(), depth_image };
		}
		render_pass = device->create_render_pass(info);
	}

	void create_framebuffer()
	{
		// Create framebuffers.
		Framebuffer::CreateInfo info; {
			info.render_pass = render_pass;
			info.swapchain = swapchain;
		}
		framebuffer = device->create_framebuffer(info);
	}


	void create_descriptor_set_layout()
	{
		std::vector<DescriptorSetLayout::Binding> bindings(2); {
			bindings[0].binding = 0;
			bindings[0].count   = 1;
			bindings[0].type    = DescriptorType::UniformBuffer;
			bindings[0].stages  = ShaderStage::Vert;

			bindings[1].binding = 1;
			bindings[1].count   = 1;
			bindings[1].type    = DescriptorType::CombinedImageSampler;
			bindings[1].stages  = ShaderStage::Frag;
		}
		DescriptorSetLayout::CreateInfo info; {
			info.bindings = bindings;
		}
		descriptor_set_layout = device->create_descriptor_set_layout(info);
	}

	void create_pipeline()
	{
		// TODO: Pipeline can depend on swapchain too.
		Pipeline::CreateInfo pipeline_info;

		// Shaders.
		ShaderModule::CreateInfo shader_info; {
			shader_info.src_lang = SourceLang::GLSL;
		}

		auto vertsrc = load_shader("shader/shader.vert");
		ShaderModule* vert_shader; {
			shader_info.path = "shader/shader.vert";
			shader_info.data = vertsrc.data();
			shader_info.size = vertsrc.size();
			vert_shader = device->create_shader_module(shader_info);
		}
		auto fragsrc = load_shader("shader/shader.frag");
		ShaderModule* frag_shader; {
			shader_info.path = "shader/shader.frag";
			shader_info.data = fragsrc.data();
			shader_info.size = fragsrc.size();
			frag_shader = device->create_shader_module(shader_info);
		}

		pipeline_info.stages = {
			ShaderStage(vert_shader, ShaderStage::Vert, "main"),
			ShaderStage(frag_shader, ShaderStage::Frag, "main")
		};

		// Vertex input.
		VertexInput vertex; {
			// Binding descripton.
			vertex.bindings = {
				VertexInput::BindingDesc(0, sizeof(Vertex), VertexInput::Rate::Vertex)
			};
			// Attributes.
			vertex.attributes = {
				// Position.
				{0, 0, Format::RGB32SF, offsetof(Vertex, pos)},
				// Color.
				{0, 1, Format::RGB32SF, offsetof(Vertex, normal)},
				// Texture coordinates.
				{0, 2, Format::RG32SF, offsetof(Vertex, texcoord)}
			};
			pipeline_info.vertex_input = vertex;
		}

		// Input assembly.
		InputAssembly input_assembly; {
			input_assembly.topology = PrimitiveTopology::TriangleList;
			input_assembly.primitive_restart = false;
			pipeline_info.input_assembly = input_assembly;
		}

		// Rasterization.
		Rasterization rasterization; {
			rasterization.polygon_mode = Rasterization::PolygonMode::Fill;
			rasterization.cull_mode = Rasterization::CullMode::None;
			pipeline_info.rasterization = rasterization;
		}

		// Pipeline layout.
		pipeline_info.layout.layouts.push_back(descriptor_set_layout);

		// Render pass.
		pipeline_info.render_pass = render_pass;

		// Creating the pipeline.
		pipeline = device->create_pipeline(pipeline_info);

		// Freeing the shaders.
		delete vert_shader;
		delete frag_shader;
	}


	std::vector<char> load_shader(const std::string& path)
	{
		std::cout << "Compiling " << path << "\n\n";

		std::ifstream file(path, std::ios::in | std::ios::ate);
		if (!file.is_open())
			throw std::runtime_error("Failed to load resource: " + path);

		size_t size = file.tellg();
		std::vector<char> res(size);

		file.seekg(0);
		file.read(res.data(), size);

		file.close();

		res.push_back('\0');
		return res;
	}

	void load_model(const std::string& path)
	{
		tinyobj::attrib_t attrib;
		std::vector<tinyobj::shape_t> shapes;
		std::vector<tinyobj::material_t> materials;
		std::string warn, err;

		if (!tinyobj::LoadObj(&attrib, &shapes, &materials, &warn, &err, path.c_str())) {
			throw std::runtime_error(warn + err);
		}
		
		std::unordered_map<Vertex, uint32_t> unique_vertices = {};

		for (const auto& shape : shapes) {
			for (const auto& index : shape.mesh.indices) {
				Vertex vertex = {};

				vertex.pos = {
					attrib.vertices[3 * index.vertex_index + 0],
					attrib.vertices[3 * index.vertex_index + 1],
					attrib.vertices[3 * index.vertex_index + 2]
				};

				if (attrib.normals.size() != 0)
				{
					vertex.normal = {
						attrib.normals[3 * index.normal_index + 0],
						attrib.normals[3 * index.normal_index + 1],
						attrib.normals[3 * index.normal_index + 2]
					};
				}

				if (attrib.texcoords.size() != 0)
				{
					vertex.texcoord = {
						attrib.texcoords[2 * index.texcoord_index + 0],
						1.0 - attrib.texcoords[2 * index.texcoord_index + 1]
					};
				}

				if (unique_vertices.count(vertex) == 0) {
					unique_vertices[vertex] = static_cast<uint32_t>(vertices.size());
					vertices.push_back(vertex);
				}

				indices.push_back(unique_vertices[vertex]);
			}
		}
	}

	void load_texture(const std::string& path)
	{
		// Loading image.
		SDL_Surface* surface = IMG_Load(path.c_str());
		if (!surface) {
			throw std::runtime_error(
				std::string("Couldn't load the texture: ") + IMG_GetError());
		}

		// Creating the texture.
		Image::CreateInfo info; {
			info.width = surface->w;
			info.height = surface->h;
			info.format = Format::RGBA8UN;
			info.pixels = surface->pixels;
			info.usage = ImageUsage::Sampled;
			info.access = MemoryAccess::GpuOnly;
			// Mipmaps
			info.mip_levels = static_cast<uint32_t>(
				std::floor(std::log2(std::max(surface->w, surface->h)))) + 1;
			info.min_lod = 0;
			info.max_lod = info.mip_levels;
			info.mip_lod_bias = 0;
		}
		texture = device->create_image(info);

		// Surface is no longer needed.
		SDL_FreeSurface(surface);
	}

	void create_index_buffer()
	{
		Buffer::CreateInfo buffer_info; {
			buffer_info.usage = BufferUsage::IndexBuffer;
			buffer_info.access = MemoryAccess::GpuOnly;
			buffer_info.size = sizeof(indices[0]) * indices.size();
			buffer_info.data = indices.data();
		}
		index_buffer = device->create_buffer(buffer_info);
	}

	void create_vertex_buffer()
	{
		Buffer::CreateInfo buffer_info; {
			buffer_info.usage = BufferUsage::VertexBuffer;
			buffer_info.access = MemoryAccess::GpuOnly;
			buffer_info.size = sizeof(vertices[0]) * vertices.size();
			buffer_info.data = vertices.data();
		}
		vertex_buffer = device->create_buffer(buffer_info);
	}

	void create_uniform_buffer()
	{
		Buffer::CreateInfo buffer_info; {
			buffer_info.size = sizeof(UniformBufferObject);
			buffer_info.usage = BufferUsage::UniformBuffer;
			buffer_info.access = MemoryAccess::CpuOnly;
			buffer_info.swapchain = swapchain;
		}
		uniform_buffer = device->create_buffer(buffer_info);
	}

	void create_descriptor_set()
	{
		DescriptorSet::CreateInfo info; {
			// Buffer info.
			DescriptorBufferInfo buffer_info(
				uniform_buffer, 0, sizeof(UniformBufferObject)
			);
			// Image info.
			DescriptorImageInfo image_info(texture);
			// Descriptor set layout.
			info.layout = descriptor_set_layout;
			// Descriptor writes.
			info.writes = {
				DescriptorWrite(buffer_info),
				DescriptorWrite(image_info)
			};
			// Descriptor sets count.
			info.swapchain = swapchain;
		}

		descriptor_set = device->create_descriptor_set(info);
	}

	void record_commands()
	{
		CommandBuffer::CreateInfo command_buffer_info;
		command_buffer_info.swapchain = swapchain;

		// Create commands buffer.
		commands = device->create_command_buffer(command_buffer_info);

		// Begin commands.
		commands->begin();

		// Begin render pass.
		RenderPass::BeginInfo render_pass_info; {
			render_pass_info.render_pass = render_pass;
			render_pass_info.framebuffer = framebuffer;
			render_pass_info.clear_color = Color();
		}
		commands->begin_render_pass(render_pass_info);

		// Bind graphics pipeline.
		commands->bind_pipeline(pipeline);

		// Index buffer.
		commands->bind_index_buffer(index_buffer, IndexType::UInt32);
		// Vertex buffer.
		commands->bind_vertex_buffers(0, 1, vertex_buffer);

		// Bind descriptor sets.
		commands->bind_descriptor_sets(0, 1, descriptor_set);

		// Viewport & scissors.
		commands->set_viewport(Viewport(0, 0, swapchain->extent()));
		commands->set_scissor(Rect2D(0, 0, swapchain->extent()));

		// Drawing.
		commands->draw_indexed(indices.size(), 1, 0, 0, 0);

		// End.
		commands->end_render_pass();
		commands->end();
	}


	/* Main loop */

	void main_loop()
	{
		while (!exit_requested) {
			poll_events();
			draw_frame();
		}
	}

	void update_uniform_buffer()
	{
		static auto start_time = std::chrono::high_resolution_clock::now();

		auto current_time = std::chrono::high_resolution_clock::now();
		float time = std::chrono::duration<float, std::chrono::seconds::period>(current_time - start_time).count();

		UniformBufferObject ubo = {};
		glm::mat4 model = glm::rotate(
			glm::mat4(1.0f),
			time * glm::radians(20.0f),
			glm::vec3(0.0f, 0.0f, 1.0f)
		);
		glm::mat4 view = glm::lookAt(
			glm::vec3(2.0f, 2.0f, 2.0f),
			glm::vec3(0.0f, 0.0f, 0.0f),
			glm::vec3(0.0f, 0.0f, 1.0f)
		);
		glm::mat4 proj = glm::perspective(
			glm::radians(45.0f),
			swapchain->extent().w / static_cast<float>(swapchain->extent().h),
			0.1f, 10.0f
		);

		if (driver_type == DriverType::Vulkan)
			proj[1][1] *= -1;

		ubo.transform = proj * view * model;
		uniform_buffer->write(&ubo, sizeof(ubo));
	}

	void draw_frame()
	{
		if (!swapchain->acquire_next_image()) {
			swapchain->recreate();
			return;
		}
		update_uniform_buffer();
		swapchain->draw(commands);
		if (!swapchain->present()) {
			swapchain->recreate();
		}
	}

	void poll_events()
	{
		SDL_Event event;
		while (SDL_PollEvent(&event)) {
			if (event.type == SDL_QUIT)
				exit_requested = true;
			if (event.type == SDL_KEYDOWN) {
				switch (event.key.keysym.sym) {
					case SDLK_q:
					case SDLK_ESCAPE:
						exit_requested = true;
						break;
					default: break;
				}
			}
		}
	}


	/* Cleanup */

	void cleanup()
	{
		device->wait_idle();

		delete commands;
		delete descriptor_set;
		delete uniform_buffer;
		delete vertex_buffer;
		delete index_buffer;
		delete texture;

		delete pipeline;
		delete descriptor_set_layout;

		delete framebuffer;
		delete render_pass;
		delete depth_image;
		delete swapchain;

		delete device;

		delete instance;
		delete window;

		delete selector;
	}


	/* Fields */

private:
	DriverType driver_type;
	bool exit_requested = false;

	DriverSelector* selector;

	Window* window;
	Instance* instance;
	PhysicalDevice* physical_dev;
	Device* device;
	Swapchain* swapchain;
	Image* depth_image;
	RenderPass* render_pass;
	Framebuffer* framebuffer;

	DescriptorSetLayout* descriptor_set_layout;
	Pipeline* pipeline;

	std::vector<Vertex> vertices;
	std::vector<uint32_t> indices;
	Image* texture;
	CommandBuffer* commands;
	Buffer* index_buffer;
	Buffer* vertex_buffer;
	Buffer* uniform_buffer;
	DescriptorSet* descriptor_set;
};

/* Main */

int main(int argc, const char** argv)
{
	DriverType type = DriverType::Vulkan;
	if (argc != 1)
	{
		std::string arg(argv[1]);
		if (arg == "vk" || arg == "vulkan")
			type = DriverType::Vulkan;
		else if (arg == "gl" || arg == "opengl")
			type = DriverType::OpenGL;
		else
		{
			std::cerr << "Unknown driver type specified.\n";
			return 1;
		}
	}
	Application app(type);

	try {
		// Initialization.
		app.initialize();
		app.create_swapchain();
		app.create_depth_image();
		app.create_render_pass();
		app.create_framebuffer();
		
		// Pipeline.
		app.create_descriptor_set_layout();
		app.create_pipeline();

		// Model.
		app.load_model("./model/chalet.obj");
		app.load_texture("./texture/chalet.png");
		app.create_index_buffer();
		app.create_vertex_buffer();
		app.create_uniform_buffer();
		app.create_descriptor_set();
		app.record_commands();

		// Rendering.
		app.main_loop();
	}
	catch (const std::exception& e) {
		std::cerr << "Exception: " << e.what() << std::endl;
		return EXIT_FAILURE;
	}

	app.cleanup();

	return EXIT_SUCCESS;
}
