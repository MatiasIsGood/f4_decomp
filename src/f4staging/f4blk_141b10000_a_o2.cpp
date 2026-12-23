// src/f4staging/f4blk_141b10000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <windows.h>
#include <stddef.h>
#include "BSSpinLock.h"
#include <Windows.h>
#include <intrin.h>
#include "MemoryManager.h"

// @f4 0x141b1a0f0
namespace f4m_141b1a0f0 {
extern uint64_t DAT_145b5b6b0;

void FUN_141b1a0f0(uint64_t *argument1,uint32_t argument2)



{

  uint64_t uStackX_8;

  

  if (DAT_145b5b6b0 == 0) {

    QueryPerformanceFrequency((LARGE_INTEGER*)(&uStackX_8));

    DAT_145b5b6b0 = uStackX_8;

  }

  uStackX_8 = 0;

  QueryPerformanceCounter((LARGE_INTEGER*)(&uStackX_8));

  *argument1 = uStackX_8;

  *(uint32_t *)(argument1 + 7) = 0;

  argument1[1] = 0;

  argument1[2] = 0;

  argument1[3] = 0;

  if (argument2 == 0) {

    uStackX_8 = 0;

    QueryPerformanceCounter((LARGE_INTEGER*)(&uStackX_8));

    argument1[4] = ((uStackX_8 - *argument1) * 1000) / DAT_145b5b6b0 & 0xffffffff;

  }

  else {

    argument1[4] = (uint64_t)argument2;

  }

  *(uint8_t *)((int64_t)argument1 + 0x3c) = 0;

  return;

}
}   // namespace f4m_141b1a0f0

// @f4 0x141b1a1a0
namespace f4m_141b1a1a0 {
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceCounter(long long* count);

// src: Windows import (QueryPerformanceCounter); the current performance counter (a member form). Name unknown.
long long FUN_141b1a1a0(void* unused)
{
    long long count = 0;
    QueryPerformanceCounter(&count);
    return count;
}
}   // namespace f4m_141b1a1a0

// @f4 0x141b1a1d0
namespace f4m_141b1a1d0 {
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0x2a0];
	unsigned char u2a8;
};

extern void* DAT_142e0b068[];
void FUN_141b1e110(Object*, unsigned __int64, unsigned __int64, unsigned __int64, unsigned int, unsigned char, unsigned char);
void FUN_141b1e410(Object*);

Object* FUN_141b1a1d0(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned char auiArg4, unsigned char auiArg5)
{
	FUN_141b1e110(apThis, auiArg1, auiArg2, auiArg3, 0x10000, (unsigned char)((unsigned char)auiArg4), (unsigned char)((unsigned char)auiArg5));
	apThis->u2a8 = 0;
	apThis->pVtable = DAT_142e0b068;
	FUN_141b1e410(apThis);
	return apThis;
}
}   // namespace f4m_141b1a1d0

// @f4 0x141b1a220
namespace f4m_141b1a220 {
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0x2a0];
	unsigned char u2a8;
};

extern void* DAT_142e0b068[];
void FUN_141b1e110(Object*, unsigned __int64, unsigned __int64, unsigned __int64, unsigned int, unsigned char, unsigned char);

Object* FUN_141b1a220(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3)
{
	FUN_141b1e110(apThis, auiArg1, auiArg2, auiArg3, 0x10000, 0, 1);
	apThis->pVtable = DAT_142e0b068;
	apThis->u2a8 = 0;
	return apThis;
}
}   // namespace f4m_141b1a220

// @f4 0x141b1a260
namespace f4m_141b1a260 {
extern "C" {
    void FUN_141b1e470(void* param);
    void FUN_141b1e1e0(void* param);
}

extern "C" {
    const void* DAT_142e0b068[];
}

void FUN_141b1a260(void* param) {
    *(const void**)param = DAT_142e0b068;
    FUN_141b1e470(param);
    ((uint8_t*)param)[0x2a8] = 1;
    FUN_141b1e1e0(param);
}
}   // namespace f4m_141b1a260

// @f4 0x141b1a2a0
namespace f4m_141b1a2a0 {
void* FUN_141b1e630(void* heap, void* memory, unsigned long long size, bool flag);

// src: reasoned; FUN_141b1e630 with the 32-bit size widened and the flag set. Name unknown.
void* FUN_141b1a2a0(void* heap, void* memory, unsigned int size)
{
    return FUN_141b1e630(heap, memory, size, true);
}
}   // namespace f4m_141b1a2a0

