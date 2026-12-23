// src/f4staging/f4blk_141560000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "havok_base.h"

// @f4 0x14156f1c0
namespace f4m_14156f1c0 {
extern void* (__stdcall *DAT_142c175d0)(unsigned long idx);

extern unsigned long DAT_145b02960;

struct ScratchHeap_14156f1c0 {
    char pad[0x10];
    int limit;
    char* cursor;
    char* end;
};

void* FUN_141506f20(ScratchHeap_14156f1c0* heap, int size);

enum { DONT_DEALLOCATE = 0x80000000 };

struct ScratchArray_14156f1c0 {
    void* data;
    int zero;
    int capacityFlags;
    void* data2;
    uint32_t count;
};

ScratchArray_14156f1c0* FUN_14156f1c0(ScratchArray_14156f1c0* self, int n) {
    self->capacityFlags = 0x80000000;
    uint32_t count = n > 0x40 ? n : 0x40;
    self->data = 0;
    self->zero = 0;
    self->count = count;
    void* mem = 0;
    if (count != 0) {
        ScratchHeap_14156f1c0* heap = (ScratchHeap_14156f1c0*)DAT_142c175d0(DAT_145b02960);
        int bytes = (count * 0x30 + 0x7f) & ~0x7f;
        char* newCursor = heap->cursor + bytes;
        if (bytes <= heap->limit && newCursor <= heap->end) {
            mem = heap->cursor;
            heap->cursor = newCursor;
        } else {
            mem = FUN_141506f20(heap, bytes);
        }
    }
    self->data = mem;
    self->data2 = mem;
    self->capacityFlags = count | 0x80000000;
    return self;
}
}   // namespace f4m_14156f1c0

// @f4 0x14156f310
namespace f4m_14156f310 {
extern hkContainerHeapAllocator::Allocator DAT_14382a4d0;

struct TreeNode64 { char data[64]; };

struct hkArrayNodes
{
    hkArrayNodes() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}
    void clearAndDeallocate()
    {
        m_size = 0;
        if (m_capacityAndFlags >= 0)
            static_cast<hkMemoryAllocator&>(DAT_14382a4d0).bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(TreeNode64));
        m_data = 0;
        m_capacityAndFlags = 0x80000000;
    }
    TreeNode64* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct DynamicTree_14156f310
{
    DynamicTree_14156f310();

    hkArrayNodes m_nodes;       // 0x00
    void* m_firstFree;          // 0x10
    void* m_numLeaves;          // 0x18
    void* m_root;               // 0x20
};

// src: PC_PDB_2019 0x14156f310
DynamicTree_14156f310::DynamicTree_14156f310()
{
    m_firstFree = 0;
    m_nodes.clearAndDeallocate();
    m_firstFree = 0;
    m_root = 0;
    m_numLeaves = 0;
}
}   // namespace f4m_14156f310

// @f4 0x14156f4e0
namespace f4m_14156f4e0 {
class hkMemoryAllocator {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void* bufAlloc(int& reqNumBytesInOut);
};

extern hkMemoryAllocator DAT_14382a4d0;  // hkContainerHeapAllocator::s_alloc

inline hkMemoryAllocator& getAllocator_14156f4e0()
{
    return DAT_14382a4d0;
}

struct Element_14156f4e0 {
    char bytes[0x20];
};

struct Array_14156f4e0 {
    Element_14156f4e0* m_data;   // 00
    int m_size;              // 08
    int m_capacityAndFlags;  // 0c
};

// src: PC_PDB_2019 0x14156f4e0 (hkArray<hkAabb,hkContainerHeapAllocator>::hkArray<hkAabb,hkContainerHeapAllocator>)
// An array of n elements: a buffer from the container allocator (its capacity is what the allocator gave), or empty for 0.
Array_14156f4e0* FUN_14156f4e0(Array_14156f4e0* array, int n)
{
    array->m_data = 0;
    array->m_size = 0;
    array->m_capacityAndFlags = 0x80000000;
    int size = n;
    Element_14156f4e0* data = 0;
    if (n) {
        int numBytes = n * (int)sizeof(Element_14156f4e0);
        data = (Element_14156f4e0*)getAllocator_14156f4e0().bufAlloc(numBytes);
        n = numBytes / (int)sizeof(Element_14156f4e0);
    }
    array->m_size = size;
    array->m_data = data;
    array->m_capacityAndFlags = n ? n : 0x80000000;
    return array;
}
}   // namespace f4m_14156f4e0

