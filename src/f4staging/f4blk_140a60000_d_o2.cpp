// src/f4staging/f4blk_140a60000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x140a6d020
namespace f4m_140a6d020 {
// Block allocator release (MemoryManager free of one block).
void FUN_141b137e0(void* allocator, void* block);

// One queued entry: 0x28 bytes, contents not touched here.
struct QueueEntry
{
    void* data[5];
};

// Entries live in fixed blocks of 32, chained through 'next'.
struct QueueBlock
{
    QueueEntry entries[32];
    QueueBlock* next;
};

// src: reasoned name (FIFO of fixed-size blocks; Clear pops every entry,
// then frees the remaining used and spare blocks)
class BlockQueue
{
public:
    void Clear();

private:
    void ReleaseHead(QueueBlock* block, QueueBlock* next)
    {
        if (block == tail)
        {
            writePos = 0;
            readPos = 0;
            tailLink = &head;
            tail = 0;
        }
        else
        {
            readPos = next->entries;
        }
        FUN_141b137e0(this, block);
        head = next;
    }

    QueueBlock* head;        // 00
    QueueBlock** tailLink;   // 08
    QueueBlock* tail;        // 10
    QueueBlock* spareBlocks; // 18
    QueueEntry* writePos;    // 20
    QueueEntry* readPos;     // 28
    uint32_t count;          // 30
};

void BlockQueue::Clear()
{
    while (count)
    {
        QueueBlock* block = head;
        ++readPos;
        if (readPos >= block->entries + 32)
        {
            ReleaseHead(block, block->next);
        }
        --count;
    }
    while (head)
    {
        ReleaseHead(head, head->next);
    }
    tail = 0;
    writePos = 0;
    readPos = 0;
    tailLink = &head;
    while (spareBlocks)
    {
        QueueBlock* next = spareBlocks->next;
        FUN_141b137e0(this, spareBlocks);
        spareBlocks = next;
    }
}
}   // namespace f4m_140a6d020

// @f4 0x140a6d120
namespace f4m_140a6d120 {
void FUN_141b427e0(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140a6d120(char* arg0)
{
    uint8_t value1 = *reinterpret_cast<uint8_t*>((arg0 + 0x10));
    if (value1 != 0) {
        FUN_141b427e0((arg0 + 0x8));
        FUN_141b427e0(arg0);
        *reinterpret_cast<uint8_t*>((arg0 + 0x10)) = 0;
    }
}
}   // namespace f4m_140a6d120

// @f4 0x140a6d150
namespace f4m_140a6d150 {
extern "C" void FUN_141b427e0(void* param);

struct TargetObject {
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint8_t flag_10;
};

void FUN_140a6d150(TargetObject* self) {
    if (self->flag_10 != 0) {
        FUN_141b427e0(self);
        self->flag_10 = 0;
    }
}
}   // namespace f4m_140a6d150

// @f4 0x140a6d3c0
namespace f4m_140a6d3c0 {
void FUN_141b427e0(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140a6d3c0(char* arg0)
{
    uint8_t value1 = *reinterpret_cast<uint8_t*>((arg0 + 0x10));
    if (value1 != 0) {
        FUN_141b427e0((arg0 + 0x8));
        FUN_141b427e0(arg0);
        *reinterpret_cast<uint8_t*>((arg0 + 0x10)) = 0;
    }
}
}   // namespace f4m_140a6d3c0

// @f4 0x140a6d3f0
namespace f4m_140a6d3f0 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    uint8_t unk08;
};

void FUN_141b41e60(NiAVObject* object);

void FUN_140a6d3f0(NiAVObject* apArg1)
{
    if (apArg1->unk08 != 0) {
        FUN_141b41e60(apArg1);
        apArg1->unk08 = 0;
    }
}
}   // namespace f4m_140a6d3f0

// @f4 0x140a6d410
namespace f4m_140a6d410 {
extern "C" void FUN_141b427e0(void* param);

struct TargetObject {
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint8_t flag_10;
};

void FUN_140a6d410(TargetObject* self) {
    if (self->flag_10 != 0) {
        FUN_141b427e0(self);
        self->flag_10 = 0;
    }
}
}   // namespace f4m_140a6d410

