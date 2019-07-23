#pragma once

#include "enum_flag_operators.hpp"
#include "types.hpp"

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
		uint32_t count = 1;
	};

	virtual ~Buffer() {}

	virtual void map(void** memory) = 0;
	virtual void map(uint32_t index, void** memory) = 0;
	virtual void unmap(uint32_t index = 0) = 0;
};

}
