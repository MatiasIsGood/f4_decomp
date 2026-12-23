// src/f4staging/f4blk_1411a0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <type_traits>

// @f4 0x1411a4410
namespace f4m_1411a4410 {
// Array of pointers: the heap block and the element count, in the order the engine lays them out.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// An object called through a virtual slot with its address inside the owner.
struct ChildLink {
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4(void* target) = 0;

    uint64_t field_8;
    uint32_t offset;
};

PointerArray* FUN_1411b5f90(void* object);

void FUN_1411a4410(void* object) {
    PointerArray* children = FUN_1411b5f90(object);
    if (children->base.size != 0) {
        for (uint32_t index = 0; index < children->base.size; ++index) {
            ChildLink* child = static_cast<ChildLink**>(children->allocator.data)[index];
            child->Slot4(static_cast<char*>(object) + child->offset);
        }
    }
}
}   // namespace f4m_1411a4410

// @f4 0x1411a4470
namespace f4m_1411a4470 {
struct FieldHandler_1411a4470
{
    virtual void Unknown00();
    virtual void Unknown08();
    virtual void Unknown10();
    virtual void Unknown18();
    virtual void Apply(void* field);   // 0x20

    char pad08[0x8];
    uint32_t offset;                   // 0x10: field offset inside the owning object
};

struct HandlerList_1411a4470
{
    FieldHandler_1411a4470** data;     // 0x00
    uint32_t capacity;                 // 0x08
    uint32_t pad0C;
    uint32_t size;                     // 0x10
};

HandlerList_1411a4470* FUN_1411b5f90(void* object);

// Runs every handler in the object's list on the field it describes.
void FUN_1411a4470(char* object)
{
    HandlerList_1411a4470* handlers = FUN_1411b5f90(object);
    if (handlers->size)
    {
        for (uint32_t i = 0; i < handlers->size; ++i)
        {
            FieldHandler_1411a4470* handler = handlers->data[i];
            handler->Apply(object + handler->offset);
        }
    }
}
}   // namespace f4m_1411a4470

// @f4 0x1411a4620
namespace f4m_1411a4620 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

void FUN_1408638f0(void* apThis);

void FUN_1411a4620(char* apThis)
{
	RefCounted* pObject = *reinterpret_cast<RefCounted**>(apThis + 0x1d8);
	if (pObject && _InterlockedDecrement(&pObject->iRefCount) == 0)
		pObject->DeleteThis();
	FUN_1408638f0(apThis);
}
}   // namespace f4m_1411a4620

// @f4 0x1411a4650
namespace f4m_1411a4650 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

void FUN_1408638f0(void* apThis);

void FUN_1411a4650(char* apThis)
{
	RefCounted* pObject = *reinterpret_cast<RefCounted**>(apThis + 0x1d8);
	if (pObject && _InterlockedDecrement(&pObject->iRefCount) == 0)
		pObject->DeleteThis();
	FUN_1408638f0(apThis);
}
}   // namespace f4m_1411a4650

// @f4 0x1411a4680
namespace f4m_1411a4680 {
extern uint64_t DAT_145ac6198;

void FUN_1411a51a0(void*);
void FUN_1408638f0(void*);

void FUN_1411a4680(void* apArg1)
{
    void* adjustedPtr = static_cast<uint8_t*>(apArg1) + 0x1d0;
    FUN_1411a51a0(adjustedPtr);
    FUN_1408638f0(apArg1);
}
}   // namespace f4m_1411a4680

// @f4 0x1411a46b0
namespace f4m_1411a46b0 {
extern uint64_t DAT_145ac6198;

void FUN_1411a51a0(void*);
void FUN_1408638f0(void*);

void FUN_1411a46b0(void* apArg1)
{
    void* adjustedPtr = static_cast<uint8_t*>(apArg1) + 0x1d0;
    FUN_1411a51a0(adjustedPtr);
    FUN_1408638f0(apArg1);
}
}   // namespace f4m_1411a46b0

// @f4 0x1411a46e0
namespace f4m_1411a46e0 {
extern uint64_t DAT_145ac6198;

void FUN_1411a5250(void*);
void FUN_1408638f0(void*);

void FUN_1411a46e0(void* apArg1)
{
    void* adjustedPtr = static_cast<uint8_t*>(apArg1) + 0x1d0;
    FUN_1411a5250(adjustedPtr);
    FUN_1408638f0(apArg1);
}
}   // namespace f4m_1411a46e0

// @f4 0x1411a4710
namespace f4m_1411a4710 {
extern uint64_t DAT_145ac6198;

void FUN_1411a5250(void*);
void FUN_1408638f0(void*);

void FUN_1411a4710(void* apArg1)
{
    void* adjustedPtr = static_cast<uint8_t*>(apArg1) + 0x1d0;
    FUN_1411a5250(adjustedPtr);
    FUN_1408638f0(apArg1);
}
}   // namespace f4m_1411a4710

// @f4 0x1411a4740
namespace f4m_1411a4740 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

void FUN_1408638f0(void* apThis);

