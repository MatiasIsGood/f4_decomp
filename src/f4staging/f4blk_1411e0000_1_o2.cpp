// src/f4staging/f4blk_1411e0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "BSTArray.h"
#include <new>
#include "NiPoint3.h"
#include <float.h>

// @f4 0x1411e1130
namespace f4m_1411e1130 {
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0xc];
	unsigned int u14;
};

extern void* DAT_142d79ae8[];
void FUN_1411d9840();
void FUN_1411d8ee0(Object*);

void FUN_1411e1130(Object* apThis)
{
	apThis->pVtable = DAT_142d79ae8;
	if ((apThis->u14 - 1) <= 3)
	{
	FUN_1411d9840();
	}
	FUN_1411d8ee0(apThis);
}
}   // namespace f4m_1411e1130

// @f4 0x1411e1190
namespace f4m_1411e1190 {
extern "C" void FUN_14249c4f0(void* self);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" void FUN_14000da30(void* self, int flag);
extern "C" int DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct Cls_1411e1190 {
    void* unk00;
    void* unk08;
    void* unk10;
};

struct RefCounted_1411e1190 {
    volatile long refCount;
};

struct RefCounted8_1411e1190 {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" void FUN_1411e1190(Cls_1411e1190* self)
{
    void* rdi = self->unk10;
    if (rdi != nullptr) {
        if (_InterlockedDecrement(&reinterpret_cast<RefCounted_1411e1190*>(rdi)->refCount) == 0) {
            FUN_14249c4f0(rdi);
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, rdi, false);
        }
    }
    void* rcx = self->unk08;
    if (rcx != nullptr) {
        if (_InterlockedDecrement(&reinterpret_cast<RefCounted8_1411e1190*>(rcx)->refCount) == 0) {
            void** vtbl = *reinterpret_cast<void***>(rcx);
            reinterpret_cast<void(*)(void*, int)>(vtbl[0])(rcx, 1);
        }
    }
    void* rcx2 = self->unk00;
    if (rcx2 != nullptr) {
        if (_InterlockedDecrement(&reinterpret_cast<RefCounted_1411e1190*>(rcx2)->refCount) == 0) {
            FUN_14000da30(rcx2, 1);
        }
    }
}
}   // namespace f4m_1411e1190

// @f4 0x1411e1230
namespace f4m_1411e1230 {
struct Shared_1411e1230
{
    void* FUN_14000da30(uint32_t flags); // deleting destructor

    volatile long refCount; // 0x00
};

// A counted pointer whose target keeps its count at offset 0.
struct SharedPtr_1411e1230
{
    SharedPtr_1411e1230& FUN_1411e1230(const SharedPtr_1411e1230& other);

    Shared_1411e1230* object; // 0x00
};

// Assignment.
SharedPtr_1411e1230& SharedPtr_1411e1230::FUN_1411e1230(const SharedPtr_1411e1230& other)
{
    Shared_1411e1230* incoming = other.object;
    Shared_1411e1230* previous = object;
    if (incoming != previous)
    {
        if (incoming)
        {
            _InterlockedIncrement(&incoming->refCount);
        }
        object = incoming;
        if (previous && _InterlockedDecrement(&previous->refCount) == 0)
        {
            previous->FUN_14000da30(1);
        }
    }
    return *this;
}
}   // namespace f4m_1411e1230

