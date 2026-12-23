// src/f4staging/f4blk_140a70000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x140a78160
namespace f4m_140a78160 {
// src: reasoned name. A string followed by plain fields.
struct NamedRecord8_3B {
    void* name;      // 00  string
    void* value;     // 08
    uint8_t flag0;   // 10
    uint8_t flag1;   // 11
    uint8_t flag2;   // 12
};

void FUN_141b41d70(void* string, const void* other);  // copies the string

// src: reasoned name (one instance of a copy constructor, written out as a free function). Copies the string with
// 0x141b41d70 and the plain fields one by one; returns the copy.
NamedRecord8_3B* FUN_140a78160(NamedRecord8_3B* record, const NamedRecord8_3B* other)
{
    FUN_141b41d70(&record->name, &other->name);
    record->value = other->value;
    record->flag0 = other->flag0;
    record->flag1 = other->flag1;
    record->flag2 = other->flag2;
    return record;
}
}   // namespace f4m_140a78160

// @f4 0x140a781c0
namespace f4m_140a781c0 {
struct BSTEventSinkBSTValueRequestEventHUDPerkVaultBoySwfDisplayEvent;  // BSTEventSink<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent>>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventHUDPerkVaultBoySwfDisplayEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140a781c0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSTValueRequestEventHUDPerkVaultBoySwfDisplayEventPtrArray::FUN_140a781c0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140a781c0

// @f4 0x140a78200
namespace f4m_140a78200 {
struct BSTEventSinkBSTValueRequestEventShowingPerkVaultBoyState;  // BSTEventSink<BSTValueRequestEvent<ShowingPerkVaultBoyState>>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingPerkVaultBoyState>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventShowingPerkVaultBoyStatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140a78200();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSTValueRequestEventShowingPerkVaultBoyStatePtrArray::FUN_140a78200()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140a78200

// @f4 0x140a78240
namespace f4m_140a78240 {
struct BSTEventSinkHUDPerkVaultBoySwfDisplayEvent;  // BSTEventSink<HUDPerkVaultBoySwfDisplayEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<HUDPerkVaultBoySwfDisplayEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDPerkVaultBoySwfDisplayEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140a78240();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkHUDPerkVaultBoySwfDisplayEventPtrArray::FUN_140a78240()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140a78240

// @f4 0x140a78280
namespace f4m_140a78280 {
struct BSTEventSinkShowingPerkVaultBoyState;  // BSTEventSink<ShowingPerkVaultBoyState>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<ShowingPerkVaultBoyState>*, BSTArrayHeapAllocator>
struct BSTEventSinkShowingPerkVaultBoyStatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140a78280();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkShowingPerkVaultBoyStatePtrArray::FUN_140a78280()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140a78280

// @f4 0x140a78320
namespace f4m_140a78320 {
extern "C" void FUN_141b10fc0(void *base);
extern "C" void FUN_141b11250(void *allocator);

struct ArrayStub
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ObjectStub
{
    void *unk00;
    ArrayStub first;
    ArrayStub second;
    ArrayStub third;

    // src: reasoned name - releases and reinitialises the three array members from last to first.
    void FUN_140a78320();
};

static void DestroyOne(ArrayStub *array)
{
    if (array->allocator.data != 0) {
        array->allocator.Deallocate();
        array->base.size = 0;
    }

    FUN_141b10fc0(&array->base);
    FUN_141b11250(&array->allocator);
}

void ObjectStub::FUN_140a78320()
{
    DestroyOne(&this->third);
    DestroyOne(&this->second);
    DestroyOne(&this->first);
}
}   // namespace f4m_140a78320

// @f4 0x140a783c0
namespace f4m_140a783c0 {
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
void FUN_140a783c0(Object* object) {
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
}   // namespace f4m_140a783c0

// @f4 0x140a78460
namespace f4m_140a78460 {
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
void FUN_140a78460(Object* object) {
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
}   // namespace f4m_140a78460

// @f4 0x140a78500
namespace f4m_140a78500 {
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
void FUN_140a78500(Object* object) {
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
}   // namespace f4m_140a78500

// @f4 0x140a785b0
namespace f4m_140a785b0 {
class NiAVObject {
public:
    uint8_t pad0[0x18];
    uint8_t unk18;
};

void FUN_141b41e60(NiAVObject* object);

void FUN_140a785b0(NiAVObject* apArg1)
{
    if (apArg1->unk18 != 0) {
        FUN_141b41e60(apArg1);
        apArg1->unk18 = 0;
    }
}
}   // namespace f4m_140a785b0

// @f4 0x140a78690
namespace f4m_140a78690 {
template <class Event> class BSTEventSource;

// src: RTTI (BSTEventSink<Event>): receives events of one type.
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual uint32_t ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

// src: reasoned name. The singleton that sends a value event (its event source is at +0x10).
template <class Event>
class BSTValueEventSourceSingleton {
public:
    char unk00[0x10];
    char eventSource[8];  // 10
};

// src: RTTI (BSTValueEventSink<Event>, a BSTEventSink<Event>): a sink that keeps the latest value it was sent and
// takes itself off the value source when destroyed (the destructor is specialized per event below).
template <class Event>
class BSTValueEventSink : public BSTEventSink<Event> {
public:
    ~BSTValueEventSink();
    uint32_t ProcessEvent(const Event& event, BSTEventSource<Event>* source);

