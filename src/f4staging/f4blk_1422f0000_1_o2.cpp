// src/f4staging/f4blk_1422f0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1422f1040
namespace f4m_1422f1040 {
namespace Scaleform {
namespace HeapMH {

typedef unsigned char  UByte;
typedef unsigned long  UInt32;
typedef unsigned __int64 UPInt;

struct MagicHeader;
struct PageMH;
struct MagicHeadersInfo;
struct BinNodeMH;
struct ListBinMH;

// Trivial header prepended to an allocation; only its size matters here.
struct MagicHeader
{
    unsigned short Magic;
    unsigned short UseCount;
    UInt32         Index;
    void*          DebugHeader;
};

// A 4 KB page tracked by the magic-header allocator.
struct PageMH
{
    enum
    {
        PageSize    = 4096,
        UnitShift   = 4,
        UnitSize    = 1 << UnitShift,
        UnitMask    = UnitSize - 1,
        BitSetBytes = PageSize / UnitSize / 4,
        MaxBytes    = 512
    };

    PageMH* pPrev;
    PageMH* pNext;
    void*   pHeap;
    UByte*  Start;
};

// Pointers to the magic headers and the block bit-set found for a page.
struct MagicHeadersInfo
{
    MagicHeader* Header1;
    MagicHeader* Header2;
    UInt32*      BitSet;
    UByte*       AlignedStart;
    UByte*       AlignedEnd;
    UByte*       Bound;
    PageMH*      Page;
};

// Free-block node embedded in the free memory itself.
struct BinNodeMH
{
    UPInt   Prev;
    UPInt   Next;
    PageMH* Page;

    UPInt GetBlocks() const
    {
        return (Prev & 0xF) | ((Next & 0xF) << 4);
    }

    UPInt GetBytes() const
    {
        return GetBlocks() << PageMH::UnitShift;
    }

    static BinNodeMH* MakeNode(UByte* start, UPInt bytes, PageMH* page);
};

// Segregated free lists for the magic-header allocator.
struct ListBinMH
{
    enum { BinSize = 8 * sizeof(UPInt) };

    void Push(UByte* node);
    void Pull(UByte* node);

    UPInt      Mask;
    BinNodeMH* Roots[BinSize];
};

void GetMagicHeaders(UPInt pageStart, MagicHeadersInfo* headers);

}  // namespace HeapMH

namespace Heap {

typedef unsigned long    UInt32;
typedef unsigned __int64 UPInt;

// Two bits per block allocation bit-set operations.
class BitSet2
{
public:
    static unsigned GetValue(const UInt32* buf, UPInt idx)
    {
        return (buf[idx >> 4] >> (2 * idx & 30)) & 3;
    }

    static void ClearValue(UInt32* buf, UPInt idx)
    {
        buf[idx >> 4] &= ~(UInt32(3) << (2 * idx & 30));
    }

    // Marks the first and last block of a free run as empty.
    static void MarkFree(UInt32* buf, UPInt start, UPInt num)
    {
        ClearValue(buf, start);
        ClearValue(buf, start + num - 1);
    }