// @f4 0x141b1a2c0
namespace f4m_141b1a2c0 {
// Frees a block back to the heap, when there is one.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: RTTI (IMemoryStore, IMemoryHeap); slots 00-09 after CommonLibF4 MemoryManager.h
class IMemoryHeap
{
public:
    virtual ~IMemoryHeap();
    virtual size_t Size(const void* block) const;
    virtual void GetMemoryStats(void* stats);
    virtual bool ContainsBlockImpl(const void* block) const;
    virtual void* AllocateAlignImpl(size_t size, uint32_t alignment);
    virtual void DeallocateAlignImpl(void*& block);
    virtual void* TryAllocateImpl(size_t size, uint32_t alignment);
    virtual const char* GetName() const;
    virtual void* Allocate(size_t size, uint32_t alignment);
    virtual void Deallocate(void* memory, uint32_t);
};

// src: RTTI (AbstractHeap)
class AbstractHeap : public IMemoryHeap
{
};

// src: RTTI (MemoryHeap)
class MemoryHeap : public AbstractHeap
{
public:
    void FUN_141b1a2c0(void* memory, uint32_t);   // MemoryHeap's Deallocate (slot 09)
    void FUN_141b1ee20(void* memory);              // the heap's own free
};

void MemoryHeap::FUN_141b1a2c0(void* memory, uint32_t)
{
    if (memory)
        FUN_141b1ee20(memory);
}
}   // namespace f4m_141b1a2c0

// @f4 0x141b1a2e0
namespace f4m_141b1a2e0 {
extern "C" uint64_t FUN_141b1a2e0(void* unk_rcx, uint64_t* unk_rdx_minus_0x20)
{
    uint64_t value = unk_rdx_minus_0x20[-4];
    uint64_t mask = 0x1fffffffffffffff;

    return value & mask;
}
}   // namespace f4m_141b1a2e0

// @f4 0x141b1a300
namespace f4m_141b1a300 {
// The bookkeeping header the heap keeps immediately in front of every block it hands out.
// src: RTTI (IMemoryHeap/MemoryHeap); the 0x20-byte layout and the size word are read from the machine code.
struct MemoryHeapBlockHeader {
    uint64_t sizeAndFlags;  // low 61 bits hold the requested size, the top three bits are flags
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

// MemoryHeap, virtual function slot 11: the total size of a heap block, header included.
// src: RTTI (MemoryHeap vtable, slot 11)
class MemoryHeap {
public:
    uint64_t GetSize(const void* block);
};

uint64_t MemoryHeap::GetSize(const void* block)
{
    const MemoryHeapBlockHeader* header =
        reinterpret_cast<const MemoryHeapBlockHeader*>(block) - 1;
    uint64_t size = header->sizeAndFlags & 0x1fffffffffffffffULL;
    return ((size + 0xf) & ~0xfULL) + 0x20;
}
}   // namespace f4m_141b1a300

// @f4 0x141b1a330
namespace f4m_141b1a330 {
void FUN_141b1e230();

void FUN_141b1a330(void)
{
    FUN_141b1e230();
    return;
}
}   // namespace f4m_141b1a330

// @f4 0x141b1a340
namespace f4m_141b1a340 {
int FUN_141b1a340()
{
    return 0;
}
}   // namespace f4m_141b1a340

// @f4 0x141b1a350
namespace f4m_141b1a350 {
// Null stub: returns zero.
int FUN_141b1a350() { return 0; }
}   // namespace f4m_141b1a350

// @f4 0x141b1a360
namespace f4m_141b1a360 {
extern "C" __declspec(dllimport) void* __stdcall VirtualAlloc(void* lpAddress, size_t dwSize, uint32_t flAllocationType, uint32_t flProtect);
extern "C" __declspec(dllimport) int __stdcall VirtualFree(void* lpAddress, size_t dwSize, uint32_t dwFreeType);

struct Allocator
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void Hook();
};

void* FUN_141b1a360(Allocator* alloc, size_t reserveSize, size_t size)
{
    void* base = VirtualAlloc(nullptr, reserveSize, 0x2000, 4);
    if (base && size)
    {
        alloc->Hook();
        void* result = VirtualAlloc(base, size, 0x1000, 4);
        if (!result)
        {
            VirtualFree(base, 0, 0x8000);
            return nullptr;
        }
        return base;
    }
    return base;
}
}   // namespace f4m_141b1a360

// @f4 0x141b1a400
namespace f4m_141b1a400 {
extern "C" __declspec(dllimport) int __stdcall VirtualFree(void* address, unsigned long long size, unsigned long freeType);

// src: Windows import (VirtualFree with MEM_RELEASE); releases the whole reservation. Name unknown.
int FUN_141b1a400(void* unused, void* address)
{
    return VirtualFree(address, 0, 0x8000);
}
}   // namespace f4m_141b1a400

// @f4 0x141b1a420
namespace f4m_141b1a420 {
// src: reasoned MemoryHeap::CreateMorePages
extern "C" __declspec(dllimport) void* __stdcall VirtualAlloc(void* addr, unsigned long long size, unsigned long type, unsigned long prot);
class AbstractHeap {
public:
  virtual void VSlot0(); virtual void VSlot1(); virtual void VSlot2(); virtual void VSlot3();
  virtual void VSlot4(); virtual void VSlot5(); virtual void VSlot6();
  virtual void Lock();
  char pad[0x38];
  unsigned int uiPageSize;
};
class MemoryHeap : public AbstractHeap {
public:
  virtual unsigned long long CreateMorePages(void* apMem, unsigned long long aiCurrentSize, unsigned long long aiRequestedBytes);
};
unsigned long long MemoryHeap::CreateMorePages(void* apMem, unsigned long long aiCurrentSize, unsigned long long aiRequestedBytes)
{
  unsigned long long size = (aiRequestedBytes - 1 + uiPageSize) & ~(uiPageSize - 1);
  Lock();
  if (!VirtualAlloc((char*)apMem + aiCurrentSize, size, 0x1000, 4))
    size = 0;
  return size;
}
}   // namespace f4m_141b1a420