void FUN_1411a4740(char* apThis)
{
	RefCounted* pObject = *reinterpret_cast<RefCounted**>(apThis + 0x1d8);
	if (pObject && _InterlockedDecrement(&pObject->iRefCount) == 0)
		pObject->DeleteThis();
	FUN_1408638f0(apThis);
}
}   // namespace f4m_1411a4740

// @f4 0x1411a4770
namespace f4m_1411a4770 {
extern uint64_t DAT_145ac6198;

void FUN_1411a51a0(void*);
void FUN_1408638f0(void*);

void FUN_1411a4770(void* apArg1)
{
    void* adjustedPtr = static_cast<uint8_t*>(apArg1) + 0x1d0;
    FUN_1411a51a0(adjustedPtr);
    FUN_1408638f0(apArg1);
}
}   // namespace f4m_1411a4770

// @f4 0x1411a47a0
namespace f4m_1411a47a0 {
extern uint64_t DAT_145ac6198;

void FUN_1411a5250(void*);
void FUN_1408638f0(void*);

void FUN_1411a47a0(void* apArg1)
{
    void* adjustedPtr = static_cast<uint8_t*>(apArg1) + 0x1d0;
    FUN_1411a5250(adjustedPtr);
    FUN_1408638f0(apArg1);
}
}   // namespace f4m_1411a47a0

// @f4 0x1411a47d0
namespace f4m_1411a47d0 {
void FUN_140863bd0(void*);
void FUN_1411e36f0(void*);

void FUN_1411a47d0(void* apArg1)
{
    FUN_140863bd0(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 0x80));
    FUN_1411e36f0(apArg1);
}
}   // namespace f4m_1411a47d0

// @f4 0x1411a47f0
namespace f4m_1411a47f0 {
void FUN_140863bd0(void*);
void FUN_1411e36f0(void*);

void FUN_1411a47f0(void* apArg1)
{
    FUN_140863bd0(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 0x80));
    FUN_1411e36f0(apArg1);
}
}   // namespace f4m_1411a47f0

// @f4 0x1411a4810
namespace f4m_1411a4810 {
void FUN_140863bd0(void*);
void FUN_1411e36f0(void*);

void FUN_1411a4810(void* apArg1)
{
    FUN_140863bd0(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 0x80));
    FUN_1411e36f0(apArg1);
}
}   // namespace f4m_1411a4810

// @f4 0x1411a4890
namespace f4m_1411a4890 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// A reference-counted object that deletes itself through its first virtual (the deleting destructor, flag 1 = free
// the memory) when the count at +8 reaches zero.
class DeletedRefObject
{
public:
	virtual void* DeletingDestructor(unsigned int a_flags);

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeletingDestructor(1);
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

// The part of a combat path request generic over the InvestigateLocation goal policy that this teardown touches: the
// reference-counted pointer at +0 and the goal's at +0x10.
struct CombatPathRequestInvestigateLocationa4890
{
	NiPointer<DeletedRefObject> m_request;  // 0
	uint64_t unk8;  // 8
	NiPointer<NiRefObject>      m_goal;     // 10

	void FUN_1411a4890();
};

// The teardown written out: the goal pointer is released first, then the request's pointer (members in reverse order).
void CombatPathRequestInvestigateLocationa4890::FUN_1411a4890()
{
	m_goal.Release();
	m_request.Release();
}
}   // namespace f4m_1411a4890

// @f4 0x1411a48e0
namespace f4m_1411a48e0 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// A reference-counted object that deletes itself through its first virtual (the deleting destructor, flag 1 = free
// the memory) when the count at +8 reaches zero.
class DeletedRefObject
{
public:
	virtual void* DeletingDestructor(unsigned int a_flags);

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeletingDestructor(1);
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

// The request's goal policy (class named from the request type in the vtable's RTTI name); its teardown is FUN_1411a51a0.
struct CombatPathingGoalPolicySearch
{
	uint64_t unk00;  // 00

	void FUN_1411a51a0();
};

// The part of a combat path request generic over the Search goal policy that this teardown touches: its
// reference-counted pointer, then the goal policy.
struct CombatPathRequestSearcha48e0
{
	NiPointer<DeletedRefObject> m_request;  // 0
	CombatPathingGoalPolicySearch m_goalPolicy;  // 8

	void FUN_1411a48e0();
};

// The teardown written out: the goal policy first, then the pointer is released (members in reverse order).
void CombatPathRequestSearcha48e0::FUN_1411a48e0()
{
	m_goalPolicy.FUN_1411a51a0();
	m_request.Release();
}
}   // namespace f4m_1411a48e0

// @f4 0x1411a4920
namespace f4m_1411a4920 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// A reference-counted object that deletes itself through its first virtual (the deleting destructor, flag 1 = free
// the memory) when the count at +8 reaches zero.
class DeletedRefObject
{
public:
	virtual void* DeletingDestructor(unsigned int a_flags);

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeletingDestructor(1);
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

// The request's goal policy (class named from the request type in the vtable's RTTI name); its teardown is FUN_1411a5250.
struct CombatPathingGoalPolicySearchWander
{
	uint64_t unk00;  // 00

