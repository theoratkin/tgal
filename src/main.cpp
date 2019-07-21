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

#include "driver_selector.hpp"

#include "interface/instance.hpp"
#include "interface/physical_device.hpp"
#include "interface/device.hpp"
#include "interface/swapchain.hpp"
#include "interface/framebuffer.hpp"
#include "interface/pipeline.hpp"
#include "interface/command_buffer.hpp"

#include "interface/descriptor_set_layout.hpp"
#include "interface/descriptor_set.hpp"

using namespace ngal;

struct Vertex {
	glm::vec3 pos;
	glm::vec3 color;
	glm::vec2 tex_coord;

	bool operator==(const Vertex& other) const {
		return pos == other.pos &&
			color == other.color &&
			tex_coord == other.tex_coord;
	}
};

namespace std {
    template<> struct hash<Vertex> {
        size_t operator()(Vertex const& vertex) const {
            return ((hash<glm::vec3>()(vertex.pos) ^
                   (hash<glm::vec3>()(vertex.color) << 1)) >> 1) ^
                   (hash<glm::vec2>()(vertex.tex_coord) << 1);
        }
    };
}

struct UniformBufferObject {
	alignas(16) glm::mat4 model;
	alignas(16) glm::mat4 view;
	alignas(16) glm::mat4 proj;
};


class Application {
public:
	/* Initialization */

	void initialize()
	{
		// Selector.
		selector = new DriverSelector(DriverType::Vulkan);

		// Window.
		Window::CreateInfo window_info;
		{
			window_info.title  = "NGal Test";
			window_info.width  = 1024;
			window_info.height = 768;
			window_info.x      = SDL_WINDOWPOS_CENTERED;
			window_info.y      = SDL_WINDOWPOS_CENTERED;
			window_info.flags  = SDL_WINDOW_RESIZABLE;

			window = selector->create_window(window_info);
		}

		// Instance.
		Instance::CreateInfo instance_info;
		{
			instance_info.application_name    = "NGal Test";
			instance_info.application_version = Version(0, 1, 0);
			instance_info.engine_name         = "NGal Test Engine";
			instance_info.engine_version      = Version(0, 1, 0);
			instance_info.window              = window;

			instance = selector->create_instance(instance_info);
		}

		// Physical device.
		physical_dev = instance->pick_physical_device();
		// Logical device.
		device = physical_dev->create_device();
	}

	void create_swapchain()
	{
		Swapchain::CreateInfo info;
		{
			info.window = instance->window();
			swapchain = device->create_swapchain(info);
		}
	}

	void create_render_pass()
	{
		RenderPass::CreateInfo info;
		{
			info.attachments = { swapchain->image(), depth_image };
			render_pass = device->create_render_pass(info);
		}
	}

	void create_framebuffer()
	{
		// Create framebuffers.
		Framebuffer::CreateInfo info;
		{
			info.render_pass = render_pass;
			info.width = swapchain->extent().w;
			info.height = swapchain->extent().h;
			info.count = swapchain->images_count();
		}
		framebuffer = device->create_framebuffer(info);
	}

	void recreate_swapchain()
	{
		// TODO: Handle window minimization.

		device->wait_idle();
		cleanup_swapchain();

		create_swapchain();
		create_depth_image();
		create_render_pass();
		create_framebuffer();
		create_uniform_buffer();
		create_descriptor_set();
		record_commands();
	}


	void create_descriptor_set_layout()
	{
		DescriptorSetLayout::CreateInfo info;
		info.descriptors = {
			// MVP matrices.
			{0, 1, DescriptorType::UniformBuffer, ShaderStage::Vert},
			// Image sampler.
			{1, 1, DescriptorType::CombinedImageSampler, ShaderStage::Frag}
		};

		descriptor_set_layout = device->create_descriptor_set_layout(info);
	}

