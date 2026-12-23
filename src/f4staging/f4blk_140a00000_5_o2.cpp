// src/f4staging/f4blk_140a00000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <memory>
#include <new>
#include <stdint.h>
#include "MemoryManager.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x140a05030
namespace f4m_140a05030 {
class BSFixedStringCS {
public:
    ~BSFixedStringCS();

    const char* data;
};

template <class T>
class BSTOptional {
public:
    ~BSTOptional()
    {
        if (engaged) {
            Get().~T();
            engaged = false;
        }
    }

    T& Get() { return *reinterpret_cast<T*>(&storage); }

    uint64_t storage;
    bool engaged;
};

class BSGFxShaderFXTarget {
public:
    virtual ~BSGFxShaderFXTarget();

    uint64_t unk08[21];
};

class HUDComponentBase {
public:
    virtual ~HUDComponentBase();

    uint64_t unk08[30];
};

class HUDMeterBase : public HUDComponentBase {
public:
    virtual ~HUDMeterBase();
    void FUN_140a05030();

    BSGFxShaderFXTarget DisplayText;
    BSGFxShaderFXTarget BarMC;
    BSGFxShaderFXTarget BracketMC;
    std::unique_ptr<BSGFxShaderFXTarget> OptionalBarMC;
    BSTOptional<BSFixedStringCS> CurrentLabelText;
};

// The body of HUDMeterBase::~HUDMeterBase(): members in reverse order, then the base.
void HUDMeterBase::FUN_140a05030()
{
    CurrentLabelText.~BSTOptional();
    OptionalBarMC.~unique_ptr();
    BracketMC.BSGFxShaderFXTarget::~BSGFxShaderFXTarget();
    BarMC.BSGFxShaderFXTarget::~BSGFxShaderFXTarget();
    DisplayText.BSGFxShaderFXTarget::~BSGFxShaderFXTarget();
    HUDComponentBase::~HUDComponentBase();
}
}   // namespace f4m_140a05030

// @f4 0x140a050c0
namespace f4m_140a050c0 {
void FUN_141b41e60(uint64_t);
void FUN_141b111f0(uint64_t);
void FUN_141b10fc0(uint64_t);
void FUN_141b11250(uint64_t);

void FUN_140a050c0(int64_t *argument1)

{
  int64_t value1;
  uint64_t value2;
  
  value1 = *argument1;
  if (value1 != 0) {
    if (*(uint32_t *)(argument1 + 2) != 0) {
      value2 = (uint64_t)*(uint32_t *)(argument1 + 2);
      do {
        FUN_141b41e60((uint64_t)(value1));
        value1 = value1 + 8;
        value2 = value2 - 1;
      } while (value2 != 0);
    }
    FUN_141b111f0((uint64_t)(argument1));
    *(uint32_t *)(argument1 + 2) = 0;
  }
  FUN_141b10fc0((uint64_t)(argument1 + 2));
  FUN_141b11250((uint64_t)(argument1));
  return;
}
}   // namespace f4m_140a050c0

// @f4 0x140a05240
namespace f4m_140a05240 {
struct MeleeAttackJustReleasedEvent;
template <class Event> struct BSTEventSink { virtual ~BSTEventSink() {} };
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager*, int32_t*);
void FUN_141b0f2e0(MemoryManager*, void*, bool);
BSTEventSink<MeleeAttackJustReleasedEvent>* FUN_140a05240(BSTEventSink<MeleeAttackJustReleasedEvent>* sink, unsigned int flags)
{
    sink->BSTEventSink<MeleeAttackJustReleasedEvent>::~BSTEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, sink, false);
    }
    return sink;
}
}   // namespace f4m_140a05240

// @f4 0x140a05290
namespace f4m_140a05290 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

class ShowingWideSubtitleEvent;

// src: RTTI (BSTEventSink<ShowingWideSubtitleEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* FUN_140a05290(unsigned int flags);
};

