// src/f4staging/f4blk_1411c0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x1411cb190
namespace f4m_1411cb190 {
// FUN_1411cb190: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (FUN_141b10fc0).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_1411cb190 {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  FUN_141b11be0();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
    uint64_t buffer28;  // 28
    uint64_t buffer30;  // 30
    uint64_t buffer38;  // 38
    uint64_t buffer40;  // 40
    uint64_t buffer48;  // 48
    uint64_t buffer50;  // 50
    uint64_t buffer58;  // 58
    uint64_t buffer60;  // 60
    uint64_t buffer68;  // 68
    uint64_t buffer70;  // 70
    uint64_t buffer78;  // 78
    uint64_t buffer80;  // 80
    uint64_t buffer88;  // 88
    uint64_t buffer90;  // 90
    uint64_t buffer98;  // 98
    uint64_t bufferA0;  // A0
    uint64_t bufferA8;  // A8
    uint64_t bufferB0;  // B0
    uint64_t bufferB8;  // B8
    uint64_t bufferC0;  // C0
    uint64_t bufferC8;  // C8
    uint64_t bufferD0;  // D0
    uint64_t bufferD8;  // D8
    uint64_t bufferE0;  // E0
    uint64_t bufferE8;  // E8
    uint64_t bufferF0;  // F0
    uint64_t bufferF8;  // F8
    uint64_t buffer100;  // 100
};

void FUN_141b10fc0(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray_1411cb190 {
    void FUN_1411cb190();

    SmallArrayAllocator_1411cb190 allocator;  // 00
    BSTArrayBase              base;       // 108
};

void SmallArray_1411cb190::FUN_1411cb190()
{
    if (allocator.Data()) {
        allocator.FUN_141b11be0();
        base.size = 0;
    }
    FUN_141b10fc0(&base);
}
}   // namespace f4m_1411cb190

// @f4 0x1411cb250
namespace f4m_1411cb250 {
// FUN_1411cb250: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (FUN_141b10fc0).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_1411cb250 {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  FUN_141b11be0();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
    uint64_t buffer28;  // 28
    uint64_t buffer30;  // 30
    uint64_t buffer38;  // 38
    uint64_t buffer40;  // 40
    uint64_t buffer48;  // 48
    uint64_t buffer50;  // 50
    uint64_t buffer58;  // 58
    uint64_t buffer60;  // 60
    uint64_t buffer68;  // 68
    uint64_t buffer70;  // 70
    uint64_t buffer78;  // 78
    uint64_t buffer80;  // 80
    uint64_t buffer88;  // 88
    uint64_t buffer90;  // 90
    uint64_t buffer98;  // 98
    uint64_t bufferA0;  // A0
    uint64_t bufferA8;  // A8
    uint64_t bufferB0;  // B0
    uint64_t bufferB8;  // B8
    uint64_t bufferC0;  // C0
    uint64_t bufferC8;  // C8
    uint64_t bufferD0;  // D0
    uint64_t bufferD8;  // D8
    uint64_t bufferE0;  // E0
    uint64_t bufferE8;  // E8
    uint64_t bufferF0;  // F0
    uint64_t bufferF8;  // F8
    uint64_t buffer100;  // 100
};

void FUN_141b10fc0(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray_1411cb250 {
    void FUN_1411cb250();

    SmallArrayAllocator_1411cb250 allocator;  // 00
    BSTArrayBase              base;       // 108
};

void SmallArray_1411cb250::FUN_1411cb250()
{
    if (allocator.Data()) {
        allocator.FUN_141b11be0();
        base.size = 0;
    }
    FUN_141b10fc0(&base);
}
}   // namespace f4m_1411cb250

// @f4 0x1411cb2b0
namespace f4m_1411cb2b0 {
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

PointerArray* FUN_1411d50b0(void* object);

void FUN_1411cb2b0(void* object) {
    PointerArray* children = FUN_1411d50b0(object);
    if (children->base.size != 0) {
        for (uint32_t index = 0; index < children->base.size; ++index) {
            ChildLink* child = static_cast<ChildLink**>(children->allocator.data)[index];
            child->Slot4(static_cast<char*>(object) + child->offset);
        }
    }
}
}   // namespace f4m_1411cb2b0

