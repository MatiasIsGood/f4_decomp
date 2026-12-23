// src/f4staging/f4blk_1419b0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <Windows.h>
#include "hkPlanarPrelude.h"
#include <windows.h>
#include <intrin.h>
#include <xmmintrin.h>

// @f4 0x1419bf150
namespace f4m_1419bf150 {
// src: PC_PDB_2019 (block type in the allocator declaration)
class hkBlockStreamBase
{
public:
    struct Block;
};

// src: reasoned from the native lock and the fixed allocator's member layout
class __declspec(align(16)) hkCriticalSection
{
public:
    CRITICAL_SECTION m_section;
};

// src: RTTI and virtual slots in the allocator hierarchy
class hkBlockStreamAllocator : public hkReferencedObject
{
public:
    virtual void blockAllocBatch(hkBlockStreamBase::Block** blocks, int nblocks) = 0;
    virtual void blockFreeBatch(hkBlockStreamBase::Block** blocks, int nblocks) = 0;
    virtual int getBytesUsed() const = 0; // src: reasoned from the memory size counter
};

// src: reasoned from the per-thread command buffer and its memory size counter
class hkMonitorStream
{
public:
    struct AddValueCommand
    {
        const char* m_command;
        float m_value;
    };

    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinus16;
};

// src: reasoned from the thread-local monitor stream lookup
extern hkThreadLocalData<hkMonitorStream*> DAT_145b02f18;

// src: PC_PDB_2019 (fixed allocator class and member layout)
class hkFixedBlockStreamAllocator : public hkBlockStreamAllocator
{
public:
    virtual void blockFreeBatch(hkBlockStreamBase::Block** blocks, int nblocks);

private:
    hkCriticalSection m_criticalSection;
    hkBlockStreamBase::Block* m_blocks;
    hkArray<hkBlockStreamBase::Block*, hkContainerHeapAllocator> m_freeList;
    int m_capacity;
    int m_minFreeListSize;
    hkBool m_dontDeallocate;
    hkBool m_enableAllocationTimerInfo;
};

// src: PC_PDB_2019 0x1419bf150
void hkFixedBlockStreamAllocator::blockFreeBatch(hkBlockStreamBase::Block** blocks, int nblocks)
{
    if (nblocks == 0)
        return;

    EnterCriticalSection(&m_criticalSection.m_section);

    // Q14: Walk the input with a pointer and count.
    for (int i = 0; i < nblocks; ++i, ++blocks)
    {
        hkBlockStreamBase::Block* block = *blocks;
        if (block)
            m_freeList.pushBackUnchecked(block);
    }

    if (m_enableAllocationTimerInfo)
    {
        hkMonitorStream& stream = *DAT_145b02f18.getData();
        if (stream.m_end < stream.m_capacityMinus16)
        {
            hkMonitorStream::AddValueCommand* __restrict command =
                reinterpret_cast<hkMonitorStream::AddValueCommand*>(stream.m_end);
            // Q14: Keep the command payload separate from the stream and allocator.
            command->m_command = "MiMemSizeUsed";
            command->m_value = static_cast<float>(getBytesUsed());
            stream.m_end = reinterpret_cast<char*>(command + 1);
        }
    }

    LeaveCriticalSection(&m_criticalSection.m_section);
}
}   // namespace f4m_1419bf150

// @f4 0x1419bf220
namespace f4m_1419bf220 {
struct UnkObject_1419bf220 {
    uint8_t unk00[0x50];   
    uint32_t unk50;        
    uint32_t unk54;        
    uint32_t unk58;        
};

uint64_t FUN_1419bf220(UnkObject_1419bf220* obj)
{
    return (uint64_t)(uint32_t)(obj->unk58 - obj->unk50) << 12;
}
}   // namespace f4m_1419bf220