	void FUN_1411a5250();
};

// The part of a combat path request generic over the SearchWander goal policy that this teardown touches: its
// reference-counted pointer, then the goal policy.
struct CombatPathRequestSearchWandera4920
{
	NiPointer<DeletedRefObject> m_request;  // 0
	CombatPathingGoalPolicySearchWander m_goalPolicy;  // 8

	void FUN_1411a4920();
};

// The teardown written out: the goal policy first, then the pointer is released (members in reverse order).
void CombatPathRequestSearchWandera4920::FUN_1411a4920()
{
	m_goalPolicy.FUN_1411a5250();
	m_request.Release();
}
}   // namespace f4m_1411a4920

// @f4 0x1411a4960
namespace f4m_1411a4960 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// A reference-counted object that deletes itself through its first virtual (the deleting destructor, flag 1 = free
// the memory) when the count at +8 reaches zero.
class DeletedRefObject
{
public:
	virtual void* DeletingDestructor(unsigned int a_flags);

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeletingDestructor(1);
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

// The class's vtable. src: RTTI (??_7?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyInvestigateLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationLocation@@@@6B@
// at DAT_142d76968, the vtable this teardown installs).
extern const void* DAT_142d76968;

// A combat path (shared covered path, InvestigateLocation request, Location destination): the shared-path base part (torn down by FUN_140862cd0)
// up to +0xd0, then two reference-counted pointers of the request.
struct CombatPathInvestigateLocationa4960
{
	const void*  m_vtable;  // 00
	uint64_t     unk08;     // 08
	unsigned int unk10;     // 10
	unsigned int m_state;   // 14
	uint64_t unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50;  // 18-57
	uint64_t unk58, unk60, unk68, unk70, unk78, unk80, unk88, unk90;  // 58-97
	uint64_t unk98, unkA0, unkA8, unkB0, unkB8, unkC0, unkC8;  // 98-CF
	NiPointer<DeletedRefObject> m_request;  // D0
	uint64_t unkD8;  // D8-DF
	NiPointer<NiRefObject>      m_goal;     // E0

	void FUN_1411a4960();
	void FUN_1411d9840();
	void FUN_140862cd0();
};

// The destructor written out: installs the class's vtable, finishes the path when its state is 1 to 4, releases the
// pointers at +0xe0 and +0xd0, then the base part's teardown.
void CombatPathInvestigateLocationa4960::FUN_1411a4960()
{
	m_vtable = &DAT_142d76968;
	if (m_state - 1 <= 3) {
		FUN_1411d9840();
	}
	m_goal.Release();
	m_request.Release();
	FUN_140862cd0();
}
}   // namespace f4m_1411a4960

// @f4 0x1411a49d0
namespace f4m_1411a49d0 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// A reference-counted object that deletes itself through its first virtual (the deleting destructor, flag 1 = free
// the memory) when the count at +8 reaches zero.
class DeletedRefObject
{
public:
	virtual void* DeletingDestructor(unsigned int a_flags);

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeletingDestructor(1);
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

// The request's goal policy (class named from the request type in the vtable's RTTI name); its teardown is FUN_1411a51a0.
struct CombatPathingGoalPolicySearch
{
	uint64_t unk00;  // 00

	void FUN_1411a51a0();
};

// The class's vtable. src: RTTI (??_7?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicySearch@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@6B@
// at DAT_142d76028, the vtable this teardown installs).
extern const void* DAT_142d76028;

// A combat path (shared covered path, Search request, None destination): the shared-path base part (torn down by FUN_140862cd0)
// up to +0xd0, then the request: its reference-counted pointer and its goal policy.
struct CombatPathSearcha49d0
{
	const void*  m_vtable;  // 00
	uint64_t     unk08;     // 08
	unsigned int unk10;     // 10
	unsigned int m_state;   // 14
	uint64_t unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50;  // 18-57
	uint64_t unk58, unk60, unk68, unk70, unk78, unk80, unk88, unk90;  // 58-97
	uint64_t unk98, unkA0, unkA8, unkB0, unkB8, unkC0, unkC8;  // 98-CF
	NiPointer<DeletedRefObject> m_request;  // D0
	CombatPathingGoalPolicySearch m_goalPolicy;  // D8

	void FUN_1411a49d0();
	void FUN_1411d9840();
	void FUN_140862cd0();
};

// The destructor written out: installs the class's vtable, finishes the path when its state is 1 to 4, tears down the
// goal policy at +0xd8, releases the pointer at +0xd0, then the base part's teardown.
void CombatPathSearcha49d0::FUN_1411a49d0()
{
	m_vtable = &DAT_142d76028;
	if (m_state - 1 <= 3) {
		FUN_1411d9840();
	}
	m_goalPolicy.FUN_1411a51a0();
	m_request.Release();
	FUN_140862cd0();
}
}   // namespace f4m_1411a49d0

