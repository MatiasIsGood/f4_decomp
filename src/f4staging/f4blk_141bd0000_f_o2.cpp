// src/f4staging/f4blk_141bd0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>

// @f4 0x141bdf0d0
namespace f4m_141bdf0d0 {
struct Candidate
{
    virtual ~Candidate();
    virtual bool Accepts(const void* criteria);

    long references;
};

struct CandidateSearch
{
    const void* criteria;
    Candidate* selected;

    uint32_t FUN_141bdf0d0(Candidate* const& entry);
};

uint32_t CandidateSearch::FUN_141bdf0d0(Candidate* const& entry)
{
    if (entry->Accepts(criteria))
    {
        Candidate* next = entry;
        Candidate* previous = selected;
        if (next != previous)
        {
            if (next)
            {
                _InterlockedIncrement(&next->references);
            }
            selected = next;
            if (previous && _InterlockedDecrement(&previous->references) == 0)
            {
                delete previous;
            }
        }
        return 0;
    }
    return 1;
}
}   // namespace f4m_141bdf0d0

// @f4 0x141bdf140
namespace f4m_141bdf140 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_141bdf140(void** self, uint32_t flags) {
    void** ref = static_cast<void**>(self[0]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 8)) == 0) {
        typedef void (*ReleaseFn)(void*, uint32_t);
        reinterpret_cast<ReleaseFn*>(ref[0])[0](ref, 1);
    }
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_141bdf140

// @f4 0x141bdf1b0
namespace f4m_141bdf1b0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AVIFindIntersections@NiCollisionTraversals@@)
namespace NiCollisionTraversals {
    class IFindIntersections : public BSIntrusiveRefCounted {
    public:
        virtual ~IFindIntersections() {}
    };
}

// src: RTTI (slot 0 of NiCollisionTraversals::IFindIntersections's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(NiCollisionTraversals::IFindIntersections* object, unsigned int flags)
{
    object->NiCollisionTraversals::IFindIntersections::~IFindIntersections();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141bdf1b0

// @f4 0x141bdf210
namespace f4m_141bdf210 {
struct Counted {
    uint64_t field_00;
    uint32_t refCount;
};

struct CountedArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

uint32_t FUN_141bdf210(CountedArray* array, Counted** value) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        Counted** slot = &static_cast<Counted**>(array->allocator.data)[index];
        if (slot) {
            *slot = *value;
            if (*value) {
                _InterlockedIncrement(reinterpret_cast<long*>(&(*value)->refCount));
            }
        }
    }
    return index;
}
}   // namespace f4m_141bdf210

// @f4 0x141bdf280
namespace f4m_141bdf280 {
struct Object
{
    uint8_t unknown000[0x10];
    uint16_t unknown010;
    uint16_t unknown012;
    uint8_t unknown014[0x2];
    uint16_t unknown016;
};

void FUN_141bdf860(Object* object, uint32_t count, uint16_t capacity);
void FUN_141bdc1c0(Object* object, uint32_t count, void* source);

uint32_t FUN_141bdf280(Object* object, void* source)
{
    uint32_t count = object->unknown012;
    uint16_t capacity = object->unknown010;
    if (count >= capacity)
        FUN_141bdf860(object, count + object->unknown016, capacity);
    FUN_141bdc1c0(object, count, source);
    return count;
}
}   // namespace f4m_141bdf280

// @f4 0x141bdf2e0
namespace f4m_141bdf2e0 {
struct PointerArray_141bdf2e0
{
    void** data;       
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t size;     
};

uint32_t FUN_141bdf210(PointerArray_141bdf2e0* array, void* const& entry);

uint32_t FUN_141bdf2e0(PointerArray_141bdf2e0* array, void* const& entry)
{
    uint32_t found = UINT32_MAX;
    for (uint32_t index = 0; index < array->size && found == UINT32_MAX; ++index)
    {
        if (array->data[index] == entry)
            found = index;
    }

    if (found != UINT32_MAX)
        return found;

    return FUN_141bdf210(array, entry);
}
}   // namespace f4m_141bdf2e0

