// src/f4staging/f4blk_140a50000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x140a593f0
namespace f4m_140a593f0 {
class NiAVObject {
public:
    uint8_t pad0[0x18];
    uint8_t unk18;
};

void FUN_141b41e60(NiAVObject* object);

void FUN_140a593f0(NiAVObject* apArg1)
{
    if (apArg1->unk18 != 0) {
        FUN_141b41e60(apArg1);
        apArg1->unk18 = 0;
    }
}
}   // namespace f4m_140a593f0

// @f4 0x140a59410
namespace f4m_140a59410 {
class BSFixedString
{
public:
	~BSFixedString();
	void* pData;
};
void FUN_141b427e0(void* apThis);

void FUN_140a59410(char* apThis)
{
	if (*reinterpret_cast<bool*>(apThis + 0x10))
	{
		reinterpret_cast<BSFixedString*>(apThis + 8)->~BSFixedString();
		FUN_141b427e0(apThis);
		*reinterpret_cast<bool*>(apThis + 0x10) = false;
	}
}
}   // namespace f4m_140a59410

// @f4 0x140a59450
namespace f4m_140a59450 {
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

// src: RTTI (FaderMenuDisplayState): the event, seen only as its 0x10 bytes.
class FaderMenuDisplayState {
public:
    char unk[0x10];
};

struct LazyResult;
extern LazyResult* DAT_145a64368;  // the event's value source (declared as elsewhere in this unit)

void FUN_140a63690(void* eventSource, void* sink) throw();  // removes the sink from the event source

// src: reasoned name. Forgets a sink's kept value as it goes out of scope.
struct KeptValueForget {
    ~KeptValueForget()
    {
        if (*present) {
            *present = false;
        }
    }

    bool* present;
};

// Takes the sink off the value source; the kept value is forgotten last.
template <>
inline BSTValueEventSink<FaderMenuDisplayState>::~BSTValueEventSink()
{
    KeptValueForget forget = { &hasValue };
    if (DAT_145a64368) {
        FUN_140a63690(reinterpret_cast<BSTValueEventSourceSingleton<FaderMenuDisplayState>*>(DAT_145a64368)->eventSource, this);
    }
}

// src: RTTI (BSTValueEventSink<FaderMenuDisplayState>'s destructor, written out as a free function).
void FUN_140a59450(BSTValueEventSink<FaderMenuDisplayState>* sink)
{
    sink->BSTValueEventSink<FaderMenuDisplayState>::~BSTValueEventSink();
}
}   // namespace f4m_140a59450

// @f4 0x140a594a0
namespace f4m_140a594a0 {
// BSTValueEventSink<PlayerActivatePickRefEvent>: an event sink that keeps the last value it was sent.  src: RTTI
struct BSTValueEventSink_PlayerActivatePickRefEvent {
    const void* const* vtable;
    uint32_t value;
    bool hasValue;
};

// vtables of BSTValueEventSink<PlayerActivatePickRefEvent> and of its base BSTEventSink<PlayerActivatePickRefEvent> (src: RTTI)
extern const void* const DAT_142d17140[];
extern const void* const DAT_142d17128[];
// the value event source this sink registers with (null once it is gone); its BSTEventSource lives at +0x10
extern char* DAT_145a64338;
// BSTEventSource<PlayerActivatePickRefEvent>::UnregisterSink
void FUN_140a63830(void* source, void* sink);

// src: RTTI: destructor of BSTValueEventSink<PlayerActivatePickRefEvent> (unregisters itself, drops the cached value)
void DestroyBSTValueEventSink_PlayerActivatePickRefEvent(BSTValueEventSink_PlayerActivatePickRefEvent* sink)
{
    sink->vtable = DAT_142d17140;
    if (DAT_145a64338) {
        FUN_140a63830(DAT_145a64338 + 0x10, sink);
    }
    bool& has = sink->hasValue;
    if (has) {
        has = false;
    }
    sink->vtable = DAT_142d17128;
}
}   // namespace f4m_140a594a0