    static UPInt GetBlockSize(const UInt32* buf, UPInt start);
    static void  MarkBusy(UInt32* buf, UPInt start, UPInt num);
};

}  // namespace Heap

namespace HeapMH {

// Magic-header bit-set allocator with two bits per block.
class AllocBitSet2MH
{
public:
    void* ReallocInPlace(PageMH* page, void* oldPtr, UPInt newSize,
                         UPInt* oldSize, MagicHeadersInfo* headers);

private:
    ListBinMH Bin;
};

// src: PC_PDB_2019 0x1422f1040
void* AllocBitSet2MH::ReallocInPlace(PageMH* page, void* oldPtr, UPInt newSize,
                                     UPInt* oldSize, MagicHeadersInfo* headers)
{
    GetMagicHeaders(UPInt(page->Start), headers);
    headers->Page = page;

    UPInt  newBytes = newSize;
    UByte* base     = headers->AlignedStart;
    UByte* end      = headers->AlignedEnd;
    if ((UByte*)oldPtr < headers->Bound)
    {
        end = headers->Bound - sizeof(MagicHeader);
        if ((UByte*)headers->BitSet < headers->Bound)
            end -= PageMH::BitSetBytes;
    }

    UInt32* bitSet   = headers->BitSet;
    UPInt   start    = ((UByte*)oldPtr - base) >> PageMH::UnitShift;
    UPInt   blocks   = Heap::BitSet2::GetBlockSize(bitSet, start);
    UPInt   oldBytes = blocks << PageMH::UnitShift;
    UByte*  nextAdj;
    BinNodeMH* nextNode;
    UPInt   nextBytes;

    *oldSize = oldBytes;

    if (newBytes > oldBytes)                // Grow
    {
        nextAdj = (UByte*)oldPtr + oldBytes;
        if (nextAdj < end &&
            Heap::BitSet2::GetValue(bitSet, start + blocks) == 0)
        {
            nextNode  = (BinNodeMH*)nextAdj;
            nextBytes = nextNode->GetBytes();

            if (newBytes <= oldBytes + nextBytes)
            {
                Bin.Pull(nextAdj);
                UPInt tailBytes = oldBytes + nextBytes - newBytes;

                if (tailBytes)
                {
                    UByte* tailBlock = (UByte*)oldPtr + newBytes;
                    BinNodeMH::MakeNode(tailBlock, tailBytes, page);
                    Bin.Push(tailBlock);
                    Heap::BitSet2::MarkFree(bitSet,
                                            (tailBlock - base) >> PageMH::UnitShift,
                                            tailBytes >> PageMH::UnitShift);
                }
                Heap::BitSet2::MarkBusy(bitSet, start,
                                        newBytes >> PageMH::UnitShift);
                return oldPtr;
            }
        }
        return 0;   // Can't grow
    }

    if (newBytes < oldBytes)                // Shrink
    {
        UPInt thisTail = oldBytes - newBytes;
        UPInt nextTail = 0;

        nextAdj = (UByte*)oldPtr + oldBytes;
        if (nextAdj < end &&
            Heap::BitSet2::GetValue(bitSet, start + blocks) == 0)
        {
            nextNode = (BinNodeMH*)nextAdj;
            nextTail = nextNode->GetBytes();
        }
        if (thisTail + nextTail)
        {
            if (nextTail)
            {
                Bin.Pull(nextAdj);
            }
            nextAdj   = (UByte*)oldPtr + newBytes;
            thisTail += nextTail;

            BinNodeMH::MakeNode(nextAdj, thisTail, page);
            Bin.Push(nextAdj);
            Heap::BitSet2::MarkBusy(bitSet, start,
                                    newBytes >> PageMH::UnitShift);
            Heap::BitSet2::MarkFree(bitSet,
                                    (nextAdj - base) >> PageMH::UnitShift,
                                    thisTail >> PageMH::UnitShift);
        }
    }
    return oldPtr;
}

}  // namespace HeapMH
}  // namespace Scaleform
}   // namespace f4m_1422f1040

// @f4 0x1422f12d0
namespace f4m_1422f12d0 {
struct Local_1422f0a30;

struct Result_1422f12d0
{
    void* unk00;                 
    void* unk08;                 
    uint64_t unk10;              
    void* unk18;                 
    uint64_t unk20;              
    uint64_t unk28;              
    uint64_t unk30;              
    uint64_t unk38;              
};
void FUN_14211e890(void*,Local_1422f0a30*);
void FUN_14241cf40(void* manager, void* pointer);

void FUN_1422f12d0(void* manager, void* input)
{
    Result_1422f12d0 result;
    FUN_14211e890(input, (Local_1422f0a30*)&result);

    if (result.unk00 != 0)
        FUN_14241cf40(manager, result.unk18);

    if (result.unk08 != 0)
    {
        uint64_t capacity = result.unk28;
        void* pointer = (char*)result.unk08 + 0x10;
        if (result.unk10 > capacity)
            pointer = (char*)pointer + 0x40;
        FUN_14241cf40(manager, pointer);
    }
}
}   // namespace f4m_1422f12d0

