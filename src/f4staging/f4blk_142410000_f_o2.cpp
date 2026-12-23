// src/f4staging/f4blk_142410000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x14241f0a0
namespace f4m_14241f0a0 {
extern "C" uint32_t FUN_14241f0e0(void* params, int64_t value, uint64_t raw);

struct ShiftInfo {
    int64_t shift;
};

struct Params {
    char before[0x38];
    int64_t origin;
    int64_t result;
};

uint64_t FUN_14241f0a0(ShiftInfo* info, Params* params, int64_t value, uint64_t raw) {
    int64_t shift = info->shift;
    uint64_t shiftedRaw = raw >> shift;
    uint32_t rounded = FUN_14241f0e0(&params->result, (value - params->origin) >> shift, shiftedRaw);
    return rounded + shift;
}
}   // namespace f4m_14241f0a0

// @f4 0x14241f0e0
namespace f4m_14241f0e0 {
namespace Scaleform
{
namespace Heap
{

class BitSet2
{
public:
    // src: PC_PDB_2019 0x14241f0e0
    static unsigned int GetAlignShift(const unsigned long* buf, unsigned __int64 start, unsigned __int64 num);
};

}
}

// src: PC_PDB_2019 0x14241f0e0
unsigned int Scaleform::Heap::BitSet2::GetAlignShift(const unsigned long* buf, unsigned __int64 start, unsigned __int64 num)
{
    unsigned __int64 n = num;
    if (n < 8)
    {
        unsigned __int64 index = n - 1 + start;
        return ((buf[index >> 4] >> ((2 * index) & 0x1E)) & 3) - 1;
    }

    unsigned __int64 index1 = n + (start - 1);
    unsigned __int64 index2 = start + (n - 2);
    unsigned __int64 index3 = start + (n - 3);
    unsigned int v3 = (buf[index3 >> 4] >> ((2 * index3) & 0x1E)) & 3;
    unsigned int v2 = (buf[index2 >> 4] >> ((2 * index2) & 0x1E)) & 3;
    unsigned int v1 = buf[index1 >> 4] >> ((2 * index1) & 0x1E);
    return ((v1 & 2) != 0) | (2 * ((v3 << 2) | v2));
}
}   // namespace f4m_14241f0e0

// @f4 0x14241f180
namespace f4m_14241f180 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint8_t unk40;
};

void* FUN_14241f180(UnkObject* self) {
    return &self->unk40;
}
}   // namespace f4m_14241f180

// @f4 0x14241f190
namespace f4m_14241f190 {
struct PageBlock
{
    char pad00[0x38];
    __int64 base;   // 38: start address of the block's memory
    char table[8];  // 40: page table passed to the lookup
};

__int64 FUN_1422f08e0(void* table, __int64 page);

// Converts an address inside a block to a page index (by the shift held in
// the first member), looks the page up and returns the result as a byte offset.
__int64 FUN_14241f190(__int64* shift, PageBlock* block, __int64 address)
{
    __int64 s = *shift;
    return FUN_1422f08e0(block->table, (address - block->base) >> s) << s;
}
}   // namespace f4m_14241f190

// @f4 0x14241f1c0
namespace f4m_14241f1c0 {
// src: Scaleform GFx 4.3.28, Src/Kernel/HeapPT/HeapPT_AllocBitSet2.cpp, AllocBitSet2::InitSegment
// src: PC_PDB_2019 0x14241f1c0
namespace Scaleform {

typedef unsigned long long UPInt;
typedef unsigned long      UInt32;
typedef unsigned long      UPIntHalf;
typedef unsigned char      UByte;

namespace Heap {

struct HeapSegment
{
    char            ListNode[16];
    UPInt           SelfSize;
    unsigned long   SegType;
    unsigned long   Alignment;
    UPInt           UseCount;
    void*           pHeap;
    UPInt           DataSize;
    UByte*          pData;
};

}

namespace HeapPT {

struct BinLNode
{
    BinLNode*           pPrev;
    BinLNode*           pNext;
    Heap::HeapSegment*  pSegment;
    UPIntHalf           ShortSize;
    UPIntHalf           Filler;
};

class BitSet2
{
public:
    static void ClearValue(UInt32* buf, UPInt idx)
    {
        buf[idx >> 4] &= ~(UInt32(3) << (2*idx & 30));
    }