// @f4 0x140a594f0
namespace f4m_140a594f0 {
// BSTValueEventSink<PlayerAutoAimActorEvent>: an event sink that keeps the last value it was sent.  src: RTTI
struct BSTValueEventSink_PlayerAutoAimActorEvent {
    const void* const* vtable;
    uint32_t value;
    bool hasValue;
};

// vtables of BSTValueEventSink<PlayerAutoAimActorEvent> and of its base BSTEventSink<PlayerAutoAimActorEvent> (src: RTTI)
extern const void* const DAT_142d17110[];
extern const void* const DAT_142d170f8[];
// the value event source this sink registers with (null once it is gone); its BSTEventSource lives at +0x10
extern char* DAT_145a64330;
// BSTEventSource<PlayerAutoAimActorEvent>::UnregisterSink
void FUN_140a639d0(void* source, void* sink);

// src: RTTI: destructor of BSTValueEventSink<PlayerAutoAimActorEvent> (unregisters itself, drops the cached value)
void DestroyBSTValueEventSink_PlayerAutoAimActorEvent(BSTValueEventSink_PlayerAutoAimActorEvent* sink)
{
    sink->vtable = DAT_142d17110;
    if (DAT_145a64330) {
        FUN_140a639d0(DAT_145a64330 + 0x10, sink);
    }
    bool& has = sink->hasValue;
    if (has) {
        has = false;
    }
    sink->vtable = DAT_142d170f8;
}
}   // namespace f4m_140a594f0

// @f4 0x140a59540
namespace f4m_140a59540 {
// BSTValueEventSink<VATSCommandTargetEvent>: an event sink that keeps the last value it was sent.  src: RTTI
struct BSTValueEventSink_VATSCommandTargetEvent {
    const void* const* vtable;
    uint32_t value;
    bool hasValue;
};

// vtables of BSTValueEventSink<VATSCommandTargetEvent> and of its base BSTEventSink<VATSCommandTargetEvent> (src: RTTI)
extern const void* const DAT_142d170e0[];
extern const void* const DAT_142d170c8[];
// the value event source this sink registers with (null once it is gone); its BSTEventSource lives at +0x10
extern char* DAT_145a64320;
// BSTEventSource<VATSCommandTargetEvent>::UnregisterSink
void FUN_140a63d10(void* source, void* sink);

// src: RTTI: destructor of BSTValueEventSink<VATSCommandTargetEvent> (unregisters itself, drops the cached value)
void DestroyBSTValueEventSink_VATSCommandTargetEvent(BSTValueEventSink_VATSCommandTargetEvent* sink)
{
    sink->vtable = DAT_142d170e0;
    if (DAT_145a64320) {
        FUN_140a63d10(DAT_145a64320 + 0x10, sink);
    }
    bool& has = sink->hasValue;
    if (has) {
        has = false;
    }
    sink->vtable = DAT_142d170c8;
}
}   // namespace f4m_140a59540

// @f4 0x140a59590
namespace f4m_140a59590 {
// BSTValueEventSink<VATSForcedEnemyHealthPercentEvent>: an event sink that keeps the last value it was sent.  src: RTTI
struct BSTValueEventSink_VATSForcedEnemyHealthPercentEvent {
    const void* const* vtable;
    uint32_t value;
    bool hasValue;
};

// vtables of BSTValueEventSink<VATSForcedEnemyHealthPercentEvent> and of its base BSTEventSink<VATSForcedEnemyHealthPercentEvent> (src: RTTI)
extern const void* const DAT_142d17170[];
extern const void* const DAT_142d17158[];
// the value event source this sink registers with (null once it is gone); its BSTEventSource lives at +0x10
extern char* DAT_145a64348;
// BSTEventSource<VATSForcedEnemyHealthPercentEvent>::UnregisterSink
void FUN_140a63eb0(void* source, void* sink);

// src: RTTI: destructor of BSTValueEventSink<VATSForcedEnemyHealthPercentEvent> (unregisters itself, drops the cached value)
void DestroyBSTValueEventSink_VATSForcedEnemyHealthPercentEvent(BSTValueEventSink_VATSForcedEnemyHealthPercentEvent* sink)
{
    sink->vtable = DAT_142d17170;
    if (DAT_145a64348) {
        FUN_140a63eb0(DAT_145a64348 + 0x10, sink);
    }
    bool& has = sink->hasValue;
    if (has) {
        has = false;
    }
    sink->vtable = DAT_142d17158;
}
}   // namespace f4m_140a59590