// @f4 0x14156f700
namespace f4m_14156f700 {
extern unsigned DAT_145b02960;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

struct hkLifoAllocator_14156f700
{
    char pad00[0x10];
    int slabSize;           // 0x10
    char* cur;              // 0x18
    char* end;              // 0x20
};

void* FUN_141506f20(hkLifoAllocator_14156f700* allocator, int size);

enum { DONT_DEALLOCATE_FLAG = 0x80000000 };

struct hkLocalArray_14156f700
{
    void* data;                 // 0x00
    int size;                   // 0x08
    int capacityAndFlags;       // 0x0c
    void* localMemory;          // 0x10
    int initialCapacity;        // 0x18

    hkLocalArray_14156f700* FUN_14156f700(int n);
};

hkLocalArray_14156f700* hkLocalArray_14156f700::FUN_14156f700(int n)
{
    capacityAndFlags = DONT_DEALLOCATE_FLAG;
    initialCapacity = n;
    data = 0;
    size = 0;
    void* mem = 0;
    if (n != 0)
    {
        hkLifoAllocator_14156f700* a = (hkLifoAllocator_14156f700*)TlsGetValue(DAT_145b02960);
        int bytes = (n * 48 + 127) & ~127;
        char* p = a->cur;
        char* next = p + bytes;
        if (bytes > a->slabSize || next > a->end)
            p = (char*)FUN_141506f20(a, bytes);
        else
            a->cur = next;
        mem = p;
    }
    data = mem;
    localMemory = mem;
    capacityAndFlags = n | DONT_DEALLOCATE_FLAG;
    return this;
}
}   // namespace f4m_14156f700

// @f4 0x14156fc10
namespace f4m_14156fc10 {
// hkArray of 64-byte elements: clears the size and, when the storage is heap-allocated (capacity flag clear), frees
// it through the container heap allocator; leaves the array empty with the "don't free" flag set.

class hkContainerHeapAllocator
{
public:
	virtual void Unk00() = 0;
	virtual void Unk01() = 0;
	virtual void Unk02() = 0;
	virtual void Unk03() = 0;
	virtual void BufFree(void* a_ptr, int32_t a_numBytes) = 0;  // 0x20
};

extern uint64_t DAT_14382a4d0;

struct Element64
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	uint64_t unk20;
	uint64_t unk28;
	uint64_t unk30;
	uint64_t unk38;
};

struct hkArray64
{
	void FUN_14156fc10();

	Element64* data;                 // 00
	int32_t size;                    // 08
	int32_t capacityAndFlags;        // 0C
};

void hkArray64::FUN_14156fc10()
{
	size = 0;
	if (capacityAndFlags >= 0)
		reinterpret_cast<hkContainerHeapAllocator*>(&DAT_14382a4d0)->BufFree(data, (capacityAndFlags & 0x3FFFFFFF) * sizeof(Element64));
	data = 0;
	capacityAndFlags = 0x80000000;
}
}   // namespace f4m_14156fc10

// @f4 0x14156fc70
namespace f4m_14156fc70 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct hkLifoAllocator_1415703d0
{
    char pad[0x10];
    int slabSize;               // 0x10
    int pad14;
    char* current;              // 0x18
    char* end;                  // 0x20
    char* firstNonLifoEnd;      // 0x28
};

class hkContainerAllocator
{
public:
    virtual void* blockAlloc(int bytes);
    virtual void blockFree(void* block, int bytes);
    virtual void* bufAlloc(int& bytes);
    virtual void* bufRealloc(void* block, int oldBytes, int& newBytes);
    virtual void bufFree(void* block, int bytes);
};

struct Element_1415703d0
{
    char bytes[0x30];
};

struct hkLocalArray_1415703d0
{
    Element_1415703d0* data;            // 0x00
    int size;                           // 0x08
    int capacityAndFlags;               // 0x0c
    Element_1415703d0* localMemory;     // 0x10
    int localCapacity;                  // 0x18

    void FUN_14156fc70();
};

