#pragma once

#include "enum_flag_operators.hpp"
#include "types.hpp"
#include "swapchain.hpp"

namespace ngal {

enum class BufferUsage {
    IndexBuffer = 0x00000040,
    VertexBuffer = 0x00000080,
    IndirectBuffer = 0x00000100,
    UniformBuffer = 0x00000010,
    StorageBuffer = 0x00000020,
    ShaderDeviceAddress = 0x00020000,
    TransformFeedbackBuffer = 0x00000800
}; DEFINE_ENUM_FLAG_OPERATORS(BufferUsage)

// Manages a buffer or multiple identical buffers.
class Buffer {
public:
	struct CreateInfo {
		BufferUsage usage;
		MemoryAccess access;
		uint32_t size;
		const void* data = nullptr;
		Swapchain* swapchain = nullptr;
	};

	virtual ~Buffer() {}

	virtual void write(
		void* data,
		uint32_t size,
		uint32_t offset = 0
	) = 0;
};

}