// @f4 0x1411a4a30
namespace f4m_1411a4a30 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// A reference-counted object that deletes itself through its first virtual (the deleting destructor, flag 1 = free
// the memory) when the count at +8 reaches zero.
class DeletedRefObject
{
public:
	virtual void* DeletingDestructor(unsigned int a_flags);

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeletingDestructor(1);
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

// The request's goal policy (class named from the request type in the vtable's RTTI name); its teardown is FUN_1411a5250.
struct CombatPathingGoalPolicySearchWander
{
	uint64_t unk00;  // 00

	void FUN_1411a5250();
};

// The class's vtable. src: RTTI (??_7?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicySearchWander@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@6B@
// at DAT_142d764c8, the vtable this teardown installs).
extern const void* DAT_142d764c8;

// A combat path (shared covered path, SearchWander request, None destination): the shared-path base part (torn down by FUN_140862cd0)
// up to +0xd0, then the request: its reference-counted pointer and its goal policy.
struct CombatPathSearchWandera4a30
{
	const void*  m_vtable;  // 00
	uint64_t     unk08;     // 08
	unsigned int unk10;     // 10
	unsigned int m_state;   // 14
	uint64_t unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50;  // 18-57
	uint64_t unk58, unk60, unk68, unk70, unk78, unk80, unk88, unk90;  // 58-97
	uint64_t unk98, unkA0, unkA8, unkB0, unkB8, unkC0, unkC8;  // 98-CF
	NiPointer<DeletedRefObject> m_request;  // D0
	CombatPathingGoalPolicySearchWander m_goalPolicy;  // D8

	void FUN_1411a4a30();
	void FUN_1411d9840();
	void FUN_140862cd0();
};

// The destructor written out: installs the class's vtable, finishes the path when its state is 1 to 4, tears down the
// goal policy at +0xd8, releases the pointer at +0xd0, then the base part's teardown.
void CombatPathSearchWandera4a30::FUN_1411a4a30()
{
	m_vtable = &DAT_142d764c8;
	if (m_state - 1 <= 3) {
		FUN_1411d9840();
	}
	m_goalPolicy.FUN_1411a5250();
	m_request.Release();
	FUN_140862cd0();
}
}   // namespace f4m_1411a4a30

// @f4 0x1411a4a90
namespace f4m_1411a4a90 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// A reference-counted object that deletes itself through its first virtual (the deleting destructor, flag 1 = free
// the memory) when the count at +8 reaches zero.
class DeletedRefObject
{
public:
	virtual void* DeletingDestructor(unsigned int a_flags);

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeletingDestructor(1);
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

// The class's vtable. src: RTTI (??_7?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyInvestigateLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationLocation@@@@6B@
// at DAT_142d76868, the vtable this teardown installs).
extern const void* DAT_142d76868;

// A combat path (shared path, InvestigateLocation request, Location destination): the shared-path base part (torn down by FUN_140862e70)
// up to +0x98, then two reference-counted pointers of the request.
struct CombatPathInvestigateLocationa4a90
{
	const void*  m_vtable;  // 00
	uint64_t     unk08;     // 08
	unsigned int unk10;     // 10
	unsigned int m_state;   // 14
	uint64_t unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50;  // 18-57
	uint64_t unk58, unk60, unk68, unk70, unk78, unk80, unk88, unk90;  // 58-97
	NiPointer<DeletedRefObject> m_request;  // 98
	uint64_t unkA0;  // A0-A7
	NiPointer<NiRefObject>      m_goal;     // A8

	void FUN_1411a4a90();
	void FUN_1411d9840();
	void FUN_140862e70();
};

// The destructor written out: installs the class's vtable, finishes the path when its state is 1 to 4, releases the
// pointers at +0xa8 and +0x98, then the base part's teardown.
void CombatPathInvestigateLocationa4a90::FUN_1411a4a90()
{
	m_vtable = &DAT_142d76868;
	if (m_state - 1 <= 3) {
		FUN_1411d9840();
	}
	m_goal.Release();
	m_request.Release();
	FUN_140862e70();
}
}   // namespace f4m_1411a4a90

// @f4 0x1411a4b00
namespace f4m_1411a4b00 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// A reference-counted object that deletes itself through its first virtual (the deleting destructor, flag 1 = free
// the memory) when the count at +8 reaches zero.
class DeletedRefObject
{
public:
	virtual void* DeletingDestructor(unsigned int a_flags);

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeletingDestructor(1);
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

// The request's goal policy (class named from the request type in the vtable's RTTI name); its teardown is FUN_1411a51a0.
struct CombatPathingGoalPolicySearch
{
	uint64_t unk00;  // 00

	void FUN_1411a51a0();
};

// The class's vtable. src: RTTI (??_7?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicySearch@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@6B@
// at DAT_142d75f28, the vtable this teardown installs).
extern const void* DAT_142d75f28;

// A combat path (shared path, Search request, None destination): the shared-path base part (torn down by FUN_140862e70)
// up to +0x98, then the request: its reference-counted pointer and its goal policy.
struct CombatPathSearcha4b00
{
	const void*  m_vtable;  // 00
	uint64_t     unk08;     // 08
	unsigned int unk10;     // 10
	unsigned int m_state;   // 14
	uint64_t unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50;  // 18-57
	uint64_t unk58, unk60, unk68, unk70, unk78, unk80, unk88, unk90;  // 58-97
	NiPointer<DeletedRefObject> m_request;  // 98
	CombatPathingGoalPolicySearch m_goalPolicy;  // A0