extern uint32_t DAT_145b02960;
extern hkContainerAllocator DAT_14382a4d0;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t index);

void FUN_141507190(hkLifoAllocator_1415703d0* allocator, void* block, int size);

// hkcdTreeQueriesStacks::Dynamic<64,hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::Slot>::~Dynamic<64,hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6 in the 2019 PC symbols; placeholder name kept (template: hkcdTreeQueriesStacks::Dynamic<64,hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::Slot>::~Dynamic<64,hk)
void hkLocalArray_1415703d0::FUN_14156fc70()
{
    Element_1415703d0* local = localMemory;
    if (local == data)
        size = 0;
    int bytes = (localCapacity * (int)sizeof(Element_1415703d0) + 127) & 0xffffff80;
    hkLifoAllocator_1415703d0* allocator = (hkLifoAllocator_1415703d0*)TlsGetValue(DAT_145b02960);
    int aligned = (bytes + 15) & 0xfffffff0;
    if (bytes > allocator->slabSize || (char*)local + aligned != allocator->current || allocator->firstNonLifoEnd == (char*)local)
        FUN_141507190(allocator, local, aligned);
    else
        allocator->current = (char*)local;
    int flags = capacityAndFlags;
    size = 0;
    if (flags >= 0) {
        hkContainerAllocator& container = DAT_14382a4d0;
        container.bufFree(data, (flags & 0x3fffffff) * (int)sizeof(Element_1415703d0));
    }
    data = 0;
    capacityAndFlags = 0x80000000;
}
}   // namespace f4m_14156fc70

// @f4 0x14156fd30
namespace f4m_14156fd30 {
class hkMemoryAllocator_14156fd30
{
public:
    virtual void Unknown00();
    virtual void Unknown08();
    virtual void Unknown10();
    virtual void Unknown18();
    virtual void BufFree(void* data, int bytes);   // 0x20
};

extern hkMemoryAllocator_14156fd30 DAT_14382a4d0;   // container heap allocator

struct Element_14156fd30
{
    char data[0x40];
};

struct hkArray_14156fd30
{
    Element_14156fd30* data;    // 0x00
    int size;                   // 0x08
    int capacityAndFlags;       // 0x0C: 0x80000000 = do not deallocate

    void FUN_14156fd30();
};

// Clears the array and frees its buffer unless it is marked do-not-deallocate.
void hkArray_14156fd30::FUN_14156fd30()
{
    size = 0;
    if (capacityAndFlags >= 0)
    {
        hkMemoryAllocator_14156fd30& allocator = DAT_14382a4d0;
        allocator.BufFree(data, (capacityAndFlags & 0x3fffffff) * (int)sizeof(Element_14156fd30));
    }
    data = 0;
    capacityAndFlags = 0x80000000;
}
}   // namespace f4m_14156fd30

// @f4 0x14156fd90
namespace f4m_14156fd90 {
// The heap allocator's virtual table.  src: RTTI (hkMemoryAllocator)
struct hkAllocatorVtable {
    void* reserved0;
    void* reserved1;
    void* reserved2;
    void* reserved3;
    void (*bufFree)(void* allocator, void* p, int numBytes);
};

// The allocator singleton the engine's heap containers use.  src: RTTI (hkContainerHeapAllocator)
struct hkContainerHeapAllocator {
    hkAllocatorVtable* vtable;
};

extern hkContainerHeapAllocator DAT_14382a4d0;

// The header shared by every hkArray<T>.  src: RTTI (class key)
struct hkArrayBase {
    void* data;
    uint32_t size;
    int32_t capacityAndFlags;
};

void FUN_14156fd90(hkArrayBase* array)
{
    array->size = 0;
    if (array->capacityAndFlags >= 0) {
        DAT_14382a4d0.vtable->bufFree(&DAT_14382a4d0, array->data,
                                      (array->capacityAndFlags & 0x3fffffff) * 6);
        array->data = 0;
        array->capacityAndFlags = 0x80000000;
        return;
    }
    array->data = 0;
    array->capacityAndFlags = 0x80000000;
}
}   // namespace f4m_14156fd90

// @f4 0x14156fe10
namespace f4m_14156fe10 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* DAT_14382a4d0;

