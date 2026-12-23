// src/f4staging/f4blk_140230000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include <new>
#include "BSScrapArray.h"
#include "NiPoint3.h"
#include <xmmintrin.h>
#include <stdint.h>

// @f4 0x14023e050
namespace f4m_14023e050 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c632f8;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_14023e050(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c632f8;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_14023e050

// @f4 0x14023e0a0
namespace f4m_14023e0a0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c632e0;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_14023e0a0(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c632e0;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_14023e0a0

// @f4 0x14023e0f0
namespace f4m_14023e0f0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    Object2* m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object3
{
    virtual void vf0();
    virtual void* vf1(int);
    int m8; // +0x8
};


extern int DAT_1438cce00;
extern unsigned char DAT_142c632f8[];
extern unsigned char DAT_1438cc980[];
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);

void* FUN_14023e0f0(Object* apArg1, int apArg2)
{
    if (apArg1->m10 != 0)
    {
        Object3* sub = (Object3*)&apArg1->m10->m20;
        long result = _InterlockedExchangeAdd((long*)&sub->m8, -1);
        if (((result - 1) & 0x3ff) == 0)
        {
            sub->vf1(apArg2);
        }
    }
    apArg1->m0 = DAT_142c632f8;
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
}   // namespace f4m_14023e0f0

// @f4 0x14023e170
namespace f4m_14023e170 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_14023abc0(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_14023e170(void* object, uint32_t flags)
{
    FUN_14023abc0(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_14023e170

// @f4 0x14023e1d0
namespace f4m_14023e1d0 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

struct TESOpenCloseEvent;
struct TESDestructionStageChangedEvent;
namespace TESHarvestEvent { struct ItemHarvested; }
namespace LocationLinked { struct Event; }
namespace Bleedout { struct Event; }

template<class Event>
struct BSTEventSink
{
    virtual ~BSTEventSink() {}
    virtual uint32_t ProcessEvent(const Event& event, void* source);
};

struct WorkshopReferenceEventSink :
    BSTEventSink<TESOpenCloseEvent>,
    BSTEventSink<TESDestructionStageChangedEvent>,
    BSTEventSink<TESHarvestEvent::ItemHarvested>,
    BSTEventSink<LocationLinked::Event>,
    BSTEventSink<Bleedout::Event>
{
    WorkshopReferenceEventSink* FUN_14023e1d0(uint32_t flags);
};

WorkshopReferenceEventSink* WorkshopReferenceEventSink::FUN_14023e1d0(uint32_t flags)
{
    this->BSTEventSink<Bleedout::Event>::~BSTEventSink();
    this->BSTEventSink<LocationLinked::Event>::~BSTEventSink();
    this->BSTEventSink<TESHarvestEvent::ItemHarvested>::~BSTEventSink();
    this->BSTEventSink<TESDestructionStageChangedEvent>::~BSTEventSink();
    this->BSTEventSink<TESOpenCloseEvent>::~BSTEventSink();

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_14023e1d0

// @f4 0x14023e250
namespace f4m_14023e250 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint8_t DAT_142c4a7c0[];
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

uint64_t * FUN_14023e250(uint64_t *argument1,uint64_t argument2)
{
  int64_t value1;

  *argument1 = reinterpret_cast<uint64_t>(DAT_142c4a7c0);
  if ((argument2 & 1) != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0x90));
  }
  return argument1;
}
}   // namespace f4m_14023e250

// @f4 0x14023e290
namespace f4m_14023e290 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_1414d8570(void* self);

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

hkObj* target_14023e290(hkObj* self, uint32_t flags) {
    FUN_1414d8570(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x70 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_14023e290

// @f4 0x14023e2f0
namespace f4m_14023e2f0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_14023acf0(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

void* target_14023e2f0(void* self, uint32_t flags) {
    FUN_14023acf0(self);
    if ((flags & 1) && self) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, 0x410);
    }
    return self;
}
}   // namespace f4m_14023e2f0

// @f4 0x14023e340
namespace f4m_14023e340 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern unsigned long DAT_145b02960;

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

struct hkMemoryRouter {
    uint8_t pad00[0x58];
    hkMemoryAllocator* m_heap;
};

namespace Workshop {

class hknpClosestConnectPointCollector {
public:
    virtual ~hknpClosestConnectPointCollector();
};

} // namespace Workshop

// src: PC_PDB_2019 0x14023e340
void* FUN_14023e340(Workshop::hknpClosestConnectPointCollector* self, unsigned int flags) {
    self->Workshop::hknpClosestConnectPointCollector::~hknpClosestConnectPointCollector();
    if ((flags & 1) != 0 && self != nullptr) {
        hkMemoryRouter* router = static_cast<hkMemoryRouter*>(TlsGetValue(DAT_145b02960));
        router->m_heap->blockFree(self, 0x400);
    }
    return self;
}
}   // namespace f4m_14023e340

// @f4 0x14023e390
namespace f4m_14023e390 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern unsigned long DAT_145b02960;

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

struct hkMemoryRouter {
    uint8_t pad00[0x58];
    hkMemoryAllocator* m_heap;
};

class hknpShape {
public:
    ~hknpShape();

    void* vftable;
    uint16_t m_unk08;
    uint16_t m_memSizeAndFlags;
    uint8_t pad0C[0x44];
};

// src: PC_PDB_2019 0x14023e390
void* FUN_14023e390(hknpShape* self, unsigned int flags) {
    self->~hknpShape();
    if (flags & 1) {
        uint16_t memSize = self->m_memSizeAndFlags;
        int size = (memSize == 0xffff) ? 0x50 : static_cast<int>(memSize);
        hkMemoryRouter* router = static_cast<hkMemoryRouter*>(TlsGetValue(DAT_145b02960));
        router->m_heap->blockFree(self, size);
    }
    return self;
}
}   // namespace f4m_14023e390