// @f4 0x1419bf240
namespace f4m_1419bf240 {
struct UnkObject_1419bf240 {
    uint8_t unk00[0x58];
    int unk58;
    int unk5c;
};

uint64_t FUN_1419bf240(UnkObject_1419bf240* obj)
{
    return (uint64_t)(uint32_t)(obj->unk58 - obj->unk5c) << 12;
}
}   // namespace f4m_1419bf240

// @f4 0x1419bf260
namespace f4m_1419bf260 {
// Block-stream allocator with fixed-size blocks.  // src: PDB 1.10.155
struct hkFixedBlockStreamAllocator  // src: PC_PDB_2019 0x1419bf260
{
    virtual unsigned __int64 getCapacity() const;  // src: PC_PDB_2019 0x1419bf260
    char pad[0x50];
    int m_capacity;  // src: PDB 1.10.155
};

unsigned __int64 hkFixedBlockStreamAllocator::getCapacity() const  // src: PC_PDB_2019 0x1419bf260
{
    return (unsigned __int64)(unsigned int)m_capacity << 12;
}
}   // namespace f4m_1419bf260

// @f4 0x1419bf270
namespace f4m_1419bf270 {
// Windows critical section (the kit has no windows.h)
struct _RTL_CRITICAL_SECTION
{
	void* DebugInfo;
	long LockCount;
	long RecursionCount;
	void* OwningThread;
	void* LockSemaphore;
	unsigned __int64 SpinCount;
};

// Havok 2014.1 hkCriticalSection.h
class hkCriticalSection
{
protected:
	_RTL_CRITICAL_SECTION m_section;
};

class hkBlockStreamAllocator;

// Havok 2014.1 hkBlockStreamBaseBlock.h
namespace hkBlockStreamBase
{
	class Stream;

	struct Block
	{
		enum
		{
			BLOCK_TOTAL_SIZE = 1024*4,
			BLOCK_HEADER_SIZE = 32,
			BLOCK_DATA_SIZE = BLOCK_TOTAL_SIZE - BLOCK_HEADER_SIZE,
			BLOCK_ALIGNMENT = 128,
		};

	protected:
		__declspec(align(16)) hkUint32 m_numElementsAndBytesUsed;

	public:
		int m_blockIndexInStream;
		Block* m_next;
		hkBlockStreamAllocator* m_allocator;
		Stream* m_blockStream;
		__declspec(align(16)) hkUchar m_data[BLOCK_DATA_SIZE];
	};
}

// Havok 2014.1 hkBlockStreamAllocator.h
class hkBlockStreamAllocator : public hkReferencedObject
{
public:
	typedef hkBlockStreamBase::Block Block;

	virtual void blockAllocBatch(Block** blocksOut, int nblocks) = 0;
	virtual void blockFreeBatch(Block** blocks, int nblocks) = 0;
	virtual int getBytesUsed() const = 0;
	virtual int getMaxBytesUsed() const = 0;
	virtual int getCapacity() const = 0;
	virtual void freeAllRemainingAllocations() = 0;
	virtual void getMemoryStatistics(hkMemoryAllocator::MemoryStatistics& statsOut) const = 0;
};

// Havok 2014.1 hkFixedBlockStreamAllocator.h
class hkFixedBlockStreamAllocator : public hkBlockStreamAllocator
{
public:
	typedef hkBlockStreamBase::Block Block;

	void init(int byteSize);

private:
	void rebuildFreelist();

public:
	mutable hkCriticalSection m_criticalSection;
	__declspec(align(16)) Block* m_blocks;
	hkArray<Block*> m_freeList;
	int m_capacity;
	int m_minFreeListSize;
	hkBool m_dontDeallocate;
	hkBool m_enableAllocationTimerInfo;
};

// src: PC_PDB_2019 0x1419bf270
void hkFixedBlockStreamAllocator::init(int byteSize)
{
	m_capacity = int(byteSize / sizeof(Block));
	m_dontDeallocate = false;
	m_blocks = hkAlignedAllocate<Block>(Block::BLOCK_ALIGNMENT, m_capacity, 0);
	rebuildFreelist();
}
}   // namespace f4m_1419bf270