	void FUN_1411a4b00();
	void FUN_1411d9840();
	void FUN_140862e70();
};

// The destructor written out: installs the class's vtable, finishes the path when its state is 1 to 4, tears down the
// goal policy at +0xa0, releases the pointer at +0x98, then the base part's teardown.
void CombatPathSearcha4b00::FUN_1411a4b00()
{
	m_vtable = &DAT_142d75f28;
	if (m_state - 1 <= 3) {
		FUN_1411d9840();
	}
	m_goalPolicy.FUN_1411a51a0();
	m_request.Release();
	FUN_140862e70();
}
}   // namespace f4m_1411a4b00

// @f4 0x1411a4b60
namespace f4m_1411a4b60 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// A reference-counted object that deletes itself through its first virtual (the deleting destructor, flag 1 = free
// the memory) when the count at +8 reaches zero.
class DeletedRefObject
{
public:
	virtual void* DeletingDestructor(unsigned int a_flags);

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeletingDestructor(1);
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

// The request's goal policy (class named from the request type in the vtable's RTTI name); its teardown is FUN_1411a5250.
struct CombatPathingGoalPolicySearchWander
{
	uint64_t unk00;  // 00

	void FUN_1411a5250();
};

// The class's vtable. src: RTTI (??_7?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicySearchWander@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@6B@
// at DAT_142d763c8, the vtable this teardown installs).
extern const void* DAT_142d763c8;

// A combat path (shared path, SearchWander request, None destination): the shared-path base part (torn down by FUN_140862e70)
// up to +0x98, then the request: its reference-counted pointer and its goal policy.
struct CombatPathSearchWandera4b60
{
	const void*  m_vtable;  // 00
	uint64_t     unk08;     // 08
	unsigned int unk10;     // 10
	unsigned int m_state;   // 14
	uint64_t unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50;  // 18-57
	uint64_t unk58, unk60, unk68, unk70, unk78, unk80, unk88, unk90;  // 58-97
	NiPointer<DeletedRefObject> m_request;  // 98
	CombatPathingGoalPolicySearchWander m_goalPolicy;  // A0

	void FUN_1411a4b60();
	void FUN_1411d9840();
	void FUN_140862e70();
};

// The destructor written out: installs the class's vtable, finishes the path when its state is 1 to 4, tears down the
// goal policy at +0xa0, releases the pointer at +0x98, then the base part's teardown.
void CombatPathSearchWandera4b60::FUN_1411a4b60()
{
	m_vtable = &DAT_142d763c8;
	if (m_state - 1 <= 3) {
		FUN_1411d9840();
	}
	m_goalPolicy.FUN_1411a5250();
	m_request.Release();
	FUN_140862e70();
}
}   // namespace f4m_1411a4b60

// @f4 0x1411a4bc0
namespace f4m_1411a4bc0 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// A reference-counted object that deletes itself through its first virtual (the deleting destructor, flag 1 = free
// the memory) when the count at +8 reaches zero.
class DeletedRefObject
{
public:
	virtual void* DeletingDestructor(unsigned int a_flags);

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeletingDestructor(1);
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

// The base part's class: only its virtual destructor is used here.
class CombatCoveredPath
{
public:
	virtual ~CombatCoveredPath();
};

// The class's vtable. src: RTTI (??_7?$CombatPathT@VCombatCoveredPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyInvestigateLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationLocation@@@@6B@
// at DAT_142d76768, the vtable this teardown installs).
extern const void* DAT_142d76768;

// A combat path (covered path, InvestigateLocation request, Location destination): the CombatCoveredPath base part (destroyed by ~CombatCoveredPath)
// up to +0x78, then two reference-counted pointers of the request.
struct CombatPathInvestigateLocationa4bc0
{
	const void*  m_vtable;  // 00
	uint64_t     unk08;     // 08
	unsigned int unk10;     // 10
	unsigned int m_state;   // 14
	uint64_t unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50;  // 18-57
	uint64_t unk58, unk60, unk68, unk70;  // 58-77
	NiPointer<DeletedRefObject> m_request;  // 78
	uint64_t unk80;  // 80-87
	NiPointer<NiRefObject>      m_goal;     // 88

	void FUN_1411a4bc0();
	void FUN_1411d9840();
};

// The destructor written out: installs the class's vtable, finishes the path when its state is 1 to 4, releases the
// pointers at +0x88 and +0x78, then the base part's teardown.
void CombatPathInvestigateLocationa4bc0::FUN_1411a4bc0()
{
	m_vtable = &DAT_142d76768;
	if (m_state - 1 <= 3) {
		FUN_1411d9840();
	}
	m_goal.Release();
	m_request.Release();
	reinterpret_cast<CombatCoveredPath*>(this)->CombatCoveredPath::~CombatCoveredPath();
}
}   // namespace f4m_1411a4bc0