// @f4 0x1411cb370
namespace f4m_1411cb370 {
// src: reasoned name. The state object of the running thread (an incomplete type; views are cast per use).
struct ThreadState;

extern __declspec(thread) ThreadState* DAT_146a8c8f0;  // this thread's current state object

class EventHandler;

// src: reasoned name. What the state object leads to: the event handler at +0x68.
struct ThreadStateOwner {
    char unk00[0x68];
    EventHandler* handler;  // 68
};

// src: reasoned name. The part of the state object holding the owner.
struct ThreadStateView158 {
    char unk000[0x158];
    ThreadStateOwner* owner;  // 158
};

// src: reasoned name. The part of the object before the one the caller holds (0x1 bytes).
struct EventObjectFront1 {
    char unk[0x1];
};

// src: reasoned name. The part of the object the caller holds.
struct EventObjectBack {
    char unk;
};

// src: reasoned name. The object the event is about, reached from the part the caller holds.
struct EventObject1 : public EventObjectFront1, public EventObjectBack {
};

// src: reasoned name. A handle to the object, built for the event.
struct EventObjectHandle {
    void* value;  // 00
    void* unk08;  // 08
};

EventObjectHandle* FUN_1409b3c00(EventObjectHandle* handle, ThreadState* state, void* object);  // makes the handle
void FUN_14087ecd0(EventHandler* handler, uint32_t event, EventObjectHandle* handle);  // sends the event

extern uint32_t DAT_145a5c970;  // the event's id

// src: reasoned name (one instance of a template). Makes a handle to the whole object with the running thread's state
// and sends the event to that state's event handler.
void FUN_1411cb370(EventObjectBack* part)
{
    ThreadState* state = DAT_146a8c8f0;
    EventObject1* object = static_cast<EventObject1*>(part);
    EventHandler* handler = reinterpret_cast<ThreadStateView158*>(state)->owner->handler;
    EventObjectHandle handle;
    FUN_14087ecd0(handler, DAT_145a5c970, FUN_1409b3c00(&handle, state, object));
}
}   // namespace f4m_1411cb370

// @f4 0x1411cb3d0
namespace f4m_1411cb3d0 {
// src: reasoned name. The state object of the running thread (an incomplete type; views are cast per use).
struct ThreadState;

extern __declspec(thread) ThreadState* DAT_146a8c8f0;  // this thread's current state object

class EventHandler;

// src: reasoned name. What the state object leads to: the event handler at +0x68.
struct ThreadStateOwner {
    char unk00[0x68];
    EventHandler* handler;  // 68
};

// src: reasoned name. The part of the state object holding the owner.
struct ThreadStateView158 {
    char unk000[0x158];
    ThreadStateOwner* owner;  // 158
};

// src: reasoned name. The part of the object before the one the caller holds (0x1 bytes).
struct EventObjectFront1 {
    char unk[0x1];
};

// src: reasoned name. The part of the object the caller holds.
struct EventObjectBack {
    char unk;
};

// src: reasoned name. The object the event is about, reached from the part the caller holds.
struct EventObject1 : public EventObjectFront1, public EventObjectBack {
};

// src: reasoned name. A handle to the object, built for the event.
struct EventObjectHandle {
    void* value;  // 00
    void* unk08;  // 08
};

EventObjectHandle* FUN_1409b3c00(EventObjectHandle* handle, ThreadState* state, void* object);  // makes the handle
void FUN_14087ecd0(EventHandler* handler, uint32_t event, EventObjectHandle* handle);  // sends the event

extern uint32_t DAT_145a5c970;  // the event's id

// src: reasoned name (one instance of a template). Makes a handle to the whole object with the running thread's state
// and sends the event to that state's event handler.
void FUN_1411cb3d0(EventObjectBack* part)
{
    ThreadState* state = DAT_146a8c8f0;
    EventObject1* object = static_cast<EventObject1*>(part);
    EventHandler* handler = reinterpret_cast<ThreadStateView158*>(state)->owner->handler;
    EventObjectHandle handle;
    FUN_14087ecd0(handler, DAT_145a5c970, FUN_1409b3c00(&handle, state, object));
}
}   // namespace f4m_1411cb3d0

