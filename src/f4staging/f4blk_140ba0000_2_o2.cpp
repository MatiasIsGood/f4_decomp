// src/f4staging/f4blk_140ba0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "MemoryManager.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "TESForm.h"

// @f4 0x140ba2170
namespace f4m_140ba2170 {
struct UI;
struct UIPool;
struct Menu;
struct Registration;
struct Argument;

extern UI* DAT_1458d0898;
extern UIPool DAT_145a66dd0;
UI* FUN_1420419c0(UIPool* pool);
Menu* FUN_140ba2720(Argument* argument);
void FUN_142043cf0(UI* ui, const char* name, Menu* (*create)(Argument*), Argument* argument);

// Registers the PlayBinkMenu creator with the UI, creating the UI on first use.  src: STRING "PlayBinkMenu"
Registration* FUN_140ba2170(Registration* registration, Argument* argument)
{
    if (!DAT_1458d0898)
        DAT_1458d0898 = FUN_1420419c0(&DAT_145a66dd0);
    FUN_142043cf0(DAT_1458d0898, "PlayBinkMenu", FUN_140ba2720, argument);
    return registration;
}
}   // namespace f4m_140ba2170

// @f4 0x140ba2200
namespace f4m_140ba2200 {
void FUN_141b41d70(void*, void*);

void* FUN_140ba2200(void* apArg1, void* apArg2)
{
    FUN_141b41d70(apArg1, apArg2);
    int32_t value = *(int32_t*)((uint8_t*)apArg2 + 8);
    *(int32_t*)((uint8_t*)apArg1 + 8) = value;
    return apArg1;
}
}   // namespace f4m_140ba2200

// @f4 0x140ba2230
namespace f4m_140ba2230 {
// src: RTTI (nsPlayBinkMenu::InitDataMessage : IUIMessageData). Constructor from the menu's init data: the message
// base part (FUN_1420502b0), then the movie name and the play flags.

// src: symbol map (BSFixedString copy constructor is bound)
class BSFixedString
{
public:
    BSFixedString(const BSFixedString& rhs) throw();

    const char* data;
};

class IUIMessageData;
void FUN_1420502b0(IUIMessageData* data) throw();   // IUIMessageData::IUIMessageData

// src: RTTI (IUIMessageData)
class __declspec(novtable) IUIMessageData
{
public:
    IUIMessageData() { FUN_1420502b0(this); }
    virtual ~IUIMessageData() throw();

    char unk08[0x18 - 0x08];
};

namespace nsPlayBinkMenu {

struct InitData140ba2230
{
    BSFixedString movieName;   // 00
    uint32_t flags;            // 08
};

// src: RTTI (nsPlayBinkMenu::InitDataMessage)
class InitDataMessage : public IUIMessageData
{
public:
    InitDataMessage(const InitData140ba2230& data);
    virtual ~InitDataMessage() throw();

    InitData140ba2230 data;    // 18
};

InitDataMessage::InitDataMessage(const InitData140ba2230& initData) : data(initData)
{
}

}   // nsPlayBinkMenu
}   // namespace f4m_140ba2230