// @f4 0x1411a4c30
namespace f4m_1411a4c30 {
struct PathResource;

struct PathResourceDispatch
{
    void (*destroy)(PathResource* resource, uint32_t flags);
};

struct PathResource
{
    const PathResourceDispatch* dispatch;
    long referenceCount;
};

struct CoveredPath
{
    const void* dispatch;
    uint32_t referenceCount;
    uint32_t pathFlags;
    uint32_t requestId;
    uint32_t state;
    std::aligned_storage<0x60, 8>::type coveredPathState;
};

struct PathRequestStorage
{
    void* queue;
};

struct CombatPath
{
    CoveredPath path;
    PathResource* resource;
    PathRequestStorage request;
};

extern const void* const DAT_142d75e28[];

void FUN_1411d9840(CoveredPath* path);
void FUN_1411a51a0(PathRequestStorage* request);
void FUN_1408ab4f0(CoveredPath* path);

void FUN_1411a4c30(CombatPath* path)
{
    path->path.dispatch = DAT_142d75e28;
    if (path->path.state - 1 <= 3)
    {
        FUN_1411d9840(&path->path);
    }
    FUN_1411a51a0(&path->request);
    PathResource* resource = path->resource;
    if (resource && !_InterlockedDecrement(&resource->referenceCount))
    {
        resource->dispatch->destroy(resource, 1);
    }
    return FUN_1408ab4f0(&path->path);
}
}   // namespace f4m_1411a4c30

// @f4 0x1411a4c90
namespace f4m_1411a4c90 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// A reference-counted object that deletes itself through its first virtual (the deleting destructor, flag 1 = free
// the memory) when the count at +8 reaches zero.
class DeletedRefObject
{
public:
	virtual void* DeletingDestructor(unsigned int a_flags);

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeletingDestructor(1);
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

// The base part's class: only its virtual destructor is used here.
class CombatCoveredPath
{
public:
	virtual ~CombatCoveredPath();
};

// The request's goal policy (class named from the request type in the vtable's RTTI name); its teardown is FUN_1411a5250.
struct CombatPathingGoalPolicySearchWander
{
	uint64_t unk00;  // 00

	void FUN_1411a5250();
};

// The class's vtable. src: RTTI (??_7?$CombatPathT@VCombatCoveredPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicySearchWander@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@6B@
// at DAT_142d762c8, the vtable this teardown installs).
extern const void* DAT_142d762c8;

// A combat path (covered path, SearchWander request, None destination): the CombatCoveredPath base part (destroyed by ~CombatCoveredPath)
// up to +0x78, then the request: its reference-counted pointer and its goal policy.
struct CombatPathSearchWandera4c90
{
	const void*  m_vtable;  // 00
	uint64_t     unk08;     // 08
	unsigned int unk10;     // 10
	unsigned int m_state;   // 14
	uint64_t unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50;  // 18-57
	uint64_t unk58, unk60, unk68, unk70;  // 58-77
	NiPointer<DeletedRefObject> m_request;  // 78
	CombatPathingGoalPolicySearchWander m_goalPolicy;  // 80

	void FUN_1411a4c90();
	void FUN_1411d9840();
};

// The destructor written out: installs the class's vtable, finishes the path when its state is 1 to 4, tears down the
// goal policy at +0x80, releases the pointer at +0x78, then the base part's teardown.
void CombatPathSearchWandera4c90::FUN_1411a4c90()
{
	m_vtable = &DAT_142d762c8;
	if (m_state - 1 <= 3) {
		FUN_1411d9840();
	}
	m_goalPolicy.FUN_1411a5250();
	m_request.Release();
	reinterpret_cast<CombatCoveredPath*>(this)->CombatCoveredPath::~CombatCoveredPath();
}
}   // namespace f4m_1411a4c90

// @f4 0x1411a4cf0
namespace f4m_1411a4cf0 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// A reference-counted object that deletes itself through its first virtual (the deleting destructor, flag 1 = free
// the memory) when the count at +8 reaches zero.
class DeletedRefObject
{
public:
	virtual void* DeletingDestructor(unsigned int a_flags);

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeletingDestructor(1);
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

// The class's vtable. src: RTTI (??_7?$CombatPathT@VCombatPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyInvestigateLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationLocation@@@@6B@
// at DAT_142d76668, the vtable this teardown installs).
extern const void* DAT_142d76668;

// A combat path (plain path, InvestigateLocation request, Location destination): the path base part (torn down by FUN_1411d8ee0)
// up to +0x40, then two reference-counted pointers of the request.
struct CombatPathInvestigateLocationa4cf0
{
	const void*  m_vtable;  // 00
	uint64_t     unk08;     // 08
	unsigned int unk10;     // 10
	unsigned int m_state;   // 14
	uint64_t unk18, unk20, unk28, unk30, unk38;  // 18-3F
	NiPointer<DeletedRefObject> m_request;  // 40
	uint64_t unk48;  // 48-4F
	NiPointer<NiRefObject>      m_goal;     // 50