    Event value;    // 08
    bool hasValue;  // 09
};

// src: RTTI (HUDPerkVaultBoySwfDisplayEvent): the event, seen only as its 0x18 bytes.
class HUDPerkVaultBoySwfDisplayEvent {
public:
    char unk[0x18];
};

extern BSTValueEventSourceSingleton<HUDPerkVaultBoySwfDisplayEvent>* DAT_145a65198;  // the event's value source

void FUN_140a7a9e0(void* eventSource, void* sink) throw();  // removes the sink from the event source
void FUN_141b41e60(HUDPerkVaultBoySwfDisplayEvent* value) throw();  // destroys the value

// src: reasoned name. Destroys a sink's kept value, when there is one, as it goes out of scope.
struct KeptValueRelease_HUDPerkVaultBoySwfDisplayEvent {
    ~KeptValueRelease_HUDPerkVaultBoySwfDisplayEvent()
    {
        if (*present) {
            FUN_141b41e60(value);
            *present = false;
        }
    }

    HUDPerkVaultBoySwfDisplayEvent* value;
    bool* present;
};

// Takes the sink off the value source; the kept value is destroyed last.
template <>
inline BSTValueEventSink<HUDPerkVaultBoySwfDisplayEvent>::~BSTValueEventSink()
{
    KeptValueRelease_HUDPerkVaultBoySwfDisplayEvent release = { &value, &hasValue };
    if (DAT_145a65198) {
        FUN_140a7a9e0(DAT_145a65198->eventSource, this);
    }
}

// src: RTTI (BSTValueEventSink<HUDPerkVaultBoySwfDisplayEvent>'s destructor, written out as a free function).
void FUN_140a78690(BSTValueEventSink<HUDPerkVaultBoySwfDisplayEvent>* sink)
{
    sink->BSTValueEventSink<HUDPerkVaultBoySwfDisplayEvent>::~BSTValueEventSink();
}
}   // namespace f4m_140a78690

// @f4 0x140a786f0
namespace f4m_140a786f0 {
void FUN_1400244d0(BSSpinLock* lock, uint32_t pauseAttempts) throw();  // BSSpinLock::Lock (spins, then yields)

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

template <class Event> class BSTEventSource;

// src: RTTI (BSTEventSink<Event>): receives events of one type.
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual uint32_t ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

// src: reasoned name. The singleton that sends a value event (its event source is at +0x10).
template <class Event>
class BSTValueEventSourceSingleton {
public:
    char unk00[0x10];
    char eventSource[8];  // 10
};

// src: reasoned name. An optional value of an event: the value and whether there is one; destroying or resetting
// it clears the flag.
template <class Event>
struct OptionalSourceValue {
    ~OptionalSourceValue() { Reset(); }
    void Reset()
    {
        if (present) {
            present = false;
        }
    }

