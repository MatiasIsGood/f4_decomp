// src/f4staging/f4blk_1422f0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdlib.h>
#include <stdio.h>
#include <wchar.h>
#include <math.h>

// @f4 0x1422f6090
namespace f4m_1422f6090 {
namespace Scaleform {
namespace Heap {
struct HeapSegment
{
    char pad00[0x20];
    uint64_t UseCount;      // 0x20
};
}

namespace HeapPT {

struct TinyBlock
{
    TinyBlock* pPrev;               // 0x00
    TinyBlock* pNext;               // 0x08
    Heap::HeapSegment* pSegment;    // 0x10
};

struct TinyList
{
    TinyBlock* pPrev;
    TinyBlock* pNext;

    TinyBlock* GetFirst() const { return pNext; }
    bool IsNull(const TinyBlock* p) const { return p == (const TinyBlock*)this; }
};

class AllocEngine
{
private:
    void* allocTiny(unsigned int sizeIdx);
    void* allocSegmentTiny(unsigned int sizeIdx);

    char pad00[0x18];
    uint64_t MinAlignShift;             // 0x18
    char pad20[0x668 - 0x20];
    TinyList TinyBlocks[8];           // 0x668
    char pad6e8[0x720 - 0x6e8];
    uint64_t TinyFreeSpace;             // 0x720
};

// src: PC_PDB_2019 0x1422f6090
void* AllocEngine::allocTiny(unsigned int sizeIdx)
{
    TinyBlock* block = TinyBlocks[sizeIdx].GetFirst();
    if (TinyBlocks[sizeIdx].IsNull(block))
    {
        block = (TinyBlock*)allocSegmentTiny(sizeIdx);
        if (!block)
            return 0;
    }
    block->pPrev->pNext = block->pNext;
    block->pNext->pPrev = block->pPrev;
    block->pSegment->UseCount++;
    TinyFreeSpace -= (sizeIdx + 1) << MinAlignShift;
    return block;
}

}
}
}   // namespace f4m_1422f6090

// @f4 0x1422f6120
namespace f4m_1422f6120 {
namespace Scaleform {
namespace Alg {
unsigned char UpperBit(unsigned __int64 value);
}

namespace HeapPT {

// src: PC_PDB_2019 0x1422f6120
class AllocEngine {
    char pad0[0x28];
    unsigned __int64 Shift;
    char pad1[0x620];
    unsigned __int64 Base;
    char pad2[0x91];
    bool AllowDynaSize;
    char pad3[0x0e];
    unsigned __int64 Granularity;
    char pad4[0x18];
    unsigned __int64 Footprint;
    unsigned __int64 TinyFreeSpace;
    char pad5[0x30];

    unsigned __int64 calcDynaSize() const;
};

unsigned __int64 AllocEngine::calcDynaSize() const
{
    if (AllowDynaSize) {
        unsigned __int64 base = Base;
        unsigned __int64 footprint = Footprint;
        unsigned __int64 granularity = Granularity;
        unsigned __int64 shift = Shift;

        unsigned __int64 units = (footprint - (base << shift) - TinyFreeSpace + 16) >> 4;
        unsigned __int64 dyna = (granularity - 1) + units;
        dyna = (dyna / granularity) * granularity;

        unsigned char topBit = Scaleform::Alg::UpperBit(dyna);
        unsigned __int64 result = 1ULL << topBit;
        if (result < granularity)
            result = granularity;
        if (result > granularity * 4)
            result = granularity * 4;
        return result;
    }
    return Granularity;
}

} // namespace HeapPT
} // namespace Scaleform
}   // namespace f4m_1422f6120

// @f4 0x1422f61d0
namespace f4m_1422f61d0 {
namespace Scaleform {

class MemoryHeapPT;

class SysAllocPaged
{
public:
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3();
    virtual void Slot4();
    virtual bool Free(void* ptr, uint64_t size, uint64_t align);                // 0x28
    virtual void Slot6(); virtual void Slot7();
    virtual bool FreePartial(void* ptr, uint64_t size, uint64_t align);   // 0x40
};

namespace Heap {

struct HeapSegment
{
    HeapSegment* pPrev;                 // 0x00
    HeapSegment* pNext;                 // 0x08
    uint64_t SelfSize;                  // 0x10
    uint32_t SegType;                   // 0x18
    uint32_t Alignment;                 // 0x1c
    uint64_t UseCount;                  // 0x20
    MemoryHeapPT* pHeap;                // 0x28
    uint64_t DataSize;                  // 0x30
    uint8_t* pData;                     // 0x38
};

}

namespace HeapPT {

class PageTable
{
public:
    void UnmapRange(void* addr, uint64_t size);
};

class Bookkeeper
{
public:
    void Free(void* ptr, uint64_t size);
};

class LimitHandler
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void OnFree(MemoryHeapPT* heap, uint64_t size);                     // 0x10
};

}}