// @f4 0x1419bf310
namespace f4m_1419bf310 {
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void FUN_1414ae9c0(uint64_t, uint64_t);

void FUN_1419bf310(int64_t argument1)
{
  uint64_t value1;
  int64_t value2;

  if (*(char *)(argument1 + 0x60) == '\0') {
    value1 = *(uint64_t *)(argument1 + 0x40);
    value2 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
    FUN_1414ae9c0((uint64_t)(*(uint64_t *)(value2 + 0x58)), (uint64_t)(value1));
  }
  *(uint8_t *)(argument1 + 0x60) = 1;
  *(uint32_t *)(argument1 + 0x50) = 0;
  *(uint32_t *)(argument1 + 0x58) = 0;
  *(uint64_t *)(argument1 + 0x40) = 0;
  return;
}
}   // namespace f4m_1419bf310

// @f4 0x1419bf370
namespace f4m_1419bf370 {
struct Object_1419bf370 {
    char pad00[0x50];
    uint32_t field50;
    uint32_t field54;
    uint32_t field58;
};

void FUN_1419bf4f0(Object_1419bf370* object);

void FUN_1419bf370(Object_1419bf370* object)
{
    uint32_t value = object->field58;
    if (object->field50 != value)
        FUN_1419bf4f0(object);
}
}   // namespace f4m_1419bf370

// @f4 0x1419bf390
namespace f4m_1419bf390 {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
    uint8_t pad11[0x2f];
    void* m40; // +0x40
    void* m48; // +0x48
    int m50; // +0x50
    unsigned int m54; // +0x54
    int m58; // +0x58
    uint8_t pad5c[0x4];
    unsigned short m60; // +0x60
};

extern unsigned char DAT_142de9af8[];
void FUN_14174e170(void*, int);
void FUN_1419bf270(void*, int);

