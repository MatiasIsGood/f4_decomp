// src/f4staging/f4blk_141790000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <cstdint>

// @f4 0x141798010
namespace f4m_141798010 {
// The heap every buffer's block comes from.
class Allocator;

extern uint32_t DAT_14382a4c8;

// The heap's interface as this function uses it: a virtual buffer request that
// takes the wanted byte count and writes back the byte count it handed out.
class BufferHeap_141798010 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void* unk18(int& byteCount);
};

// A block of 32-bit items with its item count and its capacity, whose top bit
// says the block is not the array's to free.
struct ItemArray_141798010 {
    enum { kNotOwned = 0x80000000 };

    // Requests room for count items; count comes back as the room really given.
    static uint32_t* Allocate(BufferHeap_141798010& heap, int& count)
    {
        int byteCount = count * static_cast<int>(sizeof(uint32_t));
        uint32_t* block = static_cast<uint32_t*>(heap.unk18(byteCount));
        count = byteCount / static_cast<int>(sizeof(uint32_t));
        return block;
    }

    uint32_t* data;
    int size;
    int capacityAndFlags;
};

// Builds an array of count items in a block from the heap and returns it.
ItemArray_141798010* FUN_141798010(ItemArray_141798010* array, int count)
{
    array->data = 0;
    array->size = 0;
    array->capacityAndFlags = static_cast<int>(ItemArray_141798010::kNotOwned);
    int size = count;
    uint32_t* block = count != 0
        ? ItemArray_141798010::Allocate(*reinterpret_cast<BufferHeap_141798010*>(reinterpret_cast<Allocator*>(&DAT_14382a4c8)), count)
        : 0;
    array->size = size;
    array->data = block;
    array->capacityAndFlags = count != 0 ? count : static_cast<int>(ItemArray_141798010::kNotOwned);
    return array;
}
}   // namespace f4m_141798010

// @f4 0x141798360
namespace f4m_141798360 {
extern "C" uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" void* FUN_141506f20(void* lifo, int32_t alignedBytes);

struct hkLifoAllocator_141798360 {
    uint8_t pad00[0x10];
    int32_t m_slabSize;
    uint32_t pad14;
    uint8_t* m_cur;
    uint8_t* m_end;
};

struct hkLocalArray_141798360 {
    uint8_t* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
    uint8_t* m_localMemory;
    int32_t m_initialCapacity;