// @f4 0x1422f1400
namespace f4m_1422f1400 {
struct BufferHolder_1422f1400
{
    uint8_t* buffer;
    uint64_t count;
};

void* FUN_14241d550(void* allocator, uint32_t size, uint32_t count);

bool FUN_1422f1400(BufferHolder_1422f1400* holder, void* allocator)
{
    if (holder->buffer == 0)
    {
        uint8_t* buffer = (uint8_t*)FUN_14241d550(allocator, 0x800, 0x800);
        holder->buffer = buffer;
        if (buffer == 0)
            return false;
        memset(buffer, 0, 0x800);
    }
    ++holder->count;
    return true;
}
}   // namespace f4m_1422f1400

// @f4 0x1422f1450
namespace f4m_1422f1450 {
struct ArrayState_1422f1450
{
    void* buffer;                
    uint64_t count;              
};

void* FUN_14241d550(void* allocator, uint32_t count, uint32_t itemSize);

bool FUN_1422f1450(ArrayState_1422f1450* state, void* allocator)
{
    if (state->buffer == 0) {
        state->buffer = FUN_14241d550(allocator, 0x1000, 0x800);
        if (state->buffer == 0)
            return false;
        memset(state->buffer, 0, 0x1000);
    }
    ++state->count;
    return true;
}
}   // namespace f4m_1422f1450

// @f4 0x1422f14a0
namespace f4m_1422f14a0 {
struct BufferHolder_1422f14a0 {
    uint8_t* buffer;
    uint64_t count;
};

void* FUN_14241d550(void* allocator, uint32_t count, uint32_t size);

bool FUN_1422f14a0(BufferHolder_1422f14a0* holder, void* allocator)
{
    if (holder->buffer == 0) {
        uint8_t* buffer = (uint8_t*)FUN_14241d550(allocator, 0x10000, 0x8000);
        holder->buffer = buffer;
        if (buffer == 0) {
            return false;
        }
        memset(buffer, 0, 0x10000);
    }
    ++holder->count;
    return true;
}
}   // namespace f4m_1422f14a0

// @f4 0x1422f14f0
namespace f4m_1422f14f0 {
struct BufferHolder_1422f14f0 {
    uint8_t* buffer;
    uint64_t count;
};

void* FUN_14241d550(void* allocator, uint32_t count, uint32_t size);

bool FUN_1422f14f0(BufferHolder_1422f14f0* holder, void* allocator)
{
    if (holder->buffer == 0) {
        uint8_t* buffer = (uint8_t*)FUN_14241d550(allocator, 0x10000, 0x8000);
        holder->buffer = buffer;
        if (buffer == 0) {
            return false;
        }
        memset(buffer, 0, 0x10000);
    }
    ++holder->count;
    return true;
}
}   // namespace f4m_1422f14f0

// @f4 0x1422f1540
namespace f4m_1422f1540 {
extern uint64_t DAT_146581a00;
extern uint64_t DAT_146581a08[];
extern void* DAT_1465819f0;

void* FUN_1422f1540()
{
    DAT_146581a00 = 0;

    uint64_t* p = DAT_146581a08;
    int count = 0xfff;
    do {
        p[0] = 0;
        p[1] = 0;
        p += 2;
        --count;
    } while (count >= 0);

    DAT_1465819f0 = &DAT_146581a00;
    return &DAT_146581a00;
}
}   // namespace f4m_1422f1540