// @f4 0x14023e3f0
namespace f4m_14023e3f0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_14023af30(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

void* target_14023e3f0(void* self, uint32_t flags) {
    FUN_14023af30(self);
    if ((flags & 1) && self) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, 0x400);
    }
    return self;
}
}   // namespace f4m_14023e3f0

// @f4 0x14023e440
namespace f4m_14023e440 {
extern "C" uint32_t DAT_145b02960;
extern "C" void* DAT_142c4a7c0[];
extern "C" void* (*DAT_142c175d0)(uint32_t index);

struct BaseObject_14023e440
{
    void** vfptr;                     
};

struct Tracker_14023e440
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10(void* object, uint32_t flags) = 0;
};

struct TlsData_14023e440
{
    void* unk00;                      
    void* unk08;                      
    void* unk10;                      
    void* unk18;                      
    void* unk20;                      
    void* unk28;                      
    void* unk30;                      
    void* unk38;                      
    void* unk40;                      
    void* unk48;                      
    void* unk50;                      
    Tracker_14023e440* tracker;       
};

BaseObject_14023e440* FUN_14023e440(BaseObject_14023e440* object, uint8_t flag)
{
    object->vfptr = DAT_142c4a7c0;

    if (flag & 1)
    {
        Tracker_14023e440* tracker = ((TlsData_14023e440*)DAT_142c175d0(DAT_145b02960))->tracker;
        tracker->unk10(object, 0x40);
    }

    return object;
}
}   // namespace f4m_14023e440

// @f4 0x14023e480
namespace f4m_14023e480 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x50];
    void* m50; // +0x50
};

struct Object2
{
    uint8_t pad0[0x58];
    Object3* m58; // +0x58
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(Object*, int);
};


extern int DAT_145b02960;
extern "C" __declspec(dllimport) Object2* __stdcall TlsGetValue(int);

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