// @f4 0x140a6d430
namespace f4m_140a6d430 {
// BSTValueEventSink<CanDisplayNextHUDObjective>: an event sink that keeps the last value it was sent.  src: RTTI
struct BSTValueEventSink_CanDisplayNextHUDObjective {
    const void* const* vtable;
    bool value;
    bool hasValue;
};

// vtables of BSTValueEventSink<CanDisplayNextHUDObjective> and of its base BSTEventSink<CanDisplayNextHUDObjective> (src: RTTI)
extern const void* const DAT_142d17790[];
extern const void* const DAT_142d17778[];
// the value event source this sink registers with (null once it is gone); its BSTEventSource lives at +0x10
extern char* DAT_145a64c18;
// BSTEventSource<CanDisplayNextHUDObjective>::UnregisterSink
void FUN_140a75ec0(void* source, void* sink);

// src: RTTI: destructor of BSTValueEventSink<CanDisplayNextHUDObjective> (unregisters itself, drops the cached value)
void DestroyBSTValueEventSink_CanDisplayNextHUDObjective(BSTValueEventSink_CanDisplayNextHUDObjective* sink)
{
    sink->vtable = DAT_142d17790;
    if (DAT_145a64c18) {
        FUN_140a75ec0(DAT_145a64c18 + 0x10, sink);
    }
    bool& has = sink->hasValue;
    if (has) {
        has = false;
    }
    sink->vtable = DAT_142d17778;
}
}   // namespace f4m_140a6d430

// @f4 0x140a6d480
namespace f4m_140a6d480 {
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

// src: RTTI (ExperienceMeterDisplayEvent): the event; its value is 12 bytes.
class ExperienceMeterDisplayEvent {
public:
    uint8_t value[12];
};

extern BSTValueEventSourceSingleton<BSTValueRequestEvent<ExperienceMeterDisplayEvent>>* DAT_145a61118;  // where requests come from

void FUN_140a75500(void* eventSource, void* sink) throw();                   // removes the sink from the request source
void FUN_140a6f7e0(BSTValueEventSource<ExperienceMeterDisplayEvent>* source) throw();  // sends the (now empty) value

// Stops answering requests, then empties the value and tells the sinks, under the lock.
template <>
__forceinline BSTValueEventSource<ExperienceMeterDisplayEvent>::~BSTValueEventSource()
{
    if (DAT_145a61118) {
        FUN_140a75500(DAT_145a61118->eventSource, this);
    }
    {
        BSAutoSpinLock locker(&lock);
        value.Reset();
        FUN_140a6f7e0(this);
    }
}

// src: RTTI (BSTValueEventSource<ExperienceMeterDisplayEvent>'s destructor, written out as a free function).
void FUN_140a6d480(BSTValueEventSource<ExperienceMeterDisplayEvent>* source)
{
    source->BSTValueEventSource<ExperienceMeterDisplayEvent>::~BSTValueEventSource();
}
}   // namespace f4m_140a6d480

// @f4 0x140a6d5e0
namespace f4m_140a6d5e0 {
// The global event source holder; its sink array starts at +0x10.
// src: reasoned name
extern "C" uint8_t* DAT_145a61b88;

// The derived source vtable installed first.  src: RTTI
extern "C" char DAT_142d17700[];
// The base sink vtable installed last.  src: RTTI
extern "C" char DAT_142d176e8[];

// Unregisters the sink from the source's array.  src: traced callee
extern "C" void FUN_140a759e0(void* pSinkArray, void* pSink);
// Releases the source's own members.  src: traced callee
extern "C" void FUN_140a70470(void* pSelf);

// Ownership-checked string; only its destructor is needed here.  src: reasoned name
class BSFixedString {
public:
    ~BSFixedString();
};

// The value event source: the vtable, the name string and the "name set" flag.
// src: RTTI (BSTValueEventSource<HUDQuestVaultBoySwfName>)
struct ValueEventSource {
    void* m_pVtable;      // +0x00
    void* m_pName8;       // +0x08
    uint8_t m_uc10;       // +0x10
};

// Destroys the event source.  src: RTTI
void FUN_140a6d5e0(ValueEventSource* self)
{
    BSFixedString* pName = (BSFixedString*)&self->m_pName8;

    self->m_pVtable = DAT_142d17700;

    if (DAT_145a61b88 != NULL)
        FUN_140a759e0(DAT_145a61b88 + 0x10, self);

    FUN_140a70470(self);

    if (self->m_uc10 != 0)
    {
        pName->~BSFixedString();
        self->m_uc10 = 0;
    }

    self->m_pVtable = DAT_142d176e8;
}
}   // namespace f4m_140a6d5e0