    hkLocalArray_141798360(int32_t capacity);
};

// Constructs a Havok LIFO-backed local array with the requested initial capacity.
// src: PC_PDB_2019 0x141798360
hkLocalArray_141798360::hkLocalArray_141798360(int32_t capacity)
    : m_data(nullptr)
    , m_size(0)
    , m_capacityAndFlags(static_cast<int32_t>(0x80000000u))
    , m_initialCapacity(capacity)
{
    uint8_t* mem = nullptr;
    if (capacity != 0) {
        hkLifoAllocator_141798360* lifo = static_cast<hkLifoAllocator_141798360*>(TlsGetValue(DAT_145b02960));
        int32_t alignedBytes = ((capacity * static_cast<int32_t>(sizeof(uint8_t))) + 0x7f) & ~0x7f;
        uint8_t* cur = lifo->m_cur;
        uint8_t* next = cur + alignedBytes;
        if (alignedBytes <= lifo->m_slabSize && next <= lifo->m_end) {
            lifo->m_cur = next;
            mem = reinterpret_cast<uint8_t*>(cur);
        } else {
            mem = static_cast<uint8_t*>(FUN_141506f20(lifo, alignedBytes));
        }
    }
    m_data = mem;
    m_localMemory = mem;
    m_capacityAndFlags = capacity | static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_141798360

// @f4 0x141798470
namespace f4m_141798470 {
extern "C" void* (__stdcall* __imp_TlsGetValue)(unsigned long dwTlsIndex);

// src: PC_PDB_2019 0x141798470
extern unsigned int DAT_145b02960;

class hkLifoAllocator
{
public:
	void* allocate(int numBytes)
	{
		int iSize = (numBytes + 0x7F) & ~0x7F;
		char* pResult = m_pCur;
		char* pNewCur = pResult + iSize;
		if (iSize > m_iBlockSize || pNewCur > m_pBlockEnd)
			return allocateFromNewSlab(iSize);
		m_pCur = pNewCur;
		return pResult;
	}

	static void free(void* p, int numBytes)
	{
		int iSize = (numBytes + 0x7F) & ~0x7F;
		hkLifoAllocator* pAlloc = (hkLifoAllocator*)__imp_TlsGetValue(DAT_145b02960);
		int iSize16 = (iSize + 0xF) & ~0xF;
		if (iSize <= pAlloc->m_iBlockSize
			&& (char*)p + iSize16 == pAlloc->m_pCur
			&& pAlloc->m_pBlockStart != p)
		{
			pAlloc->m_pCur = (char*)p;
			return;
		}
		pAlloc->slowBlockFree(p, iSize16);
	}

	char m_pad0[0x10];
	int m_iBlockSize;
	char m_pad1[4];
	char* m_pCur;
	char* m_pBlockEnd;
	void* m_pBlockStart;

protected:
	void* allocateFromNewSlab(int numBytes);
	void slowBlockFree(void* p, int numBytes);
};

struct Elem_141798470
{
	char m_pad[4];
};

template <typename T>
class hkLocalBuffer
{
public:
	T* m_pData;
	int m_iSize;

	hkLocalBuffer(int iSize, const char* pName)
	{
		hkLifoAllocator* pAlloc = (hkLifoAllocator*)__imp_TlsGetValue(DAT_145b02960);
		m_pData = (T*)pAlloc->allocate(iSize * (int)sizeof(T));
		m_iSize = iSize;
	}

	~hkLocalBuffer()
	{
		hkLifoAllocator::free(m_pData, m_iSize * (int)sizeof(T));
	}
};

template class hkLocalBuffer<Elem_141798470>;
}   // namespace f4m_141798470

// @f4 0x1417984d0
namespace f4m_1417984d0 {
extern unsigned DAT_145b02960;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

struct hkLifoAllocator_1417984d0
{
    char pad00[0x10];
    int slabSize;           // 0x10
    char* cur;              // 0x18
    char* end;              // 0x20
};

void* FUN_141506f20(hkLifoAllocator_1417984d0* allocator, int size);

struct KeyCenter2
{
    char data[16];
};

struct hkLocalBuffer_1417984d0
{
    KeyCenter2* data;       // 0x00
    int size;               // 0x08

    hkLocalBuffer_1417984d0* FUN_1417984d0(int capacity, const char* what);
};

hkLocalBuffer_1417984d0* hkLocalBuffer_1417984d0::FUN_1417984d0(int capacity, const char* what)
{
    hkLifoAllocator_1417984d0* a = (hkLifoAllocator_1417984d0*)TlsGetValue(DAT_145b02960);
    int bytes = (capacity * 16 + 127) & ~127;
    char* p = a->cur;
    char* next = p + bytes;
    if (bytes > a->slabSize || next > a->end)
        p = (char*)FUN_141506f20(a, bytes);
    else
        a->cur = next;
    data = (KeyCenter2*)p;
    size = capacity;
    return this;
}
}   // namespace f4m_1417984d0

// @f4 0x141798530
namespace f4m_141798530 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsIndex);

// The per-thread stack allocator: blocks come off the top of the current slab.
class hkLifoAllocator {
public:
    void* fastBlockAlloc(int numBytesIn)
    {
        int numBytes = (numBytesIn + 15) & ~15;
        void* ret = m_cur;
        void* nextPtr = static_cast<char*>(m_cur) + numBytes;
        if (numBytes <= m_slabSize && nextPtr <= m_end)
            m_cur = nextPtr;
        else
            ret = allocateFromNewSlab(numBytes);
        return ret;
    }

protected:
    void* allocateFromNewSlab(int numBytes);

    void* m_vtable;
    void* m_slabAllocator;
    int m_slabSize;
    void* m_cur;
    void* m_end;
    void* m_firstNonLifoEnd;
};

class hkMemoryRouter {
public:
    hkLifoAllocator& stack() { return m_stack; }

    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(DAT_145b02960)); }

    hkLifoAllocator m_stack;

    // s_memoryRouter: the thread-local slot that holds each thread's router
    static unsigned long DAT_145b02960;
};

