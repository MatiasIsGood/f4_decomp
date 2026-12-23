// src/f4staging/f4blk_141880000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <stdint.h>

// @f4 0x1418830b0
namespace f4m_1418830b0 {
class hkbUtils
{
public:
    static void copyMapToArray(const hkPointerMap<int, bool>& symbolsIn, hkArray<hkInt16>& symbolsOut);
};

// src: PC_PDB_2019 0x1418830b0
void hkbUtils::copyMapToArray(const hkPointerMap<int, bool>& symbolsIn, hkArray<hkInt16>& symbolsOut)
{
    symbolsOut.reserveExactly(symbolsIn.getSize());
    hkPointerMap<int, bool>::Iterator it = symbolsIn.getIterator();
    while (symbolsIn.isValid(it))
    {
        symbolsOut.pushBack((hkInt16)symbolsIn.getKey(it));
        it = symbolsIn.getNext(it);
    }
}
}   // namespace f4m_1418830b0

// @f4 0x141883470
namespace f4m_141883470 {
struct hkbNodeInfo;

struct Object : hkArray<hkbNodeInfo*, hkContainerHeapAllocator>
{
};

struct ParentSlot
{
    __int64 parent;
};

extern unsigned char DAT_14382a4d0[];
void FUN_1414d7200(void*, Object*, int);
void FUN_1414b0100(void*);
void FUN_1414b01c0(void*);

extern "C" void FUN_141883470(__int64 context, __int64 nodeClone, __int64 nodeClones)
{
    __int64 info = *(__int64*)((char*)nodeClone + 72);
    __int64 clones = nodeClones;
    __int64 node = nodeClone;
    __int64 count = (__int64)*(int*)((char*)info + 48);
    __int64 activeContext = context;
    __int64 savedCount = count;

    if (count > (__int64)0)
    {
        __int64 remaining = count;
        __int64 offset = (unsigned int)0;
        do
        {
            unsigned char parentActive =
                (unsigned char)(*(unsigned char*)((char*)info + 60) & (unsigned char)1);
            __int64 children = *(__int64*)((char*)info + 40);
            __int64 child = *(__int64*)((char*)children + offset + 8);
            __int64 childInfo = *(__int64*)((char*)child + 72);

            if (parentActive == (unsigned char)0)
            {
                if (*(unsigned char*)((char*)children + offset + 16) == (unsigned char)0)
                {
                    *(unsigned char*)((char*)childInfo + 60) &= (unsigned char)254;
                    goto CollectChild;
                }
            }

            {
                unsigned int flags = (unsigned int)*(signed char*)((char*)childInfo + 60);
                unsigned int shifted = flags >> (unsigned char)5;
                unsigned char collected = (unsigned char)((unsigned char)shifted & (unsigned char)1);
                if (collected == (unsigned char)0)
                {
                    unsigned char updated = (unsigned char)((unsigned char)flags | (unsigned char)1);
                    *(unsigned char*)((char*)childInfo + 60) = updated;
                }
            }

        CollectChild:
            __int64 childClones = clones;
            __int64 childContext = activeContext;
            FUN_141883470(childContext, child, childClones);

            unsigned int parentFlags = (unsigned int)*(signed char*)((char*)info + 60);
            unsigned int parentShifted = parentFlags >> (unsigned char)5;
            unsigned char parentCollected =
                (unsigned char)((unsigned char)parentShifted & (unsigned char)1);
            if (parentCollected == (unsigned char)0)
            {
                unsigned int flags = (unsigned int)*(signed char*)((char*)childInfo + 60);
                unsigned int copiedFlags = flags;
                *(unsigned char*)((char*)childInfo + 58) += (unsigned char)1;
                unsigned int shifted = copiedFlags >> (unsigned char)3;
                unsigned char enabled = (unsigned char)((unsigned char)shifted & (unsigned char)1);
                unsigned char keepBit;

                if (enabled != (unsigned char)0)
                {
                    if (*(unsigned char*)((char*)children + offset + 19) != (unsigned char)0)
                    {
                        keepBit = (unsigned char)1;
                        goto UpdateChildFlags;
                    }
                }
                keepBit = (unsigned char)0;

            UpdateChildFlags:
                unsigned char inverseBit = (unsigned char)(keepBit - (unsigned char)1);
                unsigned char mask = (unsigned char)~inverseBit;
                unsigned char changed = (unsigned char)(mask ^ (unsigned char)flags);
                unsigned char selected = (unsigned char)(changed & (unsigned char)8);
                unsigned char updated = (unsigned char)(selected ^ (unsigned char)flags);
                *(unsigned char*)((char*)childInfo + 60) = updated;
            }

            clones = nodeClones;
            activeContext = context;
            offset = offset + (__int64)24;
            remaining = remaining - (__int64)1;
        } while (remaining != (__int64)0);

        node = nodeClone;
        count = savedCount;
    }

    unsigned int flags = (unsigned int)*(signed char*)((char*)info + 60);
    unsigned int shifted = flags >> (unsigned char)5;
    unsigned char collected = (unsigned char)((unsigned char)shifted & (unsigned char)1);
    if (collected == (unsigned char)0)
    {
        if (count > (__int64)0)
        {
            __int64 offset = (unsigned int)0;
            do
            {
                __int64 children = *(__int64*)((char*)info + 40);
                __int64 child = *(__int64*)((char*)children + offset + 8);
                __int64 childInfo = *(__int64*)((char*)child + 72);

                if (*(unsigned char*)((char*)children + offset + 18) != (unsigned char)0)
                {
                    ParentSlot* slot = (ParentSlot*)((char*)childInfo + 32);
                    (&slot->parent)[0] = node;
                    *(unsigned char*)((char*)childInfo + 60) |= (unsigned char)4;
                }
                if (*(__int64*)((char*)childInfo + 32) == (__int64)0)
                {
                    *(__int64*)((char*)childInfo + 32) = node;
                }

                offset = offset + (__int64)24;
                count = count - (__int64)1;
            } while (count != (__int64)0);
        }

        *(unsigned char*)((char*)info + 60) &= (unsigned char)83;
        {
            __int64& currentInfo = info;
            *(unsigned char*)((char*)currentInfo + 60) |= (unsigned char)40;
            *(unsigned char*)((char*)currentInfo + 58) = (unsigned char)0;
        }
        *(__int64*)((char*)info + 32) = (__int64)0;
        unsigned int index = (unsigned int)*(unsigned short*)((char*)clones + 8);
        *(unsigned short*)((char*)info + 56) = (unsigned short)index;

        unsigned int capacityAndFlags = (unsigned int)*(int*)((char*)clones + 12);
        unsigned int capacity = capacityAndFlags & (unsigned int)1073741823;
        if (*(int*)((char*)clones + 8) == (int)capacity)
        {
            FUN_1414d7200(DAT_14382a4d0, (Object*)clones, 8);
            clones = nodeClones;
        }

        __int64 size = (__int64)*(int*)((char*)clones + 8);
        __int64 data = *(__int64*)((char*)clones);
        *(__int64*)((char*)data + size * 8) = info;
        *(int*)((char*)clones + 8) += (int)1;

        unsigned int appendedFlags = (unsigned int)*(signed char*)((char*)info + 60);
        unsigned int appendedShifted = appendedFlags >> (int)1;
        unsigned char visit = (unsigned char)((unsigned char)appendedShifted & (unsigned char)1);
        if (visit != (unsigned char)0)
        {
            hkStringPtr* errorString = reinterpret_cast<hkStringPtr*>(&nodeClone);
            FUN_1414b0100(errorString);

            __int64 savedContext = context;
            __int64 behavior = *(__int64*)((char*)savedContext + 8);
            if (behavior == (__int64)0)
            {
                __int64 character = *(__int64*)((char*)savedContext);
                behavior = *(__int64*)((char*)character + 128);
            }

            if (*(unsigned char*)((char*)behavior + 430) != (unsigned char)0)
            {
                __int64 table = *(__int64*)((char*)node);
                __int64 character = *(__int64*)((char*)savedContext);
                __int64 error = (__int64)errorString;
                __int64 currentNode = node;
                unsigned char valid =
                    ((unsigned char (*)(__int64, __int64, __int64))
                        (*(__int64*)((char*)table + 104)))(currentNode, character, error);
                if (valid == (unsigned char)0)
                    goto DestroyErrorString;
            }

            {
                __int64 table = *(__int64*)((char*)node);
                __int64 children = info + (__int64)40;
                __int64 visitContext = savedContext;
                __int64 currentNode = node;
                ((void (*)(__int64, __int64, __int64))
                    (*(__int64*)((char*)table + 232)))(currentNode, children, visitContext);
            }

        DestroyErrorString:
            FUN_1414b01c0(errorString);
        }
    }
    return;
}
}   // namespace f4m_141883470

