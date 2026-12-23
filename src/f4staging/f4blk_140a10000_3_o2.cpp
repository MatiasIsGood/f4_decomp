// src/f4staging/f4blk_140a10000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x140a13010
namespace f4m_140a13010 {
struct BSTEventSinkPlayerSetWeaponStateEvent;  // BSTEventSink<PlayerSetWeaponStateEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<PlayerSetWeaponStateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPlayerSetWeaponStateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140a13010();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkPlayerSetWeaponStateEventPtrArray::FUN_140a13010()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140a13010

// @f4 0x140a13050
namespace f4m_140a13050 {
struct BSTEventSinkPlayerWeaponReloadEvent;  // BSTEventSink<PlayerWeaponReloadEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<PlayerWeaponReloadEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPlayerWeaponReloadEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140a13050();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkPlayerWeaponReloadEventPtrArray::FUN_140a13050()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140a13050

// @f4 0x140a13330
namespace f4m_140a13330 {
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
    void FUN_140a13330();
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

void ObjectStub::FUN_140a13330()
{
    DestroyOne(&this->third);
    DestroyOne(&this->second);
    DestroyOne(&this->first);
}
}   // namespace f4m_140a13330

// @f4 0x140a133d0
namespace f4m_140a133d0 {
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
    void FUN_140a133d0();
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

void ObjectStub::FUN_140a133d0()
{
    DestroyOne(&this->third);
    DestroyOne(&this->second);
    DestroyOne(&this->first);
}
}   // namespace f4m_140a133d0

// @f4 0x140a13470
namespace f4m_140a13470 {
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
    void FUN_140a13470();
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

void ObjectStub::FUN_140a13470()
{
    DestroyOne(&this->third);
    DestroyOne(&this->second);
    DestroyOne(&this->first);
}
}   // namespace f4m_140a13470

// @f4 0x140a13510
namespace f4m_140a13510 {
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
    void FUN_140a13510();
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

void ObjectStub::FUN_140a13510()
{
    DestroyOne(&this->third);
    DestroyOne(&this->second);
    DestroyOne(&this->first);
}
}   // namespace f4m_140a13510

// @f4 0x140a135b0
namespace f4m_140a135b0 {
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
    void FUN_140a135b0();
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

void ObjectStub::FUN_140a135b0()
{
    DestroyOne(&this->third);
    DestroyOne(&this->second);
    DestroyOne(&this->first);
}
}   // namespace f4m_140a135b0

// @f4 0x140a13650
namespace f4m_140a13650 {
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
    void FUN_140a13650();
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

void ObjectStub::FUN_140a13650()
{
    DestroyOne(&this->third);
    DestroyOne(&this->second);
    DestroyOne(&this->first);
}
}   // namespace f4m_140a13650

// @f4 0x140a136f0
namespace f4m_140a136f0 {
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
    void FUN_140a136f0();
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

void ObjectStub::FUN_140a136f0()
{
    DestroyOne(&this->third);
    DestroyOne(&this->second);
    DestroyOne(&this->first);
}
}   // namespace f4m_140a136f0

// @f4 0x140a13790
namespace f4m_140a13790 {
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
    void FUN_140a13790();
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

void ObjectStub::FUN_140a13790()
{
    DestroyOne(&this->third);
    DestroyOne(&this->second);
    DestroyOne(&this->first);
}
}   // namespace f4m_140a13790

// @f4 0x140a13830
namespace f4m_140a13830 {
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
    void FUN_140a13830();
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

void ObjectStub::FUN_140a13830()
{
    DestroyOne(&this->third);
    DestroyOne(&this->second);
    DestroyOne(&this->first);
}
}   // namespace f4m_140a13830

// @f4 0x140a13b20
namespace f4m_140a13b20 {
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

// src: RTTI (PlayerAmmoCountEvent): the event, seen only as its 0x8 bytes.
class PlayerAmmoCountEvent {
public:
    char unk[0x8];
};

struct LazyResult;
extern LazyResult* DAT_145a60560;  // the event's value source (declared as elsewhere in this unit)

void FUN_140a19200(void* eventSource, void* sink) throw();  // removes the sink from the event source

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
inline BSTValueEventSink<PlayerAmmoCountEvent>::~BSTValueEventSink()
{
    KeptValueForget forget = { &hasValue };
    if (DAT_145a60560) {
        FUN_140a19200(reinterpret_cast<BSTValueEventSourceSingleton<PlayerAmmoCountEvent>*>(DAT_145a60560)->eventSource, this);
    }
}

// src: RTTI (BSTValueEventSink<PlayerAmmoCountEvent>'s destructor, written out as a free function).
void FUN_140a13b20(BSTValueEventSink<PlayerAmmoCountEvent>* sink)
{
    sink->BSTValueEventSink<PlayerAmmoCountEvent>::~BSTValueEventSink();
}
}   // namespace f4m_140a13b20

// @f4 0x140a13b70
namespace f4m_140a13b70 {
// BSTValueEventSink<PlayerCrosshairModeEvent>: an event sink that keeps the last value it was sent.  src: RTTI
struct BSTValueEventSink_PlayerCrosshairModeEvent {
    const void* const* vtable;
    uint32_t value;
    bool hasValue;
};

// vtables of BSTValueEventSink<PlayerCrosshairModeEvent> and of its base BSTEventSink<PlayerCrosshairModeEvent> (src: RTTI)
extern const void* const DAT_142d13f68[];
extern const void* const DAT_142d13f50[];
// the value event source this sink registers with (null once it is gone); its BSTEventSource lives at +0x10
extern char* DAT_145a60580;
// BSTEventSource<PlayerCrosshairModeEvent>::UnregisterSink
void FUN_140a193a0(void* source, void* sink);

// src: RTTI: destructor of BSTValueEventSink<PlayerCrosshairModeEvent> (unregisters itself, drops the cached value)
void DestroyBSTValueEventSink_PlayerCrosshairModeEvent(BSTValueEventSink_PlayerCrosshairModeEvent* sink)
{
    sink->vtable = DAT_142d13f68;
    if (DAT_145a60580) {
        FUN_140a193a0(DAT_145a60580 + 0x10, sink);
    }
    bool& has = sink->hasValue;
    if (has) {
        has = false;
    }
    sink->vtable = DAT_142d13f50;
}
}   // namespace f4m_140a13b70

// @f4 0x140a13bc0
namespace f4m_140a13bc0 {
// BSTValueEventSink<PlayerSetWeaponStateEvent>: an event sink that keeps the last value it was sent.  src: RTTI
struct BSTValueEventSink_PlayerSetWeaponStateEvent {
    const void* const* vtable;
    uint32_t value;
    bool hasValue;
};

// vtables of BSTValueEventSink<PlayerSetWeaponStateEvent> and of its base BSTEventSink<PlayerSetWeaponStateEvent> (src: RTTI)
extern const void* const DAT_142d13f98[];
extern const void* const DAT_142d13f80[];
// the value event source this sink registers with (null once it is gone); its BSTEventSource lives at +0x10
extern char* DAT_145a60590;
// BSTEventSource<PlayerSetWeaponStateEvent>::UnregisterSink
void FUN_140a19540(void* source, void* sink);

// src: RTTI: destructor of BSTValueEventSink<PlayerSetWeaponStateEvent> (unregisters itself, drops the cached value)
void DestroyBSTValueEventSink_PlayerSetWeaponStateEvent(BSTValueEventSink_PlayerSetWeaponStateEvent* sink)
{
    sink->vtable = DAT_142d13f98;
    if (DAT_145a60590) {
        FUN_140a19540(DAT_145a60590 + 0x10, sink);
    }
    bool& has = sink->hasValue;
    if (has) {
        has = false;
    }
    sink->vtable = DAT_142d13f80;
}
}   // namespace f4m_140a13bc0

// @f4 0x140a13c10
namespace f4m_140a13c10 {
// BSTValueEventSink<PlayerWeaponReloadEvent>: an event sink that keeps the last value it was sent.  src: RTTI
struct BSTValueEventSink_PlayerWeaponReloadEvent {
    const void* const* vtable;
    bool value;
    bool hasValue;
};

// vtables of BSTValueEventSink<PlayerWeaponReloadEvent> and of its base BSTEventSink<PlayerWeaponReloadEvent> (src: RTTI)
extern const void* const DAT_142d13f38[];
extern const void* const DAT_142d13f20[];
// the value event source this sink registers with (null once it is gone); its BSTEventSource lives at +0x10
extern char* DAT_145a60570;
// BSTEventSource<PlayerWeaponReloadEvent>::UnregisterSink
void FUN_140a196e0(void* source, void* sink);

// src: RTTI: destructor of BSTValueEventSink<PlayerWeaponReloadEvent> (unregisters itself, drops the cached value)
void DestroyBSTValueEventSink_PlayerWeaponReloadEvent(BSTValueEventSink_PlayerWeaponReloadEvent* sink)
{
    sink->vtable = DAT_142d13f38;
    if (DAT_145a60570) {
        FUN_140a196e0(DAT_145a60570 + 0x10, sink);
    }
    bool& has = sink->hasValue;
    if (has) {
        has = false;
    }
    sink->vtable = DAT_142d13f20;
}
}   // namespace f4m_140a13c10

// @f4 0x140a13c60
namespace f4m_140a13c60 {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const DAT_142c4b900[];
// The event source's singleton pointer.
extern void* DAT_145a60558;

struct EventSource140a13c60 {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10