// src: REASONED; Frees owned physics array storage and resets the header.
void FUN_14156fe10(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        DAT_14382a4d0[4](&DAT_14382a4d0, array->data, (capacityAndFlags & 0x3fffffffu) * 64);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_14156fe10

// @f4 0x14156fe70
namespace f4m_14156fe70 {
// The heap allocator's virtual table.  src: RTTI (hkMemoryAllocator)
struct hkAllocatorVtable {
    void* reserved0;
    void* reserved1;
    void* reserved2;
    void* reserved3;
    void (*bufFree)(void* allocator, void* p, int numBytes);
};

// The allocator singleton the engine's heap containers use.  src: RTTI (hkContainerHeapAllocator)
struct hkContainerHeapAllocator {
    hkAllocatorVtable* vtable;
};

extern hkContainerHeapAllocator DAT_14382a4d0;

// The header shared by every hkArray<T>.  src: RTTI (class key)
struct hkArrayBase {
    void* data;
    uint32_t size;
    int32_t capacityAndFlags;
};

void FUN_14156fe70(hkArrayBase* array)
{
    array->size = 0;
    if (array->capacityAndFlags >= 0) {
        DAT_14382a4d0.vtable->bufFree(&DAT_14382a4d0, array->data,
                                      (array->capacityAndFlags & 0x3fffffff) * 6);
        array->data = 0;
        array->capacityAndFlags = 0x80000000;
        return;
    }
    array->data = 0;
    array->capacityAndFlags = 0x80000000;
}
}   // namespace f4m_14156fe70

// @f4 0x14156fed0
namespace f4m_14156fed0 {
struct AllocatorStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void *block, unsigned int bytes);
};

extern "C" char DAT_14382a4d0;

struct BufferStub
{
    void *data;
    unsigned int size;
    unsigned int capacity;

    // src: reasoned name - frees the block through the shared allocator and marks the buffer unallocated.
    void FUN_14156fed0();
};

void BufferStub::FUN_14156fed0()
{
    unsigned int cap = this->capacity;
    this->size = 0;

    if ((int)cap >= 0) {
        AllocatorStub *allocator = (AllocatorStub *)&DAT_14382a4d0;
        allocator->Free(this->data, (cap & 0x3fffffff) * 8);
        this->data = 0;
        this->capacity = 0x80000000;
        return;
    }

    this->data = 0;
    this->capacity = 0x80000000;
}
}   // namespace f4m_14156fed0

// @f4 0x14156ff30
namespace f4m_14156ff30 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void bufFree(void* pointer, int32_t bytes);
};

struct hkContainerHeapAllocator {
    __forceinline hkMemoryAllocator& Get() {
        return *reinterpret_cast<hkMemoryAllocator*>(this);
    }

    void* vtable;
};

extern hkContainerHeapAllocator DAT_14382a4d0;

struct Triple {
    uint16_t values[3];
};

template <class T>
struct hkArray {
    __forceinline void clearAndDeallocate() {
        size = 0;
        if ((capacityAndFlags & 0x80000000) == 0) {
            DAT_14382a4d0.Get().bufFree(data, (capacityAndFlags & 0x3fffffff) * sizeof(T));
        }
        data = 0;
        capacityAndFlags = 0x80000000;
    }

    T* data;
    int32_t size;
    int32_t capacityAndFlags;
};

struct TripleArray : hkArray<Triple> {
    void FUN_14156ff30();
};

// Empties the array and releases its storage.
void TripleArray::FUN_14156ff30() {
    clearAndDeallocate();
}
}   // namespace f4m_14156ff30

// @f4 0x14156ff90
namespace f4m_14156ff90 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* DAT_14382a4d0;

// src: REASONED; Frees owned physics array storage and resets the header.
void FUN_14156ff90(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        DAT_14382a4d0[4](&DAT_14382a4d0, array->data, (capacityAndFlags & 0x3fffffffu) * 64);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_14156ff90

// @f4 0x14156fff0
namespace f4m_14156fff0 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* DAT_14382a4d0;

// src: REASONED; Frees owned physics array storage and resets the header.
void FUN_14156fff0(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        DAT_14382a4d0[4](&DAT_14382a4d0, array->data, (capacityAndFlags & 0x3fffffffu) * 64);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_14156fff0