// @f4 0x141883720
namespace f4m_141883720 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t DAT_145b02960;
extern "C" void* FUN_141506f20(void* stack, int bytes);

struct hkLifoAllocator {
    uint64_t unk00[2];
    int32_t m_maxAllocSize;
    uint32_t pad14;
    uint8_t* m_cur;
    uint8_t* m_end;
};

struct hkMemoryRouter {
    hkLifoAllocator m_stack;
};

struct Elem { uint64_t d[3]; };

Elem* FUN_141883720(int numElems) {
    hkMemoryRouter* r = (hkMemoryRouter*)TlsGetValue(DAT_145b02960);
    int bytes = ((numElems * (int)sizeof(Elem)) + 0x7f) & ~0x7f;
    uint8_t* cur = r->m_stack.m_cur;
    uint8_t* next = cur + bytes;
    if (bytes <= r->m_stack.m_maxAllocSize && next <= r->m_stack.m_end) {
        r->m_stack.m_cur = next;
        return (Elem*)cur;
    }
    return (Elem*)FUN_141506f20(&r->m_stack, bytes);
}
}   // namespace f4m_141883720

// @f4 0x141883770
namespace f4m_141883770 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long a_index);

// The thread's scrap heap: a stack of blocks; the newest block can be handed back by moving the top down.
struct ScrapHeap883770
{
	void*  unk00;    // 00
	void*  unk08;    // 08
	int    m_limit;  // 10: largest block served from the stack
	int    unk14;    // 14
	char*  m_top;    // 18: end of the newest block
	void*  unk20;    // 20
	void*  m_floor;  // 28
};