extern Scaleform::HeapPT::PageTable* DAT_1465819f0;

namespace Scaleform { namespace HeapPT {

class AllocEngine
{
public:
    void freeSegment(Heap::HeapSegment* seg);

    MemoryHeapPT* pHeap;                // 0x00
    SysAllocPaged* pSysAlloc;           // 0x08
    Bookkeeper* pBookkeeper;            // 0x10
    char pad18[0x718 - 0x18];
    uint64_t Footprint;                 // 0x718
    char pad720[0x748 - 0x720];
    LimitHandler* pLimHandler;          // 0x748
};

// src: PC_PDB_2019 0x1422f61d0
void AllocEngine::freeSegment(Heap::HeapSegment* seg)
{
    uint64_t dataSize = seg->DataSize;
    if (pLimHandler)
        pLimHandler->OnFree(pHeap, dataSize);
    Footprint -= dataSize;
    DAT_1465819f0->UnmapRange(seg->pData, dataSize);
    uint64_t alignment = (uint64_t)1 << seg->Alignment;
    if (seg->UseCount & 0x80000000)
    {
        Footprint -= seg->UseCount & 0x7FFFFFFF;
        pSysAlloc->FreePartial(seg->pData - (seg->UseCount & 0x7FFFFFFF), (seg->UseCount & 0x7FFFFFFF) + dataSize, alignment);
    }
    else
    {
        pSysAlloc->Free(seg->pData, dataSize, alignment > 0x1000 ? alignment : 0x1000);
    }
    seg->pPrev->pNext = seg->pNext;
    seg->pNext->pPrev = seg->pPrev;
    pBookkeeper->Free(seg, seg->SelfSize);
}

}}
}   // namespace f4m_1422f61d0

