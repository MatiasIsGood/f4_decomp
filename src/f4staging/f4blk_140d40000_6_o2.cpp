// src/f4staging/f4blk_140d40000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include <intrin.h>
#include <string.h>
#include "BSSpinLock.h"

// @f4 0x140d46030
namespace f4m_140d46030 {
struct BSTEventSinkInventoryInterface_FavoriteChangedEvent;  // BSTEventSink<InventoryInterface::FavoriteChangedEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<InventoryInterface::FavoriteChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkInventoryInterface_FavoriteChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140d46030();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkInventoryInterface_FavoriteChangedEventPtrArray::FUN_140d46030()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140d46030

// @f4 0x140d46070
namespace f4m_140d46070 {
struct BSTEventSinkMainStatus_StageEvent;  // BSTEventSink<MainStatus::StageEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<MainStatus::StageEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkMainStatus_StageEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140d46070();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkMainStatus_StageEventPtrArray::FUN_140d46070()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140d46070

// @f4 0x140d460b0
namespace f4m_140d460b0 {
struct BSTEventSinkTESDataHandlerPostBuildFileListEvent;  // BSTEventSink<TESDataHandlerPostBuildFileListEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<TESDataHandlerPostBuildFileListEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESDataHandlerPostBuildFileListEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140d460b0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkTESDataHandlerPostBuildFileListEventPtrArray::FUN_140d460b0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140d460b0

// @f4 0x140d460f0
namespace f4m_140d460f0 {
struct BSTEventSinkInputEnableLayerDestroyedEvent;  // BSTEventSink<InputEnableLayerDestroyedEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<InputEnableLayerDestroyedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkInputEnableLayerDestroyedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140d460f0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkInputEnableLayerDestroyedEventPtrArray::FUN_140d460f0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140d460f0

// @f4 0x140d46130
namespace f4m_140d46130 {
struct BSTEventSinkLooksMenuEvent;  // BSTEventSink<LooksMenuEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<LooksMenuEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkLooksMenuEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140d46130();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkLooksMenuEventPtrArray::FUN_140d46130()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140d46130

// @f4 0x140d46170
namespace f4m_140d46170 {
struct BSTEventSinkOtherEventEnabledEvent;  // BSTEventSink<OtherEventEnabledEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<OtherEventEnabledEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkOtherEventEnabledEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140d46170();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkOtherEventEnabledEventPtrArray::FUN_140d46170()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140d46170

// @f4 0x140d461b0
namespace f4m_140d461b0 {
struct BSTEventSinkUserEventEnabledEvent;  // BSTEventSink<UserEventEnabledEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<UserEventEnabledEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkUserEventEnabledEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140d461b0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkUserEventEnabledEventPtrArray::FUN_140d461b0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140d461b0

// @f4 0x140d461f0
namespace f4m_140d461f0 {
struct BSTTupleFloatBSPointerHandleActorBSUntypedPointerHandle215;  // BSTTuple<float,BSPointerHandle<Actor,BSUntypedPointerHandle<21,5>>>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTTuple<float,BSPointerHandle<Actor,BSUntypedPointerHandle<21,5>>>, BSTArrayHeapAllocator>
struct BSTTupleFloatBSPointerHandleActorBSUntypedPointerHandle215Array : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140d461f0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTTupleFloatBSPointerHandleActorBSUntypedPointerHandle215Array::FUN_140d461f0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140d461f0

// @f4 0x140d46230
namespace f4m_140d46230 {
struct BGSInventoryInterface_Agent;  // BGSInventoryInterface::Agent
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSInventoryInterface::Agent, BSTArrayHeapAllocator>
struct BGSInventoryInterface_AgentArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140d46230();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSInventoryInterface_AgentArray::FUN_140d46230()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140d46230

// @f4 0x140d46270
namespace f4m_140d46270 {
struct BGSImpactManagerDebugDatum;  // BGSImpactManagerDebugDatum
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSImpactManagerDebugDatum, BSTArrayHeapAllocator>
struct BGSImpactManagerDebugDatumArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140d46270();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSImpactManagerDebugDatumArray::FUN_140d46270()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140d46270

// @f4 0x140d463d0
namespace f4m_140d463d0 {
struct EntryName {
    void FUN_141b427e0();