// @f4 0x141b1a490
namespace f4m_141b1a490 {
typedef int BOOL;
typedef unsigned long DWORD;

extern "C" __declspec(dllimport) BOOL VirtualFree(void* lpAddress, size_t dwSize, DWORD dwFreeType);

// Page based heap from the game's memory manager; only the members used here are named.
class MemoryHeap // src: PDB 1.10.155
{
public:
    void* vtable;                       // 0x00
    char criticalSection[0x28];         // 0x08
    const char* pName;                  // 0x30
    unsigned __int64 minFreeBlockSize;  // 0x38
    unsigned int iPageSize;             // 0x40

    size_t CleanExtraPages(char* apMem, unsigned __int64 aiCurrentSize, unsigned __int64 aiFreeBytes);
};

// Decommits the whole free pages at the end of the heap and returns the bytes given back, 0 when nothing went.
size_t MemoryHeap::CleanExtraPages(char* apMem, unsigned __int64 aiCurrentSize, unsigned __int64 aiFreeBytes) // src: PDB 1.10.155
{
    unsigned int iPageSize = this->iPageSize;
    size_t currentSize = aiCurrentSize;

    aiFreeBytes &= ~(iPageSize - 1);
    if (aiFreeBytes >= iPageSize && VirtualFree(&apMem[currentSize - aiFreeBytes], aiFreeBytes, 0x4000) == 1)
        return aiFreeBytes;
    return 0;
}
}   // namespace f4m_141b1a490

// @f4 0x141b1a4e0
namespace f4m_141b1a4e0 {
extern "C" __declspec(dllimport) int __stdcall VirtualFree(void* address, size_t size, uint32_t freeType);
extern "C" void* DAT_142c17408;

struct Cls_141b1a4e0 {
    uint64_t unk00;
    uint8_t unk08[0x38];
    uint32_t unk40;
};

extern "C" void FUN_141b1a4e0(Cls_141b1a4e0* self, uint8_t* obj)
{
    uint64_t rax = *reinterpret_cast<uint64_t*>(obj);
    uint32_t r8d = self->unk40;
    uint8_t* rcx = obj + 0x3f;
    uint32_t r9d = ~(r8d - 1);
    rax &= 0x1fffffffffffffffULL;
    rcx += r8d;
    uint8_t* rdx = obj + 0x20;
    rcx = reinterpret_cast<uint8_t*>(reinterpret_cast<uintptr_t>(rcx) & r9d);
    rdx += rax;
    rdx = reinterpret_cast<uint8_t*>(reinterpret_cast<uintptr_t>(rdx) & r9d);
    if (rcx < rdx) {
        VirtualFree(rcx, static_cast<size_t>(rdx - rcx), 0x4000);
        *reinterpret_cast<uint64_t*>(obj) |= 0x2000000000000000ULL;
    }
}
}   // namespace f4m_141b1a4e0

// @f4 0x141b1a550
namespace f4m_141b1a550 {
struct Self { void** m_pVtable; };
typedef bool (*VFunc)(void* self);
bool FUN_141b1a550(Self* self, uint8_t* arg2)
{
    if (((VFunc*)*(void***)self)[10](self))
    {
        uint64_t flags = *(uint64_t*)(arg2 - 0x20);
        uint32_t hi = (uint32_t)(flags >> 0x3e);
        if ((hi & 1) == 0)
            return true;
    }
    return false;
}
}   // namespace f4m_141b1a550

// @f4 0x141b1a590
namespace f4m_141b1a590 {
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0x2a0];
	unsigned char u2a8;
};

extern void* DAT_142e0b068[];
extern void* DAT_142e0b118[];
void FUN_141b1e110(Object*, unsigned __int64, unsigned __int64, unsigned __int64, unsigned int, unsigned char, unsigned char);
void FUN_141b1e410(Object*);

Object* FUN_141b1a590(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned char auiArg4, unsigned char auiArg5)
{
	FUN_141b1e110(apThis, auiArg1, auiArg2, auiArg3, 0x10000, (unsigned char)((unsigned char)auiArg4), (unsigned char)((unsigned char)auiArg5));
	apThis->u2a8 = 0;
	apThis->pVtable = DAT_142e0b068;
	FUN_141b1e410(apThis);
	apThis->pVtable = DAT_142e0b118;
	return apThis;
}
}   // namespace f4m_141b1a590

// @f4 0x141b1a5f0
namespace f4m_141b1a5f0 {
extern "C" {
    void FUN_141b1e470(void* param);
    void FUN_141b1e1e0(void* param);
}

extern "C" {
    const void* DAT_142e0b068[];
}

void FUN_141b1a5f0(void* param) {
    *(const void**)param = DAT_142e0b068;
    FUN_141b1e470(param);
    ((uint8_t*)param)[0x2a8] = 1;
    FUN_141b1e1e0(param);
}
}   // namespace f4m_141b1a5f0