// @f4 0x1422f62c0
namespace f4m_1422f62c0 {
// src: PC_PDB_2019 0x1422f62c0
// Scaleform::HeapPT::AllocEngine::freeSegmentBitSet (Scaleform/Kernel/HeapPT/HeapPT_AllocEngine.cpp): under the global
// heap lock, releases the cached empty bit-set segment, then either caches the freed segment or releases it to the
// system when the footprint stays above the reserve.

struct _RTL_CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(_RTL_CRITICAL_SECTION* criticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(_RTL_CRITICAL_SECTION* criticalSection);

namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    // src: Scaleform (LockSafe: a critical section with a scoped locker)
    class LockSafe
    {
    public:
        class Locker
        {
        public:
            Locker(LockSafe* lock) : pLock(lock) { EnterCriticalSection((_RTL_CRITICAL_SECTION*)&pLock->cs); }
            ~Locker() { LeaveCriticalSection((_RTL_CRITICAL_SECTION*)&pLock->cs); }

            LockSafe* pLock;
        };

        char cs[0x28];   // 00 CRITICAL_SECTION
    };

    class MemoryHeapPT;
    class SysAllocPaged;

    namespace Heap
    {
        // src: PC_PDB_2019 (HeapSegment, 64 bytes)
        struct HeapSegment
        {
            HeapSegment*  pPrev;      // 00
            HeapSegment*  pNext;      // 08
            UPInt         SelfSize;   // 10
            unsigned long SegType;    // 18
            unsigned long Alignment;  // 1C
            UPInt         UseCount;   // 20
            MemoryHeapPT* pHeap;      // 28
            UPInt         DataSize;   // 30
            unsigned char* pData;     // 38
        };
    }

    namespace HeapPT
    {
        // src: PC_PDB_2019 (HeapRoot, reduced)
        class HeapRoot
        {
        public:
            LockSafe* GetLock() { return &RootLock; }

            char unk000[0x888];
            LockSafe RootLock;   // 888
        };

        struct BinLNode;

        // src: Scaleform (ListBin: the mask of non-empty lists and their roots)
        struct ListBin
        {
            UPInt     Mask;        // 00
            BinLNode* Roots[64];   // 08
        };

        // src: Scaleform (FreeBin)
        class FreeBin
        {
        public:
            UPInt GetTotalFreeSpace(UPInt shift) const { return FreeBlocks << shift; }

            ListBin ListBin1;     // 000
            ListBin ListBin2;     // 208
            ListBin ListBin3;     // 410
            UPInt   FreeBlocks;   // 618
        };

        // src: PC_PDB_2019 (AllocBitSet2)
        class AllocBitSet2
        {
        public:
            void ReleaseSegment(Heap::HeapSegment* seg);

            UPInt GetTotalFreeSpace() const { return Bin.GetTotalFreeSpace(MinAlignShift); }

            UPInt   MinAlignShift;   // 00
            UPInt   MinAlignMask;    // 08
            FreeBin Bin;             // 10
        };

        class Bookkeeper;

        // src: PC_PDB_2019 (AllocEngine, reduced)
        class AllocEngine
        {
        private:
            void freeSegment(Heap::HeapSegment* seg);
            void freeSegmentBitSet(Heap::HeapSegment* seg) throw();

            MemoryHeapPT*  pHeap;               // 000
            SysAllocPaged* pSysAlloc;           // 008
            Bookkeeper*    pBookkeeper;         // 010
            UPInt          MinAlignShift;       // 018
            UPInt          MinAlignMask;        // 020
            AllocBitSet2   Allocator;           // 028
            Heap::HeapSegment* SegmentList[2];  // 658
            char           TinyBlocks[0x80];    // 668
            bool           AllowTinyBlocks;     // 6E8
            bool           AllowDynaSize;       // 6E9
            bool           Valid;               // 6EA
            bool           HasRealloc;          // 6EB
            UPInt          SysGranularity;      // 6F0
            UPInt          Granularity;         // 6F8
            UPInt          Reserve;             // 700
            UPInt          Threshold;           // 708
            UPInt          SysDirectThreshold;  // 710
            UPInt          Footprint;           // 718
            UPInt          TinyFreeSpace;       // 720
            UPInt          SysDirectSpace;      // 728
            Heap::HeapSegment* pCachedBSeg;     // 730
            Heap::HeapSegment* pCachedTSeg;     // 738
        };
    }
}

extern Scaleform::HeapPT::HeapRoot* DAT_146591a08;   // Scaleform::HeapPT::GlobalRoot

namespace Scaleform { namespace HeapPT {

void AllocEngine::freeSegmentBitSet(Heap::HeapSegment* seg) throw()
{
    LockSafe::Locker lock(DAT_146591a08->GetLock());

    if (pCachedBSeg && pCachedBSeg != seg && pCachedBSeg->UseCount == 0)
    {
        Allocator.ReleaseSegment(pCachedBSeg);
        freeSegment(pCachedBSeg);
    }
    pCachedBSeg = 0;

    // Space in use by bit-set blocks (everything that is neither free nor tiny).
    UPInt bitSetUsed = Footprint - Allocator.GetTotalFreeSpace() - TinyFreeSpace;
    if (bitSetUsed && seg->DataSize <= Granularity * 4)
    {
        pCachedBSeg = seg;
    }
    else if (Footprint >= Reserve + seg->DataSize)
    {
        Allocator.ReleaseSegment(seg);
        freeSegment(seg);
    }
}

}}
}   // namespace f4m_1422f62c0

// @f4 0x1422f63b0
namespace f4m_1422f63b0 {
extern uint64_t DAT_146591a08;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void *);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void *);
extern void FUN_1422f61d0(uint64_t, uint64_t);

void FUN_1422f63b0(uint64_t argument1,uint64_t argument2)
{
  int64_t value1;

  value1 = DAT_146591a08;
  EnterCriticalSection((void *)(DAT_146591a08 + 0x888));
  FUN_1422f61d0((uint64_t)(argument1), (uint64_t)(argument2));
                     LeaveCriticalSection((void *)(value1 + 0x888));
  return;
}
}   // namespace f4m_1422f63b0

// @f4 0x1422f6520
namespace f4m_1422f6520 {
void* FUN_1422f4a60(void* allocator, size_t count, size_t flags);
void FUN_1422f4c20(void* allocator, void* destination, const void* source);

void* FUN_1422f6520(void* allocator, void* destination, const void* source, size_t sourceSize, size_t capacity, size_t index)
{
    void* result = FUN_1422f4a60(allocator, capacity, (size_t)1 << index);
    if (result != 0)
    {
        size_t copySize = sourceSize < capacity ? sourceSize : capacity;
        memcpy(result, source, copySize);
        FUN_1422f4c20(allocator, destination, source);
    }
    return result;
}
}   // namespace f4m_1422f6520

// @f4 0x1422f6820
namespace f4m_1422f6820 {
namespace Scaleform {

typedef uint64_t UPInt;

template <class T>
struct ListNode {
    T* pPrev;
    T* pNext;