Object* FUN_14023e480(Object* apArg1, int apArg2)
{
    if (apArg1->m50 != 0)
    {
        HkRemoveReference(apArg1->m50);
    }
    apArg1->m50 = 0;
    if ((apArg2 & 1) != 0)
    {
        TlsGetValue(DAT_145b02960)->m58->vf2(apArg1, 0x80);
    }
    return apArg1;
}
}   // namespace f4m_14023e480

// @f4 0x14023e510
namespace f4m_14023e510 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_141db48f0(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

void* target_14023e510(void* self, uint32_t flags) {
    FUN_141db48f0(self);
    if ((flags & 1) && self) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, 0x400);
    }
    return self;
}
}   // namespace f4m_14023e510

// @f4 0x14023e560
namespace f4m_14023e560 {
extern uint32_t DAT_145b02960;
extern void* DAT_142c4a7c0;
extern void* (*DAT_142c175d0)(uint32_t);

struct BaseObject_14023e560
{
    void* vtable; 
};

struct HeapManager_14023e560
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10(void* object, uint32_t size) = 0;
};

struct ThreadData_14023e560
{
    void* unk00; 
    void* unk08; 
    void* unk10; 
    void* unk18; 
    void* unk20; 
    void* unk28; 
    void* unk30; 
    void* unk38; 
    void* unk40; 
    void* unk48; 
    void* unk50; 
    HeapManager_14023e560* heapManager; 
};

BaseObject_14023e560* FUN_14023e560(BaseObject_14023e560* object, uint8_t flags)
{
    object->vtable = &DAT_142c4a7c0;

    if (flags & 1)
    {
        ThreadData_14023e560* threadData = (ThreadData_14023e560*)DAT_142c175d0(DAT_145b02960);
        threadData->heapManager->unk10(object, 0xb0);
    }

    return object;
}
}   // namespace f4m_14023e560

// @f4 0x14023e610
namespace f4m_14023e610 {
// The block of a BSTSmallArray: N bytes stored inline while the top bit of capacity is set.  src: RTTI
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    void* GetData() { return (capacity & 0x80000000) ? static_cast<void*>(local) : heap; }

    uint32_t capacity;  // 00
    uint32_t pad04;
    union {
        void* heap;     // 08
        char local[N];
    };
};

// A BSTSmallArray of 4-byte items.
struct SmallArray14023e610 {
    BSTSmallArrayHeapAllocator<16> allocator;  // 00
    BSTArrayBase base;                        // 18

    uint32_t FUN_14023e610(const uint32_t& item);
};

// BSTSmallArray<T>::push_back: append a copy of `item`; returns its index, or -1 when the array could not grow.
uint32_t SmallArray14023e610::FUN_14023e610(const uint32_t& item)
{
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<16> > functor(&allocator);
    uint32_t index = base.AddUninitialized(functor, allocator.capacity & 0x7fffffff, sizeof(uint32_t));
    if (index != 0xffffffff)
    {
        new (static_cast<uint32_t*>(allocator.GetData()) + index) uint32_t(item);
    }
    return index;
}
}   // namespace f4m_14023e610

// @f4 0x14023e690
namespace f4m_14023e690 {
// The element type: the array holds pointers to keywords.
struct Keyword;

// The array object: the heap block and its capacity, followed by the element count.
struct KeywordPointerArray
{
    BSTArrayHeapAllocator storage;  // 0x00
    BSTArrayBase base;              // 0x10
};

// Appends one keyword pointer, growing the array first when it is full, and returns its index.
uint32_t FUN_14023e690(KeywordPointerArray* array, Keyword* const& keyword)
{
    const uint32_t capacity = array->storage.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->storage);
    const uint32_t index = array->base.AddUninitialized(allocator, capacity, 8);
    new (static_cast<Keyword**>(array->storage.data) + index) Keyword*(keyword);
    return index;
}
}   // namespace f4m_14023e690