// @f4 0x141b1a630
namespace f4m_141b1a630 {
// src: PC_PDB_2019 0x141b1a630 (UnitTestMemoryHeap::TestMergeFreeBlocks, BSCore/MemoryHeap.cpp)
// Unit test: merges two neighbouring free blocks and checks the merged block covers both (the second block's
// 16-byte-aligned size plus its header) and that the heap counts one block less.

// src: PC_PDB_2019 (HeapBlock, reduced: the header sits right before the memory it hands out)
class HeapBlock
{
public:
    enum
    {
        HEADER_SIZE = 0x20,
        ALIGNMENT = 16
    };

    static HeapBlock* FromMemory(void* apMemory)
    {
        return reinterpret_cast<HeapBlock*>(static_cast<char*>(apMemory) - HEADER_SIZE);
    }

    unsigned __int64 GetSize() const { return uiSize; }
    bool IsFree() const { return bFree; }
    HeapBlock* GetNext() { return reinterpret_cast<HeapBlock*>(reinterpret_cast<char*>(this) + HEADER_SIZE + GetSize()); }

    unsigned __int64 uiSize : 61;   // 00
    unsigned __int64 bUnknown : 1;
    unsigned __int64 bFree : 1;
    unsigned __int64 bUnknown2 : 1;
    HeapBlock* pPrev;               // 08
};

// src: PC_PDB_2019 (AbstractHeap, reduced)
class AbstractHeap
{
protected:
    void MergeFreeBlocks(HeapBlock* apFirst, HeapBlock* apSecond);

public:
    char unk00[0x88];
    unsigned int uiBlockCount;   // 88
};

class MemoryHeap : public AbstractHeap
{
};

class UnitTestMemoryHeap : public MemoryHeap
{
public:
    bool TestMergeFreeBlocks(void* apFirstBlock, void* apSecondBlock);
};

bool UnitTestMemoryHeap::TestMergeFreeBlocks(void* apFirstBlock, void* apSecondBlock)
{
    unsigned int uiOldBlockCount = uiBlockCount;
    bool bResult = false;
    HeapBlock* pFirst;
    HeapBlock* pSecond;
    if (apFirstBlock < apSecondBlock)
    {
        pFirst = HeapBlock::FromMemory(apFirstBlock);
        pSecond = HeapBlock::FromMemory(apSecondBlock);
    }
    else
    {
        pFirst = HeapBlock::FromMemory(apSecondBlock);
        pSecond = HeapBlock::FromMemory(apFirstBlock);
    }

    if (pFirst->GetNext() == pSecond && pSecond->pPrev == pFirst)
    {
        unsigned __int64 uiExpectedSize = pFirst->GetSize() + HeapBlock::HEADER_SIZE
            + ((pSecond->GetSize() + HeapBlock::ALIGNMENT - 1) & ~static_cast<unsigned __int64>(HeapBlock::ALIGNMENT - 1));
        if (pFirst->IsFree() && pSecond->IsFree())
            MergeFreeBlocks(pFirst, pSecond);
        if (pFirst->GetSize() == uiExpectedSize)
        {
            if (uiOldBlockCount == uiBlockCount + 1)
                bResult = true;
        }
    }
    return bResult;
}
}   // namespace f4m_141b1a630

// @f4 0x141b1a710
namespace f4m_141b1a710 {
// UnitTestMemoryHeap::DeallocateWithoutDefragment  // src: PDB 1.10.155

extern "C" __declspec(dllimport) void EnterCriticalSection(void* cs);
extern "C" __declspec(dllimport) void LeaveCriticalSection(void* cs);

struct HeapBlock {
    uint64_t uiMemSize;      // 0x00
    HeapBlock* pPrevious;    // 0x08
    uint64_t FreeOrUsed;     // 0x10
    HeapBlock* pNextFree;    // 0x18
};

struct UnitTestMemoryHeap;
extern "C" void FUN_141b1f270(UnitTestMemoryHeap* self, HeapBlock* block);

struct BSCriticalSection {
    char CriticalSection[0x28];
};

struct CriticalSectionGuard {
    void* section;
    CriticalSectionGuard(void* s) : section(s) { EnterCriticalSection(section); }
    ~CriticalSectionGuard() { if (section != nullptr) LeaveCriticalSection(section); }
};

struct UnitTestMemoryHeap {
    void* vftable;                        // 0x00
    BSCriticalSection CriticalSectionO;   // 0x08
    char pad30[0x48];                     // 0x30
    uint64_t iBlockMemAllocated;          // 0x78

    void DeallocateWithoutDefragment(HeapBlock* apPointer);
};

void UnitTestMemoryHeap::DeallocateWithoutDefragment(HeapBlock* apPointer)
{
    if (apPointer != nullptr)
    {
        CriticalSectionGuard guard(&this->CriticalSectionO);
        iBlockMemAllocated += -32 - (((apPointer[-1].uiMemSize & 0x1fffffffffffffffULL) + 15) & ~15ULL);
        FUN_141b1f270(this, apPointer - 1);
    }
}
}   // namespace f4m_141b1a710