// @f4 0x140ba2280
namespace f4m_140ba2280 {
struct BSTEventSinkBinkMovieStoppedPlayingEvent;  // BSTEventSink<BinkMovieStoppedPlayingEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BinkMovieStoppedPlayingEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBinkMovieStoppedPlayingEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140ba2280();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBinkMovieStoppedPlayingEventPtrArray::FUN_140ba2280()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140ba2280

// @f4 0x140ba22d0
namespace f4m_140ba22d0 {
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
void FUN_140ba22d0(Object* object) {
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
}   // namespace f4m_140ba22d0

// @f4 0x140ba23a0
namespace f4m_140ba23a0 {
struct RegisteredObject140ba23a0 { const void* dispatch; void* state; unsigned char cleanupMember; };
void FUN_140ba22d0(void* member);
extern const char DAT_142c4b900[];
extern void* DAT_145a68650;

void FUN_140ba23a0(RegisteredObject140ba23a0* self)
{
    FUN_140ba22d0(&self->cleanupMember);
    self->dispatch = DAT_142c4b900;
    DAT_145a68650 = nullptr;
}
}   // namespace f4m_140ba23a0

// @f4 0x140ba2400
namespace f4m_140ba2400 {
// Stand-in for the IUIMessageData base; its vftable symbol comes from the executable's RTTI.  src: RTTI
class IUIMessageData {
public:
    IUIMessageData() {}
    virtual void messageDataMethod();
    unsigned char reserved[0x10];
};

struct MessageHolder {
    IUIMessageData header;
    unsigned char payload[0x8];
};

void FUN_141b41e60(void* p);
void* FUN_142050260(MessageHolder* p);

// Installs the message-data interface on a holder whose payload has just been constructed.
void* FUN_140ba2400(MessageHolder* self)
{
    __assume(self != 0);
    FUN_141b41e60(&self->payload);
    ::new ((void*)self) IUIMessageData();
    return FUN_142050260(self);
}
}   // namespace f4m_140ba2400

// @f4 0x140ba2490
namespace f4m_140ba2490 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

struct BinkMovieStoppedPlayingEvent;

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UBinkMovieStoppedPlayingEvent@@@@)
template <>
class BSTEventSink<BinkMovieStoppedPlayingEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<BinkMovieStoppedPlayingEvent>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<BinkMovieStoppedPlayingEvent>* object, unsigned int flags)
{
    object->BSTEventSink<BinkMovieStoppedPlayingEvent>::~BSTEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140ba2490

// @f4 0x140ba24e0
namespace f4m_140ba24e0 {
extern void* DAT_145a68650;
extern const void* const DAT_142c4b900[];
void FUN_140ba22d0(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* allocator, int* initializationState);
void FUN_141b0f2e0(void* allocator, void* storage, bool aligned);

// src: RTTI EventSourceOfBinkMovieStoppedPlayingEvent; REASONED destroys the object and conditionally releases its storage.
void* DeleteEventSourceOfBinkMovieStoppedPlayingEvent(void* object, uint32_t flags) {
    FUN_140ba22d0(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = DAT_142c4b900;
    DAT_145a68650 = nullptr;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140ba24e0

// @f4 0x140ba2550
namespace f4m_140ba2550 {
extern "C" void FUN_141b41e60(void* self);
extern "C" void FUN_142050260(void* self);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" void* DAT_142c9c110;
extern "C" int DAT_1438cce00;
extern "C" char DAT_1438cc980;

extern "C" void* FUN_140ba2550(void* self, int flags)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    FUN_141b41e60(p + 0x18);
    *reinterpret_cast<void**>(p) = &DAT_142c9c110;
    FUN_142050260(p);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, p, false);
    }
    return p;
}
}   // namespace f4m_140ba2550

// @f4 0x140ba25c0
namespace f4m_140ba25c0 {
// The primary vtable of PlayBinkMenu.  src: RTTI
extern "C" void* DAT_142d23f28[];

// The BSInputEventUser base vtable.  src: RTTI
extern "C" void* DAT_142d23fd8[];

// The BinkMovieStoppedPlayingEvent sink vtable.  src: RTTI
extern "C" void* DAT_142d24028[];

// The base BSTEventSink vtable restored before the base destructor.  src: RTTI
extern "C" void* DAT_142d23f10[];

// The global allocation manager.  src: reasoned name
extern "C" void* DAT_146577eb0;

// Destroys the base PlayBinkMenu part.  src: traced callee
extern "C" void FUN_140b325a0(void* self);

// The engine fixed string, only its destructor is needed.  src: RTTI
struct BSFixedString {
    ~BSFixedString();
};

// The menu being destroyed.  src: RTTI
struct PlayBinkMenu {
    void** vtable;          // 0x000
    uint8_t pad08[0x08];    // 0x008
    void** inputVtable;     // 0x010
    uint8_t pad18[0xc8];    // 0x018
    void** sinkVtable;      // 0x0e0
    uint8_t padE8[0x10];    // 0x0e8
    BSFixedString string;   // 0x0f8
};

// The deleter interface of the global manager.  src: reasoned name
struct ManagerVtable {
    uint8_t pad00[0x60];
    void (*release)(void* manager, void* object);  // 0x60
};

// The global manager object.  src: reasoned name
struct Manager {
    ManagerVtable* vtable;  // 0x00
};

// Scalar deleting destructor of PlayBinkMenu.  src: RTTI
PlayBinkMenu* PlayBinkMenu_Destroy(PlayBinkMenu* self, uint32_t flag)
{
    self->vtable = DAT_142d23f28;
    self->inputVtable = DAT_142d23fd8;
    self->sinkVtable = DAT_142d24028;

    self->string.~BSFixedString();

    self->sinkVtable = DAT_142d23f10;
    FUN_140b325a0(self);

    if ((flag & 1) != 0) {
        Manager* manager = (Manager*)DAT_146577eb0;
        manager->vtable->release(manager, self);
    }

    return self;
}
}   // namespace f4m_140ba25c0

// @f4 0x140ba2640
namespace f4m_140ba2640 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_140ba2640(PointerArray* array, void* const& item) {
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
}   // namespace f4m_140ba2640

// @f4 0x140ba26a0
namespace f4m_140ba26a0 {
struct BSTEventSinkBinkMovieStoppedPlayingEvent;  // BSTEventSink<BinkMovieStoppedPlayingEvent>

// BSTArray<BSTEventSink<BinkMovieStoppedPlayingEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBinkMovieStoppedPlayingEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBinkMovieStoppedPlayingEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBinkMovieStoppedPlayingEvent*));
}
}   // namespace f4m_140ba26a0