void* FUN_1419bf390(Object* apArg1, int apArg2)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m0 = DAT_142de9af8;
    FUN_14174e170(&apArg1->m10, 0xfa0);
    apArg1->m54 = 0x80000000;
    apArg1->m48 = 0;
    apArg1->m50 = 0;
    apArg1->m58 = 0;
    apArg1->m60 = 0;
    apArg1->m40 = 0;
    if (apArg2 != 0)
    {
        FUN_1419bf270(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace f4m_1419bf390

// @f4 0x1419bf400
namespace f4m_1419bf400 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    unsigned char m10; // +0x10
    uint8_t pad11[0x37];
    void* m48; // +0x48
    int m50; // +0x50
    int m54; // +0x54
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(void*, int);
};

extern unsigned char DAT_142c4a7c0[];
extern unsigned char DAT_142de9af8[];
extern unsigned char DAT_14382a4d0[];
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(void*);
void FUN_1419bf310(Object*);

void* FUN_1419bf400(Object* apArg1)
{
    apArg1->m0 = DAT_142de9af8;
    FUN_1419bf310(apArg1);
    int value2 = apArg1->m54;
    apArg1->m50 = 0;
    if (value2 >= 0)
    {
        ((Object2*)DAT_14382a4d0)->vf4(apArg1->m48, (value2 & 0x3fffffff) * 8);
    }
    apArg1->m48 = 0;
    apArg1->m54 = 0x80000000;
    DeleteCriticalSection(&apArg1->m10);
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_1419bf400

// @f4 0x1419bf480
namespace f4m_1419bf480 {
namespace hkMemoryAllocator {
struct MemoryStatistics
{
    int64_t m_allocated;
    int64_t m_inUse;
    int64_t m_peakInUse;
    int64_t m_available;
    int64_t m_totalAvailable;
    int64_t m_largestBlock;
};
}

class hkFixedBlockStreamAllocator
{
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5();
    virtual int getSize6() const;
    virtual int getSize7() const;
    virtual int getSize8() const;
    virtual void v9();
    virtual void getMemoryStatistics(hkMemoryAllocator::MemoryStatistics& statsOut) const;
};

// src: PC_PDB_2019 0x1419bf480
void hkFixedBlockStreamAllocator::getMemoryStatistics(hkMemoryAllocator::MemoryStatistics& statsOut) const
{
    statsOut.m_allocated = getSize8();
    statsOut.m_inUse = getSize6();
    statsOut.m_peakInUse = getSize7();
    statsOut.m_available = statsOut.m_allocated - getSize6();
    statsOut.m_totalAvailable = statsOut.m_available;
    statsOut.m_largestBlock = 0x1000;
}
}   // namespace f4m_1419bf480

// @f4 0x1419bf4f0
namespace f4m_1419bf4f0 {
// Windows critical section (the kit has no windows.h)
struct _RTL_CRITICAL_SECTION
{
	void* DebugInfo;
	long LockCount;
	long RecursionCount;
	void* OwningThread;
	void* LockSemaphore;
	unsigned __int64 SpinCount;
};

// Havok 2014.1 hkCriticalSection.h
class hkCriticalSection
{
protected:
	_RTL_CRITICAL_SECTION m_section;
};

class hkBlockStreamAllocator;

// Havok 2014.1 hkBlockStreamBaseBlock.h
namespace hkBlockStreamBase
{
	class Stream;

	struct Block
	{
		enum
		{
			BLOCK_TOTAL_SIZE = 1024*4,
			BLOCK_HEADER_SIZE = 32,
			BLOCK_DATA_SIZE = BLOCK_TOTAL_SIZE - BLOCK_HEADER_SIZE,
			BLOCK_ALIGNMENT = 128,
		};

	protected:
		__declspec(align(16)) hkUint32 m_numElementsAndBytesUsed;

	public:
		int m_blockIndexInStream;
		Block* m_next;
		hkBlockStreamAllocator* m_allocator;
		Stream* m_blockStream;
		__declspec(align(16)) hkUchar m_data[BLOCK_DATA_SIZE];
	};
}

// Havok 2014.1 hkBlockStreamAllocator.h
class hkBlockStreamAllocator : public hkReferencedObject
{
public:
	typedef hkBlockStreamBase::Block Block;

	virtual void blockAllocBatch(Block** blocksOut, int nblocks) = 0;
	virtual void blockFreeBatch(Block** blocks, int nblocks) = 0;
	virtual int getBytesUsed() const = 0;
	virtual int getMaxBytesUsed() const = 0;
	virtual int getCapacity() const = 0;
	virtual void freeAllRemainingAllocations() = 0;
	virtual void getMemoryStatistics(hkMemoryAllocator::MemoryStatistics& statsOut) const = 0;
};

// Havok 2014.1 hkFixedBlockStreamAllocator.h
class hkFixedBlockStreamAllocator : public hkBlockStreamAllocator
{
public:
	typedef hkBlockStreamBase::Block Block;

private:
	void rebuildFreelist();

public:
	mutable hkCriticalSection m_criticalSection;
	__declspec(align(16)) Block* m_blocks;
	hkArray<Block*> m_freeList;
	int m_capacity;
	int m_minFreeListSize;
	hkBool m_dontDeallocate;
	hkBool m_enableAllocationTimerInfo;
};

// src: PC_PDB_2019 0x1419bf4f0
void hkFixedBlockStreamAllocator::rebuildFreelist()
{
	m_freeList.setSize(m_capacity);
	int j = 0;
	for (int i = m_capacity - 1; i >= 0; i--)
	{
		Block* block = &m_blocks[i];
		block->m_allocator = this;
		m_freeList[j++] = block;
	}
	m_minFreeListSize = m_freeList.getSize();
}
}   // namespace f4m_1419bf4f0

// @f4 0x1419bf590
namespace f4m_1419bf590 {
extern uint32_t DAT_145b02960;
void FUN_1414ae960(void* base, uint32_t offset, uint32_t value);

void FUN_1419bf590(uint32_t value, uint32_t index)
{
    void* tls = TlsGetValue(DAT_145b02960);
    uint32_t offset = index << 12;
    FUN_1414ae960(*(void**)((char*)tls + 0x58), offset, value);
}
}   // namespace f4m_1419bf590

// @f4 0x1419bf5d0
namespace f4m_1419bf5d0 {
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void FUN_1414ae9c0(uint64_t, uint64_t);

void FUN_1419bf5d0(uint64_t argument1)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
  FUN_1414ae9c0((uint64_t)(*(uint64_t *)(value1 + 0x58)), (uint64_t)(argument1));
  return;
}
}   // namespace f4m_1419bf5d0

// @f4 0x1419bf670
namespace f4m_1419bf670 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long DAT_145b02960;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void FUN_1419bf670(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_1419bf670

// @f4 0x1419bf6c0
namespace f4m_1419bf6c0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long DAT_145b02960;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void FUN_1419bf6c0(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_1419bf6c0

// @f4 0x1419bf710
namespace f4m_1419bf710 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void* DAT_142c4a7c0;

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_1419bf710(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_1419bf710

// @f4 0x1419bf770
namespace f4m_1419bf770 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_1419bf400(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_1419bf770(hkObj* self, uint32_t flags) {
    FUN_1419bf400(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x70 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_1419bf770

// @f4 0x1419bf7d0
namespace f4m_1419bf7d0 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem_1419bf7d0 {
    uint8_t unk00[8];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    void _setSize(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x1419bf7d0
template <>
void hkArrayBase<Elem_1419bf7d0>::_setSize(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem_1419bf7d0)));
    }
    m_size = n;
}
}   // namespace f4m_1419bf7d0

// @f4 0x1419bf860
namespace f4m_1419bf860 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator DAT_14382a4d0;
struct Alloc_1419bf860 {
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};
struct Elem_1419bf860 {
    uint8_t unk00[8];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    void setSize(int n);
};

// src: PC_PDB_2019 0x1419bf860
template <>
void hkArray<Elem_1419bf860, Alloc_1419bf860>::setSize(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(Alloc_1419bf860::get(), this, newCap, static_cast<int>(sizeof(Elem_1419bf860)));
    }
    m_size = n;
}
}   // namespace f4m_1419bf860

// @f4 0x1419bf8c0
namespace f4m_1419bf8c0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x48];
    void* m50; // +0x50
};

