// src/f4staging/f4blk_142460000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <stdint.h>
#include <math.h>
#include <string.h>

// @f4 0x14246d040
namespace f4m_14246d040 {
struct RenderObject;
struct RenderAllocator;

struct RenderEntry
{
    uint64_t identifier;
    RenderObject* object;
    uint64_t state;
    uint64_t sortKey;
    uint64_t flags;

    RenderEntry() throw() : object(0) {}
};

struct RenderEntries
{
    RenderEntry* data;
    size_t size;
    size_t capacity;
    RenderAllocator* allocator;
};

void FUN_14246d190(RenderEntries* entries, RenderAllocator* allocator, size_t size);

void FUN_14246d040(RenderEntries* entries, size_t size)
{
    const size_t previousSize = entries->size;
    FUN_14246d190(entries, entries->allocator, size);
    if (size > previousSize)
    {
        RenderEntry* entry = entries->data + previousSize;
        for (size_t remaining = size - previousSize; remaining; --remaining, ++entry)
            new (entry) RenderEntry;
    }
}
}   // namespace f4m_14246d040

// @f4 0x14246d0b0
namespace f4m_14246d0b0 {
struct ListHead;
extern ListHead DAT_143873020;

struct Element {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    ListHead* unk28;
    void* unk30;
    uint64_t unk38;

    Element() : unk10(0), unk18(0), unk20(0), unk28(&DAT_143873020), unk30(0) {}
};

struct ElementArray {
    Element* data;
    size_t size;
    size_t capacity;
    const void* heap;

    void FUN_14246d250(const void* heapAddress, size_t newSize);
    void FUN_14246d0b0(size_t newSize);
};

void ElementArray::FUN_14246d0b0(size_t newSize) {
    size_t oldSize = size;
    FUN_14246d250(heap, newSize);
    if (newSize > oldSize) {
        Element* item = data + oldSize;
        size_t count = newSize - oldSize;
        for (size_t i = 0; i < count; ++i, ++item)
            new (item) Element();
    }
}
}   // namespace f4m_14246d0b0

// @f4 0x14246d130
namespace f4m_14246d130 {
extern "C" void FUN_14246cdc0(void* self, void* alloc, size_t cap);
struct GArr {
    void* data;
    size_t size;
    size_t cap;
    void FUN_14246d130(void* alloc, size_t newSize);
};
void GArr::FUN_14246d130(void* alloc, size_t newSize) {
    if (newSize < size) {
        if (newSize >= (cap >> 1)) {
            size = newSize;
            return;
        }
        FUN_14246cdc0(this, alloc, newSize);
    } else {
        if (newSize <= cap) {
            size = newSize;
            return;
        }
        FUN_14246cdc0(this, alloc, newSize + (newSize >> 2));
    }
    size = newSize;
}
}   // namespace f4m_14246d130

// @f4 0x14246d190
namespace f4m_14246d190 {
// Scaleform array storage (SF_Array.h): resizing an array without constructing new elements; shrinking destroys
// the dropped elements (last first) and may release memory, growing reserves 25% extra.

namespace Scaleform {

typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId = 0) : StatId(statId) {}
    unsigned StatId;
};

class MemoryHeap
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void* Alloc(UPInt size, const AllocInfo* info = 0);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void* AllocAligned(UPInt size, UPInt align, const AllocInfo* info = 0);
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info = 0);
};

extern MemoryHeap* DAT_146577eb0;   // Memory::pGlobalHeap

class Memory
{
public:
    static void* AllocAutoHeap(const void* p, UPInt size, const AllocInfo& info)
    {
        return DAT_146577eb0->AllocAutoHeap(p, size, &info);
    }
    static void* Alloc(UPInt size, const AllocInfo& info) { return DAT_146577eb0->Alloc(size, &info); }
    static void* AllocInHeap(MemoryHeap* heap, UPInt size, const AllocInfo& info) { return heap->Alloc(size, &info); }
    static void* Realloc(void* p, UPInt newSize) { return DAT_146577eb0->Realloc(p, newSize); }
    static void Free(void* p) { DAT_146577eb0->Free(p); }
};

class RefCountNTSImpl
{
public:
    void Release() const;
};

template <class C>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject)
            pObject->Release();
    }

    C* pObject;
};

template <class T, int SID = 2>
struct AllocatorGH
{
    static void* Alloc(const void*, UPInt size) { return Memory::Alloc(size, AllocInfo(SID)); }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
    static void Destruct(T* p) { p->~T(); }
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i = 0; i < count; ++i, --p)
            p->~T();
    }
};

template <class T, int SID = 2>
struct AllocatorDH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        return Memory::AllocInHeap((MemoryHeap*)pheapAddr, size, AllocInfo(SID));
    }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
    static void Destruct(T* p) { p->~T(); }
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i = 0; i < count; ++i, --p)
            p->~T();
    }
};