// @f4 0x140ba26f0
namespace f4m_140ba26f0 {
struct BSTEventSinkBinkMovieStoppedPlayingEvent;  // BSTEventSink<BinkMovieStoppedPlayingEvent>

// BSTArray<BSTEventSink<BinkMovieStoppedPlayingEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBinkMovieStoppedPlayingEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBinkMovieStoppedPlayingEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140ba26f0

// @f4 0x140ba27d0
namespace f4m_140ba27d0 {
// BSTGlobalEvent::EventSource<BinkMovieStoppedPlayingEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBinkMovieStoppedPlayingEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBinkMovieStoppedPlayingEvent();
};

extern BSTGlobalEvent_EventSourceBinkMovieStoppedPlayingEvent* g_145a68650;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<BinkMovieStoppedPlayingEvent>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceBinkMovieStoppedPlayingEventSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBinkMovieStoppedPlayingEventSDM::KillSDM()
{
    if (g_145a68650) {
        g_145a68650->~BSTGlobalEvent_EventSourceBinkMovieStoppedPlayingEvent();
        g_145a68650 = nullptr;
    }
}
}   // namespace f4m_140ba27d0

// @f4 0x140ba2800
namespace f4m_140ba2800 {
// BSTGlobalEvent::EventSource<BinkMovieStoppedPlayingEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBinkMovieStoppedPlayingEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBinkMovieStoppedPlayingEvent();
};

extern BSTGlobalEvent_EventSourceBinkMovieStoppedPlayingEvent* g_145a68650;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BinkMovieStoppedPlayingEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BinkMovieStoppedPlayingEvent>>>>
struct BSTGlobalEvent_EventSourceBinkMovieStoppedPlayingEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBinkMovieStoppedPlayingEventSDMBase::KillSDM()
{
    if (g_145a68650) {
        g_145a68650->~BSTGlobalEvent_EventSourceBinkMovieStoppedPlayingEvent();
        g_145a68650 = nullptr;
    }
}
}   // namespace f4m_140ba2800

// @f4 0x140ba2830
namespace f4m_140ba2830 {
struct BSTEventSinkBinkMovieStoppedPlayingEvent;  // BSTEventSink<BinkMovieStoppedPlayingEvent>

// BSTArray<BSTEventSink<BinkMovieStoppedPlayingEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBinkMovieStoppedPlayingEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBinkMovieStoppedPlayingEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkBinkMovieStoppedPlayingEvent*));
}
}   // namespace f4m_140ba2830