    void FUN_140a13c60();
};
// BSTEventSource destructor.
void FUN_140a13330(void* source);

// BSTGlobalEvent::EventSource<...> destructor: destroy the source, become a KillSDMEvent sink, clear the singleton.
void EventSource140a13c60::FUN_140a13c60()
{
    FUN_140a13330(source);
    vftable = DAT_142c4b900;
    DAT_145a60558 = NULL;
}
}   // namespace f4m_140a13c60

// @f4 0x140a13c90
namespace f4m_140a13c90 {
struct RegisteredObject140a13c90 { const void* dispatch; void* state; unsigned char cleanupMember; };
void FUN_140a133d0(void* member);
extern const char DAT_142c4b900[];
extern void* DAT_145a60568;

void FUN_140a13c90(RegisteredObject140a13c90* self)
{
    FUN_140a133d0(&self->cleanupMember);
    self->dispatch = DAT_142c4b900;
    DAT_145a60568 = nullptr;
}
}   // namespace f4m_140a13c90

// @f4 0x140a13cc0
namespace f4m_140a13cc0 {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const DAT_142c4b900[];
// The event source's singleton pointer.
extern void* DAT_145a60588;

struct EventSource140a13cc0 {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10

    void FUN_140a13cc0();
};
// BSTEventSource destructor.
void FUN_140a13470(void* source);

// BSTGlobalEvent::EventSource<...> destructor: destroy the source, become a KillSDMEvent sink, clear the singleton.
void EventSource140a13cc0::FUN_140a13cc0()
{
    FUN_140a13470(source);
    vftable = DAT_142c4b900;
    DAT_145a60588 = NULL;
}
}   // namespace f4m_140a13cc0

// @f4 0x140a13cf0
namespace f4m_140a13cf0 {
struct RegisteredObject140a13cf0 { const void* dispatch; void* state; unsigned char cleanupMember; };
void FUN_140a13510(void* member);
extern const char DAT_142c4b900[];
extern void* DAT_145a60598;

void FUN_140a13cf0(RegisteredObject140a13cf0* self)
{
    FUN_140a13510(&self->cleanupMember);
    self->dispatch = DAT_142c4b900;
    DAT_145a60598 = nullptr;
}
}   // namespace f4m_140a13cf0

// @f4 0x140a13d20
namespace f4m_140a13d20 {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const DAT_142c4b900[];
// The event source's singleton pointer.
extern void* DAT_145a60578;

struct EventSource140a13d20 {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10