template <>
void* BSTEventSink<ShowingWideSubtitleEvent>::FUN_140a05290(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140a05290

// @f4 0x140a052e0
namespace f4m_140a052e0 {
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

// src: RTTI (ShowingWideSubtitleEvent): the event; its value is one byte.
class ShowingWideSubtitleEvent {
public:
    uint8_t value;
};

extern BSTValueEventSourceSingleton<ShowingWideSubtitleEvent>* DAT_145a601c0;  // the event's value source

void FUN_140a06860(void* eventSource, void* sink) throw();  // removes the sink from the event source

// Takes the sink off the value source and forgets the value it holds.
template <>
inline BSTValueEventSink<ShowingWideSubtitleEvent>::~BSTValueEventSink()
{
    if (DAT_145a601c0) {
        FUN_140a06860(DAT_145a601c0->eventSource, this);
    }
    if (hasValue) {
        hasValue = false;
    }
}

// src: RTTI (slot 0 of BSTValueEventSink<ShowingWideSubtitleEvent>'s vtable: its scalar deleting destructor, written out).
// Destroys the sink and returns its memory to the engine heap when bit 0 of flags is set.
BSTValueEventSink<ShowingWideSubtitleEvent>* FUN_140a052e0(BSTValueEventSink<ShowingWideSubtitleEvent>* sink, uint32_t flags)
{
    sink->BSTValueEventSink<ShowingWideSubtitleEvent>::~BSTValueEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(sink, false);
    }
    return sink;
}
}   // namespace f4m_140a052e0

// @f4 0x140a05370
namespace f4m_140a05370 {
extern void* DAT_145a601b8;
extern const void* const DAT_142c4b900[];
void FUN_140a04bb0(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* allocator, int* initializationState);
void FUN_141b0f2e0(void* allocator, void* storage, bool aligned);

// src: RTTI EventSourceOfMeleeAttackJustReleasedEvent; REASONED destroys the object and conditionally releases its storage.
void* DeleteEventSourceOfMeleeAttackJustReleasedEvent(void* object, uint32_t flags) {
    FUN_140a04bb0(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = DAT_142c4b900;
    DAT_145a601b8 = nullptr;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140a05370

// @f4 0x140a053e0
namespace f4m_140a053e0 {
extern void* DAT_145a601c8;
extern const void* const DAT_142c4b900[];
void FUN_140a04c50(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* allocator, int* initializationState);
void FUN_141b0f2e0(void* allocator, void* storage, bool aligned);

// src: RTTI BSTGlobalEventEventSourceBSTValueRequestEventShowingWideSubtitleEvent; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSTGlobalEventEventSourceBSTValueRequestEventShowingWideSubtitleEvent(void* object, uint32_t flags) {
    FUN_140a04c50(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = DAT_142c4b900;
    DAT_145a601c8 = nullptr;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140a053e0

// @f4 0x140a05450
namespace f4m_140a05450 {
extern void* DAT_145a601c0;
extern const void* const DAT_142c4b900[];
void FUN_140a04cf0(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* allocator, int* initializationState);
void FUN_141b0f2e0(void* allocator, void* storage, bool aligned);

// src: RTTI EventSourceOfShowingWideSubtitleEvent; REASONED destroys the object and conditionally releases its storage.
void* DeleteEventSourceOfShowingWideSubtitleEvent(void* object, uint32_t flags) {
    FUN_140a04cf0(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = DAT_142c4b900;
    DAT_145a601c0 = nullptr;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140a05450

// @f4 0x140a054c0
namespace f4m_140a054c0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140a03580(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140a054c0(void* apArg1, int apArg2)
{
    FUN_140a03580(apArg1, apArg2);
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
}   // namespace f4m_140a054c0

// @f4 0x140a05520
namespace f4m_140a05520 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141b41e60(void*, int);

void* FUN_140a05520(void* apArg1, int apArg2)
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
}   // namespace f4m_140a05520

// @f4 0x140a05580
namespace f4m_140a05580 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_140a05580(PointerArray* array, void* const& item) {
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
}   // namespace f4m_140a05580

// @f4 0x140a055e0
namespace f4m_140a055e0 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_140a055e0(PointerArray* array, void* const& item) {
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
}   // namespace f4m_140a055e0

// @f4 0x140a05640
namespace f4m_140a05640 {
// Vtable of the heap-allocator functor.  src: RTTI
extern const unsigned char DAT_142c4a948[];

namespace {

// Event shown when a wide subtitle appears.  src: PDB 1.10.155
struct ShowingWideSubtitleEvent;

// A sink for game events.  src: PDB 1.10.155
template <class Event>
struct BSTEventSink;

// Array of wide-subtitle event sinks with a heap allocator.  src: PDB 1.10.155
struct ShowingWideSubtitleSinkArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Stored vtable pointer and owner of an allocator functor.
struct AllocatorFunctorStorage {
    const void* vftable;
    ShowingWideSubtitleSinkArray* allocator;
};

}  // namespace

// BSTArray<BSTEventSink<ShowingWideSubtitleEvent> *,BSTArrayHeapAllocator>::Add  src: PDB 1.10.155
uint32_t FUN_140a05640(ShowingWideSubtitleSinkArray* this_, BSTEventSink<ShowingWideSubtitleEvent>** apValue)
{
    AllocatorFunctorStorage arFunctor;
    arFunctor.vftable = DAT_142c4a948;
    arFunctor.allocator = this_;
    uint32_t uiAllocSize = this_->capacity;
    uint32_t index = this_->AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(arFunctor), uiAllocSize, 8);
    if (index != 0xFFFFFFFFu) {
        BSTEventSink<ShowingWideSubtitleEvent>** slot =
            reinterpret_cast<BSTEventSink<ShowingWideSubtitleEvent>**>(this_->data) + index;
        if (slot != nullptr)
            *slot = *apValue;
    }
    return index;
}
}   // namespace f4m_140a05640

// @f4 0x140a056a0
namespace f4m_140a056a0 {
// The element type: the array holds pointers to keywords.
struct Keyword;

// The array object: the heap block and its capacity, followed by the element count.
struct KeywordPointerArray
{
    BSTArrayHeapAllocator storage;  // 0x00
    BSTArrayBase base;              // 0x10
};

// Appends one keyword pointer, growing the array first when it is full, and returns its index.
uint32_t FUN_140a056a0(KeywordPointerArray* array, Keyword* const& keyword)
{
    const uint32_t capacity = array->storage.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->storage);
    const uint32_t index = array->base.AddUninitialized(allocator, capacity, 8);
    new (static_cast<Keyword**>(array->storage.data) + index) Keyword*(keyword);
    return index;
}
}   // namespace f4m_140a056a0

// @f4 0x140a05700
namespace f4m_140a05700 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::AddUninitialized, one instance of the template). Makes room for one more item
// through the heap allocator's functor and returns its index, or -1.
uint32_t FUN_140a05700(PointerArray* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, sizeof(void*));
}
}   // namespace f4m_140a05700

// @f4 0x140a05740
namespace f4m_140a05740 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::AddUninitialized, one instance of the template). Makes room for one more item
// through the heap allocator's functor and returns its index, or -1.
uint32_t FUN_140a05740(PointerArray* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, sizeof(void*));
}
}   // namespace f4m_140a05740

