// src/f4staging/f4blk_140760000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x1407671b0
namespace f4m_1407671b0 {
struct RefCountedObject_1407671b0 {
    virtual void unk00(int flags) = 0;

    long refCount;
};

struct RefHolderSource_1407671b0 {
    uint64_t field00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    RefCountedObject_1407671b0* object;
};

bool FUN_1407671b0(RefHolderSource_1407671b0* source, RefCountedObject_1407671b0** target)
{
    RefCountedObject_1407671b0* incoming = source->object;
    if (incoming != 0) {
        RefCountedObject_1407671b0* previous = *target;
        if (incoming != previous) {
            _InterlockedIncrement(&incoming->refCount);
            *target = incoming;
            if (previous != 0 && _InterlockedDecrement(&previous->refCount) == 0)
                previous->unk00(1);
        }
        return true;
    }
    return false;
}
}   // namespace f4m_1407671b0

// @f4 0x140767200
namespace f4m_140767200 {
struct RefObject
{
    virtual void unknown000(uint32_t decrement) = 0;
    long refCount;
};

struct Slot
{
    RefObject* pointer;
};

struct Holder
{
    uint8_t unknown000[0x28];
    RefObject* pointer;
};

bool FUN_140767200(Holder* object, Slot* slot)
{
    RefObject* next = object->pointer;
    if (next != NULL)
    {
        RefObject* previous = slot->pointer;
        if (next != previous)
        {
            _InterlockedIncrement(&next->refCount);
            slot->pointer = next;
            if (previous != NULL)
            {
                if (_InterlockedDecrement(&previous->refCount) == 0)
                    previous->unknown000(1);
            }
        }
        return true;
    }
    return false;
}
}   // namespace f4m_140767200

// @f4 0x140767250
namespace f4m_140767250 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x18];
    Object3* m18;
    uint8_t pad20[0x10];
    void* m30;
    uint8_t pad38[0x8];
    unsigned int m40;
};

struct Object2
{
    virtual void vf0();
    virtual void vf2();
    virtual void vf1();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6(int, int, const char*, int);
};

struct Object3
{
    int m0;
};

extern char DAT_142cff168[];

void FUN_140766570(void*, int, Object2*);

void FUN_140767250(Object* apArg1, int apArg2, Object2* apText)
{
    apText->vf6(apArg2, 1, DAT_142cff168, apArg1->m18->m0);
    unsigned int i = 0;
    if (i < apArg1->m40)
    {
        do
        {
            FUN_140766570((uint8_t*)apArg1->m30 + (((unsigned __int64)i * 3) * 8), apArg2, apText);
            i++;
        } while (i < apArg1->m40);
    }
}
}   // namespace f4m_140767250