// @f4 0x1411cb430
namespace f4m_1411cb430 {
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

PointerArray* FUN_1411d50b0(void* object);

void FUN_1411cb430(void* object) {
    PointerArray* children = FUN_1411d50b0(object);
    if (children->base.size != 0) {
        for (uint32_t index = 0; index < children->base.size; ++index) {
            ChildLink* child = static_cast<ChildLink**>(children->allocator.data)[index];
            child->Slot4(static_cast<char*>(object) + child->offset);
        }
    }
}
}   // namespace f4m_1411cb430

// @f4 0x1411cb700
namespace f4m_1411cb700 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

void FUN_1408638f0(void* apThis);

void FUN_1411cb700(char* apThis)
{
	RefCounted* pObject = *reinterpret_cast<RefCounted**>(apThis + 0x1d8);
	if (pObject && _InterlockedDecrement(&pObject->iRefCount) == 0)
		pObject->DeleteThis();
	FUN_1408638f0(apThis);
}
}   // namespace f4m_1411cb700

// @f4 0x1411cb730
namespace f4m_1411cb730 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

void FUN_1408638f0(void* apThis);

void FUN_1411cb730(char* apThis)
{
	RefCounted* pObject = *reinterpret_cast<RefCounted**>(apThis + 0x1d8);
	if (pObject && _InterlockedDecrement(&pObject->iRefCount) == 0)
		pObject->DeleteThis();
	FUN_1408638f0(apThis);
}
}   // namespace f4m_1411cb730

// @f4 0x1411cb760
namespace f4m_1411cb760 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

void FUN_1408638f0(void* apThis);

void FUN_1411cb760(char* apThis)
{
	RefCounted* pObject = *reinterpret_cast<RefCounted**>(apThis + 0x1d8);
	if (pObject && _InterlockedDecrement(&pObject->iRefCount) == 0)
		pObject->DeleteThis();
	FUN_1408638f0(apThis);
}
}   // namespace f4m_1411cb760

// @f4 0x1411cb790
namespace f4m_1411cb790 {
struct Object1411cb790 {
    char pad00[0x80];
    char member[8];  // 80

    void FUN_1411cb790();
};
// Destructor of the member at +0x80.
void FUN_140863bd0(void* member);
// Base class destructor.
void FUN_1411e36f0(Object1411cb790* object);

// Destructor: destroy the member at +0x80, then the base.
void Object1411cb790::FUN_1411cb790()
{
    FUN_140863bd0(member);
    FUN_1411e36f0(this);
}
}   // namespace f4m_1411cb790

// @f4 0x1411cb7d0
namespace f4m_1411cb7d0 {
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

// Two reference-counted pointers at +0 and +0x10; FUN_1411cb7d0 releases the one at +0x10 first.
struct PointerPaircb7d0
{
	NiPointer<DeletedRefObject> m_first;   // 00
	void*                       unk08;     // 08
	NiPointer<NiRefObject>      m_second;  // 10

	void FUN_1411cb7d0();
};

void PointerPaircb7d0::FUN_1411cb7d0()
{
	m_second.Release();
	m_first.Release();
}
}   // namespace f4m_1411cb7d0