	void create_pipeline()
	{
		Pipeline::CreateInfo pipeline_info;

		// Shaders.
		ShaderModule::CreateInfo shader_info;
		{
			shader_info.src_lang = SourceLang::GLSL;
		}

		ShaderModule *vert_shader, *frag_shader;
		{
			vert_shader = device->create_shader_module(shader_info);
			frag_shader = device->create_shader_module(shader_info);
			vert_shader->load("shader/shader.vert");
			frag_shader->load("shader/shader.frag");
		}

		pipeline_info.stages = {
			ShaderStage(vert_shader, ShaderStage::Vert, "main"),
			ShaderStage(frag_shader, ShaderStage::Frag, "main")
		};

		// Vertex input.
		VertexInput vertex;
		{
			// Binding descripton.
			vertex.bindings = {
				{0, sizeof(Vertex), VertexInput::Rate::Vertex}
			};
			// Attributes.
			vertex.attributes = {
				// Position.
				{0, 0, Format::RGB32SF, offsetof(Vertex, pos)},
				// Color.
				{0, 1, Format::RGB32SF, offsetof(Vertex, color)},
				// Texture coordinates.
				{0, 2, Format::RG32SF, offsetof(Vertex, tex_coord)}
			};
			pipeline_info.vertex_input = vertex;
		}

		// Input assembly.
		InputAssembly input_assembly;
		{
			input_assembly.topology = PrimitiveTopology::TriangleList;
			input_assembly.primitive_restart = false;
			pipeline_info.input_assembly = input_assembly;
		}

		// Rasterization.
		Rasterization rasterization;
		{
			rasterization.polygon_mode = Rasterization::PolygonMode::Fill;
			rasterization.cull_mode = Rasterization::CullMode::None;
		}

		pipeline_info.rasterization = rasterization;

		// Pipeline layout.
		pipeline_info.layout.layout = descriptor_set_layout;

		// Render pass.
		pipeline_info.render_pass = render_pass;

		// Creating a pipeline.
		pipeline = device->create_pipeline(pipeline_info);

		// Freeing the shaders.
		delete vert_shader;
		delete frag_shader;
	}


	void create_index_buffer()
	{
		Buffer::CreateInfo buffer_info;
		{
			buffer_info.usage = BufferUsage::IndexBuffer;
			buffer_info.access = MemoryAccess::GpuOnly;
			buffer_info.size = sizeof(indices[0]) * indices.size();
			buffer_info.data = indices.data();
		}
		index_buffer = device->create_buffer(buffer_info);
	}

	void create_vertex_buffer()
	{
		Buffer::CreateInfo buffer_info;
		{
			buffer_info.usage = BufferUsage::VertexBuffer;
			buffer_info.access = MemoryAccess::GpuOnly;
			buffer_info.size = sizeof(vertices[0]) * vertices.size();
			buffer_info.data = vertices.data();
		}
		vertex_buffer = device->create_buffer(buffer_info);
	}


