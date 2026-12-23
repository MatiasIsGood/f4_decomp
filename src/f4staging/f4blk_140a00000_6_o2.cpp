// src/f4staging/f4blk_140a00000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <new>

// @f4 0x140a06010
namespace f4m_140a06010 {
// What an event sink tells its source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    BSEventNotifyControl_Continue = 0,
    BSEventNotifyControl_Stop = 1
};

template <class Event>
class BSTEventSource;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(Event& event, BSTEventSource<Event>* source) = 0;
};

template <class T0>
struct BSTValueRequestEvent;
struct ShowingWideSubtitleEvent;

namespace BSTGlobalEvent {
// Sent when the singletons are torn down.  src: RTTI
struct KillSDMEvent;
}

// The source of KillSDM events.  src: RTTI
template <>
class BSTEventSource<BSTGlobalEvent::KillSDMEvent> {
public:
    // BSTEventSource<BSTGlobalEvent::KillSDMEvent>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void FUN_14002fe80(BSTEventSink<BSTGlobalEvent::KillSDMEvent>* sink);
};

namespace BSTGlobalEvent {
// The global source of one event type: a singleton that removes itself when the singletons are torn down.
// src: RTTI
template <class Event>
class EventSource : public BSTEventSink<KillSDMEvent> {
public:
    BSEventNotifyControl ProcessEvent(KillSDMEvent& event, BSTEventSource<KillSDMEvent>* source);
};
}

extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingWideSubtitleEvent> >* g_145a601c8;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingWideSubtitleEvent> >::ProcessEvent(KillSDMEvent& event,
                                                                     BSTEventSource<KillSDMEvent>* source)
{
    source->FUN_14002fe80(this);
    if (g_145a601c8) {
        g_145a601c8->~EventSource();
        g_145a601c8 = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace f4m_140a06010

// @f4 0x140a06050
namespace f4m_140a06050 {
// What an event sink tells its source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    BSEventNotifyControl_Continue = 0,
    BSEventNotifyControl_Stop = 1
};

template <class Event>
class BSTEventSource;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(Event& event, BSTEventSource<Event>* source) = 0;
};

struct ShowingWideSubtitleEvent;

namespace BSTGlobalEvent {
// Sent when the singletons are torn down.  src: RTTI
struct KillSDMEvent;
}

// The source of KillSDM events.  src: RTTI
template <>
class BSTEventSource<BSTGlobalEvent::KillSDMEvent> {
public:
    // BSTEventSource<BSTGlobalEvent::KillSDMEvent>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void FUN_14002fe80(BSTEventSink<BSTGlobalEvent::KillSDMEvent>* sink);
};

namespace BSTGlobalEvent {
// The global source of one event type: a singleton that removes itself when the singletons are torn down.
// src: RTTI
template <class Event>
class EventSource : public BSTEventSink<KillSDMEvent> {
public:
    BSEventNotifyControl ProcessEvent(KillSDMEvent& event, BSTEventSource<KillSDMEvent>* source);
};
}

extern BSTGlobalEvent::EventSource<ShowingWideSubtitleEvent >* g_145a601c0;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<ShowingWideSubtitleEvent >::ProcessEvent(KillSDMEvent& event,
                                                                     BSTEventSource<KillSDMEvent>* source)
{
    source->FUN_14002fe80(this);
    if (g_145a601c0) {
        g_145a601c0->~EventSource();
        g_145a601c0 = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace f4m_140a06050

// @f4 0x140a06220
namespace f4m_140a06220 {
struct PointerArray
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	__forceinline uint32_t Find(void* item) const
	{
		uint32_t index = 0xFFFFFFFF;
		for (uint32_t i = 0; i < base.size && index == 0xFFFFFFFF; ++i)
		{
			if (static_cast<void**>(allocator.data)[i] == item)
				index = i;
		}
		return index;
	}

	__forceinline void PushBack(void* item)
	{
		BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
		uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(void*));
		if (index != 0xFFFFFFFF)
			new (&static_cast<void**>(allocator.data)[index]) void*(item);
	}

	__forceinline void AddUnique(void* item)
	{
		if (Find(item) == 0xFFFFFFFF)
			PushBack(item);
	}

	__forceinline void RemoveAt(uint32_t index)
	{
		uint32_t size = base.size;
		uint32_t after = size - index - 1;
		uint32_t count = after < 1 ? after : 1;
		base.MoveItems(allocator.data, index, size - count, count, sizeof(void*));
		--base.size;
	}
};

void FUN_1400244d0(BSSpinLock* lock, uint32_t pauseCount);

struct RegistrationLists
{
	BSSpinLock lock;
	PointerArray inactive;
	PointerArray active;
	PointerArray pending;
	uint8_t useActive;
};

// Registers item in the active or inactive list (once) and drops it from the pending list.
void FUN_140a06220(RegistrationLists* lists, void* item)
{
	if (!item)
		return;
	FUN_1400244d0(&lists->lock, 0);
	if (lists->useActive > 0)
		lists->active.AddUnique(item);
	else
		lists->inactive.AddUnique(item);
	uint32_t index = lists->pending.Find(item);
	if (index != 0xFFFFFFFF)
		lists->pending.RemoveAt(index);
	lists->lock.Unlock();
}
}   // namespace f4m_140a06220

// @f4 0x140a063d0
namespace f4m_140a063d0 {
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
void FUN_140a063d0(EventSinkLists* source, void* sink)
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
}   // namespace f4m_140a063d0

// @f4 0x140a06580
namespace f4m_140a06580 {
// Does nothing (an empty override or callback).
void FUN_140a06580()
{
}
}   // namespace f4m_140a06580

// @f4 0x140a06590
namespace f4m_140a06590 {
void FUN_140a06590(void* storage, uint32_t first, uint32_t count)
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
}   // namespace f4m_140a06590

// @f4 0x140a065f0
namespace f4m_140a065f0 {
void FUN_140a065f0(void* storage, uint32_t first, uint32_t count)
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
}   // namespace f4m_140a065f0

// @f4 0x140a06650
namespace f4m_140a06650 {
void FUN_140a06650(void* storage, uint32_t first, uint32_t count)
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
}   // namespace f4m_140a06650

// @f4 0x140a066b0
namespace f4m_140a066b0 {
// src: reasoned name. An object with a uint8_t field at +0x32c.
struct FieldHolder_u8_32c {
    char unk00[0x32c];
    uint8_t field;  // 32c
};

// src: reasoned name (one instance of a field setter). Stores the value into the field.
void FUN_140a066b0(FieldHolder_u8_32c* holder, uint8_t value)
{
    holder->field = value;
}
}   // namespace f4m_140a066b0

// @f4 0x140a066c0
namespace f4m_140a066c0 {
extern "C" {
void FUN_1400244d0(BSSpinLock* lock, const char* name);
void FUN_140a06590(void* array, uint32_t index, uint32_t count);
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

    void FUN_140a066c0(BSTEventSink* sink);
};

void BSTEventSource::FUN_140a066c0(BSTEventSink* sink) {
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
            FUN_140a06590(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_140a066c0

// @f4 0x140a06860
namespace f4m_140a06860 {
extern "C" {
void FUN_1400244d0(BSSpinLock* lock, const char* name);
void FUN_140a06650(void* array, uint32_t index, uint32_t count);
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

    void FUN_140a06860(BSTEventSink* sink);
};

void BSTEventSource::FUN_140a06860(BSTEventSink* sink) {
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
            FUN_140a06650(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_140a06860

// @f4 0x140a06b60
namespace f4m_140a06b60 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1458cd0a0;  // the host singleton

void FUN_14000eea0(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool FUN_140a06b60(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_14000eea0(DAT_1458cd0a0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_140a06b60

// @f4 0x140a06bb0
namespace f4m_140a06bb0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140a06bb0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140a06bb0

// @f4 0x140a06fb0
namespace f4m_140a06fb0 {
class ScrapHeap;
class BSScrapArrayAllocator {
public:
  BSScrapArrayAllocator() throw() : scrapHeap(0), data(0), capacity(0) {}
  ScrapHeap* scrapHeap;
  void* data;
  unsigned capacity;
};
extern void FUN_141b114b0(BSScrapArrayAllocator*) throw();
extern void FUN_141b10d00(BSTArrayBase*) throw();
extern void FUN_141b10fc0(BSTArrayBase*) throw();

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
  BSScrapArray() throw() { FUN_141b10d00(this); }
  ~BSScrapArray() throw() {
    if (this->data) {
      FUN_141b114b0(this);
      size = 0;
    }
    FUN_141b10fc0(this);
  }
  T& operator[](unsigned i) throw() { return static_cast<T*>(data)[i]; }
};

struct ActiveEffectIcon {
  unsigned uiFrame;
  int eColor;
};
enum EffectIconColor {};

struct PlayerActiveEffectIcons {
  PlayerActiveEffectIcons(const PlayerActiveEffectIcons&) throw();
  bool HasIcons() const throw();
  void GetIconArray(BSScrapArray<ActiveEffectIcon>& arOutArray) const throw();
  char iconData[0x20];
};

template <class T> struct BSTOptional {
  BSTOptional(const BSTOptional& o) throw() : engaged(false) {
    if (o.engaged) {
      new (storage) T(*reinterpret_cast<const T*>(o.storage));
      engaged = true;
    }
  }
  T* operator->() throw() { return reinterpret_cast<T*>(storage); }
  __declspec(align(8)) char storage[sizeof(T)];
  bool engaged;
};

template <class T> struct BSTValueEventSinkData {
  BSTOptional<T> value;
  bool changed;
};

template <class E> class BSTEventSink {
public:
  virtual ~BSTEventSink() throw() {}
};
struct PlayerActiveEffectIconsEvent;
template <class E> class BSTValueEventSink : public BSTEventSink<E> {
public:
  __forceinline BSTValueEventSinkData<PlayerActiveEffectIcons> ConsumeData() throw() {
    BSAutoLock<BSSpinLock> locker(lock);
    BSTValueEventSinkData<PlayerActiveEffectIcons> copy(data);
    data.changed = false;
    return copy;
  }
  BSTValueEventSinkData<PlayerActiveEffectIcons> data;
  BSSpinLock lock;
};

class BSGFxObject {
public:
  char value[0x30];
  void SetMemberUInt(const char* apMemberName, unsigned int aValue) throw();
  void SetMemberBool(const char* apMemberName, bool aValue) throw();
};
class BSGFxDisplayObject : public BSGFxObject {
public:
  virtual ~BSGFxDisplayObject();
  char displayState[16];
};
class BSGFxShaderFXTarget : public BSGFxDisplayObject {
public:
  char shaderState[0xb0 - 0x48];
};
class HUDComponentBase : public BSGFxShaderFXTarget {
public:
  virtual void UpdateDisplayObject() throw();
  void SetWidgetDisplayEnabled(bool aEnabled) throw();
  char componentState[0xf8 - 0xb0];
};
class PowerArmorGeometry {
public:
  bool GetPowerArmorShouldBeVisible() const throw();
};
extern PowerArmorGeometry* DAT_145a601b0;

template <class T> struct UniquePtr {
  T* ptr;
  T* get() const throw() { return ptr; }
};
template <class T> class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  T& operator[](unsigned i) throw() { return static_cast<T*>(data)[i]; }
};

class HUDActiveEffectsDisplay : public HUDComponentBase {
public:
  BSTValueEventSink<PlayerActiveEffectIconsEvent> CurrentActiveEffectIcons;
  BSGFxShaderFXTarget ClipHolderInternal_mc;
  BSTArray<UniquePtr<BSGFxShaderFXTarget> > ActiveEffectClipsA;
  const char* ClipFlashClass;
  const unsigned int MaxNumClips;
  const float ClipHeight;
  const float ClipSpacer;
  bool bInPowerArmorMode;

private:
  virtual void UpdateDisplayObject() throw();
  void SetIconColor(BSGFxShaderFXTarget& arClip, EffectIconColor eColor) throw();
};

// src: PC_PDB_2019 0x140a06fb0
void HUDActiveEffectsDisplay::UpdateDisplayObject()
{
  HUDComponentBase::UpdateDisplayObject();
  BSTValueEventSinkData<PlayerActiveEffectIcons> sinkCopy(CurrentActiveEffectIcons.ConsumeData());
  if (sinkCopy.changed) {
    bool bhasIcons = sinkCopy.value.engaged && sinkCopy.value->HasIcons();
    SetWidgetDisplayEnabled(bhasIcons);
    BSScrapArray<ActiveEffectIcon> effectIconsA;
    if (bhasIcons)
      sinkCopy.value->GetIconArray(effectIconsA);
    for (unsigned int i = 0; i < ActiveEffectClipsA.size; ++i) {
      BSGFxShaderFXTarget* pclip = ActiveEffectClipsA[i].get();
      if (i < effectIconsA.size) {
        ActiveEffectIcon& icon = effectIconsA[effectIconsA.size - i - 1];
        pclip->SetMemberUInt("IconFrame", icon.uiFrame);
        SetIconColor(*pclip, (EffectIconColor)icon.eColor);
      } else {
        pclip->SetMemberUInt("IconFrame", 1);
      }
    }
  }
  bool bvisible = DAT_145a601b0->GetPowerArmorShouldBeVisible();
  if (bInPowerArmorMode != bvisible) {
    bInPowerArmorMode = bvisible;
    SetMemberBool("bInPowerArmorMode", bvisible);
  }
}
}   // namespace f4m_140a06fb0