// @f4 0x140a595e0
namespace f4m_140a595e0 {
extern "C" void* DAT_142d17350[];
extern "C" void* DAT_142d17338[];
extern "C" uint8_t* DAT_145a64370;
extern "C" void FUN_140a63010(void* mgr, void* sink);
extern "C" void FUN_1400244d0(BSSpinLock* lock, uint32_t arg);
extern "C" void FUN_140a5c180(void* self);

struct AutoSpinLock_140a595e0 {
    BSSpinLock* lock;
    AutoSpinLock_140a595e0(BSSpinLock* l) : lock(l) {
        FUN_1400244d0(l, 0);
    }
    ~AutoSpinLock_140a595e0() {
        if (lock) {
            uint32_t old = lock->lockCount;
            uint32_t next = old - 1;
            if (next == 0) {
                lock->owningThread = next;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, next, old);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }
};

struct FlagWrap_140a595e0 {
    uint8_t val;
    ~FlagWrap_140a595e0() {
        if (val) val = 0;
    }
};

struct EventSink_140a595e0 {
    void* vtbl;
    ~EventSink_140a595e0() {
        vtbl = DAT_142d17338;
    }
};

struct EventSource_140a595e0 : EventSink_140a595e0 {
    uint8_t pad08[0x8];
    FlagWrap_140a595e0 flag28;
    uint8_t padMid[0x3];
    BSSpinLock lock;

    ~EventSource_140a595e0();
};

// Unregisters and clears the VConditionBoyEvent value event source under spin-lock.
// src: reasoned name
EventSource_140a595e0::~EventSource_140a595e0()
{
    vtbl = DAT_142d17350;
    if (DAT_145a64370) {
        FUN_140a63010(DAT_145a64370 + 0x10, this);
    }
    {
        AutoSpinLock_140a595e0 guard(&lock);
        if (flag28.val) flag28.val = 0;
        FUN_140a5c180(this);
    }
}
}   // namespace f4m_140a595e0

// @f4 0x140a596d0
namespace f4m_140a596d0 {
extern "C" void* DAT_142d171d0[];
extern "C" void* DAT_142d171b8[];
extern "C" uint8_t* DAT_145a60568;
extern "C" void FUN_140a63350(void* mgr, void* sink);
extern "C" void FUN_1400244d0(BSSpinLock* lock, uint32_t arg);
extern "C" void FUN_140a1ac80(void* self);

struct AutoSpinLock_140a596d0 {
    BSSpinLock* lock;
    AutoSpinLock_140a596d0(BSSpinLock* l) : lock(l) {
        FUN_1400244d0(l, 0);
    }
    ~AutoSpinLock_140a596d0() {
        if (lock) {
            uint32_t old = lock->lockCount;
            uint32_t next = old - 1;
            if (next == 0) {
                lock->owningThread = next;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, next, old);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }
};

struct FlagWrap_140a596d0 {
    uint8_t val;
    ~FlagWrap_140a596d0() {
        if (val) val = 0;
    }
};

struct EventSink_140a596d0 {
    void* vtbl;
    ~EventSink_140a596d0() {
        vtbl = DAT_142d171b8;
    }
};

struct EventSource_140a596d0 : EventSink_140a596d0 {
    uint8_t pad08[0x8];
    FlagWrap_140a596d0 flag28;
    uint8_t padMid[0x3];
    BSSpinLock lock;

