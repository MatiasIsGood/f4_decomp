// src/f4staging/f4blk_140a40000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include <new>

// @f4 0x140a43010
namespace f4m_140a43010 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

class HUDMessageDisplayDataEvent;

// src: RTTI (BSTEventSink<HUDMessageDisplayDataEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* FUN_140a43010(unsigned int flags);
};

template <>
void* BSTEventSink<HUDMessageDisplayDataEvent>::FUN_140a43010(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140a43010

// @f4 0x140a43060
namespace f4m_140a43060 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

class HUDQuestVaultBoySwfName;

// src: RTTI (BSTEventSink<HUDQuestVaultBoySwfName>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* FUN_140a43060(unsigned int flags);
};

template <>
void* BSTEventSink<HUDQuestVaultBoySwfName>::FUN_140a43060(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140a43060

// @f4 0x140a430b0
namespace f4m_140a430b0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

class ShowingFeaturedItemVaultBoyEvent;

// src: RTTI (BSTEventSink<ShowingFeaturedItemVaultBoyEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* FUN_140a430b0(unsigned int flags);
};

template <>
void* BSTEventSink<ShowingFeaturedItemVaultBoyEvent>::FUN_140a430b0(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140a430b0

// @f4 0x140a43250
namespace f4m_140a43250 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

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

// src: RTTI (ShowingFeaturedItemVaultBoyEvent): the event; its value is one byte.
class ShowingFeaturedItemVaultBoyEvent {
public:
    uint8_t value;
};

extern BSTValueEventSourceSingleton<ShowingFeaturedItemVaultBoyEvent>* DAT_145a61ba0;  // the event's value source

void FUN_140a48310(void* eventSource, void* sink) throw();  // removes the sink from the event source

// Takes the sink off the value source and forgets the value it holds.
template <>
inline BSTValueEventSink<ShowingFeaturedItemVaultBoyEvent>::~BSTValueEventSink()
{
    if (DAT_145a61ba0) {
        FUN_140a48310(DAT_145a61ba0->eventSource, this);
    }
    if (hasValue) {
        hasValue = false;
    }
}

// src: RTTI (slot 0 of BSTValueEventSink<ShowingFeaturedItemVaultBoyEvent>'s vtable: its scalar deleting destructor, written out).
// Destroys the sink and returns its memory to the engine heap when bit 0 of flags is set.
BSTValueEventSink<ShowingFeaturedItemVaultBoyEvent>* FUN_140a43250(BSTValueEventSink<ShowingFeaturedItemVaultBoyEvent>* sink, uint32_t flags)
{
    sink->BSTValueEventSink<ShowingFeaturedItemVaultBoyEvent>::~BSTValueEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(sink, false);
    }
    return sink;
}
}   // namespace f4m_140a43250