// @f4 0x140a05780
namespace f4m_140a05780 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::AddUninitialized, one instance of the template). Makes room for one more item
// through the heap allocator's functor and returns its index, or -1.
uint32_t FUN_140a05780(PointerArray* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, sizeof(void*));
}
}   // namespace f4m_140a05780

// @f4 0x140a057c0
namespace f4m_140a057c0 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::AddUninitialized, one instance of the template). Makes room for one more item
// through the heap allocator's functor and returns its index, or -1.
uint32_t FUN_140a057c0(PointerArray* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, sizeof(void*));
}
}   // namespace f4m_140a057c0

// @f4 0x140a05800
namespace f4m_140a05800 {
struct BSTEventSinkMeleeAttackJustReleasedEvent;  // BSTEventSink<MeleeAttackJustReleasedEvent>

// BSTArray<BSTEventSink<MeleeAttackJustReleasedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkMeleeAttackJustReleasedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkMeleeAttackJustReleasedEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140a05800

// @f4 0x140a05830
namespace f4m_140a05830 {
struct BSTEventSinkBSTValueRequestEventShowingWideSubtitleEvent;  // BSTEventSink<BSTValueRequestEvent<ShowingWideSubtitleEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingWideSubtitleEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventShowingWideSubtitleEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSTValueRequestEventShowingWideSubtitleEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140a05830

// @f4 0x140a05860
namespace f4m_140a05860 {
struct BSTEventSinkShowingWideSubtitleEvent;  // BSTEventSink<ShowingWideSubtitleEvent>

// BSTArray<BSTEventSink<ShowingWideSubtitleEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkShowingWideSubtitleEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkShowingWideSubtitleEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140a05860

// @f4 0x140a05890
namespace f4m_140a05890 {
struct FixedString
{
    const void* entry;
};

struct StringArray
{
    FixedString* entries;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t count;
};

void FUN_141b41e60(FixedString* value);
void FUN_141b111f0(StringArray* array);

void FUN_140a05890(StringArray* array, bool releaseStorage)
{
    FixedString* current = array->entries;
    if (current)
    {
        const uint32_t count = array->count;
        if (count)
        {
            size_t remaining = count;
            do
            {
                FUN_141b41e60(current);
                ++current;
            } while (--remaining);
        }

        if (releaseStorage)
            FUN_141b111f0(array);
        array->count = 0;
    }
}
}   // namespace f4m_140a05890

// @f4 0x140a05900
namespace f4m_140a05900 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    uint8_t unk08;
};

void FUN_141b427e0(NiAVObject* object);

void FUN_140a05900(NiAVObject* apArg1)
{
    if (apArg1->unk08 != 0) {
        FUN_141b427e0(apArg1);
        apArg1->unk08 = 0;
    }
}
}   // namespace f4m_140a05900

// @f4 0x140a05980
namespace f4m_140a05980 {
void FUN_141b41e60(void* element);  // BSFixedString's destructor (releases the handle)

// src: reasoned name. One 0x8-byte element.
struct StringElement {
    char unk[0x8];
};

// src: reasoned name. An array of elements.
struct StringElementArray {
    StringElement* data;  // 00
};

// src: reasoned name (one instance of an array template). Destroys count elements from the index.
void FUN_140a05980(StringElementArray* array, uint32_t index, uint32_t count)
{
    StringElement* element = array->data + index;
    if (count) {
        uint64_t left = count;
        do {
            FUN_141b41e60(element);
            ++element;
        } while (--left);
    }
}
}   // namespace f4m_140a05980

// @f4 0x140a059c0
namespace f4m_140a059c0 {
extern "C" {
    void FUN_141b427e0(void* param);
}

void FUN_140a059c0(void* param) {
    FUN_141b427e0(param);
    ((uint8_t*)param)[8] = 0;
}
}   // namespace f4m_140a059c0

// @f4 0x140a059e0
namespace f4m_140a059e0 {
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

// src: reasoned name. An optional event value: the value and whether there is one.
template <class Event>
struct OptionalEventValue {
    // Takes the other value, or becomes empty when the other is empty (an optional-style assignment).
    OptionalEventValue& operator=(const OptionalEventValue& other)
    {
        if (&other != this) {
            if (other.present) {
                if (present) {
                    value = other.value;
                } else {
                    value = other.value;
                    present = true;
                }
            } else if (present) {
                present = false;
            }
        }
        return *this;
    }