struct Object2
{
    uint8_t pad0[0x70];
    void* m70; // +0x70
    uint8_t pad78[0x29];
    unsigned char ma1; // +0xa1
};

struct Object3
{
    uint8_t pad0[0x58];
    Object4* m58; // +0x58
};

struct Object4
{
    virtual void vf0();
    virtual void* vf1(int);
};


extern int DAT_145b02960;
extern unsigned char DAT_142de9bd8[];
void FUN_1414be430(void*);
void FUN_141a6b7d0(void*, void*, void*);
void* FUN_141a6c310(void*, void*);
extern "C" __declspec(dllimport) Object3* __stdcall TlsGetValue(int);

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void* FUN_1419bf8c0(Object* apArg1, void* apArg2, Object2* apArg3)
{
    FUN_141a6b7d0(apArg1, apArg2, apArg3);
    apArg1->m0 = DAT_142de9bd8;
    apArg1->m50 = 0;
    apArg3->ma1 = 1;
    Object3* result2 = (Object3*)TlsGetValue(DAT_145b02960);
    void* result3 = result2->m58->vf1(0x130);
    void* value5 = 0;
    if (result3 != 0)
    {
        void* result4 = FUN_141a6c310(result3, apArg3);
        value5 = result4;
    }
    if (apArg1->m50 != 0 && (void*)apArg1->m50 != (void*)value5)
    {
        HkRemoveReference(apArg1->m50);
    }
    apArg1->m50 = value5;
    FUN_1414be430(apArg3->m70);
    return apArg1;
}
}   // namespace f4m_1419bf8c0