// The TLS slot that holds the thread's scrap heap.
extern unsigned long DAT_145b02960;

// The scrap heap's general free (block and its 16-byte aligned size).
void FUN_141507190(ScrapHeap883770* a_heap, void* a_block, int a_size);

// Frees a scrap block of a_count 24-byte elements: when it is the newest block on the thread's scrap stack, the top
// just moves back down to it; otherwise the heap's general free takes it.
void FUN_141883770(void* a_block, int a_count)
{
	int size = (a_count * 24 + 0x7f) & ~0x7f;
	ScrapHeap883770* heap = static_cast<ScrapHeap883770*>(TlsGetValue(DAT_145b02960));
	int aligned = (size + 0xf) & ~0xf;
	if (size <= heap->m_limit && static_cast<char*>(a_block) + aligned == heap->m_top && heap->m_floor != a_block) {
		heap->m_top = static_cast<char*>(a_block);
		return;
	}
	FUN_141507190(heap, a_block, aligned);
}
}   // namespace f4m_141883770

// @f4 0x1418837f0
namespace f4m_1418837f0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long DAT_145b02960;

// Thread-local stack (last in, first out) allocator.
struct LifoAllocator
{
    const void* const* vtable;
    void* unk08;
    int slabSize;
    char* cur;
    char* end;

    void* FUN_141506f20(int numBytes);

