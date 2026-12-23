// src/f4staging/f4blk_142910000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include <xmmintrin.h>

// @f4 0x142914050
namespace f4m_142914050 {
struct Object_142914050
{
    uint16_t usNext;
    uint16_t pad02;
    uint16_t usKey;
    uint8_t pad06[0x18 - 0x06];
};

struct Slot_142914050
{
    int32_t iBucket;
    uint32_t uiHash;
};

struct Map_142914050
{
    uint8_t pad000[0x220];
    uint8_t Index[0x50];
    uint16_t* pBuckets;
    uint8_t pad278[0x9a8 - 0x278];
    Object_142914050* pEntries;
};

int32_t FUN_142915670(void* apIndex, uint32_t auiHash);
uint16_t FUN_1429153b0(Map_142914050* apMap, uint32_t auiKey);

uint16_t FUN_142914050(Map_142914050* apMap, Slot_142914050* apSlot, uint32_t auiHash, uint32_t auiKey, int32_t* apResult)
{
    int32_t iBucket = FUN_142915670(apMap->Index, auiHash);
    apSlot->iBucket = iBucket;
    apSlot->uiHash = auiHash;
    Object_142914050* pEntries = apMap->pEntries;
    uint16_t usEntry = apMap->pBuckets[iBucket];
    while (usEntry && pEntries[usEntry].usKey != auiKey)
        usEntry = pEntries[usEntry].usNext;
    if (usEntry)
    {
        *apResult = 2;
        return usEntry;
    }
    *apResult = 0;
    return FUN_1429153b0(apMap, auiKey);
}
}   // namespace f4m_142914050

// @f4 0x142914b90
namespace f4m_142914b90 {
namespace Umbra
{
class BlockRect
{
 public:
    BlockRect() : x0(0), y0(0), x1(0), y1(0)
    {
    }

    unsigned char x0;
    unsigned char y0;
    unsigned char x1;
    unsigned char y1;
};

class BlockRasterBuffer
{
 public:
    BlockRasterBuffer() : m_data(0)
    {
    }

    void clear()
    {
        m_rect = BlockRect();
        m_data = 0;
    }

    BlockRect m_rect;
    void* m_data;
};

class BufferAllocator
{
 public:
    void FUN_142924d30(BlockRasterBuffer& buffer);
};

class PortalCuller
{
 public:
    class CellData
    {
     public:
        unsigned short m_next;
        unsigned short m_prev;
        unsigned short m_tile;
        unsigned short m_pad;
        BlockRasterBuffer m_buffer;
    };

 private:
    void freeCellBuffer(unsigned short index);

    unsigned char m_header[0x140];
    BufferAllocator* m_bufferAllocator;
    unsigned char m_pad148[0x9a8 - 0x148];
    CellData* m_cells;
};

// src: PDB 1.10.155 0x142914b90 (Umbra::PortalCuller::freeCellBuffer)
void PortalCuller::freeCellBuffer(unsigned short index)
{
    CellData& cell = m_cells[index];
    m_bufferAllocator->FUN_142924d30(cell.m_buffer);
    cell.m_buffer.clear();
}
}
}   // namespace f4m_142914b90

// @f4 0x142914be0
namespace f4m_142914be0 {
namespace Umbra
{
	struct BlockRect
	{
		uint8_t minX;
		uint8_t minY;
		uint8_t maxX;
		uint8_t maxY;

		BlockRect() : minX(0), minY(0), maxX(0), maxY(0) {}
	};

	class BlockRasterBuffer
	{
	public:
		BlockRect bounds;
		void* pixels;

		void reset()
		{
			bounds = BlockRect();
			pixels = 0;
		}
	};

	class RasterBufferAllocator
	{
	public:
		void FUN_142924d30(BlockRasterBuffer& buffer);
	};

	template <class T, class Index>
	class SinglyLinkedList
	{
	public:
		T* items;
		Index& head;

		SinglyLinkedList(T* items_, Index& head_) : items(items_), head(head_) {}

		Index pop()
		{
			Index idx = head;
			if (idx != 0)
				head = items[idx].next;
			return idx;
		}
	};

	class PortalCuller
	{
	public:
		class CellData
		{
		public:
			uint16_t next;
			uint16_t prev;
			uint16_t handle;
			uint16_t flags;
			BlockRasterBuffer buffer;
		};