// @f4 0x14023e6f0
namespace f4m_14023e6f0 {
struct Workshop_MatchingConnectPoint;  // Workshop::MatchingConnectPoint

// BSTArray<Workshop::MatchingConnectPoint*, BSTArrayHeapAllocator>
struct Workshop_MatchingConnectPointPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t FUN_14023e6f0(Workshop_MatchingConnectPoint* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t Workshop_MatchingConnectPointPtrArray::FUN_14023e6f0(Workshop_MatchingConnectPoint* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(Workshop_MatchingConnectPoint*));
    if (index != (uint32_t)-1) {
        new (&static_cast<Workshop_MatchingConnectPoint**>(data)[index]) Workshop_MatchingConnectPoint*(item);
    }
    return index;
}
}   // namespace f4m_14023e6f0

// @f4 0x14023e750
namespace f4m_14023e750 {
struct BSTEventSinkWorkshop_BuildableAreaEvent;  // BSTEventSink<Workshop::BuildableAreaEvent>

// BSTArray<BSTEventSink<Workshop::BuildableAreaEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_BuildableAreaEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t FUN_14023e750(BSTEventSinkWorkshop_BuildableAreaEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkWorkshop_BuildableAreaEventPtrArray::FUN_14023e750(BSTEventSinkWorkshop_BuildableAreaEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkWorkshop_BuildableAreaEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkWorkshop_BuildableAreaEvent**>(data)[index]) BSTEventSinkWorkshop_BuildableAreaEvent*(item);
    }
    return index;
}
}   // namespace f4m_14023e750

// @f4 0x14023e7b0
namespace f4m_14023e7b0 {
struct BSTEventSinkWorkshop_ItemDestroyedEvent;  // BSTEventSink<Workshop::ItemDestroyedEvent>

// BSTArray<BSTEventSink<Workshop::ItemDestroyedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_ItemDestroyedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t FUN_14023e7b0(BSTEventSinkWorkshop_ItemDestroyedEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkWorkshop_ItemDestroyedEventPtrArray::FUN_14023e7b0(BSTEventSinkWorkshop_ItemDestroyedEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkWorkshop_ItemDestroyedEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkWorkshop_ItemDestroyedEvent**>(data)[index]) BSTEventSinkWorkshop_ItemDestroyedEvent*(item);
    }
    return index;
}
}   // namespace f4m_14023e7b0

// @f4 0x14023e810
namespace f4m_14023e810 {
struct BSTEventSinkWorkshop_ItemGrabbedEvent;  // BSTEventSink<Workshop::ItemGrabbedEvent>

// BSTArray<BSTEventSink<Workshop::ItemGrabbedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_ItemGrabbedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t FUN_14023e810(BSTEventSinkWorkshop_ItemGrabbedEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkWorkshop_ItemGrabbedEventPtrArray::FUN_14023e810(BSTEventSinkWorkshop_ItemGrabbedEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkWorkshop_ItemGrabbedEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkWorkshop_ItemGrabbedEvent**>(data)[index]) BSTEventSinkWorkshop_ItemGrabbedEvent*(item);
    }
    return index;
}
}   // namespace f4m_14023e810

// @f4 0x14023e870
namespace f4m_14023e870 {
struct BSTEventSinkWorkshop_ItemMovedEvent;  // BSTEventSink<Workshop::ItemMovedEvent>

// BSTArray<BSTEventSink<Workshop::ItemMovedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_ItemMovedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t FUN_14023e870(BSTEventSinkWorkshop_ItemMovedEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkWorkshop_ItemMovedEventPtrArray::FUN_14023e870(BSTEventSinkWorkshop_ItemMovedEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkWorkshop_ItemMovedEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkWorkshop_ItemMovedEvent**>(data)[index]) BSTEventSinkWorkshop_ItemMovedEvent*(item);
    }
    return index;
}
}   // namespace f4m_14023e870