    void* BlockAlloc(int numBytes)
    {
        int alignedSize = (numBytes + 127) & ~127;
        char* result = cur;
        char* next = result + alignedSize;
        if (alignedSize <= slabSize && next <= end)
        {
            cur = next;
            return result;
        }
        return FUN_141506f20(alignedSize);
    }
};

struct MemoryRouter
{
    LifoAllocator stack;
};

struct Element24
{
    void* unk00;
    void* unk08;
    void* unk10;
};

// Buffer of 24-byte elements taken from the thread's stack allocator.
struct LocalBuffer
{
    Element24* data;
    int size;

    LocalBuffer* FUN_1418837f0(int count);
};

LocalBuffer* LocalBuffer::FUN_1418837f0(int count)
{
    MemoryRouter* router = static_cast<MemoryRouter*>(TlsGetValue(DAT_145b02960));
    data = static_cast<Element24*>(router->stack.BlockAlloc(count * static_cast<int>(sizeof(Element24))));
    size = count;
    return this;
}
}   // namespace f4m_1418837f0

// @f4 0x141883860
namespace f4m_141883860 {
extern unsigned DAT_145b02960;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

template <typename T> struct hkMapOperations
{
};

class hkLifoAllocator
{
public:
    char pad00[0x10];
    int slabSize;           // 0x10
    char* cur;              // 0x18
    char* end;              // 0x20

protected:
    void* allocateFromNewSlab(int size);

    friend struct hkMapUser_141883860;
};

template <typename K, typename V, typename Ops>
class hkMapBase
{
public:
    static int getSizeInBytesFor(int numElements);
    void init(void* buffer, int sizeInBytes);

    void* elem;             // 0x00
    int numElems;           // 0x08
    int hashMod;            // 0x0c
};

typedef hkMapBase<unsigned long long, unsigned long long, hkMapOperations<unsigned long long> > hkMap64;

struct hkMapUser_141883860 : public hkMap64
{
    void* buffer;           // 0x10
    int sizeInBytes;        // 0x18

    hkMapUser_141883860* FUN_141883860(int numElements);
};

hkMapUser_141883860* hkMapUser_141883860::FUN_141883860(int numElements)
{
    int size = getSizeInBytesFor(numElements);
    sizeInBytes = size;
    hkLifoAllocator* allocator = (hkLifoAllocator*)TlsGetValue(DAT_145b02960);
    int bytes = (size + 127) & ~127;
    char* p = allocator->cur;
    char* next = p + bytes;
    void* memory;
    if (bytes > allocator->slabSize || next > allocator->end)
        memory = allocator->allocateFromNewSlab(bytes);
    else
    {
        allocator->cur = next;
        memory = p;
    }
    buffer = memory;
    init(buffer, sizeInBytes);
    return this;
}
}   // namespace f4m_141883860

// @f4 0x141883920
namespace f4m_141883920 {
// Thread-local heap state used by the scrap-allocation fast path.
struct ScrapHeapTls {
    uint64_t unk00;
    uint64_t unk08;
    int capacity;          // 0x10: largest scrap block this heap can serve
    int unk14;
    char* cacheEnd;        // 0x18: end of the last cached allocation
    uint64_t unk20;
    char* currentBlock;    // 0x28: block currently owned by this heap
};

// A scrap request: the buffer to place and its element count.
struct ScrapRequest {
    char* data;            // 0x00
    int count;             // 0x08
};

extern "C" uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void* TlsGetValue(uint32_t dwTlsIndex);
extern "C" void FUN_141507190(void* tls, char* data, int aligned);

void FUN_141883920(ScrapRequest* request)
{
    int count = request->count;
    char* data = request->data;
    uint32_t tlsIndex = DAT_145b02960;

    // Round the 24-byte-per-element request up to a 128-byte block.
    int rounded = ((count + count + count) * 8 + 127) & ~127;

    ScrapHeapTls* tls = (ScrapHeapTls*)TlsGetValue(tlsIndex);
    int aligned = (rounded + 15) & ~15;

    // Reuse the cached block when it still ends exactly at this buffer and
    // the buffer is not already the heap's current block; otherwise grow.
    if (rounded > tls->capacity ||
        data + aligned != tls->cacheEnd ||
        tls->currentBlock == data)
    {
        FUN_141507190(tls, data, aligned);
    }
    else
    {
        tls->cacheEnd = data;
    }
}
}   // namespace f4m_141883920

