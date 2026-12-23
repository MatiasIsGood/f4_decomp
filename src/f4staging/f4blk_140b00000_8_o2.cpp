// src/f4staging/f4blk_140b00000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include "BSSpinLock.h"
#include <intrin.h>
#include <new>

// @f4 0x140b08010
namespace f4m_140b08010 {
struct Std_unique_ptrButtonHintDataWithClone;  // std::unique_ptr<ButtonHintDataWithClone>

// BSTArray<std::unique_ptr<ButtonHintDataWithClone>, BSTArrayHeapAllocator>
struct Std_unique_ptrButtonHintDataWithCloneArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t Std_unique_ptrButtonHintDataWithCloneArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(std::unique_ptr<ButtonHintDataWithClone>) */);
}
}   // namespace f4m_140b08010

// @f4 0x140b08060
namespace f4m_140b08060 {
struct VirtualTable_140b08060
{
    void* unk00;   
    void* unk08;   
    void* unk10;   
    void* unk18;   
    void* unk20;   
    int32_t unk28;   
    void* unk30;   
};

void FUN_140b08060(void* self)
{
    VirtualTable_140b08060* vtable = static_cast<VirtualTable_140b08060*>(self);
    void (*func)(void*) = static_cast<void (*)(void*)>(vtable->unk20);
    func(static_cast<char*>(vtable->unk30) + vtable->unk28);
}
}   // namespace f4m_140b08060

// @f4 0x140b08070
namespace f4m_140b08070 {
// The object whose mask word sits at 0x58.
struct UnkMaskHolder
{
    uint64_t unk000; // 000
    uint64_t unk008; // 008
    uint64_t unk010; // 010
    uint64_t unk018; // 018
    uint64_t unk020; // 020
    uint64_t unk028; // 028
    uint64_t unk030; // 030
    uint64_t unk038; // 038
    uint64_t unk040; // 040
    uint64_t unk048; // 048
    uint64_t unk050; // 050

    uint32_t unk058; // 058
};

// Whether any of the given bits is set in the object's mask word.
bool FUN_140b08070(UnkMaskHolder* holder, uint32_t mask)
{
    return (holder->unk058 & mask) > 0;
}
}   // namespace f4m_140b08070

// @f4 0x140b08080
namespace f4m_140b08080 {
struct BSTEventSinkButtonBarMenuUpdateEvent;  // BSTEventSink<ButtonBarMenuUpdateEvent>

// BSTArray<BSTEventSink<ButtonBarMenuUpdateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkButtonBarMenuUpdateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkButtonBarMenuUpdateEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140b08080

// @f4 0x140b080b0
namespace f4m_140b080b0 {
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
void FUN_140a8ce50(uint64_t);
void FUN_141b0f450(uint64_t, uint64_t);
void FUN_141b0f2e0(uint64_t, uint64_t, uint64_t);
void FUN_141b111f0(uint64_t);

void FUN_140b080b0(int64_t *argument1,char argument2)

{
  int64_t value1;
  uint64_t value2;
  int64_t *value3;
  
  value3 = (int64_t *)*argument1;
  if (value3 != (int64_t *)0x0) {
    if (*(uint32_t *)(argument1 + 2) != 0) {
      value2 = (uint64_t)*(uint32_t *)(argument1 + 2);
      do {
        value1 = *value3;
        if (value1 != 0) {
          FUN_140a8ce50((uint64_t)(value1 + 0x98));
          FUN_140a8ce50((uint64_t)(value1));
          if (DAT_1438cce00 != 2) {
            FUN_141b0f450((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(reinterpret_cast<uintptr_t>(&DAT_1438cce00)));
          }
          FUN_141b0f2e0((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(value1),(uint64_t)(0));
        }
        value3 = value3 + 1;
        value2 = value2 - 1;
      } while (value2 != 0);
    }
    if (argument2 != '\0') {
      FUN_141b111f0((uint64_t)(argument1));
    }
    *(uint32_t *)(argument1 + 2) = 0;
  }
  return;
}
}   // namespace f4m_140b080b0

// @f4 0x140b08300
namespace f4m_140b08300 {
extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(void*, int*);
extern "C" void FUN_140a8ce50(void* object);

void FUN_141b0f2e0(void*, void*, bool);

struct Object_140b08300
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
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
};

struct Container_140b08300
{
    Object_140b08300** objects;
};

void FUN_140b08300(Container_140b08300* container, uint32_t index, uint32_t count)
{
    Object_140b08300** slot = &container->objects[index];
    for (uint32_t i = 0; i < count; ++i)
    {
        Object_140b08300* object = *slot;
        if (object != 0)
        {
            FUN_140a8ce50(&object->unk98);
            FUN_140a8ce50(object);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, object, false);
        }
        ++slot;
    }
}
}   // namespace f4m_140b08300

// @f4 0x140b083c0
namespace f4m_140b083c0 {
// BSTGlobalEvent::EventSource<ButtonBarMenuUpdateEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceButtonBarMenuUpdateEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceButtonBarMenuUpdateEvent();
};

extern BSTGlobalEvent_EventSourceButtonBarMenuUpdateEvent* g_145a67030;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<ButtonBarMenuUpdateEvent>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceButtonBarMenuUpdateEventSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceButtonBarMenuUpdateEventSDM::KillSDM()
{
    if (g_145a67030) {
        g_145a67030->~BSTGlobalEvent_EventSourceButtonBarMenuUpdateEvent();
        g_145a67030 = nullptr;
    }
}
}   // namespace f4m_140b083c0