// @f4 0x140ba2860
namespace f4m_140ba2860 {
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

struct BinkMovieStoppedPlayingEvent;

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

extern BSTGlobalEvent::EventSource<BinkMovieStoppedPlayingEvent >* g_145a68650;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<BinkMovieStoppedPlayingEvent >::ProcessEvent(KillSDMEvent& event,
                                                                     BSTEventSource<KillSDMEvent>* source)
{
    source->FUN_14002fe80(this);
    if (g_145a68650) {
        g_145a68650->~EventSource();
        g_145a68650 = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace f4m_140ba2860

// @f4 0x140ba2900
namespace f4m_140ba2900 {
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

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    // BSTEventSource<T>::RegisterSink instantiation; exact owner unverified
    void FUN_140ba2900(BSTEventSink* sink);
};

void BSTEventSource::FUN_140ba2900(BSTEventSink* sink) {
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
}   // namespace f4m_140ba2900

// @f4 0x140ba2ab0
namespace f4m_140ba2ab0 {
void FUN_140ba2ab0(void* storage, uint32_t first, uint32_t count)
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
}   // namespace f4m_140ba2ab0

// @f4 0x140ba2b10
namespace f4m_140ba2b10 {
extern "C" {
void FUN_1400244d0(BSSpinLock* lock, const char* name);
void FUN_140ba2ab0(void* array, uint32_t index, uint32_t count);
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

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void FUN_140ba2b10(BSTEventSink* sink);
};

void BSTEventSource::FUN_140ba2b10(BSTEventSink* sink) {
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
            FUN_140ba2ab0(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_140ba2b10

// @f4 0x140ba2d70
namespace f4m_140ba2d70 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140ba2d70(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140ba2d70

// @f4 0x140ba2dc0
namespace f4m_140ba2dc0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140ba2dc0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140ba2dc0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140ba2dc0* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void FUN_14000e040(void* list, Entry140ba2dc0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_140ba2dc0(void* context, Entry140ba2dc0** item)
{
    EntryManager140ba2dc0* manager = DAT_1458cd0a0;
    Entry140ba2dc0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_14000e040(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140ba2dc0

// @f4 0x140ba2e10
namespace f4m_140ba2e10 {
void FUN_140b178e0(char*, uint32_t);
void FUN_140beba10(char*, uint32_t, uint32_t, uint32_t);
extern char DAT_142d241f8[];
extern char DAT_142d24438[];

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* FUN_140ba2e10(char* arg0)
{
    FUN_140b178e0(arg0, 2);
    *reinterpret_cast<char**>(arg0) = DAT_142d241f8;
    *reinterpret_cast<char**>((arg0 + 0x10)) = DAT_142d24438;
    FUN_140beba10((arg0 + 0x810), 0, 0, 0);
    *reinterpret_cast<uint8_t*>((arg0 + 0x848)) = 0x0;
    return arg0;
}
}   // namespace f4m_140ba2e10

// @f4 0x140ba2e70
namespace f4m_140ba2e70 {
struct Object;

struct Member810_Object
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x8];
	void** pVtable10;
	char pad18[0x2e0];
	unsigned __int64 u2f8;
	char pad300[0x510];
	Member810_Object k810;
};

extern unsigned __int64 DAT_145ac64f0;
extern unsigned __int64 DAT_145aa4388;
extern void* DAT_142d241f8[];
extern void* DAT_142d24438[];
void FUN_1403fc730(unsigned __int64);
void FUN_140d5e930(unsigned __int64, unsigned __int64, unsigned int, unsigned int, unsigned char, unsigned char);
void FUN_140bebc50(void*);
void FUN_140b17b00(Object*);

void FUN_140ba2e70(Object* apThis)
{
	apThis->pVtable = DAT_142d241f8;
	apThis->pVtable10 = DAT_142d24438;
	FUN_1403fc730(apThis->u2f8);
	unsigned __int64 v0 = apThis->u2f8;
	FUN_140d5e930(DAT_145ac64f0, v0, 0, 0, 0, 0);
	FUN_1403fc730(DAT_145aa4388);
	FUN_140bebc50(&apThis->k810);
	FUN_140b17b00(apThis);
}
}   // namespace f4m_140ba2e70

// @f4 0x140ba2ef0
namespace f4m_140ba2ef0 {
enum EQUIP_TYPE { EQUIP_TYPE_NONE, EQUIP_TYPE_EQUIPPED };
namespace BSContainer {
    enum ForEachResult { kStop, kContinue };
}

class BGSInventoryItem {
public:
    struct Stack {
        char header[16];
        Stack* nextStack;
        void* extra;
        unsigned count;
        unsigned short flags;

        enum Flag { kPowerArmorEquipped = 5 };
        bool IsFlagSet(Flag flag) const { return (flags >> flag) & 1; }
    };
    void* object;
    Stack* stackData;

    template<class Visitor>
    void ForEachStack(Visitor& visit) const {
        using namespace BSContainer;
        unsigned index = 0;
        ForEachResult result = kContinue;
        for (Stack* stack = stackData; result == kContinue && stack; stack = stack->nextStack)
            result = visit(*stack, index++);
    }
};

class BGSInventoryInterface {
public:
    const BGSInventoryItem* RequestInventoryItem(const unsigned& handle) const;
};
extern BGSInventoryInterface* DAT_1458d4980;

template <class T, unsigned Capacity>
struct SmallArrayStorage {
    unsigned capacityAndFlags;
    union { T local[Capacity]; T* heap; };
};

template <class T, unsigned Capacity>
struct BSTSmallArray : SmallArrayStorage<T, Capacity>, BSTArrayBase {
    const T& operator[](unsigned index) const {
        return (this->capacityAndFlags & 0x80000000u ? this->local : this->heap)[index];
    }
};

class InventoryUserUIInterfaceEntry {
public:
    unsigned hInvHandle;
    BSTSmallArray<unsigned short, 4> usStackIndexA;

    template<class Visitor>
    struct SelectedStacks {
        const InventoryUserUIInterfaceEntry& entry;
        const Visitor& visit;
        unsigned selectedIndex;
        BSContainer::ForEachResult operator()(const BGSInventoryItem::Stack& stack, unsigned index) {
            using namespace BSContainer;
            ForEachResult result = kContinue;
            if (entry.usStackIndexA[selectedIndex] == index) {
                result = visit(stack);
                ++selectedIndex;
                if (result == kContinue && selectedIndex == entry.usStackIndexA.size)
                    result = kStop;
            }
            return result;
        }
    };

    template<class Visitor>
    void ForEachEntryStack(const Visitor& visit) const {
        const BGSInventoryItem* item = DAT_1458d4980->RequestInventoryItem(hInvHandle);
        if (item) {
            SelectedStacks<Visitor> selected = { *this, visit, 0 };
            item->ForEachStack(selected);
        }
    }
};

class PowerArmorModMenu {
public:
    virtual EQUIP_TYPE GetInventoryEntryEquipState(const InventoryUserUIInterfaceEntry& arEntry) const;
};

struct CheckEquipped {
    bool& equipped;
    BSContainer::ForEachResult operator()(const BGSInventoryItem::Stack& stack) const {
        if (stack.IsFlagSet(BGSInventoryItem::Stack::kPowerArmorEquipped)) equipped = true;
        return equipped ? BSContainer::kStop : BSContainer::kContinue;
    }
};

// src: PC_PDB_2019 0x140ba2ef0
EQUIP_TYPE PowerArmorModMenu::GetInventoryEntryEquipState(const InventoryUserUIInterfaceEntry& arEntry) const {
    bool bequipped = false;
    CheckEquipped visitor = { bequipped };
    arEntry.ForEachEntryStack(visitor);
    return bequipped ? EQUIP_TYPE_EQUIPPED : EQUIP_TYPE_NONE;
}
}   // namespace f4m_140ba2ef0

// @f4 0x140ba2fb0
namespace f4m_140ba2fb0 {
// src: REASONED sets the field to the observed constant.
void SetByteAt2F0To0(uint8_t* fields) {
    fields[752] = 0x0;
}
}   // namespace f4m_140ba2fb0

// @f4 0x140ba2fc0
namespace f4m_140ba2fc0 {
class BSReadWriteLock {
public:
  void LockForRead() throw();
  void UnlockRead() throw();
  unsigned writer, lock;
};
struct ReadGuard {
  BSReadWriteLock *pLock;
  ReadGuard(BSReadWriteLock &lock) : pLock(&lock) { lock.LockForRead(); }
  ~ReadGuard() {
    if (pLock)
      pLock->UnlockRead();
  }
};
class BGSInventoryItem {
public:
  class Stack {
  public:
    char stackState[0x24];
    unsigned short usFlags;
    bool Test(unsigned n) const { return ((usFlags >> n) & 1) != 0; }
  };
  class StackDataCompareFunctor {
  public:
    virtual bool CompareData(const Stack &arStack) = 0;
    virtual bool UseDefaultStackIfNoMatch() const { return false; }
  };

  class CheckStackIDFunctor : public StackDataCompareFunctor {
  public:
    CheckStackIDFunctor(uint32_t auiTargetIndex)
        : uiTargetIndex(auiTargetIndex) {}
    virtual bool CompareData(const Stack &) { return uiTargetIndex-- == 0; }

    uint32_t uiTargetIndex;
  };

  class StackDataWriteFunctor {
  public:
    virtual void WriteDataImpl(TESBoundObject &arBaseObj, Stack &arStack) = 0;

    bool bShouldSplitStacks;
    bool bTransferEquippedToSplitStack;
  };

  class SetHealthFunctor : public StackDataWriteFunctor {
  public:
    SetHealthFunctor(float health) : fHealth(health) {
      bShouldSplitStacks = true;
      bTransferEquippedToSplitStack = true;
    }
    virtual void WriteDataImpl(TESBoundObject &, Stack &);
    float fHealth;
  };
  const Stack *GetStackAt(unsigned) const;
  static BGSInventoryItem &GetScratchItem();
  TESBoundObject *pObject;
  Stack *spStackData;
};
class BGSInventoryList {
public:
  static bool StandardObjectCompareCallbackFn(TESBoundObject *,
                                              TESBoundObject *);
  char events[0x58];
  struct ItemArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    struct IteratorBase {};
    struct Iterator : IteratorBase {
      BGSInventoryItem *cursor;
      explicit Iterator(BGSInventoryItem *p) : cursor(p) {}
      BGSInventoryItem &operator*() const { return *cursor; }
      bool operator!=(const Iterator &other) const {
        return cursor != other.cursor;
      }
      void operator++() { ++cursor; }
    };
    Iterator begin() {
      return Iterator(empty() ? 0 : static_cast<BGSInventoryItem *>(data));
    }
    Iterator end() {
      return Iterator(empty() ? 0
                              : static_cast<BGSInventoryItem *>(data) + size);
    }
  } DataA;
  float fCachedWeight;
  unsigned hOwner;
  BSReadWriteLock RWLock;
};
class TESObjectREFR : public TESForm {
public:
  char referenceState[0xf8 - sizeof(TESForm)];
  BGSInventoryList *pInventoryList;
};
class TESContainer;
class BGSSoundDescriptorForm;
class BGSInventoryInterface;
extern BGSInventoryInterface *DAT_1458d4980;
extern TESObjectREFR *DAT_145aa4388;
extern BGSSoundDescriptorForm *DAT_1458d3160;
struct InventoryUserUIInterfaceEntry {
  unsigned handle, owner;
  unsigned capacity;
  union StackIDs {
    unsigned short local[4];
    unsigned short *remote;
  } stackIDs;
  unsigned size;
  unsigned FirstStack() const {
    return ((capacity & 0x80000000) ? stackIDs.local : stackIDs.remote)[0];
  }
};
extern InventoryUserUIInterfaceEntry DAT_145a66bb0;
extern bool FUN_1420b1d20(void *, void *, void *, const char *, void *, size_t,
                          bool);
struct MenuValue {
  void *objectInterface;
  unsigned type;
  void *data;
  void Invoke(const char *name) {
    FUN_1420b1d20(objectInterface, data, 0, name, 0, 0, (type & 0x8f) == 10);
  }
};
class ExamineMenu;
class WorkbenchMenuBase {
public:
  virtual void BuildConfirmed(bool);

protected:
  void UpdateOptimizedAutoBuildInv();
};
struct MenuMethods {
  void (*beforeRefresh[42])();
  void (*Refresh)(ExamineMenu *);
  void (*beforePreview[3])();
  void (*UpdateItemCard)(ExamineMenu *, bool);
  void (*UpdateItemList)(ExamineMenu *, int);
};
class ExamineMenu : public WorkbenchMenuBase {
public:
protected:
  int GetSelectedIndex() const;
  void ConsumeSelectedItems(bool, const BGSSoundDescriptorForm *);

public:
  virtual void BuildConfirmed(bool);
  char menuState[0x20 - 8];
  MenuValue root;
  char craftingState[0x2f0 - 0x38];
  bool bRepairing;
  TESObjectREFR *spWorkbenchRef;
  char inventoryInterface[0x3d0 - 0x300];
  struct : BSTArrayHeapAllocator, BSTArrayBase {
  } items;
  bool invalid;
  char selectionState[0x488 - 0x3e9];
  MenuValue ItemList;
};
class PowerArmorModMenu : public ExamineMenu {
  char previewState[0x810 - sizeof(ExamineMenu)];
  struct {
    TESBoundObject *pObj;
    const class BGSConstructibleObject *pRecipe;
  } RepairData;

protected:
  virtual void BuildConfirmed(bool);
};
extern const BGSInventoryItem *FUN_1401a3650(const BGSInventoryInterface *,
                                             const unsigned &);
extern TESContainer *FUN_1404011f0(const TESObjectREFR *);
struct FindEquippedItem {
  const BGSInventoryItem *const &selected;
  const BGSInventoryItem *&equipped;
  bool operator()(const BGSInventoryItem &entry) const {
    if (entry.pObject == selected->pObject)
      equipped = &entry;
    return !equipped;
  }
};
struct FindContainerItem {
  BGSInventoryItem &scratch;
  FindEquippedItem &find;
};
extern void FUN_140ba66a0(TESContainer *, const FindContainerItem &);
typedef bool (*CompareObjects)(TESBoundObject *, TESBoundObject *);
extern void FUN_1403fb430(TESObjectREFR *, TESBoundObject *, void *, void *,
                          CompareObjects, bool);

// src: PC_PDB_2019 0x140ba2fc0
void PowerArmorModMenu::BuildConfirmed(bool) {
  int selected = GetSelectedIndex();
  InventoryUserUIInterfaceEntry &entry =
      (!invalid && selected >= 0 && unsigned(selected) < items.size)
          ? static_cast<InventoryUserUIInterfaceEntry *>(
                items.data)[unsigned(selected)]
          : DAT_145a66bb0;
  const BGSInventoryItem *pitem = FUN_1401a3650(DAT_1458d4980, entry.handle);
  if (pitem) {
    const BGSInventoryItem *pequippedItem = 0;
    bool equipped = false;
    if (pitem->GetStackAt(entry.FirstStack())->Test(5)) {
      equipped = true;
      FindEquippedItem find = {pitem, pequippedItem};
      if (BGSInventoryList *inventory = spWorkbenchRef->pInventoryList) {
        ReadGuard guard(inventory->RWLock);
        for (BGSInventoryItem &entry : inventory->DataA)
          if (!find(entry))
            break;

      } else if (TESContainer *container = FUN_1404011f0(spWorkbenchRef)) {
        FindContainerItem visit = {BGSInventoryItem::GetScratchItem(), find};
        FUN_140ba66a0(container, visit);
      }
    }
    if (bRepairing) {
      BGSInventoryItem::CheckStackIDFunctor findStackFunctor(
          entry.FirstStack());
      BGSInventoryItem::SetHealthFunctor setHealthFunctor(1.0f);
      FUN_1403fb430(DAT_145aa4388, pitem->pObject, &findStackFunctor,
                    &setHealthFunctor,
                    BGSInventoryList::StandardObjectCompareCallbackFn, false);
      if (pequippedItem) {
        BGSInventoryItem::CheckStackIDFunctor findEquippedStackFunctor(0);
        FUN_1403fb430(spWorkbenchRef, pitem->pObject, &findEquippedStackFunctor,
                      &setHealthFunctor,
                      BGSInventoryList::StandardObjectCompareCallbackFn, false);
      }
      ConsumeSelectedItems(true, DAT_1458d3160);
      UpdateOptimizedAutoBuildInv();
      (*reinterpret_cast<MenuMethods **>(this))
          ->UpdateItemList(this, GetSelectedIndex());
      ItemList.Invoke("RefreshList");
      (*reinterpret_cast<MenuMethods **>(this))->Refresh(this);
      (*reinterpret_cast<MenuMethods **>(this))->UpdateItemCard(this, false);
      bRepairing = false;
      RepairData.pRecipe = 0;
      root.Invoke("UpdateButtons");
    } else {
      ExamineMenu::BuildConfirmed(equipped);
    }
  }
}
}   // namespace f4m_140ba2fc0