// @f4 0x1411cb820
namespace f4m_1411cb820 {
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

// Two reference-counted pointers at +0 and +0x10; FUN_1411cb7d0 releases the one at +0x10 first.
// src: RTTI (??_7?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindFlankCover@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@6B@
// at DAT_142d78498, the vtable this teardown installs).
extern const void* DAT_142d78498;

// A combat path (shared covered path, flank-cover request): the shared-path base part (torn down by FUN_140862cd0)
// up to +0xd0, then two reference-counted pointers of the request.
struct CombatPathFlankCovercb820
{
	const void*  m_vtable;  // 00
	uint64_t     unk08;     // 08
	unsigned int unk10;     // 10
	unsigned int m_state;   // 14
	uint64_t unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50;  // 18-57
	uint64_t unk58, unk60, unk68, unk70, unk78, unk80, unk88, unk90;  // 58-97
	uint64_t unk98, unkA0, unkA8, unkB0, unkB8, unkC0, unkC8;         // 98-CF
	NiPointer<DeletedRefObject> m_request;  // D0
	uint64_t                    unkD8;      // D8
	NiPointer<NiRefObject>      m_goal;     // E0

	void FUN_1411cb820();
	void FUN_1411d9840();
	void FUN_140862cd0();
};

// The destructor written out: installs the class's vtable, finishes the path when its state is 1 to 4, releases the
// pointers at +0xe0 and +0xd0, then the base part's teardown.
void CombatPathFlankCovercb820::FUN_1411cb820()
{
	m_vtable = &DAT_142d78498;
	if (m_state - 1 <= 3) {
		FUN_1411d9840();
	}
	m_goal.Release();
	m_request.Release();
	FUN_140862cd0();
}
}   // namespace f4m_1411cb820

// @f4 0x1411cb890
namespace f4m_1411cb890 {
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

// Two reference-counted pointers at +0 and +0x10; FUN_1411cb7d0 releases the one at +0x10 first.
// src: RTTI (??_7?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindFlankCover@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@6B@
// at DAT_142d78398, the vtable this teardown installs).
extern const void* DAT_142d78398;

// A combat path (shared path, flank-cover request): the shared-path base part (torn down by FUN_140862e70)
// up to +0x98, then two reference-counted pointers of the request.
struct CombatPathFlankCoverSharedcb890
{
	const void*  m_vtable;  // 00
	uint64_t     unk08;     // 08
	unsigned int unk10;     // 10
	unsigned int m_state;   // 14
	uint64_t unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50;  // 18-57
	uint64_t unk58, unk60, unk68, unk70, unk78, unk80, unk88, unk90;  // 58-97
	NiPointer<DeletedRefObject> m_request;  // 98
	uint64_t                    unkA0;      // A0
	NiPointer<NiRefObject>      m_goal;     // A8

	void FUN_1411cb890();
	void FUN_1411d9840();
	void FUN_140862e70();
};

// The destructor written out: installs the class's vtable, finishes the path when its state is 1 to 4, releases the
// pointers at +0xa8 and +0x98, then the base part's teardown.
void CombatPathFlankCoverSharedcb890::FUN_1411cb890()
{
	m_vtable = &DAT_142d78398;
	if (m_state - 1 <= 3) {
		FUN_1411d9840();
	}
	m_goal.Release();
	m_request.Release();
	FUN_140862e70();
}
}   // namespace f4m_1411cb890

// @f4 0x1411cb900
namespace f4m_1411cb900 {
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

// Two reference-counted pointers at +0 and +0x10; FUN_1411cb7d0 releases the one at +0x10 first.
// The base part's class: only its virtual destructor is used here.
class CombatCoveredPath
{
public:
	virtual ~CombatCoveredPath();
};

// src: RTTI (??_7?$CombatPathT@VCombatCoveredPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindFlankCover@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@6B@
// at DAT_142d78298, the vtable this teardown installs).
extern const void* DAT_142d78298;

// A combat path (covered path, flank-cover request): the CombatCoveredPath base part up to +0x78, then two
// reference-counted pointers of the request.
struct CombatPathFlankCoverCoveredcb900
{
	const void*  m_vtable;  // 00
	uint64_t     unk08;     // 08
	unsigned int unk10;     // 10
	unsigned int m_state;   // 14
	uint64_t unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50;  // 18-57
	uint64_t unk58, unk60, unk68, unk70;                              // 58-77
	NiPointer<DeletedRefObject> m_request;  // 78
	uint64_t                    unk80;      // 80
	NiPointer<NiRefObject>      m_goal;     // 88

