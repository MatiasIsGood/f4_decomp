// src/f4staging/f4blk_141090000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>
#include "NiPoint3.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BSScrapArray.h"

// @f4 0x14109a070
namespace f4m_14109a070 {
// Base-class constructor of CombatPathingRequest (src: RTTI on ??_7CombatPathingRequest@@6B@).
void FUN_1411ed6e0();

// Policy types of the instantiated request template (src: RTTI on the vftable name
// ??_7?$CombatPathingRequestGeneric@VCombatPathingGoalPolicyFindTargetLocation@@VCombatPathingSearchPolicyStandard@@6B@).
class CombatPathingGoalPolicyFindTargetLocation {};
class CombatPathingSearchPolicyStandard {};

// Storage of CombatPathingRequest; its constructor is FUN_1411ed6e0.
struct CombatPathingRequestBase {
    unsigned char reserved[0x160];

    CombatPathingRequestBase() { FUN_1411ed6e0(); }
};

template <class GoalPolicy, class SearchPolicy>
struct CombatPathingRequestGeneric : CombatPathingRequestBase {
    virtual void policyHook() {}

    void* field168;
    unsigned char reserved170[0x20];
    void* field190;
    void* field198;
    void* field1a0;
    unsigned int field1a8;
    bool field1ac;

    CombatPathingRequestGeneric();
};

// src: RTTI — constructor of CombatPathingRequestGeneric<FindTargetLocation, Standard>.
template <class GoalPolicy, class SearchPolicy>
CombatPathingRequestGeneric<GoalPolicy, SearchPolicy>::CombatPathingRequestGeneric() {
    field168 = nullptr;
    field190 = nullptr;
    field198 = nullptr;
    field1a0 = nullptr;
    field1ac = false;
    unsigned int* limit = &field1a8;
    *limit = 0x10000;
}

template struct CombatPathingRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>;
}   // namespace f4m_14109a070

// @f4 0x14109a0f0
namespace f4m_14109a0f0 {
struct Object
{
	char pad00[0x10];
	unsigned __int64 u10;
};
void FUN_14109a1f0(Object* apThis);

Object* FUN_14109a0f0(Object* apThis)
{
	FUN_14109a1f0(apThis);
	apThis->u10 = 0;
	return apThis;
}
}   // namespace f4m_14109a0f0

// @f4 0x14109a1f0
namespace f4m_14109a1f0 {
// src: PC_PDB_2019 0x14109a1f0 (CombatTargetLocationAngle::CombatTargetLocationAngle, Game/AI/Combat/CombatTargetMap.cpp)

extern const float DAT_145ad85c4;   // DEG_360

// src: PC_PDB_2019 (CombatTargetLocationAngle)
class CombatTargetLocationAngle
{
public:
    CombatTargetLocationAngle(float afAngle, float afWidth);

    static float NormalizeAngle(float afAngle, float afFull)
    {
        float fResult = fmodf(afAngle, afFull);
        if (!(fResult >= 0.0f))
            fResult += afFull;
        return fResult;
    }

    float fAngle;   // 00
    float fWidth;   // 04
    float fStart;   // 08
    float fEnd;     // 0c
};

CombatTargetLocationAngle::CombatTargetLocationAngle(float afAngle, float afWidth)
{
    float fFull = DAT_145ad85c4;
    fAngle = afAngle;
    fWidth = afWidth;
    float fHalfWidth = afWidth * 0.5f;
    fStart = NormalizeAngle(afAngle - fHalfWidth, fFull);
    fEnd = NormalizeAngle(afAngle + fHalfWidth, fFull);
}
}   // namespace f4m_14109a1f0

// @f4 0x14109a2a0
namespace f4m_14109a2a0 {
// Angular range: centre, width and the wrapped start/end angles.
struct AngleRange
{
    float center;
    float width;
    float start;
    float end;

    AngleRange* FUN_14109a1f0(float centerAngle, float widthAngle);
};

struct RangeEntry
{
    uint32_t type;
    AngleRange range;
    NiPoint3 point;