// @f4 0x141b1a7a0
namespace f4m_141b1a7a0 {
unsigned long long FUN_141b1f3e0(unsigned int size);

// src: reasoned layout: a table of pointers at +0x1a8
struct Heap_141b1a7a0 {
    char unk000[0x1a8];
    void* bins[1];  // 1a8
};

// src: reasoned; the bin for the size (FUN_141b1f3e0 gives the bin index). Name unknown.
void* FUN_141b1a7a0(const Heap_141b1a7a0* heap, unsigned int size)
{
    return heap->bins[FUN_141b1f3e0(size)];
}
}   // namespace f4m_141b1a7a0

// @f4 0x141b1a820
namespace f4m_141b1a820 {
extern "C" void* DAT_142e0b068;
extern "C" void FUN_141b1e470(void* self);
extern "C" void FUN_141b1e1e0(void* self);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" int DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct MemoryHeap_141b1a820 {
    void* vtable;
    uint8_t unk08[0x2a0];
    uint8_t unk2a8;
};

extern "C" MemoryHeap_141b1a820* FUN_141b1a820(MemoryHeap_141b1a820* self, int flags)
{
    self->vtable = &DAT_142e0b068;
    FUN_141b1e470(self);
    self->unk2a8 = 1;
    FUN_141b1e1e0(self);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_141b1a820

// @f4 0x141b1a890
namespace f4m_141b1a890 {
extern "C" void* DAT_142e0b068;
extern "C" void FUN_141b1e470(void* self);
extern "C" void FUN_141b1e1e0(void* self);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" int DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct MemoryHeap_141b1a820 {
    void* vtable;
    uint8_t unk08[0x2a0];
    uint8_t unk2a8;
};

extern "C" MemoryHeap_141b1a820* FUN_141b1a890(MemoryHeap_141b1a820* self, int flags)
{
    self->vtable = &DAT_142e0b068;
    FUN_141b1e470(self);
    self->unk2a8 = 1;
    FUN_141b1e1e0(self);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_141b1a890

// @f4 0x141b1a9c0
namespace f4m_141b1a9c0 {
// src: reasoned layout: a block base at +0x80 and its size at +0x48
struct Heap_141b1a9c0 {
    char unk00[0x48];
    unsigned long long size;  // 48
    char unk50[0x30];
    char* base;               // 80
};

// src: reasoned; true when the address lies inside the block. Name unknown.
bool FUN_141b1a9c0(const Heap_141b1a9c0* heap, const char* address)
{
    return address >= heap->base && address < heap->base + heap->size;
}
}   // namespace f4m_141b1a9c0

// @f4 0x141b1a9e0
namespace f4m_141b1a9e0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_141b1a9e0(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_141b1a9e0

// @f4 0x141b1a9f0
namespace f4m_141b1a9f0 {
// src: reasoned; sets bit 61 of the word. Name unknown.
void FUN_141b1a9f0(unsigned long long* word)
{
    *word |= 0x2000000000000000;
}
}   // namespace f4m_141b1a9f0

// @f4 0x141b1aa00
namespace f4m_141b1aa00 {
// src: reasoned; the size rounded up to 16 bytes plus a 32-byte header. Name unknown.
unsigned long long FUN_141b1aa00(unsigned long long size)
{
    return ((size + 15) & ~15ull) + 0x20;
}
}   // namespace f4m_141b1aa00

// @f4 0x141b1aa10
namespace f4m_141b1aa10 {
// src: PC_PDB_2019 (IMemoryStore : IMemoryStoreBase, IMemoryHeap : IMemoryStore). The constructor of IMemoryStore is
// 0x141b1dfc0 and has no entry in the shared symbol map, so it is called by its address.
void FUN_141b1dfc0(void* apThis);

class __declspec(novtable) IMemoryStore
{
public:
    IMemoryStore() { FUN_141b1dfc0(this); }
    virtual ~IMemoryStore();
};

class __declspec(novtable) IMemoryHeap : public IMemoryStore
{
};

// src: PC_PDB_2019 (class ZeroOverheadHeap, 56 bytes: IMemoryHeap at 0, then its own fields)
class ZeroOverheadHeap : public IMemoryHeap
{
public:
    ZeroOverheadHeap(unsigned __int64 aiSize, const char* apName, unsigned int aiPageSizeFlag);

    unsigned __int64 iSize;   // 0x08
    const char* pName;        // 0x10
    void* pHeap;              // 0x18
    void* pCurrentFree;       // 0x20
    int iAllocations;         // 0x28
    BSSpinLock Lock;          // 0x2c
};

// The lock's construction as it is inlined into the heaps that own one: both fields cleared, then the whole lock read
// back once (the read stays in the code because the lock count is volatile).
inline void InitSpinLock(BSSpinLock& aLock)
{
    aLock.owningThread = 0;
    aLock.lockCount = 0;
    // Q14: the dead read of the whole lock (8 bytes at +0x38) is part of the inlined construction
    (void)*(BSSpinLock*)&aLock;
}

// src: PC_PDB_2019 0x141b1aa10
ZeroOverheadHeap::ZeroOverheadHeap(unsigned __int64 aiSize, const char* apName, unsigned int aiPageSizeFlag)
{
    // aiPageSizeFlag is not used: the pages are reserved and committed read/write whatever it says
    pName = apName;
    iSize = aiSize;
    iAllocations = 0;
    InitSpinLock(Lock);
    pHeap = VirtualAlloc(0, aiSize, MEM_RESERVE, PAGE_READWRITE);
    if (pHeap)
    {
        if (!VirtualAlloc(pHeap, aiSize, MEM_COMMIT, PAGE_READWRITE))
        {
            VirtualFree(pHeap, 0, MEM_RELEASE);
            pHeap = 0;
        }
    }
    pCurrentFree = pHeap;
}
}   // namespace f4m_141b1aa10

// @f4 0x141b1aac0
namespace f4m_141b1aac0 {
extern "C" void* DAT_142e0b248;
extern "C" void* DAT_142c17408;
extern "C" void FUN_141b1e0b0(void* self);

extern "C" void FUN_141b1aac0(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    *reinterpret_cast<void**>(p) = &DAT_142e0b248;
    void* block = *reinterpret_cast<void**>(p + 0x18);
    if (block != nullptr) {
        typedef int (__stdcall *VirtualFreeFn)(void*, uint32_t, uint32_t);
        VirtualFreeFn VirtualFree = reinterpret_cast<VirtualFreeFn>(DAT_142c17408);
        VirtualFree(block, 0, 0x8000);
    }
    FUN_141b1e0b0(self);
}
}   // namespace f4m_141b1aac0

// @f4 0x141b1ab00
namespace f4m_141b1ab00 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
};

void* FUN_141b1ab00(UnkObject* self) {
    return self->unk10;
}
}   // namespace f4m_141b1ab00

// @f4 0x141b1ab10
namespace f4m_141b1ab10 {
class Heap_141b1ab10 {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void* Slot04(unsigned long long size, unsigned int alignment);
};

// src: reasoned; allocates the size with 8-byte alignment through vtable slot 4. Name unknown.
void* FUN_141b1ab10(Heap_141b1ab10* heap, unsigned long long size)
{
    return heap->Slot04(size, 8);
}
}   // namespace f4m_141b1ab10

// @f4 0x141b1ab30
namespace f4m_141b1ab30 {
class ZeroOverheadHeap;

void FUN_141b1ab30(ZeroOverheadHeap*)
{
}
}   // namespace f4m_141b1ab30

// @f4 0x141b1ab40
namespace f4m_141b1ab40 {
// src: reasoned layout: a block size at +8 and its base at +0x18
struct Block_141b1ab40 {
    void* unk00;              // 00
    unsigned long long size;  // 08
    void* unk10;              // 10
    char* base;               // 18
};

// src: reasoned; true when the address lies strictly after the base and before the end. Name unknown.
bool FUN_141b1ab40(const Block_141b1ab40* block, const char* address)
{
    return address > block->base && address < block->base + block->size;
}
}   // namespace f4m_141b1ab40

// @f4 0x141b1ab70
namespace f4m_141b1ab70 {
// src: RTTI — vtable slot 1 of ZeroOverheadHeap. Returns the size of a live
// block: the 64-bit value in the header just before the block is the end of
// the block, so the size is that value minus the block pointer. The first
// parameter is unused.
int64_t FUN_141b1ab70(void*, int64_t* p)
{
    return *(p - 1) - (int64_t)p;
}
}   // namespace f4m_141b1ab70

// @f4 0x141b1ab80
namespace f4m_141b1ab80 {
class Object_141b1ab80 {
public:
    virtual void Slot00();
    virtual char* Slot01();
};

// src: reasoned; four bytes past what vtable slot 1 returns. Name unknown.
char* FUN_141b1ab80(Object_141b1ab80* object)
{
    return object->Slot01() + 4;
}
}   // namespace f4m_141b1ab80

// @f4 0x141b1aba0
namespace f4m_141b1aba0 {
class ZeroOverheadHeap;

int FUN_141b1aba0(const ZeroOverheadHeap*)
{
    return 0;
}
}   // namespace f4m_141b1aba0

// @f4 0x141b1abb0
namespace f4m_141b1abb0 {
struct HeapStatistics
{
    size_t baseAddress;
    size_t reservedBytes;
    size_t committedBytes;
    int64_t usedBytes;
    uint32_t allocationCount;
    uint32_t freeBlockCount;
    size_t freeBytes;
    int64_t peakUsedBytes;
    size_t largestFreeBlock;
    size_t smallestFreeBlock;
    size_t heapOverhead;
    size_t freeListOverhead;
    int64_t blockOverhead;
};

struct ZeroOverheadHeap
{
    typedef size_t (*GetBaseMethod)(ZeroOverheadHeap*);
    const void* const* methods;
    uint32_t capacity;
    uint32_t alignment;
    void* region;
    int32_t regionStart;
    uint32_t allocationLimit;
    int32_t regionEnd;
    uint32_t allocationGranularity;
    int32_t allocationCount;
    uint32_t heapFlags;
    void* blockList;

    void FUN_141b1abb0(HeapStatistics* statistics);
};

void ZeroOverheadHeap::FUN_141b1abb0(HeapStatistics* statistics)
{
    if (statistics)
    {
        statistics->baseAddress = reinterpret_cast<GetBaseMethod>(methods[7])(this);
        statistics->reservedBytes = capacity;
        statistics->committedBytes = capacity;
        statistics->usedBytes = regionEnd - regionStart;
        statistics->allocationCount = allocationCount;
        statistics->freeBlockCount = 0;
        statistics->freeBytes = 0;
        statistics->peakUsedBytes = regionEnd - regionStart;
        statistics->largestFreeBlock = 0;
        statistics->smallestFreeBlock = 0;
        statistics->heapOverhead = sizeof(ZeroOverheadHeap);
        statistics->freeListOverhead = 0;
        statistics->blockOverhead = int64_t(allocationCount) * sizeof(uint32_t);
    }
}
}   // namespace f4m_141b1abb0

// @f4 0x141b1ac40
namespace f4m_141b1ac40 {
class DispatchInterface141b1ac40_13 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual uint64_t Invoke() = 0;
};

uint32_t FUN_141b1ac40(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface141b1ac40_13*>(arg1)->Invoke();
    *reinterpret_cast<uint64_t*>(arg2) = callResult1;
    const uint32_t value4 = *reinterpret_cast<const uint32_t*>(arg1 + 0x20);
    const uint32_t value5 = *reinterpret_cast<const uint32_t*>(arg1 + 0x18);
    *reinterpret_cast<uint64_t*>(arg2 + 0x8) = static_cast<uint64_t>((value4 - value5));
    const uint32_t value7 = *reinterpret_cast<const uint32_t*>(arg1 + 0x8);
    *reinterpret_cast<uint64_t*>(arg2 + 0x10) = static_cast<uint64_t>(value7);
    const uint32_t value9 = *reinterpret_cast<const uint32_t*>(arg1 + 0x8);
    *reinterpret_cast<uint32_t*>(arg2 + 0x20) = 0x38;
    *reinterpret_cast<uint64_t*>(arg2 + 0x18) = static_cast<uint64_t>(value9);
    const uint32_t value12 = *reinterpret_cast<const uint32_t*>(arg1 + 0x8);
    const uint32_t value13 = *reinterpret_cast<const uint32_t*>(arg2 + 0x8);
    *reinterpret_cast<uint64_t*>(arg2 + 0x28) = static_cast<uint64_t>((value12 - value13));
    return (value12 - value13);
}
}   // namespace f4m_141b1ac40