    static void MarkFree(UInt32* buf, UPInt start, UPInt num)
    {
        ClearValue(buf, start);
        ClearValue(buf, start+num-1);
    }
};

class FreeBin
{
public:
    enum { BinSize = 8*sizeof(UPInt) };

    void FUN_1422f2ea0(UByte* node);

    void SetSize(UByte* node, UPInt blocks, UPInt shift)
    {
        UPInt bytes = blocks << shift;
        BinLNode* listNode = (BinLNode*)node;
        if (blocks < BinSize+1)
        {
            listNode->ShortSize =
            *(UPIntHalf*)(node + bytes - sizeof(UPIntHalf)) = UPIntHalf(blocks);
        }
        else
        {
            listNode->ShortSize =
            *(UPIntHalf*)(node + bytes - sizeof(UPIntHalf)) = UPIntHalf(BinSize+1);

            *(UPInt*)(node + sizeof(BinLNode)) =
            *(UPInt*)(node + bytes - 2*sizeof(UPInt)) = blocks;
        }
    }

    void MakeNode(Heap::HeapSegment* seg, UByte* data, UPInt blocks, UPInt shift)
    {
        SetSize(data, blocks, shift);
        ((BinLNode*)data)->pSegment = seg;
    }

    void Push(Heap::HeapSegment* seg, UByte* node, UPInt blocks, UPInt shift)
    {
        MakeNode(seg, node, blocks, shift);
        FUN_1422f2ea0(node);
    }

private:
    char Roots[1568];
};

class AllocBitSet2
{
public:
    static UInt32* GetBitSet(const Heap::HeapSegment* seg)
    {
        return (UInt32*)(((UByte*)seg) + sizeof(Heap::HeapSegment));
    }

    void InitSegment(Heap::HeapSegment* seg);

private:
    UPInt   MinAlignShift;
    UPInt   MinAlignMask;
    FreeBin Bin;
};

void AllocBitSet2::InitSegment(Heap::HeapSegment* seg)
{
    BitSet2::MarkFree(GetBitSet(seg), 0, seg->DataSize >> MinAlignShift);
    Bin.Push(seg, seg->pData, seg->DataSize >> MinAlignShift, MinAlignShift);
}

}
}
}   // namespace f4m_14241f1c0

// @f4 0x14241f250
namespace f4m_14241f250 {
struct SsoString {
    char           inlineData[0x10];
    const void*    source;
    uint32_t       length;
    uint32_t       reserved;
    uint64_t       capacity;
};

void FUN_14241f250(const void* src, SsoString* dest, uint64_t count, uint64_t shift)
{
    uint64_t bytes = count << shift;
    if (count < 0x41) {
        *(uint32_t*)((char*)dest + bytes - 4) = (uint32_t)count;
        dest->length = (uint32_t)count;
        dest->source = src;
    } else {
        *(uint32_t*)((char*)dest + bytes - 4) = 0x41;
        dest->length = 0x41;
        *(uint64_t*)((char*)dest + bytes - 0x10) = count;
        dest->capacity = count;
        dest->source = src;
    }
}
}   // namespace f4m_14241f250

// @f4 0x14241f290
namespace f4m_14241f290 {
// Writes one 2-bit symbol into a packed array of 32-bit words, sixteen symbols per word.
static inline void SetSymbol(uint32_t* words, size_t index, uint32_t symbol)
{
    size_t wordIndex = index / 16;
    size_t shift = index * 2 & 0x1e;
    words[wordIndex] = (words[wordIndex] & ~(3u << shift)) | (symbol << shift);
}

// Encodes a run of `length` symbols starting at `index`: a prefix that gives the length, then the value at the end.
void FUN_14241f290(uint32_t* words, size_t index, size_t length, size_t value)
{
    switch (length) {
    case 0:
    case 1:
        SetSymbol(words, index, 1);
        break;
    case 2:
        SetSymbol(words, index, 2);
        SetSymbol(words, index + 1, (uint32_t)value + 1);
        break;
    case 3:
    case 4:
    case 5:
        SetSymbol(words, index, 3);
        SetSymbol(words, index + 1, (uint32_t)length - 3);
        SetSymbol(words, index + length - 1, (uint32_t)value + 1);
        break;
    case 6:
    case 7:
        SetSymbol(words, index, 3);
        SetSymbol(words, index + 1, 3);
        SetSymbol(words, index + 2, 0);
        SetSymbol(words, index + 3, 0);
        SetSymbol(words, index + 4, (uint32_t)length - 6);
        SetSymbol(words, index + length - 1, (uint32_t)value + 1);
        break;
    default: {
        if (length < 38) {
            uint32_t extra = (uint32_t)length - 6;
            SetSymbol(words, index, 3);
            SetSymbol(words, index + 1, 3);
            SetSymbol(words, index + 2, extra >> 4);
            SetSymbol(words, index + 3, (extra >> 2) & 3);
            SetSymbol(words, index + 4, extra & 3);
        } else {
            SetSymbol(words, index, 3);
            SetSymbol(words, index + 1, 3);
            SetSymbol(words, index + 2, 3);
            words[(index * 2 + 6 + 31) / 32] = (uint32_t)length;
        }
        uint32_t code = (uint32_t)(value << 1) | 1;
        SetSymbol(words, index + length - 3, code >> 4);
        SetSymbol(words, index + length - 2, (code >> 2) & 3);
        SetSymbol(words, index + length - 1, code & 3);
        break;
    }
    }
}
}   // namespace f4m_14241f290