    Event value;   // 00
    bool present;  // 01
};

// src: RTTI (BSTValueRequestEvent<Event>): a request for the current value of an event.
template <class Event>
class BSTValueRequestEvent {
public:
    void* requester;  // 00
};

// src: RTTI (BSTValueEventSource<Event>, a BSTEventSink<BSTValueRequestEvent<Event>>): holds the current value of
// an event under a lock and answers requests for it (the destructor is specialized per event below).
template <class Event>
class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<Event>> {
public:
    ~BSTValueEventSource();
    uint32_t ProcessEvent(const BSTValueRequestEvent<Event>& event, BSTEventSource<BSTValueRequestEvent<Event>>* source);

    OptionalSourceValue<Event> value;  // 08
    char pad0A[2];                     // 0A
    BSSpinLock lock;                   // 0C
};

// src: RTTI (ShowingPerkVaultBoyState): the event; its value is one byte.
class ShowingPerkVaultBoyState {
public:
    uint8_t value;
};

extern BSTValueEventSourceSingleton<BSTValueRequestEvent<ShowingPerkVaultBoyState>>* DAT_145a65190;  // where requests come from

void FUN_140a7a840(void* eventSource, void* sink) throw();                   // removes the sink from the request source
void FUN_140a790f0(BSTValueEventSource<ShowingPerkVaultBoyState>* source) throw();  // sends the (now empty) value

// Stops answering requests, then empties the value and tells the sinks, under the lock.
template <>
__forceinline BSTValueEventSource<ShowingPerkVaultBoyState>::~BSTValueEventSource()
{
    if (DAT_145a65190) {
        FUN_140a7a840(DAT_145a65190->eventSource, this);
    }
    {
        BSAutoSpinLock locker(&lock);
        value.Reset();
        FUN_140a790f0(this);
    }
}

// src: RTTI (BSTValueEventSource<ShowingPerkVaultBoyState>'s destructor, written out as a free function).
void FUN_140a786f0(BSTValueEventSource<ShowingPerkVaultBoyState>* source)
{
    source->BSTValueEventSource<ShowingPerkVaultBoyState>::~BSTValueEventSource();
}
}   // namespace f4m_140a786f0

// @f4 0x140a78780
namespace f4m_140a78780 {
struct RegisteredObject140a78780 { const void* dispatch; void* state; unsigned char cleanupMember; };
void FUN_140a78320(void* member);
extern const char DAT_142c4b900[];
extern void* DAT_145a651a0;

void FUN_140a78780(RegisteredObject140a78780* self)
{
    FUN_140a78320(&self->cleanupMember);
    self->dispatch = DAT_142c4b900;
    DAT_145a651a0 = nullptr;
}
}   // namespace f4m_140a78780

// @f4 0x140a787b0
namespace f4m_140a787b0 {
struct RegisteredObject140a787b0 { const void* dispatch; void* state; unsigned char cleanupMember; };
void FUN_140a783c0(void* member);
extern const char DAT_142c4b900[];
extern void* DAT_145a65190;

void FUN_140a787b0(RegisteredObject140a787b0* self)
{
    FUN_140a783c0(&self->cleanupMember);
    self->dispatch = DAT_142c4b900;
    DAT_145a65190 = nullptr;
}
}   // namespace f4m_140a787b0

// @f4 0x140a787e0
namespace f4m_140a787e0 {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const DAT_142c4b900[];
// The event source's singleton pointer.
extern void* DAT_145a65198;

struct EventSource140a787e0 {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10

    void FUN_140a787e0();
};
// BSTEventSource destructor.
void FUN_140a78460(void* source);

// BSTGlobalEvent::EventSource<...> destructor: destroy the source, become a KillSDMEvent sink, clear the singleton.
void EventSource140a787e0::FUN_140a787e0()
{
    FUN_140a78460(source);
    vftable = DAT_142c4b900;
    DAT_145a65198 = NULL;
}
}   // namespace f4m_140a787e0

// @f4 0x140a78810
namespace f4m_140a78810 {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const DAT_142c4b900[];
// The event source's singleton pointer.
extern void* DAT_145a651a8;

struct EventSource140a78810 {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10