// @f4 0x141b1aca0
namespace f4m_141b1aca0 {
class ZeroOverheadHeap;

bool FUN_141b1aca0(const ZeroOverheadHeap*)
{
    return false;
}
}   // namespace f4m_141b1aca0

// @f4 0x141b1acb0
namespace f4m_141b1acb0 {
void FUN_1400244d0(BSSpinLock* lock, uint32_t reserved);

typedef volatile long interlocked_long;

class ZeroOverheadHeap {
public:
    // ZeroOverheadHeap vtable slot 4.  src: RTTI
    void* Allocate(uint64_t size, uint32_t alignment);

private:
    void* vtablePtr;
    void* base;
    void* unk10;
    uint64_t extent;
    uint64_t cur;
    uint32_t unk28;
    BSSpinLock lock;
};

void* ZeroOverheadHeap::Allocate(uint64_t size, uint32_t alignment) {
    void* result = nullptr;
    if (extent != 0) {
        if (alignment == 0)
            alignment = 8;

        BSSpinLock* spin = &lock;
        FUN_1400244d0(spin, 0);

        uintptr_t curPtr = (uintptr_t)cur;
        uintptr_t endPtr = (uintptr_t)base + extent;
        uintptr_t header = (curPtr + 7) & ~(uintptr_t)7;
        uintptr_t start = (header + 8 + (uintptr_t)(alignment - 1)) & ~(uintptr_t)(alignment - 1);
        uintptr_t next = start + size;
        if (next <= endPtr) {
            *(uintptr_t*)(start - 8) = next;
            result = (void*)start;
            cur = next;
        }

        if (spin) {
            uint32_t count = spin->lockCount;
            if (count - 1 == 0) {
                spin->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((interlocked_long*)&spin->lockCount, 0, count);
            } else {
                _InterlockedDecrement((interlocked_long*)&spin->lockCount);
            }
        }
    }
    return result;
}
}   // namespace f4m_141b1acb0