// @f4 0x1407672f0
namespace f4m_1407672f0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void FUN_140006a20(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1407672f0(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006a20(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1407672f0

// @f4 0x140767370
namespace f4m_140767370 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void FUN_140006840(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140767370(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006840(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140767370

// @f4 0x140767460
namespace f4m_140767460 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140767460(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140767460

// @f4 0x1407674b0
namespace f4m_1407674b0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1407674b0(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1407674b0

// @f4 0x140767530
namespace f4m_140767530 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140767530(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140767530

// @f4 0x140767550
namespace f4m_140767550 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_140767550(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_140767550

// @f4 0x1407675c0
namespace f4m_1407675c0 {
class BSNavmeshObstacleData;
class BSNavmesh;
template<class T> class NiPointer { T* ptr; };
struct BSTSmartPointerIntrusiveRefCount;
template<class T, class Policy> class BSTSmartPointer { T* pPtr; };
enum OBSTACLE_TASK_TYPE : int;
enum OBSTACLE_TASK_RESULT : int;
class ObstacleTaskNavMeshOperation {
    NiPointer<BSNavmeshObstacleData> spObstacle;
    OBSTACLE_TASK_TYPE eType;
    OBSTACLE_TASK_RESULT eResult;
    BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> spNavMesh;
};

template <class T, class A>
class BSTArray : public A, public BSTArrayBase {
public:
    T* QBuffer() { return static_cast<T*>(this->data); }
    T& operator[](unsigned index) { return QBuffer()[index]; }
};

extern void FUN_141b11260(void* apBuffer1, void* apBuffer2, void* apBufferTemp, unsigned int aiElemSize);

template <class T, class F, class A>
unsigned ArrayPartitionRecursive(BSTArray<T, A>&, F&, unsigned, unsigned);

typedef int OperationOrder(const ObstacleTaskNavMeshOperation&, const ObstacleTaskNavMeshOperation&);

template <>
// src: PC_PDB_2019 0x1407675c0
unsigned ArrayPartitionRecursive(BSTArray<ObstacleTaskNavMeshOperation, BSTArrayHeapAllocator>& arArray,
                                 OperationOrder& arFunctor, unsigned aiLowIndex, unsigned aiHighIndex)
{
    unsigned left = aiLowIndex;
    const ObstacleTaskNavMeshOperation& pivot = arArray[aiLowIndex];
    unsigned char temporary[sizeof(ObstacleTaskNavMeshOperation)];
    unsigned last = aiHighIndex;
    while (left < last) {
        while (left < last && arFunctor(arArray[last], pivot) > 0)
            --last;
        while (left < last && arFunctor(arArray[left], pivot) <= 0)
            ++left;
        if (left < last)
            FUN_141b11260(&arArray[left], &arArray[last], temporary, sizeof(temporary));
    }
    FUN_141b11260(&arArray[aiLowIndex], &arArray[last], temporary, sizeof(temporary));
    return last;
}
}   // namespace f4m_1407675c0

// @f4 0x1407676b0
namespace f4m_1407676b0 {
struct SortContext;

// Array sorted in place by a quicksort (BSTArray layout).
struct SortableArray : BSTArrayHeapAllocator, BSTArrayBase
{
    void FUN_1407676b0(SortContext* context, uint32_t low, uint32_t high);
};

uint32_t FUN_1407675c0(SortableArray* array, SortContext* context, uint32_t low, uint32_t high);

// Quicksorts the elements in [low, high]: partitions, then sorts each side.
void SortableArray::FUN_1407676b0(SortContext* context, uint32_t low, uint32_t high)
{
    if (low < high)
    {
        uint32_t pivot = FUN_1407675c0(this, context, low, high);
        if (pivot != 0)
            FUN_1407676b0(context, low, pivot - 1);
        if (pivot < size - 1)
            FUN_1407676b0(context, pivot + 1, high);
    }
}
}   // namespace f4m_1407676b0

// @f4 0x140767740
namespace f4m_140767740 {
// Counted-range helper pair: find an entry in [0, count - 1], then visit the spans on either side.
struct CountedList {
    void* field_00;
    void* field_08;
    uint32_t count;
};

uint32_t FUN_1407675c0(CountedList* list, void* key, uint32_t first, uint32_t last);
void FUN_1407676b0(CountedList* list, void* key, uint32_t first, uint32_t last);

void FUN_140767740(CountedList* list, void* key) {
    uint32_t count = list->count;
    if (count > 1) {
        uint32_t last = count - 1;
        if (last != 0) {
            uint32_t found = FUN_1407675c0(list, key, 0, last);
            if (found != 0) {
                FUN_1407676b0(list, key, 0, found - 1);
            }
            if (found < list->count - 1) {
                FUN_1407676b0(list, key, found + 1, last);
            }
        }
    }
}
}   // namespace f4m_140767740

// @f4 0x1407677d0
namespace f4m_1407677d0 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_1407677d0(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_1407677d0

// @f4 0x140767850
namespace f4m_140767850 {
// src: PC_PDB_2019 0x140767850

class NiRefObject {
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	uint32_t m_uiRefCount;
};

class BSNavmeshObstacleData : public NiRefObject {
};

class BSNavmesh {
public:
	virtual ~BSNavmesh();

	uint32_t uiRefCount;
};

// Pointer member volatile so assign keeps DecRef of a prior null (L0345-style counted assign).
template <class T>
class NiPointer {
public:
	T* volatile m_pObject;
};

template <class T>
class BSTSmartPointer {
public:
	T* volatile pPtr;
};

enum OBSTACLE_TASK_TYPE {};
enum OBSTACLE_TASK_RESULT {};

// Layout from pack PDB / matched Clear 0x140767c00.  src: PC_PDB_2019 0x140767850
class ObstacleTaskNavMeshOperation {
public:
	ObstacleTaskNavMeshOperation(
		const NiPointer<BSNavmeshObstacleData>& apObstacle,
		OBSTACLE_TASK_TYPE aeType,
		BSTSmartPointer<BSNavmesh>& aspNavMesh);

	NiPointer<BSNavmeshObstacleData> spObstacle;  // 00
	OBSTACLE_TASK_TYPE eType;                     // 08
	OBSTACLE_TASK_RESULT eResult;                 // 0C
	BSTSmartPointer<BSNavmesh> spNavMesh;         // 10
};

ObstacleTaskNavMeshOperation::ObstacleTaskNavMeshOperation(
	const NiPointer<BSNavmeshObstacleData>& apObstacle,
	OBSTACLE_TASK_TYPE aeType,
	BSTSmartPointer<BSNavmesh>& aspNavMesh)
{
	spObstacle.m_pObject = nullptr;
	spNavMesh.pPtr = nullptr;

	{
		BSNavmeshObstacleData* pOld = spObstacle.m_pObject;
		BSNavmeshObstacleData* pNew = apObstacle.m_pObject;
		if (pOld != pNew) {
			if (pNew) {
				_InterlockedIncrement(reinterpret_cast<long*>(&pNew->m_uiRefCount));
			}
			spObstacle.m_pObject = pNew;
			if (pOld) {
				uint32_t uiNew = _InterlockedDecrement(reinterpret_cast<long*>(&pOld->m_uiRefCount));
				if (uiNew == 0) {
					pOld->DeleteThis();
				}
			}
		}
	}

	eType = aeType;

	{
		BSNavmesh* pNew = aspNavMesh.pPtr;
		BSNavmesh* pOld = spNavMesh.pPtr;
		if (pNew != pOld) {
			if (pNew) {
				_InterlockedIncrement(reinterpret_cast<long*>(&pNew->uiRefCount));
			}
			spNavMesh.pPtr = pNew;
			if (pOld) {
				uint32_t uiNewRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&pOld->uiRefCount));
				if (uiNewRefCount == 0) {
					delete pOld;
				}
			}
		}
	}
}
}   // namespace f4m_140767850

// @f4 0x1407678f0
namespace f4m_1407678f0 {
// NiRefObject: vtable at 0, count at +8.  src: PC_PDB_2019 (usage in 0x140767c00)
class NiRefObject {
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	uint32_t m_uiRefCount;
};

// Navmesh: vtable at 0, intrusive count at +8.  src: PC_PDB_2019 0x1424aca20
class BSNavmesh {
public:
	virtual ~BSNavmesh();

	uint32_t uiRefCount;
};

class BSNavmeshObstacleData : public NiRefObject {
};

// Element layout from the PDB (via ctor 0x140767850) / matched Clear 0x140767c00.
// src: PC_PDB_2019 0x140767850
struct ObstacleTaskNavMeshOperation {
	BSNavmeshObstacleData* spObstacle; // 00
	uint32_t eType;                    // 08
	uint32_t eResult;                  // 0C
	BSNavmesh* spNavMesh;              // 10
};

// Base destructors are not in the shared header yet; call by pack placeholder.
void FUN_141b10fc0(BSTArrayBase* apSelf);
void FUN_141b11250(BSTArrayHeapAllocator* apSelf);

// src: PC_PDB_2019 0x1407678f0
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
	~BSTArray();
};

// Destroys every element, frees the heap block, clears the count, then runs the two base destructors.
// Release order matches the verified Clear at 0x140767c00.
// src: PC_PDB_2019 0x1407678f0
template <>
BSTArray<ObstacleTaskNavMeshOperation, BSTArrayHeapAllocator>::~BSTArray()
{
	if (data) {
		uint32_t n32 = size;
		if (n32) {
			ObstacleTaskNavMeshOperation* item = static_cast<ObstacleTaskNavMeshOperation*>(data);
			size_t count = n32;
			do {
				BSNavmesh* pNav = item->spNavMesh;
				if (pNav) {
					uint32_t uiNewRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&pNav->uiRefCount));
					if (uiNewRefCount == 0) {
						delete pNav;
					}
				}
				BSNavmeshObstacleData* pObs = item->spObstacle;
				if (pObs) {
					uint32_t uiNewRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&pObs->m_uiRefCount));
					if (uiNewRefCount == 0) {
						pObs->DeleteThis();
					}
				}
				++item;
				--count;
			} while (count);
		}
		Deallocate();
		size = 0;
	}
	FUN_141b10fc0(this);
	FUN_141b11250(this);
}
}   // namespace f4m_1407678f0

// @f4 0x140767980
namespace f4m_140767980 {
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

// The part of an object that this teardown touches: a reference-counted pointer at +0 (deleted through its
// second virtual) and one at +0x10 (deleted through its first virtual, the deleting destructor).
struct RefPointerPair_140767980
{
	NiPointer<NiRefObject>      m_first;   // 0
	uint64_t unk8;  // 8
	NiPointer<DeletedRefObject> m_second;  // 10

	void FUN_140767980();
};

// The teardown written out: the pointers are released last to first (members in reverse order).
void RefPointerPair_140767980::FUN_140767980()
{
	m_second.Release();
	m_first.Release();
}
}   // namespace f4m_140767980

// @f4 0x1407679d0
namespace f4m_1407679d0 {
// A reference-counted object; slot 0 is its deleting destructor.
struct RefCounted1407679d0 {
    virtual void DeleteThis(uint32_t flags);
    long refCount;  // 08
};

// NiPointer / BSTSmartPointer.
struct SmartPointer1407679d0 {
    RefCounted1407679d0* object;

    SmartPointer1407679d0* FUN_1407679d0(const SmartPointer1407679d0& other);
};

// operator=: take a reference to the other pointer's object and release the old one.
SmartPointer1407679d0* SmartPointer1407679d0::FUN_1407679d0(const SmartPointer1407679d0& other)
{
    RefCounted1407679d0* newObject = other.object;
    RefCounted1407679d0* oldObject = object;
    if (newObject != oldObject)
    {
        if (newObject != NULL)
        {
            _InterlockedIncrement(&newObject->refCount);
        }
        object = newObject;
        if (oldObject != NULL && _InterlockedDecrement(&oldObject->refCount) == 0)
        {
            oldObject->DeleteThis(1);
        }
    }
    return this;
}
}   // namespace f4m_1407679d0

// @f4 0x140767a40
namespace f4m_140767a40 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1407666b0(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140767a40(void* apArg1, int apArg2)
{
    FUN_1407666b0(apArg1, apArg2);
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
}   // namespace f4m_140767a40

// @f4 0x140767aa0
namespace f4m_140767aa0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    Object3* m0; // +0x0
    uint8_t pad8[0x8];
    Object2* m10; // +0x10
};

struct Object2
{
    virtual void vf0(int);
    int m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};


extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140767aa0(Object* apArg1, int apArg2)
{
    if (apArg1->m10 != 0)
    {
        Object2* value = apArg1->m10;
        long count0 = _InterlockedDecrement((long*)&apArg1->m10->m8);
        if (count0 == 0)
        {
            value->vf0(1);
        }
    }
    if (apArg1->m0 != 0)
    {
        Object3* value2 = apArg1->m0;
        if (_InterlockedDecrement((long*)&apArg1->m0->m8) == 0)
        {
            value2->vf1();
        }
    }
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
}   // namespace f4m_140767aa0

// @f4 0x140767b30
namespace f4m_140767b30 {
struct RefCounted {
    uint64_t vtable;
    uint32_t refCount;
};

struct Entry {
    RefCounted* first;
    uint32_t a;
    uint32_t b;
    RefCounted* second;
};

class EntryArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    uint32_t Add(const Entry* src);
};

uint32_t EntryArray::Add(const Entry* src)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    uint32_t index = AddUninitialized(functor, capacity, 0x18);
    Entry* dest = (Entry*)((uint8_t*)data + (uint64_t)index * 0x18);
    if (dest) {
        dest->first = src->first;
        RefCounted* p = src->first;
        if (p) {
            _InterlockedIncrement((long*)&p->refCount);
        }
        dest->first = p;
        dest->a = src->a;
        dest->b = src->b;
        dest->second = src->second;
        RefCounted* q = src->second;
        if (q) {
            _InterlockedIncrement((long*)&q->refCount);
        }
    }
    return index;
}
}   // namespace f4m_140767b30

// @f4 0x140767bc0
namespace f4m_140767bc0 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    uint32_t FUN_140767bc0();
};

// Makes room for one more item; returns its index.
uint32_t Array::FUN_140767bc0()
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    return AddUninitialized(functor, oldCapacity, 24);
}
}   // namespace f4m_140767bc0