// @f4 0x1422f1580
#pragma push_macro("Heap_Lv3_PageMask")
#pragma push_macro("Heap_Lv4_PageMask")
#pragma push_macro("Heap_Lv5_PageMask")
namespace f4m_1422f1580 {
// src: Scaleform GFx 4.3.28, Src/Kernel/HeapPT/HeapPT_PageTable.cpp, PageTable::MapRange (64-bit branch)
// src: PC_PDB_2019 0x1422f1580

namespace Scaleform { namespace HeapPT {

typedef size_t UPInt;

struct Starter {
    void* FUN_14241d550(UPInt size, UPInt align);
};

struct HeapSegment;
struct HeapHeader1 { HeapSegment* pSegment; };

template<class T, UPInt N> class HeapHeader
{
    T*    pTable;
    UPInt RefCount;
public:
    T* GetTable(UPInt i) const { return &pTable[i]; }
    bool AddRef(Starter* starter)
    {
        if (!pTable)
        {
            pTable = (T*)starter->FUN_14241d550(sizeof(T) * N, sizeof(void*) * N);
            if (!pTable)
                return false;
            memset(pTable, 0, sizeof(T) * N);
        }
        RefCount++;
        return true;
    }
};

typedef HeapHeader<HeapHeader1, 256>  HeapHeader2;
typedef HeapHeader<HeapHeader2, 256>  HeapHeader3;
typedef HeapHeader<HeapHeader3, 4096> HeapHeader4;
typedef HeapHeader<HeapHeader4, 4096> HeapHeader5;

enum {
    Heap_Lv2_PageShift = 20,
    Heap_Lv3_PageShift = 28,
    Heap_Lv4_PageShift = 40,
    Heap_Lv5_PageShift = 52,
    Heap_Lv2_TableSize = 256,
    Heap_Lv3_TableSize = 4096,
    Heap_Lv4_TableSize = 4096
};
#define Heap_Lv3_PageMask ((UPInt(1) << Heap_Lv3_PageShift) - 1)
#define Heap_Lv4_PageMask ((UPInt(1) << Heap_Lv4_PageShift) - 1)
#define Heap_Lv5_PageMask ((UPInt(1) << Heap_Lv5_PageShift) - 1)

class PageTable
{
public:
    bool MapRange(void* mem, UPInt size);
    void UnmapRange(void* mem, UPInt size);
private:
    Starter*     pStarter;
    HeapHeader5  RootTable[4096];
};

bool PageTable::MapRange(void* mem, UPInt size)
{
    UPInt address = (UPInt)mem;

    UPInt startIndex5 = address >> Heap_Lv5_PageShift;
    UPInt endIndex5   = (address + size - 1) >> Heap_Lv5_PageShift;

    for (UPInt i5 = startIndex5; i5 <= endIndex5; ++i5)
    {
        HeapHeader5* table5 = RootTable + i5;

        if (!table5->AddRef(pStarter))
        {
            UPInt badSize = (i5 - startIndex5) << Heap_Lv5_PageShift;
            UnmapRange(mem, badSize);
            return false;
        }

        UPInt i4 = 0;
        UPInt endIndex4 = Heap_Lv4_TableSize - 1;

        if (i5 == startIndex5)
            i4 = (address & Heap_Lv5_PageMask) >> Heap_Lv4_PageShift;
        if (i5 == endIndex5)
            endIndex4 = ((address + size - 1) & Heap_Lv5_PageMask) >> Heap_Lv4_PageShift;

        UPInt startIndex4 = i4;

        for (; i4 <= endIndex4; ++i4)
        {
            HeapHeader4* table4 = table5->GetTable(i4);

            if (!table4->AddRef(pStarter))
            {
                UPInt badSize = ((i5 - startIndex5) << Heap_Lv5_PageShift) +
                                ((i4 - startIndex4) << Heap_Lv4_PageShift);
                UnmapRange(mem, badSize);
                return false;
            }

            UPInt i3 = 0;
            UPInt endIndex3 = Heap_Lv3_TableSize - 1;

            if (i4 == startIndex4)
                i3 = (address & Heap_Lv4_PageMask) >> Heap_Lv3_PageShift;
            if (i4 == endIndex4)
                endIndex3 = ((address + size - 1) & Heap_Lv4_PageMask) >> Heap_Lv3_PageShift;

            UPInt startIndex3 = i3;

            for (; i3 <= endIndex3; ++i3)
            {
                HeapHeader3* table3 = table4->GetTable(i3);

                if (!table3->AddRef(pStarter))
                {
                    UPInt badSize = ((i5 - startIndex5) << Heap_Lv5_PageShift) +
                                    ((i4 - startIndex4) << Heap_Lv4_PageShift) +
                                    ((i3 - startIndex3) << Heap_Lv3_PageShift);
                    UnmapRange(mem, badSize);
                    return false;
                }

                UPInt i2 = 0;
                UPInt endIndex2 = Heap_Lv2_TableSize - 1;

                if (i3 == startIndex3)
                    i2 = (address & Heap_Lv3_PageMask) >> Heap_Lv2_PageShift;
                if (i3 == endIndex3)
                    endIndex2 = ((address + size - 1) & Heap_Lv3_PageMask) >> Heap_Lv2_PageShift;

                UPInt startIndex2 = i2;

                for (; i2 <= endIndex2; ++i2)
                {
                    HeapHeader2* table2 = table3->GetTable(i2);

                    if (!table2->AddRef(pStarter))
                    {
                        UPInt badSize = ((i5 - startIndex5) << Heap_Lv5_PageShift) +
                                        ((i4 - startIndex4) << Heap_Lv4_PageShift) +
                                        ((i3 - startIndex3) << Heap_Lv3_PageShift) +
                                        ((i2 - startIndex2) << Heap_Lv2_PageShift);
                        UnmapRange(mem, badSize);
                        return false;
                    }
                }
            }
        }
    }

    return true;
}

}}
}   // namespace f4m_1422f1580
#pragma pop_macro("Heap_Lv3_PageMask")
#pragma pop_macro("Heap_Lv4_PageMask")
#pragma pop_macro("Heap_Lv5_PageMask")