// @f4 0x141b1ad80
namespace f4m_141b1ad80 {
// src: reasoned layout: a block size at +8 and its base at +0x18
struct Block_141b1ad80 {
    void* unk00;              // 00
    unsigned long long size;  // 08
    void* unk10;              // 10
    char* base;               // 18
};

// src: reasoned; true when the address lies strictly after the base and before the end (a second heap type). Name unknown.
bool FUN_141b1ad80(const Block_141b1ad80* block, const char* address)
{
    return address > block->base && address < block->base + block->size;
}
}   // namespace f4m_141b1ad80

// @f4 0x141b1adb0
namespace f4m_141b1adb0 {
extern void* DAT_142e0b2c8[];

struct FUN_141b1adb0_Heap;
void FUN_141b1aa10(FUN_141b1adb0_Heap* heap, uint64_t size);

// Reasoned: UnitTestZeroOverheadHeap constructor: base heap set-up, then its own vtable.
struct FUN_141b1adb0_Heap
{
    FUN_141b1adb0_Heap* FUN_141b1adb0(uint32_t size);

    void** vtable;
};

FUN_141b1adb0_Heap* FUN_141b1adb0_Heap::FUN_141b1adb0(uint32_t size)
{
    FUN_141b1aa10(this, size);
    vtable = DAT_142e0b2c8;
    return this;
}
}   // namespace f4m_141b1adb0