template <typename TYPE>
TYPE* hkAllocateStack(int n, const char* what)
{
    hkMemoryRouter& a = hkMemoryRouter::getInstance();
    return static_cast<TYPE*>(a.stack().fastBlockAlloc((n * static_cast<int>(sizeof(TYPE)) + 127) & ~127));
}

struct TreeSortData {
    uint32_t m_key;
    int m_index;
};

template <typename T>
class hkFixedArray {
public:
    T* m_data;
    int m_size;
};

template <typename T>
class hkLocalBuffer : public hkFixedArray<T> {
public:
    hkLocalBuffer(int capacity, const char* what = 0);
};

// src: PC_PDB_2019 0x141798530
template <typename T>
hkLocalBuffer<T>::hkLocalBuffer(int capacity, const char* what)
{
    this->m_data = hkAllocateStack<T>(capacity, what);
    this->m_size = capacity;
}

template class hkLocalBuffer<TreeSortData>;
}   // namespace f4m_141798530

// @f4 0x141798590
namespace f4m_141798590 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsIndex);

// The per-thread stack allocator: blocks come off the top of the current slab.
class hkLifoAllocator {
public:
    void* fastBlockAlloc(int numBytesIn)
    {
        int numBytes = (numBytesIn + 15) & ~15;
        void* ret = m_cur;
        void* nextPtr = static_cast<char*>(m_cur) + numBytes;
        if (numBytes <= m_slabSize && nextPtr <= m_end)
            m_cur = nextPtr;
        else
            ret = allocateFromNewSlab(numBytes);
        return ret;
    }

protected:
    void* allocateFromNewSlab(int numBytes);

    void* m_vtable;
    void* m_slabAllocator;
    int m_slabSize;
    void* m_cur;
    void* m_end;
    void* m_firstNonLifoEnd;
};

class hkMemoryRouter {
public:
    hkLifoAllocator& stack() { return m_stack; }

    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(DAT_145b02960)); }

    hkLifoAllocator m_stack;

    // s_memoryRouter: the thread-local slot that holds each thread's router
    static unsigned long DAT_145b02960;
};

template <typename TYPE>
TYPE* hkAllocateStack(int n, const char* what)
{
    hkMemoryRouter& a = hkMemoryRouter::getInstance();
    return static_cast<TYPE*>(a.stack().fastBlockAlloc((n * static_cast<int>(sizeof(TYPE)) + 127) & ~127));
}

struct hkAabb16 {
    uint16_t m_min[3];
    uint16_t m_key;
    uint16_t m_max[3];
    uint16_t m_key1;
};

template <typename T>
class hkFixedArray {
public:
    T* m_data;
    int m_size;
};

template <typename T>
class hkLocalBuffer : public hkFixedArray<T> {
public:
    hkLocalBuffer(int capacity, const char* what = 0);
};

// src: PC_PDB_2019 0x141798590
template <typename T>
hkLocalBuffer<T>::hkLocalBuffer(int capacity, const char* what)
{
    this->m_data = hkAllocateStack<T>(capacity, what);
    this->m_size = capacity;
}

template class hkLocalBuffer<hkAabb16>;
}   // namespace f4m_141798590

// @f4 0x1417985f0
namespace f4m_1417985f0 {
extern "C" void* (__stdcall* __imp_TlsGetValue)(unsigned long dwTlsIndex);

// src: PC_PDB_2019 0x1417985f0
extern unsigned int DAT_145b02960;

class hkLifoAllocator
{
public:
	void* allocate(int numBytes)
	{
		int iSize = (numBytes + 0x7F) & ~0x7F;
		char* pResult = m_pCur;
		char* pNewCur = pResult + iSize;
		if (iSize > m_iBlockSize || pNewCur > m_pBlockEnd)
			return allocateFromNewSlab(iSize);
		m_pCur = pNewCur;
		return pResult;
	}