    void FUN_140a13d20();
};
// BSTEventSource destructor.
void FUN_140a135b0(void* source);

// BSTGlobalEvent::EventSource<...> destructor: destroy the source, become a KillSDMEvent sink, clear the singleton.
void EventSource140a13d20::FUN_140a13d20()
{
    FUN_140a135b0(source);
    vftable = DAT_142c4b900;
    DAT_145a60578 = NULL;
}
}   // namespace f4m_140a13d20

// @f4 0x140a13d50
namespace f4m_140a13d50 {
struct RegisteredObject140a13d50 { const void* dispatch; void* state; unsigned char cleanupMember; };
void FUN_140a13650(void* member);
extern const char DAT_142c4b900[];
extern void* DAT_145a60560;

void FUN_140a13d50(RegisteredObject140a13d50* self)
{
    FUN_140a13650(&self->cleanupMember);
    self->dispatch = DAT_142c4b900;
    DAT_145a60560 = nullptr;
}
}   // namespace f4m_140a13d50

// @f4 0x140a13d80
namespace f4m_140a13d80 {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const DAT_142c4b900[];
// The event source's singleton pointer.
extern void* DAT_145a60580;

struct EventSource140a13d80 {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10

    void FUN_140a13d80();
};
// BSTEventSource destructor.
void FUN_140a136f0(void* source);

// BSTGlobalEvent::EventSource<...> destructor: destroy the source, become a KillSDMEvent sink, clear the singleton.
void EventSource140a13d80::FUN_140a13d80()
{
    FUN_140a136f0(source);
    vftable = DAT_142c4b900;
    DAT_145a60580 = NULL;
}
}   // namespace f4m_140a13d80

// @f4 0x140a13db0
namespace f4m_140a13db0 {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const DAT_142c4b900[];
// The event source's singleton pointer.
extern void* DAT_145a60590;

struct EventSource140a13db0 {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10

    void FUN_140a13db0();
};
// BSTEventSource destructor.
void FUN_140a13790(void* source);

// BSTGlobalEvent::EventSource<...> destructor: destroy the source, become a KillSDMEvent sink, clear the singleton.
void EventSource140a13db0::FUN_140a13db0()
{
    FUN_140a13790(source);
    vftable = DAT_142c4b900;
    DAT_145a60590 = NULL;
}
}   // namespace f4m_140a13db0

// @f4 0x140a13de0
namespace f4m_140a13de0 {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const DAT_142c4b900[];
// The event source's singleton pointer.
extern void* DAT_145a60570;

struct EventSource140a13de0 {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10