	void FUN_1411cb900();
	void FUN_1411d9840();
};

// The destructor written out: installs the class's vtable, finishes the path when its state is 1 to 4, releases the
// pointers at +0x88 and +0x78, then the base part's destructor.
void CombatPathFlankCoverCoveredcb900::FUN_1411cb900()
{
	m_vtable = &DAT_142d78298;
	if (m_state - 1 <= 3) {
		FUN_1411d9840();
	}
	m_goal.Release();
	m_request.Release();
	reinterpret_cast<CombatCoveredPath*>(this)->CombatCoveredPath::~CombatCoveredPath();
}
}   // namespace f4m_1411cb900

// @f4 0x1411cb970
namespace f4m_1411cb970 {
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

// Two reference-counted pointers at +0 and +0x10; FUN_1411cb7d0 releases the one at +0x10 first.
// src: RTTI (??_7?$CombatPathT@VCombatPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindFlankCover@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@6B@
// at DAT_142d78198, the vtable this teardown installs).
extern const void* DAT_142d78198;

// A combat path (plain path, flank-cover request): the path base part (torn down by FUN_1411d8ee0)
// up to +0x40, then two reference-counted pointers of the request.
struct CombatPathFlankCoverPlaincb970
{
	const void*  m_vtable;  // 00
	uint64_t     unk08;     // 08
	unsigned int unk10;     // 10
	unsigned int m_state;   // 14
	uint64_t unk18, unk20, unk28, unk30, unk38;                       // 18-3F
	NiPointer<DeletedRefObject> m_request;  // 40
	uint64_t                    unk48;      // 48
	NiPointer<NiRefObject>      m_goal;     // 50

	void FUN_1411cb970();
	void FUN_1411d9840();
	void FUN_1411d8ee0();
};

// The destructor written out: installs the class's vtable, finishes the path when its state is 1 to 4, releases the
// pointers at +0x50 and +0x40, then the base part's teardown.
void CombatPathFlankCoverPlaincb970::FUN_1411cb970()
{
	m_vtable = &DAT_142d78198;
	if (m_state - 1 <= 3) {
		FUN_1411d9840();
	}
	m_goal.Release();
	m_request.Release();
	FUN_1411d8ee0();
}
}   // namespace f4m_1411cb970

// @f4 0x1411cb9e0
namespace f4m_1411cb9e0 {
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

void FUN_1411cb9e0(Object* apThis)
{
	if (NiRefObject* p170 = apThis->p170)
	{
		if (_InterlockedDecrement(&p170->m_uiRefCount) == 0)
			p170->DeleteThis();
	}
	FUN_1411ed740(apThis);
}
}   // namespace f4m_1411cb9e0

// @f4 0x1411cba10
namespace f4m_1411cba10 {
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

PointerArray* FUN_1411d50b0(void* object);

void FUN_1411cba10(void* object) {
    PointerArray* children = FUN_1411d50b0(object);
    if (children->base.size != 0) {
        for (uint32_t index = 0; index < children->base.size; ++index) {
            ChildLink* child = static_cast<ChildLink**>(children->allocator.data)[index];
            child->Slot4(static_cast<char*>(object) + child->offset);
        }
    }
}
}   // namespace f4m_1411cba10

