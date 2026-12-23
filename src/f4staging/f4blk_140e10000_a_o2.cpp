// src/f4staging/f4blk_140e10000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include <stdint.h>
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x140e1a030
namespace f4m_140e1a030 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AVIAliasFunctor@TESObjectREFRDef@@)
namespace TESObjectREFRDef {
    class IAliasFunctor {
    public:
        virtual ~IAliasFunctor() {}
    };
}

// src: RTTI (.?AVDispelAliasSpellVisitor@?A0x90e80477@@; in an anonymous namespace in the original)
class DispelAliasSpellVisitor : public TESObjectREFRDef::IAliasFunctor {
public:
    virtual ~DispelAliasSpellVisitor() {}

    void* ScalarDeletingDestructor(unsigned int flags);
};

// src: RTTI (slot 0 of DispelAliasSpellVisitor's vtable: its scalar deleting destructor, written out). Runs the destructor chain,
// which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* DispelAliasSpellVisitor::ScalarDeletingDestructor(unsigned int flags)
{
    this->DispelAliasSpellVisitor::~DispelAliasSpellVisitor();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(this, false);
    }
    return this;
}
}   // namespace f4m_140e1a030

// @f4 0x140e1a080
namespace f4m_140e1a080 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AVMagicItemTraversalFunctor@@)
class MagicItemTraversalFunctor {
public:
    virtual ~MagicItemTraversalFunctor() {}
};

// src: RTTI (.?AVDispelFirstOnlyFunctor@?A0x90e80477@@; in an anonymous namespace in the original)
class DispelFirstOnlyFunctor : public MagicItemTraversalFunctor {
public:
    virtual ~DispelFirstOnlyFunctor() {}

    void* ScalarDeletingDestructor(unsigned int flags);
};

// src: RTTI (slot 0 of DispelFirstOnlyFunctor's vtable: its scalar deleting destructor, written out). Runs the destructor chain,
// which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* DispelFirstOnlyFunctor::ScalarDeletingDestructor(unsigned int flags)
{
    this->DispelFirstOnlyFunctor::~DispelFirstOnlyFunctor();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(this, false);
    }
    return this;
}
}   // namespace f4m_140e1a080

// @f4 0x140e1a0d0
namespace f4m_140e1a0d0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AVForEachSpellVisitor@Actor@@)
class Actor {
public:
    class ForEachSpellVisitor {
    public:
        virtual ~ForEachSpellVisitor() {}

        void* ScalarDeletingDestructor(unsigned int flags);
    };
};

// src: RTTI (slot 0 of Actor::ForEachSpellVisitor's vtable: its scalar deleting destructor, written out). Runs the destructor chain,
// which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* Actor::ForEachSpellVisitor::ScalarDeletingDestructor(unsigned int flags)
{
    this->Actor::ForEachSpellVisitor::~ForEachSpellVisitor();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(this, false);
    }
    return this;
}
}   // namespace f4m_140e1a0d0

// @f4 0x140e1a120
namespace f4m_140e1a120 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AVForEachSpellVisitor@Actor@@)
class Actor {
public:
    class ForEachSpellVisitor {
    public:
        virtual ~ForEachSpellVisitor() {}
    };
};

// src: RTTI (.?AVHasSpellVisitor@@)
class HasSpellVisitor : public Actor::ForEachSpellVisitor {
public:
    virtual ~HasSpellVisitor() {}

    void* ScalarDeletingDestructor(unsigned int flags);
};

// src: RTTI (slot 0 of HasSpellVisitor's vtable: its scalar deleting destructor, written out). Runs the destructor chain,
// which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* HasSpellVisitor::ScalarDeletingDestructor(unsigned int flags)
{
    this->HasSpellVisitor::~HasSpellVisitor();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(this, false);
    }
    return this;
}
}   // namespace f4m_140e1a120

// @f4 0x140e1a170
namespace f4m_140e1a170 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (MagicItemTraversalFunctor, vtable slot 0 is its scalar deleting destructor)
class MagicItemTraversalFunctor
{
public:
	virtual ~MagicItemTraversalFunctor() {}

	void* FUN_140e1a170(unsigned int flags);
};