	static void free(void* p, int numBytes)
	{
		int iSize = (numBytes + 0x7F) & ~0x7F;
		hkLifoAllocator* pAlloc = (hkLifoAllocator*)__imp_TlsGetValue(DAT_145b02960);
		int iSize16 = (iSize + 0xF) & ~0xF;
		if (iSize <= pAlloc->m_iBlockSize
			&& (char*)p + iSize16 == pAlloc->m_pCur
			&& pAlloc->m_pBlockStart != p)
		{
			pAlloc->m_pCur = (char*)p;
			return;
		}
		pAlloc->slowBlockFree(p, iSize16);
	}

	char m_pad0[0x10];
	int m_iBlockSize;
	char m_pad1[4];
	char* m_pCur;
	char* m_pBlockEnd;
	void* m_pBlockStart;

protected:
	void* allocateFromNewSlab(int numBytes);
	void slowBlockFree(void* p, int numBytes);
};

struct Elem_1417985f0
{
	char m_pad[4];
};

template <typename T>
class hkLocalBuffer
{
public:
	T* m_pData;
	int m_iSize;

	hkLocalBuffer(int iSize, const char* pName)
	{
		hkLifoAllocator* pAlloc = (hkLifoAllocator*)__imp_TlsGetValue(DAT_145b02960);
		m_pData = (T*)pAlloc->allocate(iSize * (int)sizeof(T));
		m_iSize = iSize;
	}

	~hkLocalBuffer()
	{
		hkLifoAllocator::free(m_pData, m_iSize * (int)sizeof(T));
	}
};

template class hkLocalBuffer<Elem_1417985f0>;
}   // namespace f4m_1417985f0

// @f4 0x1417986a0
namespace f4m_1417986a0 {
extern __declspec(align(16)) unsigned char DAT_142c5b760[];
void FUN_14151ea40(void*, float) throw();

struct TwoVec
{
    __m128 a;
    __m128 b;
};

struct ClosestPointVisitor
{
    ClosestPointVisitor* FUN_1417986a0(void* query, const hkVector4f& posInWorldSpace, const hkVector4f& halfExtentInWorldSpace, void* bodies, const void* intSpaceUtil, void* collector);
};

ClosestPointVisitor* ClosestPointVisitor::FUN_1417986a0(void* query, const hkVector4f& posInWorldSpace, const hkVector4f& halfExtentInWorldSpace, void* bodies, const void* intSpaceUtil, void* collector)
{
    __int64 shapeA = (__int64)this + 64;
    __int64 self = (__int64)this;
    posInWorldSpace.store<4, HK_IO_BYTE_ALIGNED>((float*)((char*)this + 16));
    halfExtentInWorldSpace.store<4, HK_IO_BYTE_ALIGNED>((float*)((char*)this + 32));
    FUN_14151ea40((void*)shapeA, 0.0f);
    __int64 shapeB = self + 304;
    FUN_14151ea40((void*)shapeB, 0.0f);
    *(__int64*)((char*)(self) + 568) = shapeB;
    TwoVec tv;
    tv.a = *(__m128*)DAT_142c5b760;
    tv.b = _mm_setzero_ps();
    *(__int64*)((char*)(self) + 560) = shapeA;
    *(int*)((char*)(self) + 576) = 1;
    __int64 zero = (unsigned int)0;
    *(__int64*)((char*)(self) + 544) = zero;
    *(__int64*)((char*)(self) + 552) = zero;
    *(__int64*)((char*)(self) + 592) = (__int64)bodies;
    *(__int64*)((char*)(self) + 584) = (__int64)query;
    *(__int64*)((char*)(self) + 600) = (__int64)collector;
    *(int*)((char*)(self) + 632) = -1;
    *(int*)((char*)(self) + 636) = (int)(unsigned int)zero;
    {
        __int64& selfRef = self;
        __int64& zeroRef = zero;
        *(__int64*)((char*)(selfRef) + 608) = zeroRef;
        *(__int64*)((char*)(selfRef) + 616) = zeroRef;
    }
    *(TwoVec*)((char*)(self) + 672) = tv;
    *(__int64*)((char*)(self) + 624) = zero;
    *(__int64*)((char*)(self) + 640) = zero;
    *(__int64*)((char*)(self) + 648) = zero;
    *(__int64*)((char*)(self) + 660) = zero;
    *(int*)((char*)(self) + 656) = (int)(unsigned int)zero;
    *(__int64*)((char*)(self) + 704) = (__int64)intSpaceUtil;
    return this;
}
}   // namespace f4m_1417986a0