		// src: reasoned (Umbra::PortalCuller from 0x142914b90 freeCellBuffer, CellData from 0x142915f70;
		// pops a ready cell, finalizes it, releases its raster buffer, and reclaims its slot)
		uint16_t reclaimReadyCell();

		void FUN_1429123c0(uint16_t index);

		uint8_t unk000[0x140];
		RasterBufferAllocator* m_bufferAllocator;
		uint8_t unk148[0x860];
		CellData* m_cells;
		uint16_t m_freeList;
		uint16_t m_readyList;
		uint8_t unk9B4[0x2CC];
		uint16_t m_cellMap[0x7FF];
		uint16_t m_rootCell;
		int32_t m_pendingCount;
		uint8_t unk1C84[0x0C];
		int32_t m_readyCount;
	};

	// src: reasoned (Umbra::PortalCuller::reclaimReadyCell)
	uint16_t PortalCuller::reclaimReadyCell()
	{
		uint16_t index = SinglyLinkedList<CellData, uint16_t>(m_cells, m_readyList).pop();
		if (index != 0)
		{
			--m_readyCount;
			FUN_1429123c0(index);
			CellData& cell = m_cells[index];
			m_bufferAllocator->FUN_142924d30(cell.buffer);
			cell.buffer.reset();
			m_cellMap[m_cells[index].handle] = index;
		}
		return index;
	}
}
}   // namespace f4m_142914be0