// @f4 0x1422f1990
namespace f4m_1422f1990 {
struct RefHolder_1422f1990
{
    void* object;             
    uint64_t refCount;        
};

void FUN_14241d560(void* destination, void* source, uint32_t flags, uint32_t size);

void FUN_1422f1990(RefHolder_1422f1990* holder, void* destination)
{
    if (--holder->refCount == 0)
    {
        FUN_14241d560(destination, holder->object, 0x800, 0x800);
        holder->object = 0;
    }
}
}   // namespace f4m_1422f1990

// @f4 0x1422f19d0
namespace f4m_1422f19d0 {
extern void FUN_14241d560(uint64_t, uint64_t, uint64_t, uint64_t);

void FUN_1422f19d0(uint64_t *argument1,uint64_t argument2)
{
  int64_t *value1;

  value1 = (int64_t *)(argument1 + 1);
  *value1 = *value1 + -1;
  if (*value1 == 0) {
    FUN_14241d560((uint64_t)(argument2), (uint64_t)(*argument1), (uint64_t)(0x1000), (uint64_t)(0x800));
    *argument1 = 0;
  }
  return;
}
}   // namespace f4m_1422f19d0

// @f4 0x1422f1a10
namespace f4m_1422f1a10 {
struct RefCounted_1422f1a10 {
    void* data;
    int64_t refCount;
};

void FUN_14241d560(void* target, void* data, uint32_t size, uint32_t flags);

void FUN_1422f1a10(RefCounted_1422f1a10* self, void* target)
{
    if (--self->refCount == 0) {
        FUN_14241d560(target, self->data, 0x10000, 0x8000);
        self->data = 0;
    }
}
}   // namespace f4m_1422f1a10

// @f4 0x1422f1a50
namespace f4m_1422f1a50 {
struct RefCounted_1422f1a50 {
    void* data;
    int64_t refCount;
};

void FUN_14241d560(void* target, void* data, uint32_t size, uint32_t flags);

void FUN_1422f1a50(RefCounted_1422f1a50* self, void* target)
{
    if (--self->refCount == 0) {
        FUN_14241d560(target, self->data, 0x10000, 0x8000);
        self->data = 0;
    }
}
}   // namespace f4m_1422f1a50

// @f4 0x1422f1a90
namespace f4m_1422f1a90 {
namespace Scaleform
{
	namespace Heap { struct HeapSegment; }

	namespace HeapPT
	{
		struct Level3 { Heap::HeapSegment** pTable; size_t Count; };
		struct Level2 { Level3* pTable; size_t Count; };
		struct Level1 { Level2* pTable; size_t Count; };
		struct Level0 { size_t Count; Level1* pTable; };

		class PageTable
		{
		public:
			bool RemapRange(void* mem, size_t newSize, size_t oldSize);
			void UnmapRange(void* mem, size_t size);
			bool MapRange(void* mem, size_t size);
			void SetSegmentInRange(size_t addr, size_t size, Heap::HeapSegment* seg);

			Heap::HeapSegment* GetSegmentFast(size_t addr) const
			{
				return RootTable[addr >> 52]
					.pTable[(addr >> 40) & 0xFFF]
					.pTable[(addr >> 28) & 0xFFF]
					.pTable[(unsigned char)(addr >> 20)]
					.pTable[(unsigned char)(addr >> 12)];
			}

			Level0 RootTable[1];
		};

