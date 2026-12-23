// src/f4staging/f4blk_142480000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>

// @f4 0x142485a80
namespace f4m_142485a80 {
// Temporary heap buffer released when it goes out of scope.
struct TempBuffer
{
	TempBuffer(uint32_t a_size, uint32_t a_alignment) { FUN_141b0ecc0(a_size, a_alignment); }
	~TempBuffer() { FUN_141b0ed40(); }

	void FUN_141b0ecc0(uint32_t a_size, uint32_t a_alignment);
	void FUN_141b0ed40();

	void*    data;  // 00
	uint64_t unk08; // 08
};

struct Texture;

struct Renderer
{
	Texture* FUN_141d0ee30(uint32_t a_width, uint32_t a_height, void* a_data, bool a_arg4, bool a_arg5,
	                       uint32_t a_mipLevels, uint32_t a_format, bool a_arg8);
};

extern Renderer DAT_1461e0900;

// src: reasoned - creates a width x height texture (format 0x1C) whose pixels start zeroed.
Texture* FUN_142485a80(void* a_unused, uint32_t a_bytesPerPixel, uint32_t a_width, uint32_t a_height)
{
	TempBuffer buffer(a_bytesPerPixel * a_width * a_height, 8);
	memset(buffer.data, 0, a_bytesPerPixel * a_width * a_height);
	return DAT_1461e0900.FUN_141d0ee30(a_width, a_height, buffer.data, false, false, 2, 0x1C, false);
}
}   // namespace f4m_142485a80
