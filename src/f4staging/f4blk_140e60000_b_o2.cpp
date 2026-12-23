// src/f4staging/f4blk_140e60000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSScrapArray.h"
#include <new>

// @f4 0x140e6b370
namespace f4m_140e6b370 {
struct Object;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
};


extern int DAT_1438cce00;
extern unsigned char DAT_142d42548[];
extern unsigned char DAT_1438cc980[];
void* FUN_14077b5a0(Object*, int);
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);

void* FUN_140e6b370(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142d42548;
    _InterlockedDecrement((long*)&apArg1->m8);
    FUN_14077b5a0(apArg1, apArg2);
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
}   // namespace f4m_140e6b370

// @f4 0x140e6b3e0
namespace f4m_140e6b3e0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

struct BGSEventProcessedEvent;

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UBGSEventProcessedEvent@@@@)
template <>
class BSTEventSink<BGSEventProcessedEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<BGSEventProcessedEvent>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<BGSEventProcessedEvent>* object, unsigned int flags)
{
    object->BSTEventSink<BGSEventProcessedEvent>::~BSTEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140e6b3e0

// @f4 0x140e6b430
namespace f4m_140e6b430 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace FirstThirdPersonSwitch {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@FirstThirdPersonSwitch@@@@)
template <>
class BSTEventSink<FirstThirdPersonSwitch::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<FirstThirdPersonSwitch::Event>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<FirstThirdPersonSwitch::Event>* object, unsigned int flags)
{
    object->BSTEventSink<FirstThirdPersonSwitch::Event>::~BSTEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140e6b430

// @f4 0x140e6b480
namespace f4m_140e6b480 {
extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;

struct OwnedObject
{
    uint64_t unk00;
    uint64_t unk08;
    void* payload;             // 0x10
};

void FUN_141b0f450(uint64_t* heap, int* state);
void FUN_141b0f2e0(uint64_t* heap, OwnedObject* object, int mode);

void* FUN_140e6b480(OwnedObject* object, uint32_t flags)
{
    object->payload = 0;

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140e6b480

// @f4 0x140e6b4d0
namespace f4m_140e6b4d0 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* apManager, int* apState);
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	volatile long m_uiRefCount;
};

struct Object
{
	char pad00[0x8];
	NiRefObject* p8;
};


Object* FUN_140e6b4d0(Object* apThis, unsigned int auiFlags)
{
	if (NiRefObject* p8 = apThis->p8)
	{
		if (_InterlockedDecrement(&p8->m_uiRefCount) == 0)
			p8->DeleteThis();
	}
	if (auiFlags & 1)
	{
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		DAT_1438cc980.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace f4m_140e6b4d0

// @f4 0x140e6b540
namespace f4m_140e6b540 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141b41e60(void*, int);

void* FUN_140e6b540(void* apArg1, int apArg2)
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
}   // namespace f4m_140e6b540

// @f4 0x140e6b5a0
namespace f4m_140e6b5a0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140e91e50(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140e6b5a0(void* apArg1, int apArg2)
{
    FUN_140e91e50(apArg1, apArg2);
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
}   // namespace f4m_140e6b5a0

// @f4 0x140e6b600
namespace f4m_140e6b600 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140f501a0(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140e6b600(void* apArg1, int apArg2)
{
    FUN_140f501a0(apArg1, apArg2);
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
}   // namespace f4m_140e6b600

// @f4 0x140e6b660
namespace f4m_140e6b660 {
extern char DAT_142c4cc38;
extern long DAT_145c08e70;
extern int DAT_1438cce00;
extern BSSpinLock DAT_1438cc980;
extern void FUN_141b0f450(BSSpinLock*, int*);
extern void FUN_141b0f2e0(BSSpinLock*, void*, int);

// Stand-in (Q5 flagged until include/ has the class).
class Cls140e6b660 {
public:
    void* vtbl;         // +0x00

    Cls140e6b660* FUN_140e6b660(int flags);
};

Cls140e6b660* Cls140e6b660::FUN_140e6b660(int flags)
{
    vtbl = &DAT_142c4cc38;
    _InterlockedDecrement(&DAT_145c08e70);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, this, 0);
    }
    return this;
}
}   // namespace f4m_140e6b660

// @f4 0x140e6b6c0
namespace f4m_140e6b6c0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace FirstThirdPersonSwitch {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@FirstThirdPersonSwitch@@@@)
template <>
class BSTEventSink<FirstThirdPersonSwitch::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (.?AUHandlePlayerPerspectiveSwitchForEyeTracking@?A0x4d4c0cb0@@; in an anonymous namespace in the original)
struct HandlePlayerPerspectiveSwitchForEyeTracking : public BSTEventSink<FirstThirdPersonSwitch::Event> {
public:
    virtual ~HandlePlayerPerspectiveSwitchForEyeTracking() {}
};

// src: RTTI (slot 0 of HandlePlayerPerspectiveSwitchForEyeTracking's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(HandlePlayerPerspectiveSwitchForEyeTracking* object, unsigned int flags)
{
    object->HandlePlayerPerspectiveSwitchForEyeTracking::~HandlePlayerPerspectiveSwitchForEyeTracking();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140e6b6c0

// @f4 0x140e6b710
namespace f4m_140e6b710 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140e6a160(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140e6b710(void* apArg1, int apArg2)
{
    FUN_140e6a160(apArg1, apArg2);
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
}   // namespace f4m_140e6b710

// @f4 0x140e6b770
namespace f4m_140e6b770 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140e84950(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140e6b770(void* apArg1, int apArg2)
{
    FUN_140e84950(apArg1, apArg2);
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
}   // namespace f4m_140e6b770

// @f4 0x140e6b7d0
namespace f4m_140e6b7d0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void FUN_1400eaa30(void* object);

namespace AIProcess
{
// src: RTTI (AIProcess::PendingActorHeadData, vtable slot 0 is its scalar deleting destructor)
	class PendingActorHeadData
	{
	public:
		virtual ~PendingActorHeadData() { FUN_1400eaa30(this); }

		void* FUN_140e6b7d0(unsigned int flags);
	};

	void* PendingActorHeadData::FUN_140e6b7d0(unsigned int flags)
	{
		this->PendingActorHeadData::~PendingActorHeadData();
		if (flags & 1) {
			if (DAT_1438cce00 != 2)
				FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
			FUN_141b0f2e0(&DAT_1438cc980, this, false);
		}
		return this;
	}
}
}   // namespace f4m_140e6b7d0

// @f4 0x140e6b830
namespace f4m_140e6b830 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

struct BGSEventProcessedEvent;

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UBGSEventProcessedEvent@@@@)
template <>
class BSTEventSink<BGSEventProcessedEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (.?AURandomDialogueStoryEventProcessor@?A0x4d4c0cb0@@; in an anonymous namespace in the original)
struct RandomDialogueStoryEventProcessor : public BSTEventSink<BGSEventProcessedEvent> {
public:
    virtual ~RandomDialogueStoryEventProcessor() {}
};

// src: RTTI (slot 0 of RandomDialogueStoryEventProcessor's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(RandomDialogueStoryEventProcessor* object, unsigned int flags)
{
    object->RandomDialogueStoryEventProcessor::~RandomDialogueStoryEventProcessor();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140e6b830

// @f4 0x140e6b880
namespace f4m_140e6b880 {
extern char DAT_142c4cc38;
extern long DAT_145c08e70;
extern int DAT_1438cce00;
extern BSSpinLock DAT_1438cc980;
extern void FUN_141b0f450(BSSpinLock*, int*);
extern void FUN_141b0f2e0(BSSpinLock*, void*, int);

// Stand-in (Q5 flagged until include/ has the class).
class Cls140e6b880 {
public:
    void* vtbl;         // +0x00

    Cls140e6b880* FUN_140e6b880(int flags);
};

Cls140e6b880* Cls140e6b880::FUN_140e6b880(int flags)
{
    vtbl = &DAT_142c4cc38;
    _InterlockedDecrement(&DAT_145c08e70);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, this, 0);
    }
    return this;
}
}   // namespace f4m_140e6b880

// @f4 0x140e6b920
namespace f4m_140e6b920 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_140e6b920(PointerArray* array, void* const& item) {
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
}   // namespace f4m_140e6b920

// @f4 0x140e6ba30
namespace f4m_140e6ba30 {
// `anonymous_namespace'::AttractData
struct Anonymous_namespace_AttractData {
    Anonymous_namespace_AttractData(const Anonymous_namespace_AttractData& other)
    {
        value0 = other.value0;
        value1 = other.value1;
    }

    uint32_t value0;
    uint64_t value1;
};
class ScrapHeap;

// BSTArray<`anonymous_namespace'::AttractData, BSScrapArrayAllocator>
struct Anonymous_namespace_AttractDataArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t Add(Anonymous_namespace_AttractData&& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Moves item to the end of the array (growing the block when needed); returns its index.
uint32_t Anonymous_namespace_AttractDataArrayScrap::Add(Anonymous_namespace_AttractData&& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(Anonymous_namespace_AttractData));
    new (&static_cast<Anonymous_namespace_AttractData*>(data)[index]) Anonymous_namespace_AttractData(static_cast<Anonymous_namespace_AttractData&&>(item));
    return index;
}
}   // namespace f4m_140e6ba30

// @f4 0x140e6ba90
namespace f4m_140e6ba90 {
// The allocator of a small array: the capacity in the top bit of the first word, then either the inline
// storage or the heap block the entries were moved to.
// src: RTTI (BSTSmallArrayHeapAllocator class template)
template <int InlineBytes>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t capacityAndStorage;  // 0x00, bit 31 set while the entries are still inline
    union
    {
        void* inlineEntries[InlineBytes / sizeof(void*)];  // 0x08
        void** heapEntries;                                // 0x08
    };
};

typedef BSTSmallArrayHeapAllocator<16> SmallPointerStorage_140e6ba90;
typedef BSTArrayAllocatorFunctor<SmallPointerStorage_140e6ba90> SmallPointerAllocator_140e6ba90;

// An array of up to 2 pointers held inline, growing to a heap block as needed.
class SmallPointerArray_140e6ba90 : public SmallPointerStorage_140e6ba90
{
public:
    BSTArrayBase base;  // 0x18
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t FUN_140e6ba90(SmallPointerArray_140e6ba90* array, void* const& entry)
{
    const uint32_t capacity = array->capacityAndStorage & 0x7fffffff;
    SmallPointerAllocator_140e6ba90 allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, capacity, sizeof(void*));
    if (index != uint32_t(-1))
    {
        void** entries = array->capacityAndStorage & 0x80000000 ? array->inlineEntries : array->heapEntries;
        new (entries + index) void*(entry);
    }
    return index;
}
}   // namespace f4m_140e6ba90

// @f4 0x140e6bb10
namespace f4m_140e6bb10 {
// The block of a BSTSmallArray: N bytes stored inline while the top bit of capacity is set.  src: RTTI
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    void* GetData() { return (capacity & 0x80000000) ? static_cast<void*>(local) : heap; }