// @f4 0x1419bf990
namespace f4m_1419bf990 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

class hkReferencedObject
{
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    void removeReference()
    {
        if (((m_memSizeAndRefCount >> 16) & 0xffff) != 0)
        {
            long* word = (long*)&m_memSizeAndRefCount;
            long oldVal, newVal;
            do
            {
                oldVal = *word;
                newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
            if ((newVal & 0xffff) == 0)
            {
                vf3();
            }
        }
    }
    unsigned int m_memSizeAndRefCount;
};

class hknpCharacterProxy : public hkReferencedObject
{
};

// hkbnpCharacterProxyController's vtable
extern unsigned char DAT_142de9bd8[];

class hkbnpCharacterProxyController
{
public:
    ~hkbnpCharacterProxyController();
    void* vtable;
    uint8_t pad8[0x48];
    hknpCharacterProxy* m_characterProxy; // hkRefPtr
};

void FUN_141a6b810(hkbnpCharacterProxyController*);

// src: PC_PDB_2019 0x1419bf990
hkbnpCharacterProxyController::~hkbnpCharacterProxyController()
{
    vtable = DAT_142de9bd8;
    if (m_characterProxy != 0)
    {
        m_characterProxy->removeReference();
    }
    m_characterProxy = 0;
    FUN_141a6b810(this);
}
}   // namespace f4m_1419bf990

// @f4 0x1419bfa00
namespace f4m_1419bfa00 {
// hkbnpCharacterProxyController::applyVelocityModifiers: uses the character controller's velocity modifiers.
// src: symbol map (?applyVelocityModifiers@hkbnpCharacterProxyController@@UEAAX...)

class hkbContext;
class hkbGeneratorOutput;
class hkVector4f;

struct hkBinaryReal
{
    float m_value;
};

class hkbnpCharacterController
{
public:
    virtual void applyVelocityModifiers(const hkbContext& context, const hkbGeneratorOutput& currentOutput,
        const hkVector4f& desiredVelocity, hkBinaryReal gravityBlendFactor, float timestep,
        hkVector4f& newVelocityOut);
};

class hkbnpCharacterProxyController : public hkbnpCharacterController
{
public:
    virtual void applyVelocityModifiers(const hkbContext& context, const hkbGeneratorOutput& currentOutput,
        const hkVector4f& desiredVelocity, hkBinaryReal gravityBlendFactor, float timestep,
        hkVector4f& newVelocityOut);
};

void hkbnpCharacterProxyController::applyVelocityModifiers(const hkbContext& context,
    const hkbGeneratorOutput& currentOutput, const hkVector4f& desiredVelocity, hkBinaryReal gravityBlendFactor,
    float timestep, hkVector4f& newVelocityOut)
{
    hkbnpCharacterController::applyVelocityModifiers(context, currentOutput, desiredVelocity, gravityBlendFactor,
        timestep, newVelocityOut);
}
}   // namespace f4m_1419bfa00

// @f4 0x1419bfcc0
namespace f4m_1419bfcc0 {
struct Obj_1419bfcc0
{
    bool FUN_1419bfcc0();
};

bool Obj_1419bfcc0::FUN_1419bfcc0()
{
    return false;
}
}   // namespace f4m_1419bfcc0

// @f4 0x1419bfcd0
namespace f4m_1419bfcd0 {
struct Holder_1419bfcd0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint8_t* unk50;      
};

struct Inner_1419bfcd0
{
    uint8_t unk00[0x70]; 
    __m128 value;        
};