	void FUN_1411a4cf0();
	void FUN_1411d9840();
	void FUN_1411d8ee0();
};

// The destructor written out: installs the class's vtable, finishes the path when its state is 1 to 4, releases the
// pointers at +0x50 and +0x40, then the base part's teardown.
void CombatPathInvestigateLocationa4cf0::FUN_1411a4cf0()
{
	m_vtable = &DAT_142d76668;
	if (m_state - 1 <= 3) {
		FUN_1411d9840();
	}
	m_goal.Release();
	m_request.Release();
	FUN_1411d8ee0();
}
}   // namespace f4m_1411a4cf0

// @f4 0x1411a4d60
namespace f4m_1411a4d60 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// A reference-counted object that deletes itself through its first virtual (the deleting destructor, flag 1 = free
// the memory) when the count at +8 reaches zero.
class DeletedRefObject
{
public:
	virtual void* DeletingDestructor(unsigned int a_flags);

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeletingDestructor(1);
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

// The request's goal policy (class named from the request type in the vtable's RTTI name); its teardown is FUN_1411a51a0.
struct CombatPathingGoalPolicySearch
{
	uint64_t unk00;  // 00

	void FUN_1411a51a0();
};

// The class's vtable. src: RTTI (??_7?$CombatPathT@VCombatPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicySearch@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@6B@
// at DAT_142d75d28, the vtable this teardown installs).
extern const void* DAT_142d75d28;

// A combat path (plain path, Search request, None destination): the path base part (torn down by FUN_1411d8ee0)
// up to +0x40, then the request: its reference-counted pointer and its goal policy.
struct CombatPathSearcha4d60
{
	const void*  m_vtable;  // 00
	uint64_t     unk08;     // 08
	unsigned int unk10;     // 10
	unsigned int m_state;   // 14
	uint64_t unk18, unk20, unk28, unk30, unk38;  // 18-3F
	NiPointer<DeletedRefObject> m_request;  // 40
	CombatPathingGoalPolicySearch m_goalPolicy;  // 48

	void FUN_1411a4d60();
	void FUN_1411d9840();
	void FUN_1411d8ee0();
};

// The destructor written out: installs the class's vtable, finishes the path when its state is 1 to 4, tears down the
// goal policy at +0x48, releases the pointer at +0x40, then the base part's teardown.
void CombatPathSearcha4d60::FUN_1411a4d60()
{
	m_vtable = &DAT_142d75d28;
	if (m_state - 1 <= 3) {
		FUN_1411d9840();
	}
	m_goalPolicy.FUN_1411a51a0();
	m_request.Release();
	FUN_1411d8ee0();
}
}   // namespace f4m_1411a4d60

// @f4 0x1411a4dc0
namespace f4m_1411a4dc0 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// A reference-counted object that deletes itself through its first virtual (the deleting destructor, flag 1 = free
// the memory) when the count at +8 reaches zero.
class DeletedRefObject
{
public:
	virtual void* DeletingDestructor(unsigned int a_flags);

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeletingDestructor(1);
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

// The request's goal policy (class named from the request type in the vtable's RTTI name); its teardown is FUN_1411a5250.
struct CombatPathingGoalPolicySearchWander
{
	uint64_t unk00;  // 00

	void FUN_1411a5250();
};

// The class's vtable. src: RTTI (??_7?$CombatPathT@VCombatPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicySearchWander@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@6B@
// at DAT_142d761c8, the vtable this teardown installs).
extern const void* DAT_142d761c8;

// A combat path (plain path, SearchWander request, None destination): the path base part (torn down by FUN_1411d8ee0)
// up to +0x40, then the request: its reference-counted pointer and its goal policy.
struct CombatPathSearchWandera4dc0
{
	const void*  m_vtable;  // 00
	uint64_t     unk08;     // 08
	unsigned int unk10;     // 10
	unsigned int m_state;   // 14
	uint64_t unk18, unk20, unk28, unk30, unk38;  // 18-3F
	NiPointer<DeletedRefObject> m_request;  // 40
	CombatPathingGoalPolicySearchWander m_goalPolicy;  // 48

	void FUN_1411a4dc0();
	void FUN_1411d9840();
	void FUN_1411d8ee0();
};

// The destructor written out: installs the class's vtable, finishes the path when its state is 1 to 4, tears down the
// goal policy at +0x48, releases the pointer at +0x40, then the base part's teardown.
void CombatPathSearchWandera4dc0::FUN_1411a4dc0()
{
	m_vtable = &DAT_142d761c8;
	if (m_state - 1 <= 3) {
		FUN_1411d9840();
	}
	m_goalPolicy.FUN_1411a5250();
	m_request.Release();
	FUN_1411d8ee0();
}
}   // namespace f4m_1411a4dc0

// @f4 0x1411a4e20
namespace f4m_1411a4e20 {
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	volatile long m_uiRefCount;
};
struct Object
{
	char pad00[0x170];
	NiRefObject* p170;
};
void FUN_1411ed740(Object* apThis);

