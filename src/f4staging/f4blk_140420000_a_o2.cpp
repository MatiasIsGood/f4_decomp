// src/f4staging/f4blk_140420000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x14042a050
namespace f4m_14042a050 {
extern void FUN_140421760(void *entry, void *calculator);
// src: RTTI for CalcContainerWeight, reasoned reset and evaluation of one
// entry.
float CalculateContainerEntryWeight(void *calculator, void *entry) {
  void *object = *static_cast<void **>(entry);
  uint8_t *data = static_cast<uint8_t *>(calculator);
  *reinterpret_cast<float *>(data + 0x20) = 0.0f;
  *reinterpret_cast<void **>(data + 0x18) = object;
  FUN_140421760(entry, calculator);
  return *reinterpret_cast<float *>(data + 0x20);
}
}   // namespace f4m_14042a050

// @f4 0x14042a080
namespace f4m_14042a080 {
uint64_t FUN_142936c62(uint64_t, uint32_t, uint64_t, uint64_t, uint32_t);

extern unsigned char DAT_1436e2830[];
extern unsigned char DAT_1436cb140[];

bool FUN_14042a080(uint64_t arg1)
{
    const uint64_t callResult1 = FUN_142936c62(arg1, 0, reinterpret_cast<uintptr_t>(DAT_1436cb140), reinterpret_cast<uintptr_t>(DAT_1436e2830), 0);
    return callResult1 != 0;
}
}   // namespace f4m_14042a080

// @f4 0x14042a0b0
namespace f4m_14042a0b0 {
class TESObjectREFR;

int FUN_14042a0b0(const TESObjectREFR*)
{
    return 0;
}
}   // namespace f4m_14042a0b0