    void FUN_140a78810();
};
// BSTEventSource destructor.
void FUN_140a78500(void* source);

// BSTGlobalEvent::EventSource<...> destructor: destroy the source, become a KillSDMEvent sink, clear the singleton.
void EventSource140a78810::FUN_140a78810()
{
    FUN_140a78500(source);
    vftable = DAT_142c4b900;
    DAT_145a651a8 = NULL;
}
}   // namespace f4m_140a78810

// @f4 0x140a78840
namespace f4m_140a78840 {
class NiAVObject {
public:
    uint8_t pad0[0x18];
    uint8_t unk18;
};

void FUN_141b41e60(NiAVObject* object);

void FUN_140a78840(NiAVObject* apArg1)
{
    if (apArg1->unk18 != 0) {
        FUN_141b41e60(apArg1);
        apArg1->unk18 = 0;
    }
}
}   // namespace f4m_140a78840

// @f4 0x140a78880
namespace f4m_140a78880 {
// src: reasoned name. An optional value (0x18 bytes) with its flag at +0x18.
struct AssignedOptional18 {
    char value[0x18];  // 00
    bool present;        // 18
};

void FUN_140a7a720(AssignedOptional18* optional, const AssignedOptional18* other);  // takes the other's value
void FUN_141b41e60(AssignedOptional18* optional);  // destroys the value

// src: reasoned name (one instance of an optional assignment template, written out). Takes the other's value when it
// has one; otherwise destroys ours and marks the optional empty. Returns it.
AssignedOptional18* FUN_140a78880(AssignedOptional18* optional, const AssignedOptional18* other)
{
    if (other != optional) {
        if (other->present) {
            FUN_140a7a720(optional, other);
        } else if (optional->present) {
            FUN_141b41e60(optional);
            optional->present = false;
        }
    }
    return optional;
}
}   // namespace f4m_140a78880

// @f4 0x140a788c0
namespace f4m_140a788c0 {
// src: reasoned name. A string followed by plain fields.
struct NamedRecord8_3B {
    void* name;      // 00  string
    void* value;     // 08
    uint8_t flag0;   // 10
    uint8_t flag1;   // 11
    uint8_t flag2;   // 12
};

void FUN_141b41ed0(void* string, const void* other);  // copies the string

// src: reasoned name (one instance of a copy constructor, written out as a free function). Copies the string with
// 0x141b41ed0 and the plain fields one by one; returns the copy.
NamedRecord8_3B* FUN_140a788c0(NamedRecord8_3B* record, const NamedRecord8_3B* other)
{
    FUN_141b41ed0(&record->name, &other->name);
    record->value = other->value;
    record->flag0 = other->flag0;
    record->flag1 = other->flag1;
    record->flag2 = other->flag2;
    return record;
}
}   // namespace f4m_140a788c0

// @f4 0x140a789f0
namespace f4m_140a789f0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d17bf8[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_140a789f0(void** self, uint32_t flags) {
    *self = DAT_142d17bf8;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140a789f0

// @f4 0x140a78a40
namespace f4m_140a78a40 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

class HUDPerkVaultBoySwfDisplayEvent;

// src: RTTI (BSTEventSink<HUDPerkVaultBoySwfDisplayEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* FUN_140a78a40(unsigned int flags);
};

template <>
void* BSTEventSink<HUDPerkVaultBoySwfDisplayEvent>::FUN_140a78a40(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140a78a40

// @f4 0x140a78a90
namespace f4m_140a78a90 {
extern const void* const DAT_142d17cc0[];
void FUN_1420f0560(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* allocator, int* initializationState);
void FUN_141b0f2e0(void* allocator, void* storage, bool aligned);

// src: RTTI BSTFunctionOfHUDPerkVaultBoy; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSTFunctionOfHUDPerkVaultBoy(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142d17cc0;
    FUN_1420f0560(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140a78a90

// @f4 0x140a78b90
namespace f4m_140a78b90 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140a786f0(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140a78b90(void* apArg1, int apArg2)
{
    FUN_140a786f0(apArg1, apArg2);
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
}   // namespace f4m_140a78b90

// @f4 0x140a78bf0
namespace f4m_140a78bf0 {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const DAT_142c4b900[];

// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* heap, int* state);
void FUN_141b0f2e0(void* heap, void* block, bool aligned);

// The event source's singleton pointer.
extern void* DAT_145a651a0;

struct EventSource140a78bf0 {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10 (BSTEventSource)

    EventSource140a78bf0* FUN_140a78bf0(uint32_t flags);
};
// BSTEventSource destructor.
void FUN_140a78320(void* source);

// src: RTTI - BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExperienceMeterDisplayEvent> >, virtual function
// slot 0: scalar deleting destructor; clears the singleton.
EventSource140a78bf0* EventSource140a78bf0::FUN_140a78bf0(uint32_t flags)
{
    FUN_140a78320(source);
    vftable = DAT_142c4b900;
    DAT_145a651a0 = NULL;
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_140a78bf0

// @f4 0x140a78c60
namespace f4m_140a78c60 {
extern void* DAT_145a65190;
extern const void* const DAT_142c4b900[];
void FUN_140a783c0(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* allocator, int* initializationState);
void FUN_141b0f2e0(void* allocator, void* storage, bool aligned);

// src: RTTI BSTGlobalEventEventSourceBSTValueRequestEventShowingPerkVaultBoyState; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSTGlobalEventEventSourceBSTValueRequestEventShowingPerkVaultBoyState(void* object, uint32_t flags) {
    FUN_140a783c0(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = DAT_142c4b900;
    DAT_145a65190 = nullptr;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140a78c60

// @f4 0x140a78cd0
namespace f4m_140a78cd0 {
extern void* DAT_145a65198;
extern const void* const DAT_142c4b900[];
void FUN_140a78460(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* allocator, int* initializationState);
void FUN_141b0f2e0(void* allocator, void* storage, bool aligned);

// src: RTTI EventSourceOfHUDPerkVaultBoySwfDisplayEvent; REASONED destroys the object and conditionally releases its storage.
void* DeleteEventSourceOfHUDPerkVaultBoySwfDisplayEvent(void* object, uint32_t flags) {
    FUN_140a78460(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = DAT_142c4b900;
    DAT_145a65198 = nullptr;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140a78cd0

// @f4 0x140a78d40
namespace f4m_140a78d40 {
extern void* DAT_145a651a8;
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
extern char DAT_142c4b900;

void FUN_140a78500(void* registration);
void FUN_141b0f450(void* heap, uint32_t* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t flags);

struct KillSDMEventSink {
    void* vtable;
    uint64_t field_08;
    uint64_t registration;
};

// Deleting destructor: tears down the registration, clears the global
// instance pointer and frees the object when bit 0 of flags is set.
void* FUN_140a78d40(KillSDMEventSink* object, uint32_t flags)
{
    FUN_140a78500(&object->registration);
    object->vtable = &DAT_142c4b900;
    DAT_145a651a8 = 0;
    if ((flags & 1) != 0) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140a78d40

// @f4 0x140a78db0
namespace f4m_140a78db0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140a76600(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140a78db0(void* apArg1, int apArg2)
{
    FUN_140a76600(apArg1, apArg2);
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
}   // namespace f4m_140a78db0

// @f4 0x140a78e10
namespace f4m_140a78e10 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141b41e60(void*, int);

void* FUN_140a78e10(void* apArg1, int apArg2)
{
    FUN_141b41e60(apArg1, apArg2);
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
}   // namespace f4m_140a78e10

// @f4 0x140a78e70
namespace f4m_140a78e70 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_140a78e70(PointerArray* array, void* const& item) {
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
}   // namespace f4m_140a78e70

// @f4 0x140a78ed0
namespace f4m_140a78ed0 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_140a78ed0(PointerArray* array, void* const& item) {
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
}   // namespace f4m_140a78ed0

// @f4 0x140a78f30
namespace f4m_140a78f30 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_140a78f30(PointerArray* array, void* const& item) {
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
}   // namespace f4m_140a78f30

// @f4 0x140a78f90
namespace f4m_140a78f90 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_140a78f90(PointerArray* array, void* const& item) {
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
}   // namespace f4m_140a78f90

// @f4 0x140a78ff0
namespace f4m_140a78ff0 {
struct BSTEventSinkBSTValueRequestEventHUDPerkVaultBoySwfDisplayEvent;  // BSTEventSink<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDPerkVaultBoySwfDisplayEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventHUDPerkVaultBoySwfDisplayEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBSTValueRequestEventHUDPerkVaultBoySwfDisplayEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBSTValueRequestEventHUDPerkVaultBoySwfDisplayEvent*));
}
}   // namespace f4m_140a78ff0