    void RemoveNode() {
        pPrev->pNext = pNext;
        pNext->pPrev = pPrev;
    }
};

// List head: a sentinel node (member name is a guess).
template <class T, class B>
class List {
    ListNode<B> Root;
};

class MemoryHeap {
public:
    struct LimitHandler {
        virtual ~LimitHandler() {}
        virtual bool OnExceedLimit(MemoryHeap* heap, UPInt overLimit) = 0;
        virtual void OnFreeSegment(MemoryHeap* heap, UPInt freeingSize) = 0;
    };
};

class MemoryHeapPT : public MemoryHeap {
};

class SysAllocPaged {
public:
    struct Info;

    virtual ~SysAllocPaged() {}
    virtual bool initHeapEngine(const void* heapDesc);
    virtual bool shutdownHeapEngine();
    virtual void GetInfo(Info* i) const = 0;
    virtual void* Alloc(UPInt size, UPInt align) = 0;
    virtual bool Free(void* ptr, UPInt size, UPInt align) = 0;
    virtual bool ReallocInPlace(void* oldPtr, UPInt oldSize, UPInt newSize, UPInt align);
    virtual void* AllocSysDirect(UPInt size, UPInt alignment, UPInt* actualSize, UPInt* actualAlign);
    virtual bool FreeSysDirect(void* ptr, UPInt size, UPInt alignment);
};

namespace Heap {

struct HeapSegment : public ListNode<HeapSegment> {
    UPInt SelfSize;
    unsigned long SegType;
    unsigned long Alignment;
    UPInt UseCount;
    MemoryHeapPT* pHeap;
    UPInt DataSize;
    unsigned char* pData;
};

}

namespace HeapPT {

class PageTable {
public:
    void UnmapRange(void* start, UPInt size);
};

class Bookkeeper {
public:
    void Free(void* mem, UPInt size);
};

// Layout read from the FreeBin and AllocBitSet2 constructors; member names are reasoned.
class FreeBin {
    UPInt uiBinMask1;
    unsigned char* apBinRoots1[64];
    UPInt uiBinMask2;
    unsigned char* apBinRoots2[64];
    UPInt uiBinMask3;
    unsigned char* apBinRoots3[64];
    UPInt uiFreeBlockCount;
};

class AllocBitSet2 {
    UPInt uiAlignShift;
    UPInt uiAlignMask;
    FreeBin Bin;
};

class AllocEngine {
public:
    // Free tiny block linked in a TinyBlocks list.
    struct TinyBlock : public ListNode<TinyBlock> {
    };

private:
    void releaseSegmentTiny(Heap::HeapSegment* seg);

    MemoryHeapPT* pHeap;
    SysAllocPaged* pSysAlloc;
    Bookkeeper* pBookkeeper;
    UPInt uiAlignShift;
    UPInt uiAlignMask;
    AllocBitSet2 Allocator;
    List<Heap::HeapSegment, Heap::HeapSegment> SegmentList;
    List<TinyBlock, TinyBlock> TinyBlocks[8];
    bool AllowTinyBlocks;
    bool AllowDynaSize;
    bool Valid;
    bool HasRealloc;
    UPInt SysGranularity;
    UPInt Granularity;
    UPInt Reserve;
    UPInt Threshold;
    UPInt SysDirectThreshold;
    UPInt Footprint;
    UPInt TinyFreeSpace;
    UPInt SysDirectSpace;
    Heap::HeapSegment* pCachedBSeg;
    Heap::HeapSegment* pCachedTSeg;
    UPInt Limit;
    void* pLimHandler;
};

}
}

// global Scaleform page table pointer (symbol not bound in the map)
extern Scaleform::HeapPT::PageTable* DAT_1465819f0;

// src: PC_PDB_2019 0x1422f6820
void Scaleform::HeapPT::AllocEngine::releaseSegmentTiny(Heap::HeapSegment* seg)
{
    UPInt blockSize = (UPInt)((seg->SegType + 1) << uiAlignShift);
    UPInt numBlocks = seg->DataSize / blockSize;
    unsigned char* block = seg->pData;
    for (UPInt i = 0; i < numBlocks; ++i)
    {
        ((TinyBlock*)block)->RemoveNode();
        block += blockSize;
    }

    TinyFreeSpace -= seg->DataSize;
    UPInt dataSize = seg->DataSize;
    if (pLimHandler)
        ((MemoryHeap::LimitHandler*)pLimHandler)->OnFreeSegment(pHeap, dataSize);
    Footprint -= dataSize;
    DAT_1465819f0->UnmapRange(seg->pData, dataSize);

    UPInt alignment = (UPInt)1 << seg->Alignment;
    if (seg->UseCount & 0x80000000)
    {
        Footprint -= seg->UseCount & 0x7FFFFFFF;
        pSysAlloc->FreeSysDirect(seg->pData - (seg->UseCount & 0x7FFFFFFF), dataSize + (seg->UseCount & 0x7FFFFFFF), alignment);
    }
    else
    {
        pSysAlloc->Free(seg->pData, dataSize, alignment > 0x1000 ? alignment : 0x1000);
    }

    seg->RemoveNode();
    pBookkeeper->Free(seg, seg->SelfSize);
}
}   // namespace f4m_1422f6820