// @f4 0x140767c00
namespace f4m_140767c00 {
// NiRefObject: vtable at 0, count at +8.  src: PC_PDB_2019 (usage in 0x140767c00)
class NiRefObject {
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	uint32_t m_uiRefCount;
};

// Navmesh: vtable at 0, intrusive count at +8.  src: PC_PDB_2019 0x1424aca20
class BSNavmesh {
public:
	virtual ~BSNavmesh();

	uint32_t uiRefCount;
};

class BSNavmeshObstacleData : public NiRefObject {
};

// Element as plain fields so Clear can release them in the game's order.
// src: PC_PDB_2019 0x140767850
struct ObstacleTaskNavMeshOperation {
	BSNavmeshObstacleData* spObstacle; // 00
	uint32_t eType;                    // 08
	uint32_t eResult;                  // 0C
	BSNavmesh* spNavMesh;              // 10
};

// src: PC_PDB_2019 0x140767c00
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
	void Clear(bool abFreeMemory);
};

// src: PC_PDB_2019 0x140767c00
template <>
void BSTArray<ObstacleTaskNavMeshOperation, BSTArrayHeapAllocator>::Clear(bool abFreeMemory)
{
	if (data) {
		uint32_t n32 = size;
		if (n32) {
			ObstacleTaskNavMeshOperation* item = static_cast<ObstacleTaskNavMeshOperation*>(data);
			size_t count = n32;
			do {
				BSNavmesh* pNav = item->spNavMesh;
				if (pNav) {
					uint32_t uiNewRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&pNav->uiRefCount));
					if (uiNewRefCount == 0) {
						delete pNav;
					}
				}
				BSNavmeshObstacleData* pObs = item->spObstacle;
				if (pObs) {
					uint32_t uiNewRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&pObs->m_uiRefCount));
					if (uiNewRefCount == 0) {
						pObs->DeleteThis();
					}
				}
				++item;
				--count;
			} while (count);
		}
		if (abFreeMemory) {
			Deallocate();
		}
		size = 0;
	}
}
}   // namespace f4m_140767c00