// @f4 0x14023e8d0
namespace f4m_14023e8d0 {
struct BSTEventSinkWorkshop_ItemPlacedEvent;  // BSTEventSink<Workshop::ItemPlacedEvent>

// BSTArray<BSTEventSink<Workshop::ItemPlacedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_ItemPlacedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t FUN_14023e8d0(BSTEventSinkWorkshop_ItemPlacedEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkWorkshop_ItemPlacedEventPtrArray::FUN_14023e8d0(BSTEventSinkWorkshop_ItemPlacedEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkWorkshop_ItemPlacedEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkWorkshop_ItemPlacedEvent**>(data)[index]) BSTEventSinkWorkshop_ItemPlacedEvent*(item);
    }
    return index;
}
}   // namespace f4m_14023e8d0

// @f4 0x14023e930
namespace f4m_14023e930 {
struct BSTEventSinkWorkshop_ItemRepairedEvent;  // BSTEventSink<Workshop::ItemRepairedEvent>

// BSTArray<BSTEventSink<Workshop::ItemRepairedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_ItemRepairedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t FUN_14023e930(BSTEventSinkWorkshop_ItemRepairedEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkWorkshop_ItemRepairedEventPtrArray::FUN_14023e930(BSTEventSinkWorkshop_ItemRepairedEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkWorkshop_ItemRepairedEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkWorkshop_ItemRepairedEvent**>(data)[index]) BSTEventSinkWorkshop_ItemRepairedEvent*(item);
    }
    return index;
}
}   // namespace f4m_14023e930

// @f4 0x14023e990
namespace f4m_14023e990 {
struct BSTEventSinkWorkshop_ItemScrappedEvent;  // BSTEventSink<Workshop::ItemScrappedEvent>

// BSTArray<BSTEventSink<Workshop::ItemScrappedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_ItemScrappedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t FUN_14023e990(BSTEventSinkWorkshop_ItemScrappedEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkWorkshop_ItemScrappedEventPtrArray::FUN_14023e990(BSTEventSinkWorkshop_ItemScrappedEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkWorkshop_ItemScrappedEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkWorkshop_ItemScrappedEvent**>(data)[index]) BSTEventSinkWorkshop_ItemScrappedEvent*(item);
    }
    return index;
}
}   // namespace f4m_14023e990

// @f4 0x14023e9f0
namespace f4m_14023e9f0 {
struct BSTEventSinkPickRefUpdateEvent;  // BSTEventSink<PickRefUpdateEvent>

// BSTArray<BSTEventSink<PickRefUpdateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPickRefUpdateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t FUN_14023e9f0(BSTEventSinkPickRefUpdateEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkPickRefUpdateEventPtrArray::FUN_14023e9f0(BSTEventSinkPickRefUpdateEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkPickRefUpdateEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkPickRefUpdateEvent**>(data)[index]) BSTEventSinkPickRefUpdateEvent*(item);
    }
    return index;
}
}   // namespace f4m_14023e9f0

// @f4 0x14023ea50
namespace f4m_14023ea50 {
struct BSTEventSinkWorkshop_PlacementStatusEvent;  // BSTEventSink<Workshop::PlacementStatusEvent>

// BSTArray<BSTEventSink<Workshop::PlacementStatusEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_PlacementStatusEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t FUN_14023ea50(BSTEventSinkWorkshop_PlacementStatusEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkWorkshop_PlacementStatusEventPtrArray::FUN_14023ea50(BSTEventSinkWorkshop_PlacementStatusEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkWorkshop_PlacementStatusEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkWorkshop_PlacementStatusEvent**>(data)[index]) BSTEventSinkWorkshop_PlacementStatusEvent*(item);
    }
    return index;
}
}   // namespace f4m_14023ea50