void* MagicItemTraversalFunctor::FUN_140e1a170(unsigned int flags)
{
	this->MagicItemTraversalFunctor::~MagicItemTraversalFunctor();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140e1a170

// @f4 0x140e1a1c0
namespace f4m_140e1a1c0 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_140e1a1c0(PointerArray* array, void* const& item) {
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
}   // namespace f4m_140e1a1c0

// @f4 0x140e1a220
namespace f4m_140e1a220 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_140e1a220(PointerArray* array, void* const& item) {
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
}   // namespace f4m_140e1a220

// @f4 0x140e1a280
namespace f4m_140e1a280 {
struct BSTEventSinkSoulsTrapped_Event;  // BSTEventSink<SoulsTrapped::Event>

// BSTArray<BSTEventSink<SoulsTrapped::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkSoulsTrapped_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkSoulsTrapped_EventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkSoulsTrapped_Event*));
}
}   // namespace f4m_140e1a280

// @f4 0x140e1a2c0
namespace f4m_140e1a2c0 {
struct BSTEventSinkSpellsLearned_Event;  // BSTEventSink<SpellsLearned::Event>

// BSTArray<BSTEventSink<SpellsLearned::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkSpellsLearned_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkSpellsLearned_EventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkSpellsLearned_Event*));
}
}   // namespace f4m_140e1a2c0

// @f4 0x140e1a300
namespace f4m_140e1a300 {
struct BSTEventSinkSoulsTrapped_Event;  // BSTEventSink<SoulsTrapped::Event>

// BSTArray<BSTEventSink<SoulsTrapped::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkSoulsTrapped_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkSoulsTrapped_EventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140e1a300

// @f4 0x140e1a330
namespace f4m_140e1a330 {
struct BSTEventSinkSpellsLearned_Event;  // BSTEventSink<SpellsLearned::Event>

// BSTArray<BSTEventSink<SpellsLearned::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkSpellsLearned_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkSpellsLearned_EventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140e1a330

// @f4 0x140e1a370
namespace f4m_140e1a370 {
// Does nothing (an empty override or callback).
void FUN_140e1a370()
{
}
}   // namespace f4m_140e1a370

// @f4 0x140e1a380
namespace f4m_140e1a380 {
// Does nothing (an empty override or callback).
void FUN_140e1a380()
{
}
}   // namespace f4m_140e1a380

// @f4 0x140e1a390
namespace f4m_140e1a390 {
// Reasoned: a node in a tree; its depth counting itself (parent at 0x10).
struct FUN_140e1a390_Node
{
    int32_t FUN_140e1a390() const;