// @f4 0x1417987b0
namespace f4m_1417987b0 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
    uint8_t pad11[0xef];
    unsigned char m100; // +0x100
    char pad101[0xef];
    void* m1f0; // +0x1f0
    void* m1f8; // +0x1f8
    void* m200; // +0x200
    void* m208; // +0x208
    int m210; // +0x210
    uint8_t pad214[0x4];
    void* m218; // +0x218
    void* m220; // +0x220
    void* m228; // +0x228
    void* m230; // +0x230
};

void FUN_14151ea40(void*, float) throw();
Object* FUN_1417987b0(Object* __restrict apArg1, void* apArg2, void* apArg3, void* apArg4, void* __restrict apArg5)
{
    FUN_14151ea40(&apArg1->m10, 0.0f);
    FUN_14151ea40(&apArg1->m100, 0.0f);
    apArg1->m208 = &apArg1->m100;
    apArg1->m200 = &apArg1->m10;
    (&apArg1->m210)[0] = 1;
    apArg1->m1f0 = 0;
    (&apArg1->m1f8)[0] = 0;
    (&apArg1->m218)[0] = apArg2;
    (&apArg1->m220)[0] = apArg3;
    apArg1->m228 = apArg5;
    apArg1->m230 = apArg4;
    return apArg1;
}
}   // namespace f4m_1417987b0

// @f4 0x141798860
namespace f4m_141798860 {
// src: PC_PDB_2019 0x141798860 (declaration types; members are read and written at byte offsets)

void FUN_14151ea40(uint8_t*, float);

uint64_t FUN_141798860(uint8_t* a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4)
{
    __m128 t0;
    FUN_14151ea40((a0 + 0x40), 0.0f);
    *(uint64_t*)(a0 + 0x148) = (uint64_t)(a0 + 0x40);
    *(uint32_t*)(a0 + 0x150) = 1;
    *(uint64_t*)(a0 + 0x130) = (uint64_t)0;
    *(uint64_t*)(a0 + 0x138) = (uint64_t)0;
    *(uint64_t*)(a0 + 0x140) = (uint64_t)0;
    _mm_storeu_ps((float*)(a0 + 0x160), *(__m128*)((uint8_t*)(uint8_t*)a1));
    _mm_storeu_ps((float*)(a0 + 0x170), *(__m128*)((uint8_t*)(uint8_t*)a1 + 0x10));
    _mm_storeu_ps((float*)(a0 + 0x180), *(__m128*)((uint8_t*)(uint8_t*)a1 + 0x20));
    _mm_storeu_ps((float*)(a0 + 0x190), *(__m128*)((uint8_t*)(uint8_t*)a1 + 0x30));
    _mm_storeu_ps((float*)(a0 + 0x1a0), *(__m128*)((uint8_t*)(uint8_t*)a1 + 0x40));
    t0 = *(__m128*)((uint8_t*)(uint8_t*)a1 + 0x50);
    *(uint64_t*)(a0 + 0x1c0) = a2;
    _mm_storeu_ps((float*)(a0 + 0x1b0), t0);
    *(uint64_t*)(a0 + 0x1c8) = a3;
    *(uint64_t*)(a0 + 0x1d0) = a4;
    return (uint64_t)a0;
}
}   // namespace f4m_141798860