// @f4 0x14241f790
namespace f4m_14241f790 {
namespace Scaleform {

namespace Heap {

typedef unsigned char  UByte;
typedef unsigned long  UInt32;
typedef unsigned int   UInt32Half;
typedef unsigned __int64 UPInt;

class MemoryHeapPT;

// A mapped memory segment with an embedded bit-set right behind it.
struct HeapSegment
{
    HeapSegment* pPrev;
    HeapSegment* pNext;
    UPInt        SelfSize;
    UInt32       SegType;
    UInt32       Alignment;
    UPInt        UseCount;
    MemoryHeapPT* pHeap;
    UPInt        DataSize;
    UByte*       pData;
};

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

    static UPInt    GetBlockSize(const UInt32* buf, UPInt start);
    static void     MarkBusy(UInt32* buf, UPInt start, UPInt num, UPInt alignShift);
    static unsigned GetAlignShift(const UInt32* buf, UPInt start, UPInt num);
};

}  // namespace Heap

namespace HeapPT {

typedef unsigned char  UByte;
typedef unsigned long  UInt32;
typedef unsigned int   UInt32Half;
typedef unsigned __int64 UPInt;

using Scaleform::Heap::HeapSegment;

// Node embedded in a free block; the size follows it for big blocks.
struct BinLNode
{
    BinLNode*    pPrev;
    BinLNode*    pNext;
    HeapSegment* pSegment;
    UInt32Half   ShortSize;
    UInt32Half   Filler;
};

// Free-block container used by the page-table allocator.
class FreeBin
{
public:
    enum { BinSize = 8 * sizeof(UPInt) };

    static UInt32* GetBitSet(const HeapSegment* seg)
    {
        return (UInt32*)(((UByte*)seg) + sizeof(HeapSegment));
    }

    __forceinline static UPInt GetSize(const void* node)
    {
        UPInt size = ((const BinLNode*)node)->ShortSize;
        if (size < BinSize + 1)
        {
            return size;
        }
        return *(const UPInt*)((const UByte*)node + sizeof(BinLNode));
    }

    __forceinline static void SetSize(UByte* node, UPInt blocks, UPInt shift)
    {
        UPInt bytes = blocks << shift;
        BinLNode* listNode = (BinLNode*)node;
        if (blocks < BinSize + 1)
        {
            listNode->ShortSize =
            *(UInt32Half*)(node + bytes - sizeof(UInt32Half)) = UInt32Half(blocks);
        }
        else
        {
            listNode->ShortSize =
            *(UInt32Half*)(node + bytes - sizeof(UInt32Half)) = UInt32Half(BinSize + 1);

            *(UPInt*)(node + sizeof(BinLNode)) =
            *(UPInt*)(node + bytes - 2 * sizeof(UPInt)) = blocks;
        }
    }

    __forceinline static void MakeNode(HeapSegment* seg, UByte* data, UPInt blocks, UPInt shift)
    {
        SetSize(data, blocks, shift);
        ((BinLNode*)data)->pSegment = seg;
    }

    void Push(UByte* node);
    void Pull(UByte* node);

private:
    UPInt     Mask;
    BinLNode* Roots[BinSize];
};

enum { Heap_MinSize = 32 };

// Bit-set based page allocator, two bits per block.
class AllocBitSet2
{
public:
    static UInt32* GetBitSet(const HeapSegment* seg)
    {
        return (UInt32*)(((UByte*)seg) + sizeof(HeapSegment));
    }