// @f4 0x1422f6960
namespace f4m_1422f6960 {
extern uint64_t FUN_1422f6ba0(uint64_t, uint64_t);

uint64_t * FUN_1422f6960(uint64_t *argument1,int64_t *argument2)
{
  char value1;

  *argument1 = 0;
  argument1[1] = 0;
  argument1[2] = 0;
  argument1[3] = 0;
  if (*argument2 != 0) {
    value1 = (char)FUN_1422f6ba0((uint64_t)(argument1), (uint64_t)(argument2[1] + 1));
    if (value1 != '\0') {
      memcpy((void *)(*argument1), (const void *)(*argument2), (size_t)(argument2[1] * 2 + 2));
    }
  }
  return argument1;
}
}   // namespace f4m_1422f6960

// @f4 0x1422f69c0
namespace f4m_1422f69c0 {
extern void* DAT_146577eb0;

struct Vtable_1422f69c0 {
    void* pad0[12];
    void (*unk60)(void* self, void* arg);
};

struct Object_1422f69c0 {
    void* field00;   
    uint64_t unk08;
    void* field10;   
};

void FUN_1422f69c0(Object_1422f69c0* self)
{
    void* value = self->field00;
    if (value == self->field10 || value == 0)
        return;

    void* global = DAT_146577eb0;
    Vtable_1422f69c0* vtable = *(Vtable_1422f69c0**)global;
    vtable->unk60(global, value);
}
}   // namespace f4m_1422f69c0

// @f4 0x1422f69e0
namespace f4m_1422f69e0 {
extern uint64_t FUN_142110020(uint64_t);
extern uint64_t FUN_1422f6ba0(uint64_t, uint64_t);

uint64_t * FUN_1422f69e0(uint64_t *argument1,uint64_t *argument2)
{
  uint64_t value1;
  char value2;
  int64_t value3;

  value3 = argument2[1];
  value1 = *argument2;
  if (value3 == -1) {
    value3 = FUN_142110020((uint64_t)(value1));
  }
  value2 = (char)FUN_1422f6ba0((uint64_t)(argument1), (uint64_t)(value3));
  if ((value2 != '\0') && (value3 != 0)) {
    memcpy((void *)(*argument1), (const void *)(value1), (size_t)(value3 * 2 + 2));
  }
  return argument1;
}
}   // namespace f4m_1422f69e0

// @f4 0x1422f6a50
namespace f4m_1422f6a50 {
extern void FUN_14211d2f0(uint64_t, uint64_t, uint64_t);
extern uint64_t FUN_142124f30(uint64_t);
extern uint64_t FUN_1422f6ba0(uint64_t, uint64_t);

uint64_t * FUN_1422f6a50(uint64_t *argument1,uint64_t *argument2)
{
  char value1;
  int64_t value2;

  value2 = FUN_142124f30((uint64_t)(argument2));
  value1 = (char)FUN_1422f6ba0((uint64_t)(argument1), (uint64_t)(value2));
  if ((value1 != '\0') && (value2 != 0)) {
    FUN_14211d2f0((uint64_t)(*argument1), (uint64_t)((int64_t)(*argument2 & 0xfffffffffffffffc) + 0xc), (uint64_t)(*(uint64_t *)(*argument2 & 0xfffffffffffffffc) & 0x7fffffffffffffff));
  }
  return argument1;
}
}   // namespace f4m_1422f6a50

// @f4 0x1422f6ac0
namespace f4m_1422f6ac0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void FUN_14211d2f0(void*, void*, __int64);
void* FUN_14211e120(void*, __int64);
unsigned char FUN_1422f6ba0(void*, void*);

void* FUN_1422f6ac0(Object* apArg1, void* apArg2)
{
    void* result = FUN_14211e120(apArg2, -1);
    unsigned char result2 = FUN_1422f6ba0(apArg1, result);
    if (result2 != 0)
    {
        if (result != 0)
        {
            FUN_14211d2f0(apArg1->m0, apArg2, -1);
        }
    }
    return apArg1;
}
}   // namespace f4m_1422f6ac0