    RangeEntry* FUN_14109a2a0(uint32_t entryType, float centerAngle, float widthAngle, const NiPoint3& position);
};

RangeEntry* RangeEntry::FUN_14109a2a0(uint32_t entryType, float centerAngle, float widthAngle, const NiPoint3& position)
{
    type = entryType;
    range.FUN_14109a1f0(centerAngle, widthAngle);
    point.x = position.x;
    point.y = position.y;
    point.z = position.z;
    return this;
}
}   // namespace f4m_14109a2a0

// @f4 0x14109a2f0
namespace f4m_14109a2f0 {
extern volatile long DAT_145c08e70;   // live NiRefObject count

// src: RTTI (vtable ??_7NiRefObject@@6B@)
class NiRefObject
{
public:
    NiRefObject() : refCount(0) { _InterlockedIncrement(&DAT_145c08e70); }
    virtual ~NiRefObject() throw();

    uint32_t refCount;        // 0x08
};

class BSTArrayHeapAllocator_FUN_141b10fd0 : public BSTArrayHeapAllocator
{
public:
    BSTArrayHeapAllocator_FUN_141b10fd0() throw();
};

struct BSTArrayBase_FUN_141b10d00 : public BSTArrayBase
{
    BSTArrayBase_FUN_141b10d00() throw();
};

template <class T>
class BSTArray_14109a2f0 : public BSTArrayHeapAllocator_FUN_141b10fd0, public BSTArrayBase_FUN_141b10d00
{
public:
    BSTArray_14109a2f0() throw() {}
};

// src: RTTI (vtable ??_7CombatTargetLocationSearch@@6B@)
class CombatTargetLocationSearch : public NiRefObject
{
public:
    CombatTargetLocationSearch();
    virtual ~CombatTargetLocationSearch();

    void* pad10;                            // 0x10
    BSTArray_14109a2f0<void*> arrayA;       // 0x18
    BSTArray_14109a2f0<void*> arrayB;       // 0x30
    void* v48;                              // 0x48
    char pad50[0x70 - 0x50];
    union
    {
        struct { volatile uint32_t a; volatile uint32_t b; } p;
        volatile uint64_t w;
    } u70;                                  // 0x70
};

CombatTargetLocationSearch::CombatTargetLocationSearch()
{
    v48 = 0;
    u70.p.a = 0;
    u70.p.b = 0;
    (void)u70.w;
}
}   // namespace f4m_14109a2f0

// @f4 0x14109a580
namespace f4m_14109a580 {
struct BSTTupleFloatUint;  // BSTTuple<float,uint>
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);

// BSTArray<BSTTuple<float,uint>, BSScrapArrayAllocator>
struct BSTTupleFloatUintArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void FUN_14109a580();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void BSTTupleFloatUintArrayScrap::FUN_14109a580()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
}
}   // namespace f4m_14109a580

// @f4 0x14109a5b0
namespace f4m_14109a5b0 {
struct CombatTargetArc;  // CombatTargetArc
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);

// BSTArray<CombatTargetArc, BSScrapArrayAllocator>
struct CombatTargetArcArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void FUN_14109a5b0();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void CombatTargetArcArrayScrap::FUN_14109a5b0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
}
}   // namespace f4m_14109a5b0

// @f4 0x14109a5e0
namespace f4m_14109a5e0 {
struct CombatTargetLocationAngle;  // CombatTargetLocationAngle
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);

// BSTArray<CombatTargetLocationAngle, BSScrapArrayAllocator>
struct CombatTargetLocationAngleArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void FUN_14109a5e0();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void CombatTargetLocationAngleArrayScrap::FUN_14109a5e0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
}
}   // namespace f4m_14109a5e0