template <class T, int SID = 2>
struct AllocatorLH
{
    static void* Alloc(const void* pheapAddr, UPInt size) { return Memory::AllocAutoHeap(pheapAddr, size, AllocInfo(SID)); }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
    static void Destruct(T* p) { p->~T(); }
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i = 0; i < count; ++i, --p)
            p->~T();
    }
};

struct ArrayDefaultPolicy
{
    ArrayDefaultPolicy() : Capacity(0) {}
    UPInt GetGranularity() const { return 4; }
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return 0; }

    UPInt Capacity;
};

template <int MinCapacity = 0, int Granularity = 4, int NeverShrink = 0>
struct ArrayConstPolicy
{
    ArrayConstPolicy() : Capacity(0) {}
    UPInt GetGranularity() const { return Granularity; }
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return NeverShrink != 0; }

    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity)
    {
        if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
            return;

        if (newCapacity == 0)
        {
            if (Data)
            {
                Allocator::Free(Data);
                Data = 0;
            }
            Policy.SetCapacity(0);
        }
        else
        {
            UPInt gran = Policy.GetGranularity();
            newCapacity = (newCapacity + gran - 1) / gran * gran;
            if (Data)
            {
                Data = (T*)Allocator::Realloc(Data, sizeof(T) * newCapacity);
            }
            else
            {
                Data = (T*)Allocator::Alloc(pheapAddr, sizeof(T) * newCapacity);
            }
            Policy.SetCapacity(newCapacity);
        }
    }

    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
    {
        UPInt oldSize = Size;
        if (newSize < oldSize)
        {
            Allocator::DestructArray(Data + newSize, oldSize - newSize);
            if (newSize < (Policy.GetCapacity() >> 1))
                Reserve(pheapAddr, newSize);
        }
        else if (newSize > Policy.GetCapacity())
        {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};

namespace Render {
struct TextMeshEntry
{
    void* pUnk00;
    Ptr<RefCountNTSImpl> pUnk08;   // field names not known
    char Unk10[0x18];
};
}

// src: PC_PDB_2019 0x14246d190
template void ArrayDataBase<Render::TextMeshEntry, AllocatorDH<Render::TextMeshEntry, 2>, ArrayDefaultPolicy>::ResizeNoConstruct(const void* pheapAddr, UPInt newSize);

}
}   // namespace f4m_14246d190

// @f4 0x14246d250
namespace f4m_14246d250 {
uint64_t FUN_14246cf20(uint64_t, uint64_t, uint64_t);
uint64_t FUN_14246b670(uint64_t, uint64_t);

void FUN_14246d250(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    if (!(arg3 >= value1)) {
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1);
        const uint64_t callResult1 = FUN_14246b670(((arg3 << 6) + value2), (value1 - arg3));
        const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
        if (!(arg3 >= (value4 >> 1))) {
            FUN_14246cf20(arg1, arg2, arg3);
            *reinterpret_cast<uint64_t*>(arg1 + 0x8) = arg3;
            return;
        }
        *reinterpret_cast<uint64_t*>(arg1 + 0x8) = arg3;
        return;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    if (!(arg3 <= value2)) {
        const uint64_t callResult1 = FUN_14246cf20(arg1, arg2, ((arg3 >> 2) + arg3));
        *reinterpret_cast<uint64_t*>(arg1 + 0x8) = arg3;
        return;
    }
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = arg3;
    return;
}
}   // namespace f4m_14246d250

// @f4 0x14246d350
namespace f4m_14246d350 {
extern const double DAT_14302b490;

struct ScaledValue
{
    char pad00[0x0a];
    unsigned short value;  // 0a: stored as a whole number of scale units
};

// Stores the float argument scaled by a constant factor, rounded down.
void FUN_14246d350(ScaledValue* self, float amount)
{
    self->value = (unsigned short)floor(amount * DAT_14302b490);
}
}   // namespace f4m_14246d350

// @f4 0x14246d3e0
namespace f4m_14246d3e0 {
extern void FUN_1423271e0(uint64_t);
extern uint64_t FUN_14246c5a0(void);
extern void FUN_142474c50(uint64_t, uint64_t);

void FUN_14246d3e0(int64_t argument1)
{
  int64_t value1;
  uint64_t value2;

  value1 = FUN_14246c5a0();
  if (value1 != 0) {
    *(short *)(value1 + 8) = *(short *)(value1 + 8) + 1;
  }
  value2 = 0;
  if (*(uint64_t *)(argument1 + 0x30) > 0) {
    do {
      FUN_142474c50((uint64_t)(*(uint64_t *)(*(int64_t *)(*(int64_t *)(argument1 + 0x28) + value2 * 8) + 0x18)), (uint64_t)(value1));
      value2 = value2 + 1;
    } while (value2 < *(uint64_t *)(argument1 + 0x30));
  }
  if (value1 != 0) {
    FUN_1423271e0((uint64_t)(value1));
  }
  return;
}
}   // namespace f4m_14246d3e0