// @f4 0x141883a20
namespace f4m_141883a20 {
extern unsigned char DAT_14382a4d0[];
void FUN_1416dc570(void*);
void FUN_1416dc710(void*, void*);

void FUN_141883a20(void* apArg1)
{
    FUN_1416dc710(apArg1, DAT_14382a4d0);
    FUN_1416dc570(apArg1);
}
}   // namespace f4m_141883a20

// @f4 0x141883a50
namespace f4m_141883a50 {
extern unsigned char DAT_14382a4d0[];
void FUN_1416dc570(void*);
void FUN_1416dc710(void*, void*);

void FUN_141883a50(void* apArg1)
{
    FUN_1416dc710(apArg1, DAT_14382a4d0);
    FUN_1416dc570(apArg1);
}
}   // namespace f4m_141883a50

// @f4 0x141883ae0
namespace f4m_141883ae0 {
extern "C" void FUN_1414d7200(void* self, void* param_rdx, uint32_t param_r8);

struct FUN_141883ae0_Struct
{
    uint64_t* data;
    uint32_t size;
    uint32_t unk0c;
};

extern "C" void FUN_141883ae0(FUN_141883ae0_Struct* self, void* param_rdx, uint64_t* param_r8)
{
    uint32_t capacity = self->unk0c & 0x3FFFFFFF;
    if (self->size == capacity) {
        FUN_1414d7200(param_rdx, self, 0x10);
    }
    int64_t index = static_cast<int64_t>(static_cast<int32_t>(self->size));
    uint64_t* slot = reinterpret_cast<uint64_t*>(
        reinterpret_cast<uint8_t*>(self->data) + index * 16);
    if (slot != nullptr) {
        slot[0] = param_r8[0];
        slot[1] = param_r8[1];
    }
    ++self->size;
}
}   // namespace f4m_141883ae0

// @f4 0x141883b40
namespace f4m_141883b40 {
uint64_t FUN_1414d7140(uint64_t, uint64_t, uint64_t, uint64_t, uint32_t);

uint64_t FUN_141883b40(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0xc);
    if (!(static_cast<int32_t>((value1 & 0x3fffffff)) >= static_cast<int32_t>(static_cast<uint32_t>(arg4)))) {
        FUN_1414d7140(arg2, arg3, arg1, arg4, 2);
        return arg2;
    }
    *reinterpret_cast<uint32_t*>(arg2) = 0;
    return arg2;
}
}   // namespace f4m_141883b40