// @f4 0x14109a610
namespace f4m_14109a610 {
void FUN_141b114b0(void* array);
void FUN_141b10fc0(void* base);

// src: REASONED; Releases the small array storage and base.
void FUN_14109a610(void* array) {
    auto bytes = static_cast<unsigned char*>(array);
    if (*reinterpret_cast<void**>(bytes + 8)) {
        FUN_141b114b0(array);
        reinterpret_cast<BSTArrayBase*>(bytes + 0x18)->size = 0;
    }
    FUN_141b10fc0(bytes + 0x18);
}
}   // namespace f4m_14109a610

// @f4 0x14109a640
namespace f4m_14109a640 {
struct CombatTargetLocationData;  // CombatTargetLocationData
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<CombatTargetLocationData, BSTArrayHeapAllocator>
struct CombatTargetLocationDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_14109a640();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void CombatTargetLocationDataArray::FUN_14109a640()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_14109a640

// @f4 0x14109a680
namespace f4m_14109a680 {
void FUN_141b114b0(void* array);
void FUN_141b10fc0(void* base);

// src: REASONED; Releases the small array storage and base.
void FUN_14109a680(void* array) {
    auto bytes = static_cast<unsigned char*>(array);
    if (*reinterpret_cast<void**>(bytes + 8)) {
        FUN_141b114b0(array);
        reinterpret_cast<BSTArrayBase*>(bytes + 0x18)->size = 0;
    }
    FUN_141b10fc0(bytes + 0x18);
}
}   // namespace f4m_14109a680

// @f4 0x14109a6b0
namespace f4m_14109a6b0 {
struct CombatTargetArc;  // CombatTargetArc
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<CombatTargetArc, BSTArrayHeapAllocator>
struct CombatTargetArcArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_14109a6b0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void CombatTargetArcArray::FUN_14109a6b0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_14109a6b0

// @f4 0x14109a6f0
namespace f4m_14109a6f0 {
void FUN_141b114b0(void* array);
void FUN_141b10fc0(void* base);

// src: REASONED; Releases the small array storage and base.
void FUN_14109a6f0(void* array) {
    auto bytes = static_cast<unsigned char*>(array);
    if (*reinterpret_cast<void**>(bytes + 8)) {
        FUN_141b114b0(array);
        reinterpret_cast<BSTArrayBase*>(bytes + 0x18)->size = 0;
    }
    FUN_141b10fc0(bytes + 0x18);
}
}   // namespace f4m_14109a6f0

// @f4 0x14109a7f0
namespace f4m_14109a7f0 {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void FUN_1410a0c60(Entry* entry, void** owner);
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(void* heap, uint32_t* flags);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void FUN_14109a7f0(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                FUN_1410a0c60(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace f4m_14109a7f0

// @f4 0x14109a930
namespace f4m_14109a930 {
struct RefCounted_14109a930 {
    virtual void unk00();
    virtual void destroy();
    long refcount;
};

struct Owner_14109a930 {
    uint8_t pad[0x1F8];
    RefCounted_14109a930* ptr;
};

void FUN_1408638f0(Owner_14109a930* owner);

void FUN_14109a930(Owner_14109a930* owner) {
    RefCounted_14109a930* obj = owner->ptr;
    if (obj && _InterlockedDecrement(&obj->refcount) == 0)
        obj->destroy();
    FUN_1408638f0(owner);
}
}   // namespace f4m_14109a930

// @f4 0x14109a960
namespace f4m_14109a960 {
struct Owner_14109a930;

struct RefCounted_14109a960 {
    virtual void unk00();
    virtual void destroy();
    long refcount;
};

struct Owner_14109a960 {
    uint8_t pad[0x1F8];
    RefCounted_14109a960* ptr;
};
void FUN_1408638f0(Owner_14109a930*);

void FUN_14109a960(Owner_14109a960* owner) {
    RefCounted_14109a960* obj = owner->ptr;
    if (obj && _InterlockedDecrement(&obj->refcount) == 0)
        obj->destroy();
    FUN_1408638f0((Owner_14109a930*)owner);
}
}   // namespace f4m_14109a960

// @f4 0x14109a990
namespace f4m_14109a990 {
struct Owner_14109a930;
struct Owner_14109a960;

struct RefCounted_14109a990 {
    virtual void unk00();
    virtual void destroy();
    long refcount;
};

struct Owner_14109a990 {
    uint8_t pad[0x1F8];
    RefCounted_14109a990* ptr;
};
void FUN_1408638f0(Owner_14109a930*);

void FUN_14109a990(Owner_14109a990* owner) {
    RefCounted_14109a990* obj = owner->ptr;
    if (obj && _InterlockedDecrement(&obj->refcount) == 0)
        obj->destroy();
    FUN_1408638f0((Owner_14109a930*)((Owner_14109a960*)owner));
}
}   // namespace f4m_14109a990

// @f4 0x14109a9c0
namespace f4m_14109a9c0 {
class Base_FUN_1411e36f0
{
public:
    ~Base_FUN_1411e36f0() throw();

    char storage[0x80];
};

class Member_FUN_1424891c0
{
public:
    ~Member_FUN_1424891c0() throw();

    char storage[0x40];
};

class Element_FUN_140863bd0
{
public:
    ~Element_FUN_140863bd0() throw();

    char storage[0x88];
};

class Owner_14109a9c0 : public Base_FUN_1411e36f0
{
public:
    void FUN_14109a9c0();

    Member_FUN_1424891c0 member;        // 0x80
    Element_FUN_140863bd0 elements[2];  // 0xc0
};

void Owner_14109a9c0::FUN_14109a9c0()
{
    Element_FUN_140863bd0* p = elements + 2;
    for (int i = 1; i >= 0; --i)
    {
        --p;
        p->~Element_FUN_140863bd0();
    }
    member.~Member_FUN_1424891c0();
    this->Base_FUN_1411e36f0::~Base_FUN_1411e36f0();
}
}   // namespace f4m_14109a9c0

// @f4 0x14109aa40
namespace f4m_14109aa40 {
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

// The part of a combat path request generic over the FindTargetLocation goal policy that this teardown touches: the
// reference-counted pointer at +0 and the goal's at +0x30.
struct CombatPathRequestFindTargetLocation9aa40
{
	NiPointer<DeletedRefObject> m_request;  // 0
	uint64_t unk8;  // 8
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	uint64_t unk20;  // 20
	uint64_t unk28;  // 28
	NiPointer<NiRefObject>      m_goal;     // 30

	void FUN_14109aa40();
};

// The teardown written out: the goal pointer is released first, then the request's pointer (members in reverse order).
void CombatPathRequestFindTargetLocation9aa40::FUN_14109aa40()
{
	m_goal.Release();
	m_request.Release();
}
}   // namespace f4m_14109aa40

// @f4 0x14109aa90
namespace f4m_14109aa90 {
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

// The class's vtable. src: RTTI (??_7?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindTargetLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationActor@@@@6B@
// at DAT_142d64b88, the vtable this teardown installs).
extern const void* DAT_142d64b88;
// The vtable of its destination base part (src: RTTI, the same name with 6BCombatPathDestinationActor@@@), at DAT_142d64c80.
extern const void* DAT_142d64c80;

// A combat path (shared covered path, FindTargetLocation request, Actor destination): the shared-path base part (torn down by FUN_140862cd0)
// up to +0x110, then two reference-counted pointers of the request.
struct CombatPathFindTargetLocation9aa90
{
	const void*  m_vtable;  // 00
	uint64_t     unk08;     // 08
	unsigned int unk10;     // 10
	unsigned int m_state;   // 14
	uint64_t unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50;  // 18-57
	uint64_t unk58, unk60, unk68, unk70, unk78, unk80, unk88, unk90;  // 58-97
	uint64_t unk98, unkA0, unkA8, unkB0, unkB8, unkC0, unkC8;  // 98-CF
	const void* m_destinationVtable;  // D0
	uint64_t unkD8, unkE0, unkE8, unkF0, unkF8, unk100, unk108;  // D8-10F
	NiPointer<DeletedRefObject> m_request;  // 110
	uint64_t unk118, unk120, unk128, unk130, unk138;  // 118-13F
	NiPointer<NiRefObject>      m_goal;     // 140

	void FUN_14109aa90();
	void FUN_1411d9840();
	void FUN_140862cd0();
};

// The destructor written out: installs the class's two vtables, finishes the path when its state is 1 to 4, releases the
// pointers at +0x140 and +0x110, then the base part's teardown.
void CombatPathFindTargetLocation9aa90::FUN_14109aa90()
{
	m_vtable = &DAT_142d64b88;
	m_destinationVtable = &DAT_142d64c80;
	if (m_state - 1 <= 3) {
		FUN_1411d9840();
	}
	m_goal.Release();
	m_request.Release();
	FUN_140862cd0();
}
}   // namespace f4m_14109aa90

// @f4 0x14109ab10
namespace f4m_14109ab10 {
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

// The class's vtable. src: RTTI (??_7?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindTargetLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationActor@@@@6B@
// at DAT_142d64a78, the vtable this teardown installs).
extern const void* DAT_142d64a78;
// The vtable of its destination base part (src: RTTI, the same name with 6BCombatPathDestinationActor@@@), at DAT_142d64b70.
extern const void* DAT_142d64b70;

// A combat path (shared path, FindTargetLocation request, Actor destination): the shared-path base part (torn down by FUN_140862e70)
// up to +0xd8, then two reference-counted pointers of the request.
struct CombatPathFindTargetLocation9ab10
{
	const void*  m_vtable;  // 00
	uint64_t     unk08;     // 08
	unsigned int unk10;     // 10
	unsigned int m_state;   // 14
	uint64_t unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50;  // 18-57
	uint64_t unk58, unk60, unk68, unk70, unk78, unk80, unk88, unk90;  // 58-97
	const void* m_destinationVtable;  // 98
	uint64_t unkA0, unkA8, unkB0, unkB8, unkC0, unkC8, unkD0;  // A0-D7
	NiPointer<DeletedRefObject> m_request;  // D8
	uint64_t unkE0, unkE8, unkF0, unkF8, unk100;  // E0-107
	NiPointer<NiRefObject>      m_goal;     // 108

	void FUN_14109ab10();
	void FUN_1411d9840();
	void FUN_140862e70();
};

// The destructor written out: installs the class's two vtables, finishes the path when its state is 1 to 4, releases the
// pointers at +0x108 and +0xd8, then the base part's teardown.
void CombatPathFindTargetLocation9ab10::FUN_14109ab10()
{
	m_vtable = &DAT_142d64a78;
	m_destinationVtable = &DAT_142d64b70;
	if (m_state - 1 <= 3) {
		FUN_1411d9840();
	}
	m_goal.Release();
	m_request.Release();
	FUN_140862e70();
}
}   // namespace f4m_14109ab10

// @f4 0x14109ab90
namespace f4m_14109ab90 {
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

// The class's vtable. src: RTTI (??_7?$CombatPathT@VCombatCoveredPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindTargetLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationActor@@@@6B@
// at DAT_142d64968, the vtable this teardown installs).
extern const void* DAT_142d64968;
// The vtable of its destination base part (src: RTTI, the same name with 6BCombatPathDestinationActor@@@), at DAT_142d64a60.
extern const void* DAT_142d64a60;

// A combat path (covered path, FindTargetLocation request, Actor destination): the CombatCoveredPath base part (destroyed by ~CombatCoveredPath)
// up to +0xb8, then two reference-counted pointers of the request.
struct CombatPathFindTargetLocation9ab90
{
	const void*  m_vtable;  // 00
	uint64_t     unk08;     // 08
	unsigned int unk10;     // 10
	unsigned int m_state;   // 14
	uint64_t unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50;  // 18-57
	uint64_t unk58, unk60, unk68, unk70;  // 58-77
	const void* m_destinationVtable;  // 78
	uint64_t unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0;  // 80-B7
	NiPointer<DeletedRefObject> m_request;  // B8
	uint64_t unkC0, unkC8, unkD0, unkD8, unkE0;  // C0-E7
	NiPointer<NiRefObject>      m_goal;     // E8

	void FUN_14109ab90();
	void FUN_1411d9840();
};

// The destructor written out: installs the class's two vtables, finishes the path when its state is 1 to 4, releases the
// pointers at +0xe8 and +0xb8, then the base part's teardown.
void CombatPathFindTargetLocation9ab90::FUN_14109ab90()
{
	m_vtable = &DAT_142d64968;
	m_destinationVtable = &DAT_142d64a60;
	if (m_state - 1 <= 3) {
		FUN_1411d9840();
	}
	m_goal.Release();
	m_request.Release();
	reinterpret_cast<CombatCoveredPath*>(this)->CombatCoveredPath::~CombatCoveredPath();
}
}   // namespace f4m_14109ab90

// @f4 0x14109ac10
namespace f4m_14109ac10 {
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

// The class's vtable. src: RTTI (??_7?$CombatPathT@VCombatPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindTargetLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationActor@@@@6B@
// at DAT_142d64858, the vtable this teardown installs).
extern const void* DAT_142d64858;
// The vtable of its destination base part (src: RTTI, the same name with 6BCombatPathDestinationActor@@@), at DAT_142d64950.
extern const void* DAT_142d64950;

// A combat path (plain path, FindTargetLocation request, Actor destination): the path base part (torn down by FUN_1411d8ee0)
// up to +0x80, then two reference-counted pointers of the request.
struct CombatPathFindTargetLocation9ac10
{
	const void*  m_vtable;  // 00
	uint64_t     unk08;     // 08
	unsigned int unk10;     // 10
	unsigned int m_state;   // 14
	uint64_t unk18, unk20, unk28, unk30, unk38;  // 18-3F
	const void* m_destinationVtable;  // 40
	uint64_t unk48, unk50, unk58, unk60, unk68, unk70, unk78;  // 48-7F
	NiPointer<DeletedRefObject> m_request;  // 80
	uint64_t unk88, unk90, unk98, unkA0, unkA8;  // 88-AF
	NiPointer<NiRefObject>      m_goal;     // B0

	void FUN_14109ac10();
	void FUN_1411d9840();
	void FUN_1411d8ee0();
};

// The destructor written out: installs the class's two vtables, finishes the path when its state is 1 to 4, releases the
// pointers at +0xb0 and +0x80, then the base part's teardown.
void CombatPathFindTargetLocation9ac10::FUN_14109ac10()
{
	m_vtable = &DAT_142d64858;
	m_destinationVtable = &DAT_142d64950;
	if (m_state - 1 <= 3) {
		FUN_1411d9840();
	}
	m_goal.Release();
	m_request.Release();
	FUN_1411d8ee0();
}
}   // namespace f4m_14109ac10

// @f4 0x14109ac90
namespace f4m_14109ac90 {
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	volatile long m_uiRefCount;
};
struct Object
{
	char pad00[0x190];
	NiRefObject* p190;
};
void FUN_1411ed740(Object* apThis);

void FUN_14109ac90(Object* apThis)
{
	if (NiRefObject* p190 = apThis->p190)
	{
		if (_InterlockedDecrement(&p190->m_uiRefCount) == 0)
			p190->DeleteThis();
	}
	FUN_1411ed740(apThis);
}
}   // namespace f4m_14109ac90

// @f4 0x14109acc0
namespace f4m_14109acc0 {
struct Array_14109acc0
{
    BSTArrayHeapAllocator allocator;    // 0x00
    BSTArrayBase base;                  // 0x10
};

struct Object_14109acc0
{
    char pad00[0x18];
    Array_14109acc0 first;              // 0x18
    Array_14109acc0 second;             // 0x30
};

void FUN_141b10fc0(BSTArrayBase* base);                 // BSTArrayBase destructor (see BSTArray.h)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);   // BSTArrayHeapAllocator destructor (see BSTArray.h)
void FUN_14108a530(Object_14109acc0* object);           // base destructor

// Destroys the two arrays (last first), then the base part.
void FUN_14109acc0(Object_14109acc0* object)
{
    Array_14109acc0* items = &object->second;
    if (items->allocator.data)
    {
        items->allocator.Deallocate();
        items->base.size = 0;
    }
    FUN_141b10fc0(&items->base);
    FUN_141b11250(&items->allocator);
    items = &object->first;
    if (items->allocator.data)
    {
        items->allocator.Deallocate();
        items->base.size = 0;
    }
    FUN_141b10fc0(&items->base);
    FUN_141b11250(&items->allocator);
    FUN_14108a530(object);
}
}   // namespace f4m_14109acc0

// @f4 0x14109ad40
namespace f4m_14109ad40 {
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray on the game heap.
struct HeapArray : BSTArrayHeapAllocator, BSTArrayBase
{
};

struct ArrayOwner
{
    void* unk00;
    HeapArray items;  // 0x08

    void FUN_14109ad40();
};

// Destroys the array: frees the block, empties the count, then destroys the base and the allocator.
void ArrayOwner::FUN_14109ad40()
{
    HeapArray& array = items;
    if (array.data)
    {
        array.Deallocate();
        array.size = 0;
    }
    FUN_141b10fc0(&array);
    FUN_141b11250(&array);
}
}   // namespace f4m_14109ad40

// @f4 0x14109ad80
namespace f4m_14109ad80 {
class OwnedRef {
public:
    virtual ~OwnedRef();
    virtual void OnLastReference();
    volatile long referenceCount;
};

// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** FUN_14109ad80(OwnedRef** destination, OwnedRef* const* source) {
    auto next = *source;
    auto previous = *destination;
    if (previous != next) {
        if (next) {
            _InterlockedIncrement(&next->referenceCount);
        }
        *destination = next;
        if (previous && _InterlockedDecrement(&previous->referenceCount) == 0) {
            previous->OnLastReference();
        }
    }
    return destination;
}
}   // namespace f4m_14109ad80

// @f4 0x14109aec0
namespace f4m_14109aec0 {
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

void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray: the shared heap block followed by the element count; frees its block on destruction.
struct GenericArray
{
    ~GenericArray()
    {
        if (allocator.data)
        {
            allocator.Deallocate();
            base.size = 0;
        }
        FUN_141b10fc0(&base);
        FUN_141b11250(&allocator);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;  // 0x10
};

// Map value: a key and the list stored under it.
struct ListEntry
{
    void* key;
    GenericArray items;  // 0x08
};

// Visitor: destroys and frees each list entry; always continues.
uint32_t FUN_14109aec0(void* context, void* key, ListEntry* entry)
{
    if (entry)
    {
        entry->~ListEntry();
        GameHeapFree(entry);
    }
    return 1;
}
}   // namespace f4m_14109aec0

// @f4 0x14109afb0
namespace f4m_14109afb0 {
struct MemoryManager;
class CombatObjectBase;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00; // 2 once the memory manager is initialised

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, uint32_t flags);

// Interface for factories that create objects of one type.
template <class Product>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}

    static void operator delete(void* memory)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, memory, 0);
    }

    IBSTCreator* FUN_14109afb0(uint32_t flags);
};

// Destroys the creator and frees its memory when requested.
template <>
IBSTCreator<CombatObjectBase>* IBSTCreator<CombatObjectBase>::FUN_14109afb0(uint32_t flags)
{
    this->IBSTCreator::~IBSTCreator();
    if (flags & 1)
    {
        operator delete(this);
    }
    return this;
}
}   // namespace f4m_14109afb0
