// src/f4staging/f4blk_141090000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <new>

// @f4 0x14109c040
namespace f4m_14109c040 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatTargetLocationSearchResult;

void FUN_141093c70(CombatTargetLocationSearchResult* object);  // CombatTargetLocationSearchResult's destructor

// src: RTTI (slot 0 of CombatTargetLocationSearchResult's vtable, .?AVCombatTargetLocationSearchResult@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatTargetLocationSearchResult* object, unsigned int flags)
{
    FUN_141093c70(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_14109c040

// @f4 0x14109c0a0
namespace f4m_14109c0a0 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(void* manager, int* state);
void FUN_141b0f2e0(void* manager, void* memory, bool aligned);

// Stand-ins for destructors that have no shared declaration yet.
class BSTArrayHeapAllocator_FUN_141b11250 : public BSTArrayHeapAllocator
{
public:
    ~BSTArrayHeapAllocator_FUN_141b11250() throw();
};

struct BSTArrayBase_FUN_141b10fc0 : public BSTArrayBase
{
    ~BSTArrayBase_FUN_141b10fc0() throw();
};

template <class T>
class BSTArray_14109c0a0 : public BSTArrayHeapAllocator_FUN_141b11250, public BSTArrayBase_FUN_141b10fc0
{
public:
    ~BSTArray_14109c0a0() throw()
    {
        if (data)
        {
            Deallocate();
            size = 0;
        }
    }
};

class Holder_14109c0a0
{
public:
    void* FUN_14109c0a0(uint32_t flags);

    static void operator delete(void* memory) throw()
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, memory, false);
    }

    void* unknown00;                    // 0x00
    BSTArray_14109c0a0<void*> items;    // 0x08
};

void* Holder_14109c0a0::FUN_14109c0a0(uint32_t flags)
{
    this->Holder_14109c0a0::~Holder_14109c0a0();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_14109c0a0

// @f4 0x14109c140
namespace f4m_14109c140 {
struct Object;
struct Arg1;
struct Elem2_8;

struct Object
{
	BSScrapArrayAllocator k0;
	BSTArrayBase k18;
};

struct Arg1
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned __int64 u10;
};

struct Elem2_8
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned __int64 u10;
};



unsigned int FUN_14109c140(Object* apThis, Arg1* apArg1)
{
	unsigned int v0 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSScrapArrayAllocator> kLocalm18(&apThis->k0);
	unsigned int r0 = apThis->k18.AddUninitialized(kLocalm18, v0, 0x18);
	Elem2_8* v1 = (Elem2_8*)&((Elem2_8*)apThis->k0.data)[(unsigned __int64)((unsigned int)r0)];
	if (v1)
	{
	v1->u0 = apArg1->u0;
	v1->u8 = apArg1->u8;
	v1->u10 = apArg1->u10;
	}
	return r0;
}
}   // namespace f4m_14109c140

// @f4 0x14109c1b0
namespace f4m_14109c1b0 {
// CombatTargetArc
struct CombatTargetArc {
    uint64_t value0;
    uint64_t value1;
    uint64_t value2;
};
class ScrapHeap;

// BSTArray<CombatTargetArc, BSScrapArrayAllocator>
struct CombatTargetArcArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t Add(const CombatTargetArc& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t CombatTargetArcArrayScrap::Add(const CombatTargetArc& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(CombatTargetArc));
    if (index != (uint32_t)-1) {
        new (&static_cast<CombatTargetArc*>(data)[index]) CombatTargetArc(item);
    }
    return index;
}
}   // namespace f4m_14109c1b0

// @f4 0x14109c230
namespace f4m_14109c230 {
// CombatTargetArc
struct CombatTargetArc {
    CombatTargetArc(const CombatTargetArc& other)
    {
        value0 = other.value0;
        value1 = other.value1;
        value2 = other.value2;
    }

    uint64_t value0;
    uint64_t value1;
    uint64_t value2;
};

// BSTArray<CombatTargetArc, BSTArrayHeapAllocator>
struct CombatTargetArcArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(CombatTargetArc&& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Moves item to the end of the array (growing the block when needed); returns its index.
uint32_t CombatTargetArcArray::Add(CombatTargetArc&& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(CombatTargetArc));
    new (&static_cast<CombatTargetArc*>(data)[index]) CombatTargetArc(static_cast<CombatTargetArc&&>(item));
    return index;
}
}   // namespace f4m_14109c230