    void* ReallocInPlace(HeapSegment* seg, void* oldPtr, UPInt newSize,
                         UPInt* oldSize);

private:
    UPInt   MinAlignShift;
    UPInt   MinAlignMask;
    FreeBin Bin;
};

// src: PC_PDB_2019 0x14241f790
void* AllocBitSet2::ReallocInPlace(HeapSegment* seg, void* oldPtr,
                                   UPInt newSize, UPInt* oldSize)
{
    UPInt   newBytes = newSize;
    UByte*  base     = seg->pData;
    UByte*  end      = base + seg->DataSize;
    UInt32* bitSet   = GetBitSet(seg);
    UPInt   shift    = MinAlignShift;
    UPInt   start    = ((UByte*)oldPtr - base) >> shift;
    UPInt   blocks   = Heap::BitSet2::GetBlockSize(bitSet, start);
    unsigned alignSh = Heap::BitSet2::GetAlignShift(bitSet, start, blocks);
    UPInt   alignMsk = (UPInt(1) << (alignSh + shift)) - 1;
    UPInt   oldBytes = blocks << shift;
    UByte*  nextAdj;

    *oldSize = oldBytes;
    newBytes = (newBytes + alignMsk) & ~alignMsk;

    if (newBytes > oldBytes)                // Grow
    {
        nextAdj = (UByte*)oldPtr + oldBytes;
        if (nextAdj < end &&
            Heap::BitSet2::GetValue(bitSet, start + blocks) == 0)
        {
            UPInt nextBytes = Bin.GetSize(nextAdj) << shift;
            if (newBytes <= oldBytes + nextBytes)
            {
                Bin.Pull(nextAdj);
                UPInt tailBytes = oldBytes + nextBytes - newBytes;
                if (tailBytes >= Heap_MinSize)
                {
                    UByte* tailBlock = (UByte*)oldPtr + newBytes;
                    Bin.MakeNode(seg, tailBlock, tailBytes >> shift, shift);
                    Bin.Push(tailBlock);

                    Heap::BitSet2::MarkFree(bitSet,
                                            (tailBlock - base) >> shift,
                                            tailBytes >> shift);
                }
                else
                {
                    newBytes += tailBytes;
                }
                Heap::BitSet2::MarkBusy(bitSet, start,
                                        newBytes >> shift, alignSh);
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
            nextTail = Bin.GetSize(nextAdj) << shift;
        }
        if (thisTail + nextTail >= Heap_MinSize)
        {
            if (nextTail)
            {
                Bin.Pull(nextAdj);
            }
            nextAdj   = (UByte*)oldPtr + newBytes;
            thisTail += nextTail;

            Bin.MakeNode(seg, nextAdj, thisTail >> shift, shift);
            Bin.Push(nextAdj);
            Heap::BitSet2::MarkBusy(bitSet, start,
                                    newBytes >> shift, alignSh);
            Heap::BitSet2::MarkFree(bitSet,
                                    (nextAdj - base) >> shift,
                                    thisTail >> shift);
        }
    }
    return oldPtr;
}

}  // namespace HeapPT
}  // namespace Scaleform
}   // namespace f4m_14241f790

// @f4 0x14241fac0
namespace f4m_14241fac0 {
struct Arg1;

struct Arg1
{
	char pad00[0x38];
	unsigned __int64 u38;
};

void FUN_1422f2770(unsigned __int64, unsigned __int64);

void FUN_14241fac0(unsigned __int64 auiArg0, Arg1* apArg1)
{
	FUN_1422f2770(auiArg0 + 0x10, apArg1->u38);
}
}   // namespace f4m_14241fac0

// @f4 0x14241fad0
namespace f4m_14241fad0 {
struct Object;

struct Member8_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x8];
	Member8_Object k8;
};

void FUN_142422fe0(Object*, unsigned __int64, unsigned __int64, unsigned __int64, void*, unsigned char);

Object* FUN_14241fad0(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3)
{
	FUN_142422fe0(apThis, auiArg1, auiArg2, auiArg3, &apThis->k8, 0x12);
	return apThis;
}
}   // namespace f4m_14241fad0