// @f4 0x140a6d640
namespace f4m_140a6d640 {
// src: RTTI (BSTValueEventSource<HUDTutorialTextEvent>, BSTEventSink<BSTValueRequestEvent<HUDTutorialTextEvent>>)
// Destructor: stops listening to the global request source (DAT_145a64bf8, sink list at +0x10, FUN_140a75b80),
// shuts the source down (FUN_140a704f0) and drops the stored value.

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
    BSFixedString text;   // 00
};

// src: RTTI (BSTValueRequestEvent<T>)
template <class T>
class BSTValueRequestEvent
{
};

struct RequestSource140a6d640
{
    char unk00[0x10];
    char sinks[8];   // 10
};

extern RequestSource140a6d640* DAT_145a64bf8;   // the BSTValueRequestEvent<HUDTutorialTextEvent> source
void FUN_140a75b80(void* sinks, void* sink) throw();   // removes a sink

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

// src: RTTI (BSTValueEventSource<T>)
template <class T>
class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<T> >
{
public:
    virtual ~BSTValueEventSource()
    {
        RequestSource140a6d640* source = DAT_145a64bf8;
        if (source)
            FUN_140a75b80(source->sinks, this);
        FUN_140a704f0();
    }
    virtual int ProcessEvent(const BSTValueRequestEvent<T>& event, void* source);

    void FUN_140a704f0() throw();

    BSTOptional<T> optionalValue;   // 08
};

template BSTValueEventSource<HUDTutorialTextEvent>::~BSTValueEventSource();
}   // namespace f4m_140a6d640

// @f4 0x140a6d6a0
namespace f4m_140a6d6a0 {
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

// src: RTTI (ShowingExperienceEvent): the event; its value is one byte.
class ShowingExperienceEvent {
public:
    uint8_t value;
};

extern BSTValueEventSourceSingleton<BSTValueRequestEvent<ShowingExperienceEvent>>* DAT_145a64c10;  // where requests come from

void FUN_140a75d20(void* eventSource, void* sink) throw();                   // removes the sink from the request source
void FUN_140a6fd00(BSTValueEventSource<ShowingExperienceEvent>* source) throw();  // sends the (now empty) value

// Stops answering requests, then empties the value and tells the sinks, under the lock.
template <>
__forceinline BSTValueEventSource<ShowingExperienceEvent>::~BSTValueEventSource()
{
    if (DAT_145a64c10) {
        FUN_140a75d20(DAT_145a64c10->eventSource, this);
    }
    {
        BSAutoSpinLock locker(&lock);
        value.Reset();
        FUN_140a6fd00(this);
    }
}

// src: RTTI (BSTValueEventSource<ShowingExperienceEvent>'s destructor, written out as a free function).
void FUN_140a6d6a0(BSTValueEventSource<ShowingExperienceEvent>* source)
{
    source->BSTValueEventSource<ShowingExperienceEvent>::~BSTValueEventSource();
}
}   // namespace f4m_140a6d6a0

// @f4 0x140a6d730
namespace f4m_140a6d730 {
namespace BSTGlobalEvent
{
    struct KillSDMEvent;
}

// src: RTTI
template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink() {}
};