// @f4 0x141883e30
namespace f4m_141883e30 {
// FUN_141883e30: appends an 8-byte element to an array, growing the buffer through the container allocator first
// when it is full. Written after the Havok 2014.1.0 SDK headers (hkArray, hkArrayUtil, hkMemoryAllocator); private
// stand-ins until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator DAT_14382a4c8;   // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return DAT_14382a4c8;
}

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the plain-data overload)
struct hkArrayUtil
{
    template <class T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and .inl
template <class T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void FUN_141883e30(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void FUN_1414d7200(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::FUN_141883e30(const T& t)
{
    if (m_size == getCapacity())
        FUN_1414d7200(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template void hkArray<uint64_t>::FUN_141883e30(const uint64_t& t);
}   // namespace f4m_141883e30

// @f4 0x141883e90
namespace f4m_141883e90 {
struct Entry
{
    uint64_t unknown000;
    uint64_t unknown008;
};

struct Array
{
    Entry* entries;
    int32_t count;
    int32_t capacityAndFlags;
};

extern unsigned char DAT_14382a4c8[];

void FUN_1414d7200(unsigned char* allocator, Array* array, int entrySize);

void FUN_141883e90(Array* array, const Entry* source)
{
    if (array->count == (array->capacityAndFlags & 0x3fffffff))
        FUN_1414d7200(DAT_14382a4c8, array, sizeof(Entry));
    Entry* entry = array->entries + array->count;
    if (entry != nullptr)
    {
        entry->unknown000 = source->unknown000;
        entry->unknown008 = source->unknown008;
    }
    array->count++;
}
}   // namespace f4m_141883e90

// @f4 0x141883ef0
namespace f4m_141883ef0 {
// Havok's heap allocator interface.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator;

// Success or failure.  src: modding community (Buffout 4 PDB)
enum hkResultEnum {
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

// src: modding community (Buffout 4 PDB)
struct hkResult {
    hkResult(hkResultEnum value) : m_enum(value) {}

    hkResultEnum m_enum;
};

// Havok's untyped array growth.  src: modding community (Buffout 4 PDB)
struct hkArrayUtil {
    // hkArrayUtil::_reserve  // src: modding community (Buffout 4 PDB)
    static hkResult FUN_1414d7140(hkMemoryAllocator& allocator, void* array, int requestedCapacity, int elementSize);
    // hkArrayUtil::_reserveMore  // src: modding community (Buffout 4 PDB)
    static void FUN_1414d7200(hkMemoryAllocator& allocator, void* array, int elementSize);
};

// The storage of Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    hkResult _reserve(hkMemoryAllocator& allocator, int n);
    T& _expandOne(hkMemoryAllocator& allocator);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// hkContainerHeapAllocator::s_alloc  // src: reasoned (the allocator Havok containers use)
extern hkMemoryAllocator DAT_14382a4d0;

// The allocator Havok containers use.  src: modding community (Buffout 4 PDB)
struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};

// Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T, class Allocator>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int n);
    hkResult reserveExactly(int n);
    void setSize(int n);
};

// Grows the block to room for exactly n items.  src: modding community (Buffout 4 PDB)
template <>
hkResult hkArray<short, hkContainerHeapAllocator>::reserveExactly(int n)
{
    if (getCapacity() < n) {
        return hkArrayUtil::FUN_1414d7140(hkContainerHeapAllocator::get(), this, n, sizeof(short));
    }
    return HK_SUCCESS;
}
}   // namespace f4m_141883ef0

// @f4 0x141883f70
namespace f4m_141883f70 {
struct StackObj30
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct StackObj20
{
    float m0; // +0x0
    int m4; // +0x4
    uint8_t m8;
    uint8_t m8_hi; // +0x8
    unsigned char ma; // +0xa
    uint8_t mb;
    uint8_t mb_hi; // +0xb
};

extern unsigned char DAT_142dcc998[];
void FUN_141720530(void*, void*, int, int);
void FUN_1417205b0(void*);
void FUN_14172b070(void*, void*, void*, void*);
void FUN_14187dae0(void*, void*);
void FUN_14187dd20(void*);
void FUN_14187e500(void*, void*);

void FUN_141883f70(void* apArg1, void* apArg2)
{
    unsigned char tmp[224];
    StackObj20 tmp2;
    StackObj30 tmp3;
    unsigned char tmp4[96];
    tmp2.m4 = 0x1010100;
    tmp2.m8 = 0x0; tmp2.m8_hi = 0x1;
    tmp2.m0 = 0.0f;
    tmp3.m0 = DAT_142dcc998;
    tmp2.mb = 0x0; tmp2.mb_hi = 0x0;
    tmp2.ma = 1;
    tmp3.m8 = apArg2;
    FUN_14187dae0(tmp, apArg2);
    FUN_14187e500(tmp, apArg1);
    FUN_141720530(tmp4, tmp, 0, 0);
    FUN_14172b070(&tmp2, &tmp3, tmp4, apArg1);
    FUN_1417205b0(tmp4);
    FUN_14187dd20(tmp);
}
}   // namespace f4m_141883f70