// @f4 0x1422f6b20
namespace f4m_1422f6b20 {
uint64_t FUN_142110020(const uint16_t* str);
bool FUN_1422f6ba0(void* string, uint64_t length);

struct String_1422f6b20
{
    uint16_t* data;
};

static inline uint64_t CountChars_1422f6b20(const uint16_t* str)
{
    uint64_t length = 0;
    while (*str != 0)
    {
        ++str;
        ++length;
    }
    return length;
}

String_1422f6b20* FUN_1422f6b20(String_1422f6b20* string, const uint16_t* source)
{
    uint64_t length = CountChars_1422f6b20(source);

    if (length == 0xFFFFFFFFFFFFFFFFULL)
        length = FUN_142110020(source);

    if (FUN_1422f6ba0(string, length) && length != 0)
        memcpy(string->data, source, length * 2 + 2);

    return string;
}
}   // namespace f4m_1422f6b20

// @f4 0x1422f6ba0
namespace f4m_1422f6ba0 {
namespace Scaleform {
class WStringBuffer;
}
namespace Scaleform {
class WStringBuffer {
public:
    bool Resize(unsigned __int64 size);
};
}

extern int64_t * DAT_146577eb0;

// src: PC_PDB_2019 0x1422f6ba0
bool Scaleform::WStringBuffer::Resize(unsigned __int64 size)
{
    uint8_t *self = (uint8_t *)this;
    int64_t v1;
    int64_t v2;

    if ((size > *(uint64_t *)(self + 8)) && (size >= *(uint64_t *)(self + 0x18))) {
        v2 = (*(int64_t (**)(int64_t *, uint64_t, uint64_t))(*DAT_146577eb0 + 0x50))(DAT_146577eb0,size * 2 + 2,0);
        if (v2 != 0) {
            if (*(int64_t *)self != 0) {
                memcpy((void *)(v2),(const void *)(*(int64_t *)self),*(int64_t *)(self + 8) * 2 + 2);
            }
            *(uint16_t *)(v2 + size * 2) = 0;
            v1 = *(int64_t *)self;
            if ((v1 != *(int64_t *)(self + 0x10)) && (v1 != 0)) {
                (*(void (**)(int64_t *, int64_t))(*DAT_146577eb0 + 0x60))(DAT_146577eb0,v1);
            }
            *(int64_t *)self = v2;
            *(uint64_t *)(self + 8) = size;
            return true;
        }
        return false;
    }
    if (*(int64_t *)self != 0) {
        *(uint16_t *)(*(int64_t *)self + size * 2) = 0;
    }
    *(uint64_t *)(self + 8) = size;
    return true;
}
}   // namespace f4m_1422f6ba0

// @f4 0x1422f6c70
namespace f4m_1422f6c70 {
extern void FUN_14211d2f0(uint64_t, uint64_t, uint64_t);
extern uint64_t FUN_14211e120(uint64_t, uint64_t);
extern uint64_t FUN_1422f6ba0(uint64_t, uint64_t);

void FUN_1422f6c70(uint64_t *argument1,int64_t argument2,int64_t argument3)
{
  uint64_t value1;
  char value2;

  if (argument3 == -1) {
    argument3 = -1;
    do {
      argument3 = argument3 + 1;
    } while (*(char *)(argument2 + argument3) != '\0');
  }
  value1 = FUN_14211e120((uint64_t)(argument2), (uint64_t)(argument3));
  value2 = (char)FUN_1422f6ba0((uint64_t)(argument1), (uint64_t)(value1));
  if ((value2 != '\0') && (argument3 != 0)) {
    FUN_14211d2f0((uint64_t)(*argument1), (uint64_t)(argument2), (uint64_t)(argument3));
  }
  return;
}
}   // namespace f4m_1422f6c70

// @f4 0x1422f6ce0
namespace f4m_1422f6ce0 {
extern uint64_t FUN_142110020(uint64_t);
extern uint64_t FUN_1422f6ba0(uint64_t, uint64_t);

void FUN_1422f6ce0(uint64_t *argument1,uint64_t argument2,int64_t argument3)
{
  char value1;

  if (argument3 == -1) {
    argument3 = FUN_142110020((uint64_t)(argument2));
  }
  value1 = (char)FUN_1422f6ba0((uint64_t)(argument1), (uint64_t)(argument3));
  if ((value1 != '\0') && (argument3 != 0)) {
    memcpy((void *)(*argument1), (const void *)(argument2), (size_t)(argument3 * 2 + 2));
  }
  return;
}
}   // namespace f4m_1422f6ce0