    ~EventSource_140a596d0();
};

// Unregisters and clears the VPlayerAmmoCountEvent value event source under spin-lock.
// src: reasoned name
EventSource_140a596d0::~EventSource_140a596d0()
{
    vtbl = DAT_142d171d0;
    if (DAT_145a60568) {
        FUN_140a63350(DAT_145a60568 + 0x10, this);
    }
    {
        AutoSpinLock_140a596d0 guard(&lock);
        if (flag28.val) flag28.val = 0;
        FUN_140a1ac80(this);
    }
}
}   // namespace f4m_140a596d0

// @f4 0x140a597d0
namespace f4m_140a597d0 {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const DAT_142c4b900[];
// The event source's singleton pointer.
extern void* DAT_145a64308;

struct EventSource140a597d0 {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10

    void FUN_140a597d0();
};
// BSTEventSource destructor.
void FUN_140a58390(void* source);

// BSTGlobalEvent::EventSource<...> destructor: destroy the source, become a KillSDMEvent sink, clear the singleton.
void EventSource140a597d0::FUN_140a597d0()
{
    FUN_140a58390(source);
    vftable = DAT_142c4b900;
    DAT_145a64308 = NULL;
}
}   // namespace f4m_140a597d0

// @f4 0x140a59800
namespace f4m_140a59800 {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const DAT_142c4b900[];
// The event source's singleton pointer.
extern void* DAT_145a642f8;

struct EventSource140a59800 {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10

    void FUN_140a59800();
};
// BSTEventSource destructor.
void FUN_140a58430(void* source);

// BSTGlobalEvent::EventSource<...> destructor: destroy the source, become a KillSDMEvent sink, clear the singleton.
void EventSource140a59800::FUN_140a59800()
{
    FUN_140a58430(source);
    vftable = DAT_142c4b900;
    DAT_145a642f8 = NULL;
}
}   // namespace f4m_140a59800

// @f4 0x140a59830
namespace f4m_140a59830 {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const DAT_142c4b900[];
// The event source's singleton pointer.
extern void* DAT_145a64310;

struct EventSource140a59830 {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10

    void FUN_140a59830();
};
// BSTEventSource destructor.
void FUN_140a584d0(void* source);

// BSTGlobalEvent::EventSource<...> destructor: destroy the source, become a KillSDMEvent sink, clear the singleton.
void EventSource140a59830::FUN_140a59830()
{
    FUN_140a584d0(source);
    vftable = DAT_142c4b900;
    DAT_145a64310 = NULL;
}
}   // namespace f4m_140a59830

// @f4 0x140a59860
namespace f4m_140a59860 {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const DAT_142c4b900[];
// The event source's singleton pointer.
extern void* DAT_145a64300;

struct EventSource140a59860 {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10

    void FUN_140a59860();
};
// BSTEventSource destructor.
void FUN_140a58570(void* source);

// BSTGlobalEvent::EventSource<...> destructor: destroy the source, become a KillSDMEvent sink, clear the singleton.
void EventSource140a59860::FUN_140a59860()
{
    FUN_140a58570(source);
    vftable = DAT_142c4b900;
    DAT_145a64300 = NULL;
}
}   // namespace f4m_140a59860

// @f4 0x140a59890
namespace f4m_140a59890 {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const DAT_142c4b900[];
// The event source's singleton pointer.
extern void* DAT_145a64370;

struct EventSource140a59890 {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10

    void FUN_140a59890();
};
// BSTEventSource destructor.
void FUN_140a58610(void* source);

// BSTGlobalEvent::EventSource<...> destructor: destroy the source, become a KillSDMEvent sink, clear the singleton.
void EventSource140a59890::FUN_140a59890()
{
    FUN_140a58610(source);
    vftable = DAT_142c4b900;
    DAT_145a64370 = NULL;
}
}   // namespace f4m_140a59890

// @f4 0x140a598c0
namespace f4m_140a598c0 {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const DAT_142c4b900[];
// The event source's singleton pointer.
extern void* DAT_145a64358;

struct EventSource140a598c0 {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10