// @f4 0x14023eab0
namespace f4m_14023eab0 {
struct BSTEventSinkWorkshop_PowerOffEvent;  // BSTEventSink<Workshop::PowerOffEvent>

// BSTArray<BSTEventSink<Workshop::PowerOffEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_PowerOffEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t FUN_14023eab0(BSTEventSinkWorkshop_PowerOffEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkWorkshop_PowerOffEventPtrArray::FUN_14023eab0(BSTEventSinkWorkshop_PowerOffEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkWorkshop_PowerOffEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkWorkshop_PowerOffEvent**>(data)[index]) BSTEventSinkWorkshop_PowerOffEvent*(item);
    }
    return index;
}
}   // namespace f4m_14023eab0

// @f4 0x14023eb10
namespace f4m_14023eb10 {
struct BSTEventSinkWorkshop_PowerOnEvent;  // BSTEventSink<Workshop::PowerOnEvent>

// BSTArray<BSTEventSink<Workshop::PowerOnEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_PowerOnEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t FUN_14023eb10(BSTEventSinkWorkshop_PowerOnEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkWorkshop_PowerOnEventPtrArray::FUN_14023eb10(BSTEventSinkWorkshop_PowerOnEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkWorkshop_PowerOnEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkWorkshop_PowerOnEvent**>(data)[index]) BSTEventSinkWorkshop_PowerOnEvent*(item);
    }
    return index;
}
}   // namespace f4m_14023eb10

// @f4 0x14023eb70
namespace f4m_14023eb70 {
struct BSTEventSinkWorkshop_WorkshopModeEvent;  // BSTEventSink<Workshop::WorkshopModeEvent>

// BSTArray<BSTEventSink<Workshop::WorkshopModeEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_WorkshopModeEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t FUN_14023eb70(BSTEventSinkWorkshop_WorkshopModeEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkWorkshop_WorkshopModeEventPtrArray::FUN_14023eb70(BSTEventSinkWorkshop_WorkshopModeEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkWorkshop_WorkshopModeEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkWorkshop_WorkshopModeEvent**>(data)[index]) BSTEventSinkWorkshop_WorkshopModeEvent*(item);
    }
    return index;
}
}   // namespace f4m_14023eb70

// @f4 0x14023ebd0
namespace f4m_14023ebd0 {
struct PowerUtils_PowerGrid;  // PowerUtils::PowerGrid

// BSTArray<PowerUtils::PowerGrid*, BSTArrayHeapAllocator>
struct PowerUtils_PowerGridPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t FUN_14023ebd0(PowerUtils_PowerGrid* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t PowerUtils_PowerGridPtrArray::FUN_14023ebd0(PowerUtils_PowerGrid* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(PowerUtils_PowerGrid*));
    if (index != (uint32_t)-1) {
        new (&static_cast<PowerUtils_PowerGrid**>(data)[index]) PowerUtils_PowerGrid*(item);
    }
    return index;
}
}   // namespace f4m_14023ebd0

// @f4 0x14023ec30
namespace f4m_14023ec30 {
// BSScrapArrayAllocator: the heap block of a scrap array.  src: RTTI (class key)
class BSScrapArrayAllocator
{
public:
    void* heap;
    void** elements;
    uint32_t capacity;
};

typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> ScrapAllocatorFunctor;

// BSTArray<void*, BSScrapArrayAllocator>
struct ScrapPointerArray : BSScrapArrayAllocator, BSTArrayBase
{
};

// Appends one element and hands back its index, or -1 when the array could not grow.
uint32_t FUN_14023ec30(ScrapPointerArray* array, void* const& value)
{
    const uint32_t available = array->capacity;
    ScrapAllocatorFunctor allocator(array);
    const uint32_t index = array->AddUninitialized(allocator, available, sizeof(value));
    if (index != uint32_t(-1))
    {
        new (array->elements + index) void*(value);
    }
    return index;
}
}   // namespace f4m_14023ec30