// @f4 0x14042a0c0
namespace f4m_14042a0c0 {
struct BSTEventSinkActorValueEvents_ActorValueChangedEvent;  // BSTEventSink<ActorValueEvents::ActorValueChangedEvent>

// BSTArray<BSTEventSink<ActorValueEvents::ActorValueChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkActorValueEvents_ActorValueChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkActorValueEvents_ActorValueChangedEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_14042a0c0

// @f4 0x14042a0f0
namespace f4m_14042a0f0 {
struct BSTEventSinkBSAnimationGraphEvent;  // BSTEventSink<BSAnimationGraphEvent>

// BSTArray<BSTEventSink<BSAnimationGraphEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSAnimationGraphEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSAnimationGraphEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_14042a0f0

// @f4 0x14042a120
namespace f4m_14042a120 {
struct BSTEventSinkInventoryInterface_CountChangedEvent;  // BSTEventSink<InventoryInterface::CountChangedEvent>

// BSTArray<BSTEventSink<InventoryInterface::CountChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkInventoryInterface_CountChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkInventoryInterface_CountChangedEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_14042a120

// @f4 0x14042a150
namespace f4m_14042a150 {
struct BSTEventSinkActivation_Event;  // BSTEventSink<Activation::Event>

// BSTArray<BSTEventSink<Activation::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkActivation_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkActivation_EventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_14042a150

// @f4 0x14042a180
namespace f4m_14042a180 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void FUN_141b114b0(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void FUN_14042a180(bool enable);
};

void NiCamera::FUN_14042a180(bool enable)
{
    if (unk08) {
        if (enable) {
            FUN_141b114b0(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_14042a180

// @f4 0x14042a1b0
namespace f4m_14042a1b0 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void FUN_141b114b0(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void FUN_14042a1b0(bool enable);
};

void NiCamera::FUN_14042a1b0(bool enable)
{
    if (unk08) {
        if (enable) {
            FUN_141b114b0(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_14042a1b0

// @f4 0x14042a1e0
namespace f4m_14042a1e0 {
// FUN_14042a1e0: empties a small array that has a block: frees the block when asked, and zeroes the count.
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_14042a1e0 {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  FUN_141b11be0();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
    uint64_t buffer28;  // 28
    uint64_t buffer30;  // 30
    uint64_t buffer38;  // 38
    uint64_t buffer40;  // 40
    uint64_t buffer48;  // 48
    uint64_t buffer50;  // 50
    uint64_t buffer58;  // 58
    uint64_t buffer60;  // 60
    uint64_t buffer68;  // 68
    uint64_t buffer70;  // 70
    uint64_t buffer78;  // 78
    uint64_t buffer80;  // 80
    uint64_t buffer88;  // 88
    uint64_t buffer90;  // 90
    uint64_t buffer98;  // 98
    uint64_t bufferA0;  // A0
    uint64_t bufferA8;  // A8
    uint64_t bufferB0;  // B0
    uint64_t bufferB8;  // B8
    uint64_t bufferC0;  // C0
    uint64_t bufferC8;  // C8
    uint64_t bufferD0;  // D0
    uint64_t bufferD8;  // D8
    uint64_t bufferE0;  // E0
    uint64_t bufferE8;  // E8
    uint64_t bufferF0;  // F0
    uint64_t bufferF8;  // F8
    uint64_t buffer100;  // 100
    uint64_t buffer108;  // 108
    uint64_t buffer110;  // 110
    uint64_t buffer118;  // 118
    uint64_t buffer120;  // 120
    uint64_t buffer128;  // 128
    uint64_t buffer130;  // 130
    uint64_t buffer138;  // 138
    uint64_t buffer140;  // 140
    uint64_t buffer148;  // 148
    uint64_t buffer150;  // 150
    uint64_t buffer158;  // 158
    uint64_t buffer160;  // 160
    uint64_t buffer168;  // 168
    uint64_t buffer170;  // 170
    uint64_t buffer178;  // 178
    uint64_t buffer180;  // 180
    uint64_t buffer188;  // 188
    uint64_t buffer190;  // 190
    uint64_t buffer198;  // 198
    uint64_t buffer1A0;  // 1A0
    uint64_t buffer1A8;  // 1A8
    uint64_t buffer1B0;  // 1B0
    uint64_t buffer1B8;  // 1B8
    uint64_t buffer1C0;  // 1C0
    uint64_t buffer1C8;  // 1C8
    uint64_t buffer1D0;  // 1D0
    uint64_t buffer1D8;  // 1D8
    uint64_t buffer1E0;  // 1E0
    uint64_t buffer1E8;  // 1E8
    uint64_t buffer1F0;  // 1F0
    uint64_t buffer1F8;  // 1F8
    uint64_t buffer200;  // 200
};

struct SmallArray_14042a1e0 {
    void FUN_14042a1e0(bool a_freeMemory);

    SmallArrayAllocator_14042a1e0 allocator;  // 00
    BSTArrayBase              base;       // 208
};

void SmallArray_14042a1e0::FUN_14042a1e0(bool a_freeMemory)
{
    if (allocator.Data()) {
        if (a_freeMemory) {
            allocator.FUN_141b11be0();
        }
        base.size = 0;
    }
}
}   // namespace f4m_14042a1e0

// @f4 0x14042a220
namespace f4m_14042a220 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void FUN_141b114b0(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void FUN_14042a220(bool enable);
};

void NiCamera::FUN_14042a220(bool enable)
{
    if (unk08) {
        if (enable) {
            FUN_141b114b0(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_14042a220

// @f4 0x14042a250
namespace f4m_14042a250 {
struct BSTTupleTESBoundObjectTESObjectREFR_HandleOutfitItemsFunctor_SecondData;  // BSTTuple<TESBoundObject*,TESObjectREFR::HandleOutfitItemsFunctor::SecondData>

// BSTArray<BSTTuple<TESBoundObject*,TESObjectREFR::HandleOutfitItemsFunctor::SecondData>, BSTArrayHeapAllocator>
struct BSTTupleTESBoundObjectTESObjectREFR_HandleOutfitItemsFunctor_SecondDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTTupleTESBoundObjectTESObjectREFR_HandleOutfitItemsFunctor_SecondDataArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_14042a250

// @f4 0x14042a280
namespace f4m_14042a280 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void FUN_141b114b0(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void FUN_14042a280(bool enable);
};

void NiCamera::FUN_14042a280(bool enable)
{
    if (unk08) {
        if (enable) {
            FUN_141b114b0(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_14042a280

// @f4 0x14042a2b0
namespace f4m_14042a2b0 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void FUN_141b114b0(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void FUN_14042a2b0(bool enable);
};

void NiCamera::FUN_14042a2b0(bool enable)
{
    if (unk08) {
        if (enable) {
            FUN_141b114b0(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_14042a2b0

// @f4 0x14042a2e0
namespace f4m_14042a2e0 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void FUN_141b114b0(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void FUN_14042a2e0(bool enable);
};

void NiCamera::FUN_14042a2e0(bool enable)
{
    if (unk08) {
        if (enable) {
            FUN_141b114b0(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_14042a2e0

// @f4 0x14042a310
namespace f4m_14042a310 {
class MemoryManager
{
public:
    void Deallocate(void* memory, bool aligned);
};

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);

struct SharedData;
void FUN_1401bdc10(SharedData* data);

struct SharedData
{
    long refCount;

    ~SharedData() { FUN_1401bdc10(this); }

    static void operator delete(void* memory)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        DAT_1438cc980.Deallocate(memory, false);
    }
};

class BSScrapArrayAllocator
{
public:
    void* heap;
    void* data;
    uint32_t capacity;
};

struct SharedDataArray : BSScrapArrayAllocator, BSTArrayBase
{
    void FUN_141b114b0();
    void FUN_14042a310(bool freeMemory);
};

// Releases every element, optionally frees the block, and empties the array.
void SharedDataArray::FUN_14042a310(bool freeMemory)
{
    SharedData** items = static_cast<SharedData**>(data);
    if (items)
    {
        uint32_t count = size;
        for (uint32_t i = 0; i < count; ++i)
        {
            SharedData* item = items[i];
            if (item && _InterlockedDecrement(&item->refCount) == 0)
                delete item;
        }
        if (freeMemory)
            FUN_141b114b0();
        size = 0;
    }
}
}   // namespace f4m_14042a310

// @f4 0x14042a3c0
namespace f4m_14042a3c0 {
extern "C" void FUN_141b138c0(void* arena, void* page);

// BSTObjectArena<T>::Clear  // src: modding community
class BSTObjectArena {
public:
    struct Elem {
        uint8_t data[56];
    };

    struct Page {
        Elem items[32];
        Page* next;
    };

    void* vftable;
    Page* head;
    Page** tailNext;
    Page* tail;
    Page* freeList;
    Elem* cur;
    Elem* end;
    uint32_t count;

    void FUN_14042a3c0(bool freePages);
};

void BSTObjectArena::FUN_14042a3c0(bool freePages) {
    while (count != 0) {
        ++end;
        Page* h = head;
        if (end >= h->items + 32) {
            Page* nextPage = h->next;
            if (h == tail) {
                cur = nullptr;
                end = nullptr;
                tailNext = &head;
                tail = nullptr;
            } else {
                end = nextPage->items;
            }
            if (freePages) {
                FUN_141b138c0(this, h);
            } else {
                h->next = freeList;
                freeList = head;
            }
            head = nextPage;
        }
        --count;
    }

    while (head != nullptr) {
        Page* nextPage = head->next;
        if (head == tail) {
            cur = nullptr;
            end = nullptr;
            tailNext = &head;
            tail = nullptr;
        } else {
            end = nextPage->items;
        }
        if (freePages) {
            FUN_141b138c0(this, head);
        } else {
            head->next = freeList;
            freeList = head;
        }
        head = nextPage;
    }

    tail = nullptr;
    cur = nullptr;
    end = nullptr;
    tailNext = &head;

    if (freePages) {
        while (freeList != nullptr) {
            Page* nextFree = freeList->next;
            FUN_141b138c0(this, freeList);
            freeList = nextFree;
        }
    }
}
}   // namespace f4m_14042a3c0

// @f4 0x14042a510
namespace f4m_14042a510 {
struct PagePool;
struct QueueRecord
{
    void* recipient;
    void* callback;
    void* context;
    const void* data;
    size_t dataSize;
    uint64_t sequence;
    uint64_t flags;
};

struct QueuePage
{
    QueueRecord records[32];
    QueuePage* next;
};

struct PagedQueue
{
    PagePool* pool;
    QueuePage* firstPage;
    QueuePage** appendLink;
    QueuePage* lastPage;
    QueuePage* freePages;
    QueueRecord* writeCursor;
    QueueRecord* readCursor;
    uint32_t count;
};

void FUN_141b138c0(PagedQueue* queue, QueuePage* page);

void FUN_14042a510(PagedQueue* queue, bool releasePage)
{
    ++queue->readCursor;
    QueuePage*& head = queue->firstPage;
    QueuePage* page = head;
    if (queue->readCursor >= page->records + 32)
    {
        QueuePage* next = page->next;
        if (page == queue->lastPage)
        {
            queue->appendLink = &head;
            queue->writeCursor = 0;
            queue->readCursor = 0;
            queue->lastPage = 0;
        }
        else
        {
            queue->readCursor = next->records;
        }

        if (releasePage)
            FUN_141b138c0(queue, page);
        else
        {
            page->next = queue->freePages;
            queue->freePages = head;
        }
        head = next;
    }
    --queue->count;
}
}   // namespace f4m_14042a510

// @f4 0x14042a5a0
namespace f4m_14042a5a0 {
class TESObjectREFR;
template <unsigned int FreeListBits, unsigned int AgeShift> class BSUntypedPointerHandle;
template <class Object, class Handle> class BSPointerHandle;
template <class Key, class Value> class NiTMapItem;
template <class Item> class DFALL;
template <class Allocator, class Key, class Value> class NiTMapBase;

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RefrHandle;
typedef NiTMapItem<RefrHandle, RefrHandle> RefrHandleMapItem;
typedef NiTMapBase<DFALL<RefrHandleMapItem>, RefrHandle, RefrHandle> RefrHandleMapBase;

// src: RTTI and CommonLibF4, NiTMapBase::clear_value, slot 4.
extern "C" void FUN_14042a5a0(RefrHandleMapBase*, RefrHandleMapItem*)
{
}
}   // namespace f4m_14042a5a0

// @f4 0x14042a600
namespace f4m_14042a600 {
class TESObjectREFR;

// src: RTTI and CommonLibF4, TESObjectREFR::CollectPickNodes, slot 0xA0.
extern "C" void FUN_14042a600(TESObjectREFR*)
{
}
}   // namespace f4m_14042a600

// @f4 0x14042a610
namespace f4m_14042a610 {
// Does nothing (an empty override or callback).
void FUN_14042a610()
{
}
}   // namespace f4m_14042a610

// @f4 0x14042a620
namespace f4m_14042a620 {
struct FUN_14042a620_Target
{
    uint16_t unk00;
    uint8_t unk02;
    uint8_t unk03;
    uint64_t unk08;
};

extern "C" void FUN_14042a620(FUN_14042a620_Target* self, uint64_t val_rdx, uint16_t* val_r8, uint8_t* val_r9)
{
    if (self != nullptr)
    {
        uint16_t r8_val = *val_r8;
        self->unk00 = r8_val;
        uint8_t r9_val = *val_r9;
        self->unk08 = val_rdx;
        self->unk02 = r9_val;
    }
}
}   // namespace f4m_14042a620

// @f4 0x14042a640
namespace f4m_14042a640 {
struct RefCounted_14042a640 {
    long refCount;
};

struct Entry_14042a640 {
    uint32_t type;
    RefCounted_14042a640* object;
    void* data;
};

void FUN_14042a640(Entry_14042a640* entry, void* data, const uint32_t* type, RefCounted_14042a640** object) {
    if (!entry)
        return;

    entry->type = *type;
    entry->object = *object;

    if (*object)
        _InterlockedIncrement(&(*object)->refCount);

    entry->data = data;
}
}   // namespace f4m_14042a640

// @f4 0x14042a670
namespace f4m_14042a670 {
// Factor that turns an incoming scale into the game's scaled units, and the
// fractional part at or above which the scaled value is rounded up.
extern float DAT_142c4b7a8;
extern float DAT_142c4b1a0;

// Holder for the converted scale. The scale is a 16-bit value, so the rounding
// addition is carried out in 16 bits and wraps there.
struct ScaleField
{
    unsigned short uValue : 16;
};

class TESObjectREFR
{
public:
    unsigned short ConvertScale(float afScale) const;
};

// src: PC_PDB_2019 0x14042a670
unsigned short TESObjectREFR::ConvertScale(float afScale) const
{
    afScale *= DAT_142c4b7a8;

    int iScaled = (int)afScale;
    int iRound = afScale - (float)iScaled >= DAT_142c4b1a0 ? 1 : 0;

    ScaleField scaled;
    scaled.uValue = (unsigned short)(iRound + (unsigned short)iScaled);

    return scaled.uValue;
}
}   // namespace f4m_14042a670

// @f4 0x14042a6a0
namespace f4m_14042a6a0 {
void FUN_14042a6a0(void* self, uint64_t auiDestOffset, const char* apSrcStart, uint64_t auiElemCount)
{
    uint64_t count = auiElemCount;
    uint64_t available = *(uint16_t*)((uint8_t*)self + 0x10a) - auiDestOffset;
    if (available < count)
        count = available;
    char* pString = *(char**)((uint8_t*)self + 0x100);
    char* dest = pString + auiDestOffset;
    if (apSrcStart + auiElemCount > dest && pString + count > apSrcStart)
        memmove_s(dest, count, apSrcStart, auiElemCount);
    else
        memcpy_s(dest, count, apSrcStart, auiElemCount);
}
}   // namespace f4m_14042a6a0

// @f4 0x14042a6f0
namespace f4m_14042a6f0 {
struct MemoryManager;
struct ObjectReference;
struct ReferenceHandle {
    uint32_t value;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager*, int32_t*);
void* FUN_141b0efd0(MemoryManager*, size_t, size_t, bool);
ObjectReference* FUN_1403eb590(void*);
void FUN_14000a8a0(ReferenceHandle*, ObjectReference*);

struct ObjectReferenceFactory {
    ObjectReference* FUN_14042a6f0();
};

ObjectReference* ObjectReferenceFactory::FUN_14042a6f0()
{
    const size_t referenceSize = 0x110;
    const size_t referenceAlignment = 16;
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* storage = FUN_141b0efd0(&DAT_1438cc980, referenceSize, referenceAlignment, true);
    ObjectReference* reference = storage ? FUN_1403eb590(storage) : 0;
    ReferenceHandle handle;
    FUN_14000a8a0(&handle, reference);
    return reference;
}
}   // namespace f4m_14042a6f0

// @f4 0x14042a760
namespace f4m_14042a760 {
struct Cls_14042a760 {
    uint8_t unk00[0x60];
    void** items;
    uint8_t unk68[0x4];
    uint32_t count;
};

extern "C" void FUN_14042a760(Cls_14042a760* self, float value)
{
    uint32_t i = 0;
    if (self->count > 0) {
        do {
            void* obj = self->items[i];
            void** vtable = *reinterpret_cast<void***>(obj);
            typedef void (*Fn)(void*, float, uint32_t);
            Fn fn = reinterpret_cast<Fn>(vtable[0x140 / 8]);
            fn(obj, value, 0);
            ++i;
        } while (i < self->count);
    }
}
}   // namespace f4m_14042a760

// @f4 0x14042a7b0
namespace f4m_14042a7b0 {
class PinnedArrayAllocator;
void FUN_141b11be0(PinnedArrayAllocator* allocator);

class PinnedArrayAllocatorFunctor
{
public:
    void FUN_14042a7b0();

private:
    const void* vtable;
    PinnedArrayAllocator* allocator;
};

void PinnedArrayAllocatorFunctor::FUN_14042a7b0()
{
    FUN_141b11be0(allocator);
}
}   // namespace f4m_14042a7b0

// @f4 0x14042a7c0
namespace f4m_14042a7c0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_14042a7c0(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_14042a7c0

// @f4 0x14042a800
namespace f4m_14042a800 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_14042a800(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_14042a800

// @f4 0x14042a850
namespace f4m_14042a850 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_14042a850(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_14042a850

// @f4 0x14042a8a0
namespace f4m_14042a8a0 {
extern "C" void FUN_141b0f450(void* self, void* lock);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, uint8_t flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

extern "C" void FUN_14042a8a0(void* self, void* ptr)
{
    *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(ptr) + 0xC) = 0;
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(&DAT_1438cc980, ptr, 0);
}
}   // namespace f4m_14042a8a0

// @f4 0x14042a920
namespace f4m_14042a920 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

struct SharedStorage
{
    long references;
};

struct SharedView
{
    void* vtable;
    SharedStorage* storage;
    void* data;

    void FUN_14042a920();
};

void SharedView::FUN_14042a920()
{
    SharedStorage* previous = storage;
    data = 0;
    if (previous && _InterlockedDecrement(&previous->references) == 0)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, previous, false);
    }
}
}   // namespace f4m_14042a920

// @f4 0x14042a9b0
namespace f4m_14042a9b0 {
void FUN_14042a9b0()
{
}
}   // namespace f4m_14042a9b0

// @f4 0x14042a9c0
namespace f4m_14042a9c0 {
// Does nothing (an empty override or callback).
void FUN_14042a9c0()
{
}
}   // namespace f4m_14042a9c0

// @f4 0x14042a9d0
namespace f4m_14042a9d0 {
// Does nothing (an empty override or callback).
void FUN_14042a9d0()
{
}
}   // namespace f4m_14042a9d0

// @f4 0x14042a9e0
namespace f4m_14042a9e0 {
// Does nothing (an empty override or callback).
void FUN_14042a9e0()
{
}
}   // namespace f4m_14042a9e0

// @f4 0x14042a9f0
namespace f4m_14042a9f0 {
// Does nothing (an empty override or callback).
void FUN_14042a9f0()
{
}
}   // namespace f4m_14042a9f0

// @f4 0x14042aa00
namespace f4m_14042aa00 {
// Does nothing (an empty override or callback).
void FUN_14042aa00()
{
}
}   // namespace f4m_14042aa00

// @f4 0x14042aa10
namespace f4m_14042aa10 {
// Does nothing (an empty override or callback).
void FUN_14042aa10()
{
}
}   // namespace f4m_14042aa10

// @f4 0x14042aa20
namespace f4m_14042aa20 {
// Does nothing (an empty override or callback).
void FUN_14042aa20()
{
}
}   // namespace f4m_14042aa20

// @f4 0x14042aa30
namespace f4m_14042aa30 {
// Does nothing (an empty override or callback).
void FUN_14042aa30()
{
}
}   // namespace f4m_14042aa30

// @f4 0x14042aa40
namespace f4m_14042aa40 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager*, int*);
void FUN_141b0f2e0(MemoryManager*, void*, bool);

class BipedAnim {
public:
    long refCount;
    void FUN_1401bdc10() throw();
    ~BipedAnim() { FUN_1401bdc10(); }
    static void operator delete(void* storage) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, storage, false);
    }
};

class ScrapHeap;
class BSScrapArrayAllocator {
protected:
    ScrapHeap* allocator;
    void* data;
    unsigned capacity;
};

struct BSTSmartPointerIntrusiveRefCount;
template<class T, class Policy> class BSTSmartPointer {
    T* pPtr;
public:
    ~BSTSmartPointer() {
        T* entry = pPtr;
        if (entry && _InterlockedDecrement(&entry->refCount) == 0)
            delete entry;
    }
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
};

typedef BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount> BipedPtr;

template<>
// src: PC_PDB_2019 0x14042aa40
void BSTArray<BipedPtr, BSScrapArrayAllocator>::DestructItems(unsigned aiStartIndex, unsigned aiCount)
{
    BipedPtr* next = static_cast<BipedPtr*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        next->~BipedPtr();
}
}   // namespace f4m_14042aa40

// @f4 0x14042aac0
namespace f4m_14042aac0 {
// Does nothing (an empty override or callback).
void FUN_14042aac0()
{
}
}   // namespace f4m_14042aac0

// @f4 0x14042aad0
namespace f4m_14042aad0 {
struct TargetObject {
    uint32_t unk_field_1;
    uint32_t field_0x04;
    uint64_t unk_field_2;
    void* field_0x10;
    uint64_t unk_field_3;
    void* field_0x20;
};

extern "C" void* FUN_14042aad0(TargetObject* this_ptr, void** out_ptr_pair) {
    void* base_ptr = this_ptr->field_0x20;

    if (base_ptr != nullptr) {
        uint32_t index = this_ptr->field_0x04;
        
        
        void* calculated_ptr = (void*)((uint8_t*)base_ptr + (uintptr_t)index * 24);
        
        out_ptr_pair[0] = calculated_ptr;
        out_ptr_pair[1] = calculated_ptr;
        return out_ptr_pair;
    }

    out_ptr_pair[0] = nullptr;
    out_ptr_pair[1] = nullptr;
    return out_ptr_pair;
}
}   // namespace f4m_14042aad0

// @f4 0x14042ab00
namespace f4m_14042ab00 {
extern uint64_t FUN_1401a6b10(uint64_t, uint64_t);
extern uint64_t FUN_1401a7c00(uint64_t, uint64_t);
extern void FUN_1402f7c20(uint64_t, uint64_t);
extern uint64_t FUN_14042ac00(uint64_t, uint64_t, uint64_t);

uint64_t FUN_14042ab00(int64_t argument1,uint64_t argument2,uint64_t argument3)
{
  char value1;
  uint64_t value2;

  if (*(char *)(argument1 + 0x2c) != '\0') {
    value1 = (char)(FUN_1401a7c00((uint64_t)(argument2), (uint64_t)(3)));
    if (value1 != '\0') {
      value1 = (char)(FUN_1401a6b10((uint64_t)(argument2), (uint64_t)(*(uint32_t *)(argument1 + 0x28))));
      if (value1 != '\0') {
        FUN_1402f7c20((uint64_t)(argument1 + 0x10), (uint64_t)(argument3));
        return 0;
      }
    }
  }
  value2 = FUN_14042ac00((uint64_t)(argument1), (uint64_t)(argument2), (uint64_t)(argument3));
  return value2;
}
}   // namespace f4m_14042ab00

// @f4 0x14042ab80
namespace f4m_14042ab80 {
extern uint64_t FUN_1401a6b10(uint64_t, uint64_t);
extern uint64_t FUN_1401a7c00(uint64_t, uint64_t);
extern void FUN_1402f7c20(uint64_t, uint64_t);
extern uint64_t FUN_14042ac00(uint64_t, uint64_t, uint64_t);

uint64_t FUN_14042ab80(int64_t argument1,uint64_t argument2,uint64_t argument3)
{
  char value1;
  uint64_t value2;

  if (*(int *)(argument1 + 0x30) != -1) {
    value1 = (char)(FUN_1401a7c00((uint64_t)(argument2), (uint64_t)(3)));
    if (value1 != '\0') {
      value1 = (char)(FUN_1401a6b10((uint64_t)(argument2), (uint64_t)(*(uint32_t *)(argument1 + 0x30))));
      if (value1 != '\0') {
        FUN_1402f7c20((uint64_t)(argument1 + 0x10), (uint64_t)(argument3));
        return 0;
      }
    }
  }
  value2 = FUN_14042ac00((uint64_t)(argument1), (uint64_t)(argument2), (uint64_t)(argument3));
  return value2;
}
}   // namespace f4m_14042ab80

// @f4 0x14042ac00
namespace f4m_14042ac00 {
class RangeTarget {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void Unk1F();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk2A();
    virtual void Unk2B();
    virtual void Unk2C();
    virtual void Unk2D();
    virtual void Unk2E();
    virtual void Unk2F();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Unk3A();
    virtual void Unk3B();
    virtual void Unk3C();
    virtual void Unk3D();
    virtual void Unk3E();
    virtual void Unk3F();
    virtual void Unk40();
    virtual void Unk41();
    virtual void Unk42();
    virtual void Unk43();
    virtual void Unk44();
    virtual void Unk45();
    virtual void Unk46();
    virtual void Unk47();
    virtual void Unk48();
    virtual float GetDistance(void* other, void* origin);
};

struct RangeCandidate {
    RangeTarget* target;
    void* other;
};

struct CandidateHandle {
    uint64_t unk00;
    uint64_t unk08;
};

void FUN_1402f7c20(CandidateHandle* handle, const RangeCandidate* candidate);
uint32_t FUN_1401a61d0(void* source);

// Keeps the farthest candidate that passes the filter.
class FarthestFinder {
public:
    virtual void Unk00();
    virtual bool Accept(const RangeCandidate* candidate);

    uint32_t FUN_14042ac00(void* source, const RangeCandidate* candidate);

    void* origin;
    CandidateHandle best;
    uint32_t bestId;
    float bestDistance;
};

uint32_t FarthestFinder::FUN_14042ac00(void* source, const RangeCandidate* candidate) {
    if (Accept(candidate)) {
        float distance = candidate->target->GetDistance(candidate->other, origin);
        if (distance > bestDistance) {
            FUN_1402f7c20(&best, candidate);
            bestDistance = distance;
            bestId = FUN_1401a61d0(source);
        }
    }
    return 1;
}
}   // namespace f4m_14042ac00

// @f4 0x14042acf0
namespace f4m_14042acf0 {
struct Entry_14042acf0
{
    uint16_t key;                     // 0x00
    char pad02[6];
    Entry_14042acf0* next;            // 0x08: null when the slot is empty
};

struct Owner_14042acf0
{
    char pad00[0xc];
    uint32_t capacity;                // 0x0c: power of two
    char pad10[8];
    Entry_14042acf0* sentinel;        // 0x18
    char pad20[8];
    Entry_14042acf0* entries;         // 0x28

    uint16_t FUN_14042acf0();
};

void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);

static inline Entry_14042acf0* Find_14042acf0(Owner_14042acf0* table, Entry_14042acf0* entries, uint32_t hash, uint16_t key)
{
    Entry_14042acf0* result = 0;
    if (entries)
    {
        Entry_14042acf0* entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return result;
}

uint16_t Owner_14042acf0::FUN_14042acf0()
{
    uint16_t result = 0;
    uint16_t id = result;
    do
    {
        if (id >= 0xffff)
            break;
        ++id;
        uint32_t hash;
        FUN_141b107a0(&hash, id, 0);
        if (!Find_14042acf0(this, entries, hash, id))
            result = id;
    } while (result == 0);
    return result;
}
}   // namespace f4m_14042acf0

// @f4 0x14042ad90
namespace f4m_14042ad90 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void vf88();
    virtual void vf89();
    virtual void vf90();
    virtual void vf91();
    virtual void vf92();
    virtual void vf93();
    virtual void vf94();
    virtual void vf95();
    virtual void vf96();
    virtual void vf97();
    virtual void vf98();
    virtual void vf99();
    virtual void vf100();
    virtual void vf101();
    virtual void vf102();
    virtual void vf103();
    virtual void vf104();
    virtual void vf105();
    virtual void vf106();
    virtual void vf107();
    virtual void vf108();
    virtual void vf109();
    virtual void vf110();
    virtual void vf111();
    virtual void vf112();
    virtual void vf113();
    virtual void vf114();
    virtual void vf115();
    virtual void vf116();
    virtual void vf117();
    virtual void vf118();
    virtual void vf119();
    virtual void vf120();
    virtual void vf121();
    virtual void vf122();
    virtual void vf123();
    virtual void vf124();
    virtual void vf125();
    virtual void vf126();
    virtual void vf127();
    virtual void vf128();
    virtual void vf129();
    virtual void vf130();
    virtual void vf131();
    virtual void vf132();
    virtual void vf133();
    virtual void vf134();
    virtual void vf135();
    virtual void vf136();
    virtual void vf137();
    virtual void vf138();
    virtual void vf139();
    virtual void vf140();
};


void FUN_14042ad90(Object* apArg1)
{
    apArg1->vf140();
}
}   // namespace f4m_14042ad90

// @f4 0x14042ada0
namespace f4m_14042ada0 {
class ActorValueOwner;
class ActorValueInfo;

// src: RTTI and CommonLibF4, ActorValueOwner::GetActorValue, slot 1.
extern "C" float FUN_14042ada0(const ActorValueOwner*, const ActorValueInfo&)
{
    return 0.0f;
}
}   // namespace f4m_14042ada0

// @f4 0x14042adb0
namespace f4m_14042adb0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_14042af40(void*);

void FUN_14042adb0(Object* apArg1)
{
    FUN_14042af40(&apArg1->m8);
}
}   // namespace f4m_14042adb0

// @f4 0x14042adc0
namespace f4m_14042adc0 {
struct FUN_14042adc0_Entry {
    uint64_t key;
    uint64_t value;
    FUN_14042adc0_Entry* next;
};

struct FUN_14042adc0_Table {
    uint8_t base[0xc];
    uint32_t capacity;
    uint8_t reserved[8];
    FUN_14042adc0_Entry* sentinel;
    uint8_t pad[8];
    FUN_14042adc0_Entry* entries;
};

// Looks up the key (hashed by its pointer bits) and copies the found value to the output; false when absent.
bool FUN_14042adc0(FUN_14042adc0_Table* table, const uint64_t* key, uint64_t* value)
{
    FUN_14042adc0_Entry* result = 0;
    if (table->entries) {
        uint64_t search = *key;
        FUN_14042adc0_Entry* entry = &table->entries[(uint32_t)(search >> 3) & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == search) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    bool found = result != 0;
    if (found) {
        *value = result->value;
    }
    return found;
}
}   // namespace f4m_14042adc0

// @f4 0x14042ae20
namespace f4m_14042ae20 {
// A hash node.  src: reasoned name
struct Node {
    uint16_t m_uField0;    // +0x00
    uint8_t m_pad002[6];
    Node* m_pField8;       // +0x08
};

// The hash table.  src: reasoned name
struct Self {
    uint32_t m_uField0;    // +0x00
    uint32_t m_uField4;    // +0x04
    uint8_t m_pad008[8];
    Node* m_pField10;      // +0x10
};

// Looks the key up in the bucket chain.  src: reasoned name
Node* FUN_14042ae20(Self* self, Node* buckets, uint32_t hash, uint16_t* key)
{
    Node* found = 0;

    if (buckets)
    {
        Node* node = (Node*)((char*)buckets + (uint64_t)((self->m_uField4 - 1) & hash) * 0x10);
        if (node)
        {
            if (node->m_pField8)
            {
                uint16_t k = *key;

                do
                {
                    if (node->m_uField0 == k)
                    {
                        found = node;
                        break;
                    }

                    node = node->m_pField8;
                } while (node && node != self->m_pField10);
            }
        }
    }

    return found;
}
}   // namespace f4m_14042ae20

// @f4 0x14042ae70
namespace f4m_14042ae70 {
struct TableEntry {
    uint64_t key;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* FUN_14042ae70(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::FUN_14042ae70(TableEntry* table, uint32_t hash, const uint64_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace f4m_14042ae70

// @f4 0x14042aed0
namespace f4m_14042aed0 {
struct TableEntry {
    uint32_t key;
    uint32_t pad04;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* FUN_14042aed0(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::FUN_14042aed0(TableEntry* table, uint32_t hash, const uint32_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint32_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace f4m_14042aed0

// @f4 0x14042af40
namespace f4m_14042af40 {
// CRC32-style hash used by the engine's keyed lookups.  src: modding community
void FUN_141b107a0(uint32_t* out, uint32_t value, uint32_t seed);

struct LookupKey {
    uint16_t id;
};

struct MapNode {
    uint16_t key;    // +0
    uint8_t  value;  // +2
    uint8_t  pad[5]; // +3
    MapNode* next;   // +8
};

struct KeyedMap {
    uint8_t  pad0[4];    // +0
    uint32_t count;      // +4
    uint8_t  pad8[8];    // +8
    MapNode* end;        // +0x10
    uint8_t  pad18[8];   // +0x18
    MapNode* buckets;    // +0x20
};

// Looks up key->id in the hash table and, on a hit, copies the node's byte.
bool FUN_14042af40(KeyedMap* self, const LookupKey* key, uint8_t* out)
{
    uint32_t hash;
    FUN_141b107a0(&hash, key->id, 0);

    MapNode* found = nullptr;
    MapNode* buckets = self->buckets;
    if (buckets) {
        uint32_t index = hash & (self->count - 1);
        MapNode* node = buckets + index;
        if (node && node->next) {
            do {
                if (node->key == key->id) {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node && node != self->end);
        }
    }

    bool hit = (found != nullptr);
    if (hit) {
        *out = found->value;
    }
    return hit;
}
}   // namespace f4m_14042af40