		// src: PC_PDB_2019 0x1422f1a90
		bool PageTable::RemapRange(void* mem, size_t newSize, size_t oldSize)
		{
			if (newSize == oldSize)
				return true;
			Heap::HeapSegment* seg = GetSegmentFast((size_t)mem);
			bool ok = false;
			UnmapRange(mem, oldSize);
			if (MapRange(mem, newSize)) {
				oldSize = newSize;
				ok = true;
			} else {
				MapRange(mem, oldSize);
			}
			SetSegmentInRange((size_t)mem, oldSize, seg);
			return ok;
		}
	}
}
}   // namespace f4m_1422f1a90

// @f4 0x1422f1b80
namespace f4m_1422f1b80 {
namespace Scaleform {
namespace Heap {

struct HeapSegment;

}  // namespace Heap
}  // namespace Scaleform

namespace Scaleform {
namespace HeapPT {

typedef unsigned __int64 UPInt;

// One level-1 header points at the heap segment that owns its 4 KB page.
struct HeapHeader1
{
    Scaleform::Heap::HeapSegment* pSegment;
};

// Header of a page-table level: a pointer to the next table plus a reference
// count used while mapping and unmapping address ranges.
template<class T, UPInt N>
class HeapHeader
{
public:
    T* GetTable() const { return pTable; }
    T* GetTable(UPInt i) const { return &pTable[i]; }

private:
    T*    pTable;
    UPInt RefCount;
};

typedef HeapHeader<HeapHeader1, 256>  HeapHeader2;
typedef HeapHeader<HeapHeader2, 256>  HeapHeader3;
typedef HeapHeader<HeapHeader3, 4096> HeapHeader4;
typedef HeapHeader<HeapHeader4, 4096> HeapHeader5;

enum
{
    Heap_Lv1_PageShift = 12,
    Heap_Lv2_PageShift = 20,
    Heap_Lv3_PageShift = 28,
    Heap_Lv4_PageShift = 40,
    Heap_Lv5_PageShift = 52,
    Heap_Lv6_PageShift = 64,

    Heap_Lv1_TableSize = 1 << (Heap_Lv2_PageShift - Heap_Lv1_PageShift),
    Heap_Lv2_TableSize = 1 << (Heap_Lv3_PageShift - Heap_Lv2_PageShift),
    Heap_Lv3_TableSize = 1 << (Heap_Lv4_PageShift - Heap_Lv3_PageShift),
    Heap_Lv4_TableSize = 1 << (Heap_Lv5_PageShift - Heap_Lv4_PageShift),
    Heap_Lv5_TableSize = 1 << (Heap_Lv6_PageShift - Heap_Lv5_PageShift),