    Event value;   // 00
    bool present;  // 01
};

// src: reasoned name. BSTValueEventSink<Event> seen as its fields: the held value, a changed flag and the lock
// guarding them.
template <class Event>
struct ValueEventSinkFields {
    void* vtable;                      // 00
    OptionalEventValue<Event> value;   // 08
    bool changed;                      // 0A
    char pad0B;                        // 0B
    BSSpinLock lock;                   // 0C
};

// src: reasoned name (one instance of the BSTValueEventSink<Event> template for a one-byte event; which event this
// copy belongs to is not recorded anywhere it can be read from). Whether the sink holds a value equal to the given
// one, checked under the sink's lock.
bool FUN_140a059e0(ValueEventSinkFields<uint8_t>* sink, const uint8_t* value)
{
    BSAutoSpinLock locker(&sink->lock);
    bool same = false;
    if (sink->value.present) {
        same = sink->value.value == *value;
    }
    return same;
}
}   // namespace f4m_140a059e0

// @f4 0x140a05a60
namespace f4m_140a05a60 {
// BSTGlobalEvent::EventSource<MeleeAttackJustReleasedEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceMeleeAttackJustReleasedEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceMeleeAttackJustReleasedEvent();
};

extern BSTGlobalEvent_EventSourceMeleeAttackJustReleasedEvent* g_145a601b8;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<MeleeAttackJustReleasedEvent>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceMeleeAttackJustReleasedEventSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceMeleeAttackJustReleasedEventSingleton::KillSDM()
{
    if (g_145a601b8) {
        g_145a601b8->~BSTGlobalEvent_EventSourceMeleeAttackJustReleasedEvent();
        g_145a601b8 = nullptr;
    }
}
}   // namespace f4m_140a05a60