    void FUN_140a598c0();
};
// BSTEventSource destructor.
void FUN_140a586b0(void* source);

// BSTGlobalEvent::EventSource<...> destructor: destroy the source, become a KillSDMEvent sink, clear the singleton.
void EventSource140a598c0::FUN_140a598c0()
{
    FUN_140a586b0(source);
    vftable = DAT_142c4b900;
    DAT_145a64358 = NULL;
}
}   // namespace f4m_140a598c0

// @f4 0x140a598f0
namespace f4m_140a598f0 {
// Forward declarations
void __fastcall FUN_140a58750(void* a1);
extern const void* DAT_142c4b900[];
extern void* DAT_145a64340;

// BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerActivatePickRefEvent> >
// vftable at offset 0, base subobject at offset 0x10 // src: PDB 1.10.155
struct EventSource_PlayerActivatePickRefEvent {
    void* __vftable;
    char pad_0x8[0x8];
    // base subobject starts at offset 0x10
};

void __fastcall FUN_140a598f0(EventSource_PlayerActivatePickRefEvent* thisptr) {
    FUN_140a58750((void*)((uintptr_t)thisptr + 0x10));
    thisptr->__vftable = (void*)&DAT_142c4b900;
    DAT_145a64340 = nullptr;
}
}   // namespace f4m_140a598f0

// @f4 0x140a59920
namespace f4m_140a59920 {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const DAT_142c4b900[];
// The event source's singleton pointer.
extern void* DAT_145a64318;

struct EventSource140a59920 {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10

    void FUN_140a59920();
};
// BSTEventSource destructor.
void FUN_140a587f0(void* source);

// BSTGlobalEvent::EventSource<...> destructor: destroy the source, become a KillSDMEvent sink, clear the singleton.
void EventSource140a59920::FUN_140a59920()
{
    FUN_140a587f0(source);
    vftable = DAT_142c4b900;
    DAT_145a64318 = NULL;
}
}   // namespace f4m_140a59920

// @f4 0x140a59950
namespace f4m_140a59950 {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const DAT_142c4b900[];
// The event source's singleton pointer.
extern void* DAT_145a64360;

struct EventSource140a59950 {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10

    void FUN_140a59950();
};
// BSTEventSource destructor.
void FUN_140a58890(void* source);

// BSTGlobalEvent::EventSource<...> destructor: destroy the source, become a KillSDMEvent sink, clear the singleton.
void EventSource140a59950::FUN_140a59950()
{
    FUN_140a58890(source);
    vftable = DAT_142c4b900;
    DAT_145a64360 = NULL;
}
}   // namespace f4m_140a59950

// @f4 0x140a59980
namespace f4m_140a59980 {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const DAT_142c4b900[];
// The event source's singleton pointer.
extern void* DAT_145a64328;

struct EventSource140a59980 {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10

    void FUN_140a59980();
};
// BSTEventSource destructor.
void FUN_140a58930(void* source);

// BSTGlobalEvent::EventSource<...> destructor: destroy the source, become a KillSDMEvent sink, clear the singleton.
void EventSource140a59980::FUN_140a59980()
{
    FUN_140a58930(source);
    vftable = DAT_142c4b900;
    DAT_145a64328 = NULL;
}
}   // namespace f4m_140a59980

// @f4 0x140a599b0
namespace f4m_140a599b0 {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const DAT_142c4b900[];
// The event source's singleton pointer.
extern void* DAT_145a64350;

struct EventSource140a599b0 {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10

    void FUN_140a599b0();
};
// BSTEventSource destructor.
void FUN_140a589d0(void* source);

// BSTGlobalEvent::EventSource<...> destructor: destroy the source, become a KillSDMEvent sink, clear the singleton.
void EventSource140a599b0::FUN_140a599b0()
{
    FUN_140a589d0(source);
    vftable = DAT_142c4b900;
    DAT_145a64350 = NULL;
}
}   // namespace f4m_140a599b0

// @f4 0x140a599e0
namespace f4m_140a599e0 {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const DAT_142c4b900[];
// The event source's singleton pointer.
extern void* DAT_145a64378;

struct EventSource140a599e0 {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10