// @f4 0x1411cba70
namespace f4m_1411cba70 {
// The same machine code as BSTArray<BGSProcedureBase::ParameterArray::Parameter,BSTArrayHeapAllocator>::~BSTArray<BGSProcedureBase::ParameterArray::Parameter,BSTArrayHeapAllocator>(void) (0x140010ad0); the declarations below are named after that copy's types.

struct BGSProcedureBase_ParameterArray_Parameter;  // BGSProcedureBase::ParameterArray::Parameter
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSProcedureBase::ParameterArray::Parameter, BSTArrayHeapAllocator>
struct BGSProcedureBase_ParameterArray_ParameterArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_1411cba70();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSProcedureBase_ParameterArray_ParameterArray::FUN_1411cba70()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_1411cba70

// @f4 0x1411cbba0
namespace f4m_1411cbba0 {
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

// Two reference-counted pointers; FUN_1411cbba0 releases both, the second first.
struct PointerPaircbba0
{
	NiPointer<NiRefObject> m_first;   // 00
	NiPointer<NiRefObject> m_second;  // 08

	void FUN_1411cbba0();
};

void PointerPaircbba0::FUN_1411cbba0()
{
	m_second.Release();
	m_first.Release();
}
}   // namespace f4m_1411cbba0

// @f4 0x1411cbbf0
namespace f4m_1411cbbf0 {
struct RefObj_1411cbbf0
{
    virtual void Unknown00();
    virtual void DeleteThis();
    volatile long refCount;
};

struct FieldHandler_1411cbbf0
{
    virtual void Unknown00();
    virtual void Unknown08();
    virtual void Unknown10();
    virtual void Unknown18();
    virtual void Apply(void* field);
    char pad08[0x8];
    uint32_t offset;
};

struct HandlerList_1411cbbf0
{
    FieldHandler_1411cbbf0** data;
    uint32_t capacity;
    uint32_t pad0C;
    uint32_t size;
};

HandlerList_1411cbbf0* FUN_1411d50b0();

inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

struct Holder_1411cbbf0
{
    RefObj_1411cbbf0* first;
    RefObj_1411cbbf0* second;
};

void FUN_1411cbbf0(Holder_1411cbbf0* self)
{
    RefObj_1411cbbf0* b = self->second;
    if (b && AtomicDecrement(&b->refCount) == 0) b->DeleteThis();
    RefObj_1411cbbf0* a = self->first;
    if (a && AtomicDecrement(&a->refCount) == 0) a->DeleteThis();
    HandlerList_1411cbbf0* handlers = FUN_1411d50b0();
    if (handlers->size)
    {
        for (uint32_t i = 0; i < handlers->size; ++i)
        {
            FieldHandler_1411cbbf0* handler = handlers->data[i];
            handler->Apply((char*)self + handler->offset);
        }
    }
}
}   // namespace f4m_1411cbbf0

// @f4 0x1411cbcb0
namespace f4m_1411cbcb0 {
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

// Two reference-counted pointers; FUN_1411cbcb0 releases both, the second first.
struct PointerPaircbcb0
{
	NiPointer<NiRefObject> m_first;   // 00
	NiPointer<NiRefObject> m_second;  // 08

	void FUN_1411cbcb0();
};

void PointerPaircbcb0::FUN_1411cbcb0()
{
	m_second.Release();
	m_first.Release();
}
}   // namespace f4m_1411cbcb0

// @f4 0x1411cbd00
namespace f4m_1411cbd00 {
// src: PDB 1.10.155
struct NiRefObject
{
  virtual void dtr_NiRefObject(); // vtable slot 0
  virtual void DeleteThis();     // vtable slot 1
  volatile long m_uiRefCount;    // offset 8
};

// src: PDB 1.10.155
struct CombatBehaviorFindCover
{
  NiRefObject* spPath;                     // 0x00
  NiRefObject* spCoverSearch;              // 0x08
  NiRefObject* spCoverSearchResult;        // 0x10
  NiRefObject* spCoverLocation;            // 0x18
  NiRefObject* spSuppressiveFireBehavior;  // 0x20