// @f4 0x141798ac0
namespace f4m_141798ac0 {
struct HashSlot_14179a7c0;
struct HashTable_14179a7c0;

extern uint32_t DAT_14382a4c8;
extern uint8_t DAT_14382a4d0;
void FUN_1414d7140(HashSlot_14179a7c0*,void*,HashTable_14179a7c0*,int,int);

struct Entry16_141798ac0
{
    uint64_t unk00;                     
    uint64_t unk08;                     
};

struct Item_141798ac0
{
    uint64_t unk00;                     
    uint64_t unk08;                     
    int32_t index;                      
};

struct ItemList_141798ac0
{
    Item_141798ac0** items;             
    int32_t count;                      
};

struct Array32_141798ac0
{
    uint32_t* data;                     
    int32_t count;                      
    uint32_t flags;                     
    uint32_t storage[128];              
};

struct Array8_141798ac0
{
    uint8_t* data;                      
    int32_t count;                      
    uint32_t flags;                     
    uint8_t storage[1024];              
};

struct Array16_141798ac0
{
    Entry16_141798ac0* data;            
    int32_t count;                      
    uint32_t flags;                     
    uint64_t unk10;                     
    uint64_t unk18;                     
    Entry16_141798ac0 storage[64];      
};

struct BufferObject_141798ac0
{
    Array32_141798ac0 words;            
    Array8_141798ac0 bytes;             
    Array16_141798ac0 entries;          
};

static inline int32_t ExpandedCapacity_141798ac0(int32_t capacity, int32_t requested)
{
    int32_t doubled = capacity * 2;
    return requested < doubled ? doubled : requested;
}

BufferObject_141798ac0* FUN_141798ac0(BufferObject_141798ac0* object, int32_t byteCount, int32_t itemCount, ItemList_141798ac0* list)
{
    object->words.flags = 0x80000080;
    Array8_141798ac0* bytes = &object->bytes;
    Array16_141798ac0* entries = &object->entries;
    object->words.data = object->words.storage;
    object->words.count = 0;
    bytes->count = 0;
    bytes->flags = 0x80000400;
    bytes->data = bytes->storage;
    entries->count = 0;
    entries->data = entries->storage;
    entries->flags = 0x80000040;

    char context;
    int32_t capacity = (int32_t)(object->words.flags & 0x3fffffff);
    if (capacity < itemCount)
        FUN_1414d7140((HashSlot_14179a7c0*)&context, reinterpret_cast<uint8_t*>(&DAT_14382a4c8), (HashTable_14179a7c0*)object, ExpandedCapacity_141798ac0(capacity, itemCount), 4);
    object->words.count = itemCount;

    capacity = (int32_t)(entries->flags & 0x3fffffff);
    if (capacity < byteCount)
        FUN_1414d7140((HashSlot_14179a7c0*)&context, &DAT_14382a4d0, (HashTable_14179a7c0*)entries, ExpandedCapacity_141798ac0(capacity, byteCount), 0x10);
    entries->count = byteCount;

    capacity = (int32_t)(bytes->flags & 0x3fffffff);
    if (capacity < byteCount)
        FUN_1414d7140((HashSlot_14179a7c0*)&context, reinterpret_cast<uint8_t*>(&DAT_14382a4c8), (HashTable_14179a7c0*)bytes, ExpandedCapacity_141798ac0(capacity, byteCount), 1);
    bytes->count = byteCount;

    for (int32_t i = 0; i < list->count; ++i)
        object->words.data[list->items[i]->index] = i;

    for (int64_t i = 0; i < byteCount; ++i)
        bytes->data[i] = 0;

    return object;
}
}   // namespace f4m_141798ac0

// @f4 0x141798c70
namespace f4m_141798c70 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
    int m18; // +0x18
    int m1c; // +0x1c
    uint8_t pad20[0x400];
    unsigned char m420; // +0x420
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(void*, int);
};

extern unsigned char DAT_14382a4d0[];
void FUN_14179aa80(void*, void*, void*, int, void*);

void FUN_141798c70(Object* apArg1)
{
    if (apArg1->m18 != 0)
    {
        FUN_14179aa80(apArg1->m0, apArg1->m10, &apArg1->m420, apArg1->m18, apArg1->m8);
        apArg1->m18 = 0;
    }
    int value = apArg1->m1c;
    apArg1->m18 = 0;
    if (value >= 0)
    {
        ((Object2*)DAT_14382a4d0)->vf4(apArg1->m10, (value & 0x3fffffff) * 4);
    }
    apArg1->m1c = 0x80000000;
    (&apArg1->m10)[0] = 0;
}
}   // namespace f4m_141798c70

