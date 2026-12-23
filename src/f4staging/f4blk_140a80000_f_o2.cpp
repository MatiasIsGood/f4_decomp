// src/f4staging/f4blk_140a80000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include <stdint.h>

// @f4 0x140a8f060
namespace f4m_140a8f060 {
void FUN_1400244d0(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void FUN_140a8f060(EventSinkLists* source, void* sink)
{
    if (!sink)
        return;
    FUN_1400244d0(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    uint32_t index = source->pendingUnregisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingUnregisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace f4m_140a8f060

// @f4 0x140a8f210
namespace f4m_140a8f210 {
void FUN_140a8f210(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_140a8f210

// @f4 0x140a8f270
namespace f4m_140a8f270 {
void FUN_140a8f270(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_140a8f270

// @f4 0x140a8f2d0
namespace f4m_140a8f2d0 {
void FUN_140a8f2d0(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_140a8f2d0

// @f4 0x140a8f330
namespace f4m_140a8f330 {
void FUN_140a8f330(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_140a8f330

// @f4 0x140a8f390
namespace f4m_140a8f390 {
// src: reasoned name. An optional value with its flag at +0xb8.
struct OptionalAssignedFb8 {
    char value[0xb8];  // 00
    bool present;       // b8
};

void FUN_140a8fa60(OptionalAssignedFb8* optional, const void* value);  // assigns over the held value
void FUN_140a8f960(OptionalAssignedFb8* optional, const void* value);  // constructs the value in place

// src: reasoned name (one instance of an optional assignment template). Assigns over the held value, or
// constructs it and marks it held when the optional is empty.
void FUN_140a8f390(OptionalAssignedFb8* optional, const void* value)
{
    if (optional->present) {
        FUN_140a8fa60(optional, value);
    } else {
        FUN_140a8f960(optional, value);
        optional->present = true;
    }
}
}   // namespace f4m_140a8f390

// @f4 0x140a8f3e0
namespace f4m_140a8f3e0 {
struct ListedObject;

// A BSTArray<ListedObject*> laid out as the engine's arrays are.
struct ListedObjectArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A lock-guarded set of object lists.
struct ObjectLists {
    BSSpinLock lock;
    ListedObjectArray activeObjects;
    ListedObjectArray pendingObjects;
    ListedObjectArray deferredObjects;
    uint8_t deferring;
};

void FUN_1400244d0(BSSpinLock* lock, const char* name);
void FUN_140a8f2d0(ListedObjectArray* array, uint32_t index, uint32_t count);

void FUN_140a8f3e0(ObjectLists* lists, ListedObject* object)
{
    if (!object) {
        return;
    }
    FUN_1400244d0(&lists->lock, NULL);

    uint32_t index = 0xFFFFFFFF;
    if (lists->deferring > 0) {
        ListedObjectArray& deferred = lists->deferredObjects;
        for (uint32_t i = 0; i < deferred.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(deferred.allocator.data)[i] == object) {
                index = i;
            }
        }
        if (index == 0xFFFFFFFF) {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&deferred.allocator);
            uint32_t slot = deferred.base.AddUninitialized(functor, deferred.allocator.capacity, sizeof(ListedObject*));
            if (slot != 0xFFFFFFFF) {
                ListedObject** entry = &static_cast<ListedObject**>(deferred.allocator.data)[slot];
                if (entry) {
                    *entry = object;
                }
            }
        }
    } else {
        ListedObjectArray& active = lists->activeObjects;
        for (uint32_t i = 0; i < active.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(active.allocator.data)[i] == object) {
                index = i;
            }
        }
        if (index != 0xFFFFFFFF) {
            FUN_140a8f2d0(&active, index, 1);
        }
    }

    ListedObjectArray& pending = lists->pendingObjects;
    uint32_t pendingIndex = 0xFFFFFFFF;
    for (int j = 0; static_cast<uint32_t>(j) < pending.base.size && pendingIndex == 0xFFFFFFFF; ++j) {
        if (static_cast<ListedObject**>(pending.allocator.data)[j] == object) {
            pendingIndex = j;
        }
    }
    if (pendingIndex != 0xFFFFFFFF) {
        uint32_t count = 1;
        uint32_t tail = pending.base.size - pendingIndex - 1;
        if (tail < count) {
            count = tail;
        }
        pending.base.MoveItems(pending.allocator.data, pendingIndex, pending.base.size - count, count, sizeof(ListedObject*));
        --pending.base.size;
    }

    uint32_t lockCount = lists->lock.lockCount;
    if (lockCount - 1 == 0) {
        lists->lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lists->lock.lockCount, 0, lockCount);
    } else {
        _InterlockedDecrement((long*)&lists->lock.lockCount);
    }
}
}   // namespace f4m_140a8f3e0

// @f4 0x140a8f580
namespace f4m_140a8f580 {
extern "C" {
void FUN_1400244d0(BSSpinLock* lock, const char* name);
void FUN_140a8f330(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    FUN_1400244d0(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    void FUN_140a8f580(BSTEventSink* sink);
};

void BSTEventSource::FUN_140a8f580(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            FUN_140a8f330(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_140a8f580

// @f4 0x140a8f830
namespace f4m_140a8f830 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void FUN_14000eea0(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140a8f830(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_14000eea0(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140a8f830

// @f4 0x140a8f880
namespace f4m_140a8f880 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140a8f880(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140a8f880

// @f4 0x140a8f8d0
namespace f4m_140a8f8d0 {
extern "C" uint32_t DAT_1438cce04;
extern "C" void FUN_141b10d00(BSTArrayBase* base);

class BSFixedString
{
public:
    const char* data;
    BSFixedString();
};

class BSFixedStringCS
{
public:
    const char* data;
    BSFixedStringCS();
};

struct BSPointerHandle
{
    uint32_t handle;
    BSPointerHandle() : handle(DAT_1438cce04) {}
};

struct InventoryItemDisplayData
{
    uint64_t data[3];
};

struct BSTSmallArrayInventoryItemDisplayData5
{
    uint32_t capacity;
    uint32_t pad04;
    InventoryItemDisplayData inlineData[5];
    BSTArrayBase base;

    BSTSmallArrayInventoryItemDisplayData5()
        : capacity(0x80000000u)
    {
        FUN_141b10d00(&base);
    }
};

enum QuickContainerMode
{
    QuickContainerMode_None = 0
};

struct QuickContainerStateData
{
    BSTSmallArrayInventoryItemDisplayData5 ItemDataA;
    BSPointerHandle hContainerRef;
    BSPointerHandle hInventoryRef;
    BSFixedStringCS AButtonText;
    BSFixedString ContainerName;
    BSFixedStringCS PerkButtonText;
    int32_t SelectedClipIndex;
    QuickContainerMode eMode;
    bool PerkButtonEnabled;
    bool IsNewContainer;
    bool AddedDroppedItems;
    bool IsLocked;
    bool ButtonAEnabled;
    bool ButtonXEnabled;
    bool RefreshContainerSize;
    bool ContainerActivated;

    QuickContainerStateData();
};

// src: PC_PDB_2019 0x140a8f8d0
QuickContainerStateData::QuickContainerStateData()
    : SelectedClipIndex(-1)
    , eMode(QuickContainerMode_None)
    , PerkButtonEnabled(false)
    , IsNewContainer(false)
    , AddedDroppedItems(false)
    , IsLocked(false)
    , ButtonAEnabled(false)
    , ButtonXEnabled(false)
    , RefreshContainerSize(false)
    , ContainerActivated(false)
{
}
}   // namespace f4m_140a8f8d0

// @f4 0x140a8f960
namespace f4m_140a8f960 {
// src: FNV PathingLocation base/member copy reference; target construction layout and helper bindings independently reconstructed.
struct Base_FUN_140a9a300{void* field0;void* field8;void* field10;void* field18;void* field20;void* field28;void* field30;void* field38;void* field40;void* field48;void* field50;void* field58;void* field60;void* field68;void* field70;void* field78;void* field80;Base_FUN_140a9a300(const Base_FUN_140a9a300&);};
struct Member_FUN_141b42770{void* value;Member_FUN_141b42770(const Member_FUN_141b42770&);};struct Member_FUN_141b41d70{void* value;Member_FUN_141b41d70(const Member_FUN_141b41d70&);};
struct CopyObject:Base_FUN_140a9a300{unsigned field88,field8c;Member_FUN_141b42770 member90;Member_FUN_141b41d70 member98;Member_FUN_141b42770 membera0;unsigned fielda8,fieldac;unsigned char flagb0,flagb1,flagb2,flagb3,flagb4,flagb5,flagb6,flagb7;CopyObject(const CopyObject&);};
CopyObject::CopyObject(const CopyObject& source):Base_FUN_140a9a300(source),field88(source.field88),field8c(source.field8c),member90(source.member90),member98(source.member98),membera0(source.membera0),fielda8(source.fielda8),fieldac(source.fieldac),flagb0(source.flagb0),flagb1(source.flagb1),flagb2(source.flagb2),flagb3(source.flagb3),flagb4(source.flagb4),flagb5(source.flagb5),flagb6(source.flagb6),flagb7(source.flagb7){}
}   // namespace f4m_140a8f960

// @f4 0x140a8fa60
namespace f4m_140a8fa60 {
struct PartA{void* value;void FUN_141b42850(const PartA*);};struct PartB{void* value;void FUN_141b41ed0(const PartB*);};struct Object{void* field0;void* field8;void* field10;void* field18;void* field20;void* field28;void* field30;void* field38;void* field40;void* field48;void* field50;void* field58;void* field60;void* field68;void* field70;void* field78;void* field80;unsigned field88,field8c;PartA first;PartB second;PartA third;unsigned fielda8,fieldac;unsigned char b0,b1,b2,b3,b4,b5,b6,b7;void FUN_140a97600(Object*)const;Object& FUN_140a8fa60(const Object&);};Object& Object::FUN_140a8fa60(const Object& src){if(this!=&src){src.FUN_140a97600(this);field88=src.field88;field8c=src.field8c;first.FUN_141b42850(&src.first);second.FUN_141b41ed0(&src.second);third.FUN_141b42850(&src.third);fielda8=src.fielda8;fieldac=src.fieldac;b0=src.b0;b1=src.b1;b2=src.b2;b3=src.b3;b4=src.b4;b5=src.b5;b6=src.b6;b7=src.b7;}return *this;}
}   // namespace f4m_140a8fa60

// @f4 0x140a8fb70
namespace f4m_140a8fb70 {
uint64_t FUN_140a96a70();

uint8_t FUN_140a8fb70(int64_t argument1,int64_t argument2)

{
  char value1;
  
  if (((((*(int *)(argument1 + 0x88) == *(int *)(argument2 + 0x88)) &&
        (*(int *)(argument1 + 0x8c) == *(int *)(argument2 + 0x8c))) &&
       (*(int64_t *)(argument1 + 0x90) == *(int64_t *)(argument2 + 0x90))) &&
      (((*(int64_t *)(argument1 + 0x98) == *(int64_t *)(argument2 + 0x98) &&
        (*(int64_t *)(argument1 + 0xa0) == *(int64_t *)(argument2 + 0xa0))) &&
       ((*(int *)(argument1 + 0xa8) == *(int *)(argument2 + 0xa8) &&
        ((*(int *)(argument1 + 0xac) == *(int *)(argument2 + 0xac) &&
         (*(char *)(argument1 + 0xb0) == *(char *)(argument2 + 0xb0))))))))) &&
     ((*(char *)(argument1 + 0xb1) == *(char *)(argument2 + 0xb1) &&
      (((((*(char *)(argument1 + 0xb2) == *(char *)(argument2 + 0xb2) &&
          (*(char *)(argument1 + 0xb3) == *(char *)(argument2 + 0xb3))) &&
         (*(char *)(argument1 + 0xb4) == *(char *)(argument2 + 0xb4))) &&
        ((*(char *)(argument1 + 0xb5) == *(char *)(argument2 + 0xb5) &&
         (*(char *)(argument1 + 0xb6) == *(char *)(argument2 + 0xb6))))) &&
       (*(char *)(argument1 + 0xb7) == *(char *)(argument2 + 0xb7))))))) {
    value1 = (char)(FUN_140a96a70());
    if (value1 != '\0') {
      return static_cast<uint8_t>(1);
    }
  }
  return static_cast<uint8_t>(0);
}
}   // namespace f4m_140a8fb70

// @f4 0x140a8fcb0
namespace f4m_140a8fcb0 {
// src: reasoned name. An object with a 32-bit kind at +0xac.
struct KindAtac {
    char unk00[0xac];
    uint32_t kind;  // ac
};

// src: reasoned name (one instance of a test template). Whether the kind is 6 or 7.
bool FUN_140a8fcb0(const KindAtac* object)
{
    return object->kind - 6 <= 1;
}
}   // namespace f4m_140a8fcb0

// @f4 0x140a8fcd0
namespace f4m_140a8fcd0 {
// FUN_140a8fcd0: whether the 32-bit value at +0x80 is not zero.
// src: reasoned (name unknown)
struct Object_140a8fcd0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint32_t value;  // 80

    bool FUN_140a8fcd0();
};

bool Object_140a8fcd0::FUN_140a8fcd0()
{
    return value != 0;
}
}   // namespace f4m_140a8fcd0

// @f4 0x140a8fcf0
namespace f4m_140a8fcf0 {
// src: reasoned name. The fields this function touches.
struct Record_140a8fcf0 {
    char unk0[0xac];
    uint32_t kind;  // ac
};

// src: reasoned name. Whether the kind is 6 or 0.
bool FUN_140a8fcf0(const Record_140a8fcf0* record)
{
    uint32_t kind = record->kind;
    if (kind == 6 || kind == 0) {
        return true;
    }
    return false;
}
}   // namespace f4m_140a8fcf0

// @f4 0x140a8fd10
namespace f4m_140a8fd10 {
// src: reasoned name. An object with a 32-bit kind at +0xac.
struct KindAtac {
    char unk00[0xac];
    uint32_t kind;  // ac
};

// src: reasoned name (one instance of a test template). Whether the kind is 4 or 5.
bool FUN_140a8fd10(const KindAtac* object)
{
    return object->kind - 4 <= 1;
}
}   // namespace f4m_140a8fd10

// @f4 0x140a8fd30
namespace f4m_140a8fd30 {
// Engine types that are not in include/ yet. Layouts follow the offsets the constructor uses.

namespace nsUIDebug {
struct UIDebugLogger_NoOp {};
}

class MenuOpenCloseEvent;
struct HUDModeEvent;
struct OpenContainerMenuEventData;
struct TESContainerChangedEvent;
struct ClearQuickContainerEvent;
class MenuModeChangeEvent;
class QuickContainerStateEvent;
class RolloverSuppressedEvent;
class BlockPipboyOpeningEvent;
class ViewCasterUpdateEvent;
class IsPipboyActiveEvent;
struct HUDModeInitParams;
class BSFixedString;
template <class T> class BSTValueRequestEvent;

class BSInputEventUser {
public:
    BSInputEventUser() : enabled(true) {}
    virtual void ProcessInputEvent();
    bool enabled;
};

template <class T>
class BSTEventSink {
public:
    virtual void HandleEvent(const T& evt);
};

template <class T>
class BSTEventSource {
public:
    void RegisterSink(BSTEventSink<T>* sink);
};

class BSTGlobalEvent {
public:
    template <class T>
    class EventSource {
    public:
        EventSource(void* owner) throw();
    };
};

// Event source reached from a pointer to its BSTGlobalEvent::EventSource wrapper (base at +0x10).
template <class Event>
BSTEventSource<Event>* EventSourceOf(void* wrapper) {
    return reinterpret_cast<BSTEventSource<Event>*>(static_cast<char*>(wrapper) + 0x10);
}

extern "C" void* DAT_1458cec18;
extern "C" void* DAT_1458d0898;
extern "C" char DAT_145a65c30;
extern "C" char DAT_145a65ca0;
extern "C" char DAT_145a60e90;
extern "C" char DAT_145a65b50;
extern "C" char DAT_1458e3c60;
extern "C" void* DAT_145a65b18;
extern "C" void* DAT_145a65b20;
extern "C" void* DAT_145a60e70;
extern "C" void* DAT_145a65b08;
extern "C" void* DAT_1458e3c50;

// The global event source of an event type, built in its static buffer the first time it is needed.
template <class Event>
void* GlobalEventSource(void*& instance, char& buffer) {
    void* source = instance;
    if (source == nullptr) {
        source = instance = new (&buffer) BSTGlobalEvent::EventSource<Event>(static_cast<char*>(DAT_1458cec18) + 0x10);
    }
    return source;
}

// Event source stored inside the engine's UI object.
template <class Event>
BSTEventSource<Event>* UIEventSource(std::size_t offset) {
    return reinterpret_cast<BSTEventSource<Event>*>(static_cast<char*>(DAT_1458d0898) + offset);
}

// Optional value: the value, then whether it is set.
template <class T>
struct BSTOptional {
    BSTOptional() : hasValue(false) {}
    explicit BSTOptional(const T& initial) : value(initial), hasValue(true) {}
    T value;
    bool hasValue;
};

// Reader/writer lock: the writing thread's id and the lock value, both read and written as volatile.
struct BSReadWriteLock {
    volatile uint32_t writerThread;
    volatile uint32_t lockValue;
    BSReadWriteLock() : writerThread(0), lockValue(0) {}
};

template <class T>
class BSTValueEventSource;

template <>
class BSTValueEventSource<QuickContainerStateEvent> {
public:
    BSTValueEventSource() throw();
    unsigned char storage[0xd0];
};

template <>
class BSTValueEventSource<RolloverSuppressedEvent> : public BSTEventSink<BSTValueRequestEvent<RolloverSuppressedEvent> > {
public:
    __forceinline BSTValueEventSource() : optionalValue(false), lock(BSReadWriteLock()) {
        EventSourceOf<BSTValueRequestEvent<RolloverSuppressedEvent> >(GlobalEventSource<BSTValueRequestEvent<RolloverSuppressedEvent> >(DAT_145a65b18, DAT_145a65c30))->RegisterSink(this);
        BroadcastEvent();
    }
    void BroadcastEvent();
    BSTOptional<bool> optionalValue;
    BSReadWriteLock lock;
};

template <>
class BSTValueEventSource<BlockPipboyOpeningEvent> : public BSTEventSink<BSTValueRequestEvent<BlockPipboyOpeningEvent> > {
public:
    __forceinline BSTValueEventSource() : optionalValue(false), lock(BSReadWriteLock()) {
        EventSourceOf<BSTValueRequestEvent<BlockPipboyOpeningEvent> >(GlobalEventSource<BSTValueRequestEvent<BlockPipboyOpeningEvent> >(DAT_145a65b20, DAT_145a65ca0))->RegisterSink(this);
        BroadcastEvent();
    }
    void BroadcastEvent();
    BSTOptional<bool> optionalValue;
    BSReadWriteLock lock;
};

template <class T>
class BSTValueEventSink;

template <>
class BSTValueEventSink<ViewCasterUpdateEvent> {
public:
    BSTValueEventSink() throw();
    unsigned char storage[0x58];
};

template <>
class BSTValueEventSink<IsPipboyActiveEvent> {
public:
    BSTValueEventSink() throw();
    unsigned char storage[0x18];
};

class InventoryUserUIInterface {
public:
    InventoryUserUIInterface() throw();
    unsigned char storage[0x80];
};

class HUDModes {
public:
    explicit HUDModes(const HUDModeInitParams& params) throw();
    unsigned char storage[0x20];
};


namespace InterfaceStrings {
    const BSFixedString& QContainerMenu();
    const BSFixedString& QExamineMenu();
    const BSFixedString& QCraftingMenu();
    const BSFixedString& QPowerArmorModMenu();
    const BSFixedString& QCookingMenu();
    const BSFixedString& QFavoritesMenu();
    const BSFixedString& QPipboyMenu();
    const BSFixedString& QSleepWaitMenu();
};

extern "C" void FUN_141b10fd0(void* self) throw();
extern "C" void FUN_141b10d00(void* self) throw();

template <class T, class Allocator>
class BSTArray {
public:
    BSTArray() {
        FUN_141b10fd0(&heap);
        FUN_141b10d00(&count);
    }
    uint32_t Add(const T& item);

    BSTArrayHeapAllocator heap;
    BSTArrayBase count;
};

extern "C" void FUN_1404354a0(void* self);
extern "C" void* FUN_140a4fb10();

class HUDQuickContainerDataModel : public BSInputEventUser,
                                   public BSTEventSink<MenuOpenCloseEvent>,
                                   public BSTEventSink<HUDModeEvent>,
                                   public BSTEventSink<OpenContainerMenuEventData>,
                                   public BSTEventSink<TESContainerChangedEvent>,
                                   public BSTEventSink<ClearQuickContainerEvent>,
                                   public BSTEventSink<MenuModeChangeEvent>,
                                   public nsUIDebug::UIDebugLogger_NoOp {
public:
    HUDQuickContainerDataModel();

    BSTValueEventSource<QuickContainerStateEvent> QuickContainerState;
    BSTValueEventSource<RolloverSuppressedEvent> RolloverSuppressed;
    BSTValueEventSource<BlockPipboyOpeningEvent> BlockPipboyOpening;
    BSTValueEventSink<ViewCasterUpdateEvent> ViewCasterEvent;
    BSTValueEventSink<IsPipboyActiveEvent> IsPipboyActive;
    InventoryUserUIInterface InvInterface;
    HUDModes ValidHUDModes;
    BSTArray<BSFixedString, BSTArrayHeapAllocator> OverridingMenusA;
    BSTOptional<float> LastRepeatTime;
    int TopItemIndex;
    int SelectedItemIndex;
    int TotalItemCount;
    int ExcludingMenusOpenCounter;
    bool RefreshContainerSize;
    bool ReceivedActivatePress;
    bool NextContainerActivated;
};

// src: PC_PDB_2019 0x140a8fd30
HUDQuickContainerDataModel::HUDQuickContainerDataModel()
    : ValidHUDModes(*static_cast<const HUDModeInitParams*>(FUN_140a4fb10()))
{
    TopItemIndex = 0;
    SelectedItemIndex = 0;
    TotalItemCount = 0;
    ExcludingMenusOpenCounter = 0;
    RefreshContainerSize = false;
    ReceivedActivatePress = false;
    NextContainerActivated = false;

    UIEventSource<MenuOpenCloseEvent>(0x18)->RegisterSink(static_cast<BSTEventSink<MenuOpenCloseEvent>*>(this));

    void* hudModeSource = DAT_145a60e70;
    if (hudModeSource == nullptr) {
        hudModeSource = DAT_145a60e70 = new (&DAT_145a60e90) BSTGlobalEvent::EventSource<HUDModeEvent>(static_cast<char*>(DAT_1458cec18) + 0x10);
    }
    EventSourceOf<HUDModeEvent>(hudModeSource)->RegisterSink(static_cast<BSTEventSink<HUDModeEvent>*>(this));

    void* openContainerSource = DAT_145a65b08;
    if (openContainerSource == nullptr) {
        openContainerSource = DAT_145a65b08 = new (&DAT_145a65b50) BSTGlobalEvent::EventSource<OpenContainerMenuEventData>(static_cast<char*>(DAT_1458cec18) + 0x10);
    }
    EventSourceOf<OpenContainerMenuEventData>(openContainerSource)->RegisterSink(static_cast<BSTEventSink<OpenContainerMenuEventData>*>(this));

    FUN_1404354a0(static_cast<BSTEventSink<TESContainerChangedEvent>*>(this));

    void* clearSource = DAT_1458e3c50;
    if (clearSource == nullptr) {
        clearSource = DAT_1458e3c50 = new (&DAT_1458e3c60) BSTGlobalEvent::EventSource<ClearQuickContainerEvent>(static_cast<char*>(DAT_1458cec18) + 0x10);
    }
    EventSourceOf<ClearQuickContainerEvent>(clearSource)->RegisterSink(static_cast<BSTEventSink<ClearQuickContainerEvent>*>(this));

    UIEventSource<MenuModeChangeEvent>(0x70)->RegisterSink(static_cast<BSTEventSink<MenuModeChangeEvent>*>(this));

    OverridingMenusA.Add(InterfaceStrings::QContainerMenu());
    OverridingMenusA.Add(InterfaceStrings::QExamineMenu());
    OverridingMenusA.Add(InterfaceStrings::QCraftingMenu());
    OverridingMenusA.Add(InterfaceStrings::QPowerArmorModMenu());
    OverridingMenusA.Add(InterfaceStrings::QCookingMenu());
    OverridingMenusA.Add(InterfaceStrings::QFavoritesMenu());
    OverridingMenusA.Add(InterfaceStrings::QPipboyMenu());
    OverridingMenusA.Add(InterfaceStrings::QSleepWaitMenu());
}
}   // namespace f4m_140a8fd30