  // CombatBehaviorFindCover::~CombatBehaviorFindCover  // src: PDB 1.10.155
  void FUN_1411cbd00();
};

void CombatBehaviorFindCover::FUN_1411cbd00()
{
  NiRefObject* object;
  long remaining;

  object = spSuppressiveFireBehavior;
  if (object != nullptr)
  {
    remaining = _InterlockedDecrement(&object->m_uiRefCount);
    if (remaining == 0)
      object->DeleteThis();
  }

  object = spCoverLocation;
  if (object != nullptr)
  {
    remaining = _InterlockedDecrement(&object->m_uiRefCount);
    if (remaining == 0)
      object->DeleteThis();
  }

  object = spCoverSearchResult;
  if (object != nullptr)
  {
    remaining = _InterlockedDecrement(&object->m_uiRefCount);
    if (remaining == 0)
      object->DeleteThis();
  }

  object = spCoverSearch;
  if (object != nullptr)
  {
    remaining = _InterlockedDecrement(&object->m_uiRefCount);
    if (remaining == 0)
      object->DeleteThis();
  }

  object = spPath;
  if (object != nullptr)
  {
    remaining = _InterlockedDecrement(&object->m_uiRefCount);
    if (remaining == 0)
      object->DeleteThis();
  }
}
}   // namespace f4m_1411cbd00

// @f4 0x1411cbda0
namespace f4m_1411cbda0 {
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

// A heap whose first dword is the base that handles are counted from.
struct OffsetHeap
{
	int m_base;  // 00
};

// A handle to an object as its offset from the heap's base; FUN_1409b3c00 builds it.
struct OffsetHandle
{
	OffsetHandle* FUN_1409b3c00(OffsetHeap* a_heap, const void* a_object);

	OffsetHeap* m_heap;    // 00
	int         m_offset;  // 08
};

struct EventQueue
{
	void* FUN_14087ecd0(int a_event, const OffsetHandle& a_handle);
};

struct EventHub
{
	void*       m_unk00;  // 00
	void*       m_unk08;  // 08
	void*       m_unk10;  // 10
	void*       m_unk18;  // 18
	void*       m_unk20;  // 20
	void*       m_unk28;  // 28
	void*       m_unk30;  // 30
	void*       m_unk38;  // 38
	void*       m_unk40;  // 40
	void*       m_unk48;  // 48
	void*       m_unk50;  // 50
	void*       m_unk58;  // 58
	void*       m_unk60;  // 60
	EventQueue* m_queue;  // 68
};

// The thread's heap, with the event hub at +0x158.
struct ThreadHeap : OffsetHeap
{
	void*     m_unk008;  // 008
	void*     m_unk010;  // 010
	void*     m_unk018;  // 018
	void*     m_unk020;  // 020
	void*     m_unk028;  // 028
	void*     m_unk030;  // 030
	void*     m_unk038;  // 038
	void*     m_unk040;  // 040
	void*     m_unk048;  // 048
	void*     m_unk050;  // 050
	void*     m_unk058;  // 058
	void*     m_unk060;  // 060
	void*     m_unk068;  // 068
	void*     m_unk070;  // 070
	void*     m_unk078;  // 078
	void*     m_unk080;  // 080
	void*     m_unk088;  // 088
	void*     m_unk090;  // 090
	void*     m_unk098;  // 098
	void*     m_unk0A0;  // 0A0
	void*     m_unk0A8;  // 0A8
	void*     m_unk0B0;  // 0B0
	void*     m_unk0B8;  // 0B8
	void*     m_unk0C0;  // 0C0
	void*     m_unk0C8;  // 0C8
	void*     m_unk0D0;  // 0D0
	void*     m_unk0D8;  // 0D8
	void*     m_unk0E0;  // 0E0
	void*     m_unk0E8;  // 0E8
	void*     m_unk0F0;  // 0F0
	void*     m_unk0F8;  // 0F8
	void*     m_unk100;  // 100
	void*     m_unk108;  // 108
	void*     m_unk110;  // 110
	void*     m_unk118;  // 118
	void*     m_unk120;  // 120
	void*     m_unk128;  // 128
	void*     m_unk130;  // 130
	void*     m_unk138;  // 138
	void*     m_unk140;  // 140
	void*     m_unk148;  // 148
	void*     m_unk150;  // 150
	EventHub* m_hub;     // 158
};

extern __declspec(thread) ThreadHeap* DAT_146a8c8f0;
extern int DAT_145a5c970;

// Two empty bases: the first at +0, the second at +1; the handle is made from the object reached back from the second.
struct EmptyTag {};
struct EventTag {};

// Releases the pointers at +0x10 and +8, then posts event DAT_145a5c970 with a handle to itself to the thread's
// queue and returns what the queue returns.
struct ReleasingEventSourcecbda0 : EmptyTag, EventTag
{
	NiPointer<NiRefObject> m_first;   // 08
	NiPointer<NiRefObject> m_second;  // 10