// @f4 0x141bdf340
namespace f4m_141bdf340 {
struct Object3
{
    uint8_t pad0[0x8];
    int m8;
};

struct Object4
{
    virtual void vf0();
    virtual void* vf1(Object3*);
    int m8;
};

struct Object5
{
    virtual void vf0();
    virtual void* vf1();
    int m8;
};

struct Object2
{
    Object4* m0;
    uint8_t pad8[0x28];
    Object5* m30;

    Object2* FUN_141bdede0(Object3*);
};

struct NiTArray
{
    virtual void vf0();
    Object2** m8;
    unsigned short m10;
    unsigned short m12;
    unsigned short m14;
    unsigned short m16;

    void FUN_141bdf860(unsigned int);
};

struct Object : NiTArray
{
    unsigned int m18;

    Object2* FUN_141bdf340(Object3* apArg2);
};

void* FUN_142971b60(unsigned int);

Object2* Object::FUN_141bdf340(Object3* apArg2)
{
    Object2* result3;
    unsigned int uiIndex;
    unsigned int uiMaxSize;
    Object2* sub;
    Object4* value4;
    Object5* value7;
    if (m18 < (unsigned int)m12)
    {
        sub = m8[(unsigned int)m18];
        if ((void*)sub->m0 != (void*)apArg2)
        {
            value4 = sub->m0;
            if (apArg2 != 0)
            {
                _InterlockedIncrement((long*)&apArg2->m8);
            }
            sub->m0 = (Object4*)apArg2;
            if (value4 != 0)
            {
                long count0 = _InterlockedDecrement((long*)&value4->m8);
                if (count0 == 0)
                {
                    value4->vf1(apArg2);
                }
            }
        }
        if (sub->m30 == 0)
        {
            ++m18;
            return sub;
        }
        value7 = sub->m30;
        sub->m30 = 0;
        if (_InterlockedDecrement((long*)&value7->m8) != 0)
        {
            ++m18;
            return sub;
        }
        value7->vf1();
        result3 = sub;
    }
    else
    {
        result3 = (Object2*)FUN_142971b60(0x50);
        if (result3 != 0)
        {
            result3->FUN_141bdede0(apArg2);
        }
        uiIndex = m12;
        uiMaxSize = m10;
        if (uiIndex >= uiMaxSize)
        {
            FUN_141bdf860(uiIndex + m16);
        }
        if (uiIndex >= m12)
        {
            m12 = (unsigned short)(uiIndex + 1);
            if (result3 != 0)
                m14++;
        }
        else
        {
            if (result3 != 0)
            {
                if (m8[uiIndex] == 0)
                    m14++;
            }
            else
            {
                if (m8[uiIndex] != 0)
                    m14--;
            }
        }
        m8[uiIndex] = result3;
    }
    ++m18;
    return result3;
}
}   // namespace f4m_141bdf340

// @f4 0x141bdf460
namespace f4m_141bdf460 {
struct BSTSmartPointerNiCollisionTraversals_IFindIntersectionsBSTSmartPointerIntrusiveRefCount;  // BSTSmartPointer<NiCollisionTraversals::IFindIntersections,BSTSmartPointerIntrusiveRefCount>

// BSTArray<BSTSmartPointer<NiCollisionTraversals::IFindIntersections,BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>
struct BSTSmartPointerNiCollisionTraversals_IFindIntersectionsBSTSmartPointerIntrusiveRefCountArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTSmartPointerNiCollisionTraversals_IFindIntersectionsBSTSmartPointerIntrusiveRefCountArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSTSmartPointer<NiCollisionTraversals::IFindIntersections,BSTSmartPointerIntrusiveRefCount>) */);
}
}   // namespace f4m_141bdf460