// @f4 0x140767c90
namespace f4m_140767c90 {
struct Object_140767c90
{
    virtual void unk00(int flags) = 0;
    virtual void unk08() = 0;

    long refCount;
};

struct RefPairEntry_140767c90
{
    Object_140767c90* second;
    uint64_t unk08;
    Object_140767c90* first;
};

struct RefPairArray_140767c90
{
    RefPairEntry_140767c90* entries;
};

void FUN_140767c90(RefPairArray_140767c90* array, uint32_t startIndex, uint32_t count)
{
    RefPairEntry_140767c90* entry = &array->entries[startIndex];
    for (uint32_t i = 0; i < count; ++i)
    {
        Object_140767c90* first = entry->first;
        if (first != 0 && _InterlockedDecrement(&first->refCount) == 0)
            first->unk00(1);

        Object_140767c90* second = entry->second;
        if (second != 0 && _InterlockedDecrement(&second->refCount) == 0)
            second->unk08();

        ++entry;
    }
}
}   // namespace f4m_140767c90

// @f4 0x140767d10
namespace f4m_140767d10 {
struct ObstacleTaskNavMeshOperation;  // ObstacleTaskNavMeshOperation

// BSTArray<ObstacleTaskNavMeshOperation, BSTArrayHeapAllocator>
struct ObstacleTaskNavMeshOperationArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void ObstacleTaskNavMeshOperationArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 24  /* sizeof(ObstacleTaskNavMeshOperation) */);
}
}   // namespace f4m_140767d10