struct Member_140a6d730
{
    void FUN_140a6c8a0(); // destructor

    uint8_t unk00[8];
};

struct Manager_140a6d730;

extern Manager_140a6d730* DAT_145a64bf0; // the singleton

// The singleton that sinks the KillSDM event.
struct Manager_140a6d730 : BSTEventSink<BSTGlobalEvent::KillSDMEvent>
{
    void FUN_140a6d730();

    uint64_t         unk08;
    Member_140a6d730 member; // 0x10
};

// Destructor: destroys the member, runs the sink destructor and clears the singleton.
void Manager_140a6d730::FUN_140a6d730()
{
    member.FUN_140a6c8a0();
    this->BSTEventSink<BSTGlobalEvent::KillSDMEvent>::~BSTEventSink();
    DAT_145a64bf0 = NULL;
}
}   // namespace f4m_140a6d730

// @f4 0x140a6d760
namespace f4m_140a6d760 {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const DAT_142c4b900[];
// The event source's singleton pointer.
extern void* DAT_145a64c20;

struct EventSource140a6d760 {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10

    void FUN_140a6d760();
};
// BSTEventSource destructor.
void FUN_140a6c940(void* source);

// BSTGlobalEvent::EventSource<...> destructor: destroy the source, become a KillSDMEvent sink, clear the singleton.
void EventSource140a6d760::FUN_140a6d760()
{
    FUN_140a6c940(source);
    vftable = DAT_142c4b900;
    DAT_145a64c20 = NULL;
}
}   // namespace f4m_140a6d760

// @f4 0x140a6d790
namespace f4m_140a6d790 {
struct RegisteredObject140a6d790 { const void* dispatch; void* state; unsigned char cleanupMember; };
void FUN_140a6c9e0(void* member);
extern const char DAT_142c4b900[];
extern void* DAT_145a64c08;

void FUN_140a6d790(RegisteredObject140a6d790* self)
{
    FUN_140a6c9e0(&self->cleanupMember);
    self->dispatch = DAT_142c4b900;
    DAT_145a64c08 = nullptr;
}
}   // namespace f4m_140a6d790

// @f4 0x140a6d7c0
namespace f4m_140a6d7c0 {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const DAT_142c4b900[];
// The event source's singleton pointer.
extern void* DAT_145a64c00;

struct EventSource140a6d7c0 {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10

    void FUN_140a6d7c0();
};
// BSTEventSource destructor.
void FUN_140a6ca80(void* source);

// BSTGlobalEvent::EventSource<...> destructor: destroy the source, become a KillSDMEvent sink, clear the singleton.
void EventSource140a6d7c0::FUN_140a6d7c0()
{
    FUN_140a6ca80(source);
    vftable = DAT_142c4b900;
    DAT_145a64c00 = NULL;
}
}   // namespace f4m_140a6d7c0

// @f4 0x140a6d7f0
namespace f4m_140a6d7f0 {
struct RegisteredObject140a6d7f0 { const void* dispatch; void* state; unsigned char cleanupMember; };
void FUN_140a6cb20(void* member);
extern const char DAT_142c4b900[];
extern void* DAT_145a64bf8;

void FUN_140a6d7f0(RegisteredObject140a6d7f0* self)
{
    FUN_140a6cb20(&self->cleanupMember);
    self->dispatch = DAT_142c4b900;
    DAT_145a64bf8 = nullptr;
}
}   // namespace f4m_140a6d7f0

// @f4 0x140a6d820
namespace f4m_140a6d820 {
struct RegisteredObject140a6d820 { const void* dispatch; void* state; unsigned char cleanupMember; };
void FUN_140a6cbc0(void* member);
extern const char DAT_142c4b900[];
extern void* DAT_145a64c10;

void FUN_140a6d820(RegisteredObject140a6d820* self)
{
    FUN_140a6cbc0(&self->cleanupMember);
    self->dispatch = DAT_142c4b900;
    DAT_145a64c10 = nullptr;
}
}   // namespace f4m_140a6d820