    uint32_t capacity;  // 00
    uint32_t pad04;
    union {
        void* heap;     // 08
        char local[N];
    };
};

// A BSTSmallArray of 4-byte items.
struct SmallArray140e6bb10 {
    BSTSmallArrayHeapAllocator<8> allocator;  // 00
    BSTArrayBase base;                        // 10

    uint32_t FUN_140e6bb10(const uint32_t& item);
};

// BSTSmallArray<T>::push_back: append a copy of `item`; returns its index, or -1 when the array could not grow.
uint32_t SmallArray140e6bb10::FUN_140e6bb10(const uint32_t& item)
{
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<8> > functor(&allocator);
    uint32_t index = base.AddUninitialized(functor, allocator.capacity & 0x7fffffff, sizeof(uint32_t));
    if (index != 0xffffffff)
    {
        new (static_cast<uint32_t*>(allocator.GetData()) + index) uint32_t(item);
    }
    return index;
}
}   // namespace f4m_140e6bb10

// @f4 0x140e6bb90
namespace f4m_140e6bb90 {
// src: reasoned (an entry: a name string, a value and two flags)
struct Entry_140e6bb90
{
    uint8_t  name[8]; // 0x00
    uint32_t value;   // 0x08
    bool     flag0C;  // 0x0C
    bool     flag0D;  // 0x0D
};

void FUN_141b41d70(void* dest, const void* source); // copies the name string

// src: reasoned
struct List_140e6bb90
{
    int32_t          FUN_140e6bb90(const Entry_140e6bb90& entry);
    Entry_140e6bb90* FUN_140e6dba0(); // adds an uninitialised slot

