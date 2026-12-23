// src/f4staging/f4blk_140a20000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>
#include <intrin.h>

// @f4 0x140a29020
namespace f4m_140a29020 {
void FUN_140a28840(void* apThis);

void* FUN_140a29020(void* apThis)
{
	FUN_140a28840(apThis);
	return apThis;
}
}   // namespace f4m_140a29020

// @f4 0x140a29040
namespace f4m_140a29040 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140a29040(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140a29040

// @f4 0x140a29060
namespace f4m_140a29060 {
struct Arr : BSTArrayHeapAllocator { BSTArrayBase base; };
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(Arr* self);
// Frees the array's block, zeroes its size, and runs the base destructors.
void FUN_140a29060(Arr* self)
{
    if (self->data) {
        self->Deallocate();
        self->base.size = 0;
    }
    FUN_141b10fc0(&self->base);
    FUN_141b11250(self);
}
}   // namespace f4m_140a29060

// @f4 0x140a290a0
namespace f4m_140a290a0 {
struct BSTEventSinkBSTValueRequestEventDirectionalHitIndicatorResultEvent;  // BSTEventSink<BSTValueRequestEvent<DirectionalHitIndicatorResultEvent>>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSTValueRequestEvent<DirectionalHitIndicatorResultEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventDirectionalHitIndicatorResultEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140a290a0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSTValueRequestEventDirectionalHitIndicatorResultEventPtrArray::FUN_140a290a0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140a290a0

// @f4 0x140a290e0
namespace f4m_140a290e0 {
struct BSTEventSinkDirectionalHitIndicatorResultEvent;  // BSTEventSink<DirectionalHitIndicatorResultEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<DirectionalHitIndicatorResultEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkDirectionalHitIndicatorResultEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140a290e0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkDirectionalHitIndicatorResultEventPtrArray::FUN_140a290e0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140a290e0

// @f4 0x140a29120
namespace f4m_140a29120 {
struct BSTTupleUInt64BSPointerHandleActorBSUntypedPointerHandle215;  // BSTTuple<unsigned___int64,BSPointerHandle<Actor,BSUntypedPointerHandle<21,5>>>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTTuple<unsigned___int64,BSPointerHandle<Actor,BSUntypedPointerHandle<21,5>>>, BSTArrayHeapAllocator>
struct BSTTupleUInt64BSPointerHandleActorBSUntypedPointerHandle215Array : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140a29120();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTTupleUInt64BSPointerHandleActorBSUntypedPointerHandle215Array::FUN_140a29120()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140a29120

// @f4 0x140a29160
namespace f4m_140a29160 {
struct HUDDirectionalHitIndicatorData;  // HUDDirectionalHitIndicatorData
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<HUDDirectionalHitIndicatorData, BSTArrayHeapAllocator>
struct HUDDirectionalHitIndicatorDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140a29160();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void HUDDirectionalHitIndicatorDataArray::FUN_140a29160()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140a29160

// @f4 0x140a29210
namespace f4m_140a29210 {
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
    void FUN_140a29210();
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

void ObjectStub::FUN_140a29210()
{
    DestroyOne(&this->third);
    DestroyOne(&this->second);
    DestroyOne(&this->first);
}
}   // namespace f4m_140a29210

// @f4 0x140a292b0
namespace f4m_140a292b0 {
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
    void FUN_140a292b0();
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

void ObjectStub::FUN_140a292b0()
{
    DestroyOne(&this->third);
    DestroyOne(&this->second);
    DestroyOne(&this->first);
}
}   // namespace f4m_140a292b0

// @f4 0x140a29350
namespace f4m_140a29350 {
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
    void FUN_140a29350();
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

void ObjectStub::FUN_140a29350()
{
    DestroyOne(&this->third);
    DestroyOne(&this->second);
    DestroyOne(&this->first);
}
}   // namespace f4m_140a29350

// @f4 0x140a293f0
namespace f4m_140a293f0 {
void FUN_141b10fc0(BSTArrayBase* base);                // BSTArrayBase's destructor
void FUN_141b11250(BSTArrayHeapAllocator* allocator);  // BSTArrayHeapAllocator's destructor

// A BSTArray on the engine heap (one instance of the template; items are trivially destructible).
struct PlainHeapArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name. An optional BSTArray: the array and whether there is one.
struct OptionalHeapArray {
    PlainHeapArray array;  // 00
    bool present;          // 18
};

// src: reasoned name (one instance of an optional reset template). Destroys the held array (freeing its block)
// and clears the flag.
void FUN_140a293f0(OptionalHeapArray* optional)
{
    if (optional->present) {
        if (optional->array.data) {
            optional->array.Deallocate();
            optional->array.size = 0;
        }
        FUN_141b10fc0(&optional->array);
        FUN_141b11250(&optional->array);
        optional->present = false;
    }
}
}   // namespace f4m_140a293f0

// @f4 0x140a294c0
namespace f4m_140a294c0 {
void FUN_141b10fc0(BSTArrayBase* base);                // BSTArrayBase's destructor
void FUN_141b11250(BSTArrayHeapAllocator* allocator);  // BSTArrayHeapAllocator's destructor

// A BSTArray on the engine heap (one instance of the template; items are trivially destructible).
struct PlainHeapArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name. An optional BSTArray: the array and whether there is one.
struct OptionalHeapArray {
    PlainHeapArray array;  // 00
    bool present;          // 18
};

// src: reasoned name (one instance of an optional reset template). Destroys the held array (freeing its block)
// and clears the flag.
void FUN_140a294c0(OptionalHeapArray* optional)
{
    if (optional->present) {
        if (optional->array.data) {
            optional->array.Deallocate();
            optional->array.size = 0;
        }
        FUN_141b10fc0(&optional->array);
        FUN_141b11250(&optional->array);
        optional->present = false;
    }
}
}   // namespace f4m_140a294c0

// @f4 0x140a29580
namespace f4m_140a29580 {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const DAT_142c4b900[];
// The event source's singleton pointer.
extern void* DAT_145a60e70;

struct EventSource140a29580 {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10

    void FUN_140a29580();
};
// BSTEventSource destructor.
void FUN_140a29210(void* source);

// BSTGlobalEvent::EventSource<...> destructor: destroy the source, become a KillSDMEvent sink, clear the singleton.
void EventSource140a29580::FUN_140a29580()
{
    FUN_140a29210(source);
    vftable = DAT_142c4b900;
    DAT_145a60e70 = NULL;
}
}   // namespace f4m_140a29580

// @f4 0x140a295b0
namespace f4m_140a295b0 {
struct EventSource;
struct KillSDMDispatch;

struct KillSDMEventSink
{
    const KillSDMDispatch* dispatch;
    void* listenerState;
    EventSource* source;
};

extern const KillSDMDispatch DAT_142c4b900;
extern KillSDMEventSink* DAT_145a60e78;

void FUN_140a292b0(EventSource** source);

void FUN_140a295b0(KillSDMEventSink* sink)
{
    FUN_140a292b0(&sink->source);
    sink->dispatch = &DAT_142c4b900;
    DAT_145a60e78 = 0;
}
}   // namespace f4m_140a295b0

// @f4 0x140a295e0
namespace f4m_140a295e0 {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const DAT_142c4b900[];
// The event source's singleton pointer.
extern void* DAT_145a60e80;

struct EventSource140a295e0 {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10

    void FUN_140a295e0();
};
// BSTEventSource destructor.
void FUN_140a29350(void* source);

// BSTGlobalEvent::EventSource<...> destructor: destroy the source, become a KillSDMEvent sink, clear the singleton.
void EventSource140a295e0::FUN_140a295e0()
{
    FUN_140a29350(source);
    vftable = DAT_142c4b900;
    DAT_145a60e80 = NULL;
}
}   // namespace f4m_140a295e0

// @f4 0x140a29610
namespace f4m_140a29610 {
void FUN_141b10fc0(BSTArrayBase* base);                // BSTArrayBase's destructor
void FUN_141b11250(BSTArrayHeapAllocator* allocator);  // BSTArrayHeapAllocator's destructor

// A BSTArray on the engine heap (one instance of the template; items are trivially destructible).
struct PlainHeapArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name. An optional BSTArray: the array and whether there is one.
struct OptionalHeapArray {
    PlainHeapArray array;  // 00
    bool present;          // 18
};

// src: reasoned name (one instance of an optional reset template). Destroys the held array (freeing its block)
// and clears the flag.
void FUN_140a29610(OptionalHeapArray* optional)
{
    if (optional->present) {
        if (optional->array.data) {
            optional->array.Deallocate();
            optional->array.size = 0;
        }
        FUN_141b10fc0(&optional->array);
        FUN_141b11250(&optional->array);
        optional->present = false;
    }
}
}   // namespace f4m_140a29610

// @f4 0x140a29650
namespace f4m_140a29650 {
struct Arr : BSTArrayHeapAllocator { BSTArrayBase base; };
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(Arr* self);
// Frees the array's block, zeroes its size, and runs the base destructors.
void FUN_140a29650(Arr* self)
{
    if (self->data) {
        self->Deallocate();
        self->base.size = 0;
    }
    FUN_141b10fc0(&self->base);
    FUN_141b11250(self);
}
}   // namespace f4m_140a29650

// @f4 0x140a29890
namespace f4m_140a29890 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

struct HUDModeEvent;

// src: RTTI (BSTEventSink<HUDModeEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* FUN_140a29890(unsigned int flags);
};

template <>
void* BSTEventSink<HUDModeEvent>::FUN_140a29890(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140a29890

// @f4 0x140a298e0
namespace f4m_140a298e0 {
// The event sink's virtual table.
extern const void* const DAT_142d15370[];

extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;

struct TriggerEnterEventSink
{
    const void* const* vtable; // 0x00
};

void FUN_141b0f450(uint64_t* heap, int* state);
void FUN_141b0f2e0(uint64_t* heap, TriggerEnterEventSink* object, int mode);

void* FUN_140a298e0(TriggerEnterEventSink* sink, uint32_t flags)
{
    sink->vtable = DAT_142d15370;

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, sink, 0);
    }
    return sink;
}
}   // namespace f4m_140a298e0

// @f4 0x140a29930
namespace f4m_140a29930 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140a29500(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140a29930(void* apArg1, int apArg2)
{
    FUN_140a29500(apArg1, apArg2);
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
}   // namespace f4m_140a29930

// @f4 0x140a29990
namespace f4m_140a29990 {
extern void* DAT_145a60e70;
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
extern char DAT_142c4b900;

void FUN_140a29210(void* registration);
void FUN_141b0f450(void* heap, uint32_t* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t flags);

struct EventSinkObject {
    void* vtable;
    uint64_t field_08;
    uint64_t registration;
};

// Deleting destructor: tears down the registration, clears the global
// instance pointer and frees the object when bit 0 of flags is set.
void* FUN_140a29990(EventSinkObject* object, uint32_t flags)
{
    FUN_140a29210(&object->registration);
    object->vtable = &DAT_142c4b900;
    DAT_145a60e70 = 0;
    if ((flags & 1) != 0) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140a29990

// @f4 0x140a29a00
namespace f4m_140a29a00 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, memory, false);
}

template <class Event>
class BSTEventSource;

// Receiver of events of one type.  src: RTTI
template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink() {}
    virtual int ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

// Global engine events.  src: RTTI
struct BSTGlobalEvent
{
    struct KillSDMEvent;
};

// Global event source singleton (BSTGlobalEvent::EventSource<BSTValueRequestEvent<DirectionalHitIndicatorResultEvent>>):
// listens for the kill-singletons event; the instance pointer is cleared on destruction.
class HitIndicatorEventSource : public BSTEventSink<BSTGlobalEvent::KillSDMEvent>
{
public:
    HitIndicatorEventSource* FUN_140a29a00(uint32_t flags);

    uint64_t unk08;
    uint8_t source[0x58];  // 0x10
};

extern HitIndicatorEventSource* DAT_145a60e78;

void FUN_140a292b0(void* source);

// Deleting destructor: tears down the source, the sink base, clears the instance pointer and frees when asked to.
HitIndicatorEventSource* HitIndicatorEventSource::FUN_140a29a00(uint32_t flags)
{
    FUN_140a292b0(source);
    this->BSTEventSink<BSTGlobalEvent::KillSDMEvent>::~BSTEventSink();
    DAT_145a60e78 = 0;
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace f4m_140a29a00

// @f4 0x140a29a70
namespace f4m_140a29a70 {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const DAT_142c4b900[];

// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* heap, int* state);
void FUN_141b0f2e0(void* heap, void* block, bool aligned);

// The event source's singleton pointer.
extern void* DAT_145a60e80;

struct EventSource140a29a70 {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10 (BSTEventSource)

    EventSource140a29a70* FUN_140a29a70(uint32_t flags);
};
// BSTEventSource destructor.
void FUN_140a29350(void* source);

// src: RTTI - BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExperienceMeterDisplayEvent> >, virtual function
// slot 0: scalar deleting destructor; clears the singleton.
EventSource140a29a70* EventSource140a29a70::FUN_140a29a70(uint32_t flags)
{
    FUN_140a29350(source);
    vftable = DAT_142c4b900;
    DAT_145a60e80 = NULL;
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
}   // namespace f4m_140a29a70

// @f4 0x140a29ae0
namespace f4m_140a29ae0 {
extern uint32_t DAT_1438cce00;
extern unsigned char DAT_1438cc980[];

void FUN_141b10fc0(void* p);
void FUN_141b11250(void* p);
void FUN_141b0f450(void* a, void* b);
void FUN_141b0f2e0(void* a, void* b, void* c);

// A BSTArray holder: the allocator occupies offset 0, the lock at 0x10.
class ArrayHolder : public BSTArrayHeapAllocator {
public:
    BSSpinLock lock;

    ArrayHolder* FUN_140a29ae0(uint32_t flags);
};

ArrayHolder* ArrayHolder::FUN_140a29ae0(uint32_t flags) {
    if (data != 0) {
        Deallocate();
        lock.owningThread = 0;
    }
    FUN_141b10fc0(&lock);
    FUN_141b11250(this);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, this, 0);
    }
    return this;
}
}   // namespace f4m_140a29ae0

// @f4 0x140a29b60
namespace f4m_140a29b60 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140a26e60(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140a29b60(void* apArg1, int apArg2)
{
    FUN_140a26e60(apArg1, apArg2);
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
}   // namespace f4m_140a29b60

// @f4 0x140a29bc0
namespace f4m_140a29bc0 {
// BSTEventSink<HUDModeEvent>  // src: PDB 1.10.155
struct HUDModeEvent;
struct BSTEventSink;

// BSTArray<BSTEventSink<HUDModeEvent> *,BSTArrayHeapAllocator>  // src: PDB 1.10.155
struct SinkArray
{
    BSTEventSink** pBuffer; // +0x00
    uint32_t iAllocSize;    // +0x08
    uint32_t pad;           // +0x0c
    BSTArrayBase base;      // +0x10
};

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>  // src: PDB 1.10.155
struct HeapAllocatorFunctor
{
    const void* vftable;
    SinkArray* owner;
};

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>::`vftable'  // src: PDB 1.10.155
extern const unsigned char DAT_142c4a948[];

// BSTArrayBase::AddUninitialized  // src: PDB 1.10.155
uint32_t FUN_141b10d80(BSTArrayBase* base, HeapAllocatorFunctor* functor, uint32_t allocSize, uint32_t itemSize);

// BSTArray<BSTEventSink<HUDModeEvent> *,BSTArrayHeapAllocator>::Add  // src: PDB 1.10.155
uint32_t FUN_140a29bc0(SinkArray* array, BSTEventSink** value)
{
    HeapAllocatorFunctor functor;
    functor.vftable = (const void*)DAT_142c4a948;
    functor.owner = array;
    uint32_t index = FUN_141b10d80(&array->base, &functor, array->iAllocSize, 8u);
    if (index != 0xFFFFFFFFu)
    {
        BSTEventSink** dest = &array->pBuffer[index];
        if (dest != nullptr)
            *dest = *value;
    }
    return index;
}
}   // namespace f4m_140a29bc0

// @f4 0x140a29c20
namespace f4m_140a29c20 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_140a29c20(PointerArray* array, void* const& item) {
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
}   // namespace f4m_140a29c20

// @f4 0x140a29c80
namespace f4m_140a29c80 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_140a29c80(PointerArray* array, void* const& item) {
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
}   // namespace f4m_140a29c80

// @f4 0x140a29ce0
namespace f4m_140a29ce0 {
// BSTTuple<unsigned___int64,BSPointerHandle<Actor,BSUntypedPointerHandle<21,5>>>
struct BSTTupleUInt64BSPointerHandleActorBSUntypedPointerHandle215 {
    BSTTupleUInt64BSPointerHandleActorBSUntypedPointerHandle215(const BSTTupleUInt64BSPointerHandleActorBSUntypedPointerHandle215& other)
    {
        value0 = other.value0;
        value1 = other.value1;
    }

    uint64_t value0;
    uint32_t value1;
};

// BSTArray<BSTTuple<unsigned___int64,BSPointerHandle<Actor,BSUntypedPointerHandle<21,5>>>, BSTArrayHeapAllocator>
struct BSTTupleUInt64BSPointerHandleActorBSUntypedPointerHandle215Array : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const BSTTupleUInt64BSPointerHandleActorBSUntypedPointerHandle215& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t BSTTupleUInt64BSPointerHandleActorBSUntypedPointerHandle215Array::Add(const BSTTupleUInt64BSPointerHandleActorBSUntypedPointerHandle215& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTTupleUInt64BSPointerHandleActorBSUntypedPointerHandle215));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTTupleUInt64BSPointerHandleActorBSUntypedPointerHandle215*>(data)[index]) BSTTupleUInt64BSPointerHandleActorBSUntypedPointerHandle215(item);
    }
    return index;
}
}   // namespace f4m_140a29ce0

// @f4 0x140a29d40
namespace f4m_140a29d40 {
// HUDDirectionalHitIndicatorData
struct HUDDirectionalHitIndicatorData {
    HUDDirectionalHitIndicatorData(const HUDDirectionalHitIndicatorData& other)
    {
        value0 = other.value0;
        value1 = other.value1;
        value2 = other.value2;
        value3 = other.value3;
        value4 = other.value4;
    }

    uint64_t value0;
    uint32_t value1;
    uint32_t value2;
    uint32_t value3;
    uint8_t value4;
};

// BSTArray<HUDDirectionalHitIndicatorData, BSTArrayHeapAllocator>
struct HUDDirectionalHitIndicatorDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const HUDDirectionalHitIndicatorData& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t HUDDirectionalHitIndicatorDataArray::Add(const HUDDirectionalHitIndicatorData& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(HUDDirectionalHitIndicatorData));
    if (index != (uint32_t)-1) {
        new (&static_cast<HUDDirectionalHitIndicatorData*>(data)[index]) HUDDirectionalHitIndicatorData(item);
    }
    return index;
}
}   // namespace f4m_140a29d40

// @f4 0x140a29dd0
namespace f4m_140a29dd0 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::AddUninitialized, one instance of the template). Makes room for one more item
// through the heap allocator's functor and returns its index, or -1.
uint32_t FUN_140a29dd0(PointerArray* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, sizeof(void*));
}
}   // namespace f4m_140a29dd0

// @f4 0x140a29e10
namespace f4m_140a29e10 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::AddUninitialized, one instance of the template). Makes room for one more item
// through the heap allocator's functor and returns its index, or -1.
uint32_t FUN_140a29e10(PointerArray* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, sizeof(void*));
}
}   // namespace f4m_140a29e10

// @f4 0x140a29e50
namespace f4m_140a29e50 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::AddUninitialized, one instance of the template). Makes room for one more item
// through the heap allocator's functor and returns its index, or -1.
uint32_t FUN_140a29e50(PointerArray* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, sizeof(void*));
}
}   // namespace f4m_140a29e50

// @f4 0x140a29e90
namespace f4m_140a29e90 {
// A BSTArray of 0x10-byte items on the engine heap (allocator at +0, count at +0x10).
struct HeapArray10 : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T>::AddUninitialized, one instance of the template). Makes room for one more
// 0x10-byte item through the heap allocator's functor and returns its index, or -1.
uint32_t FUN_140a29e90(HeapArray10* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, 0x10);
}
}   // namespace f4m_140a29e90

// @f4 0x140a29ed0
namespace f4m_140a29ed0 {
// A BSTArray of 0x18-byte items on the engine heap (allocator at +0, count at +0x10).
struct HeapArray18 : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T>::AddUninitialized, one instance of the template). Makes room for one more
// 0x18-byte item through the heap allocator's functor and returns its index, or -1.
uint32_t FUN_140a29ed0(HeapArray18* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, 0x18);
}
}   // namespace f4m_140a29ed0

// @f4 0x140a29f10
namespace f4m_140a29f10 {
extern __int64 DAT_1458cec18;
extern __int64 DAT_145a60e80;
extern unsigned char DAT_145a60f70[];
void FUN_1400244d0(__int64, int);
void FUN_140a28840(__int64, __int64);
__int64 FUN_140a28ed0(__int64, __int64);
void FUN_140a2a590(__int64, __int64);
void FUN_141b10fc0(__int64);
void FUN_141b111f0(__int64);
void FUN_141b11250(__int64);

void FUN_140a29f10(__int64 obj)
{
    struct Locals {
        __int64 first;
        __int64 second;
        int third;
        int fourth;
        unsigned char fifth;
        char sixth;
        char seventh;
        char eighth;
        int ninth;
        __int64 tenth;
        __int64 eleventh;
        int twelfth;
        int item13;
        unsigned char item14;
        char item15;
        char item16;
        char item17;
        int item18;
    } locals;
    __int64 ptr;
    __int64 value;
    __int64 value2;
    __int64 value3;
    __int64 value4;
    __int64 value5;
    unsigned int value6;
    ptr = obj + 40;
    FUN_1400244d0(ptr, 0);
    if (*(unsigned char*)((char*)obj + 0x20) != 0) {
        value = obj + 8;
        value2 = (__int64)&locals;
        locals.fifth = (unsigned char)0;
        FUN_140a28840(value2, value);
        value3 = DAT_145a60e80;
        locals.fifth = 1;
        if (value3 == 0) {
            value3 = FUN_140a28ed0((__int64)DAT_145a60f70, DAT_1458cec18 + 16);
            DAT_145a60e80 = value3;
        }
        FUN_140a2a590(value3 + 16, (__int64)&locals);
        if (locals.fifth == (unsigned char)0) goto done;
        if (locals.first != 0) {
            FUN_141b111f0((__int64)&locals);
            locals.third = (unsigned int)0;
        }
        FUN_141b10fc0((__int64)&locals.third);
        value4 = (__int64)&locals;
    } else {
        value5 = DAT_145a60e80;
        locals.item14 = (unsigned char)0;
        if (value5 == 0) {
            value5 = FUN_140a28ed0((__int64)DAT_145a60f70, DAT_1458cec18 + 16);
            DAT_145a60e80 = value5;
        }
        FUN_140a2a590(value5 + 16, (__int64)&locals.tenth);
        if (locals.item14 == (unsigned char)0) goto done;
        if (locals.tenth != 0) {
            FUN_141b111f0((__int64)&locals.tenth);
            locals.twelfth = (unsigned int)0;
        }
        FUN_141b10fc0((__int64)&locals.twelfth);
        value4 = (__int64)&locals.tenth;
    }
    FUN_141b11250(value4);
    done:
    if (ptr != 0) {
        value6 = *(int*)((char*)ptr + 4);
        if (value6 + -1 == 0) {
            *(int*)ptr = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)((char*)ptr + 4), (long)0, (long)(int)value6);
            return;
        }
        _InterlockedDecrement((long*)((char*)ptr + 4));
    }
}
}   // namespace f4m_140a29f10