// @f4 0x140a6d850
namespace f4m_140a6d850 {
struct RegisteredObject140a6d850 { const void* dispatch; void* state; unsigned char cleanupMember; };
void FUN_140a6cc60(void* member);
extern const char DAT_142c4b900[];
extern void* DAT_145a64c18;

void FUN_140a6d850(RegisteredObject140a6d850* self)
{
    FUN_140a6cc60(&self->cleanupMember);
    self->dispatch = DAT_142c4b900;
    DAT_145a64c18 = nullptr;
}
}   // namespace f4m_140a6d850

// @f4 0x140a6d880
namespace f4m_140a6d880 {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const DAT_142c4b900[];
// The event source's singleton pointer.
extern void* DAT_145a64be8;

struct EventSource140a6d880 {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10

    void FUN_140a6d880();
};
// BSTEventSource destructor.
void FUN_140a6cd00(void* source);

// BSTGlobalEvent::EventSource<...> destructor: destroy the source, become a KillSDMEvent sink, clear the singleton.
void EventSource140a6d880::FUN_140a6d880()
{
    FUN_140a6cd00(source);
    vftable = DAT_142c4b900;
    DAT_145a64be8 = NULL;
}
}   // namespace f4m_140a6d880

// @f4 0x140a6d8b0
namespace f4m_140a6d8b0 {
struct RegisteredObject140a6d8b0 { const void* dispatch; void* state; unsigned char cleanupMember; };
void FUN_140a6cda0(void* member);
extern const char DAT_142c4b900[];
extern void* DAT_145a64c38;

void FUN_140a6d8b0(RegisteredObject140a6d8b0* self)
{
    FUN_140a6cda0(&self->cleanupMember);
    self->dispatch = DAT_142c4b900;
    DAT_145a64c38 = nullptr;
}
}   // namespace f4m_140a6d8b0

// @f4 0x140a6d8e0
namespace f4m_140a6d8e0 {
struct RegisteredObject140a6d8e0 { const void* dispatch; void* state; unsigned char cleanupMember; };
void FUN_140a6ce40(void* member);
extern const char DAT_142c4b900[];
extern void* DAT_145a64c30;

void FUN_140a6d8e0(RegisteredObject140a6d8e0* self)
{
    FUN_140a6ce40(&self->cleanupMember);
    self->dispatch = DAT_142c4b900;
    DAT_145a64c30 = nullptr;
}
}   // namespace f4m_140a6d8e0

// @f4 0x140a6d910
namespace f4m_140a6d910 {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const DAT_142c4b900[];
// The event source's singleton pointer.
extern void* DAT_145a64c28;

struct EventSource140a6d910 {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10

    void FUN_140a6d910();
};
// BSTEventSource destructor.
void FUN_140a6cee0(void* source);

// BSTGlobalEvent::EventSource<...> destructor: destroy the source, become a KillSDMEvent sink, clear the singleton.
void EventSource140a6d910::FUN_140a6d910()
{
    FUN_140a6cee0(source);
    vftable = DAT_142c4b900;
    DAT_145a64c28 = NULL;
}
}   // namespace f4m_140a6d910

// @f4 0x140a6d940
namespace f4m_140a6d940 {
// The object being initialised: a vtable, then the sink base at 0x10.
// src: RTTI (BSTEventSink<KillSDMEvent>)
struct SinkBase {
    unsigned char unknown00[0x38];  // 0x00
};

struct SinkObject {
    void* vtbl;                     // 0x00
    unsigned char unknown08[8];     // 0x08
    SinkBase base;                  // 0x10
};

extern "C" void FUN_140a6cf80(SinkBase* base);
extern "C" void* DAT_142c4b900;  // ??_7BSTEventSink<KillSDMEvent>
extern "C" void* DAT_145a64c40;

// Initialises the sink: builds its base, installs the vtable and clears the
// registered sink.  src: reasoned name
void InitSink(SinkObject* self)
{
    FUN_140a6cf80(&self->base);
    self->vtbl = &DAT_142c4b900;
    DAT_145a64c40 = 0;
}
}   // namespace f4m_140a6d940