// @f4 0x141798d90
namespace f4m_141798d90 {
// The heap every buffer's block comes from: an object with a virtual free entry.
class Allocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

extern Allocator DAT_14382a4c8;

// A block of values with the count of them and the flags that count carries.
struct ValueBuffer {
    void* data;
    uint32_t unk08;
    int32_t count;
};

// Frees the buffer's block and marks the buffer empty.
void FUN_141798d90(ValueBuffer* buffer)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 4;
        Allocator* allocator = &DAT_14382a4c8;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_141798d90

// @f4 0x141798df0
namespace f4m_141798df0 {
// src: PC_PDB_2019 0x140060630 (twin 0x141798df0)

struct hkMemoryAllocator_141798df0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4c8;

struct Elem_141798df0 {
    uint32_t f;
};

template <typename T>
struct hkArray_141798df0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141798df0*>(&DAT_14382a4c8)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141798df0<Elem_141798df0>;
}   // namespace f4m_141798df0

// @f4 0x141798e50
namespace f4m_141798e50 {
// src: PC_PDB_2019 0x140060630 (twin 0x141798e50)

struct hkMemoryAllocator_141798e50 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141798e50 {
    uint64_t f;
};

template <typename T>
struct hkArray_141798e50 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141798e50*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141798e50<Elem_141798e50>;
}   // namespace f4m_141798e50

// @f4 0x141798eb0
namespace f4m_141798eb0 {
// src: PC_PDB_2019 0x141798eb0
// hkArray<hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node const*,
//         hkContainerHeapAllocator>::~hkArray
// Releases the array's element storage and leaves the array empty and non-owning.

// The allocator interface the engine's containers release storage through.
class hkMemoryAllocator
{
public:
	virtual ~hkMemoryAllocator();
	virtual void* blockAlloc(int numBytes);
	virtual void blockFree(void* p, int numBytes);
	virtual void* bufAlloc(int& reqNumBytesInOut);
	virtual void bufFree(void* p, int numBytes);
};

// The heap allocator the container templates use.
struct hkContainerHeapAllocator
{
	class Allocator : public hkMemoryAllocator
	{
	public:
		virtual void* blockAlloc(int numBytes);
		virtual void blockFree(void* p, int numBytes);
		virtual void* bufAlloc(int& reqNumBytesInOut);
		virtual void bufFree(void* p, int numBytes);
	};
};

extern hkContainerHeapAllocator::Allocator DAT_14382a4d0;

struct hkAabb16
{
};

template <typename T0, typename T1, typename T2>
class hknpHybridAabbTree
{
public:
	struct Node
	{
	};
};

template <typename T, typename Allocator>
class hkArray
{
public:
	~hkArray();

	T* m_data;                // 0x0
	int m_size;               // 0x8
	int m_capacityAndFlags;   // 0xc
};

template <typename T, typename Allocator>
hkArray<T, Allocator>::~hkArray()
{
	int capacityAndFlags = m_capacityAndFlags;
	m_size = 0;
	if (capacityAndFlags >= 0)
	{
		hkMemoryAllocator& allocator = DAT_14382a4d0;
		allocator.bufFree(m_data, (capacityAndFlags & 0x3fffffff) * (int)sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = (int)0x80000000;
}

template class hkArray<hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node const*, hkContainerHeapAllocator>;
}   // namespace f4m_141798eb0

// @f4 0x141798f10
namespace f4m_141798f10 {
// src: PC_PDB_2019 0x140060630 (twin 0x141798f10)

struct hkMemoryAllocator_141798f10 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4c8;

struct Elem_141798f10 {
    uint64_t f;
};

template <typename T>
struct hkArray_141798f10 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141798f10*>(&DAT_14382a4c8)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141798f10<Elem_141798f10>;
}   // namespace f4m_141798f10

// @f4 0x141798f70
namespace f4m_141798f70 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x141798f70)

struct hkMemoryAllocator_141798f70 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4c8;

struct Elem_141798f70 {
    uint64_t f[3];
};

template <typename T>
struct hkArray_141798f70 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_141798f70() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141798f70*>(&DAT_14382a4c8)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141798f70<Elem_141798f70>;
}   // namespace f4m_141798f70

// @f4 0x141798fd0
namespace f4m_141798fd0 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x141798fd0)

struct hkMemoryAllocator_141798fd0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4c8;

struct Elem_141798fd0 {
    uint32_t f[5];
};

template <typename T>
struct hkArray_141798fd0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_141798fd0() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141798fd0*>(&DAT_14382a4c8)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141798fd0<Elem_141798fd0>;
}   // namespace f4m_141798fd0