    Heap_Root_TableSize = Heap_Lv5_TableSize
};

static const UPInt Heap_Lv1_PageMask = (UPInt(1) << Heap_Lv1_PageShift) - 1;
static const UPInt Heap_Lv2_PageMask = (UPInt(1) << Heap_Lv2_PageShift) - 1;
static const UPInt Heap_Lv3_PageMask = (UPInt(1) << Heap_Lv3_PageShift) - 1;
static const UPInt Heap_Lv4_PageMask = (UPInt(1) << Heap_Lv4_PageShift) - 1;
static const UPInt Heap_Lv5_PageMask = (UPInt(1) << Heap_Lv5_PageShift) - 1;

class Starter;

class PageTable
{
public:
    void SetSegmentInRange(UPInt address, UPInt size,
                           Scaleform::Heap::HeapSegment* seg);

private:
    Starter*        pStarter;
    HeapHeader5     RootTable[Heap_Root_TableSize];
};

// src: PC_PDB_2019 0x1422f1b80
void PageTable::SetSegmentInRange(UPInt address, UPInt size,
                                  Scaleform::Heap::HeapSegment* seg)
{
    UPInt lastAddr = address + size - 1;

    UPInt startIndex5 = address >> Heap_Lv5_PageShift;
    UPInt endIndex5   = lastAddr >> Heap_Lv5_PageShift;

    for (UPInt i5 = startIndex5; i5 <= endIndex5; ++i5)
    {
        const HeapHeader5* table5 = RootTable + i5;

        UPInt startIndex4 = 0;
        UPInt endIndex4   = Heap_Lv4_TableSize - 1;

        if (i5 == startIndex5)
            startIndex4 = (address & Heap_Lv5_PageMask) >> Heap_Lv4_PageShift;

        if (i5 == endIndex5)
            endIndex4 = (lastAddr & Heap_Lv5_PageMask) >> Heap_Lv4_PageShift;

        for (UPInt i4 = startIndex4; i4 <= endIndex4; ++i4)
        {
            const HeapHeader4* table4 = table5->GetTable(i4);

            UPInt startIndex3 = 0;
            UPInt endIndex3   = Heap_Lv3_TableSize - 1;

            if ((i4 == startIndex4) && (i5 == startIndex5))
                startIndex3 = (address & Heap_Lv4_PageMask) >> Heap_Lv3_PageShift;

            if ((i4 == endIndex4) && (i5 == endIndex5))
                endIndex3 = (lastAddr & Heap_Lv4_PageMask) >> Heap_Lv3_PageShift;

            for (UPInt i3 = startIndex3; i3 <= endIndex3; ++i3)
            {
                const HeapHeader3* table3 = table4->GetTable(i3);

                UPInt startIndex2 = 0;
                UPInt endIndex2   = Heap_Lv2_TableSize - 1;

                if ((i3 == startIndex3) && (i4 == startIndex4) && (i5 == startIndex5))
                    startIndex2 = (address & Heap_Lv3_PageMask) >> Heap_Lv2_PageShift;

                if ((i3 == endIndex3) && (i4 == endIndex4) && (i5 == endIndex5))
                    endIndex2 = (lastAddr & Heap_Lv3_PageMask) >> Heap_Lv2_PageShift;

                for (UPInt i2 = startIndex2; i2 <= endIndex2; ++i2)
                {
                    const HeapHeader2* table2 = table3->GetTable(i2);

                    UPInt startIndex1 = 0;
                    UPInt endIndex1   = Heap_Lv1_TableSize - 1;

                    if ((i2 == startIndex2) && (i3 == startIndex3) &&
                        (i4 == startIndex4) && (i5 == startIndex5))
                        startIndex1 = (address & Heap_Lv2_PageMask) >> Heap_Lv1_PageShift;

                    if ((i2 == endIndex2) && (i3 == endIndex3) &&
                        (i4 == endIndex4) && (i5 == endIndex5))
                        endIndex1 = (lastAddr & Heap_Lv2_PageMask) >> Heap_Lv1_PageShift;

                    for (UPInt i1 = startIndex1; i1 <= endIndex1; ++i1)
                    {
                        HeapHeader1* table1 = table2->GetTable(i1);
                        table1->pSegment = seg;
                    }
                }
            }
        }
    }
}

}  // namespace HeapPT
}  // namespace Scaleform
}   // namespace f4m_1422f1b80

// @f4 0x1422f1e30
namespace f4m_1422f1e30 {
namespace Scaleform {
namespace Heap {

struct HeapSegment;

}  // namespace Heap
}  // namespace Scaleform

namespace Scaleform {
namespace HeapPT {

typedef unsigned __int64 UPInt;

class Starter;

// Frees a page-table block through the bootstrapping starter allocator.
extern "C" void FUN_14241d560(void* starter, void* block, UPInt size, UPInt align);

// One level-1 header points at the heap segment that owns its 4 KB page.
struct HeapHeader1
{
    Scaleform::Heap::HeapSegment* pSegment;
};

// Header of a page-table level: a pointer to the next table plus a reference
// count used while mapping and unmapping address ranges.
template<class T, UPInt N>
class HeapHeader
{
public:
    T* GetTable() const { return pTable; }
    T* GetTable(UPInt i) const { return &pTable[i]; }

    void Release(Starter* starter)
    {
        if (--RefCount == 0)
        {
            FUN_14241d560(starter, pTable, sizeof(T) * N, sizeof(void*) * N);
            pTable = 0;
        }
    }

private:
    T*    pTable;
    UPInt RefCount;
};

typedef HeapHeader<HeapHeader1, 256>  HeapHeader2;
typedef HeapHeader<HeapHeader2, 256>  HeapHeader3;
typedef HeapHeader<HeapHeader3, 4096> HeapHeader4;
typedef HeapHeader<HeapHeader4, 4096> HeapHeader5;
typedef HeapHeader5                    HeapHeaderRoot;

enum
{
    Heap_Lv1_PageShift = 12,
    Heap_Lv2_PageShift = 20,
    Heap_Lv3_PageShift = 28,
    Heap_Lv4_PageShift = 40,
    Heap_Lv5_PageShift = 52,
    Heap_Lv6_PageShift = 64,