	void* FUN_1411cbda0();
};

void* ReleasingEventSourcecbda0::FUN_1411cbda0()
{
	m_second.Release();
	m_first.Release();
	ThreadHeap* heap = DAT_146a8c8f0;
	EventTag* tag = this;
	ReleasingEventSourcecbda0* source = static_cast<ReleasingEventSourcecbda0*>(tag);
	EventQueue* queue = heap->m_hub->m_queue;
	OffsetHandle handle;
	return queue->FUN_14087ecd0(DAT_145a5c970, *handle.FUN_1409b3c00(heap, source));
}
}   // namespace f4m_1411cbda0

// @f4 0x1411cbe40
namespace f4m_1411cbe40 {
extern "C" long _InterlockedDecrement(long* value);

struct RefCounted
{
    virtual void unknown000();
    virtual void unknown008();
    long refCount;
};

struct Owner
{
    uint8_t unknown000[0x10];
    RefCounted* refCounted;
};

void FUN_14108a530(Owner* object);

void FUN_1411cbe40(Owner* object)
{
    RefCounted* refCounted = object->refCounted;
    if (refCounted != NULL && _InterlockedDecrement(&refCounted->refCount) == 0)
        refCounted->unknown008();
    FUN_14108a530(object);
}
}   // namespace f4m_1411cbe40

// @f4 0x1411cbe70
namespace f4m_1411cbe70 {
extern "C" long _InterlockedDecrement(long* value);

struct RefCounted
{
    virtual void unknown000();
    virtual void unknown008();
    long refCount;
};

struct Owner
{
    uint8_t unknown000[0x10];
    RefCounted* refCounted;
};

void FUN_14108a530(Owner* object);

void FUN_1411cbe70(Owner* object)
{
    RefCounted* refCounted = object->refCounted;
    if (refCounted != NULL && _InterlockedDecrement(&refCounted->refCount) == 0)
        refCounted->unknown008();
    FUN_14108a530(object);
}
}   // namespace f4m_1411cbe70

// @f4 0x1411cbec0
namespace f4m_1411cbec0 {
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

// A word, a reference-counted pointer and a dword; FUN_1411cbec0 copies another one into it (the copy assignment).
struct PointerRecordcbec0
{
	void*                  m_key;      // 00
	NiPointer<NiRefObject> m_object;   // 08
	unsigned int           m_value;    // 10

	PointerRecordcbec0& FUN_1411cbec0(const PointerRecordcbec0& a_other);
};

PointerRecordcbec0& PointerRecordcbec0::FUN_1411cbec0(const PointerRecordcbec0& a_other)
{
	m_key = a_other.m_key;
	NiRefObject* old = m_object.m_object;
	NiRefObject* object = a_other.m_object.m_object;
	if (old != object) {
		if (object) {
			_InterlockedIncrement(&object->m_refCount);
		}
		m_object.m_object = object;
		if (old) {
			old->DecRefCount();
		}
	}
	m_value = a_other.m_value;
	return *this;
}
}   // namespace f4m_1411cbec0

// @f4 0x1411cbfb0
namespace f4m_1411cbfb0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

class CombatObjectBase;

// src: RTTI (IBSTCreator<CombatObjectBase>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* FUN_1411cbfb0(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::FUN_1411cbfb0(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1411cbfb0