// @f4 0x14023ec90
namespace f4m_14023ec90 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_14023ec90(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_14023ec90

// @f4 0x14023ecf0
namespace f4m_14023ecf0 {
struct BhkNPCollisionObject;  // bhkNPCollisionObject

// BSTArray<bhkNPCollisionObject*, BSTArrayHeapAllocator>
struct BhkNPCollisionObjectPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t FUN_14023ecf0(BhkNPCollisionObject* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BhkNPCollisionObjectPtrArray::FUN_14023ecf0(BhkNPCollisionObject* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BhkNPCollisionObject*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BhkNPCollisionObject**>(data)[index]) BhkNPCollisionObject*(item);
    }
    return index;
}
}   // namespace f4m_14023ecf0

// @f4 0x14023ed50
namespace f4m_14023ed50 {
// BSTTuple<TESBoundObject*,uint>
struct BSTTupleTESBoundObjectUint {
    BSTTupleTESBoundObjectUint(const BSTTupleTESBoundObjectUint& other)
    {
        value0 = other.value0;
        value1 = other.value1;
    }

    uint64_t value0;
    uint32_t value1;
};

// BSTArray<BSTTuple<TESBoundObject*,uint>, BSTArrayHeapAllocator>
struct BSTTupleTESBoundObjectUintArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const BSTTupleTESBoundObjectUint& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t BSTTupleTESBoundObjectUintArray::Add(const BSTTupleTESBoundObjectUint& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTTupleTESBoundObjectUint));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTTupleTESBoundObjectUint*>(data)[index]) BSTTupleTESBoundObjectUint(item);
    }
    return index;
}
}   // namespace f4m_14023ed50

// @f4 0x14023edb0
namespace f4m_14023edb0 {
struct ScrapArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// Appends a pointer-sized element to a scrap-allocated array and returns its index.
uint32_t FUN_14023edb0(ScrapArray* array, void** element)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        void** slot = &static_cast<void**>(array->allocator.data)[index];
        if (slot) {
            *slot = *element;
        }
    }
    return index;
}
}   // namespace f4m_14023edb0

// @f4 0x14023ee10
namespace f4m_14023ee10 {
__declspec(align(16)) struct NiMatrix3
{
    float entry[3][4];

    NiMatrix3(const NiMatrix3& other)
    {
        _mm_store_ps(entry[0], _mm_load_ps(other.entry[0]));
        _mm_store_ps(entry[1], _mm_load_ps(other.entry[1]));
        _mm_store_ps(entry[2], _mm_load_ps(other.entry[2]));
    }
};

__declspec(align(16)) struct NiTransform
{
    NiMatrix3 rotate;
    NiPoint3 translate;
    float scale;

    NiTransform(const NiTransform& other) : rotate(other.rotate), scale(1.0f)
    {
        _mm_store_ps(&translate.x, _mm_load_ps(&other.translate.x));
    }
};

struct TransformItem
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0C;
    uint32_t unk10;
    uint32_t unk14;
    NiTransform transform;
    uint32_t unk60;
};

struct TransformItemArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t FUN_14023ee10(const TransformItem& item);
};

// Appends a copy of item and returns its index, or -1 when the array could not grow.
uint32_t TransformItemArray::FUN_14023ee10(const TransformItem& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    uint32_t index = AddUninitialized(functor, capacity, sizeof(TransformItem));
    if (index != 0xFFFFFFFF)
        new (static_cast<TransformItem*>(data) + index) TransformItem(item);
    return index;
}
}   // namespace f4m_14023ee10

// @f4 0x14023eec0
namespace f4m_14023eec0 {
// BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215 {
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215(const BSPointerHandleTESObjectREFRBSUntypedPointerHandle215& other)
    {
        value0 = other.value0;
    }

    uint32_t value0;
};
class ScrapHeap;

// BSTArray<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>, BSScrapArrayAllocator>
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215ArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t Add(const BSPointerHandleTESObjectREFRBSUntypedPointerHandle215& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t BSPointerHandleTESObjectREFRBSUntypedPointerHandle215ArrayScrap::Add(const BSPointerHandleTESObjectREFRBSUntypedPointerHandle215& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSPointerHandleTESObjectREFRBSUntypedPointerHandle215*>(data)[index]) BSPointerHandleTESObjectREFRBSUntypedPointerHandle215(item);
    }
    return index;
}
}   // namespace f4m_14023eec0