// @f4 0x142914cb0
namespace f4m_142914cb0 {
// src: PC_PDB_2019 0x142914cb0 (declaration types; members are read and written at byte offsets)

bool FUN_142914cb0(uint8_t* a0, uint8_t* a1, uint8_t* a2)
{
    return ((uint32_t)_mm_movemask_ps(_mm_cmplt_ps(_mm_min_ps(_mm_min_ps(_mm_min_ps(_mm_min_ps(_mm_min_ps(_mm_add_ps(_mm_add_ps(_mm_add_ps(_mm_shuffle_ps(_mm_mul_ps(_mm_or_ps(_mm_and_ps(*(__m128*)(a2), *(__m128*)(a0 + 0x340)), _mm_andnot_ps(*(__m128*)(a0 + 0x340), *(__m128*)(a1))), *(__m128*)(a0 + 0x550)), _mm_mul_ps(_mm_or_ps(_mm_and_ps(*(__m128*)(a2), *(__m128*)(a0 + 0x340)), _mm_andnot_ps(*(__m128*)(a0 + 0x340), *(__m128*)(a1))), *(__m128*)(a0 + 0x550)), 0x55), _mm_shuffle_ps(_mm_mul_ps(_mm_or_ps(_mm_and_ps(*(__m128*)(a2), *(__m128*)(a0 + 0x340)), _mm_andnot_ps(*(__m128*)(a0 + 0x340), *(__m128*)(a1))), *(__m128*)(a0 + 0x550)), _mm_mul_ps(_mm_or_ps(_mm_and_ps(*(__m128*)(a2), *(__m128*)(a0 + 0x340)), _mm_andnot_ps(*(__m128*)(a0 + 0x340), *(__m128*)(a1))), *(__m128*)(a0 + 0x550)), 0x0)), _mm_shuffle_ps(_mm_mul_ps(_mm_or_ps(_mm_and_ps(*(__m128*)(a2), *(__m128*)(a0 + 0x340)), _mm_andnot_ps(*(__m128*)(a0 + 0x340), *(__m128*)(a1))), *(__m128*)(a0 + 0x550)), _mm_mul_ps(_mm_or_ps(_mm_and_ps(*(__m128*)(a2), *(__m128*)(a0 + 0x340)), _mm_andnot_ps(*(__m128*)(a0 + 0x340), *(__m128*)(a1))), *(__m128*)(a0 + 0x550)), 0xaa)), _mm_shuffle_ps(_mm_mul_ps(_mm_or_ps(_mm_and_ps(*(__m128*)(a2), *(__m128*)(a0 + 0x340)), _mm_andnot_ps(*(__m128*)(a0 + 0x340), *(__m128*)(a1))), *(__m128*)(a0 + 0x550)), _mm_mul_ps(_mm_or_ps(_mm_and_ps(*(__m128*)(a2), *(__m128*)(a0 + 0x340)), _mm_andnot_ps(*(__m128*)(a0 + 0x340), *(__m128*)(a1))), *(__m128*)(a0 + 0x550)), 0xff)), _mm_add_ps(_mm_add_ps(_mm_add_ps(_mm_shuffle_ps(_mm_mul_ps(_mm_or_ps(_mm_and_ps(*(__m128*)(a0 + 0x350), *(__m128*)(a2)), _mm_andnot_ps(*(__m128*)(a0 + 0x350), *(__m128*)(a1))), *(__m128*)(a0 + 0x1f0)), _mm_mul_ps(_mm_or_ps(_mm_and_ps(*(__m128*)(a0 + 0x350), *(__m128*)(a2)), _mm_andnot_ps(*(__m128*)(a0 + 0x350), *(__m128*)(a1))), *(__m128*)(a0 + 0x1f0)), 0x55), _mm_shuffle_ps(_mm_mul_ps(_mm_or_ps(_mm_and_ps(*(__m128*)(a0 + 0x350), *(__m128*)(a2)), _mm_andnot_ps(*(__m128*)(a0 + 0x350), *(__m128*)(a1))), *(__m128*)(a0 + 0x1f0)), _mm_mul_ps(_mm_or_ps(_mm_and_ps(*(__m128*)(a0 + 0x350), *(__m128*)(a2)), _mm_andnot_ps(*(__m128*)(a0 + 0x350), *(__m128*)(a1))), *(__m128*)(a0 + 0x1f0)), 0x0)), _mm_shuffle_ps(_mm_mul_ps(_mm_or_ps(_mm_and_ps(*(__m128*)(a0 + 0x350), *(__m128*)(a2)), _mm_andnot_ps(*(__m128*)(a0 + 0x350), *(__m128*)(a1))), *(__m128*)(a0 + 0x1f0)), _mm_mul_ps(_mm_or_ps(_mm_and_ps(*(__m128*)(a0 + 0x350), *(__m128*)(a2)), _mm_andnot_ps(*(__m128*)(a0 + 0x350), *(__m128*)(a1))), *(__m128*)(a0 + 0x1f0)), 0xaa)), _mm_shuffle_ps(_mm_mul_ps(_mm_or_ps(_mm_and_ps(*(__m128*)(a0 + 0x350), *(__m128*)(a2)), _mm_andnot_ps(*(__m128*)(a0 + 0x350), *(__m128*)(a1))), *(__m128*)(a0 + 0x1f0)), _mm_mul_ps(_mm_or_ps(_mm_and_ps(*(__m128*)(a0 + 0x350), *(__m128*)(a2)), _mm_andnot_ps(*(__m128*)(a0 + 0x350), *(__m128*)(a1))), *(__m128*)(a0 + 0x1f0)), 0xff))), _mm_add_ps(_mm_add_ps(_mm_add_ps(_mm_shuffle_ps(_mm_mul_ps(_mm_or_ps(_mm_and_ps(*(__m128*)(a0 + 0x360), *(__m128*)(a2)), _mm_andnot_ps(*(__m128*)(a0 + 0x360), *(__m128*)(a1))), *(__m128*)(a0 + 0x200)), _mm_mul_ps(_mm_or_ps(_mm_and_ps(*(__m128*)(a0 + 0x360), *(__m128*)(a2)), _mm_andnot_ps(*(__m128*)(a0 + 0x360), *(__m128*)(a1))), *(__m128*)(a0 + 0x200)), 0x55), _mm_shuffle_ps(_mm_mul_ps(_mm_or_ps(_mm_and_ps(*(__m128*)(a0 + 0x360), *(__m128*)(a2)), _mm_andnot_ps(*(__m128*)(a0 + 0x360), *(__m128*)(a1))), *(__m128*)(a0 + 0x200)), _mm_mul_ps(_mm_or_ps(_mm_and_ps(*(__m128*)(a0 + 0x360), *(__m128*)(a2)), _mm_andnot_ps(*(__m128*)(a0 + 0x360), *(__m128*)(a1))), *(__m128*)(a0 + 0x200)), 0x0)), _mm_shuffle_ps(_mm_mul_ps(_mm_or_ps(_mm_and_ps(*(__m128*)(a0 + 0x360), *(__m128*)(a2)), _mm_andnot_ps(*(__m128*)(a0 + 0x360), *(__m128*)(a1))), *(__m128*)(a0 + 0x200)), _mm_mul_ps(_mm_or_ps(_mm_and_ps(*(__m128*)(a0 + 0x360), *(__m128*)(a2)), _mm_andnot_ps(*(__m128*)(a0 + 0x360), *(__m128*)(a1))), *(__m128*)(a0 + 0x200)), 0xaa)), _mm_shuffle_ps(_mm_mul_ps(_mm_or_ps(_mm_and_ps(*(__m128*)(a0 + 0x360), *(__m128*)(a2)), _mm_andnot_ps(*(__m128*)(a0 + 0x360), *(__m128*)(a1))), *(__m128*)(a0 + 0x200)), _mm_mul_ps(_mm_or_ps(_mm_and_ps(*(__m128*)(a0 + 0x360), *(__m128*)(a2)), _mm_andnot_ps(*(__m128*)(a0 + 0x360), *(__m128*)(a1))), *(__m128*)(a0 + 0x200)), 0xff))), _mm_add_ps(_mm_add_ps(_mm_add_ps(_mm_shuffle_ps(_mm_mul_ps(_mm_or_ps(_mm_and_ps(*(__m128*)(a0 + 0x370), *(__m128*)(a2)), _mm_andnot_ps(*(__m128*)(a0 + 0x370), *(__m128*)(a1))), *(__m128*)(a0 + 0x210)), _mm_mul_ps(_mm_or_ps(_mm_and_ps(*(__m128*)(a0 + 0x370), *(__m128*)(a2)), _mm_andnot_ps(*(__m128*)(a0 + 0x370), *(__m128*)(a1))), *(__m128*)(a0 + 0x210)), 0x55), _mm_shuffle_ps(_mm_mul_ps(_mm_or_ps(_mm_and_ps(*(__m128*)(a0 + 0x370), *(__m128*)(a2)), _mm_andnot_ps(*(__m128*)(a0 + 0x370), *(__m128*)(a1))), *(__m128*)(a0 + 0x210)), _mm_mul_ps(_mm_or_ps(_mm_and_ps(*(__m128*)(a0 + 0x370), *(__m128*)(a2)), _mm_andnot_ps(*(__m128*)(a0 + 0x370), *(__m128*)(a1))), *(__m128*)(a0 + 0x210)), 0x0)), _mm_shuffle_ps(_mm_mul_ps(_mm_or_ps(_mm_and_ps(*(__m128*)(a0 + 0x370), *(__m128*)(a2)), _mm_andnot_ps(*(__m128*)(a0 + 0x370), *(__m128*)(a1))), *(__m128*)(a0 + 0x210)), _mm_mul_ps(_mm_or_ps(_mm_and_ps(*(__m128*)(a0 + 0x370), *(__m128*)(a2)), _mm_andnot_ps(*(__m128*)(a0 + 0x370), *(__m128*)(a1))), *(__m128*)(a0 + 0x210)), 0xaa)), _mm_shuffle_ps(_mm_mul_ps(_mm_or_ps(_mm_and_ps(*(__m128*)(a0 + 0x370), *(__m128*)(a2)), _mm_andnot_ps(*(__m128*)(a0 + 0x370), *(__m128*)(a1))), *(__m128*)(a0 + 0x210)), _mm_mul_ps(_mm_or_ps(_mm_and_ps(*(__m128*)(a0 + 0x370), *(__m128*)(a2)), _mm_andnot_ps(*(__m128*)(a0 + 0x370), *(__m128*)(a1))), *(__m128*)(a0 + 0x210)), 0xff))), _mm_add_ps(_mm_add_ps(_mm_add_ps(_mm_shuffle_ps(_mm_mul_ps(_mm_or_ps(_mm_and_ps(*(__m128*)(a0 + 0x380), *(__m128*)(a2)), _mm_andnot_ps(*(__m128*)(a0 + 0x380), *(__m128*)(a1))), *(__m128*)(a0 + 0x220)), _mm_mul_ps(_mm_or_ps(_mm_and_ps(*(__m128*)(a0 + 0x380), *(__m128*)(a2)), _mm_andnot_ps(*(__m128*)(a0 + 0x380), *(__m128*)(a1))), *(__m128*)(a0 + 0x220)), 0x55), _mm_shuffle_ps(_mm_mul_ps(_mm_or_ps(_mm_and_ps(*(__m128*)(a0 + 0x380), *(__m128*)(a2)), _mm_andnot_ps(*(__m128*)(a0 + 0x380), *(__m128*)(a1))), *(__m128*)(a0 + 0x220)), _mm_mul_ps(_mm_or_ps(_mm_and_ps(*(__m128*)(a0 + 0x380), *(__m128*)(a2)), _mm_andnot_ps(*(__m128*)(a0 + 0x380), *(__m128*)(a1))), *(__m128*)(a0 + 0x220)), 0x0)), _mm_shuffle_ps(_mm_mul_ps(_mm_or_ps(_mm_and_ps(*(__m128*)(a0 + 0x380), *(__m128*)(a2)), _mm_andnot_ps(*(__m128*)(a0 + 0x380), *(__m128*)(a1))), *(__m128*)(a0 + 0x220)), _mm_mul_ps(_mm_or_ps(_mm_and_ps(*(__m128*)(a0 + 0x380), *(__m128*)(a2)), _mm_andnot_ps(*(__m128*)(a0 + 0x380), *(__m128*)(a1))), *(__m128*)(a0 + 0x220)), 0xaa)), _mm_shuffle_ps(_mm_mul_ps(_mm_or_ps(_mm_and_ps(*(__m128*)(a0 + 0x380), *(__m128*)(a2)), _mm_andnot_ps(*(__m128*)(a0 + 0x380), *(__m128*)(a1))), *(__m128*)(a0 + 0x220)), _mm_mul_ps(_mm_or_ps(_mm_and_ps(*(__m128*)(a0 + 0x380), *(__m128*)(a2)), _mm_andnot_ps(*(__m128*)(a0 + 0x380), *(__m128*)(a1))), *(__m128*)(a0 + 0x220)), 0xff))), _mm_add_ps(_mm_add_ps(_mm_add_ps(_mm_shuffle_ps(_mm_mul_ps(_mm_or_ps(_mm_and_ps(*(__m128*)(a0 + 0x390), *(__m128*)(a2)), _mm_andnot_ps(*(__m128*)(a0 + 0x390), *(__m128*)(a1))), *(__m128*)(a0 + 0x230)), _mm_mul_ps(_mm_or_ps(_mm_and_ps(*(__m128*)(a0 + 0x390), *(__m128*)(a2)), _mm_andnot_ps(*(__m128*)(a0 + 0x390), *(__m128*)(a1))), *(__m128*)(a0 + 0x230)), 0x55), _mm_shuffle_ps(_mm_mul_ps(_mm_or_ps(_mm_and_ps(*(__m128*)(a0 + 0x390), *(__m128*)(a2)), _mm_andnot_ps(*(__m128*)(a0 + 0x390), *(__m128*)(a1))), *(__m128*)(a0 + 0x230)), _mm_mul_ps(_mm_or_ps(_mm_and_ps(*(__m128*)(a0 + 0x390), *(__m128*)(a2)), _mm_andnot_ps(*(__m128*)(a0 + 0x390), *(__m128*)(a1))), *(__m128*)(a0 + 0x230)), 0x0)), _mm_shuffle_ps(_mm_mul_ps(_mm_or_ps(_mm_and_ps(*(__m128*)(a0 + 0x390), *(__m128*)(a2)), _mm_andnot_ps(*(__m128*)(a0 + 0x390), *(__m128*)(a1))), *(__m128*)(a0 + 0x230)), _mm_mul_ps(_mm_or_ps(_mm_and_ps(*(__m128*)(a0 + 0x390), *(__m128*)(a2)), _mm_andnot_ps(*(__m128*)(a0 + 0x390), *(__m128*)(a1))), *(__m128*)(a0 + 0x230)), 0xaa)), _mm_shuffle_ps(_mm_mul_ps(_mm_or_ps(_mm_and_ps(*(__m128*)(a0 + 0x390), *(__m128*)(a2)), _mm_andnot_ps(*(__m128*)(a0 + 0x390), *(__m128*)(a1))), *(__m128*)(a0 + 0x230)), _mm_mul_ps(_mm_or_ps(_mm_and_ps(*(__m128*)(a0 + 0x390), *(__m128*)(a2)), _mm_andnot_ps(*(__m128*)(a0 + 0x390), *(__m128*)(a1))), *(__m128*)(a0 + 0x230)), 0xff))), _mm_setzero_ps())) == 0);
}
}   // namespace f4m_142914cb0