    void FUN_140a599e0();
};
// BSTEventSource destructor.
void FUN_140a58a70(void* source);

// BSTGlobalEvent::EventSource<...> destructor: destroy the source, become a KillSDMEvent sink, clear the singleton.
void EventSource140a599e0::FUN_140a599e0()
{
    FUN_140a58a70(source);
    vftable = DAT_142c4b900;
    DAT_145a64378 = NULL;
}
}   // namespace f4m_140a599e0

// @f4 0x140a59a10
namespace f4m_140a59a10 {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const DAT_142c4b900[];
// The event source's singleton pointer.
extern void* DAT_145a64368;

struct EventSource140a59a10 {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10

    void FUN_140a59a10();
};
// BSTEventSource destructor.
void FUN_140a58b10(void* source);

// BSTGlobalEvent::EventSource<...> destructor: destroy the source, become a KillSDMEvent sink, clear the singleton.
void EventSource140a59a10::FUN_140a59a10()
{
    FUN_140a58b10(source);
    vftable = DAT_142c4b900;
    DAT_145a64368 = NULL;
}
}   // namespace f4m_140a59a10

// @f4 0x140a59a40
namespace f4m_140a59a40 {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const DAT_142c4b900[];
// The event source's singleton pointer.
extern void* DAT_145a64338;

struct EventSource140a59a40 {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10

    void FUN_140a59a40();
};
// BSTEventSource destructor.
void FUN_140a58bb0(void* source);

// BSTGlobalEvent::EventSource<...> destructor: destroy the source, become a KillSDMEvent sink, clear the singleton.
void EventSource140a59a40::FUN_140a59a40()
{
    FUN_140a58bb0(source);
    vftable = DAT_142c4b900;
    DAT_145a64338 = NULL;
}
}   // namespace f4m_140a59a40

// @f4 0x140a59a70
namespace f4m_140a59a70 {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const DAT_142c4b900[];
// The event source's singleton pointer.
extern void* DAT_145a64330;

struct EventSource140a59a70 {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10

    void FUN_140a59a70();
};
// BSTEventSource destructor.
void FUN_140a58c50(void* source);

// BSTGlobalEvent::EventSource<...> destructor: destroy the source, become a KillSDMEvent sink, clear the singleton.
void EventSource140a59a70::FUN_140a59a70()
{
    FUN_140a58c50(source);
    vftable = DAT_142c4b900;
    DAT_145a64330 = NULL;
}
}   // namespace f4m_140a59a70

// @f4 0x140a59aa0
namespace f4m_140a59aa0 {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const DAT_142c4b900[];
// The event source's singleton pointer.
extern void* DAT_145a64380;

struct EventSource140a59aa0 {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10

    void FUN_140a59aa0();
};
// BSTEventSource destructor.
void FUN_140a58cf0(void* source);

// BSTGlobalEvent::EventSource<...> destructor: destroy the source, become a KillSDMEvent sink, clear the singleton.
void EventSource140a59aa0::FUN_140a59aa0()
{
    FUN_140a58cf0(source);
    vftable = DAT_142c4b900;
    DAT_145a64380 = NULL;
}
}   // namespace f4m_140a59aa0

// @f4 0x140a59ad0
namespace f4m_140a59ad0 {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const DAT_142c4b900[];
// The event source's singleton pointer.
extern void* DAT_145a642f0;

struct EventSource140a59ad0 {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10

    void FUN_140a59ad0();
};
// BSTEventSource destructor.
void FUN_140a58d90(void* source);

// BSTGlobalEvent::EventSource<...> destructor: destroy the source, become a KillSDMEvent sink, clear the singleton.
void EventSource140a59ad0::FUN_140a59ad0()
{
    FUN_140a58d90(source);
    vftable = DAT_142c4b900;
    DAT_145a642f0 = NULL;
}
}   // namespace f4m_140a59ad0

// @f4 0x140a59b00
namespace f4m_140a59b00 {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const DAT_142c4b900[];
// The event source's singleton pointer.
extern void* DAT_145a64320;

struct EventSource140a59b00 {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10