// @f4 0x14023ef20
namespace f4m_14023ef20 {
class TESObjectREFR {
public:
    uint8_t pad00[0x28];
    long refCount;
};

class HandleManager;

template <class T, class Manager>
class BSPointerHandleManagerInterface;

template <class T>
class NiPointer {
public:
    NiPointer(const NiPointer& rhs) : m_pObject(rhs.m_pObject) {
        T* ptr = rhs.m_pObject;
        if (ptr) {
            _InterlockedIncrement(&ptr->refCount);
        }
        m_pObject = ptr;
    }

    T* m_pObject;
};

template <class Interface>
class BSPointerHandleSmartPointer;

template <>
class BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> >
    : public NiPointer<TESObjectREFR> {
public:
    BSPointerHandleSmartPointer(const BSPointerHandleSmartPointer& rhs)
        : NiPointer<TESObjectREFR>(rhs) {}
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    unsigned int Add(const T& aValue);
};

// src: PC_PDB_2019 0x14023ef20
template <>
unsigned int BSTArray<
    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> >,
    BSScrapArrayAllocator>::Add(
    const BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> >& aValue) {
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    unsigned int index = AddUninitialized(functor, capacity, sizeof(BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> >));
    if (index != static_cast<unsigned int>(-1)) {
        typedef BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > Elem;
        Elem* slot = static_cast<Elem*>(data) + index;
        new (slot) Elem(aValue);
    }
    return index;
}
}   // namespace f4m_14023ef20

// @f4 0x14023ef90
namespace f4m_14023ef90 {
// A block pool that counts its slots at +0x38.  src: reasoned name (PointerBlockPool)
struct PointerBlockPool {
    char unknown000[0x38];
    uint32_t count;
};

void** FUN_14024b470(PointerBlockPool* pool);

// Stores the pointer in a fresh slot and returns the slot's index.
uint32_t FUN_14023ef90(PointerBlockPool* pool, void* const* value)
{
    void** slot = FUN_14024b470(pool);
    if (slot)
        *slot = *value;
    return pool->count - 1;
}
}   // namespace f4m_14023ef90

// @f4 0x14023efc0
namespace f4m_14023efc0 {
// A block pool that counts its slots at +0x38.  src: reasoned name (PointerBlockPool)
struct PointerBlockPool {
    char unknown000[0x38];
    uint32_t count;
};

void** FUN_14024b470(PointerBlockPool* pool);

// Stores the pointer in a fresh slot and returns the slot's index.
uint32_t FUN_14023efc0(PointerBlockPool* pool, void* const* value)
{
    void** slot = FUN_14024b470(pool);
    if (slot)
        *slot = *value;
    return pool->count - 1;
}
}   // namespace f4m_14023efc0

// @f4 0x14023eff0
namespace f4m_14023eff0 {
uint64_t FUN_14024b500();

uint32_t FUN_14023eff0(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = FUN_14024b500();
    if (!(callResult1 == 0)) {
        const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg2);
        *reinterpret_cast<uint32_t*>(callResult1) = value2;
        const uint32_t value4 = *reinterpret_cast<const uint32_t*>(arg2 + 0x4);
        *reinterpret_cast<uint32_t*>(callResult1 + 0x4) = value4;
        const uint32_t value6 = *reinterpret_cast<const uint32_t*>(arg2 + 0x8);
        *reinterpret_cast<uint32_t*>(callResult1 + 0x8) = value6;
        const uint32_t value8 = *reinterpret_cast<const uint32_t*>(arg1 + 0x38);
        return (value8 - 1);
    }
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg1 + 0x38);
    return (value2 - 1);
}
}   // namespace f4m_14023eff0