// @f4 0x140767d40
namespace f4m_140767d40 {
class BSNavmeshObstacleData {
public:
    virtual ~BSNavmeshObstacleData() throw();
    virtual void DeleteThis() throw();
    long refCount;
    unsigned DecRefCount() {
        unsigned newRefCount = _InterlockedDecrement(&refCount);
        if (newRefCount == 0)
            DeleteThis();
        return newRefCount;
    }
};

class BSNavmesh {
public:
    virtual ~BSNavmesh() throw();
    long refCount;
};

class ObstacleTaskNavMeshOperation {
public:
    BSNavmeshObstacleData* spObstacle;
    unsigned eType;
    unsigned eResult;
    BSNavmesh* spNavMesh;

    ~ObstacleTaskNavMeshOperation() throw() {
        BSNavmesh* mesh = spNavMesh;
        if (mesh && _InterlockedDecrement(&mesh->refCount) == 0)
            delete mesh;
        BSNavmeshObstacleData* obstacle = spObstacle;
        if (obstacle)
            obstacle->DecRefCount();
    }
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void Remove(unsigned aiIndex, unsigned aiHowMany);
};

extern void FUN_140767c90(void *self, unsigned int aiStartIndex, unsigned int aiCount);

template<>
// src: PC_PDB_2019 0x140767d40
void BSTArray<ObstacleTaskNavMeshOperation, BSTArrayHeapAllocator>::Remove(unsigned aiIndex, unsigned aiHowMany)
{
    if (aiHowMany == size) {
        ObstacleTaskNavMeshOperation* item = static_cast<ObstacleTaskNavMeshOperation*>(data);
        if (item) {
            const unsigned count = size;
            for (unsigned i = 0; i < count; ++i, ++item)
                item->~ObstacleTaskNavMeshOperation();
            size = 0;
        }
    } else {
        FUN_140767c90(this, aiIndex, aiHowMany);
        MoveItems(data, aiIndex, aiIndex + aiHowMany, size - aiIndex - aiHowMany, sizeof(ObstacleTaskNavMeshOperation));
        size -= aiHowMany;
    }
}
}   // namespace f4m_140767d40