// @f4 0x14246d790
namespace f4m_14246d790 {
struct RenderResources;

struct RenderResource
{
    void* dispatch;
    uint32_t references;
};

struct ScreenRectangle
{
    float left;
    float top;
    float right;
    float bottom;
};

// One 48-byte entry of the queue's paged command array.
struct DrawCommand
{
    uint32_t operation;
    uint32_t sequence;
    uint32_t layer;
    RenderResource* resource;
    ScreenRectangle bounds;
    uint32_t flags;
};

// Paged array of commands: 64 commands per page.
struct DrawCommandPages
{
    void* heap;
    size_t count;
    size_t pageCount;
    size_t pageCapacity;
    DrawCommand** pages;
};

// Allocates the page with the given index.
void FUN_14246f130(DrawCommandPages* pages, size_t page);

struct DrawQueue
{
    void* dispatch;
    void* renderer;
    void* target;
    void* context;
    void* state;
    DrawCommandPages commands;
};

RenderResource* FUN_142434db0(RenderResources* resources, uint32_t type, uint32_t index);

struct RenderContext
{
    void* dispatch;
    void* renderer;
    void* target;
    RenderResources* resources;

    void FUN_14246d790(DrawQueue* queue, uint32_t layer, uint32_t flags, const ScreenRectangle* bounds);
};

// Appends a command for the default resource (referenced once more) covering the given bounds.
void RenderContext::FUN_14246d790(DrawQueue* queue, uint32_t layer, uint32_t flags, const ScreenRectangle* bounds)
{
    DrawCommand command;
    memset(&command.operation, 0, sizeof(command.operation));
    command.sequence = static_cast<uint32_t>(queue->commands.count);
    command.layer = layer;
    RenderResource* resource = FUN_142434db0(resources, 0, 0);
    ++resource->references;
    command.resource = resource;
    command.bounds.left = bounds->left;
    command.bounds.top = bounds->top;
    command.bounds.right = bounds->right;
    command.bounds.bottom = bounds->bottom;
    command.flags = flags;

    DrawCommandPages* storage = &queue->commands;
    size_t page = storage->count >> 6;
    if (page >= storage->pageCount)
        FUN_14246f130(storage, page);
    memcpy(&storage->pages[page][storage->count & 63], &command, sizeof(command));
    ++storage->count;
}
}   // namespace f4m_14246d790

// @f4 0x14246d880
namespace f4m_14246d880 {
struct Heap_14246d880;

struct Manager_14246d880 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    Heap_14246d880* heap;
};

struct Position_14246d880 {
    float x;
    float y;
    float z;
    float w;
};

struct TrackedObject_14246d880 {
    uint64_t unk00;
    uint32_t refCount;
    uint32_t unk0c;
};

struct GrowthBuffer_14246d880 {
    uint64_t unk00;
};

struct Record_14246d880 {
    uint16_t type;
    uint16_t type_hi;
    uint32_t index;
    uint32_t value;
    uint32_t unk0c;
    TrackedObject_14246d880* object;
    float a;
    float b;
    float c;
    float d;
    uint64_t unk28;
};

struct Container_14246d880 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    GrowthBuffer_14246d880 growth;
    uint64_t counter;
    uint64_t capacity;
    uint64_t unk40;
    Record_14246d880** blocks;
    __forceinline Container_14246d880(const Container_14246d880& rhs_) { unk00 = rhs_.unk00; unk08 = rhs_.unk08; unk10 = rhs_.unk10; unk18 = rhs_.unk18; unk20 = rhs_.unk20; growth = rhs_.growth; counter = rhs_.counter; capacity = rhs_.capacity; unk40 = rhs_.unk40; blocks = rhs_.blocks; }
    Container_14246d880() {}
};

extern "C" TrackedObject_14246d880* FUN_142434db0(Heap_14246d880* heap, uint32_t type, uint32_t zero, Position_14246d880* position);
extern "C" void FUN_14246f130(GrowthBuffer_14246d880* growth, uint64_t block);

static __forceinline void Help_1(Record_14246d880& record, Container_14246d880*& container, Manager_14246d880*& manager, Position_14246d880*& position)
{
    record.index = (uint32_t)((container->counter));

    TrackedObject_14246d880* object = FUN_142434db0((manager->heap), 10, 0, position);

    ++object->refCount;
    record.object = (object);
}

// src: PC_PDB_2019 0x14246d880
void FUN_14246d880(Manager_14246d880* manager, Container_14246d880* container, uint32_t value, Position_14246d880* position)
{
    {
      {
        Record_14246d880 record;
        record.value = value;
        record.type = 10;
        record.type_hi = 0;
        Help_1(record, container, manager, position);

        record.a = position->x;
        record.b = position->y;
        record.c = position->z;
        record.d = position->w;

        {
          uint64_t block = (&container->counter)[0] >> 6;
          if (block >= container->capacity)
              FUN_14246f130(&container->growth, block);

          auto t1 = container->counter;
          container->blocks[block][(t1) & 0x3f] = record;
        }
      }
      ++container->counter;
    }
}
}   // namespace f4m_14246d880