// @f4 0x14109c2a0
namespace f4m_14109c2a0 {
// CombatTargetArc
struct CombatTargetArc {
    uint64_t value0;
    uint64_t value1;
    uint64_t value2;
};

// BSTArray<CombatTargetArc, BSTArrayHeapAllocator>
struct CombatTargetArcArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const CombatTargetArc& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t CombatTargetArcArray::Add(const CombatTargetArc& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(CombatTargetArc));
    if (index != (uint32_t)-1) {
        new (&static_cast<CombatTargetArc*>(data)[index]) CombatTargetArc(item);
    }
    return index;
}
}   // namespace f4m_14109c2a0

// @f4 0x14109cd70
namespace f4m_14109cd70 {
struct Element {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
};

struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Element* begin() const
    {
        return base.size == 0 ? 0 : static_cast<Element*>(allocator.data);
    }
    Element* end() const
    {
        return base.size == 0 ? 0 : static_cast<Element*>(allocator.data) + base.size;
    }
};

struct Container {
    uint64_t field_00;
    ElementArray elements;
};

struct Handler {
    virtual void slot_0();
    virtual void slot_1();
    virtual void slot_2();
    virtual void process(Element* element, float value);
};

// Calls a virtual function on the handler for every element of the container.
void FUN_14109cd70(Handler* handler, Container* container)
{
    for (Element& element : container->elements)
        handler->process(&element, 0.0f);
}
}   // namespace f4m_14109cd70

// @f4 0x14109cdd0
namespace f4m_14109cdd0 {
struct Element {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
};

struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Element* begin() const
    {
        return base.size == 0 ? 0 : static_cast<Element*>(allocator.data);
    }
    Element* end() const
    {
        return base.size == 0 ? 0 : static_cast<Element*>(allocator.data) + base.size;
    }
};

struct Container {
    uint64_t field_00;
    ElementArray elements;
};

struct Handler {
    virtual void slot_0();
    virtual void slot_1();
    virtual void slot_2();
    virtual void process(Element* element, float value);
};

// Calls a virtual function on the handler for every element of the container.
void FUN_14109cdd0(Handler* handler, Container* container)
{
    for (Element& element : container->elements)
        handler->process(&element, 0.0f);
}
}   // namespace f4m_14109cdd0

// @f4 0x14109ce30
namespace f4m_14109ce30 {
struct CombatTargetLocationData;  // CombatTargetLocationData

// BSTArray<CombatTargetLocationData, BSTArrayHeapAllocator>
struct CombatTargetLocationDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t CombatTargetLocationDataArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 32  /* sizeof(CombatTargetLocationData) */);
}
}   // namespace f4m_14109ce30

// @f4 0x14109ce70
namespace f4m_14109ce70 {
struct CombatTargetArc;  // CombatTargetArc
class ScrapHeap;

// BSTArray<CombatTargetArc, BSScrapArrayAllocator>
struct CombatTargetArcArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t CombatTargetArcArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 24  /* sizeof(CombatTargetArc) */);
}
}   // namespace f4m_14109ce70

// @f4 0x14109ceb0
namespace f4m_14109ceb0 {
struct CombatTargetArc;  // CombatTargetArc

// BSTArray<CombatTargetArc, BSTArrayHeapAllocator>
struct CombatTargetArcArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t CombatTargetArcArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 24  /* sizeof(CombatTargetArc) */);
}
}   // namespace f4m_14109ceb0

// @f4 0x14109cef0
namespace f4m_14109cef0 {
struct CombatTargetLocationAngle;  // CombatTargetLocationAngle
class ScrapHeap;

// BSTArray<CombatTargetLocationAngle, BSScrapArrayAllocator>
struct CombatTargetLocationAngleArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t CombatTargetLocationAngleArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(CombatTargetLocationAngle) */);
}
}   // namespace f4m_14109cef0

// @f4 0x14109cf30
namespace f4m_14109cf30 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_14109cf30(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_14109cf30