    void FUN_140a13de0();
};
// BSTEventSource destructor.
void FUN_140a13830(void* source);

// BSTGlobalEvent::EventSource<...> destructor: destroy the source, become a KillSDMEvent sink, clear the singleton.
void EventSource140a13de0::FUN_140a13de0()
{
    FUN_140a13830(source);
    vftable = DAT_142c4b900;
    DAT_145a60570 = NULL;
}
}   // namespace f4m_140a13de0

// @f4 0x140a13e60
namespace f4m_140a13e60 {
struct HUDAmmoCounter;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

static inline void ClearOptional(unsigned char* a_flag)
{
    if (*a_flag != 0)
    {
        *a_flag = 0;
    }
}

struct HUDAmmoCounter
{
    uint8_t pad0[0xf8];
    unsigned char mf8;
    uint8_t padf9[0x4f];
    unsigned char m148;
    uint8_t pad149[0x53];
    unsigned char m19c;
    uint8_t pad19d[0x7];
    unsigned char m1a4;
    uint8_t pad1a5[0x7];
    unsigned char m1ac;
    uint8_t pad1ad[0x7];
    unsigned char m1b4;
    uint8_t pad1b5[0x3];
    void* m1b8;
    uint8_t pad1c0[0x8];
    unsigned char m1c8;
    uint8_t pad1c9[0xf];
    void* m1d8;
    uint8_t pad1e0[0x1];
    unsigned char m1e1;
    uint8_t pad1e2[0xe];
    void* m1f0;
    uint8_t pad1f8[0x4];
    unsigned char m1fc;
    uint8_t pad1fd[0x13];
    void* m210;
    uint8_t pad218[0x4];
    unsigned char m21c;
};

struct Object2
{
    uint8_t pad0[0x10];
    unsigned char m10;
};

struct Object3
{
    uint8_t pad0[0x10];
    unsigned char m10;
};

struct Object4
{
    uint8_t pad0[0x10];
    unsigned char m10;
};

struct Object5
{
    uint8_t pad0[0x10];
    unsigned char m10;
};

extern Object2* DAT_145a60590;
extern Object3* DAT_145a60580;
extern Object4* DAT_145a60570;
extern Object5* DAT_145a60560;
extern unsigned char DAT_142d13ef0[];
extern unsigned char DAT_142d13f08[];
extern unsigned char DAT_142d13f20[];
extern unsigned char DAT_142d13f38[];
extern unsigned char DAT_142d13f50[];
extern unsigned char DAT_142d13f68[];
extern unsigned char DAT_142d13f80[];
extern unsigned char DAT_142d13f98[];
void FUN_140a04fa0(void*);
void* FUN_140a19200(void*, void*);
void* FUN_140a193a0(void*, void*);
void* FUN_140a19540(void*, void*);
void* FUN_140a196e0(void*, void*);
void* FUN_14210d590(void*);

void FUN_140a13e60(HUDAmmoCounter* apThis)
{
    apThis->m210 = DAT_142d13f98;
    if (DAT_145a60590 != 0)
    {
        FUN_140a19540(&DAT_145a60590->m10, &apThis->m210);
    }
    if (apThis->m21c != 0)
    {
        apThis->m21c = 0;
    }
    apThis->m210 = DAT_142d13f80;
    apThis->m1f0 = DAT_142d13f68;
    if (DAT_145a60580 != 0)
    {
        FUN_140a193a0(&DAT_145a60580->m10, &apThis->m1f0);
    }
    if (apThis->m1fc != 0)
    {
        apThis->m1fc = 0;
    }
    apThis->m1f0 = DAT_142d13f50;
    apThis->m1d8 = DAT_142d13f38;
    if (DAT_145a60570 != 0)
    {
        FUN_140a196e0(&DAT_145a60570->m10, &apThis->m1d8);
    }
    if (apThis->m1e1 != 0)
    {
        apThis->m1e1 = 0;
    }
    apThis->m1d8 = DAT_142d13f20;
    apThis->m1b8 = DAT_142d13f08;
    if (DAT_145a60560 != 0)
    {
        FUN_140a19200(&DAT_145a60560->m10, &apThis->m1b8);
    }
    if (apThis->m1c8 != 0)
    {
        apThis->m1c8 = 0;
    }
    apThis->m1b8 = DAT_142d13ef0;
    ClearOptional(&apThis->m1b4);
    ClearOptional(&apThis->m1ac);
    ClearOptional(&apThis->m1a4);
    ClearOptional(&apThis->m19c);
    FUN_14210d590(&apThis->m148);
    FUN_14210d590(&apThis->mf8);
    FUN_140a04fa0(apThis);
}
}   // namespace f4m_140a13e60