// @f4 0x141bdf4b0
namespace f4m_141bdf4b0 {
struct RefCountedObject {
    virtual void DeleteThis(uint32_t flags);
    uint32_t refCount;
};

struct RefCountedArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void FUN_141bdf4b0(RefCountedArray* array, bool freeMemory)
{
    if (array->allocator.data) {
        uint32_t count = array->base.size;
        if (count != 0) {
            size_t remaining = count;
            RefCountedObject** entry = static_cast<RefCountedObject**>(array->allocator.data);
            do {
                RefCountedObject* object = *entry;
                if (object && _InterlockedDecrement(reinterpret_cast<long*>(&object->refCount)) == 0) {
                    object->DeleteThis(1);
                }
                ++entry;
            } while (--remaining != 0);
        }
        if (freeMemory) {
            array->allocator.Deallocate();
        }
        array->base.size = 0;
    }
}
}   // namespace f4m_141bdf4b0

// @f4 0x141bdf530
namespace f4m_141bdf530 {
class NiRefObject
{
public:
    virtual ~NiRefObject();

    volatile long refCount;  // 08

    void DecRefCount()
    {
        if (_InterlockedDecrement(&refCount) == 0) {
            delete this;
        }
    }
};

struct RefObjectPtrArray_141bdf530
{
    NiRefObject** data;  // 00
};

void FUN_141bdf530(RefObjectPtrArray_141bdf530* a_array, uint32_t a_start, uint32_t a_count)
{
    NiRefObject** iter = a_array->data + a_start;
    for (uint32_t i = 0; i < a_count; ++i) {
        NiRefObject* object = iter[i];
        if (object) {
            object->DecRefCount();
        }
    }
}
}   // namespace f4m_141bdf530

// @f4 0x141bdf640
namespace f4m_141bdf640 {
struct BSTSmartPointerNiCollisionTraversals_IFindIntersectionsBSTSmartPointerIntrusiveRefCount;  // BSTSmartPointer<NiCollisionTraversals::IFindIntersections,BSTSmartPointerIntrusiveRefCount>

// BSTArray<BSTSmartPointer<NiCollisionTraversals::IFindIntersections,BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>
struct BSTSmartPointerNiCollisionTraversals_IFindIntersectionsBSTSmartPointerIntrusiveRefCountArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTSmartPointerNiCollisionTraversals_IFindIntersectionsBSTSmartPointerIntrusiveRefCountArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 8  /* sizeof(BSTSmartPointer<NiCollisionTraversals::IFindIntersections,BSTSmartPointerIntrusiveRefCount>) */);
}
}   // namespace f4m_141bdf640

// @f4 0x141bdf6a0
namespace f4m_141bdf6a0 {
struct _141bdf6a0_Ref {
    void* vtbl;
    volatile long refCount;
    void Delete(int d) {
        typedef void (__fastcall *Fn)(void*, int);
        (*(Fn**)this)[0](this, d);
    }
};

struct _141bdf6a0_Ptr {
    _141bdf6a0_Ref* p;
    ~_141bdf6a0_Ptr() {
        _141bdf6a0_Ref* r = p;
        if (r && _InterlockedDecrement(&r->refCount) == 0) {
            r->Delete(1);
        }
    }
};

struct _141bdf6a0_Arr {
    _141bdf6a0_Ptr* data;
    uint32_t pad08;
    uint32_t cap;
    uint32_t size;

    // src: reasoned name
    void __fastcall RemoveRange(uint32_t idx, uint32_t count);
};

void __fastcall _141bdf6a0_Arr::RemoveRange(uint32_t idx, uint32_t count) {
    uint32_t tail = size - idx - count;
    uint32_t moveCnt = count;
    if (tail < count) {
        moveCnt = tail;
    }
    _141bdf6a0_Ptr* p = &data[idx];
    if (count) {
        uint64_t i = count;
        do {
            p->~_141bdf6a0_Ptr();
            ++p;
            --i;
        } while (i);
    }
    ((BSTArrayBase*)&size)->MoveItems(data, idx, size - moveCnt, moveCnt, 8);
    size -= count;
}
}   // namespace f4m_141bdf6a0

// @f4 0x141bdf760
namespace f4m_141bdf760 {
struct PointerList_141bdf760 {
    void** data;      
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t size;    
};

void FUN_141bdf6a0(PointerList_141bdf760* list, uint32_t index, int count);

void FUN_141bdf760(PointerList_141bdf760* list, void** value)
{
    uint32_t count = list->size;
    uint32_t index = ~0u;
    for (uint32_t i = 0; i < count && index == ~0u; ++i) {
        if (list->data[i] == *value)
            index = i;
    }

    if (index != ~0u)
        FUN_141bdf6a0(list, index, 1);
}
}   // namespace f4m_141bdf760

