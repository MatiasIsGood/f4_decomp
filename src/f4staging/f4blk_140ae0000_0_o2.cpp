// src/f4staging/f4blk_140ae0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>

// @f4 0x140ae0090
namespace f4m_140ae0090 {
struct Object;

struct Memberf8_Object
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x48];
	void** pVtable50;
	char pad58[0xa0];
	Memberf8_Object kf8;
};

extern void* DAT_142d19ee8[];
extern void* DAT_142d19f38[];
unsigned __int64 FUN_140a4fbd0();
void FUN_140a22a70(Object*, unsigned __int64, unsigned __int64, unsigned __int64);
void FUN_140ae0560(void*);

Object* FUN_140ae0090(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2)
{
	unsigned __int64 r0 = FUN_140a4fbd0();
	unsigned __int64 v0 = r0;
	FUN_140a22a70(apThis, auiArg1, auiArg2, v0);
	apThis->pVtable = DAT_142d19ee8;
	apThis->pVtable50 = DAT_142d19f38;
	FUN_140ae0560(&apThis->kf8);
	return apThis;
}
}   // namespace f4m_140ae0090

// @f4 0x140ae0240
namespace f4m_140ae0240 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void FUN_140006a20(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140ae0240(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006a20(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140ae0240

// @f4 0x140ae02c0
namespace f4m_140ae02c0 {
extern unsigned __int64 DAT_1438ccfd8;  // pinstanceS

void FUN_140006840(__int64, __int64, int);  // Streamer<...>::RescheduleEntry

// lambda operator(): reschedule the entry held by the handle, then report handled=false.  // src: PDB 1.10.155
char FUN_140ae02c0(const unsigned int* aHandle, __int64* entrySlot)
{
    __int64 entry = *entrySlot;
    if (entry)
        FUN_140006840((__int64)DAT_1438ccfd8 + 0x200, entry, *aHandle);
    return 0;
}
}   // namespace f4m_140ae02c0

// @f4 0x140ae0350
namespace f4m_140ae0350 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140ae0350(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140ae0350

// @f4 0x140ae03a0
namespace f4m_140ae03a0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140ae03a0(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140ae03a0

// @f4 0x140ae0420
namespace f4m_140ae0420 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140ae0420(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140ae0420

// @f4 0x140ae0440
namespace f4m_140ae0440 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool FUN_140ae0440(void* object) {
    FUN_140004050(DAT_1438ccfd8, object);
    return true;
}
}   // namespace f4m_140ae0440

// @f4 0x140ae0470
namespace f4m_140ae0470 {
struct Pool;
struct Item;

struct Part {
    char unknown000[1];
};

// An object whose working part sits at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part part;
};

extern Owner* DAT_145a64bf8;
extern Owner* DAT_1458cec18;
extern Pool DAT_145a64d30;
Owner* FUN_140a6b9b0(Pool* pool, Part* part);
void FUN_140ae09e0(Part* part, Item* item);

// Creates the global on first use, then hands it the item.
void FUN_140ae0470(Item* item)
{
    if (!DAT_145a64bf8)
        DAT_145a64bf8 = FUN_140a6b9b0(&DAT_145a64d30, &DAT_1458cec18->part);
    FUN_140ae09e0(&DAT_145a64bf8->part, item);
}
}   // namespace f4m_140ae0470

// @f4 0x140ae0560
namespace f4m_140ae0560 {
// vtable of BSTValueEventSink<HUDTutorialTextEvent> (src: RTTI)
extern const void* const DAT_142d19ed0[];

// The sink's vtable slot.  src: RTTI (stored first by the constructor)
struct SinkVtableSlot140ae0560 {
    const void* const* vtable;
    SinkVtableSlot140ae0560() : vtable(DAT_142d19ed0) {}
};

// A false-initialised flag byte.  src: reasoned
struct SinkFlag140ae0560 {
    bool value;
    SinkFlag140ae0560() : value(false) {}
};

// Spin lock of the sink: two words zeroed by its constructor.  src: shared BSSpinLock layout
struct SinkLock140ae0560 {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;
    SinkLock140ae0560() : owningThread(0), lockCount(0) {}
};

// BSTValueEventSink<HUDTutorialTextEvent>: an event sink that keeps the last value it was sent.  src: RTTI
class BSTValueEventSink_HUDTutorialTextEvent {
public: // members
    BSTValueEventSink_HUDTutorialTextEvent();

    SinkVtableSlot140ae0560 vtable;
    uint8_t value[8];
    SinkFlag140ae0560 hasValue;
    uint8_t pad11[7];
    SinkFlag140ae0560 pending;
    uint8_t pad19[7];
    SinkLock140ae0560 lock;
};

// the value event source and the value request source this sink registers with, created on first use
extern char* DAT_145a64c28;
extern char* DAT_145a64bf8;
extern uint8_t DAT_145a64fd0[];
extern uint8_t DAT_145a64d30[];
extern char* DAT_1458cec18;
char* FUN_140a6bdd0(void* storage, void* heap);
char* FUN_140a6b9b0(void* storage, void* heap);
// register the sink with the event source; queue the sink for the current value
void FUN_140ae0dc0(void* source, BSTValueEventSink_HUDTutorialTextEvent* sink);
void FUN_140ae09e0(void* source, BSTValueEventSink_HUDTutorialTextEvent** sink);

// src: RTTI: constructor of BSTValueEventSink<HUDTutorialTextEvent> (registers with the value event source)
BSTValueEventSink_HUDTutorialTextEvent::BSTValueEventSink_HUDTutorialTextEvent()
{
    char* source = DAT_145a64c28;
    if (!source) {
        source = FUN_140a6bdd0(DAT_145a64fd0, DAT_1458cec18 + 0x10);
        DAT_145a64c28 = source;
    }
    FUN_140ae0dc0(source + 0x10, this);
    BSTValueEventSink_HUDTutorialTextEvent* self = this;
    char* requests = DAT_145a64bf8;
    if (!requests) {
        requests = FUN_140a6b9b0(DAT_145a64d30, DAT_1458cec18 + 0x10);
        DAT_145a64bf8 = requests;
    }
    FUN_140ae09e0(requests + 0x10, &self);
}
}   // namespace f4m_140ae0560

// @f4 0x140ae0620
namespace f4m_140ae0620 {
// src: reasoned name. An optional 0x8-byte value (flag at +0x8) followed by a byte at +0x10.
struct OptionalWithByte_8_10 {
    char value[0x8];      // 00
    bool present;           // 8
    char unk9[0x7];  // 9
    uint8_t trailing;       // 10
};

void FUN_141b41d70(OptionalWithByte_8_10* optional, const OptionalWithByte_8_10* other);  // copy-constructs the value

// src: reasoned name (one instance of a copy constructor, written out as a free function). Copies the optional
// value when the other has one, then the trailing byte; returns the copy.
OptionalWithByte_8_10* FUN_140ae0620(OptionalWithByte_8_10* optional, const OptionalWithByte_8_10* other)
{
    optional->present = false;
    if (other->present) {
        FUN_141b41d70(optional, other);
        optional->present = true;
    }
    optional->trailing = other->trailing;
    return optional;
}
}   // namespace f4m_140ae0620

// @f4 0x140ae06a0
namespace f4m_140ae06a0 {
// src: RTTI (.?AVHUDTutorialTextEvent@@), seen only as the 0x8 bytes the sink keeps a copy of.
class HUDTutorialTextEvent;
void FUN_141b41e60(HUDTutorialTextEvent* value) throw();  // destroys the value's name

class HUDTutorialTextEvent {
public:
    ~HUDTutorialTextEvent() { FUN_141b41e60(this); }

    void* name;  // 00
};

// src: RTTI (.?AV?$BSTEventSink@VHUDTutorialTextEvent@@@@)
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual uint32_t ProcessEvent(const Event& event, void* source) = 0;
};

class ValueEventSourceOfHUDTutorialTextEvent;
extern ValueEventSourceOfHUDTutorialTextEvent* DAT_145a64c28;  // the global source of the value, when it exists

void FUN_140ae0f70(void* sinks, void* sink) throw();  // removes the sink

// src: reasoned name. A value that may be absent.
template <class T>
struct OptionalValue {
    ~OptionalValue()
    {
        if (present) {
            reinterpret_cast<T*>(storage)->~T();
            present = false;
        }
    }

    char storage[sizeof(T)];
    bool present;
};

// src: RTTI (.?AV?$BSTValueEventSink@VHUDTutorialTextEvent@@@@)
template <class Event>
class BSTValueEventSink : public BSTEventSink<Event> {
public:
    virtual ~BSTValueEventSink()
    {
        if (DAT_145a64c28) {
            FUN_140ae0f70(reinterpret_cast<char*>(DAT_145a64c28) + 0x10, this);
        }
    }
    virtual uint32_t ProcessEvent(const Event& event, void* source);

    OptionalValue<Event> value;  // 08
};

// src: RTTI (BSTValueEventSink<HUDTutorialTextEvent>'s destructor, written out as a free function). Leaves the
// global source, destroys the kept value when present, then restores the BSTEventSink vtable.
void FUN_140ae06a0(BSTValueEventSink<HUDTutorialTextEvent>* sink)
{
    sink->BSTValueEventSink<HUDTutorialTextEvent>::~BSTValueEventSink();
}
}   // namespace f4m_140ae06a0

// @f4 0x140ae0700
namespace f4m_140ae0700 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    uint8_t unk08;
};

void FUN_141b41e60(NiAVObject* object);

void FUN_140ae0700(NiAVObject* apArg1)
{
    if (apArg1->unk08 != 0) {
        FUN_141b41e60(apArg1);
        apArg1->unk08 = 0;
    }
}
}   // namespace f4m_140ae0700

// @f4 0x140ae0720
namespace f4m_140ae0720 {
// Destructor of a record holding a value event sink for HUDTutorialTextEvent (+0xf8) after another part (+0, destroyed by
// FUN_140a04fa0). The sink unregisters from the global HUDTutorialTextEvent source (DAT_145a64c28, sink list at +0x10,
// FUN_140ae0f70) and drops its stored value. Record name unknown.
// src: RTTI (BSTEventSink<HUDTutorialTextEvent>, BSTValueEventSink<HUDTutorialTextEvent>)

// src: symbol map (~BSFixedString is bound)
class BSFixedString
{
public:
    ~BSFixedString() throw();

    const char* data;
};

// src: RTTI (HUDTutorialTextEvent)
class HUDTutorialTextEvent
{
public:
    BSFixedString text;
};

struct EventSource140ae0720
{
    char unk00[0x10];
    char sinks[8];   // 10
};

extern EventSource140ae0720* DAT_145a64c28;   // the HUDTutorialTextEvent source
void FUN_140ae0f70(void* sinks, void* sink) throw();   // removes a sink

// src: RTTI (BSTEventSink<T>)
template <class T>
class BSTEventSink
{
public:
    virtual ~BSTEventSink() {}
    virtual int ProcessEvent(const T& event, void* source) = 0;
};

// src: modding community (BSTOptional<T>)
template <class T>
struct BSTOptional
{
    ~BSTOptional()
    {
        if (hasValue) {
            ((T*)storage)->~T();
            hasValue = false;
        }
    }

    union
    {
        char storage[sizeof(T)];
        void* alignment;
    };
    bool hasValue;
};

// src: RTTI (BSTValueEventSink<T>)
template <class T>
class BSTValueEventSink : public BSTEventSink<T>
{
public:
    virtual ~BSTValueEventSink()
    {
        EventSource140ae0720* source = DAT_145a64c28;
        if (source)
            FUN_140ae0f70(source->sinks, this);
    }
    virtual int ProcessEvent(const T& event, void* source);

    BSTOptional<T> optionalValue;   // 08
};

struct FirstPart140ae0720
{
    ~FirstPart140ae0720() throw() { FUN_140a04fa0(); }
    void FUN_140a04fa0() throw();

    char unk00[0xf8];
};

struct Record140ae0720
{
    ~Record140ae0720();

    FirstPart140ae0720 first;                        // 00
    BSTValueEventSink<HUDTutorialTextEvent> tutorialSink;   // f8
};

Record140ae0720::~Record140ae0720()
{
}
}   // namespace f4m_140ae0720

// @f4 0x140ae07d0
namespace f4m_140ae07d0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

class HUDTutorialTextEvent;

// src: RTTI (BSTEventSink<HUDTutorialTextEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* FUN_140ae07d0(unsigned int flags);
};