// @f4 0x140a6d990
namespace f4m_140a6d990 {
struct Object {
    uint8_t pad0[0x8];
    uintptr_t vtable;
};

void FUN_141b427e0(Object* obj);

void FUN_140a6d990(Object* obj)
{
    FUN_141b427e0(reinterpret_cast<Object*>(reinterpret_cast<uintptr_t>(obj) + 8));
    FUN_141b427e0(obj);
}
}   // namespace f4m_140a6d990

// @f4 0x140a6d9b0
namespace f4m_140a6d9b0 {
void FUN_141b427e0(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140a6d9b0(char* arg0)
{
    uint8_t value1 = *reinterpret_cast<uint8_t*>((arg0 + 0x10));
    if (value1 != 0) {
        FUN_141b427e0((arg0 + 0x8));
        FUN_141b427e0(arg0);
        *reinterpret_cast<uint8_t*>((arg0 + 0x10)) = 0;
    }
}
}   // namespace f4m_140a6d9b0

// @f4 0x140a6d9e0
namespace f4m_140a6d9e0 {
uint64_t FUN_141b427e0(uint64_t);
uint64_t FUN_141b41e60(uint64_t);

uint64_t FUN_140a6d9e0(uint64_t arg1)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arg1 + 0x38);
    if (value1 == 0) {
        const uint64_t callResult1 = FUN_141b427e0((arg1 + 8));
        return FUN_141b41e60(arg1);
    }
    *reinterpret_cast<uint8_t*>(arg1 + 0x38) = 0;
    const uint64_t callResult1 = FUN_141b427e0((arg1 + 8));
    return FUN_141b41e60(arg1);
}
}   // namespace f4m_140a6d9e0

// @f4 0x140a6da10
namespace f4m_140a6da10 {
extern "C" void FUN_141b427e0(void* param);

struct TargetObject {
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint8_t flag_10;
};

void FUN_140a6da10(TargetObject* self) {
    if (self->flag_10 != 0) {
        FUN_141b427e0(self);
        self->flag_10 = 0;
    }
}
}   // namespace f4m_140a6da10

// @f4 0x140a6da30
namespace f4m_140a6da30 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    uint8_t unk08;
};

void FUN_141b41e60(NiAVObject* object);

void FUN_140a6da30(NiAVObject* apArg1)
{
    if (apArg1->unk08 != 0) {
        FUN_141b41e60(apArg1);
        apArg1->unk08 = 0;
    }
}
}   // namespace f4m_140a6da30

// @f4 0x140a6da50
namespace f4m_140a6da50 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    uint8_t unk08;
};

void FUN_141b41e60(NiAVObject* object);

void FUN_140a6da50(NiAVObject* apArg1)
{
    if (apArg1->unk08 != 0) {
        FUN_141b41e60(apArg1);
        apArg1->unk08 = 0;
    }
}
}   // namespace f4m_140a6da50

// @f4 0x140a6db40
namespace f4m_140a6db40 {
class NiObject {
public:
    void* vtable;
    uint64_t refCount;
};

void FUN_141b42850(NiObject* object1, NiObject* object2);

NiObject* FUN_140a6db40(NiObject* object1, NiObject* object2)
{
    FUN_141b42850(object1, object2);
    FUN_141b42850(reinterpret_cast<NiObject*>(reinterpret_cast<uintptr_t>(object1) + 8),
                   reinterpret_cast<NiObject*>(reinterpret_cast<uintptr_t>(object2) + 8));
    return object1;
}
}   // namespace f4m_140a6db40

// @f4 0x140a6db70
namespace f4m_140a6db70 {
// src: reasoned name. A string followed by two bytes.
struct StringWithTwoBytes {
    void* string;   // 00
    uint8_t first;  // 08
    uint8_t second; // 09
};

void FUN_141b42850(void* string, const void* other);  // copies the string

// src: reasoned name (one instance of a copy constructor, written out as a free function). Copies the string and
// both bytes and returns the copy.
StringWithTwoBytes* FUN_140a6db70(StringWithTwoBytes* value, const StringWithTwoBytes* other)
{
    FUN_141b42850(&value->string, &other->string);
    value->first = other->first;
    value->second = other->second;
    return value;
}
}   // namespace f4m_140a6db70