    uint8_t             unk00[0x10];
    FUN_140e1a390_Node* parent; // 0x10
};

int32_t FUN_140e1a390_Node::FUN_140e1a390() const
{
    int32_t depth = 1;
    for (const FUN_140e1a390_Node* node = parent; node; node = node->parent)
        ++depth;
    return depth;
}
}   // namespace f4m_140e1a390

// @f4 0x140e1a3b0
namespace f4m_140e1a3b0 {
uint64_t FUN_140e1a3b0(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    if (!(value1 == 0)) {
        const uint32_t value2 = *reinterpret_cast<const uint32_t*>(value1 + 0x18);
        if (!(static_cast<uint32_t>(arg2) >= value2)) {
            const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value1);
            const uint64_t value4 = *reinterpret_cast<const uint64_t*>(value3 + (static_cast<uint64_t>(static_cast<uint32_t>(arg2)) * 8));
            return value4;
        }
        return static_cast<uint64_t>(0);
    }
    return static_cast<uint64_t>(0);
}
}   // namespace f4m_140e1a3b0

// @f4 0x140e1a3d0
namespace f4m_140e1a3d0 {
struct TargetStruct
{
    uint64_t unk00;
    uint64_t unk08;
};

extern "C" bool FUN_140e1a3d0(TargetStruct* self)
{
    if (self->unk08 != 0 || self->unk00 != 0)
    {
        return false;
    }
    return true;
}
}   // namespace f4m_140e1a3d0

// @f4 0x140e1a3f0
namespace f4m_140e1a3f0 {
struct FUN_140e1a3f0_Data
{
    uint32_t unk00;
    uint32_t flags; // 0x04
};

// Reasoned: bit 17 of the flags of the data from virtual 0x400.
class FUN_140e1a3f0_Object
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();
    virtual void Unk00A();
    virtual void Unk00B();
    virtual void Unk00C();
    virtual void Unk00D();
    virtual void Unk00E();
    virtual void Unk00F();
    virtual void Unk010();
    virtual void Unk011();
    virtual void Unk012();
    virtual void Unk013();
    virtual void Unk014();
    virtual void Unk015();
    virtual void Unk016();
    virtual void Unk017();
    virtual void Unk018();
    virtual void Unk019();
    virtual void Unk01A();
    virtual void Unk01B();
    virtual void Unk01C();
    virtual void Unk01D();
    virtual void Unk01E();
    virtual void Unk01F();
    virtual void Unk020();
    virtual void Unk021();
    virtual void Unk022();
    virtual void Unk023();
    virtual void Unk024();
    virtual void Unk025();
    virtual void Unk026();
    virtual void Unk027();
    virtual void Unk028();
    virtual void Unk029();
    virtual void Unk02A();
    virtual void Unk02B();
    virtual void Unk02C();
    virtual void Unk02D();
    virtual void Unk02E();
    virtual void Unk02F();
    virtual void Unk030();
    virtual void Unk031();
    virtual void Unk032();
    virtual void Unk033();
    virtual void Unk034();
    virtual void Unk035();
    virtual void Unk036();
    virtual void Unk037();
    virtual void Unk038();
    virtual void Unk039();
    virtual void Unk03A();
    virtual void Unk03B();
    virtual void Unk03C();
    virtual void Unk03D();
    virtual void Unk03E();
    virtual void Unk03F();
    virtual void Unk040();
    virtual void Unk041();
    virtual void Unk042();
    virtual void Unk043();
    virtual void Unk044();
    virtual void Unk045();
    virtual void Unk046();
    virtual void Unk047();
    virtual void Unk048();
    virtual void Unk049();
    virtual void Unk04A();
    virtual void Unk04B();
    virtual void Unk04C();
    virtual void Unk04D();
    virtual void Unk04E();
    virtual void Unk04F();
    virtual void Unk050();
    virtual void Unk051();
    virtual void Unk052();
    virtual void Unk053();
    virtual void Unk054();
    virtual void Unk055();
    virtual void Unk056();
    virtual void Unk057();
    virtual void Unk058();
    virtual void Unk059();
    virtual void Unk05A();
    virtual void Unk05B();
    virtual void Unk05C();
    virtual void Unk05D();
    virtual void Unk05E();
    virtual void Unk05F();
    virtual void Unk060();
    virtual void Unk061();
    virtual void Unk062();
    virtual void Unk063();
    virtual void Unk064();
    virtual void Unk065();
    virtual void Unk066();
    virtual void Unk067();
    virtual void Unk068();
    virtual void Unk069();
    virtual void Unk06A();
    virtual void Unk06B();
    virtual void Unk06C();
    virtual void Unk06D();
    virtual void Unk06E();
    virtual void Unk06F();
    virtual void Unk070();
    virtual void Unk071();
    virtual void Unk072();
    virtual void Unk073();
    virtual void Unk074();
    virtual void Unk075();
    virtual void Unk076();
    virtual void Unk077();
    virtual void Unk078();
    virtual void Unk079();
    virtual void Unk07A();
    virtual void Unk07B();
    virtual void Unk07C();
    virtual void Unk07D();
    virtual void Unk07E();
    virtual void Unk07F();    virtual FUN_140e1a3f0_Data* GetData(); // 0x400

    uint32_t FUN_140e1a3f0();
};

uint32_t FUN_140e1a3f0_Object::FUN_140e1a3f0()
{
    return (GetData()->flags >> 17) & 1;
}
}   // namespace f4m_140e1a3f0

// @f4 0x140e1a410
namespace f4m_140e1a410 {
struct BSTEventSinkSoulsTrapped_Event;  // BSTEventSink<SoulsTrapped::Event>

// BSTArray<BSTEventSink<SoulsTrapped::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkSoulsTrapped_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkSoulsTrapped_EventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkSoulsTrapped_Event*));
}
}   // namespace f4m_140e1a410

// @f4 0x140e1a440
namespace f4m_140e1a440 {
struct BSTEventSinkSpellsLearned_Event;  // BSTEventSink<SpellsLearned::Event>

// BSTArray<BSTEventSink<SpellsLearned::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkSpellsLearned_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkSpellsLearned_EventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkSpellsLearned_Event*));
}
}   // namespace f4m_140e1a440

// @f4 0x140e1a470
namespace f4m_140e1a470 {
// src: REASONED chooses inline or heap data using the storage flag, then moves the requested elements.
void MoveInlineArrayItemsOfSize8_140e1a470(uint8_t* array, uint32_t dest, uint32_t source, uint32_t count) {
    void* items = (*reinterpret_cast<const uint32_t*>(array) & 0x80000000u)
        ? array + 8 : *reinterpret_cast<void**>(array + 8);
    reinterpret_cast<BSTArrayBase*>(array + 0x10)->MoveItems(items, dest, source, count, 0x8);
}
}   // namespace f4m_140e1a470