    uint8_t  unk00[0x38];
    int32_t  count; // 0x38
};

// Appends a copy of the entry; returns its index.
int32_t List_140e6bb90::FUN_140e6bb90(const Entry_140e6bb90& entry)
{
    Entry_140e6bb90* slot = FUN_140e6dba0();
    if (slot)
    {
        FUN_141b41d70(slot->name, entry.name);
        slot->value = entry.value;
        slot->flag0C = entry.flag0C;
        slot->flag0D = entry.flag0D;
    }
    return count - 1;
}
}   // namespace f4m_140e6bb90

// @f4 0x140e6bbf0
namespace f4m_140e6bbf0 {
// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* heap, int* state);
void* FUN_141b0efd0(void* heap, size_t size, uint32_t alignment, bool aligned);

// BSSimpleList<T*> node: the item and the next node.
struct ListNode140e6bbf0 {
    explicit ListNode140e6bbf0(void* const& value)
    {
        void* copy = value;
        next = NULL;
        item = copy;
    }

    void* item;               // 00
    ListNode140e6bbf0* next;  // 08

    void FUN_140e6bbf0(void* const& value, ListNode140e6bbf0* (*createNode)(void* value, void* context), void* context);
};

// BSSimpleList::push_back: store `value` in the empty head, or append a node (from `createNode` when given).
void ListNode140e6bbf0::FUN_140e6bbf0(void* const& value, ListNode140e6bbf0* (*createNode)(void* value, void* context), void* context)
{
    if (value == NULL)
    {
        return;
    }
    ListNode140e6bbf0* node = this;
    while (node->next != NULL)
    {
        node = node->next;
    }
    if (node->item != NULL)
    {
        if (createNode != NULL)
        {
            node->next = createNode(value, context);
            return;
        }
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        void* memory = FUN_141b0efd0(DAT_1438cc980, sizeof(ListNode140e6bbf0), 0, false);
        node->next = memory ? new (memory) ListNode140e6bbf0(value) : NULL;
        return;
    }
    node->item = value;
}
}   // namespace f4m_140e6bbf0