// @f4 0x140b083f0
namespace f4m_140b083f0 {
// BSTGlobalEvent::EventSource<ButtonBarMenuUpdateEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceButtonBarMenuUpdateEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceButtonBarMenuUpdateEvent();
};

extern BSTGlobalEvent_EventSourceButtonBarMenuUpdateEvent* g_145a67030;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ButtonBarMenuUpdateEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ButtonBarMenuUpdateEvent>>>>
struct BSTGlobalEvent_EventSourceButtonBarMenuUpdateEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceButtonBarMenuUpdateEventSDMBase::KillSDM()
{
    if (g_145a67030) {
        g_145a67030->~BSTGlobalEvent_EventSourceButtonBarMenuUpdateEvent();
        g_145a67030 = nullptr;
    }
}
}   // namespace f4m_140b083f0

// @f4 0x140b08420
namespace f4m_140b08420 {
struct BSTEventSinkButtonBarMenuUpdateEvent;  // BSTEventSink<ButtonBarMenuUpdateEvent>

// BSTArray<BSTEventSink<ButtonBarMenuUpdateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkButtonBarMenuUpdateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkButtonBarMenuUpdateEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkButtonBarMenuUpdateEvent*));
}
}   // namespace f4m_140b08420

// @f4 0x140b08450
namespace f4m_140b08450 {
void FUN_1400244d0(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140b08450Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown140b08450Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent140b08450;
class Unknown140b08450;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140b08450 {
public:
    virtual ~UnknownSink140b08450();
    virtual int ProcessEvent(const UnknownEvent140b08450* event, Unknown140b08450* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140b08450 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140b08450*> sinks;
    BSTArray<UnknownSink140b08450*> pendingRegisters;
    BSTArray<UnknownSink140b08450*> pendingUnregisters;
    int8_t notifying;

    void FUN_140b08450(const UnknownEvent140b08450* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140b08450::FUN_140b08450(const UnknownEvent140b08450* event)
{
    FUN_1400244d0(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace f4m_140b08450

// @f4 0x140b08750
namespace f4m_140b08750 {
void FUN_1400244d0(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140b08750Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown140b08750Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent140b08750;
class Unknown140b08750;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140b08750 {
public:
    virtual ~UnknownSink140b08750();
    virtual int ProcessEvent(const UnknownEvent140b08750* event, Unknown140b08750* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140b08750 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140b08750*> sinks;
    BSTArray<UnknownSink140b08750*> pendingRegisters;
    BSTArray<UnknownSink140b08750*> pendingUnregisters;
    int8_t notifying;

    void FUN_140b08750(const UnknownEvent140b08750* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140b08750::FUN_140b08750(const UnknownEvent140b08750* event)
{
    FUN_1400244d0(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace f4m_140b08750

// @f4 0x140b08a50
namespace f4m_140b08a50 {
class ButtonBarMenu;

bool FUN_140b08a50(const ButtonBarMenu*)
{
    return false;
}
}   // namespace f4m_140b08a50

// @f4 0x140b08ad0
namespace f4m_140b08ad0 {
class ButtonBarMenu;

// src: RTTI (slot 5 of ButtonBarMenu's vtable, shared with 36 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void FUN_140b08ad0(ButtonBarMenu* object)
{
}
}   // namespace f4m_140b08ad0

// @f4 0x140b08ae0
namespace f4m_140b08ae0 {
void FUN_140b08a60();

int FUN_140b08ae0()
{
    FUN_140b08a60();
    return 0;
}
}   // namespace f4m_140b08ae0

// @f4 0x140b08af0
namespace f4m_140b08af0 {
class SharedObjectForShutdown {
public:
    virtual void Destroy(bool releaseStorage);
};
extern SharedObjectForShutdown* DAT_145a67030;
void FUN_14002fe80(void* target, void* source);

// src: REASONED; Runs the callback and releases the static object.
int FUN_140b08af0(void* source, void*, void* target) {
    FUN_14002fe80(target, source);
    if (DAT_145a67030) {
        DAT_145a67030->Destroy(false);
        DAT_145a67030 = nullptr;
    }
    return 0;
}
}   // namespace f4m_140b08af0

// @f4 0x140b08c20
namespace f4m_140b08c20 {
extern "C" void FUN_1400244d0(BSSpinLock* lock, const char* name);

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
        uint32_t moveCount = (tailCount < removeCount) ? tailCount : removeCount;
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>::RegisterSink  // src: modding community
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    void RegisterSink(BSTEventSink* sink);
};

void BSTEventSource::RegisterSink(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingRegisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingRegisters.Push(sink);
        }
    } else {
        if (sinks.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            sinks.Push(sink);
        }
    }

    uint32_t unregIdx = pendingUnregisters.Find(sink);
    if (unregIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingUnregisters.RemoveFast(unregIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_140b08c20

// @f4 0x140b08dd0
namespace f4m_140b08dd0 {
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
void FUN_140b08dd0(RegistrationLists* lists, void* item)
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
}   // namespace f4m_140b08dd0

// @f4 0x140b08f80
namespace f4m_140b08f80 {
void FUN_140b08f80(void* storage, uint32_t first, uint32_t count)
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
}   // namespace f4m_140b08f80
