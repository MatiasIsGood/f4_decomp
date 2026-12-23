// src/f4staging/f4blk_140a70000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x140a7c010
namespace f4m_140a7c010 {
struct Manager140a7c010 {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source140a7c010 {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager140a7c010* DAT_145a65198;
extern Source140a7c010* DAT_1458cec18;
extern char DAT_145a65220[];
Manager140a7c010* FUN_140a77f90(void* storage, void* source);
void FUN_140a7f760(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void FUN_140a7c010(void* item)
{
    Manager140a7c010* manager = DAT_145a65198;
    if (manager == NULL)
    {
        manager = FUN_140a77f90(DAT_145a65220, DAT_1458cec18->data);
        DAT_145a65198 = manager;
    }
    FUN_140a7f760(manager->items, item);
}
}   // namespace f4m_140a7c010

// @f4 0x140a7c1a0
namespace f4m_140a7c1a0 {
struct Manager140a7c1a0 {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source140a7c1a0 {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager140a7c1a0* DAT_145a65378;
extern Source140a7c1a0* DAT_1458cec18;
extern char DAT_145a65410[];
Manager140a7c1a0* FUN_140a7cea0(void* storage, void* source);
void FUN_140a807b0(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void FUN_140a7c1a0(void* item)
{
    Manager140a7c1a0* manager = DAT_145a65378;
    if (manager == NULL)
    {
        manager = FUN_140a7cea0(DAT_145a65410, DAT_1458cec18->data);
        DAT_145a65378 = manager;
    }
    FUN_140a807b0(manager->items, item);
}
}   // namespace f4m_140a7c1a0

// @f4 0x140a7c290
namespace f4m_140a7c290 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140a7c290(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140a7c290

// @f4 0x140a7c2b0
namespace f4m_140a7c2b0 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140a7c2b0(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140a7c2b0

// @f4 0x140a7c2d0
namespace f4m_140a7c2d0 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140a7c2d0(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140a7c2d0

// @f4 0x140a7c2f0
namespace f4m_140a7c2f0 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140a7c2f0(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140a7c2f0

// @f4 0x140a7c310
namespace f4m_140a7c310 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140a7c310(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140a7c310

// @f4 0x140a7c400
namespace f4m_140a7c400 {
// The array halves' constructors.  src: BSTArray.h note
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        FUN_141b10fd0(&heap);
        FUN_141b10d00(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140A7C400 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140A7C400();
};

// Starts unlocked with empty lists.
LockedLists140A7C400::LockedLists140A7C400() : flag(false)
{
}
}   // namespace f4m_140a7c400

// @f4 0x140a7c470
namespace f4m_140a7c470 {
// The array halves' constructors.  src: BSTArray.h note
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        FUN_141b10fd0(&heap);
        FUN_141b10d00(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140A7C470 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140A7C470();
};

// Starts unlocked with empty lists.
LockedLists140A7C470::LockedLists140A7C470() : flag(false)
{
}
}   // namespace f4m_140a7c470

// @f4 0x140a7c4e0
namespace f4m_140a7c4e0 {
// The array halves' constructors.  src: BSTArray.h note
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        FUN_141b10fd0(&heap);
        FUN_141b10d00(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140A7C4E0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140A7C4E0();
};

// Starts unlocked with empty lists.
LockedLists140A7C4E0::LockedLists140A7C4E0() : flag(false)
{
}
}   // namespace f4m_140a7c4e0

// @f4 0x140a7c550
namespace f4m_140a7c550 {
// The array halves' constructors.  src: BSTArray.h note
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        FUN_141b10fd0(&heap);
        FUN_141b10d00(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140A7C550 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140A7C550();
};

// Starts unlocked with empty lists.
LockedLists140A7C550::LockedLists140A7C550() : flag(false)
{
}
}   // namespace f4m_140a7c550

// @f4 0x140a7c5c0
namespace f4m_140a7c5c0 {
// The array halves' constructors.  src: BSTArray.h note
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        FUN_141b10fd0(&heap);
        FUN_141b10d00(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140A7C5C0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140A7C5C0();
};

// Starts unlocked with empty lists.
LockedLists140A7C5C0::LockedLists140A7C5C0() : flag(false)
{
}
}   // namespace f4m_140a7c5c0

// @f4 0x140a7c650
namespace f4m_140a7c650 {
extern "C" void FUN_141b41d70(void* self, const void* other);

struct BSFixedString_140a7c650 {
    void* unk00;
    uint64_t unk08;
    uint8_t unk10;
    uint8_t unk11;
    uint8_t unk12;
    uint8_t pad13;
    uint32_t unk14;
    uint8_t unk18;
};

extern "C" BSFixedString_140a7c650* FUN_140a7c650(BSFixedString_140a7c650* self, const BSFixedString_140a7c650* other)
{
    self->unk18 = 0;
    FUN_141b41d70(self, other);
    self->unk08 = other->unk08;
    self->unk10 = other->unk10;
    self->unk11 = other->unk11;
    self->unk12 = other->unk12;
    self->unk18 = 1;
    return self;
}
}   // namespace f4m_140a7c650

// @f4 0x140a7c8d0
namespace f4m_140a7c8d0 {
extern "C" void FUN_141b41d70(void* self, const void* other);

struct BSFixedString_140a7c650 {
    void* unk00;
    uint64_t unk08;
    uint8_t unk10;
    uint8_t unk11;
    uint8_t unk12;
    uint8_t pad13;
    uint32_t unk14;
    uint8_t unk18;
};

extern "C" BSFixedString_140a7c650* FUN_140a7c8d0(BSFixedString_140a7c650* self, const BSFixedString_140a7c650* other)
{
    self->unk18 = 0;
    FUN_141b41d70(self, other);
    self->unk08 = other->unk08;
    self->unk10 = other->unk10;
    self->unk11 = other->unk11;
    self->unk12 = other->unk12;
    self->unk18 = 1;
    return self;
}
}   // namespace f4m_140a7c8d0

// @f4 0x140a7c930
namespace f4m_140a7c930 {
// Value event ShowingDialogueSpeechChallengeAnim.  src: RTTI
class ShowingDialogueSpeechChallengeAnim {
public:
    bool value;
};

// Request sent to the value source asking it to resend its current value.  src: RTTI
template <class T>
class BSTValueRequestEvent {
public:
    void* sink;
};

// Event sink interface.  src: RTTI
template <class T>
class BSTEventSink {
public:
    virtual int ProcessEvent(const T& event, void* source) = 0;
};

// Spin lock guarding the cached value.
struct ValueLock {
    ValueLock() {
        lock.owningThread = 0;
        lock.lockCount = 0;
    }

    volatile BSSpinLock lock;
};

// The cached value and its flags.
template <class T>
struct BSTValueState {
    BSTValueState() : hasValue(false), requested(false) {}

    T value;
    bool hasValue;
    bool requested;
};

// Sink that caches the latest value of a value event.  src: RTTI
template <class T>
class BSTValueEventSink : public BSTEventSink<T> {
public:
    BSTValueEventSink();
    virtual int ProcessEvent(const T& event, void* source);

    BSTValueState<T> state;
    ValueLock lock;
};

// The global event source holder: a header followed by the event source itself.
struct GlobalEventSourceHolder {
    void* vtable;
    void* owner;
    char source[1];
};

extern GlobalEventSourceHolder* DAT_145a65388;
extern GlobalEventSourceHolder* DAT_145a65390;
extern char DAT_145a654f0[];
extern char DAT_145a65560[];
extern char* DAT_1458cec18;

GlobalEventSourceHolder* FUN_140a7cdf0(void* buffer, void* manager);
GlobalEventSourceHolder* FUN_140a7cc90(void* buffer, void* manager);
void FUN_140a80450(void* source, BSTEventSink<ShowingDialogueSpeechChallengeAnim>* sink);
void FUN_140a7ee60(void* source, BSTValueRequestEvent<ShowingDialogueSpeechChallengeAnim>* event);

template <>
BSTValueEventSink<ShowingDialogueSpeechChallengeAnim>::BSTValueEventSink()
{
    GlobalEventSourceHolder* holder = DAT_145a65388;
    if (!holder) {
        holder = FUN_140a7cdf0(DAT_145a654f0, DAT_1458cec18 + 0x10);
        DAT_145a65388 = holder;
    }
    FUN_140a80450(holder->source, this);

    BSTValueRequestEvent<ShowingDialogueSpeechChallengeAnim> request;
    request.sink = this;
    GlobalEventSourceHolder* requestHolder = DAT_145a65390;
    if (!requestHolder) {
        requestHolder = FUN_140a7cc90(DAT_145a65560, DAT_1458cec18 + 0x10);
        DAT_145a65390 = requestHolder;
    }
    FUN_140a7ee60(requestHolder->source, &request);
}
}   // namespace f4m_140a7c930

// @f4 0x140a7c9e0
namespace f4m_140a7c9e0 {
// Value event ShowingPerkVaultBoyState.  src: RTTI
class ShowingPerkVaultBoyState {
public:
    bool value;
};

// Request sent to the value source asking it to resend its current value.  src: RTTI
template <class T>
class BSTValueRequestEvent {
public:
    void* sink;
};

// Event sink interface.  src: RTTI
template <class T>
class BSTEventSink {
public:
    virtual int ProcessEvent(const T& event, void* source) = 0;
};

// Spin lock guarding the cached value.
struct ValueLock {
    ValueLock() {
        lock.owningThread = 0;
        lock.lockCount = 0;
    }

    volatile BSSpinLock lock;
};

// The cached value and its flags.
template <class T>
struct BSTValueState {
    BSTValueState() : hasValue(false), requested(false) {}

    T value;
    bool hasValue;
    bool requested;
};

// Sink that caches the latest value of a value event.  src: RTTI
template <class T>
class BSTValueEventSink : public BSTEventSink<T> {
public:
    BSTValueEventSink();
    virtual int ProcessEvent(const T& event, void* source);

    BSTValueState<T> state;
    ValueLock lock;
};

// The global event source holder: a header followed by the event source itself.
struct GlobalEventSourceHolder {
    void* vtable;
    void* owner;
    char source[1];
};

extern GlobalEventSourceHolder* DAT_145a651a8;
extern GlobalEventSourceHolder* DAT_145a65190;
extern char DAT_145a65300[];
extern char DAT_145a651b0[];
extern char* DAT_1458cec18;

GlobalEventSourceHolder* FUN_140a78040(void* buffer, void* manager);
GlobalEventSourceHolder* FUN_140a77ee0(void* buffer, void* manager);
void FUN_140a80600(void* source, BSTEventSink<ShowingPerkVaultBoyState>* sink);
void FUN_140a7f160(void* source, BSTValueRequestEvent<ShowingPerkVaultBoyState>* event);

template <>
BSTValueEventSink<ShowingPerkVaultBoyState>::BSTValueEventSink()
{
    GlobalEventSourceHolder* holder = DAT_145a651a8;
    if (!holder) {
        holder = FUN_140a78040(DAT_145a65300, DAT_1458cec18 + 0x10);
        DAT_145a651a8 = holder;
    }
    FUN_140a80600(holder->source, this);

    BSTValueRequestEvent<ShowingPerkVaultBoyState> request;
    request.sink = this;
    GlobalEventSourceHolder* requestHolder = DAT_145a65190;
    if (!requestHolder) {
        requestHolder = FUN_140a77ee0(DAT_145a651b0, DAT_1458cec18 + 0x10);
        DAT_145a65190 = requestHolder;
    }
    FUN_140a7f160(requestHolder->source, &request);
}
}   // namespace f4m_140a7c9e0

// @f4 0x140a7ca90
namespace f4m_140a7ca90 {
// Value event ShowingVATSCritAnim.  src: RTTI
class ShowingVATSCritAnim {
public:
    bool value;
};

// Request sent to the value source asking it to resend its current value.  src: RTTI
template <class T>
class BSTValueRequestEvent {
public:
    void* sink;
};

// Event sink interface.  src: RTTI
template <class T>
class BSTEventSink {
public:
    virtual int ProcessEvent(const T& event, void* source) = 0;
};

// Spin lock guarding the cached value.
struct ValueLock {
    ValueLock() {
        lock.owningThread = 0;
        lock.lockCount = 0;
    }

    volatile BSSpinLock lock;
};

// The cached value and its flags.
template <class T>
struct BSTValueState {
    BSTValueState() : hasValue(false), requested(false) {}

    T value;
    bool hasValue;
    bool requested;
};

// Sink that caches the latest value of a value event.  src: RTTI
template <class T>
class BSTValueEventSink : public BSTEventSink<T> {
public:
    BSTValueEventSink();
    virtual int ProcessEvent(const T& event, void* source);

    BSTValueState<T> state;
    ValueLock lock;
};

// The global event source holder: a header followed by the event source itself.
struct GlobalEventSourceHolder {
    void* vtable;
    void* owner;
    char source[1];
};

extern GlobalEventSourceHolder* DAT_145a65378;
extern GlobalEventSourceHolder* DAT_145a65380;
extern char DAT_145a65410[];
extern char DAT_145a65480[];
extern char* DAT_1458cec18;

GlobalEventSourceHolder* FUN_140a7cea0(void* buffer, void* manager);
GlobalEventSourceHolder* FUN_140a7cd40(void* buffer, void* manager);
void FUN_140a807b0(void* source, BSTEventSink<ShowingVATSCritAnim>* sink);
void FUN_140a7f460(void* source, BSTValueRequestEvent<ShowingVATSCritAnim>* event);

template <>
BSTValueEventSink<ShowingVATSCritAnim>::BSTValueEventSink()
{
    GlobalEventSourceHolder* holder = DAT_145a65378;
    if (!holder) {
        holder = FUN_140a7cea0(DAT_145a65410, DAT_1458cec18 + 0x10);
        DAT_145a65378 = holder;
    }
    FUN_140a807b0(holder->source, this);

    BSTValueRequestEvent<ShowingVATSCritAnim> request;
    request.sink = this;
    GlobalEventSourceHolder* requestHolder = DAT_145a65380;
    if (!requestHolder) {
        requestHolder = FUN_140a7cd40(DAT_145a65480, DAT_1458cec18 + 0x10);
        DAT_145a65380 = requestHolder;
    }
    FUN_140a7f460(requestHolder->source, &request);
}
}   // namespace f4m_140a7ca90

// @f4 0x140a7cb40
namespace f4m_140a7cb40 {
extern "C" void* DAT_142d17d90[];
extern "C" uint8_t* DAT_145a651a0;
extern "C" uint8_t* DAT_1458cec18;
extern "C" uint8_t DAT_145a65290[];
extern "C" uint8_t* FUN_140a77e30(void* guard, uint8_t* arg);
extern "C" void FUN_140a802a0(void* mgrPlus10, void* self);
extern "C" void FUN_140a7e540(void* self);

struct LockFields_140a7cb40 {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;
    LockFields_140a7cb40() : owningThread(0), lockCount(0) {}
};

struct PadBase_140a7cb40 {
    uint8_t pad00[0x18];
    uint8_t flag;
    PadBase_140a7cb40() { flag = 0; }
};

struct EventSink_140a7cb40 {
    void* vtbl;
    EventSink_140a7cb40() { vtbl = DAT_142d17d90; }
};

struct EventSource_140a7cb40 : EventSink_140a7cb40, PadBase_140a7cb40 {
    uint8_t pad_mid[0x7];
    LockFields_140a7cb40 lock;
    EventSource_140a7cb40();
};

// Constructs the 7_BSTValueEventSource_VHUDPerkVaultBoySwfDisplay value event source and registers it with its manager.
// src: reasoned name
EventSource_140a7cb40::EventSource_140a7cb40()
{
    if (!DAT_145a651a0) {
        DAT_145a651a0 = FUN_140a77e30(DAT_145a65290, DAT_1458cec18 + 0x10);
    }
    FUN_140a802a0(DAT_145a651a0 + 0x10, this);
    FUN_140a7e540(this);
}
}   // namespace f4m_140a7cb40

// @f4 0x140a7cf80
namespace f4m_140a7cf80 {
extern "C" void FUN_141b41d70(void* self, const void* other);

struct BSFixedString_140a7c650 {
    void* unk00;
    uint64_t unk08;
    uint8_t unk10;
    uint8_t unk11;
    uint8_t unk12;
    uint8_t pad13;
    uint32_t unk14;
    uint8_t unk18;
};

extern "C" BSFixedString_140a7c650* FUN_140a7cf80(BSFixedString_140a7c650* self, const BSFixedString_140a7c650* other)
{
    self->unk18 = 0;
    FUN_141b41d70(self, other);
    self->unk08 = other->unk08;
    self->unk10 = other->unk10;
    self->unk11 = other->unk11;
    self->unk12 = other->unk12;
    self->unk18 = 1;
    return self;
}
}   // namespace f4m_140a7cf80