// @f4 0x141bdf7c0
namespace f4m_141bdf7c0 {
struct Object
{
    uint8_t unknown000[0x10];
    uint16_t count;
    uint8_t unknown012[0x4];
    uint16_t offset;
};

void FUN_141bdf860(Object* object, uint32_t index);
void FUN_141bdc1c0(Object* object, uint32_t index, void* context);

uint32_t FUN_141bdf7c0(Object* object, uint32_t index, void* context)
{
    if (index >= object->count)
    {
        FUN_141bdf860(object, object->offset + index);
    }
    FUN_141bdc1c0(object, index, context);
    return index;
}
}   // namespace f4m_141bdf7c0

// @f4 0x141bdf860
namespace f4m_141bdf860 {
void* FUN_142971b60(unsigned int bytes);void FUN_142971bc0(void* pointer);
struct Array{virtual void slot0();char** m_pBase;unsigned short m_usMaxSize,m_usSize,m_usESize,m_usGrowBy;static char** Alloc(unsigned int count){return static_cast<char**>(FUN_142971b60(count*sizeof(char*)));} static void Free(char** pointer){FUN_142971bc0(pointer);} void FUN_141bdf860(unsigned short uiMaxSize);};
    void Array::FUN_141bdf860(unsigned short uiMaxSize)

    {

        if (uiMaxSize == m_usMaxSize)

            return;

        unsigned short i;

        if (uiMaxSize < m_usSize)

        {

            for (i = uiMaxSize; i < m_usSize; i++)

            {

                if (m_pBase[i] != 0)

                {

                    m_pBase[i] = 0;

                    m_usESize--;

                }

            }

            m_usSize = (unsigned short)uiMaxSize;

        }

        char** pSaveBase = m_pBase;

        m_usMaxSize = (unsigned short)uiMaxSize;

        if (uiMaxSize > 0)

        {

            m_pBase = Alloc(m_usMaxSize);

            for (i = 0; i < m_usSize; i++)

                m_pBase[i] = pSaveBase[i];

            for (i = m_usSize; i < m_usMaxSize; i++)

                m_pBase[i] = 0;

        }

        else

        {

            m_pBase = 0;

        }

        Free(pSaveBase);

    }
}   // namespace f4m_141bdf860

// @f4 0x141bdf970
namespace f4m_141bdf970 {
class IFindIntersections;
class NiNode;

template <class T, class Policy>
struct BSTSmartPointer
{
	T* pPtr;
};

struct BSTSmartPointerIntrusiveRefCount
{
};

struct FindApplicableTest
{
	NiNode* pNode;
	BSTSmartPointer<IFindIntersections, BSTSmartPointerIntrusiveRefCount> applicableTest;
};

class IFindIntersections
{
public:
	volatile long refCount; // BSIntrusiveRefCounted
	virtual void dtr_IFindIntersections(unsigned int flags) = 0; // vtable slot 0

	void Release()
	{
		if (_InterlockedDecrement(&refCount) == 0)
			dtr_IFindIntersections(1);
	}
};

class InstalledIntersectionTests
{
public:
	void* pTestsA;
};

extern "C" void FUN_141bdeae0(void* pArray, FindApplicableTest* pFunctor);

// src: PC_PDB_2019 0x141bdf970
bool FUN_141bdf970(InstalledIntersectionTests* pTests, NiNode* pkNode,
	BSTSmartPointer<IFindIntersections, BSTSmartPointerIntrusiveRefCount>& arTestWhichWillApply)
{
	FindApplicableTest test;
	test.pNode = pkNode;
	test.applicableTest.pPtr = nullptr;
	FUN_141bdeae0(pTests, &test);

	if (test.applicableTest.pPtr != nullptr)
	{
		IFindIntersections* pPrevious = arTestWhichWillApply.pPtr;
		if (test.applicableTest.pPtr != pPrevious)
		{
			_InterlockedIncrement(&test.applicableTest.pPtr->refCount);
			arTestWhichWillApply.pPtr = test.applicableTest.pPtr;
			if (pPrevious != nullptr)
				pPrevious->Release();
		}
	}
	bool bApplies = (test.applicableTest.pPtr != nullptr);
	if (test.applicableTest.pPtr != nullptr && _InterlockedDecrement(&test.applicableTest.pPtr->refCount) == 0)
		test.applicableTest.pPtr->dtr_IFindIntersections(1);
	return bApplies;
}
}   // namespace f4m_141bdf970