template <>
void* BSTEventSink<HUDTutorialTextEvent>::FUN_140ae07d0(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140ae07d0

// @f4 0x140ae08c0
namespace f4m_140ae08c0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140ae0720(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140ae08c0(void* apArg1, int apArg2)
{
    FUN_140ae0720(apArg1, apArg2);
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
}   // namespace f4m_140ae08c0

// @f4 0x140ae09e0
namespace f4m_140ae09e0 {
void FUN_1400244d0(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140ae09e0Functor {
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
        Unknown140ae09e0Functor functor;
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

class UnknownEvent140ae09e0;
class Unknown140ae09e0;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140ae09e0 {
public:
    virtual ~UnknownSink140ae09e0();
    virtual int ProcessEvent(const UnknownEvent140ae09e0* event, Unknown140ae09e0* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140ae09e0 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140ae09e0*> sinks;
    BSTArray<UnknownSink140ae09e0*> pendingRegisters;
    BSTArray<UnknownSink140ae09e0*> pendingUnregisters;
    int8_t notifying;

    void FUN_140ae09e0(const UnknownEvent140ae09e0* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140ae09e0::FUN_140ae09e0(const UnknownEvent140ae09e0* event)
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
}   // namespace f4m_140ae09e0

// @f4 0x140ae0ce0
namespace f4m_140ae0ce0 {
void FUN_1400244d0(BSSpinLock* lock, uint32_t pauseAttempts);  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { FUN_1400244d0(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// src: reasoned name. An optional BSFixedString value: the string and whether there is one.
struct OptionalOneString {
    void* string;   // 00 (a BSFixedString)
    bool present;   // 08
    char pad09[7];  // 09
};

// src: reasoned name. A value-event sink holding one optional string, seen as its fields.
struct OneStringSinkFields {
    void* vtable;             // 00
    OptionalOneString value;  // 08
    bool changed;             // 18
    char pad19[7];            // 19
    BSSpinLock lock;          // 20
};

void FUN_141b41ed0(void* string, const void* other) throw();  // the string's assignment
void FUN_141b41d70(void* string, const void* other) throw();  // the string's copy constructor
void FUN_141b41e60(void* string) throw();                     // the string's destructor

// src: reasoned name (one instance of the BSTValueEventSink<Event> template; which event is not recorded where it
// can be read). Under the lock, takes the value sent (or forgets the held one when the event has none) and marks
// it changed.
void FUN_140ae0ce0(OneStringSinkFields* sink, const OptionalOneString* event)
{
    BSAutoSpinLock locker(&sink->lock);
    OptionalOneString* held = &sink->value;
    if (event != held) {
        if (event->present) {
            if (held->present) {
                FUN_141b41ed0(held, event);
            } else {
                FUN_141b41d70(held, event);
                held->present = true;
            }
        } else if (held->present) {
            FUN_141b41e60(held);
            held->present = false;
        }
    }
    sink->changed = true;
}
}   // namespace f4m_140ae0ce0

// @f4 0x140ae0d80
namespace f4m_140ae0d80 {
void FUN_140ae0ce0();

int FUN_140ae0d80()
{
    FUN_140ae0ce0();
    return 0;
}
}   // namespace f4m_140ae0d80

// @f4 0x140ae0dc0
namespace f4m_140ae0dc0 {
extern "C" void FUN_1400244d0(BSSpinLock* lock, const char* name);

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    FUN_1400244d0(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    long count = static_cast<long>(lock.lockCount);
    if (count - 1 == 0) {
        lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock.lockCount, 0, count);
    } else {
        _InterlockedDecrement((long*)&lock.lockCount);
    }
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
    void FUN_140ae0dc0(BSTEventSink* sink);
};

void BSTEventSource::FUN_140ae0dc0(BSTEventSink* sink) {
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
}   // namespace f4m_140ae0dc0

// @f4 0x140ae0f70
namespace f4m_140ae0f70 {
extern "C" {
void FUN_1400244d0(BSSpinLock* lock, const char* name);
void FUN_140a74ba0(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    FUN_1400244d0(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    long count = static_cast<long>(lock.lockCount);
    if (count - 1 == 0) {
        lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock.lockCount, 0, count);
    } else {
        _InterlockedDecrement((long*)&lock.lockCount);
    }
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
    void FUN_140ae0f70(BSTEventSink* sink);
};

void BSTEventSource::FUN_140ae0f70(BSTEventSink* sink) {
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
            FUN_140a74ba0(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_140ae0f70