// @f4 0x140e6bcc0
namespace f4m_140e6bcc0 {
// Element type of the array; only its pointer is ever stored.
struct BhkNPCollisionObject;

// A BSTArray of bhkNPCollisionObject pointers: the heap block followed by the element count.
struct BhkNPCollisionObjectPtrArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t FUN_140e6bcc0(BhkNPCollisionObjectPtrArray* array)
{
    uint32_t currentCapacity = array->heap.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->heap);
    return array->base.AddUninitialized(allocator, currentCapacity, sizeof(BhkNPCollisionObject*));
}
}   // namespace f4m_140e6bcc0

// @f4 0x140e6bd00
namespace f4m_140e6bd00 {
struct AnimationSpeedInformationTypes_AnimationStateAdjustment;  // AnimationSpeedInformationTypes::AnimationStateAdjustment

// BSTArray<AnimationSpeedInformationTypes::AnimationStateAdjustment, BSTArrayHeapAllocator>
struct AnimationSpeedInformationTypes_AnimationStateAdjustmentArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t AnimationSpeedInformationTypes_AnimationStateAdjustmentArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(AnimationSpeedInformationTypes::AnimationStateAdjustment) */);
}
}   // namespace f4m_140e6bd00

// @f4 0x140e6bd40
namespace f4m_140e6bd40 {
struct Anonymous_namespace_AttractData;  // `anonymous_namespace'::AttractData
class ScrapHeap;

// BSTArray<`anonymous_namespace'::AttractData, BSScrapArrayAllocator>
struct Anonymous_namespace_AttractDataArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t Anonymous_namespace_AttractDataArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(`anonymous_namespace'::AttractData) */);
}
}   // namespace f4m_140e6bd40

// @f4 0x140e6bd80
namespace f4m_140e6bd80 {
// The block of a BSTSmallArray: a few items inline, the top bit of the capacity says which storage is live.
// src: RTTI (class key and template argument); layout: modding community
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t unknown004;
    char storage[N];
};

// src: modding community (BSTSmallArray layout)
class Array : public BSTSmallArrayHeapAllocator<0x10>, public BSTArrayBase {
public:
    uint32_t FUN_140e6bd80();
};

// Makes room for one more item; returns its index.
uint32_t Array::FUN_140e6bd80()
{
    uint32_t oldCapacity = capacity & 0x7fffffff;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x10> > functor(this);
    return AddUninitialized(functor, oldCapacity, 8);
}
}   // namespace f4m_140e6bd80

// @f4 0x140e6bdc0
namespace f4m_140e6bdc0 {
extern const void* const DAT_142c4b9d0[];

// src: REASONED grows the array using the allocator identified by RTTI and returns the new entry index.
uint32_t AppendInlineEntryOfSize4_140e6bdc0(uint8_t* fields) {
    uint32_t capacity = *reinterpret_cast<uint32_t*>(fields) & 0x7fffffff;
    const void* callback[] = {DAT_142c4b9d0, fields};
    return reinterpret_cast<BSTArrayBase*>(fields + 0x10)->AddUninitialized(
        *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(callback), capacity, 0x4);
}
}   // namespace f4m_140e6bdc0

// @f4 0x140e6be00
namespace f4m_140e6be00 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_140e6be00(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_140e6be00

// @f4 0x140e6be60
namespace f4m_140e6be60 {
struct Cursor {
    char* position;
    void* owner;

    Cursor() {}
    Cursor(char* positionValue, void* ownerValue) : position(positionValue), owner(ownerValue) {}
};

struct Container {
    char pad_00[8];
    void* field_08;
    char pad_10[8];
    char* field_18;
    char pad_20[8];
    char* field_28;
    char* field_30;
};

inline Cursor EmptyCursor(Container* container)
{
    char* begin = container->field_28;
    if (container->field_18 != 0) {
        char* limit = container->field_18 + 0x100;
        if (begin >= limit) {
            char* target = *reinterpret_cast<char**>(limit);
            if (target != 0) {
                begin = target;
            }
        }
    }
    return Cursor(begin, 0);
}

inline Cursor FilledCursor(Container* container)
{
    void* owner = container->field_08;
    return Cursor(owner != 0 ? container->field_30 : 0, owner);
}

// Builds a cursor from the container's two position fields and stores it in the result.
Cursor* FUN_140e6be60(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace f4m_140e6be60

// @f4 0x140e6bed0
namespace f4m_140e6bed0 {
struct QueuedDialogueType;  // QueuedDialogueType

// BSTArray<QueuedDialogueType*, BSTArrayHeapAllocator>
struct QueuedDialogueTypePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void QueuedDialogueTypePtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140e6bed0

// @f4 0x140e6bf00
namespace f4m_140e6bf00 {
// The base of the engine's reference-counted objects.  src: PC_PDB_2019 (class name)
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(&refCount);
        if (newRefCount == 0) {
            DeleteThis();
        }
    }

    long refCount;
};

// A counted reference to an object.  src: PC_PDB_2019 (class name)
template <class T>
class NiPointer
{
public:
    ~NiPointer()
    {
        if (object) {
            object->DecRefCount();
        }
    }

    T* object;
};

// src: PC_PDB_2019 (class name)
class ActorKnowledge : public NiRefObject
{
};

// A pair of values.  src: PC_PDB_2019 (class name)
template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

// The engine's dynamic array: the allocator's block followed by the element count.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    void Clear(bool freeMemory);
};

// Destroys every element, optionally frees the block, and empties the array.
// src: PC_PDB_2019 0x140e6bf00
template <class T, class Allocator>
void BSTArray<T, Allocator>::Clear(bool freeMemory)
{
    T* items = static_cast<T*>(this->data);
    if (items) {
        uint32_t count = size;
        for (uint32_t i = 0; i < count; ++i) {
            items[i].~T();
        }
        if (freeMemory) {
            this->Deallocate();
        }
        size = 0;
    }
}

template void BSTArray<BSTTuple<uint32_t, NiPointer<ActorKnowledge> >, BSTArrayHeapAllocator>::Clear(bool);
}   // namespace f4m_140e6bf00

// @f4 0x140e6bf80
namespace f4m_140e6bf80 {
extern "C" void FUN_141b41e60(void*);
extern "C" void FUN_141b111f0(void*);
struct Elem {
    uint64_t v0;
    uint64_t v1;
};
struct Arr {
    Elem* data;
    uint32_t cap;
    uint32_t unk14;
    uint32_t size;
};
void FUN_140e6bf80(Arr* arr, bool freeMem) {
    Elem* p = arr->data;
    if (p) {
        uint32_t n = arr->size;
        if (n) {
            uint64_t cnt = n;
            do {
                FUN_141b41e60(p);
                ++p;
                --cnt;
            } while (cnt);
        }
        if (freeMem) {
            FUN_141b111f0(arr);
        }
        arr->size = 0;
    }
}
}   // namespace f4m_140e6bf80

// @f4 0x140e6bff0
namespace f4m_140e6bff0 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void FUN_141b114b0(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void FUN_140e6bff0(bool enable);
};

void NiCamera::FUN_140e6bff0(bool enable)
{
    if (unk08) {
        if (enable) {
            FUN_141b114b0(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_140e6bff0