// @f4 0x1422f6d40
namespace f4m_1422f6d40 {
// void Scaleform::WStringBuffer::StripTrailingNewLines()
// src: PC_PDB_2019 0x1422f6d40
namespace Scaleform {

class WStringBuffer
{
public:
    wchar_t* pText;
    __int64 Length;
    void StripTrailingNewLines();
};

// src: PC_PDB_2019 0x1422f6d40
void WStringBuffer::StripTrailingNewLines()
{
    __int64 len = Length;
    if (len > 0 && pText[len - 1] == 0)
        --len;
    for (__int64 i = len - 1; i >= 0; --i)
    {
        if (pText[i] != '\n' && pText[i] != '\r')
            break;
        --Length;
        pText[i] = 0;
    }
}

}
}   // namespace f4m_1422f6d40

// @f4 0x1422f6d90
namespace f4m_1422f6d90 {
struct CharBreakEntry_1422f6d90
{
    uint16_t Char;
    uint8_t Flags;
    uint8_t Pad;
};

extern CharBreakEntry_1422f6d90 DAT_1438723d0[0x71];

namespace Scaleform { namespace Render { namespace Text {

class WordWrapHelper
{
public:
    // src: PC_PDB_2019 0x1422f6d90
    static bool FindCharWithFlags(unsigned int wwMode, wchar_t c, unsigned int charBreakFlags);
};

bool WordWrapHelper::FindCharWithFlags(unsigned int wwMode, wchar_t c, unsigned int charBreakFlags)
{
    if (!(wwMode & 2))
        return false;
    long long l = 0;
    long long h = 0x70;
    while (l <= h)
    {
        long long mid = l + (h - l) / 2;
        wchar_t ch = DAT_1438723d0[mid].Char;
        if (c == ch)
            return (DAT_1438723d0[mid].Flags & charBreakFlags) != 0;
        if (c < ch)
            h = mid - 1;
        else
            l = mid + 1;
    }
    return false;
}

}}}
}   // namespace f4m_1422f6d90

// @f4 0x1422f6e10
namespace f4m_1422f6e10 {
// Finding the next non-white-space position in a text buffer for word wrapping; a line feed right after the
// white space is stepped over too. Positions past maxPos come back as "none".

namespace Scaleform {

typedef unsigned short UInt16;
typedef unsigned __int64 UPInt;

extern const UInt16 DAT_142eb5e00[];

inline int UnicodeCharIs(const UInt16* table, wchar_t charCode)
{
    unsigned offset = table[charCode >> 8];
    if (offset == 0)
        return 0;
    if (offset == 1)
        return 1;
    return (table[offset + ((charCode >> 4) & 15)] & (1 << (charCode & 15))) != 0;
}

inline int SFiswspace(wchar_t charCode)
{
    return UnicodeCharIs(DAT_142eb5e00, charCode);
}

namespace Render { namespace Text {

class WordWrapHelper
{
public:
    static UPInt FindNextNonWhiteSpace(const wchar_t* pbuffer, UPInt pos, UPInt maxPos);
};

// src: PC_PDB_2019 0x1422f6e10
UPInt WordWrapHelper::FindNextNonWhiteSpace(const wchar_t* pbuffer, UPInt pos, UPInt maxPos)
{
    wchar_t c;
    for (;;)
    {
        c = pbuffer[pos];
        if (!SFiswspace(c))
            break;
        ++pos;
    }
    if (pbuffer && c == '\n')
        ++pos;
    return (pos <= maxPos) ? pos : ~UPInt(0);
}

}}
}
}   // namespace f4m_1422f6e10

// @f4 0x1422f6ea0
namespace f4m_1422f6ea0 {
// Finding the previous position in a text buffer that is neither white space nor a line feed; none -> "none".

namespace Scaleform {

typedef unsigned short UInt16;
typedef unsigned __int64 UPInt;
typedef __int64 SPInt;
typedef unsigned long UInt32;

extern const UInt16 DAT_142eb5e00[];

inline int UnicodeCharIs(const UInt16* table, wchar_t charCode)
{
    unsigned offset = table[charCode >> 8];
    if (offset == 0)
        return 0;
    if (offset == 1)
        return 1;
    return (table[offset + ((charCode >> 4) & 15)] & (1 << (charCode & 15))) != 0;
}

inline int SFiswspace(wchar_t charCode)
{
    return UnicodeCharIs(DAT_142eb5e00, charCode);
}

namespace Render { namespace Text {

class WordWrapHelper
{
public:
    static UPInt FindPrevNonWhiteSpace(const wchar_t* pbuffer, UPInt pos);
};

// src: PC_PDB_2019 0x1422f6ea0
UPInt WordWrapHelper::FindPrevNonWhiteSpace(const wchar_t* pbuffer, UPInt pos)
{
    SPInt i = (SPInt)pos;
    for (; i >= 0; --i)
    {
        wchar_t c = pbuffer[i];
        if (!SFiswspace(c) && c != '\n')
            break;
    }
    return (i < 0) ? ~UPInt(0) : (UPInt)i;
}

}}
}
}   // namespace f4m_1422f6ea0