// @f4 0x1411e1270
namespace f4m_1411e1270 {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* FUN_1411e1270(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace f4m_1411e1270

// @f4 0x1411e12c0
namespace f4m_1411e12c0 {
extern "C" void FUN_14000da30(void* self, int a);
extern "C" void FUN_14000d7d0(void* dst, void* src);

struct RefCounted_1411e12c0 {
    volatile long refCount;
};

struct RefCounted8_1411e12c0 {
    uint8_t unk00[8];
    volatile long refCount;
};

struct Cls_1411e12c0 {
    RefCounted_1411e12c0* unk00;
    RefCounted8_1411e12c0* unk08;
    uint8_t unk10[0x10];
};

extern "C" Cls_1411e12c0* FUN_1411e12c0(Cls_1411e12c0* self, Cls_1411e12c0* other)
{
    RefCounted_1411e12c0* rax = other->unk00;
    RefCounted_1411e12c0* rcx = self->unk00;
    if (rax != rcx) {
        if (rax != nullptr) {
            _InterlockedIncrement(&rax->refCount);
        }
        self->unk00 = rax;
        if (rcx != nullptr) {
            if (_InterlockedDecrement(&rcx->refCount) == 0) {
                FUN_14000da30(rcx, 1);
            }
        }
    }
    RefCounted8_1411e12c0* rax2 = other->unk08;
    RefCounted8_1411e12c0* rcx2 = self->unk08;
    if (rax2 != rcx2) {
        if (rax2 != nullptr) {
            _InterlockedIncrement(&rax2->refCount);
        }
        self->unk08 = rax2;
        if (rcx2 != nullptr) {
            if (_InterlockedDecrement(&rcx2->refCount) == 0) {
                void** vtbl = *reinterpret_cast<void***>(rcx2);
                reinterpret_cast<void(*)(void*, int)>(vtbl[0])(rcx2, 1);
            }
        }
    }
    FUN_14000d7d0(reinterpret_cast<uint8_t*>(self) + 0x10, reinterpret_cast<uint8_t*>(other) + 0x10);
    return self;
}
}   // namespace f4m_1411e12c0

// @f4 0x1411e1410
namespace f4m_1411e1410 {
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

	void* FUN_1411e1410(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::FUN_1411e1410(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1411e1410

// @f4 0x1411e1460
namespace f4m_1411e1460 {
class CombatObjectBase;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void FUN_141b0f450(void* pool, int* initState);
void FUN_141b0f2e0(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<CombatAnimatedPath, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* AutoRegisterCreator_CombatAnimatedPath_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
{
    creator->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1411e1460

// @f4 0x1411e14b0
namespace f4m_1411e14b0 {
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

	void* FUN_1411e14b0(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::FUN_1411e14b0(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1411e14b0

// @f4 0x1411e1500
namespace f4m_1411e1500 {
class CombatObjectBase;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void FUN_141b0f450(void* pool, int* initState);
void FUN_141b0f2e0(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<CombatAnimatedPath, CombatObjectBase>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* BSTDerivedCreator_CombatAnimatedPath_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
{
    creator->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1411e1500

// @f4 0x1411e1550
namespace f4m_1411e1550 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* apManager, int* apState);

struct Member8
{
	char data[0x18];
};

struct Object
{
	char pad00[0x8];
	Member8 k8;
	unsigned __int64 u20;
};
void FUN_1411e1190(void* apThis);

Object* FUN_1411e1550(Object* apThis, unsigned int auiFlags)
{
	apThis->u20 = 0;
	FUN_1411e1190(&apThis->k8);
	if (auiFlags & 1)
	{
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		DAT_1438cc980.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace f4m_1411e1550

// @f4 0x1411e15c0
namespace f4m_1411e15c0 {
struct MemoryManager;

struct CombatAnimatedPath
{
    const void* dispatch;
    uint32_t referenceCount;
    uint32_t pathFlags;
    uint32_t requestId;
    uint32_t state;
};

extern const void* DAT_142d79ae8[];
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_1411d9840(CombatAnimatedPath* path);
void FUN_1411d8ee0(CombatAnimatedPath* path);
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* storage, bool aligned);

CombatAnimatedPath* FUN_1411e15c0(CombatAnimatedPath* path, uint32_t deletionFlags)
{
    path->dispatch = DAT_142d79ae8;
    if (path->state - 1u <= 3u) {
        FUN_1411d9840(path);
    }
    FUN_1411d8ee0(path);
    if (deletionFlags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, path, false);
    }
    return path;
}
}   // namespace f4m_1411e15c0

// @f4 0x1411e1650
namespace f4m_1411e1650 {
struct Localm58;
struct Object;

struct Localm58
{
	char pad00[0x30];
};

struct Member168_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x168];
	Member168_Object k168;
};

unsigned __int64 FUN_142488de0(void*);
void FUN_1411dfdf0(void*, unsigned __int64, float, float);

void FUN_1411e1650(Object* apThis, void*, float afArg2, float afArg3)
{
	Localm58 kLocalm58;
	unsigned __int64 r0 = FUN_142488de0(&kLocalm58);
	FUN_1411dfdf0(&apThis->k168, r0, afArg2, afArg3);
}
}   // namespace f4m_1411e1650

// @f4 0x1411e16b0
namespace f4m_1411e16b0 {
struct CombatPathingLocationWeightedGoal;  // CombatPathingLocationWeightedGoal

// BSTArray<CombatPathingLocationWeightedGoal, BSTArrayHeapAllocator>
struct CombatPathingLocationWeightedGoalArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t CombatPathingLocationWeightedGoalArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 64  /* sizeof(CombatPathingLocationWeightedGoal) */);
}
}   // namespace f4m_1411e16b0

// @f4 0x1411e16f0
namespace f4m_1411e16f0 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_1411e16f0(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 40;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_1411e16f0

// @f4 0x1411e1740
namespace f4m_1411e1740 {
class CombatAnimatedPath;

bool FUN_1411e1740(const CombatAnimatedPath*)
{
    return false;
}
}   // namespace f4m_1411e1740

// @f4 0x1411e1750
namespace f4m_1411e1750 {
struct BSTTupleBGSWorldLocationFloat;  // BSTTuple<BGSWorldLocation,float>

// BSTArray<BSTTuple<BGSWorldLocation,float>, BSTArrayHeapAllocator>
struct BSTTupleBGSWorldLocationFloatArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTTupleBGSWorldLocationFloatArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1411e1750

// @f4 0x1411e1780
namespace f4m_1411e1780 {
class CombatAnimatedPath;

int FUN_1411e1780(const CombatAnimatedPath*)
{
    return 0;
}
}   // namespace f4m_1411e1780

// @f4 0x1411e1790
namespace f4m_1411e1790 {
// An 8-byte item whose first word starts at zero.
struct Item {
    Item() : value(0) {}
    uint32_t value;
    uint32_t unk04;
};

struct ItemArray {
    Item* items;
};

// Constructs count items in place from index on.
void FUN_1411e1790(ItemArray* array, uint32_t index, uint32_t count) {
    Item* item = &array->items[index];
    for (uint32_t i = 0; i < count; ++i) {
        new (item) Item;
        ++item;
    }
}
}   // namespace f4m_1411e1790

// @f4 0x1411e17c0
namespace f4m_1411e17c0 {
extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;

// One 32-byte element of the table.
struct ResetEntry {
    float x;
    float y;
    float z;
    uint32_t field_0c;
    void* link;
    uint64_t field_18;
};

struct ResetTable {
    ResetEntry* entries;
};

// Resets a run of entries to the zero point and clears their links.
void FUN_1411e17c0(ResetTable* table, uint32_t index, uint32_t count)
{
    ResetEntry* entry = table->entries + index;
    for (uint32_t i = 0; i < count; ++i) {
        if (entry) {
            entry->x = DAT_145c08da0;
            entry->y = DAT_145c08da4;
            float z = DAT_145c08da8;
            entry->link = nullptr;
            entry->z = z;
        }
        ++entry;
    }
}
}   // namespace f4m_1411e17c0

// @f4 0x1411e1810
namespace f4m_1411e1810 {
// src: PDB 1.10.155
struct BSIntrusiveRefCounted {
    int32_t refCount;
};

// src: PDB 1.10.155
template <class T>
struct BSStrongPointer {
    T* pPtr;
};

// src: PDB 1.10.155 — has vtable, refCount at offset 8
struct BSPathingRequest {
    void* pVtbl;
    BSIntrusiveRefCounted refCounted;
};

// src: PDB 1.10.155
struct BSPathingSolution : BSIntrusiveRefCounted {
};

// src: PDB 1.10.155
struct QueuedPathData {
    BSStrongPointer<BSPathingRequest> spQueue;
    BSStrongPointer<BSPathingRequest> spRequest;
    BSStrongPointer<BSPathingSolution> spPath;
};

// src: PDB 1.10.155
struct BSTScatterTableEntry_CombatPath {
    const void* Key;
    QueuedPathData Value;
    void* pNext;
};

void FUN_1411e1810(
        BSTScatterTableEntry_CombatPath* apEntry,
        BSTScatterTableEntry_CombatPath* apNext,
        const void** aKey,
        const QueuedPathData* aValue)
{
    if (apEntry != nullptr) {
        apEntry->Key = *aKey;
        apEntry->Value.spQueue.pPtr = aValue->spQueue.pPtr;
        if (aValue->spQueue.pPtr != nullptr) {
            _InterlockedIncrement((long*)aValue->spQueue.pPtr);
        }
        apEntry->Value.spRequest.pPtr = aValue->spRequest.pPtr;
        BSPathingRequest* pPtr = aValue->spRequest.pPtr;
        if (pPtr != nullptr) {
            _InterlockedIncrement((long*)&pPtr->refCounted.refCount);
        }
        apEntry->Value.spPath.pPtr = aValue->spPath.pPtr;
        BSPathingSolution* v5 = aValue->spPath.pPtr;
        if (v5 != nullptr) {
            _InterlockedIncrement((long*)v5);
        }
        apEntry->pNext = apNext;
    }
}
}   // namespace f4m_1411e1810

// @f4 0x1411e1860
namespace f4m_1411e1860 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager* manager, int* state);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);

extern long DAT_145c08e70;

class NiRefObject {
public:
    NiRefObject() : refCount(0) { _InterlockedIncrement(&DAT_145c08e70); }
    virtual ~NiRefObject();
    virtual void DeleteThis();
    unsigned refCount;
};

class CombatObjectBase : public NiRefObject {
public:
    virtual ~CombatObjectBase();
};

class CombatObjectSaveLoadManager;
class BGSSaveGameBuffer;
class BGSLoadGameBuffer;
template<class T, class Manager, class Save, class Load>
class CombatObjectT : public CombatObjectBase {};
class CombatObject : public CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer> {};

template<class T> class NiPointer {
    T* ptr;
public:
    NiPointer() : ptr(0) {}
};

class CombatPathController;

struct AITimer {
    float fStartTime;
    float fTargetTime;

    AITimer() : fStartTime(-FLT_MAX), fTargetTime(-FLT_MAX) {}
};

class CombatPath : public CombatObject {
    unsigned hActor;
    int eState;
    int eLastState;
    int eSpeed;
    AITimer RetryTimer;
    AITimer WaitTimer;
    NiPointer<CombatPathController> spPathController;
    int Flags;
public:
    CombatPath() : hActor(0), Flags(0) {}
};

class CombatAnimatedPath : public CombatPath {
    NiPoint3 Destination;
public:
    virtual ~CombatAnimatedPath();
};

template<class Base>
class IBSTCreator {
public:
    virtual ~IBSTCreator();
    virtual Base* Create() const = 0;
};

template<class Derived, class Base>
class BSTDerivedCreator : public IBSTCreator<Base> {
public:
    virtual Base* Create() const;
};

template<class Derived, class Base>
// src: PC_PDB_2019 0x1411e1860
Base* BSTDerivedCreator<Derived, Base>::Create() const {
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    void* storage = FUN_141b0efd0(&DAT_1438cc980, sizeof(Derived), 0, false);
    return new (storage) Derived;
}

template CombatObjectBase* BSTDerivedCreator<CombatAnimatedPath, CombatObjectBase>::Create() const;
}   // namespace f4m_1411e1860

// @f4 0x1411e18f0
namespace f4m_1411e18f0 {
class CombatAnimatedPath;

int FUN_1411e18f0(const CombatAnimatedPath*)
{
    return 0;
}
}   // namespace f4m_1411e18f0

// @f4 0x1411e1900
namespace f4m_1411e1900 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_1411e1900(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1411e1900

// @f4 0x1411e1940
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_1411e1940 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void FUN_1411e1940(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_1411e1940
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x1411e1960
namespace f4m_1411e1960 {
struct Object;

struct Member8_Object
{
	char data[0x18];
};

struct Object
{
	char pad00[0x8];
	Member8_Object k8;
	unsigned __int64 u20;
};

void FUN_1411e1190(void*);

void FUN_1411e1960(Object* apThis)
{
	apThis->u20 = 0;
	FUN_1411e1190(&apThis->k8);
}
}   // namespace f4m_1411e1960

// @f4 0x1411e1980
namespace f4m_1411e1980 {
// Does nothing (an empty override or callback).
void FUN_1411e1980()
{
}
}   // namespace f4m_1411e1980

// @f4 0x1411e1990
namespace f4m_1411e1990 {
void* FUN_1411e1990(char** apThis)
{
	return *reinterpret_cast<void**>(*apThis + 0x168);
}
}   // namespace f4m_1411e1990

// @f4 0x1411e19a0
namespace f4m_1411e19a0 {
void* FUN_1411e19a0(char** apThis)
{
	return *reinterpret_cast<void**>(*apThis + 0x168);
}
}   // namespace f4m_1411e19a0

// @f4 0x1411e19b0
namespace f4m_1411e19b0 {
void* FUN_1411e19b0(char** apThis)
{
	return *reinterpret_cast<void**>(*apThis + 0x168);
}
}   // namespace f4m_1411e19b0

// @f4 0x1411e19c0
namespace f4m_1411e19c0 {
void* FUN_1411e19c0(char** apThis)
{
	return *reinterpret_cast<void**>(*apThis + 0x168);
}
}   // namespace f4m_1411e19c0

// @f4 0x1411e19d0
namespace f4m_1411e19d0 {
void* FUN_1411e19d0(char** apThis)
{
	return *reinterpret_cast<void**>(*apThis + 0x168);
}
}   // namespace f4m_1411e19d0

// @f4 0x1411e19e0
namespace f4m_1411e19e0 {
struct Obj {
    char m_pad_0x0[0x168];
    void* m_value;
};

void* FUN_1411e19e0(Obj* self) { return self->m_value; }
}   // namespace f4m_1411e19e0

// @f4 0x1411e19f0
namespace f4m_1411e19f0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_1411e1a60(void*);

void FUN_1411e19f0(Object* apArg1)
{
    FUN_1411e1a60(&apArg1->m8);
}
}   // namespace f4m_1411e19f0

// @f4 0x1411e1a00
namespace f4m_1411e1a00 {
struct Entry
{
    void* key;
    uint8_t unknown008[0x18];
    Entry* next;
};

struct Table
{
    uint8_t unknown000[4];
    uint32_t capacity;
    uint8_t unknown008[8];
    void* endMarker;
};

struct KeyReference
{
    void* pointer;
};

Entry* FUN_1411e1a00(Table* table, Entry* buckets, uint32_t hash, KeyReference* key)
{
    Entry* found = NULL;
    if (buckets != NULL)
    {
        uint32_t bucket = (table->capacity - 1) & hash;
        Entry* entry = &buckets[bucket];
        if (entry != NULL && entry->next != NULL)
        {
            void* target = key->pointer;
            do
            {
                if (entry->key == target)
                {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry != NULL && entry != table->endMarker);
        }
    }
    return found;
}
}   // namespace f4m_1411e1a00

// @f4 0x1411e1a60
namespace f4m_1411e1a60 {
class CombatPath;

void FUN_141b10830(uint32_t& crc, uint64_t data, uint32_t seed) throw();    // BSCRC32::GenerateCRC

struct QueuedPathData
{
    void* spQueue;      // 0x00
    void* spRequest;    // 0x08
    void* spPath;       // 0x10

    QueuedPathData& FUN_1411e12c0(const QueuedPathData& other);     // operator=
};

struct Entry_1411e1a60
{
    const CombatPath* key;          // 0x00
    QueuedPathData value;           // 0x08
    Entry_1411e1a60* next;          // 0x20: null when the slot is empty
};

struct Table_1411e1a60
{
    uint32_t pad00;
    uint32_t capacity;              // 0x04
    char pad08[0x8];
    Entry_1411e1a60* sentinel;      // 0x10
    char pad18[0x8];
    Entry_1411e1a60* entries;       // 0x20

    bool FUN_1411e1a60(const CombatPath* const& aKey, QueuedPathData& aValue) const;
};

// src: PC_PDB_2019 0x1411e1a60
bool Table_1411e1a60::FUN_1411e1a60(const CombatPath* const& aKey, QueuedPathData& aValue) const
{
    uint32_t hash;
    FUN_141b10830(hash, (uint64_t)aKey, 0);
    Entry_1411e1a60* result = 0;
    if (entries)
    {
        Entry_1411e1a60* entry = &entries[hash & (capacity - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == aKey)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    bool found = result != 0;
    if (found)
        aValue.FUN_1411e12c0(result->value);
    return found;
}
}   // namespace f4m_1411e1a60

// @f4 0x1411e1b10
namespace f4m_1411e1b10 {
class ScatterTable
{
public:
    struct Entry
    {
        unsigned char unknown000[0x20];
        Entry* next;
    };

    Entry* FUN_1411e1b10(Entry* entries);

    unsigned char unknown000[4];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
};

ScatterTable::Entry* ScatterTable::FUN_1411e1b10(Entry* entries)
{
    Entry* entry = 0;
    if (freeCount != 0)
    {
        uint32_t mask = capacity - 1;
        do
        {
            freeIndex = (freeIndex - 1) & mask;
            Entry* candidate = &entries[freeIndex];
            if (candidate->next == 0)
                entry = candidate;
        } while (entry == 0);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_1411e1b10

// @f4 0x1411e1b70
namespace f4m_1411e1b70 {
extern uint32_t DAT_145a5cad4, DAT_145a5cad0;
extern const char DAT_142d0d468[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatAnimatedPath; caches the registered type ID.
uint32_t FUN_1411e1b70() {
    if (!(DAT_145a5cad4 & 1)) {
        DAT_145a5cad4 |= 1;
        return DAT_145a5cad0 = FUN_14108a550(DAT_142d0d468);
    }
    return DAT_145a5cad0;
}
}   // namespace f4m_1411e1b70

// @f4 0x1411e1bb0
namespace f4m_1411e1bb0 {
class CombatAnimatedPath;

int FUN_1411e1bb0(const CombatAnimatedPath*)
{
    return 0;
}
}   // namespace f4m_1411e1bb0

// @f4 0x1411e1bc0
namespace f4m_1411e1bc0 {
class CombatAnimatedPath;

int FUN_1411e1bc0(const CombatAnimatedPath*)
{
    return 0;
}
}   // namespace f4m_1411e1bc0

// @f4 0x1411e1bd0
namespace f4m_1411e1bd0 {
extern uint32_t DAT_145a5cad4, DAT_145a5cad0;
extern const char DAT_142d0d468[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatAnimatedPath; caches the registered type ID.
uint32_t FUN_1411e1bd0() {
    if (!(DAT_145a5cad4 & 1)) {
        DAT_145a5cad4 |= 1;
        return DAT_145a5cad0 = FUN_14108a550(DAT_142d0d468);
    }
    return DAT_145a5cad0;
}
}   // namespace f4m_1411e1bd0

// @f4 0x1411e1c10
namespace f4m_1411e1c10 {
class CombatAnimatedPath;

int FUN_1411e1c10(const CombatAnimatedPath*)
{
    return 0;
}
}   // namespace f4m_1411e1c10

// @f4 0x1411e1c20
namespace f4m_1411e1c20 {
__int64 FUN_1411e1c20(const __int64* value)
{
    return *value;
}
}   // namespace f4m_1411e1c20

// @f4 0x1411e1c30
namespace f4m_1411e1c30 {
__int64 FUN_1411e1c30(const __int64* value)
{
    return *value;
}
}   // namespace f4m_1411e1c30

// @f4 0x1411e1c40
namespace f4m_1411e1c40 {
class CombatAnimatedPath;

int FUN_1411e1c40(const CombatAnimatedPath*)
{
    return 0;
}
}   // namespace f4m_1411e1c40

// @f4 0x1411e1c50
namespace f4m_1411e1c50 {
extern uint32_t DAT_145a5cad4, DAT_145a5cad0;
extern const char DAT_142d0d468[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatAnimatedPath; caches the registered type ID.
uint32_t FUN_1411e1c50() {
    if (!(DAT_145a5cad4 & 1)) {
        DAT_145a5cad4 |= 1;
        return DAT_145a5cad0 = FUN_14108a550(DAT_142d0d468);
    }
    return DAT_145a5cad0;
}
}   // namespace f4m_1411e1c50

// @f4 0x1411e1c90
namespace f4m_1411e1c90 {
void FUN_141b10830(uint32_t* result, uint64_t value, uint32_t seed);

uint32_t FUN_1411e1c90(void* unused, const uint64_t* value)
{
    uint32_t hash;
    FUN_141b10830(&hash, *value, 0);
    return hash;
}
}   // namespace f4m_1411e1c90

// @f4 0x1411e1e70
namespace f4m_1411e1e70 {
// Does nothing (an empty override or callback).
void FUN_1411e1e70()
{
}
}   // namespace f4m_1411e1e70

// @f4 0x1411e1e80
namespace f4m_1411e1e80 {
struct C {
    long long unk00;
    long long unk08;
    long long unk10;
    long long unk18;
    long long unk20;
    long long unk28;
    long long unk30;
    long long unk38;
    long long unk40;
    long long unk48;
    long long unk50;
    long long unk58;
    long long unk60;
    long long unk68;
    long long unk70;
    long long unk78;
    long long unk80;
    long long unk88;
    long long unk90;
    long long unk98;
    long long unka0;
    long long unka8;
    long long unkb0;
    long long unkb8;
    long long unkc0;
    long long unkc8;
    long long unkd0;
    long long unkd8;
    long long unke0;
    long long unke8;
    long long unkf0;
    long long unkf8;
    long long unk100;
    long long unk108;
    long long unk110;
    long long unk118;
    long long unk120;
    long long unk128;
    long long unk130;
    long long unk138;
    long long unk140;
    long long unk148;
    long long unk150;
    long long unk158;
    long long unk160;
    long long unk168;
    long long unk170;
    long long unk178;
    long long unk180;
    long long unk188;
    long long unk190;
    unsigned int unk198;
};

unsigned int FUN_1411e1e80(C* self)
{
    return self->unk198;
}
}   // namespace f4m_1411e1e80

// @f4 0x1411e1e90
namespace f4m_1411e1e90 {
void* FUN_1411e1e90(void* value)
{
    return value;
}
}   // namespace f4m_1411e1e90

// @f4 0x1411e1ea0
namespace f4m_1411e1ea0 {
void* FUN_1411e1ea0(void* value)
{
    return value;
}
}   // namespace f4m_1411e1ea0

// @f4 0x1411e1eb0
namespace f4m_1411e1eb0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
};

void* FUN_1411e1eb0(UnkObject* self) {
    return self->unk10;
}
}   // namespace f4m_1411e1eb0

// @f4 0x1411e1ec0
namespace f4m_1411e1ec0 {
// Object whose state value at offset 0x14 is queried; earlier fields are unknown.
struct Unk1411e1ec0Obj {
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    int unk10;
    int unk14;
};

// True when the state value at offset 0x14 equals 9.
bool FUN_1411e1ec0(Unk1411e1ec0Obj* obj) {
    return obj->unk14 == 9;
}
}   // namespace f4m_1411e1ec0

// @f4 0x1411e1ed0
namespace f4m_1411e1ed0 {
// Stand-in for the class this predicate belongs to; only the field it tests is
// known, the preceding members are placeholders at their offsets.
class Unknown1411e1ed0 {
public:
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;

    bool FUN_1411e1ed0();
};

// True when the object's state field equals 3.
bool Unknown1411e1ed0::FUN_1411e1ed0() {
    return unk14 == 3;
}
}   // namespace f4m_1411e1ed0

// @f4 0x1411e1ee0
namespace f4m_1411e1ee0 {
struct Self1411e1ee0 {
    void* f00;
    void* f08;
    int f10;
    int value;
};

// src: reasoned - true when the dword field at 0x14 is non-zero
bool FUN_1411e1ee0(Self1411e1ee0* self)
{
    return self->value != 0;
}
}   // namespace f4m_1411e1ee0

// @f4 0x1411e1ef0
namespace f4m_1411e1ef0 {
extern char DAT_1437efd68;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_1411e1ef0() const;
};

const void* BGSProcedureRangeExecState::FUN_1411e1ef0() const
{
    return &DAT_1437efd68;
}
}   // namespace f4m_1411e1ef0

// @f4 0x1411e1f00
namespace f4m_1411e1f00 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_1411e1f00(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1411e1f00

// @f4 0x1411e1f10
namespace f4m_1411e1f10 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_1411e1f10(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1411e1f10

// @f4 0x1411e1f20
namespace f4m_1411e1f20 {
class CombatAnimatedPath;

bool FUN_1411e1f20(const CombatAnimatedPath*)
{
    return false;
}
}   // namespace f4m_1411e1f20

// @f4 0x1411e1f30
namespace f4m_1411e1f30 {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void FUN_141b0f450(void* heap, void* initState);
void* FUN_141b0efd0(void* heap, size_t size, unsigned int alignment, bool aligned);
void FUN_141b0f2e0(void* heap, void* memory, bool aligned);
void FUN_141b10830(unsigned int* hash, unsigned __int64 key, unsigned int seed);

struct Entry_FUN_1411e1f30
{
    unsigned __int64 key;
    void* value[3];
    Entry_FUN_1411e1f30* next;
};

struct Table_FUN_1411e1f30
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_FUN_1411e1f30* entries;
};

void FUN_1411e21f0(Table_FUN_1411e1f30* table, Entry_FUN_1411e1f30* entries, unsigned int hash, Entry_FUN_1411e1f30* source);

void FUN_1411e1f30(Table_FUN_1411e1f30* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_FUN_1411e1f30* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    Entry_FUN_1411e1f30* entries = (Entry_FUN_1411e1f30*)FUN_141b0efd0(&DAT_1438cc980, (size_t)newCapacity * sizeof(Entry_FUN_1411e1f30), 0, false);
    table->capacity = newCapacity;
    table->freeCount = newCapacity;
    table->entries = entries;
    table->freeIndex = newCapacity;

    if (entries)
    {
        for (unsigned int n = newCapacity; n; --n)
        {
            entries->next = 0;
            ++entries;
        }
    }

    if (oldEntries)
    {
        Entry_FUN_1411e1f30* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                FUN_141b10830(&hash, e->key, 0);
                FUN_1411e21f0(table, table->entries, hash, e);
            }
            ++e;
        }
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_1411e1f30