// @f4 0x14241fb40
namespace f4m_14241fb40 {
struct Object;

struct Object
{
	char* p0;
	char pad08[0x30];
	unsigned int u38;
	unsigned char u3c;
	char pad3d[0x3];
	unsigned __int64 u40;
};

extern char DAT_142f1a810[];
void FUN_1424230c0(Object*, unsigned __int64, unsigned __int64, unsigned int);

Object* FUN_14241fb40(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2)
{
	FUN_1424230c0(apThis, auiArg1, auiArg2, 0);
	apThis->p0 = DAT_142f1a810;
	apThis->u38 = 0;
	apThis->u3c = 0;
	apThis->u40 = 0;
	return apThis;
}
}   // namespace f4m_14241fb40

// @f4 0x14241fbb0
namespace f4m_14241fbb0 {
struct RefCountedBlock_14241fbb0
{
    long refCount;
};

struct Owner
{
    uint8_t unk00[0x40];
    RefCountedBlock_14241fbb0* block;
};

struct Allocator_14241fbb0
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60(void* block);
};

extern Allocator_14241fbb0* DAT_146577eb0;

void FUN_142423400(Owner* owner);

void FUN_14241fbb0(Owner* owner)
{
    RefCountedBlock_14241fbb0* block = owner->block;
    if (block != 0)
    {
        if (_InterlockedDecrement(&block->refCount) == 0)
            DAT_146577eb0->unk60(block);
    }
    FUN_142423400(owner);
}
}   // namespace f4m_14241fbb0

// @f4 0x14241fbf0
namespace f4m_14241fbf0 {
struct SharedBuffer
{
    long references;
};

struct Heap;
struct HeapDispatch
{
    void* precedingMethods[12];
    void (*free)(Heap* heap, SharedBuffer* buffer);
};
struct Heap
{
    HeapDispatch* dispatch;
};
extern Heap* DAT_146577eb0;

struct BufferOwner
{
    SharedBuffer* buffer;

    BufferOwner& FUN_14241fbf0(SharedBuffer* replacement);
};

BufferOwner& BufferOwner::FUN_14241fbf0(SharedBuffer* replacement)
{
    SharedBuffer* previous = buffer;
    if (previous && !_InterlockedDecrement(&previous->references))
    {
        Heap* heap = DAT_146577eb0;
        heap->dispatch->free(heap, previous);
    }
    buffer = replacement;
    return *this;
}
}   // namespace f4m_14241fbf0

// @f4 0x14241fc60
namespace f4m_14241fc60 {
void FUN_140003110(void *object);

extern void *DAT_142f1a740;

struct UnkObject {
    void *vftable;   // 00
};

// Releases the object when the delete flag is set.
UnkObject *FUN_14241fc60(UnkObject *object, unsigned char flags)
{
    object->vftable = &DAT_142f1a740;
    if (flags & 1)
        FUN_140003110(object);
    return object;
}
}   // namespace f4m_14241fc60

// @f4 0x14241fc90
namespace f4m_14241fc90 {
extern void* DAT_142f1a740[];
void FreeDefaultAlignedAllocation(void* apMemory);

void** FUN_14241fc90(void** apThis, unsigned int auiFlags)
{
	*apThis = DAT_142f1a740;
	if (auiFlags & 1)
		FreeDefaultAlignedAllocation(apThis);
	return apThis;
}
}   // namespace f4m_14241fc90

// @f4 0x14241fcc0
namespace f4m_14241fcc0 {
extern void* DAT_142f1a740[];
void FreeDefaultAlignedAllocation(void* apMemory);

void** FUN_14241fcc0(void** apThis, unsigned int auiFlags)
{
	*apThis = DAT_142f1a740;
	if (auiFlags & 1)
		FreeDefaultAlignedAllocation(apThis);
	return apThis;
}
}   // namespace f4m_14241fcc0

// @f4 0x14241fcf0
namespace f4m_14241fcf0 {
extern void* DAT_142f1a740[];
void FreeDefaultAlignedAllocation(void* apMemory);

void** FUN_14241fcf0(void** apThis, unsigned int auiFlags)
{
	*apThis = DAT_142f1a740;
	if (auiFlags & 1)
		FreeDefaultAlignedAllocation(apThis);
	return apThis;
}
}   // namespace f4m_14241fcf0