void FUN_1419bfcd0(Holder_1419bfcd0* holder, __m128* out)
{
    Inner_1419bfcd0* inner = (Inner_1419bfcd0*)holder->unk50;
    *out = inner->value;
}
}   // namespace f4m_1419bfcd0

// @f4 0x1419bfcf0
namespace f4m_1419bfcf0 {
struct Target_1419bfcf0
{
    uint8_t unk00[0x70];   
    __m128 value;          
};

struct Owner_1419bfcf0
{
    uint8_t unk00[0x50];   
    Target_1419bfcf0* target; 
};

void FUN_1419bfcf0(Owner_1419bfcf0* owner, const __m128* src)
{
    owner->target->value = *src;
}
}   // namespace f4m_1419bfcf0

// @f4 0x1419bfd10
namespace f4m_1419bfd10 {
struct Holder_1419bfd10
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint8_t* ptr;      
};

void FUN_1419bfd10(Holder_1419bfd10* holder, __m128* out)
{
    *out = *(__m128*)(holder->ptr + 0xa0);
}
}   // namespace f4m_1419bfd10

// @f4 0x1419bfd30
namespace f4m_1419bfd30 {
// src: PC_PDB_2019 0x1419bfd30

extern void* DAT_142c4cec8;
extern const __declspec(align(16)) __m128 DAT_143828670;
extern "C" char DAT_14382a4d0[];

extern "C" void FUN_141a6c890(void* target, void* arg, void* source, void* collector);

struct Context_1419bfd30
{
    unsigned char unk00[0x20];
    unsigned char unk20;
    unsigned char flag21;
    unsigned char unk22[0x0e];
    __m128 vector30;
    unsigned char unk40[0x10];
    void* characterProxy;
};

struct Output_1419bfd30
{
    __m128 vector00;
};

struct Query_1419bfd30
{
    __m128 unk00;
    __m128 unk10;
    unsigned int unk20;
    unsigned int unk24;
    unsigned int unk28;
    unsigned short unk2c;
    unsigned int unk30;
    unsigned int unk34;
    unsigned __int64 unk38;
    unsigned int unk40;
    unsigned short unk44;
    unsigned int unk48;
    unsigned int unk4c;
    unsigned __int64 unk50;
    unsigned __int64 unk58;
};

struct HitBuffer_1419bfd30
{
    Query_1419bfd30 elements[10];
};

struct Collector_1419bfd30
{
    void* vtbl;
    int numHits;
    int pad0c;
    __m128 vec10;
    void* resultBuffer;
    unsigned int unk28;
    int status;
};

struct AllocatorVtbl
{
    void* dtor;
    void* blockAlloc;
    void* blockFree;
    void* bufAlloc;
    void* bufFree;
};

bool FUN_1419bfd30(Context_1419bfd30* context, void* arg, float timestep, Output_1419bfd30* out)
{
    HitBuffer_1419bfd30 buffer;
    Collector_1419bfd30 collector;
    int zero = 0;

    collector.resultBuffer = &buffer;
    collector.numHits = zero;
    collector.vtbl = &DAT_142c4cec8;
    collector.status = 0x8000000a;

    __m128 zeroVector = _mm_setzero_ps();
    Query_1419bfd30* query = buffer.elements;
    unsigned int remaining = zero + 9;
    unsigned short mask = 0xffff;

    do
    {
        --remaining;
        query->unk58 = (unsigned __int64)zero;
        query->unk00 = zeroVector;
        query->unk10 = zeroVector;
        query->unk20 = 0x7f7fffee;
        query->unk28 = 0x7fffffff;
        query->unk30 = 0xffffffff;
        query->unk2c = mask;
        query->unk34 = (unsigned int)zero;
        query->unk38 = (unsigned __int64)zero;
        query->unk40 = 0x7fffffff;
        query->unk48 = 0xffffffff;
        query->unk44 = mask;
        query->unk4c = (unsigned int)zero;
        query->unk50 = (unsigned __int64)zero;
        ++query;
    } while ((int)remaining >= 0);

    collector.unk28 = (unsigned int)zero;
    collector.vec10 = DAT_143828670;
    FUN_141a6c890(context->characterProxy, arg, &context->unk20, &collector);

    int status = collector.status;
    collector.vtbl = &DAT_142c4cec8;
    collector.vec10 = DAT_143828670;
    collector.unk28 = (unsigned int)zero;

    if (status >= 0)
    {
        AllocatorVtbl* alloc = *(AllocatorVtbl**)DAT_14382a4d0;
        ((void(__fastcall*)(void*, void*, int))alloc->bufFree)(
            DAT_14382a4d0, collector.resultBuffer, (status & 0x3fffffff) * 0x60);
    }

    bool supported = context->flag21 != (unsigned char)zero;
    if (supported)
        out->vector00 = context->vector30;
    return supported;
}
}   // namespace f4m_1419bfd30