// @f4 0x141bdfa50
namespace f4m_141bdfa50 {
extern int DAT_145c0a724;

void FUN_141bdfa90();
void FUN_141bdfe00();
void FUN_141b3fbf0(void (*init)(), void (*shutdown)());

// src: reasoned; registers the init and shutdown functions on the first use (a reference-counted static setup). Name unknown.
void* FUN_141bdfa50(void* object)
{
    if (DAT_145c0a724++ == 0) {
        FUN_141b3fbf0(FUN_141bdfa90, FUN_141bdfe00);
    }
    return object;
}
}   // namespace f4m_141bdfa50

// @f4 0x141bdfa90
namespace f4m_141bdfa90 {
// These routines are registered by address. Their call signatures belong to the dispatch sites.
typedef void (*CollisionRoutine)();
enum VolumeKind { Sphere, Box, Capsule, Lozenge, Union, HalfSpace, VolumeCount };

typedef CollisionRoutine VolumeRow[VolumeCount];

typedef VolumeRow VolumePairs[VolumeCount];
void* FUN_141b3d6c0(size_t bytes);
void FUN_141bba390(const char* name, CollisionRoutine factory);
extern bool DAT_145c0a720;
extern VolumeRow* DAT_145c0a758;
extern VolumeRow* DAT_145c0a760;
extern VolumeRow* DAT_145c0a768;
extern VolumeRow* DAT_145c0a770;
extern CollisionRoutine DAT_145c0a778;
extern CollisionRoutine DAT_145c0a780;
extern CollisionRoutine DAT_145c0a788;
extern CollisionRoutine DAT_145c0a798;
extern CollisionRoutine DAT_145c0a7a0;
extern CollisionRoutine DAT_145c0a7b8;
extern CollisionRoutine DAT_145c0a7a8;
extern CollisionRoutine DAT_145c0a790;
extern CollisionRoutine DAT_145c0a7b0;
void FUN_141be0280();
void FUN_141be24a0();
void FUN_141be2b10();
void FUN_141be2d00();
void FUN_141be40f0();
void FUN_141be4250();
void FUN_141beca40();
void FUN_141becf90();
void FUN_141bed080();
void FUN_141bed1b0();
void FUN_141bee4c0();
void FUN_141bee870();
void FUN_141bee970();
void FUN_141beeb00();
void FUN_141beec50();
void FUN_141beed60();
void FUN_141bf0770();
void FUN_141bf0930();
void FUN_141bf0cc0();
void FUN_141bf0e20();
void FUN_141bf0fb0();
void FUN_141bf1e90();
void FUN_141bf26d0();
void FUN_141bf2770();
void FUN_141bf2840();
void FUN_141bf32b0();
void FUN_141bf32f0();
void FUN_141bf3380();

// src: NiCollisionData stream registration and the six-by-six volume dispatch tables.
void InitializeCollisionTypes()
{
    if (DAT_145c0a720)
        return;
    DAT_145c0a720 = true;
    FUN_141bba390("NiCollisionData", FUN_141be0280);

    DAT_145c0a798 = FUN_141be24a0;
    DAT_145c0a7a0 = FUN_141beca40;
    DAT_145c0a7b8 = FUN_141bee4c0;
    DAT_145c0a7a8 = FUN_141bf0930;
    DAT_145c0a790 = FUN_141bf0770;
    DAT_145c0a7b0 = FUN_141bf1e90;

    VolumeRow* tests = static_cast<VolumeRow*>(FUN_141b3d6c0(sizeof(VolumePairs)));
    tests[Sphere][Sphere] = FUN_141bf0cc0;
    tests[Sphere][Box] = 0;
    tests[Sphere][Capsule] = 0;
    tests[Sphere][Lozenge] = 0;
    tests[Sphere][Union] = 0;
    tests[Sphere][HalfSpace] = 0;

    tests[Box][Sphere] = FUN_141be2b10;
    tests[Box][Box] = FUN_141be2d00;
    tests[Box][Capsule] = FUN_141be40f0;
    tests[Box][Lozenge] = 0;
    tests[Box][Union] = 0;
    tests[Box][HalfSpace] = 0;

    tests[Capsule][Sphere] = FUN_141becf90;
    tests[Capsule][Box] = 0;
    tests[Capsule][Capsule] = FUN_141bed080;
    tests[Capsule][Lozenge] = 0;
    tests[Capsule][Union] = 0;
    tests[Capsule][HalfSpace] = 0;

    tests[Lozenge][Sphere] = 0;
    tests[Lozenge][Box] = 0;
    tests[Lozenge][Capsule] = 0;
    tests[Lozenge][Lozenge] = 0;
    tests[Lozenge][Union] = 0;
    tests[Lozenge][HalfSpace] = 0;

    tests[Union][Sphere] = FUN_141bf26d0;
    tests[Union][Box] = FUN_141bf26d0;
    tests[Union][Capsule] = FUN_141bf26d0;
    tests[Union][Lozenge] = 0;
    tests[Union][Union] = FUN_141bf2770;
    tests[Union][HalfSpace] = FUN_141bf26d0;

    tests[HalfSpace][Sphere] = FUN_141bee870;
    tests[HalfSpace][Box] = FUN_141bee970;
    tests[HalfSpace][Capsule] = FUN_141beeb00;
    tests[HalfSpace][Lozenge] = 0;
    tests[HalfSpace][Union] = 0;
    tests[HalfSpace][HalfSpace] = FUN_141beec50;

    VolumeRow* intersections = static_cast<VolumeRow*>(FUN_141b3d6c0(sizeof(VolumePairs)));
    intersections[Sphere][Sphere] = FUN_141bf0fb0;
    intersections[Sphere][Box] = 0;
    intersections[Sphere][Capsule] = 0;
    intersections[Sphere][Lozenge] = 0;
    intersections[Sphere][Union] = 0;
    intersections[Sphere][HalfSpace] = 0;

    intersections[Box][Sphere] = 0;
    intersections[Box][Box] = 0;
    intersections[Box][Capsule] = 0;
    intersections[Box][Lozenge] = 0;
    intersections[Box][Union] = 0;
    intersections[Box][HalfSpace] = 0;

    intersections[Capsule][Sphere] = 0;
    intersections[Capsule][Box] = 0;
    intersections[Capsule][Capsule] = 0;
    intersections[Capsule][Lozenge] = 0;
    intersections[Capsule][Union] = 0;
    intersections[Capsule][HalfSpace] = 0;

    intersections[Lozenge][Sphere] = 0;
    intersections[Lozenge][Box] = 0;
    intersections[Lozenge][Capsule] = 0;
    intersections[Lozenge][Lozenge] = 0;
    intersections[Lozenge][Union] = 0;
    intersections[Lozenge][HalfSpace] = 0;

    intersections[Union][Sphere] = 0;
    intersections[Union][Box] = 0;
    intersections[Union][Capsule] = 0;
    intersections[Union][Lozenge] = 0;
    intersections[Union][Union] = 0;
    intersections[Union][HalfSpace] = 0;

    intersections[HalfSpace][Sphere] = 0;
    intersections[HalfSpace][Box] = 0;
    intersections[HalfSpace][Capsule] = 0;
    intersections[HalfSpace][Lozenge] = 0;
    intersections[HalfSpace][Union] = 0;
    intersections[HalfSpace][HalfSpace] = 0;

    VolumeRow* triangleTests = static_cast<VolumeRow*>(FUN_141b3d6c0(sizeof(VolumeRow)));
    (*triangleTests)[Sphere] = FUN_141bf0e20;
    (*triangleTests)[Box] = FUN_141be4250;
    (*triangleTests)[Capsule] = FUN_141bed1b0;
    (*triangleTests)[Lozenge] = 0;
    (*triangleTests)[Union] = FUN_141bf2840;
    (*triangleTests)[HalfSpace] = FUN_141beed60;
    VolumeRow* triangleIntersections = static_cast<VolumeRow*>(FUN_141b3d6c0(sizeof(VolumeRow)));
    (*triangleIntersections)[Sphere] = 0;
    (*triangleIntersections)[Box] = 0;
    (*triangleIntersections)[Capsule] = 0;
    (*triangleIntersections)[Lozenge] = 0;
    (*triangleIntersections)[Union] = 0;
    (*triangleIntersections)[HalfSpace] = 0;

    DAT_145c0a758 = tests;
    DAT_145c0a760 = intersections;
    DAT_145c0a768 = triangleTests;
    DAT_145c0a770 = triangleIntersections;
    DAT_145c0a778 = FUN_141bf32b0;
    DAT_145c0a780 = FUN_141bf32f0;
    DAT_145c0a788 = FUN_141bf3380;
}
}   // namespace f4m_141bdfa90