// @f4 0x140a6ded0
namespace f4m_140a6ded0 {
uint8_t FUN_140a67460(uint8_t* context);

struct CachedValue
{
    uint8_t value;
    bool ready;
    uint8_t unknown002[0x6];
    uint8_t context[1];
};

CachedValue* FUN_140a6ded0(CachedValue* object)
{
    if (!object->ready)
    {
        uint8_t computed = FUN_140a67460(object->context);
        bool stillNotReady = !object->ready;
        object->value = computed;
        if (stillNotReady)
            object->ready = true;
    }
    return object;
}
}   // namespace f4m_140a6ded0

// @f4 0x140a6df50
namespace f4m_140a6df50 {
// _lambda_1beeb77a8f08ad88852ac5bdc70d1e9a_: computes the value (its type has no name in C++).
struct Calculation1beeb77a8f08ad88852ac5bdc70d1e9a {
    void* owner;  // the captured object

    // _lambda_1beeb77a8f08ad88852ac5bdc70d1e9a_::operator()  // src: modding community (Buffout 4 PDB)
    bool FUN_140a673b0();
};

// BSTCachedCalculation<_lambda_1beeb77a8f08ad88852ac5bdc70d1e9a_>: a value computed on first use.
struct CachedCalculation1beeb77a8f08ad88852ac5bdc70d1e9a {
    bool value;
    bool cached;
    Calculation1beeb77a8f08ad88852ac5bdc70d1e9a calculation;

    // BSTCachedCalculation::operator()  // src: modding community (Buffout 4 PDB)
    bool& FUN_140a6df50();
};

// Computes the value the first time and returns it.
bool& CachedCalculation1beeb77a8f08ad88852ac5bdc70d1e9a::FUN_140a6df50()
{
    if (!cached) {
        value = calculation.FUN_140a673b0();
        if (!cached) {
            cached = true;
        }
    }
    return value;
}
}   // namespace f4m_140a6df50

// @f4 0x140a6df90
namespace f4m_140a6df90 {
// _lambda_3d999affbd9235e74a929e678753b667_: computes the value (its type has no name in C++).
struct Calculation3d999affbd9235e74a929e678753b667 {
    void* owner;  // the captured object

    // _lambda_3d999affbd9235e74a929e678753b667_::operator()  // src: modding community (Buffout 4 PDB)
    bool FUN_140a67940();
};

// BSTCachedCalculation<_lambda_3d999affbd9235e74a929e678753b667_>: a value computed on first use.
struct CachedCalculation3d999affbd9235e74a929e678753b667 {
    bool value;
    bool cached;
    Calculation3d999affbd9235e74a929e678753b667 calculation;

    // BSTCachedCalculation::operator()  // src: modding community (Buffout 4 PDB)
    bool& FUN_140a6df90();
};

// Computes the value the first time and returns it.
bool& CachedCalculation3d999affbd9235e74a929e678753b667::FUN_140a6df90()
{
    if (!cached) {
        value = calculation.FUN_140a67940();
        if (!cached) {
            cached = true;
        }
    }
    return value;
}
}   // namespace f4m_140a6df90

// @f4 0x140a6dff0
namespace f4m_140a6dff0 {
unsigned char FUN_140a67a20(void* object);

struct FlaggedValue {
    uint8_t value;
    uint8_t initialized;
    uint16_t field_2;
    uint32_t field_4;
    uint64_t field_8;
};

FlaggedValue* FUN_140a6dff0(FlaggedValue* object)
{
    if (object->initialized == 0) {
        object->value = FUN_140a67a20(&object->field_8);
        if (object->initialized == 0) {
            object->initialized = 1;
        }
    }
    return object;
}
}   // namespace f4m_140a6dff0