// @f4 0x140a05a90
namespace f4m_140a05a90 {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingWideSubtitleEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventShowingWideSubtitleEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventShowingWideSubtitleEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventShowingWideSubtitleEvent* g_145a601c8;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingWideSubtitleEvent>>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventShowingWideSubtitleEventSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventShowingWideSubtitleEventSingleton::KillSDM()
{
    if (g_145a601c8) {
        g_145a601c8->~BSTGlobalEvent_EventSourceBSTValueRequestEventShowingWideSubtitleEvent();
        g_145a601c8 = nullptr;
    }
}
}   // namespace f4m_140a05a90

// @f4 0x140a05ac0
namespace f4m_140a05ac0 {
// BSTGlobalEvent::EventSource<ShowingWideSubtitleEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceShowingWideSubtitleEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceShowingWideSubtitleEvent();
};

extern BSTGlobalEvent_EventSourceShowingWideSubtitleEvent* g_145a601c0;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<ShowingWideSubtitleEvent>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceShowingWideSubtitleEventSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceShowingWideSubtitleEventSingleton::KillSDM()
{
    if (g_145a601c0) {
        g_145a601c0->~BSTGlobalEvent_EventSourceShowingWideSubtitleEvent();
        g_145a601c0 = nullptr;
    }
}
}   // namespace f4m_140a05ac0

// @f4 0x140a05af0
namespace f4m_140a05af0 {
// BSTGlobalEvent::EventSource<MeleeAttackJustReleasedEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceMeleeAttackJustReleasedEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceMeleeAttackJustReleasedEvent();
};

extern BSTGlobalEvent_EventSourceMeleeAttackJustReleasedEvent* g_145a601b8;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<MeleeAttackJustReleasedEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<MeleeAttackJustReleasedEvent>>>>
struct BSTGlobalEvent_EventSourceMeleeAttackJustReleasedEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceMeleeAttackJustReleasedEventSDMBase::KillSDM()
{
    if (g_145a601b8) {
        g_145a601b8->~BSTGlobalEvent_EventSourceMeleeAttackJustReleasedEvent();
        g_145a601b8 = nullptr;
    }
}
}   // namespace f4m_140a05af0

// @f4 0x140a05b20
namespace f4m_140a05b20 {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingWideSubtitleEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventShowingWideSubtitleEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventShowingWideSubtitleEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventShowingWideSubtitleEvent* g_145a601c8;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingWideSubtitleEvent>>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingWideSubtitleEvent>>>>>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventShowingWideSubtitleEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventShowingWideSubtitleEventSDMBase::KillSDM()
{
    if (g_145a601c8) {
        g_145a601c8->~BSTGlobalEvent_EventSourceBSTValueRequestEventShowingWideSubtitleEvent();
        g_145a601c8 = nullptr;
    }
}
}   // namespace f4m_140a05b20

// @f4 0x140a05b50
namespace f4m_140a05b50 {
// BSTGlobalEvent::EventSource<ShowingWideSubtitleEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceShowingWideSubtitleEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceShowingWideSubtitleEvent();
};

extern BSTGlobalEvent_EventSourceShowingWideSubtitleEvent* g_145a601c0;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ShowingWideSubtitleEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ShowingWideSubtitleEvent>>>>
struct BSTGlobalEvent_EventSourceShowingWideSubtitleEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceShowingWideSubtitleEventSDMBase::KillSDM()
{
    if (g_145a601c0) {
        g_145a601c0->~BSTGlobalEvent_EventSourceShowingWideSubtitleEvent();
        g_145a601c0 = nullptr;
    }
}
}   // namespace f4m_140a05b50

// @f4 0x140a05b80
namespace f4m_140a05b80 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::MoveItems, one instance of the template). Moves count items from srcIndex to
// destIndex inside the block.
void FUN_140a05b80(PointerArray* array, uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    array->MoveItems(array->data, destIndex, srcIndex, count, sizeof(void*));
}
}   // namespace f4m_140a05b80

