// src/f4staging/f4blk_140130000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140131a60
namespace f4m_140131a60 {
class BSFixedString  // src: RTTI
{
public:
	BSFixedString& operator=(const char* a_string);

	const char* data;  // 00
};

class MemoryManager  // src: RTTI
{
public:
	class AutoScrapBuffer  // src: symbol registry
	{
	public:
		AutoScrapBuffer(uint64_t a_size, uint64_t a_alignment);
		~AutoScrapBuffer();

		void* data;  // 00
	};
};

class TESFile  // src: RTTI
{
public:
	bool GetChunkData(void* a_buffer, uint32_t a_size);
	bool FUN_140131a60(BSFixedString& a_string);

	uint8_t  unk000[0x2B8];
	uint32_t chunkSize;  // 2B8
};

bool TESFile::FUN_140131a60(BSFixedString& a_string)
{
	uint32_t size = chunkSize;
	if (size) {
		MemoryManager::AutoScrapBuffer buffer(size, 8);
		void* data = buffer.data;
		GetChunkData(data, chunkSize);
		a_string = static_cast<const char*>(data);
	}
	return true;
}
}   // namespace f4m_140131a60