// @f4 0x141b1ade0
namespace f4m_141b1ade0 {
extern "C" void* DAT_142e0b248;
extern "C" void* DAT_142c17408;
extern "C" void FUN_141b1e0b0(void* self);

extern "C" void FUN_141b1ade0(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    *reinterpret_cast<void**>(p) = &DAT_142e0b248;
    void* block = *reinterpret_cast<void**>(p + 0x18);
    if (block != nullptr) {
        typedef int (__stdcall *VirtualFreeFn)(void*, uint32_t, uint32_t);
        VirtualFreeFn VirtualFree = reinterpret_cast<VirtualFreeFn>(DAT_142c17408);
        VirtualFree(block, 0, 0x8000);
    }
    FUN_141b1e0b0(self);
}
}   // namespace f4m_141b1ade0

// @f4 0x141b1ae30
namespace f4m_141b1ae30 {
// The object under construction: its vtable pointer comes first.
struct ConstructedObject
{
    const void* vtable;  // 0x00
};

// Base constructor of the object.
void FUN_141b1dfc0(ConstructedObject* object);

extern const char DAT_142e0b1c8;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* FUN_141b1ae30(ConstructedObject* object)
{
    FUN_141b1dfc0(object);
    object->vtable = &DAT_142e0b1c8;
    return object;
}
}   // namespace f4m_141b1ae30

// @f4 0x141b1ae60
namespace f4m_141b1ae60 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class IMemoryHeap;

void FUN_141b1e0b0(IMemoryHeap* object);  // IMemoryHeap's destructor

// src: RTTI (slot 0 of IMemoryHeap's vtable, .?AVIMemoryHeap@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(IMemoryHeap* object, unsigned int flags)
{
    FUN_141b1e0b0(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141b1ae60

// @f4 0x141b1aec0
namespace f4m_141b1aec0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
};

extern int DAT_1438cce00;
extern unsigned char DAT_142e0b248[];
extern unsigned char DAT_1438cc980[];
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);
void* FUN_141b1e0b0(void*);
extern "C" __declspec(dllimport) void* __stdcall VirtualFree(void*, int, int);

void* FUN_141b1aec0(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142e0b248;
    if (apArg1->m18 != 0)
    {
        VirtualFree(apArg1->m18, 0, 0x8000);
    }
    FUN_141b1e0b0(apArg1);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141b1aec0

// @f4 0x141b1af40
namespace f4m_141b1af40 {
// FUN_141b1af40: ZeroOverheadHeap, virtual function slot 0 (deleting destructor): releases the
// reserved address range, runs the base heap teardown and returns the object to the
// small-block pool when bit 0 of a_flags asks for it.

extern "C" __declspec(dllimport) int __stdcall VirtualFree(void* a_address, unsigned long long a_size,
                                                           unsigned long a_freeType);

struct PoolState
{
    int state;
};

struct InstancePool
{
    unsigned char pad00[0x10];
};

extern InstancePool DAT_1438cc980;
extern PoolState DAT_1438cce00;

void FUN_141b0f450(InstancePool* a_pool, PoolState* a_state);
void FUN_141b0f2e0(InstancePool* a_pool, void* a_block, int a_unk);

class ZeroOverheadHeap
{
public:
    virtual ~ZeroOverheadHeap() {}

    ZeroOverheadHeap* FUN_141b1af40(unsigned int a_flags);
    void FUN_141b1e0b0();

    unsigned char pad08[0x10];
    void* memory;
};

ZeroOverheadHeap* ZeroOverheadHeap::FUN_141b1af40(unsigned int a_flags)
{
    this->ZeroOverheadHeap::~ZeroOverheadHeap();
    if (memory) {
        VirtualFree(memory, 0, 0x8000);
    }
    FUN_141b1e0b0();
    if (a_flags & 1) {
        if (DAT_1438cce00.state != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, this, 0);
    }
    return this;
}
}   // namespace f4m_141b1af40

// @f4 0x141b1afc0
namespace f4m_141b1afc0 {
extern unsigned char DAT_145b5bc5b;
extern unsigned char DAT_145b5bc60[];
extern void* DAT_1458cec18;
void* FUN_141b1b160(void*);

void FUN_141b1afc0()
{
    if (DAT_145b5bc5b == 0)
    {
        DAT_145b5bc5b = 1;
        if (DAT_1458cec18 == 0)
        {
            DAT_1458cec18 = FUN_141b1b160(DAT_145b5bc60);
        }
    }
}
}   // namespace f4m_141b1afc0