    Heap_Lv1_TableSize = 1 << (Heap_Lv2_PageShift - Heap_Lv1_PageShift),
    Heap_Lv2_TableSize = 1 << (Heap_Lv3_PageShift - Heap_Lv2_PageShift),
    Heap_Lv3_TableSize = 1 << (Heap_Lv4_PageShift - Heap_Lv3_PageShift),
    Heap_Lv4_TableSize = 1 << (Heap_Lv5_PageShift - Heap_Lv4_PageShift),
    Heap_Lv5_TableSize = 1 << (Heap_Lv6_PageShift - Heap_Lv5_PageShift),

    Heap_Root_TableSize = Heap_Lv5_TableSize
};

static const UPInt Heap_Lv1_PageMask = (UPInt(1) << Heap_Lv1_PageShift) - 1;
static const UPInt Heap_Lv2_PageMask = (UPInt(1) << Heap_Lv2_PageShift) - 1;
static const UPInt Heap_Lv3_PageMask = (UPInt(1) << Heap_Lv3_PageShift) - 1;
static const UPInt Heap_Lv4_PageMask = (UPInt(1) << Heap_Lv4_PageShift) - 1;
static const UPInt Heap_Lv5_PageMask = (UPInt(1) << Heap_Lv5_PageShift) - 1;

class PageTable
{
public:
    void UnmapRange(void* mem, UPInt size);

private:
    Starter*        pStarter;
    HeapHeaderRoot  RootTable[Heap_Root_TableSize];
};

// src: PC_PDB_2019 0x1422f1e30
void PageTable::UnmapRange(void* mem, UPInt size)
{
    UPInt address = (UPInt)mem;

    UPInt startIndex5 = address >> Heap_Lv5_PageShift;
    UPInt endIndex5   = (address + size - 1) >> Heap_Lv5_PageShift;

    for (UPInt i5 = startIndex5; i5 <= endIndex5; ++i5)
    {
        HeapHeaderRoot* table5 = RootTable + i5;

        UPInt i4 = 0;
        UPInt endIndex4 = Heap_Lv4_TableSize - 1;

        if (i5 == startIndex5)
            i4 = (address & Heap_Lv5_PageMask) >> Heap_Lv4_PageShift;
        if (i5 == endIndex5)
            endIndex4 = ((address + size - 1) & Heap_Lv5_PageMask) >> Heap_Lv4_PageShift;

        UPInt startIndex4 = i4;

        for (; i4 <= endIndex4; ++i4)
        {
            HeapHeader4* table4 = table5->GetTable(i4);

            UPInt i3 = 0;
            UPInt endIndex3 = Heap_Lv3_TableSize - 1;

            if (i4 == startIndex4)
                i3 = (address & Heap_Lv4_PageMask) >> Heap_Lv3_PageShift;
            if (i4 == endIndex4)
                endIndex3 = ((address + size - 1) & Heap_Lv4_PageMask) >> Heap_Lv3_PageShift;

            UPInt startIndex3 = i3;

            for (; i3 <= endIndex3; ++i3)
            {
                HeapHeader3* table3 = table4->GetTable(i3);

                UPInt i2 = 0;
                UPInt endIndex2 = Heap_Lv2_TableSize - 1;

                if (i3 == startIndex3)
                    i2 = (address & Heap_Lv3_PageMask) >> Heap_Lv2_PageShift;
                if (i3 == endIndex3)
                    endIndex2 = ((address + size - 1) & Heap_Lv3_PageMask) >> Heap_Lv2_PageShift;

                for (; i2 <= endIndex2; ++i2)
                {
                    HeapHeader2* table2 = table3->GetTable(i2);

                    table2->Release(pStarter);
                }
                table3->Release(pStarter);
            }
            table4->Release(pStarter);
        }
        table5->Release(pStarter);
    }
}

}  // namespace HeapPT
}  // namespace Scaleform
}   // namespace f4m_1422f1e30