// @f4 0x14241fd20
namespace f4m_14241fd20 {
namespace Scaleform {

class MemoryHeap;

// src: PC_PDB_2019 (the global heap pointer at 0x146577eb0)
extern "C" MemoryHeap* DAT_146577eb0;

// src: reasoned (Scaleform::MemoryHeap; the v-table slot at +0x60 frees)
class MemoryHeap {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual void Unk40();
    virtual void Unk48();
    virtual void Unk50();
    virtual void Unk58();
    virtual void Free(void* apMemory);   // v-table +0x60
};

// src: reasoned (Scaleform::RefCountNTSImpl: count at +0)
class RefCounted {
public:
    volatile long m_refCount;   // +0x00
};

// src: reasoned (Scaleform::Render::Palette)
class Palette : public RefCounted {
};

// src: reasoned (Scaleform::Ptr)
template <class T>
class Ptr {
public:
    T* pObject;   // +0x00

    Ptr() : pObject(0) {}
    ~Ptr() throw()
    {
        T* p = pObject;
        if (p)
        {
            if (_InterlockedDecrement(&p->m_refCount) == 0)
                DAT_146577eb0->Free(p);
        }
    }
};

// src: PC_PDB_2019 (Scaleform's allocator base; the heap delete)
template <int N>
class NewOverrideBase {
public:
    static void operator delete(void* apMemory)
    {
        DAT_146577eb0->Free(apMemory);
    }
};

namespace Render {

// src: PC_PDB_2019 (Scaleform::Render::FileImageSource)
class FileImageSource {
public:
    virtual ~FileImageSource() throw();
    uint8_t m_pad008[0x30];   // to +0x38
};

namespace TGA {

// src: PC_PDB_2019 0x14241fd20 (Scaleform::Render::TGA::TGAFileImageSource)
//
// The scalar deleting destructor is induced the same way as
// 0x1423ae590: the `Ptr` member's inline release runs first, then the base
// destructor call (0x142423400), and the `if (flags & 1)` tail reaches the
// Scaleform heap through NewOverrideBase's operator delete.  Declaring the Ptr
// and base destructors `throw()` keeps cl from adding exception-cleanup states
// under /EHsc, so this function really is 86 bytes with the pack's own flags.
class TGAFileImageSource : public FileImageSource, public NewOverrideBase<326> {
public:
    int SourceFormat;             // +0x38
    unsigned char ImageDesc;      // +0x3c
    uint8_t m_pad03d[3];
    Ptr<Palette> pColorMap;       // +0x40
};

}
}
}

// Emit the v-table (and with it the deleting destructor).  Inline + address
// taken keeps every emitted function a COMDAT, so the checker's size rule
// selects the one 86-byte ??_G.
inline void ForceTgaVTable()
{
    Scaleform::Render::TGA::TGAFileImageSource kSource;
    (void)kSource;
}
typedef void (*TgaVTableFn)();
TgaVTableFn g_pTgaVTable = &ForceTgaVTable;
}   // namespace f4m_14241fd20

// @f4 0x14241ff60
namespace f4m_14241ff60 {
// Returns the fixed value 0x5; what the value means is not known yet.
int FUN_14241ff60()
{
    return 0x5;
}
}   // namespace f4m_14241ff60

// @f4 0x14241ff70
namespace f4m_14241ff70 {
// Returns the fixed value 0x1; what the value means is not known yet.
int FUN_14241ff70()
{
    return 0x1;
}
}   // namespace f4m_14241ff70

// @f4 0x14241ff80
namespace f4m_14241ff80 {
// Returns a constant nonzero status value.
// src: reasoned name -- unconditional "true"/success predicate.
int AlwaysTrue()
{
    return 1;
}
}   // namespace f4m_14241ff80

// @f4 0x14241ff90
namespace f4m_14241ff90 {
// Always false (a trivial override).
bool FUN_14241ff90()
{
    return false;
}
}   // namespace f4m_14241ff90

// @f4 0x14241ffa0
namespace f4m_14241ffa0 {
// Always true (a trivial override).
bool FUN_14241ffa0()
{
    return true;
}
}   // namespace f4m_14241ffa0

// @f4 0x14241ffb0
namespace f4m_14241ffb0 {
struct UnknownData
{
    uint32_t unknown000;
    uint32_t unknown004;
    uint32_t unknown008;
    uint32_t unknown00c;
    void* unknown010;
};

bool FUN_14241ffb0(const UnknownData* object)
{
    if (object->unknown000 != 0 && object->unknown008 != 0 && object->unknown010 != NULL)
        return true;
    return false;
}
}   // namespace f4m_14241ffb0

// @f4 0x14241ffd0
namespace f4m_14241ffd0 {
// Always false (a trivial override).
bool FUN_14241ffd0()
{
    return false;
}
}   // namespace f4m_14241ffd0