// @f4 0x141bdfe00
namespace f4m_141bdfe00 {
extern unsigned char DAT_145c0a720;
extern void* DAT_145c0a758;
extern void* DAT_145c0a760;
extern void* DAT_145c0a768;
extern void* DAT_145c0a770;
extern void* DAT_145c0a778;
extern void* DAT_145c0a780;
extern void* DAT_145c0a788;
extern void* DAT_145c0a790;
extern void* DAT_145c0a798;
extern void* DAT_145c0a7a0;
extern void* DAT_145c0a7a8;
extern void* DAT_145c0a7b0;
extern void* DAT_145c0a7b8;
void FUN_141b3d920(void*);
void FUN_141bba3c0(const char*);

void FUN_141bdfe00()
{
    if (DAT_145c0a720 != 0)
    {
        DAT_145c0a720 = 0;
        FUN_141bba3c0("NiCollisionData");
        DAT_145c0a798 = 0;
        DAT_145c0a7a0 = 0;
        DAT_145c0a7b8 = 0;
        DAT_145c0a7a8 = 0;
        DAT_145c0a790 = 0;
        DAT_145c0a7b0 = 0;
        FUN_141b3d920(DAT_145c0a758);
        FUN_141b3d920(DAT_145c0a760);
        FUN_141b3d920(DAT_145c0a768);
        FUN_141b3d920(DAT_145c0a770);
        DAT_145c0a758 = 0;
        DAT_145c0a760 = 0;
        DAT_145c0a768 = 0;
        DAT_145c0a770 = 0;
        DAT_145c0a778 = 0;
        DAT_145c0a780 = 0;
        DAT_145c0a788 = 0;
    }
}
}   // namespace f4m_141bdfe00

// @f4 0x141bdffb0
namespace f4m_141bdffb0 {
uint64_t FUN_142971c20();
class DispatchInterface141bdffb0_2d {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual uint64_t Invoke() = 0;
};
uint64_t FUN_141be0690(uint64_t, uint64_t);

uint64_t FUN_141bdffb0(uint64_t arg1, uint64_t arg2)
{
    FUN_142971c20();
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg1 + 0x30);
    *reinterpret_cast<uint32_t*>(arg2 + 0x30) = value2;
    const uint32_t value4 = *reinterpret_cast<const uint32_t*>(arg1 + 0x34);
    *reinterpret_cast<uint32_t*>(arg2 + 0x34) = value4;
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(arg1 + 0x38);
    if (value6 == 0) {
        return static_cast<uint64_t>(value4);
    }
    const uint64_t callResult2 = reinterpret_cast<DispatchInterface141bdffb0_2d*>(value6)->Invoke();
    const uint64_t callResult3 = FUN_141be0690(arg2, callResult2);
    return callResult3;
}
}   // namespace f4m_141bdffb0