// @f4 0x140e1a4b0
namespace f4m_140e1a4b0 {
void FUN_1400244d0(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140e1a4b0Functor {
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
        Unknown140e1a4b0Functor functor;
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

class UnknownEvent140e1a4b0;
class Unknown140e1a4b0;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140e1a4b0 {
public:
    virtual ~UnknownSink140e1a4b0();
    virtual int ProcessEvent(const UnknownEvent140e1a4b0* event, Unknown140e1a4b0* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140e1a4b0 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140e1a4b0*> sinks;
    BSTArray<UnknownSink140e1a4b0*> pendingRegisters;
    BSTArray<UnknownSink140e1a4b0*> pendingUnregisters;
    int8_t notifying;

    void FUN_140e1a4b0(const UnknownEvent140e1a4b0* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140e1a4b0::FUN_140e1a4b0(const UnknownEvent140e1a4b0* event)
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
}   // namespace f4m_140e1a4b0

// @f4 0x140e1a7b0
namespace f4m_140e1a7b0 {
void FUN_1400244d0(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140e1a7b0Functor {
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
        Unknown140e1a7b0Functor functor;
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

class UnknownEvent140e1a7b0;
class Unknown140e1a7b0;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140e1a7b0 {
public:
    virtual ~UnknownSink140e1a7b0();
    virtual int ProcessEvent(const UnknownEvent140e1a7b0* event, Unknown140e1a7b0* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140e1a7b0 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140e1a7b0*> sinks;
    BSTArray<UnknownSink140e1a7b0*> pendingRegisters;
    BSTArray<UnknownSink140e1a7b0*> pendingUnregisters;
    int8_t notifying;

    void FUN_140e1a7b0(const UnknownEvent140e1a7b0* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140e1a7b0::FUN_140e1a7b0(const UnknownEvent140e1a7b0* event)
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
}   // namespace f4m_140e1a7b0

// @f4 0x140e1aab0
namespace f4m_140e1aab0 {
void FUN_1400244d0(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140e1aab0Functor {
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
        Unknown140e1aab0Functor functor;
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

class UnknownEvent140e1aab0;
class Unknown140e1aab0;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140e1aab0 {
public:
    virtual ~UnknownSink140e1aab0();
    virtual int ProcessEvent(const UnknownEvent140e1aab0* event, Unknown140e1aab0* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140e1aab0 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140e1aab0*> sinks;
    BSTArray<UnknownSink140e1aab0*> pendingRegisters;
    BSTArray<UnknownSink140e1aab0*> pendingUnregisters;
    int8_t notifying;

    void FUN_140e1aab0(const UnknownEvent140e1aab0* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140e1aab0::FUN_140e1aab0(const UnknownEvent140e1aab0* event)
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
}   // namespace f4m_140e1aab0

// @f4 0x140e1adb0
namespace f4m_140e1adb0 {
struct Ret {
    void* m_value;
};

extern "C" void* FUN_14006b1f0();
void* FUN_140e1adb0() { return *(void**)((char*)FUN_14006b1f0() + 0x0); }
}   // namespace f4m_140e1adb0

// @f4 0x140e1add0
namespace f4m_140e1add0 {
// Anonymous-namespace hash map lookup: opens with a bucket scan.
// src: string in the executable (staging neighbours) + verified twin 0x1400dabf0

struct HashEntry_140e1add0
{
    unsigned long long key;
    unsigned long long value;
    HashEntry_140e1add0* next;
};

struct HashMap_140e1add0
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeOffset;
    HashEntry_140e1add0* eolPtr;
    unsigned long long unk20;
    HashEntry_140e1add0* entries;

    HashEntry_140e1add0* Find(unsigned long long key)
    {
        if (!entries)
            return 0;
        HashEntry_140e1add0* entry = &entries[(unsigned int)(key >> 3) & (capacity - 1)];
        if (!entry || !entry->next)
            return 0;
        HashEntry_140e1add0* result = 0;
        do
        {
            if (entry->key == key)
            {
                result = entry;
                break;
            }
            entry = entry->next;
        } while (entry && entry != eolPtr);
        return result;
    }

    bool GetAt(unsigned long long key, unsigned long long& value)
    {
        HashEntry_140e1add0* entry = Find(key);
        if (!entry)
            return false;
        value = entry->value;
        return true;
    }
};

extern HashMap_140e1add0 DAT_1437141c0;

unsigned long long FUN_140e1add0(unsigned long long key)
{
    unsigned long long value = 0;
    DAT_1437141c0.GetAt(key, value);
    return value;
}
}   // namespace f4m_140e1add0

// @f4 0x140e1ae30
namespace f4m_140e1ae30 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

unsigned int FUN_140e1ae30(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_140e1ae30

// @f4 0x140e1ae40
namespace f4m_140e1ae40 {
struct UnkObject {
    uint64_t unk00;
    uint16_t unk08;
    uint8_t unk0A;
};

unsigned int FUN_140e1ae40(UnkObject* self) {
    return self->unk0A;
}
}   // namespace f4m_140e1ae40

// @f4 0x140e1ae50
namespace f4m_140e1ae50 {
struct Obj {
    char m_pad_0x0[0x148];
    void* m_value;
};

void* FUN_140e1ae50(Obj* self) { return self->m_value; }
}   // namespace f4m_140e1ae50

// @f4 0x140e1ae60
namespace f4m_140e1ae60 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
};

void* FUN_140e1ae60(UnkObject* self) {
    return self->unk18;
}
}   // namespace f4m_140e1ae60

// @f4 0x140e1ae70
namespace f4m_140e1ae70 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
};

unsigned int FUN_140e1ae70(UnkObject* self) {
    return self->unk10;
}
}   // namespace f4m_140e1ae70

// @f4 0x140e1ae80
namespace f4m_140e1ae80 {
// mov eax, dword ptr [rip -> DAT_14374ab94]. // src: reasoned name

extern "C" { extern int DAT_14374ab94; }

int FUN_140e1ae80(void)
{
    return DAT_14374ab94;
}
}   // namespace f4m_140e1ae80

// @f4 0x140e1ae90
namespace f4m_140e1ae90 {
// mov eax, dword ptr [rip -> DAT_14374ab90]. // src: reasoned name

extern "C" { extern int DAT_14374ab90; }

int FUN_140e1ae90(void)
{
    return DAT_14374ab90;
}
}   // namespace f4m_140e1ae90

// @f4 0x140e1aea0
namespace f4m_140e1aea0 {
// mov eax, dword ptr [rip -> DAT_14374ab98]. // src: reasoned name

extern "C" { extern int DAT_14374ab98; }

int FUN_140e1aea0(void)
{
    return DAT_14374ab98;
}
}   // namespace f4m_140e1aea0

// @f4 0x140e1aeb0
namespace f4m_140e1aeb0 {
struct Record_140e1aeb0
{
    unsigned char unk00;
    unsigned char unk01;
    unsigned char unk02;
    unsigned char unk03;
    unsigned char unk04;
    unsigned char unk05;
    unsigned char unk06;
    unsigned char unk07;
    unsigned char unk08;
    unsigned char unk09;
    unsigned char unk0a;
};
bool FUN_140e1aeb0(const Record_140e1aeb0* record, unsigned char mask)
{
    return (record->unk0a & mask) != 0;
}
}   // namespace f4m_140e1aeb0

// @f4 0x140e1aec0
namespace f4m_140e1aec0 {
// FUN_140e1aec0: returns the 16-bit value at +0x180.
// src: reasoned (name unknown)
struct Object_140e1aec0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint16_t value;  // 180

    uint16_t FUN_140e1aec0();
};

uint16_t Object_140e1aec0::FUN_140e1aec0()
{
    return value;
}
}   // namespace f4m_140e1aec0

// @f4 0x140e1aed0
namespace f4m_140e1aed0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
};

void* FUN_140e1aed0(UnkObject* self) {
    return self->unk18;
}
}   // namespace f4m_140e1aed0

// @f4 0x140e1aee0
namespace f4m_140e1aee0 {
struct Obj {
    char m_pad_0x0[0x8];
    char* m_value;
};

int FUN_140e1aee0(Obj* self) { return self->m_value ? *(int*)(self->m_value + 0x18) : 0; }
}   // namespace f4m_140e1aee0

// @f4 0x140e1aef0
namespace f4m_140e1aef0 {
void FUN_1400244d0(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void FUN_140e1aef0(EventSinkLists* source, void* sink)
{
    if (!sink)
        return;
    FUN_1400244d0(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    uint32_t index = source->pendingUnregisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingUnregisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace f4m_140e1aef0