// @f4 0x140767e00
namespace f4m_140767e00 {
struct Entry
{
    uint8_t unknown000[0x18];
};

struct Container
{
    Entry* entries;
};

void FUN_141b11260(const Entry* first, const Entry* second, uint8_t* result, uint32_t size);

void FUN_140767e00(Container* object, uint32_t firstIndex, uint32_t secondIndex)
{
    uint8_t result[0x18];
    FUN_141b11260(&object->entries[firstIndex], &object->entries[secondIndex], result, 0x18);
}
}   // namespace f4m_140767e00

// @f4 0x140767e40
namespace f4m_140767e40 {
void FUN_141b11260(void* apA, void* apB, void* apBuffer, unsigned int auiSize);

void FUN_140767e40(void* apA, void* apB)
{
	char acBuffer[24];
	FUN_141b11260(apA, apB, acBuffer, 24);
}
}   // namespace f4m_140767e40

// @f4 0x140767ed0
namespace f4m_140767ed0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void FUN_14000eea0(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140767ed0(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_14000eea0(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140767ed0

// @f4 0x140767f20
namespace f4m_140767f20 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140767f20 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140767f20 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140767f20* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void FUN_14000e040(void* list, Entry140767f20* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_140767f20(void* context, Entry140767f20** item)
{
    EntryManager140767f20* manager = DAT_1458cd0a0;
    Entry140767f20* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_14000e040(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140767f20

// @f4 0x140767f70
namespace f4m_140767f70 {
class MemoryManager;
class Pathing;
class BSPathingCellManager;
extern Pathing *DAT_1458cd038;
extern BSPathingCellManager *DAT_145a060e0;
extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern char DAT_143744554;
extern void FUN_141b0f450(char *, unsigned *) throw();
extern void *FUN_141b0efd0(MemoryManager *, unsigned __int64, unsigned, bool) throw();
extern void FUN_141b10fd0(BSTArrayHeapAllocator *) throw();
extern void FUN_141b10d00(BSTArrayBase *) throw();
extern bool FUN_141b10d50(BSTArrayBase *self, const BSTArrayBase::IAllocatorFunctor &arFunctor, unsigned auiReserveSize, unsigned auiElemSize) throw();
extern void FUN_1424c2210() throw();

template <class T> struct SingletonSlot;
template <> struct SingletonSlot<Pathing> {
  static Pathing *&Get() throw() { return DAT_1458cd038; }
};
template <> struct SingletonSlot<BSPathingCellManager> {
  static BSPathingCellManager *&Get() throw() { return DAT_145a060e0; }
};

template <class T> struct BSTSingletonSDMOpStaticBuffer {};
template <class T, class Storage> struct BSTSDMTraits {
  typedef T Value;
};
template <class Traits>
struct BSTSingletonSDMBase : Traits, BSTSingletonSDMOpStaticBuffer<typename Traits::Value> {};
template <class T, class Buffer>
struct BSTSingletonSDM : BSTSingletonSDMBase<BSTSDMTraits<T, Buffer> > {
  BSTSingletonSDM() throw() { SingletonSlot<T>::Get() = static_cast<T *>(this); }
};
template <class T> struct BSTSingletonExplicit {
  BSTSingletonExplicit() throw() { SingletonSlot<T>::Get() = static_cast<T *>(this); }
};

class BSPathing {
public:
  BSPathing() throw();
  virtual ~BSPathing();
  char pathingData[0x30];
};

class BSPathingCellManager : public BSTSingletonExplicit<BSPathingCellManager> {
public:
  virtual ~BSPathingCellManager() {}
};

class MovementManager {
public:
  MovementManager() throw();
  void *movementData[7];
};

template <class T> struct BSTEventSource;
template <class T> class BSTEventSink {
public:
  virtual ~BSTEventSink() {}
  virtual unsigned ProcessEvent(const T &aEvent, BSTEventSource<T> *apSource) = 0;
};
struct CellAttachDetachEvent;

class PathingCell;
struct PathingCellInfo {
  unsigned __int64 key;
};
template <class T> struct BSTSmartPointer {
  T *pointer;
};

template <class K, class V> class BSTHashMap {
  struct Entry {
    K key;
    V value;
    Entry *next;
  };
  char hashPolicy[12];
  unsigned capacity, freeCount, good;
  const char *sentinel;
  void *allocator;
  Entry *entries;
public:
  static unsigned RoundCapacity(unsigned requested) {
    unsigned size = 1;
    unsigned bits = 31;
    while (size < requested && bits--)
      size *= 2;
    return size;
  }
  static Entry *Allocate(unsigned size) {
    if (DAT_1438cce00 != 2)
      FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    return static_cast<Entry *>(FUN_141b0efd0(reinterpret_cast<MemoryManager *>(DAT_1438cc980), size * sizeof(Entry), 0, false));
  }
  BSTHashMap(const char *end, unsigned size) : capacity(size), freeCount(capacity), good(capacity), sentinel(end) {
    entries = Allocate(capacity);
    ClearEntries();
  }
  void ClearEntries() {
    if (entries) {
      Entry *entry = entries;
      for (unsigned i = capacity; i; --i, ++entry)
        entry->next = 0;
    }
  }
};

template <class A, class B> struct BSTTuple {
  A first;
  B second;
};

template <class T> struct BSTArray {
  BSTArrayHeapAllocator allocator;
  BSTArrayBase array;
  BSTArray(unsigned reserve) throw() {
    FUN_141b10fd0(&allocator);
    FUN_141b10d00(&array);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    FUN_141b10d50(&array, functor, reserve, sizeof(T));
  }
};

struct CellLock : BSSpinLock {
  CellLock() throw() {
    owningThread = 0;
    lockCount = 0;
  }
};

class Pathing : public BSTSingletonSDM<Pathing, BSTSingletonSDMOpStaticBuffer<Pathing> >,
                public BSPathing,
                public BSPathingCellManager,
                public MovementManager,
                public BSTEventSink<CellAttachDetachEvent> {
public:
  Pathing();
  virtual ~Pathing();
  virtual unsigned ProcessEvent(const CellAttachDetachEvent &aEvent, BSTEventSource<CellAttachDetachEvent> *apSource);

  CellLock CellCacheLock;
  BSTHashMap<PathingCellInfo, BSTSmartPointer<PathingCell> > LoadedCells;
  BSTArray<BSTTuple<unsigned __int64, BSTSmartPointer<PathingCell> > > RecentCells;
};

// src: PC_PDB_2019 0x140767f70
Pathing::Pathing()
    : LoadedCells(&DAT_143744554, BSTHashMap<PathingCellInfo, BSTSmartPointer<PathingCell> >::RoundCapacity(32)),
      RecentCells(32) {
  FUN_1424c2210();
}
}   // namespace f4m_140767f70