// @f4 0x1422f6f30
namespace f4m_1422f6f30 {
extern const uint16_t DAT_142eb5e00[];

namespace Scaleform {

typedef size_t UPInt;
typedef ptrdiff_t SPInt;

static const UPInt SF_MAX_UPINT = static_cast<UPInt>(-1);

inline int SFiswspace(wchar_t charCode) {
    unsigned i = DAT_142eb5e00[static_cast<UPInt>(charCode) >> 8];
    if (i == 0) {
        return 0;
    }
    if (i == 1) {
        return 1;
    }
    return (DAT_142eb5e00[i + ((charCode >> 4) & 15)] & (1 << (charCode & 15))) != 0;
}

namespace Render {
namespace Text {

class WordWrapHelper {
public:
    enum {
        WWT_Default = 0x00,
        WWT_Asian = 0x01,
        WWT_Prohibition = 0x02,
        WWT_NoHangulWrap = 0x04,
        WWT_All = WWT_Asian | WWT_Prohibition | WWT_NoHangulWrap
    };

    static bool IsWhiteSpaceChar(wchar_t c) {
        return SFiswspace(c) != 0;
    }

    static bool IsLineFeedChar(wchar_t c) {
        return c == L'\n';
    }

    static bool IsLineBreakOpportunityAt(unsigned int wwMode, wchar_t prevChar, wchar_t curChar);
    static UPInt FindNextNonWhiteSpace(const wchar_t* ptext, UPInt pos, UPInt maxPos);

    static UPInt FindPrevNonWhiteSpace(const wchar_t* ptext, UPInt pos) {
        SPInt i = static_cast<SPInt>(pos);
        for (; i >= 0; --i) {
            if (!IsWhiteSpaceChar(ptext[i]) && !IsLineFeedChar(ptext[i])) {
                break;
            }
        }
        return (i < 0) ? SF_MAX_UPINT : static_cast<UPInt>(i);
    }

    static UPInt SkipWhiteSpaceForward(const wchar_t* ptext, UPInt pos, UPInt maxPos) {
        while (IsWhiteSpaceChar(ptext[pos])) {
            ++pos;
        }
        if (ptext && IsLineFeedChar(ptext[pos])) {
            ++pos;
        }
        return (pos <= maxPos) ? pos : SF_MAX_UPINT;
    }

    static UPInt FindWordWrapPos(
        unsigned int wwMode,
        UPInt wordWrapPos,
        const wchar_t* pparaText,
        UPInt paraLen,
        UPInt lineStartPos,
        UPInt lineLen);
};

// src: PC_PDB_2019 0x1422f6f30
UPInt WordWrapHelper::FindWordWrapPos(
    unsigned int wwMode,
    UPInt wordWrapPos,
    const wchar_t* pparaText,
    UPInt paraLen,
    UPInt lineStartPos,
    UPInt lineLen) {
    (void)wordWrapPos;
    if ((wwMode & WWT_All) == 0 || lineLen == 0) {
        return SF_MAX_UPINT;
    }

    const wchar_t* plineText = pparaText + lineStartPos;
    UPInt maxLen = paraLen - lineStartPos;
    UPInt newPos = lineLen - 1;

    UPInt pos = newPos;
    for (; pos > 0; --pos) {
        if (IsWhiteSpaceChar(plineText[pos])) {
            UPInt eow = FindPrevNonWhiteSpace(plineText, pos);
            if (eow == SF_MAX_UPINT) {
                pos = SkipWhiteSpaceForward(plineText, pos + 1, maxLen - 1);
                break;
            }
            pos = eow + 1;
        }
        if (pos > 0 && IsLineBreakOpportunityAt(wwMode, plineText[pos - 1], plineText[pos])) {
            break;
        }
    }

    if (pos != 0) {
        UPInt nextPos = FindNextNonWhiteSpace(plineText, pos, maxLen - 1);
        newPos = (nextPos == SF_MAX_UPINT) ? newPos : nextPos;
    }

    return newPos;
}

} // namespace Text
} // namespace Render
} // namespace Scaleform
}   // namespace f4m_1422f6f30