// @f4 0x1419bfe70
namespace f4m_1419bfe70 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x50];
    Object2* m50; // +0x50
};

struct Object2
{
    uint8_t pad0[0x38];
    void* m38; // +0x38
};


void* FUN_1419bfe70(Object* apArg1)
{
    return apArg1->m50->m38;
}
}   // namespace f4m_1419bfe70

// @f4 0x1419bfe80
namespace f4m_1419bfe80 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x50];
    Object2* m50; // +0x50
};

struct Object2
{
    uint8_t pad0[0x30];
    int m30; // +0x30
};

struct Object3
{
    int m0; // +0x0
};


void* FUN_1419bfe80(Object* apArg1, Object3* apArg2)
{
    apArg2->m0 = apArg1->m50->m30;
    return apArg2;
}
}   // namespace f4m_1419bfe80

// @f4 0x1419bfe90
namespace f4m_1419bfe90 {
struct Object;

struct Object
{
    void* m0; // +0x0
};


Object* FUN_1419bfe90(Object* apArg1)
{
    apArg1->m0 = 0;
    return apArg1;
}
}   // namespace f4m_1419bfe90

// @f4 0x1419bfea0
namespace f4m_1419bfea0 {
// src: PC_PDB_2019 0x1419bfea0  hkStepInfo::hkStepInfo()
struct FUN_1419bfea0
{
    FUN_1419bfea0();
};

FUN_1419bfea0::FUN_1419bfea0()
{
}
}   // namespace f4m_1419bfea0

// @f4 0x1419bfeb0
namespace f4m_1419bfeb0 {
struct hkReferencedObject {
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };
};

struct hkRefPtr_1419bfeb0 {
    hkReferencedObject* m_pntr;
    ~hkRefPtr_1419bfeb0();
};

hkRefPtr_1419bfeb0::~hkRefPtr_1419bfeb0() {
    hkReferencedObject* ptr = m_pntr;
    if (ptr && ptr->m_memSizeAndFlags != 0) {
        long oldVal;
        long newVal;
        do {
            oldVal = ptr->m_memSizeAndRefCount;
            newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
        } while (_InterlockedCompareExchange(&ptr->m_memSizeAndRefCount, newVal, oldVal) != oldVal);
        if ((uint16_t)newVal == 0) {
            ptr->deleteObj();
        }
    }
    m_pntr = nullptr;
}
}   // namespace f4m_1419bfeb0

// @f4 0x1419bff10
namespace f4m_1419bff10 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t DAT_145b02960;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void FUN_1419bff10(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(DAT_145b02960));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_1419bff10

// @f4 0x1419bff40
namespace f4m_1419bff40 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long DAT_145b02960;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void FUN_1419bff40(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_1419bff40

// @f4 0x1419bffb0
namespace f4m_1419bffb0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_1419bf990(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_1419bffb0(hkObj* self, uint32_t flags) {
    FUN_1419bf990(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x60 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_1419bffb0