    void FUN_140a59b00();
};
// BSTEventSource destructor.
void FUN_140a58e30(void* source);

// BSTGlobalEvent::EventSource<...> destructor: destroy the source, become a KillSDMEvent sink, clear the singleton.
void EventSource140a59b00::FUN_140a59b00()
{
    FUN_140a58e30(source);
    vftable = DAT_142c4b900;
    DAT_145a64320 = NULL;
}
}   // namespace f4m_140a59b00

// @f4 0x140a59b30
namespace f4m_140a59b30 {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const DAT_142c4b900[];
// The event source's singleton pointer.
extern void* DAT_145a64348;

struct EventSource140a59b30 {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10

    void FUN_140a59b30();
};
// BSTEventSource destructor.
void FUN_140a58ed0(void* source);

// BSTGlobalEvent::EventSource<...> destructor: destroy the source, become a KillSDMEvent sink, clear the singleton.
void EventSource140a59b30::FUN_140a59b30()
{
    FUN_140a58ed0(source);
    vftable = DAT_142c4b900;
    DAT_145a64348 = NULL;
}
}   // namespace f4m_140a59b30

// @f4 0x140a59c20
namespace f4m_140a59c20 {
class NiAVObject {
public:
    uint8_t pad0[0x18];
    uint8_t unk18;
};

void FUN_141b41e60(NiAVObject* object);

void FUN_140a59c20(NiAVObject* apArg1)
{
    if (apArg1->unk18 != 0) {
        FUN_141b41e60(apArg1);
        apArg1->unk18 = 0;
    }
}
}   // namespace f4m_140a59c20

// @f4 0x140a59db0
namespace f4m_140a59db0 {
struct FixedString140a59db0 {
    const char* data;
};
// BSFixedString destructor.
void FUN_141b427e0(FixedString140a59db0* string);
// Destructor of the member at +8.
void FUN_141b41e60(void* member);

// A named entry: the name, then its data.
struct NamedEntry140a59db0 {
    FixedString140a59db0 name;  // 00
    char data[8];               // 08

    void FUN_140a59db0();
};

// Destructor: destroy the data, then the name.
void NamedEntry140a59db0::FUN_140a59db0()
{
    FUN_141b41e60(data);
    FUN_141b427e0(&name);
}
}   // namespace f4m_140a59db0

// @f4 0x140a59dd0
namespace f4m_140a59dd0 {
class BSFixedString
{
public:
	~BSFixedString();
	void* pData;
};
void FUN_141b427e0(void* apThis);

void FUN_140a59dd0(char* apThis)
{
	if (*reinterpret_cast<bool*>(apThis + 0x10))
	{
		reinterpret_cast<BSFixedString*>(apThis + 8)->~BSFixedString();
		FUN_141b427e0(apThis);
		*reinterpret_cast<bool*>(apThis + 0x10) = false;
	}
}
}   // namespace f4m_140a59dd0

// @f4 0x140a59ee0
namespace f4m_140a59ee0 {
// src: reasoned name. Two strings side by side (copied by 0x141b42850 and 0x141b41ed0).
struct StringPair_141b42850_141b41ed0 {
    void* first;   // 00
    void* second;  // 08
};

void FUN_141b42850(void* string, const void* other);  // copies the first string
void FUN_141b41ed0(void* string, const void* other);  // copies the second string

// src: reasoned name (one instance of a copy constructor, written out as a free function). Copies both strings and
// returns the copy.
StringPair_141b42850_141b41ed0* FUN_140a59ee0(StringPair_141b42850_141b41ed0* pair, const StringPair_141b42850_141b41ed0* other)
{
    FUN_141b42850(&pair->first, &other->first);
    FUN_141b41ed0(&pair->second, &other->second);
    return pair;
}
}   // namespace f4m_140a59ee0
