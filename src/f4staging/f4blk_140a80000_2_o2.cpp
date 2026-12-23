// src/f4staging/f4blk_140a80000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"

// @f4 0x140a82020
namespace f4m_140a82020 {
extern unsigned char DAT_145a65620[];
extern void* DAT_145a65610;
void* FUN_140a82650(void*, void*);

void FUN_140a82020(void* apArg1)
{
    if (DAT_145a65610 == 0)
    {
        DAT_145a65610 = FUN_140a82650(DAT_145a65620, apArg1);
    }
}
}   // namespace f4m_140a82020

// @f4 0x140a82050
namespace f4m_140a82050 {
struct BSTEventSinkCurrentRadsPercentOfLethal;  // BSTEventSink<CurrentRadsPercentOfLethal>

// BSTArray<BSTEventSink<CurrentRadsPercentOfLethal>*, BSTArrayHeapAllocator>
struct BSTEventSinkCurrentRadsPercentOfLethalPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<CurrentRadsPercentOfLethal>*, BSTEventSink<CurrentRadsPercentOfLethal>*>: tells whether two items are the same.
struct BSTEventSinkCurrentRadsPercentOfLethalEqualFunctor {
    bool operator()(const BSTEventSinkCurrentRadsPercentOfLethal* a, const BSTEventSinkCurrentRadsPercentOfLethal* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkCurrentRadsPercentOfLethalPtrArray& array, BSTEventSinkCurrentRadsPercentOfLethal*& key, BSTEventSinkCurrentRadsPercentOfLethalEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkCurrentRadsPercentOfLethal**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140a82050

// @f4 0x140a820b0
namespace f4m_140a820b0 {
// Private type for FUN_140a820b0 (shared headers do not define it yet — Q5 debt).
struct PointerArray {
    void** items;              // 0x000
    char pad0008[8];
    unsigned int count;        // 0x010
};

// True when one of the array's entries equals the referenced candidate;
// reports the first index in found.
bool FUN_140a820b0(PointerArray* self, void* const* candidate)
{
    int found = -1;

    for (unsigned int i = 0; i < self->count; ++i) {
        if (found != -1) {
            break;
        }
        if (self->items[i] == *candidate) {
            found = i;
        }
    }

    return found != -1;
}
}   // namespace f4m_140a820b0

// @f4 0x140a82110
namespace f4m_140a82110 {
struct BSTEventSinkBSTValueRequestEventCurrentRadsPercentOfLethal;  // BSTEventSink<BSTValueRequestEvent<CurrentRadsPercentOfLethal>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<CurrentRadsPercentOfLethal>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventCurrentRadsPercentOfLethalPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<CurrentRadsPercentOfLethal>>*, BSTEventSink<BSTValueRequestEvent<CurrentRadsPercentOfLethal>>*>: tells whether two items are the same.
struct BSTEventSinkBSTValueRequestEventCurrentRadsPercentOfLethalEqualFunctor {
    bool operator()(const BSTEventSinkBSTValueRequestEventCurrentRadsPercentOfLethal* a, const BSTEventSinkBSTValueRequestEventCurrentRadsPercentOfLethal* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkBSTValueRequestEventCurrentRadsPercentOfLethalPtrArray& array, BSTEventSinkBSTValueRequestEventCurrentRadsPercentOfLethal*& key, BSTEventSinkBSTValueRequestEventCurrentRadsPercentOfLethalEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkBSTValueRequestEventCurrentRadsPercentOfLethal**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140a82110

// @f4 0x140a82170
namespace f4m_140a82170 {
struct BSTEventSinkBSTValueRequestEventCurrentRadsPercentOfLethal;  // BSTEventSink<BSTValueRequestEvent<CurrentRadsPercentOfLethal>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<CurrentRadsPercentOfLethal>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventCurrentRadsPercentOfLethalPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkBSTValueRequestEventCurrentRadsPercentOfLethalPtrArray& array, BSTEventSinkBSTValueRequestEventCurrentRadsPercentOfLethal*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBSTValueRequestEventCurrentRadsPercentOfLethal**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140a82170

// @f4 0x140a821d0
namespace f4m_140a821d0 {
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

extern Owner* DAT_145a65610;
extern Owner* DAT_1458cec18;
extern Pool DAT_145a65620;
Owner* FUN_140a82650(Pool* pool, Part* part);
void FUN_140a83170(Part* part, Item* item);

// Creates the global on first use, then hands it the item.
void FUN_140a821d0(Item* item)
{
    if (!DAT_145a65610)
        DAT_145a65610 = FUN_140a82650(&DAT_145a65620, &DAT_1458cec18->part);
    FUN_140a83170(&DAT_145a65610->part, item);
}
}   // namespace f4m_140a821d0

// @f4 0x140a82290
namespace f4m_140a82290 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140a82290(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140a82290

// @f4 0x140a822b0
namespace f4m_140a822b0 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140a822b0(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140a822b0

// @f4 0x140a82300
namespace f4m_140a82300 {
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
struct LockedLists140A82300 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140A82300();
};

// Starts unlocked with empty lists.
LockedLists140A82300::LockedLists140A82300() : flag(false)
{
}
}   // namespace f4m_140a82300

// @f4 0x140a82370
namespace f4m_140a82370 {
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
struct LockedLists140A82370 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140A82370();
};

// Starts unlocked with empty lists.
LockedLists140A82370::LockedLists140A82370() : flag(false)
{
}
}   // namespace f4m_140a82370

// @f4 0x140a824e0
namespace f4m_140a824e0 {
// Value event CurrentRadsPercentOfLethal.  src: RTTI
struct CurrentRadsPercentOfLethal {
    int value;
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

// The cached value and whether it is set.
template <class T>
struct BSTValueState {
    BSTValueState() : hasValue(false) {}

    T value;
    bool hasValue;
};

// Sink that caches the latest value of a value event.  src: RTTI
template <class T>
class BSTValueEventSink : public BSTEventSink<T> {
public:
    BSTValueEventSink();
    virtual int ProcessEvent(const T& event, void* source);

    BSTValueState<T> state;
    bool requested;
    ValueLock lock;
};

// The global event source holder: a header followed by the event source itself.
struct GlobalEventSourceHolder {
    void* vtable;
    void* owner;
    char source[1];
};

extern GlobalEventSourceHolder* DAT_145a65618;
extern GlobalEventSourceHolder* DAT_145a65610;
extern char DAT_145a65690[];
extern char DAT_145a65620[];
extern char* DAT_1458cec18;

GlobalEventSourceHolder* FUN_140a825a0(void* buffer, void* manager);
GlobalEventSourceHolder* FUN_140a82650(void* buffer, void* manager);
void FUN_140a83670(void* source, BSTEventSink<CurrentRadsPercentOfLethal>* sink);
void FUN_140a83170(void* source, BSTValueRequestEvent<CurrentRadsPercentOfLethal>* event);

template <>
BSTValueEventSink<CurrentRadsPercentOfLethal>::BSTValueEventSink() : requested(false)
{
    GlobalEventSourceHolder* holder = DAT_145a65618;
    if (!holder) {
        holder = FUN_140a825a0(DAT_145a65690, DAT_1458cec18 + 0x10);
        DAT_145a65618 = holder;
    }
    FUN_140a83670(holder->source, this);

    BSTValueRequestEvent<CurrentRadsPercentOfLethal> request;
    request.sink = this;
    GlobalEventSourceHolder* requestHolder = DAT_145a65610;
    if (!requestHolder) {
        requestHolder = FUN_140a82650(DAT_145a65620, DAT_1458cec18 + 0x10);
        DAT_145a65610 = requestHolder;
    }
    FUN_140a83170(requestHolder->source, &request);
}
}   // namespace f4m_140a824e0

// @f4 0x140a82730
namespace f4m_140a82730 {
struct BSTEventSinkCurrentRadsPercentOfLethal;  // BSTEventSink<CurrentRadsPercentOfLethal>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<CurrentRadsPercentOfLethal>*, BSTArrayHeapAllocator>
struct BSTEventSinkCurrentRadsPercentOfLethalPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140a82730();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkCurrentRadsPercentOfLethalPtrArray::FUN_140a82730()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140a82730

// @f4 0x140a82770
namespace f4m_140a82770 {
struct BSTEventSinkBSTValueRequestEventCurrentRadsPercentOfLethal;  // BSTEventSink<BSTValueRequestEvent<CurrentRadsPercentOfLethal>>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSTValueRequestEvent<CurrentRadsPercentOfLethal>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventCurrentRadsPercentOfLethalPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140a82770();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSTValueRequestEventCurrentRadsPercentOfLethalPtrArray::FUN_140a82770()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140a82770

// @f4 0x140a827e0
namespace f4m_140a827e0 {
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
void FUN_140a827e0(Object* object) {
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
}   // namespace f4m_140a827e0

// @f4 0x140a82880
namespace f4m_140a82880 {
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
void FUN_140a82880(Object* object) {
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
}   // namespace f4m_140a82880

// @f4 0x140a82980
namespace f4m_140a82980 {
// BSTValueEventSink<CurrentRadsPercentOfLethal>: an event sink that keeps the last value it was sent.  src: RTTI
struct BSTValueEventSink_CurrentRadsPercentOfLethal {
    const void* const* vtable;
    uint32_t value;
    bool hasValue;
};

// vtables of BSTValueEventSink<CurrentRadsPercentOfLethal> and of its base BSTEventSink<CurrentRadsPercentOfLethal> (src: RTTI)
extern const void* const DAT_142d18000[];
extern const void* const DAT_142d17fe8[];
// the value event source this sink registers with (null once it is gone); its BSTEventSource lives at +0x10
extern char* DAT_145a65618;
// BSTEventSource<CurrentRadsPercentOfLethal>::UnregisterSink
void FUN_140a838e0(void* source, void* sink);

// src: RTTI: destructor of BSTValueEventSink<CurrentRadsPercentOfLethal> (unregisters itself, drops the cached value)
void DestroyBSTValueEventSink_CurrentRadsPercentOfLethal(BSTValueEventSink_CurrentRadsPercentOfLethal* sink)
{
    sink->vtable = DAT_142d18000;
    if (DAT_145a65618) {
        FUN_140a838e0(DAT_145a65618 + 0x10, sink);
    }
    bool& has = sink->hasValue;
    if (has) {
        has = false;
    }
    sink->vtable = DAT_142d17fe8;
}
}   // namespace f4m_140a82980

// @f4 0x140a829d0
namespace f4m_140a829d0 {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const DAT_142c4b900[];
// The event source's singleton pointer.
extern void* DAT_145a65618;

struct EventSource140a829d0 {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10

    void FUN_140a829d0();
};
// BSTEventSource destructor.
void FUN_140a827e0(void* source);

// BSTGlobalEvent::EventSource<...> destructor: destroy the source, become a KillSDMEvent sink, clear the singleton.
void EventSource140a829d0::FUN_140a829d0()
{
    FUN_140a827e0(source);
    vftable = DAT_142c4b900;
    DAT_145a65618 = NULL;
}
}   // namespace f4m_140a829d0

// @f4 0x140a82a00
namespace f4m_140a82a00 {
struct RegisteredObject140a82a00 { const void* dispatch; void* state; unsigned char cleanupMember; };
void FUN_140a82880(void* member);
extern const char DAT_142c4b900[];
extern void* DAT_145a65610;

void FUN_140a82a00(RegisteredObject140a82a00* self)
{
    FUN_140a82880(&self->cleanupMember);
    self->dispatch = DAT_142c4b900;
    DAT_145a65610 = nullptr;
}
}   // namespace f4m_140a82a00

// @f4 0x140a82a40
namespace f4m_140a82a40 {
// addr: 0x140a82a40
// src: PC_PDB_2019 0x140a82a40

struct HUDPlayerHealthMeter_140a82a40;

extern "C" {
    void FUN_140a05030(HUDPlayerHealthMeter_140a82a40* thisPtr);
    void FUN_140a06860(void* apSource, void* apSink);
    void FUN_140a838e0(void* apSource, void* apSink);
    void FUN_1420f16d0(void* thisPtr);
    void FUN_141b41e60(void* thisPtr);
}

extern const unsigned char DAT_142d136a0[];
extern const unsigned char DAT_142d136b8[];
extern const unsigned char DAT_142d17fe8[];
extern const unsigned char DAT_142d18000[];
extern unsigned __int64 DAT_145a601c0;
extern unsigned __int64 DAT_145a65618;

struct BSGFxShaderFXTarget_140a82a40 { // src: PC_PDB_2019 0x140a82a40
    void* __vftable;
    unsigned char body[0xA8];
};

struct BSTValueEventSink_ShowingWideSubtitleEvent_140a82a40 { // src: PC_PDB_2019 0x140a82a40
    void* __vftable;
    bool value;
    bool hasValue;
    unsigned __int64 dataLock;
};

struct BSTValueEventSink_CurrentRadsPercentOfLethal_140a82a40 { // src: PC_PDB_2019 0x140a82a40
    void* __vftable;
    float value;
    bool hasValue;
    unsigned __int64 dataLock;
};

struct HUDPlayerHealthMeter_140a82a40 { // src: PC_PDB_2019 0x140a82a40
    unsigned char meterBase[0x330];
    BSGFxShaderFXTarget_140a82a40 Bar_mc;
    const char* unk3E0;
    const char* unk3E8;
    const char* unk3F0;
    unsigned __int64 unk3F8;
    unsigned __int64 unk400;
    BSGFxShaderFXTarget_140a82a40 RadsBar_mc;
    BSTValueEventSink_ShowingWideSubtitleEvent_140a82a40 ShowingWideSubtitle;
    BSTValueEventSink_CurrentRadsPercentOfLethal_140a82a40 RadsPercentOfLethal;
};

// src: RTTI HUDPlayerHealthMeter::~HUDPlayerHealthMeter
void FUN_140a82a40(HUDPlayerHealthMeter_140a82a40* thisPtr)
{
    BSTValueEventSink_CurrentRadsPercentOfLethal_140a82a40* radsSink = &thisPtr->RadsPercentOfLethal;
    radsSink->__vftable = (void*)DAT_142d18000;
    if (DAT_145a65618 != 0) {
        FUN_140a838e0((void*)(DAT_145a65618 + 0x10), radsSink);
    }
    if (radsSink->hasValue) {
        radsSink->hasValue = false;
    }
    radsSink->__vftable = (void*)DAT_142d17fe8;
    BSTValueEventSink_ShowingWideSubtitleEvent_140a82a40* subtitleSink = &thisPtr->ShowingWideSubtitle;
    subtitleSink->__vftable = (void*)DAT_142d136b8;
    if (DAT_145a601c0 != 0) {
        FUN_140a06860((void*)(DAT_145a601c0 + 0x10), subtitleSink);
    }
    if (subtitleSink->hasValue) {
        subtitleSink->hasValue = false;
    }
    subtitleSink->__vftable = (void*)DAT_142d136a0;
    FUN_1420f16d0(&thisPtr->RadsBar_mc);
    FUN_141b41e60(&thisPtr->unk3F0);
    FUN_141b41e60(&thisPtr->unk3E8);
    FUN_141b41e60(&thisPtr->unk3E0);
    FUN_1420f16d0(&thisPtr->Bar_mc);
    FUN_140a05030(thisPtr);
}
}   // namespace f4m_140a82a40

// @f4 0x140a82bb0
namespace f4m_140a82bb0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

struct CurrentRadsPercentOfLethal;

// src: RTTI (BSTEventSink<CurrentRadsPercentOfLethal>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* FUN_140a82bb0(unsigned int flags);
};

template <>
void* BSTEventSink<CurrentRadsPercentOfLethal>::FUN_140a82bb0(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140a82bb0

// @f4 0x140a82c00
namespace f4m_140a82c00 {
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

// src: RTTI (CurrentRadsPercentOfLethal): the event; its value is four bytes.
struct CurrentRadsPercentOfLethal {
    uint32_t value;
};

extern BSTValueEventSourceSingleton<CurrentRadsPercentOfLethal>* DAT_145a65618;  // the event's value source

void FUN_140a838e0(void* eventSource, void* sink) throw();  // removes the sink from the event source

// Takes the sink off the value source and forgets the value it holds.
template <>
inline BSTValueEventSink<CurrentRadsPercentOfLethal>::~BSTValueEventSink()
{
    if (DAT_145a65618) {
        FUN_140a838e0(DAT_145a65618->eventSource, this);
    }
    if (hasValue) {
        hasValue = false;
    }
}

// src: RTTI (slot 0 of BSTValueEventSink<CurrentRadsPercentOfLethal>'s vtable: its scalar deleting destructor, written out).
// Destroys the sink and returns its memory to the engine heap when bit 0 of flags is set.
BSTValueEventSink<CurrentRadsPercentOfLethal>* FUN_140a82c00(BSTValueEventSink<CurrentRadsPercentOfLethal>* sink, uint32_t flags)
{
    sink->BSTValueEventSink<CurrentRadsPercentOfLethal>::~BSTValueEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(sink, false);
    }
    return sink;
}
}   // namespace f4m_140a82c00

// @f4 0x140a82c90
namespace f4m_140a82c90 {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const DAT_142c4b900[];

// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* heap, int* state);
void FUN_141b0f2e0(void* heap, void* block, bool aligned);

// The event source's singleton pointer.
extern void* DAT_145a65618;

struct EventSource140a82c90 {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10 (BSTEventSource)

    EventSource140a82c90* FUN_140a82c90(uint32_t flags);
};
// BSTEventSource destructor.
void FUN_140a827e0(void* source);

// src: RTTI - BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExperienceMeterDisplayEvent> >, virtual function
// slot 0: scalar deleting destructor; clears the singleton.
EventSource140a82c90* EventSource140a82c90::FUN_140a82c90(uint32_t flags)
{
    FUN_140a827e0(source);
    vftable = DAT_142c4b900;
    DAT_145a65618 = NULL;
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
}   // namespace f4m_140a82c90

// @f4 0x140a82d00
namespace f4m_140a82d00 {
extern void* DAT_145a65610;
extern const void* const DAT_142c4b900[];
void FUN_140a82880(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* allocator, int* initializationState);
void FUN_141b0f2e0(void* allocator, void* storage, bool aligned);

// src: RTTI BSTGlobalEventEventSourceBSTValueRequestEventCurrentRadsPercentOfLethal; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSTGlobalEventEventSourceBSTValueRequestEventCurrentRadsPercentOfLethal(void* object, uint32_t flags) {
    FUN_140a82880(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = DAT_142c4b900;
    DAT_145a65610 = nullptr;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140a82d00

// @f4 0x140a82d70
namespace f4m_140a82d70 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140a82a40(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140a82d70(void* apArg1, int apArg2)
{
    FUN_140a82a40(apArg1, apArg2);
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
}   // namespace f4m_140a82d70

// @f4 0x140a82dd0
namespace f4m_140a82dd0 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_140a82dd0(PointerArray* array, void* const& item) {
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
}   // namespace f4m_140a82dd0

// @f4 0x140a82e30
namespace f4m_140a82e30 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_140a82e30(PointerArray* array, void* const& item) {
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
}   // namespace f4m_140a82e30

// @f4 0x140a82e90
namespace f4m_140a82e90 {
struct BSTEventSinkCurrentRadsPercentOfLethal;  // BSTEventSink<CurrentRadsPercentOfLethal>

// BSTArray<BSTEventSink<CurrentRadsPercentOfLethal>*, BSTArrayHeapAllocator>
struct BSTEventSinkCurrentRadsPercentOfLethalPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkCurrentRadsPercentOfLethalPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkCurrentRadsPercentOfLethal*));
}
}   // namespace f4m_140a82e90

// @f4 0x140a82ed0
namespace f4m_140a82ed0 {
struct BSTEventSinkBSTValueRequestEventCurrentRadsPercentOfLethal;  // BSTEventSink<BSTValueRequestEvent<CurrentRadsPercentOfLethal>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<CurrentRadsPercentOfLethal>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventCurrentRadsPercentOfLethalPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBSTValueRequestEventCurrentRadsPercentOfLethalPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBSTValueRequestEventCurrentRadsPercentOfLethal*));
}
}   // namespace f4m_140a82ed0

// @f4 0x140a82f10
namespace f4m_140a82f10 {
struct BSTEventSinkCurrentRadsPercentOfLethal;  // BSTEventSink<CurrentRadsPercentOfLethal>

// BSTArray<BSTEventSink<CurrentRadsPercentOfLethal>*, BSTArrayHeapAllocator>
struct BSTEventSinkCurrentRadsPercentOfLethalPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkCurrentRadsPercentOfLethalPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140a82f10

// @f4 0x140a82f40
namespace f4m_140a82f40 {
struct BSTEventSinkBSTValueRequestEventCurrentRadsPercentOfLethal;  // BSTEventSink<BSTValueRequestEvent<CurrentRadsPercentOfLethal>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<CurrentRadsPercentOfLethal>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventCurrentRadsPercentOfLethalPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSTValueRequestEventCurrentRadsPercentOfLethalPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140a82f40