    void* data;
};

struct Entry {
    uint64_t unk00;
    EntryName name;
    uint64_t unk10;
    uint64_t unk18;
};

void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

struct EntryArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140d463d0();
};

// Destroys the array.
void EntryArray::FUN_140d463d0() {
    if (data) {
        uint32_t count = size;
        if (count) {
            Entry* current = static_cast<Entry*>(data);
            size_t remaining = count;
            do {
                current->name.FUN_141b427e0();
                ++current;
            } while (--remaining);
        }
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140d463d0

// @f4 0x140d46440
namespace f4m_140d46440 {
struct Explosion_Manager_TransientRefData;  // Explosion::Manager::TransientRefData
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<Explosion::Manager::TransientRefData, BSTArrayHeapAllocator>
struct Explosion_Manager_TransientRefDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140d46440();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void Explosion_Manager_TransientRefDataArray::FUN_140d46440()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140d46440

// @f4 0x140d46480
namespace f4m_140d46480 {
struct BSPointerHandleExplosionBSUntypedPointerHandle215;  // BSPointerHandle<Explosion,BSUntypedPointerHandle<21,5>>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSPointerHandle<Explosion,BSUntypedPointerHandle<21,5>>, BSTArrayHeapAllocator>
struct BSPointerHandleExplosionBSUntypedPointerHandle215Array : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140d46480();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSPointerHandleExplosionBSUntypedPointerHandle215Array::FUN_140d46480()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140d46480

// @f4 0x140d464c0
namespace f4m_140d464c0 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void FUN_140d464c0();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_140d464c0()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_140d464c0

// @f4 0x140d464f0
namespace f4m_140d464f0 {
void FUN_140d4b600(void*, unsigned char);
void FUN_141b10fc0(unsigned char*);
void FUN_141b11250(void*);

void FUN_140d464f0(void* apArg1)
{
    FUN_140d4b600(apArg1, 1);
    FUN_141b10fc0(reinterpret_cast<unsigned char*>(apArg1) + 0x10);
    FUN_141b11250(apArg1);
}
}   // namespace f4m_140d464f0

// @f4 0x140d46520
namespace f4m_140d46520 {
struct BGSSceneFillerData;  // BGSSceneFillerData
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSSceneFillerData, BSTArrayHeapAllocator>
struct BGSSceneFillerDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140d46520();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSSceneFillerDataArray::FUN_140d46520()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140d46520

// @f4 0x140d46560
namespace f4m_140d46560 {
extern "C" {
void FUN_141b41e60(void* elem);
void FUN_141b11be0(void* arr);
void FUN_141b10fc0(void* member);
}

struct _140d46560_Elem {
    uint8_t bytes[8];
};

struct _SmallArr_140d46560 {
    uint32_t cap : 31;
    uint32_t local : 1;
    uint32_t pad04;
    union {
        void* buf;
        uint8_t inlineBuf[256];
    };
    uint32_t size;

    void* Data() { return local ? (void*)inlineBuf : buf; }
    void Clear_140d46560();
};

// Destroys inline or heap elements in a small-buffer array, frees backing storage, and tears down the trailing member.
// src: reasoned name
void _SmallArr_140d46560::Clear_140d46560() {
    if (Data()) {
        uint32_t n = size;
        _140d46560_Elem* p = (_140d46560_Elem*)Data();
        for (uint32_t i = 0; i < n; ++i) {
            FUN_141b41e60(&p[i]);
        }
        FUN_141b11be0(this);
        size = 0;
    }
    FUN_141b10fc0(&size);
}
}   // namespace f4m_140d46560

// @f4 0x140d465e0
namespace f4m_140d465e0 {
extern "C" void FUN_141b41e60(void* self);
extern "C" void FUN_141b11be0(void* self);
extern "C" void FUN_141b10fc0(void* self);

struct Cls_140d465e0 {
    uint32_t flags;
    uint32_t unk04;
    void* data;
    uint8_t unk10[0x38];
    uint32_t count;
};

extern "C" void FUN_140d465e0(Cls_140d465e0* self)
{
    uint32_t flag = self->flags >> 31;
    void* ptr;
    if (flag != 0) {
        ptr = &self->data;
    } else {
        ptr = self->data;
    }
    if (ptr != nullptr) {
        uint32_t count = self->count;
        void** items;
        if (flag != 0) {
            items = &self->data;
        } else {
            items = static_cast<void**>(self->data);
        }
        if (count != 0) {
            uint64_t n = count;
            do {
                FUN_141b41e60(items);
                ++items;
                --n;
            } while (n != 0);
        }
        FUN_141b11be0(self);
        self->count = 0;
    }
    FUN_141b10fc0(&self->count);
}
}   // namespace f4m_140d465e0

// @f4 0x140d46660
namespace f4m_140d46660 {
void FUN_141b41e60(uint64_t);
void FUN_141b111f0(uint64_t);
void FUN_141b10fc0(uint64_t);
void FUN_141b11250(uint64_t);

void FUN_140d46660(int64_t *argument1)

{
  int64_t value1;
  uint64_t value2;
  
  if (*argument1 != 0) {
    if (*(uint32_t *)(argument1 + 2) != 0) {
      value1 = *argument1 + 0x10;
      value2 = (uint64_t)*(uint32_t *)(argument1 + 2);
      do {
        FUN_141b41e60((uint64_t)(value1 + 8));
        FUN_141b41e60((uint64_t)(value1));
        FUN_141b41e60((uint64_t)(value1 + -8));
        value1 = value1 + 0x40;
        value2 = value2 - 1;
      } while (value2 != 0);
    }
    FUN_141b111f0((uint64_t)(argument1));
    *(uint32_t *)(argument1 + 2) = 0;
  }
  FUN_141b10fc0((uint64_t)(argument1 + 2));
  FUN_141b11250((uint64_t)(argument1));
  return;
}
}   // namespace f4m_140d46660

// @f4 0x140d466e0
namespace f4m_140d466e0 {
struct BSInputEnableManager_EnableLayer;  // BSInputEnableManager::EnableLayer
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSInputEnableManager::EnableLayer, BSTArrayHeapAllocator>
struct BSInputEnableManager_EnableLayerArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140d466e0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSInputEnableManager_EnableLayerArray::FUN_140d466e0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140d466e0

// @f4 0x140d467d0
namespace f4m_140d467d0 {
// One packed task (the queue element).
struct BSPackedTask
{
    uint8_t bytes[0x80];
};

// The message queue.
struct Self
{
    void** vtable;            // 0x00
    volatile long lock;       // 0x08
};

extern "C" void* DAT_142d3bc88[];
extern "C" void* DAT_142d3bc18[];

// Drains the queue through the derived process virtual.
extern "C" void FUN_140d467d0(Self* self)
{
    self->vtable = DAT_142d3bc88;

    BSPackedTask task;
    memset(&task, 0, sizeof(task));

    long zero = 0;
    bool more;
    do
    {
        bool acquired = _InterlockedCompareExchange((long*)(void*)&self->lock, 1, zero) == 0;
        if (!acquired)
            break;

        _mm_mfence();
        more = ((bool (*)(Self*, BSPackedTask*))self->vtable[6])(self, &task);
        _mm_mfence();
        _InterlockedCompareExchange((long*)(void*)&self->lock, zero, 1);
    }
    while (more);

    self->vtable = DAT_142d3bc18;
}
}   // namespace f4m_140d467d0

// @f4 0x140d46900
namespace f4m_140d46900 {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void FUN_140d46900(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        FUN_141b10fc0(&array.base);
        FUN_141b11250(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        FUN_141b10fc0(&array.base);
        FUN_141b11250(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        FUN_141b10fc0(&array.base);
        FUN_141b11250(&array.allocator);
    }
}
}   // namespace f4m_140d46900

// @f4 0x140d469a0
namespace f4m_140d469a0 {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void FUN_140d469a0(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        FUN_141b10fc0(&array.base);
        FUN_141b11250(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        FUN_141b10fc0(&array.base);
        FUN_141b11250(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        FUN_141b10fc0(&array.base);
        FUN_141b11250(&array.allocator);
    }
}
}   // namespace f4m_140d469a0

// @f4 0x140d46a40
namespace f4m_140d46a40 {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void FUN_140d46a40(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        FUN_141b10fc0(&array.base);
        FUN_141b11250(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        FUN_141b10fc0(&array.base);
        FUN_141b11250(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        FUN_141b10fc0(&array.base);
        FUN_141b11250(&array.allocator);
    }
}
}   // namespace f4m_140d46a40

// @f4 0x140d46ae0
namespace f4m_140d46ae0 {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void FUN_140d46ae0(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        FUN_141b10fc0(&array.base);
        FUN_141b11250(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        FUN_141b10fc0(&array.base);
        FUN_141b11250(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        FUN_141b10fc0(&array.base);
        FUN_141b11250(&array.allocator);
    }
}
}   // namespace f4m_140d46ae0

// @f4 0x140d46b80
namespace f4m_140d46b80 {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void FUN_140d46b80(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        FUN_141b10fc0(&array.base);
        FUN_141b11250(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        FUN_141b10fc0(&array.base);
        FUN_141b11250(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        FUN_141b10fc0(&array.base);
        FUN_141b11250(&array.allocator);
    }
}
}   // namespace f4m_140d46b80

// @f4 0x140d46c20
namespace f4m_140d46c20 {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void FUN_140d46c20(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        FUN_141b10fc0(&array.base);
        FUN_141b11250(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        FUN_141b10fc0(&array.base);
        FUN_141b11250(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        FUN_141b10fc0(&array.base);
        FUN_141b11250(&array.allocator);
    }
}
}   // namespace f4m_140d46c20

// @f4 0x140d46cc0
namespace f4m_140d46cc0 {
// Releases the three guarded arrays held by the owner, from last to first.
void FUN_141b10fc0(void* p);
void FUN_141b11250(void* p);

struct GuardedArray {
    BSTArrayHeapAllocator allocator; // 0x0
    BSSpinLock lock;                 // 0x10
};

struct Owner {
    uint64_t reserved;               // 0x0
    GuardedArray arrays[3];          // 0x8, 0x20, 0x38
};

void FUN_140d46cc0(Owner* self)
{
    GuardedArray* a2 = &self->arrays[2];
    if (a2->allocator.data) {
        a2->allocator.Deallocate();
        a2->lock.owningThread = 0;
    }
    FUN_141b10fc0(&a2->lock);
    FUN_141b11250(&a2->allocator);

    GuardedArray* a1 = &self->arrays[1];
    if (a1->allocator.data) {
        a1->allocator.Deallocate();
        a1->lock.owningThread = 0;
    }
    FUN_141b10fc0(&a1->lock);
    FUN_141b11250(&a1->allocator);

    GuardedArray* a0 = &self->arrays[0];
    if (a0->allocator.data) {
        a0->allocator.Deallocate();
        a0->lock.owningThread = 0;
    }
    FUN_141b10fc0(&a0->lock);
    FUN_141b11250(&a0->allocator);
}
}   // namespace f4m_140d46cc0

// @f4 0x140d46d60
namespace f4m_140d46d60 {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void FUN_140d46d60(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        FUN_141b10fc0(&array.base);
        FUN_141b11250(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        FUN_141b10fc0(&array.base);
        FUN_141b11250(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        FUN_141b10fc0(&array.base);
        FUN_141b11250(&array.allocator);
    }
}
}   // namespace f4m_140d46d60

// @f4 0x140d46e00
namespace f4m_140d46e00 {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void FUN_140d46e00(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        FUN_141b10fc0(&array.base);
        FUN_141b11250(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        FUN_141b10fc0(&array.base);
        FUN_141b11250(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        FUN_141b10fc0(&array.base);
        FUN_141b11250(&array.allocator);
    }
}
}   // namespace f4m_140d46e00

// @f4 0x140d46ee0
namespace f4m_140d46ee0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140d4b8e0(void*);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void FUN_140d46ee0(void* apArg1)
{
    FUN_140d4b8e0(apArg1);
    void* obj = *(void**)apArg1;
    if (obj != nullptr)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, obj, 0);
        *(void**)apArg1 = nullptr;
    }
}
}   // namespace f4m_140d46ee0

// @f4 0x140d46f50
namespace f4m_140d46f50 {
// One block of the arena: 32 slots, then the link to the next block.
struct ArenaPage
{
    void* slots[32];
    ArenaPage* next;
};

struct ObjectArena
{
    void* unknown00;
    ArenaPage* head;        // 08: oldest block
    ArenaPage** tailLink;   // 10
    ArenaPage* current;     // 18: block being filled
    ArenaPage* freePages;   // 20
    void** writePos;        // 28
    void** readPos;         // 30
    uint32_t count;         // 38
};

void FUN_141b138c0(ObjectArena* arena, ArenaPage* page);
void FUN_141b13890(ObjectArena* arena);

inline void ReleaseHead(ObjectArena* arena, ArenaPage* page, ArenaPage* next)
{
    if (page == arena->current) {
        arena->writePos = 0;
        arena->readPos = 0;
        arena->tailLink = &arena->head;
        arena->current = 0;
    } else {
        arena->readPos = next->slots;
    }
    FUN_141b138c0(arena, page);
    arena->head = next;
}

// Drops every queued slot, frees all blocks (used and spare), then finishes the clear.
void FUN_140d46f50(ObjectArena* arena)
{
    while (arena->count) {
        ArenaPage* page = arena->head;
        ++arena->readPos;
        if (arena->readPos >= page->slots + 32) {
            ArenaPage* next = page->next;
            ReleaseHead(arena, page, next);
        }
        --arena->count;
    }
    while (arena->head) {
        ArenaPage* next = arena->head->next;
        ReleaseHead(arena, arena->head, next);
    }
    arena->current = 0;
    arena->writePos = 0;
    arena->readPos = 0;
    arena->tailLink = &arena->head;
    while (arena->freePages) {
        ArenaPage* next = arena->freePages->next;
        FUN_141b138c0(arena, arena->freePages);
        arena->freePages = next;
    }
    FUN_141b13890(arena);
}
}   // namespace f4m_140d46f50