// @f4 0x140a432e0
namespace f4m_140a432e0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140a42740(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140a432e0(void* apArg1, int apArg2)
{
    FUN_140a42740(apArg1, apArg2);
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
}   // namespace f4m_140a432e0

// @f4 0x140a43340
namespace f4m_140a43340 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140a427d0(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140a43340(void* apArg1, int apArg2)
{
    FUN_140a427d0(apArg1, apArg2);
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
}   // namespace f4m_140a43340

// @f4 0x140a433a0
namespace f4m_140a433a0 {
extern void* DAT_145a61b68;
extern const void* const DAT_142c4b900[];
void FUN_140a41cf0(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* allocator, int* initializationState);
void FUN_141b0f2e0(void* allocator, void* storage, bool aligned);

// src: RTTI EventSourceOfClearHUDMessagesEvent; REASONED destroys the object and conditionally releases its storage.
void* DeleteEventSourceOfClearHUDMessagesEvent(void* object, uint32_t flags) {
    FUN_140a41cf0(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = DAT_142c4b900;
    DAT_145a61b68 = nullptr;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140a433a0

// @f4 0x140a43410
namespace f4m_140a43410 {
extern void* DAT_145a61b78;
extern const void* const DAT_142c4b900[];
void FUN_140a41d90(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* allocator, int* initializationState);
void FUN_141b0f2e0(void* allocator, void* storage, bool aligned);

// src: RTTI BSTGlobalEventEventSourceBSTValueRequestEventCanDisplayNextHUDMessage; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSTGlobalEventEventSourceBSTValueRequestEventCanDisplayNextHUDMessage(void* object, uint32_t flags) {
    FUN_140a41d90(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = DAT_142c4b900;
    DAT_145a61b78 = nullptr;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140a43410

// @f4 0x140a43480
namespace f4m_140a43480 {
extern void* DAT_145a61b98;
extern const void* const DAT_142c4b900[];
void FUN_140a41e30(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* allocator, int* initializationState);
void FUN_141b0f2e0(void* allocator, void* storage, bool aligned);

// src: RTTI BSTGlobalEventEventSourceBSTValueRequestEventHUDMessageDisplayDataEvent; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSTGlobalEventEventSourceBSTValueRequestEventHUDMessageDisplayDataEvent(void* object, uint32_t flags) {
    FUN_140a41e30(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = DAT_142c4b900;
    DAT_145a61b98 = nullptr;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140a43480

// @f4 0x140a434f0
namespace f4m_140a434f0 {
extern void* DAT_145a61b88;
extern const void* const DAT_142c4b900[];
void FUN_140a41ed0(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* allocator, int* initializationState);
void FUN_141b0f2e0(void* allocator, void* storage, bool aligned);

// src: RTTI BSTGlobalEventEventSourceBSTValueRequestEventHUDQuestVaultBoySwfName; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSTGlobalEventEventSourceBSTValueRequestEventHUDQuestVaultBoySwfName(void* object, uint32_t flags) {
    FUN_140a41ed0(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = DAT_142c4b900;
    DAT_145a61b88 = nullptr;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140a434f0

// @f4 0x140a43560
namespace f4m_140a43560 {
extern void* DAT_145a61b70;
extern const void* const DAT_142c4b900[];
void FUN_140a41f70(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* allocator, int* initializationState);
void FUN_141b0f2e0(void* allocator, void* storage, bool aligned);

// src: RTTI BSTGlobalEventEventSourceBSTValueRequestEventHasHUDMessagesEvent; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSTGlobalEventEventSourceBSTValueRequestEventHasHUDMessagesEvent(void* object, uint32_t flags) {
    FUN_140a41f70(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = DAT_142c4b900;
    DAT_145a61b70 = nullptr;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140a43560

// @f4 0x140a435d0
namespace f4m_140a435d0 {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const DAT_142c4b900[];

// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* heap, int* state);
void FUN_141b0f2e0(void* heap, void* block, bool aligned);

// The event source's singleton pointer.
extern void* DAT_145a61ba8;

struct EventSource140a435d0 {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10 (BSTEventSource)

    EventSource140a435d0* FUN_140a435d0(uint32_t flags);
};
// BSTEventSource destructor.
void FUN_140a42010(void* source);

// src: RTTI - BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExperienceMeterDisplayEvent> >, virtual function
// slot 0: scalar deleting destructor; clears the singleton.
EventSource140a435d0* EventSource140a435d0::FUN_140a435d0(uint32_t flags)
{
    FUN_140a42010(source);
    vftable = DAT_142c4b900;
    DAT_145a61ba8 = NULL;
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
}   // namespace f4m_140a435d0

// @f4 0x140a43640
namespace f4m_140a43640 {
extern void* DAT_145a61bb0;
extern const void* const DAT_142c4b900[];
void FUN_140a420b0(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* allocator, int* initializationState);
void FUN_141b0f2e0(void* allocator, void* storage, bool aligned);

// src: RTTI EventSourceOfCanDisplayNextHUDMessage; REASONED destroys the object and conditionally releases its storage.
void* DeleteEventSourceOfCanDisplayNextHUDMessage(void* object, uint32_t flags) {
    FUN_140a420b0(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = DAT_142c4b900;
    DAT_145a61bb0 = nullptr;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140a43640

// @f4 0x140a436b0
namespace f4m_140a436b0 {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const DAT_142c4b900[];

// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* heap, int* state);
void FUN_141b0f2e0(void* heap, void* block, bool aligned);

// The event source's singleton pointer.
extern void* DAT_145a61b90;

struct EventSource140a436b0 {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10 (BSTEventSource)

    EventSource140a436b0* FUN_140a436b0(uint32_t flags);
};
// BSTEventSource destructor.
void FUN_140a42150(void* source);

// src: RTTI - BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExperienceMeterDisplayEvent> >, virtual function
// slot 0: scalar deleting destructor; clears the singleton.
EventSource140a436b0* EventSource140a436b0::FUN_140a436b0(uint32_t flags)
{
    FUN_140a42150(source);
    vftable = DAT_142c4b900;
    DAT_145a61b90 = NULL;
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
}   // namespace f4m_140a436b0

// @f4 0x140a43720
namespace f4m_140a43720 {
extern void* DAT_145a61b80;
extern const void* const DAT_142c4b900[];
void FUN_140a421f0(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* allocator, int* initializationState);
void FUN_141b0f2e0(void* allocator, void* storage, bool aligned);

// src: RTTI EventSourceOfHUDQuestVaultBoySwfName; REASONED destroys the object and conditionally releases its storage.
void* DeleteEventSourceOfHUDQuestVaultBoySwfName(void* object, uint32_t flags) {
    FUN_140a421f0(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = DAT_142c4b900;
    DAT_145a61b80 = nullptr;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140a43720

// @f4 0x140a43790
namespace f4m_140a43790 {
extern void* DAT_145a61bb8;
extern const void* const DAT_142c4b900[];
void FUN_140a42290(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* allocator, int* initializationState);
void FUN_141b0f2e0(void* allocator, void* storage, bool aligned);

// src: RTTI EventSourceOfHasHUDMessagesEvent; REASONED destroys the object and conditionally releases its storage.
void* DeleteEventSourceOfHasHUDMessagesEvent(void* object, uint32_t flags) {
    FUN_140a42290(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = DAT_142c4b900;
    DAT_145a61bb8 = nullptr;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140a43790

// @f4 0x140a43800
namespace f4m_140a43800 {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const DAT_142c4b900[];

// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* heap, int* state);
void FUN_141b0f2e0(void* heap, void* block, bool aligned);

// The event source's singleton pointer.
extern void* DAT_145a61ba0;

struct EventSource140a43800 {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10 (BSTEventSource)

    EventSource140a43800* FUN_140a43800(uint32_t flags);
};
// BSTEventSource destructor.
void FUN_140a42330(void* source);

// src: RTTI - BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExperienceMeterDisplayEvent> >, virtual function
// slot 0: scalar deleting destructor; clears the singleton.
EventSource140a43800* EventSource140a43800::FUN_140a43800(uint32_t flags)
{
    FUN_140a42330(source);
    vftable = DAT_142c4b900;
    DAT_145a61ba0 = NULL;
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
}   // namespace f4m_140a43800

// @f4 0x140a43870
namespace f4m_140a43870 {
// src: reasoned name. An object owned outright and deleted through its virtual destructor.
class OwnedPolymorphicObject {
public:
    virtual ~OwnedPolymorphicObject();
};

// src: reasoned name (a unique-pointer holder: one owned object).
struct OwnedObjectHolder {
    OwnedPolymorphicObject* object;
};

void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: reasoned name (the scalar deleting destructor of a heap-allocated holder of one owned object, written out).
// Deletes the object, and returns the holder's memory to the engine heap when bit 0 of flags is set.
OwnedObjectHolder* FUN_140a43870(OwnedObjectHolder* holder, uint32_t flags)
{
    if (holder->object) {
        delete holder->object;
    }
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(holder, false);
    }
    return holder;
}
}   // namespace f4m_140a43870

// @f4 0x140a438e0
namespace f4m_140a438e0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140a3dc10(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140a438e0(void* apArg1, int apArg2)
{
    FUN_140a3dc10(apArg1, apArg2);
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
}   // namespace f4m_140a438e0

// @f4 0x140a43940
namespace f4m_140a43940 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_141b41e60(void* ptr);
void FUN_141b41e60(void* ptr);
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_140a43940(uint8_t* self, uint32_t flags) {
    FUN_141b41e60(self + 8);
    FUN_141b41e60(self);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140a43940

// @f4 0x140a439b0
namespace f4m_140a439b0 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_140a439b0(PointerArray* array, void* const& item) {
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
}   // namespace f4m_140a439b0

// @f4 0x140a43a10
namespace f4m_140a43a10 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_140a43a10(PointerArray* array, void* const& item) {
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
}   // namespace f4m_140a43a10

// @f4 0x140a43a70
namespace f4m_140a43a70 {
struct Object;
typedef Object* ObjectPtr;

struct ObjectArray
{
    ObjectPtr* entries;
    uint32_t capacity;
    uint32_t count;
    uint32_t growth;
};

struct ArrayAllocatorFunctor
{
    const void* dispatch;
    ObjectArray* allocator;
};

extern const char DAT_142c4a948;
uint32_t FUN_141b10d80(uint32_t* growth, ArrayAllocatorFunctor* functor,
                      uint32_t capacity, size_t elementSize);

uint32_t FUN_140a43a70(ObjectArray* array, const ObjectPtr& object)
{
    ArrayAllocatorFunctor functor = { &DAT_142c4a948, array };
    const uint32_t index = FUN_141b10d80(&array->growth, &functor, array->capacity,
                                        sizeof(ObjectPtr));
    if (index != uint32_t(-1))
        new (array->entries + index) ObjectPtr(object);
    return index;
}
}   // namespace f4m_140a43a70

// @f4 0x140a43ad0
namespace f4m_140a43ad0 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_140a43ad0(PointerArray* array, void* const& item) {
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
}   // namespace f4m_140a43ad0

// @f4 0x140a43b30
namespace f4m_140a43b30 {
struct Object;

struct PointerArray
{
    Object** entries;
    uint32_t capacity;
    uint32_t allocatorFlags;
    uint32_t count;
};

extern const void* const DAT_142c4a948[];
struct ArrayAllocator
{
    const void* const* dispatch;
    PointerArray* array;
};

uint32_t FUN_141b10d80(uint32_t* count, ArrayAllocator* allocator,
                     uint32_t capacity, uint32_t elementSize);

uint32_t FUN_140a43b30(PointerArray* array, Object* const& object)
{
    const uint32_t capacity = array->capacity;
    ArrayAllocator allocator = { DAT_142c4a948, array };
    const uint32_t index = FUN_141b10d80(&array->count, &allocator, capacity, sizeof(*array->entries));
    if (index != uint32_t(-1))
    {
        if (Object** entry = array->entries + index)
            *entry = object;
    }
    return index;
}
}   // namespace f4m_140a43b30

// @f4 0x140a43b90
namespace f4m_140a43b90 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_140a43b90(PointerArray* array, void* const& item) {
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
}   // namespace f4m_140a43b90

// @f4 0x140a43bf0
namespace f4m_140a43bf0 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_140a43bf0(PointerArray* array, void* const& item) {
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
}   // namespace f4m_140a43bf0

// @f4 0x140a43c50
namespace f4m_140a43c50 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_140a43c50(PointerArray* array, void* const& item) {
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
}   // namespace f4m_140a43c50

// @f4 0x140a43cb0
namespace f4m_140a43cb0 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_140a43cb0(PointerArray* array, void* const& item) {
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
}   // namespace f4m_140a43cb0

// @f4 0x140a43d10
namespace f4m_140a43d10 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_140a43d10(PointerArray* array, void* const& item) {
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
}   // namespace f4m_140a43d10

// @f4 0x140a43d70
namespace f4m_140a43d70 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_140a43d70(PointerArray* array, void* const& item) {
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
}   // namespace f4m_140a43d70

// @f4 0x140a43dd0
namespace f4m_140a43dd0 {
struct BSTEventSinkClearHUDMessagesEvent;  // BSTEventSink<ClearHUDMessagesEvent>

// BSTArray<BSTEventSink<ClearHUDMessagesEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkClearHUDMessagesEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkClearHUDMessagesEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkClearHUDMessagesEvent*));
}
}   // namespace f4m_140a43dd0

// @f4 0x140a43e10
namespace f4m_140a43e10 {
struct BSTEventSinkBSTValueRequestEventCanDisplayNextHUDMessage;  // BSTEventSink<BSTValueRequestEvent<CanDisplayNextHUDMessage>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<CanDisplayNextHUDMessage>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventCanDisplayNextHUDMessagePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBSTValueRequestEventCanDisplayNextHUDMessagePtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBSTValueRequestEventCanDisplayNextHUDMessage*));
}
}   // namespace f4m_140a43e10

// @f4 0x140a43e50
namespace f4m_140a43e50 {
struct BSTEventSinkBSTValueRequestEventHUDMessageDisplayDataEvent;  // BSTEventSink<BSTValueRequestEvent<HUDMessageDisplayDataEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDMessageDisplayDataEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventHUDMessageDisplayDataEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBSTValueRequestEventHUDMessageDisplayDataEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBSTValueRequestEventHUDMessageDisplayDataEvent*));
}
}   // namespace f4m_140a43e50

// @f4 0x140a43e90
namespace f4m_140a43e90 {
struct BSTEventSinkBSTValueRequestEventHUDQuestVaultBoySwfName;  // BSTEventSink<BSTValueRequestEvent<HUDQuestVaultBoySwfName>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDQuestVaultBoySwfName>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventHUDQuestVaultBoySwfNamePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBSTValueRequestEventHUDQuestVaultBoySwfNamePtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBSTValueRequestEventHUDQuestVaultBoySwfName*));
}
}   // namespace f4m_140a43e90

// @f4 0x140a43ed0
namespace f4m_140a43ed0 {
struct BSTEventSinkBSTValueRequestEventHasHUDMessagesEvent;  // BSTEventSink<BSTValueRequestEvent<HasHUDMessagesEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<HasHUDMessagesEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventHasHUDMessagesEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBSTValueRequestEventHasHUDMessagesEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBSTValueRequestEventHasHUDMessagesEvent*));
}
}   // namespace f4m_140a43ed0

// @f4 0x140a43f10
namespace f4m_140a43f10 {
struct BSTEventSinkBSTValueRequestEventShowingFeaturedItemVaultBoyEvent;  // BSTEventSink<BSTValueRequestEvent<ShowingFeaturedItemVaultBoyEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingFeaturedItemVaultBoyEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventShowingFeaturedItemVaultBoyEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBSTValueRequestEventShowingFeaturedItemVaultBoyEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBSTValueRequestEventShowingFeaturedItemVaultBoyEvent*));
}
}   // namespace f4m_140a43f10

// @f4 0x140a43f50
namespace f4m_140a43f50 {
struct BSTEventSinkCanDisplayNextHUDMessage;  // BSTEventSink<CanDisplayNextHUDMessage>

// BSTArray<BSTEventSink<CanDisplayNextHUDMessage>*, BSTArrayHeapAllocator>
struct BSTEventSinkCanDisplayNextHUDMessagePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkCanDisplayNextHUDMessagePtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkCanDisplayNextHUDMessage*));
}
}   // namespace f4m_140a43f50

// @f4 0x140a43f90
namespace f4m_140a43f90 {
struct BSTEventSinkHUDMessageDisplayDataEvent;  // BSTEventSink<HUDMessageDisplayDataEvent>

// BSTArray<BSTEventSink<HUDMessageDisplayDataEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDMessageDisplayDataEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkHUDMessageDisplayDataEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkHUDMessageDisplayDataEvent*));
}
}   // namespace f4m_140a43f90

// @f4 0x140a43fd0
namespace f4m_140a43fd0 {
struct BSTEventSinkHUDQuestVaultBoySwfName;  // BSTEventSink<HUDQuestVaultBoySwfName>

// BSTArray<BSTEventSink<HUDQuestVaultBoySwfName>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDQuestVaultBoySwfNamePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkHUDQuestVaultBoySwfNamePtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkHUDQuestVaultBoySwfName*));
}
}   // namespace f4m_140a43fd0