	void create_uniform_buffer()
	{
		Buffer::CreateInfo buffer_info;
		{
			buffer_info.size = sizeof(UniformBufferObject);
			buffer_info.usage = BufferUsage::UniformBuffer;
			buffer_info.access = MemoryAccess::CpuOnly;
			buffer_info.count = swapchain->images_count();
		}
		uniform_buffer = device->create_buffer(buffer_info);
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
		Image::CreateInfo info;
		{
			info.width = surface->w;
			info.height = surface->h;
			info.format = Format::RGBA8UN;
			info.data = surface->pixels;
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

				vertex.tex_coord = {
					attrib.texcoords[2 * index.texcoord_index + 0],
					1.0f - attrib.texcoords[2 * index.texcoord_index + 1]
				};

				vertex.color = {1.0f, 1.0f, 1.0f};

				if (unique_vertices.count(vertex) == 0) {
					unique_vertices[vertex] = static_cast<uint32_t>(vertices.size());
					vertices.push_back(vertex);
				}

				indices.push_back(unique_vertices[vertex]);
			}
		}

	}

	void create_depth_image()
	{
		Image::CreateInfo info;
		{
			info.width = swapchain->extent().w;
			info.height = swapchain->extent().h;
			info.format = Format::D32SF;
			info.usage = ImageUsage::DepthStencilAttachment;
			info.access = MemoryAccess::GpuOnly;
		}
		depth_image = device->create_image(info);
	}

	void create_descriptor_set()
	{
		DescriptorSet::CreateInfo info;
		{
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
			info.count = swapchain->images_count();
		}

		descriptor_set = device->create_descriptor_set(info);
	}


	void record_commands()
	{
		CommandBuffer::CreateInfo command_buffer_info;
		command_buffer_info.count = swapchain->images_count();

		// Create commands buffer.
		commands = device->create_command_buffer(command_buffer_info);

		// Begin commands.
		commands->begin();

		// Render pass.
		RenderPassInfo render_pass_info;
		{
			render_pass_info.render_pass = render_pass;
			render_pass_info.framebuffer = framebuffer;
			render_pass_info.extent = swapchain->extent();
			render_pass_info.clear_color = Color();
			// Begin render pass.
			commands->begin_render_pass(render_pass_info);
		}

		// Bind graphics pipeline.
		commands->bind_pipeline(pipeline);

		// Index buffer.
		commands->bind_index_buffer(index_buffer, IndexType::UInt32, 0);
		// Vertex buffer.
		commands->bind_vertex_buffer(vertex_buffer, 0);

		// Bind descriptor sets.
		commands->bind_descriptor_sets(pipeline, 1, &descriptor_set);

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

	void update_uniform_buffer(uint32_t current_image)
	{
		static auto start_time = std::chrono::high_resolution_clock::now();

		auto current_time = std::chrono::high_resolution_clock::now();
		float time = std::chrono::duration<float, std::chrono::seconds::period>(current_time - start_time).count();

		UniformBufferObject ubo = {};
		ubo.model = glm::rotate(
			glm::mat4(1.0f),
			time * glm::radians(20.0f),
			glm::vec3(0.0f, 0.0f, 1.0f)
		);
		ubo.view = glm::lookAt(
			glm::vec3(2.0f, 2.0f, 2.0f),
			glm::vec3(0.0f, 0.0f, 0.0f),
			glm::vec3(0.0f, 0.0f, 1.0f)
		);
		ubo.proj = glm::perspective(
			glm::radians(45.0f),
			swapchain->extent().w / static_cast<float>(swapchain->extent().h),
			0.1f, 10.0f
		);

		ubo.proj[1][1] *= -1;

		void* data;
		uniform_buffer->map(current_image, &data);
		memcpy(data, &ubo, sizeof(ubo));
		uniform_buffer->unmap(current_image);
	}

	void draw_frame()
	{
		if (!swapchain->acquire_next_image()) {
			recreate_swapchain();
			return;
		}
		update_uniform_buffer(swapchain->current_image_index());
		swapchain->draw(commands);
		if (!swapchain->present()) {
			recreate_swapchain();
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

	void cleanup_swapchain()
	{
		delete framebuffer;
		delete depth_image;
		delete commands;
		delete render_pass;
		delete swapchain;

		delete uniform_buffer;

		delete descriptor_set;
	}

	void cleanup()
	{
		device->wait_idle();

		cleanup_swapchain();

		delete pipeline;
		delete descriptor_set_layout;
		delete texture;
		delete index_buffer;
		delete vertex_buffer;
		delete device;
		delete physical_dev;
		delete instance;
		delete window;
		delete selector;
	}

	/* Fields */

private:
	bool exit_requested = false;

	std::vector<Vertex> vertices;
	std::vector<uint32_t> indices;

	DriverSelector* selector;

	Window* window;
	Instance* instance;
	PhysicalDevice* physical_dev;
	Device* device;
	Swapchain* swapchain;
	RenderPass* render_pass;
	Framebuffer* framebuffer;
	DescriptorSetLayout* descriptor_set_layout;
	Pipeline* pipeline;
	CommandBuffer* commands;

	Buffer* index_buffer;
	Buffer* vertex_buffer;
	DescriptorSet* descriptor_set;
	Buffer* uniform_buffer;

	Image* texture;
	Image* depth_image;
};

/* Main */

int main()
{
	Application app;

	try {
		app.initialize();
		app.create_swapchain();
		app.create_depth_image();
		app.create_render_pass();
		app.create_framebuffer();
		app.create_descriptor_set_layout();
		app.create_pipeline();
		app.load_model("./model/chalet.obj");
		app.create_index_buffer();
		app.create_vertex_buffer();
		app.create_uniform_buffer();
		app.load_texture("./texture/chalet.png");
		app.create_descriptor_set();
		app.record_commands();
		app.main_loop();
	}
	catch (const std::exception& e) {
		std::cerr << "Exception: " << e.what() << std::endl;
		return EXIT_FAILURE;
	}

	app.cleanup();

	return EXIT_SUCCESS;
}