// @f4 0x140a05bb0
namespace f4m_140a05bb0 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::MoveItems, one instance of the template). Moves count items from srcIndex to
// destIndex inside the block.
void FUN_140a05bb0(PointerArray* array, uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    array->MoveItems(array->data, destIndex, srcIndex, count, sizeof(void*));
}
}   // namespace f4m_140a05bb0

// @f4 0x140a05be0
namespace f4m_140a05be0 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::MoveItems, one instance of the template). Moves count items from srcIndex to
// destIndex inside the block.
void FUN_140a05be0(PointerArray* array, uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    array->MoveItems(array->data, destIndex, srcIndex, count, sizeof(void*));
}
}   // namespace f4m_140a05be0

// @f4 0x140a05c10
namespace f4m_140a05c10 {
void FUN_1400244d0(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140a05c10Functor {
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
        Unknown140a05c10Functor functor;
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

class UnknownEvent140a05c10;
class Unknown140a05c10;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140a05c10 {
public:
    virtual ~UnknownSink140a05c10();
    virtual int ProcessEvent(const UnknownEvent140a05c10* event, Unknown140a05c10* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140a05c10 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140a05c10*> sinks;
    BSTArray<UnknownSink140a05c10*> pendingRegisters;
    BSTArray<UnknownSink140a05c10*> pendingUnregisters;
    int8_t notifying;

    void FUN_140a05c10(const UnknownEvent140a05c10* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140a05c10::FUN_140a05c10(const UnknownEvent140a05c10* event)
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
}   // namespace f4m_140a05c10

// @f4 0x140a05f20
namespace f4m_140a05f20 {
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

// src: reasoned name. An optional event value: the value and whether there is one.
template <class Event>
struct OptionalEventValue {
    // Takes the other value, or becomes empty when the other is empty (an optional-style assignment).
    OptionalEventValue& operator=(const OptionalEventValue& other)
    {
        if (&other != this) {
            if (other.present) {
                if (present) {
                    value = other.value;
                } else {
                    value = other.value;
                    present = true;
                }
            } else if (present) {
                present = false;
            }
        }
        return *this;
    }

    Event value;   // 00
    bool present;  // 01
};

// src: reasoned name. BSTValueEventSink<Event> seen as its fields: the held value, a changed flag and the lock
// guarding them.
template <class Event>
struct ValueEventSinkFields {
    void* vtable;                      // 00
    OptionalEventValue<Event> value;   // 08
    bool changed;                      // 0A
    char pad0B;                        // 0B
    BSSpinLock lock;                   // 0C
};

// src: RTTI (ShowingWideSubtitleEvent): the event; its value is one byte.
class ShowingWideSubtitleEvent {
public:
    uint8_t value;
};

// src: reasoned name (BSTValueEventSink<ShowingWideSubtitleEvent>, called from its ProcessEvent at 0x140a05fc0). Stores the value
// sent and marks it changed, under the sink's lock.
void FUN_140a05f20(ValueEventSinkFields<ShowingWideSubtitleEvent>* sink, const OptionalEventValue<ShowingWideSubtitleEvent>* value)
{
    BSAutoSpinLock locker(&sink->lock);
    sink->value = *value;
    sink->changed = true;
}
}   // namespace f4m_140a05f20

// @f4 0x140a05fc0
namespace f4m_140a05fc0 {
void FUN_140a05f20();

int FUN_140a05fc0()
{
    FUN_140a05f20();
    return 0;
}
}   // namespace f4m_140a05fc0

// @f4 0x140a05fd0
namespace f4m_140a05fd0 {
class SharedObjectForShutdown {
public:
    virtual void Destroy(bool releaseStorage);
};
extern SharedObjectForShutdown* DAT_145a601b8;
void FUN_14002fe80(void* target, void* source);

// src: REASONED; Runs the callback and releases the static object.
int FUN_140a05fd0(void* source, void*, void* target) {
    FUN_14002fe80(target, source);
    if (DAT_145a601b8) {
        DAT_145a601b8->Destroy(false);
        DAT_145a601b8 = nullptr;
    }
    return 0;
}
}   // namespace f4m_140a05fd0