void FUN_1411a4e20(Object* apThis)
{
	if (NiRefObject* p170 = apThis->p170)
	{
		if (_InterlockedDecrement(&p170->m_uiRefCount) == 0)
			p170->DeleteThis();
	}
	FUN_1411ed740(apThis);
}
}   // namespace f4m_1411a4e20

// @f4 0x1411a4e50
namespace f4m_1411a4e50 {
// FUN_1411a4e50: runs FUN_1411a51a0 on its part at +0x168, then FUN_1411ed740 on itself.
// src: reasoned (name unknown)
struct Inner_1411a4e50 {
    uint64_t unk00;  // 00

    void FUN_1411a51a0();
};

struct Object_1411a4e50 {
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
    Inner_1411a4e50 part;  // 168

    void FUN_1411ed740();
    void FUN_1411a4e50();
};

void Object_1411a4e50::FUN_1411a4e50()
{
    part.FUN_1411a51a0();
    FUN_1411ed740();
}
}   // namespace f4m_1411a4e50

// @f4 0x1411a4e80
namespace f4m_1411a4e80 {
// FUN_1411a4e80: runs FUN_1411a5250 on its part at +0x168, then FUN_1411ed740 on itself.
// src: reasoned (name unknown)
struct Inner_1411a4e80 {
    uint64_t unk00;  // 00

    void FUN_1411a5250();
};

struct Object_1411a4e80 {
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
    Inner_1411a4e80 part;  // 168

    void FUN_1411ed740();
    void FUN_1411a4e80();
};

void Object_1411a4e80::FUN_1411a4e80()
{
    part.FUN_1411a5250();
    FUN_1411ed740();
}
}   // namespace f4m_1411a4e80

// @f4 0x1411a4eb0
namespace f4m_1411a4eb0 {
// Array of pointers: the heap block and the element count, in the order the engine lays them out.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// An object that can be visited through a virtual slot, placed at an offset inside its owner.
struct ChildLink {
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Visit(void* target) = 0;

    uint64_t field_8;
    uint32_t offset;
};

PointerArray* FUN_1411b5f90(void* object);

void FUN_1411a4eb0(void* object) {
    PointerArray* children = FUN_1411b5f90(object);
    if (children->base.size != 0) {
        for (uint32_t index = 0; index < children->base.size; ++index) {
            ChildLink* child = static_cast<ChildLink**>(children->allocator.data)[index];
            child->Visit(static_cast<char*>(object) + child->offset);
        }
    }
}
}   // namespace f4m_1411a4eb0

// @f4 0x1411a4f10
namespace f4m_1411a4f10 {
void FUN_141b10fc0(BSTArrayBase* p);
void FUN_141b11250(BSTArrayHeapAllocator* p);

struct Arr {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase          base;
};

void FUN_1411a4f10(Arr* self) {
    if (self->alloc.data) {
        self->alloc.Deallocate();
        self->base.size = 0;
    }
    FUN_141b10fc0(&self->base);
    FUN_141b11250(&self->alloc);
}
}   // namespace f4m_1411a4f10

// @f4 0x1411a4f50
namespace f4m_1411a4f50 {
// src: PDB 1.10.155
struct CombatCoverLocation
{
    virtual ~CombatCoverLocation();
    virtual void DeleteThis();
    volatile long m_uiRefCount;
};

// src: PDB 1.10.155
struct StaticBlackboardMember
{
    typedef void (*DestroyField)(const StaticBlackboardMember*, void*);
    const void* const* methods;
    const char* name;
    unsigned int offset;

    void Destroy(void* field) const
    {
        enum { DestroySlot = 4 };
        reinterpret_cast<DestroyField>(methods[DestroySlot])(this, field);
    }
};

// src: PDB 1.10.155
struct StaticBlackboardMemberArray
{
    StaticBlackboardMember** entries;
    unsigned int capacity;
    unsigned int allocatorState;
    unsigned int count;
};

// src: PDB 1.10.155
StaticBlackboardMemberArray* FUN_1411b5f90();

// src: PDB 1.10.155
struct CombatBehaviorContextSearch
{
    CombatCoverLocation* spCoverLocation;
    ~CombatBehaviorContextSearch(); // src: PC_PDB_2019 0x1411a4f50
};

CombatBehaviorContextSearch::~CombatBehaviorContextSearch()
{
    CombatCoverLocation* cover = spCoverLocation;
    if (cover)
    {
        unsigned int newRefCount = _InterlockedDecrement(&cover->m_uiRefCount);
        if (newRefCount == 0)
            cover->DeleteThis();
    }

    StaticBlackboardMemberArray* registry = FUN_1411b5f90();
    if (registry->count)
    {
        for (unsigned int index = 0; index < registry->count; ++index)
        {
            const StaticBlackboardMember* member = registry->entries[index];
            member->Destroy(reinterpret_cast<uint8_t*>(this) + member->offset);
        }
    }
}
}   // namespace f4m_1411a4f50
