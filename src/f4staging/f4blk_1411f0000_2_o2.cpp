// src/f4staging/f4blk_1411f0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "MemoryManager.h"

// @f4 0x1411f2020
namespace f4m_1411f2020 {
// src: PC_PDB_2019 0x1411f2020 (Game/AI/Combat/CombatPathingRequest.cpp)

class CombatPathBuilder;
class CombatNavmeshSearch;

// src: Gamebryo (NiPoint3)
class NiPoint3
{
public:
    NiPoint3() {}
    NiPoint3(const NiPoint3& kPt) : x(kPt.x), y(kPt.y), z(kPt.z) {}
    NiPoint3& operator=(const NiPoint3& kPt)
    {
        x = kPt.x;
        y = kPt.y;
        z = kPt.z;
        return *this;
    }

    float x;
    float y;
    float z;
};

// src: PC_PDB_2019
struct BSTSmartPointerIntrusiveRefCount;

// src: PC_PDB_2019 (BSTSmartPointer, reduced)
template <class T, class RefCountPolicy>
class BSTSmartPointer
{
public:
    T* operator->() const { return pPtr; }

    T* pPtr;   // 00
};

// src: PC_PDB_2019 (CombatPathingRequest, reduced to what the search setup reads)
class CombatPathingRequest
{
public:
    virtual ~CombatPathingRequest();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual bool CheckSearch(CombatNavmeshSearch* apSearch);   // 08 (reasoned name)

    char m_unk08[0x8];
    NiPoint3 Goal;                // 10 (reasoned name: the goal position)
    char m_unk1c[0x144 - 0x1c];
    unsigned int uiFlags;         // 144

    bool GetMultipleGoals() const { return ((uiFlags >> 1) & 1) != 0; }   // reasoned name
};

// src: PC_PDB_2019 (CombatNavmeshSearch, reduced)
class CombatNavmeshSearch
{
public:
    CombatNavmeshSearch(CombatPathBuilder* apBuilder, const BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount>& arspRequest);
    virtual ~CombatNavmeshSearch();

    char m_unk008[0x170 - 0x8];
    BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount> spRequest;   // 170
    char m_unk178[0x1c8 - 0x178];
    int eState;                                                                          // 1c8 (reasoned name)
};

// src: PC_PDB_2019 (CombatPathingGoalPolicyMultiGoal, reduced)
class CombatPathingGoalPolicyMultiGoal
{
public:
    CombatPathingGoalPolicyMultiGoal() : pSearch(0) {}

    void Setup(CombatNavmeshSearch* apSearch)
    {
        pSearch = apSearch;
        CombatPathingRequest* pRequest = apSearch->spRequest.pPtr;
        if (!pRequest->GetMultipleGoals())
        {
            NiPoint3 kGoal = pRequest->Goal;
            pGoalNavmesh = 0;
            usGoalTriangle = 0xffff;
            Goal = kGoal;
        }
    }

    CombatNavmeshSearch* pSearch;   // 00
    void* pGoalNavmesh;             // 08 (reasoned names)
    unsigned short usGoalTriangle;  // 10
    char m_unk12[0x6];
    NiPoint3 Goal;                  // 18
};

// src: PC_PDB_2019 (CombatPathingSearchPolicyStandard, reduced)
class CombatPathingSearchPolicyStandard
{
public:
    CombatPathingSearchPolicyStandard() : pFirst(0), pSecond(0), usCount(0), usStep(1), bDone(false) {}

    void Setup(CombatNavmeshSearch* apSearch);

    void* pFirst;            // 00 (reasoned names)
    void* pSecond;           // 08
    unsigned short usCount;  // 10
    unsigned short usStep;   // 12
    bool bDone;              // 14
};

// src: PC_PDB_2019
template <class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GoalPolicy, public SearchPolicy
{
public:
    CombatNavmeshSearchT(CombatPathBuilder* apBuilder, const BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount>& arspRequest) throw();
    virtual ~CombatNavmeshSearchT();
};

template <>
CombatNavmeshSearchT<CombatPathingGoalPolicyMultiGoal, CombatPathingSearchPolicyStandard>::CombatNavmeshSearchT(CombatPathBuilder* apBuilder,
    const BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount>& arspRequest) throw()
    : CombatNavmeshSearch(apBuilder, arspRequest)
{
    if (!spRequest->CheckSearch(this))
        eState = 2;
    CombatPathingGoalPolicyMultiGoal::Setup(this);
    CombatPathingSearchPolicyStandard::Setup(this);
}
}   // namespace f4m_1411f2020

// @f4 0x1411f2100
namespace f4m_1411f2100 {
// The object under construction: its vtable pointer comes first.
struct ConstructedObject
{
    const void* vtable;  // 0x00
};

// Base constructor of the object.
void FUN_1411f1f20(ConstructedObject* object);

extern const char DAT_142d7a968;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* FUN_1411f2100(ConstructedObject* object)
{
    FUN_1411f1f20(object);
    object->vtable = &DAT_142d7a968;
    return object;
}
}   // namespace f4m_1411f2100

// @f4 0x1411f2130
namespace f4m_1411f2130 {
struct DispatchObject1411f2130 { const void* dispatch; };
extern const char DAT_142d7a868[];
void FUN_1411e6330(DispatchObject1411f2130* self);

DispatchObject1411f2130* FUN_1411f2130(DispatchObject1411f2130* self)
{
    FUN_1411e6330(self);
    self->dispatch = DAT_142d7a868;
    return self;
}
}   // namespace f4m_1411f2130

// @f4 0x1411f2180
namespace f4m_1411f2180 {
extern "C" {
    void FUN_142488de0(void* param1);
}

struct TargetObject {
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint32_t unk_field_0x30;
};

TargetObject* FUN_1411f2180(TargetObject* self, TargetObject* source) {
    FUN_142488de0(self);
    uint32_t val = source->unk_field_0x30;
    self->unk_field_0x30 = val;
    return self;
}
}   // namespace f4m_1411f2180

// @f4 0x1411f21b0
namespace f4m_1411f21b0 {
struct Object
{
	char pad00[0x30];
	unsigned int u30;
};
void FUN_142488da0(Object* apThis);

Object* FUN_1411f21b0(Object* apThis)
{
	FUN_142488da0(apThis);
	apThis->u30 = 0;
	return apThis;
}
}   // namespace f4m_1411f21b0

// @f4 0x1411f21d0
namespace f4m_1411f21d0 {
struct Obj_1411f21d0 {
    char base[0x30];
    uint32_t a;
    uint32_t pad34;
    uint32_t b;
};

void FUN_142488de0(Obj_1411f21d0* self, const Obj_1411f21d0* other) throw();

Obj_1411f21d0* FUN_1411f21d0(Obj_1411f21d0* self, const Obj_1411f21d0* other) {
    FUN_142488de0(self, other);
    self->a = other->a;
    self->b = other->b;
    return self;
}
}   // namespace f4m_1411f21d0

// @f4 0x1411f2200
namespace f4m_1411f2200 {
struct Object
{
	char pad00[0x30];
	unsigned int u30;
	char pad34[0x4];
	unsigned int u38;
};
void FUN_142488da0(Object* apThis);

Object* FUN_1411f2200(Object* apThis)
{
	FUN_142488da0(apThis);
	apThis->u30 = 0;
	apThis->u38 = 0;
	return apThis;
}
}   // namespace f4m_1411f2200

// @f4 0x1411f2220
namespace f4m_1411f2220 {
extern const unsigned char DAT_142d7a3f8[];

void FUN_1424c1f50(void* self);

// src: reasoned - intrusive reference-counted pointer used by pathing requests.
struct PathingPtr
{
    void* ptr;
    PathingPtr& Assign(void* value) { ptr = value; return *this; }
};

// src: reasoned - the actor handle stored in the base request.
struct ActorHandle
{
    unsigned __int64 bits;
    ActorHandle& Assign(unsigned __int64 value) { bits = value; return *this; }
};

// src: PDB 1.10.155
class CombatPathingRequestAdapter
{
public:
    CombatPathingRequestAdapter();

    const void* vftable;
    unsigned char base00[0x138];
    ActorHandle hActor;
    float fTargetHeight;
    float fSearchRadius;
    float fSearchDistance;
    unsigned char pad154[4];
    PathingPtr spSearchArea;
    PathingPtr spUpdatingPath;
    PathingPtr spRequest;
};

// src: PC_PDB_2019 0x1411f2220
CombatPathingRequestAdapter::CombatPathingRequestAdapter()
{
    FUN_1424c1f50(this);
    hActor.Assign(0);
    fTargetHeight = 0.0f;
    fSearchRadius = 3.402823466e+38f;
    fSearchDistance = 3.402823466e+38f;
    spSearchArea.Assign(nullptr);
    const void* vtable = (const void*)&DAT_142d7a3f8;
    spUpdatingPath.Assign(nullptr);
    vftable = vtable;
    spRequest.Assign(nullptr);
}
}   // namespace f4m_1411f2220

// @f4 0x1411f2320
namespace f4m_1411f2320 {
// Stand-in for the base request class; its default constructor is FUN_1424c1f50.
class CombatPathingRequest_FUN_1424c1f50
{
public:
    CombatPathingRequest_FUN_1424c1f50();
    virtual ~CombatPathingRequest_FUN_1424c1f50();

    char pad008[0x140 - 0x8];
};

struct DistanceRange_1411f2320
{
    float minimum;
    float maximum;

    DistanceRange_1411f2320() : minimum(3.402823466e+38F), maximum(3.402823466e+38F) {}
};

// Intermediate request layer holding the standard request's fields.
class CombatPathingRequestFields_1411f2320 : public CombatPathingRequest_FUN_1424c1f50
{
public:
    CombatPathingRequestFields_1411f2320()
        : target(0), flags(0), goal(0), extra(0)
    {
    }
    virtual ~CombatPathingRequestFields_1411f2320();

    void* target;             // 0x140
    uint32_t flags;           // 0x148
    DistanceRange_1411f2320 distance;   // 0x14C
    void* goal;               // 0x158
    void* extra;              // 0x160
};

// src: RTTI (vtable ??_7CombatPathingRequestStandard@@6B@)
class CombatPathingRequestStandard : public CombatPathingRequestFields_1411f2320
{
public:
    CombatPathingRequestStandard();
    virtual ~CombatPathingRequestStandard();
};

CombatPathingRequestStandard::CombatPathingRequestStandard()
{
}
}   // namespace f4m_1411f2320

// @f4 0x1411f2380
namespace f4m_1411f2380 {
struct HeadPart_FUN_141b10fd0 {
    uint8_t data[0x10];
    HeadPart_FUN_141b10fd0();
};

struct TailPart_FUN_141b10d00 {
    uint8_t data[8];
    TailPart_FUN_141b10d00();
};

struct Pair_FUN_1411f2380 {
    HeadPart_FUN_141b10fd0 head;
    TailPart_FUN_141b10d00 tail;
};

struct Quad_FUN_1411f2380 {
    Pair_FUN_1411f2380 pair0;
    Pair_FUN_1411f2380 pair1;
    Pair_FUN_1411f2380 pair2;
    Pair_FUN_1411f2380 pair3;
    void* last;  // +0x60
    Quad_FUN_1411f2380();
};

Quad_FUN_1411f2380::Quad_FUN_1411f2380()
{
    last = 0;
}
}   // namespace f4m_1411f2380

// @f4 0x1411f2500
namespace f4m_1411f2500 {
struct CombatPathingDebugData_PathData;  // CombatPathingDebugData::PathData
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<CombatPathingDebugData::PathData*, BSTArrayHeapAllocator>
struct CombatPathingDebugData_PathDataPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_1411f2500();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void CombatPathingDebugData_PathDataPtrArray::FUN_1411f2500()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_1411f2500

// @f4 0x1411f2540
namespace f4m_1411f2540 {
struct BSTTupleBSTTupleBSNavmeshTriLocationBSNavmeshTriLocationBSTTupleUcharUchar;  // BSTTuple<BSTTuple<BSNavmeshTriLocation,BSNavmeshTriLocation>,BSTTuple<uchar,uchar>>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTTuple<BSTTuple<BSNavmeshTriLocation,BSNavmeshTriLocation>,BSTTuple<uchar,uchar>>, BSTArrayHeapAllocator>
struct BSTTupleBSTTupleBSNavmeshTriLocationBSNavmeshTriLocationBSTTupleUcharUcharArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_1411f2540();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTTupleBSTTupleBSNavmeshTriLocationBSNavmeshTriLocationBSTTupleUcharUcharArray::FUN_1411f2540()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_1411f2540

// @f4 0x1411f2580
namespace f4m_1411f2580 {
struct BSTTupleBSNavmeshTriLocationBSNavmeshTriLocation;  // BSTTuple<BSNavmeshTriLocation,BSNavmeshTriLocation>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTTuple<BSNavmeshTriLocation,BSNavmeshTriLocation>, BSTArrayHeapAllocator>
struct BSTTupleBSNavmeshTriLocationBSNavmeshTriLocationArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_1411f2580();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTTupleBSNavmeshTriLocationBSNavmeshTriLocationArray::FUN_1411f2580()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_1411f2580

// @f4 0x1411f25c0
namespace f4m_1411f25c0 {
struct BSNavmeshEdgeHandle;  // BSNavmeshEdgeHandle
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSNavmeshEdgeHandle, BSTArrayHeapAllocator>
struct BSNavmeshEdgeHandleArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_1411f25c0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSNavmeshEdgeHandleArray::FUN_1411f25c0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_1411f25c0

// @f4 0x1411f2600
namespace f4m_1411f2600 {
struct ArrayStorage
{
    void* data;
    uint32_t capacity;
};

struct HeapArray
{
    ArrayStorage storage;
    uint32_t count;

    void FUN_1411f2600();
};

void FUN_141b111f0(ArrayStorage* storage);
void FUN_141b10fc0(uint32_t* count);
void FUN_141b11250(ArrayStorage* storage);

void HeapArray::FUN_1411f2600()
{
    if (storage.data)
    {
        FUN_141b111f0(&storage);
        count = 0;
    }
    FUN_141b10fc0(&count);
    return FUN_141b11250(&storage);
}
}   // namespace f4m_1411f2600

// @f4 0x1411f2640
namespace f4m_1411f2640 {
extern void FUN_1424891c0(void* elem);
extern void FUN_141b10fc0(void* base);
extern void FUN_141b11250(void* alloc);

void FUN_1411f2640(BSTArrayHeapAllocator* self)
{
    uint8_t* data = static_cast<uint8_t*>(self->data);
    if (data != nullptr) {
        uint32_t count = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x10);
        if (count != 0) {
            uint64_t n = count;
            do {
                FUN_1424891c0(data);
                data += 0x40;
                --n;
            } while (n != 0);
        }
        self->Deallocate();
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x10) = 0;
    }
    FUN_141b10fc0(reinterpret_cast<uint8_t*>(self) + 0x10);
    FUN_141b11250(self);
}
}   // namespace f4m_1411f2640

// @f4 0x1411f27a0
namespace f4m_1411f27a0 {
void FUN_140863bd0(void*);
void FUN_1411e36f0(void*);

void FUN_1411f27a0(void* apArg1)
{
    FUN_140863bd0(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 0x80));
    FUN_1411e36f0(apArg1);
}
}   // namespace f4m_1411f27a0

// @f4 0x1411f27d0
namespace f4m_1411f27d0 {
// A reference-counted object with a virtual destructor; the count lives at +0x8.  src: modding community (BSIntrusiveRefCounted)
struct RefObject {
    virtual ~RefObject();
    volatile long refCount;
};

// An object holding a counted pointer at +0x168.  src: reasoned name
struct Holder {
    char unknown000[0x168];
    RefObject* object;

    void FUN_1411f27d0();
};

void FUN_1411ed740(Holder* holder);

// Drops the held reference, then finishes the teardown.
void Holder::FUN_1411f27d0()
{
    if (RefObject* held = object) {
        if (_InterlockedDecrement(&held->refCount) == 0)
            delete held;
    }
    FUN_1411ed740(this);
}
}   // namespace f4m_1411f27d0

// @f4 0x1411f2810
namespace f4m_1411f2810 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x168];
    unsigned char m168; // +0x168
    uint8_t pad169[0x17];
    void* m180; // +0x180
    uint8_t pad188[0x8];
    int m190; // +0x190
};

struct Object2
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
};

void FUN_1411ed740(Object*);
void* FUN_141b10fc0(void*);
void* FUN_141b111f0(void*);
void* FUN_141b11250(void*);
void* FUN_1424891c0(void*);

void FUN_1411f2810(Object* apArg1)
{
    if (apArg1->m180 != 0)
    {
        FUN_141b111f0(&apArg1->m180);
        apArg1->m190 = 0;
    }
    FUN_141b10fc0(&apArg1->m190);
    FUN_141b11250(&apArg1->m180);
    Object2* sub = (Object2*)&apArg1->m168;
    void* value12 = sub->m0;
    if (sub->m0 != 0)
    {
        void* value10 = sub->m0;
        if (sub->m10 != 0)
        {
            int value5 = sub->m10;
            void* value6 = sub->m0;
            void* cur = value6;
            unsigned __int64 cur2 = (unsigned int)value5;
            do
            {
                FUN_1424891c0(cur);
                cur = (uint8_t*)cur + 0x40;
                cur2 = cur2 - 1;
            } while ((cur2) != 0);
            value10 = cur;
        }
        FUN_141b111f0(sub);
        sub->m10 = 0;
        value12 = value10;
    }
    FUN_141b10fc0(&sub->m10);
    FUN_141b11250(sub);
    FUN_1411ed740(apArg1);
}
}   // namespace f4m_1411f2810

// @f4 0x1411f28e0
namespace f4m_1411f28e0 {
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager*, uint32_t*) throw();

struct BSPathingSolution {
    volatile long refCount;
};
void FUN_14249c4f0(BSPathingSolution*) throw();
void FUN_141b10fc0(BSTArrayBase*) throw();
void FUN_141b11250(BSTArrayHeapAllocator*) throw();

struct PathArray_1411f28e0 {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase entries;
    ~PathArray_1411f28e0() throw()
    {
        if (allocator.data) {
            allocator.Deallocate();
            entries.size = 0;
        }
        FUN_141b10fc0(&entries);
        FUN_141b11250(&allocator);
    }
};

struct PathSolutionPtr_1411f28e0 {
    BSPathingSolution* ptr;
    ~PathSolutionPtr_1411f28e0() throw()
    {
        BSPathingSolution* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            FUN_14249c4f0(p);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            DAT_1438cc980.Deallocate(p, false);
        }
    }
};

struct CombatPathingDebugData {
    struct PathData {
        ~PathData() throw();
        PathArray_1411f28e0 TriangleArray;       // 0x00
        PathArray_1411f28e0 TrianglePathArray;   // 0x18
        PathArray_1411f28e0 GoalArray;           // 0x30
        PathArray_1411f28e0 InvalidEdgeArray;    // 0x48
        PathSolutionPtr_1411f28e0 spPath;        // 0x60
    };
};

// src: PC_PDB_2019 0x1411f28e0
CombatPathingDebugData::PathData::~PathData() throw()
{
}
}   // namespace f4m_1411f28e0

// @f4 0x1411f29e0
namespace f4m_1411f29e0 {
// FUN_1411f29e0: assignment: copies the base part, then the value at +0x30.

struct CopiedRecord
{
    CopiedRecord* FUN_1411f29e0(const CopiedRecord& a_other);
    void FUN_1424891f0(const CopiedRecord& a_other);

    unsigned char base[0x30];
    unsigned int value;
};

CopiedRecord* CopiedRecord::FUN_1411f29e0(const CopiedRecord& a_other)
{
    FUN_1424891f0(a_other);
    value = a_other.value;
    return this;
}
}   // namespace f4m_1411f29e0

// @f4 0x1411f2a10
namespace f4m_1411f2a10 {
// Copy assignment: assigns the base part out of line, then copies the two fields this class adds.

struct BaseRecord {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    void* unk10;
    void* unk18;
    void* unk20;   // counted reference
    uint16_t unk28;
    uint8_t unk2A;

    BaseRecord& FUN_1424891f0(const BaseRecord& other);
};

struct Record : BaseRecord {
    uint32_t unk30;
    uint32_t unk34;
    uint32_t unk38;

    Record& FUN_1411f2a10(const Record& other);
};

Record& Record::FUN_1411f2a10(const Record& other)
{
    FUN_1424891f0(other);
    unk30 = other.unk30;
    unk38 = other.unk38;
    return *this;
}
}   // namespace f4m_1411f2a10

// @f4 0x1411f2b50
namespace f4m_1411f2b50 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1411f28e0(void*, void*);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

int FUN_1411f2b50(void* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        FUN_1411f28e0(apArg2, apArg2);
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg2, 0);
    }
    return 1;
}
}   // namespace f4m_1411f2b50

// @f4 0x1411f2be0
namespace f4m_1411f2be0 {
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

	void* FUN_1411f2be0(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::FUN_1411f2be0(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1411f2be0

// @f4 0x1411f2c30
namespace f4m_1411f2c30 {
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

class CombatObjectBase;
class CombatPathingSearchArea;

// Creates objects of a base type.  src: RTTI
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
    virtual T* Create() = 0;
};

// Creator registered for one combat object class.  src: RTTI
template <class T>
class AutoRegisterCombatObject : public IBSTCreator<CombatObjectBase>
{
public:
    ~AutoRegisterCombatObject() {}
    CombatObjectBase* Create();
};

typedef AutoRegisterCombatObject<CombatPathingSearchArea> SearchAreaCreator;

// Deleting destructor of the combat pathing search area creator.
SearchAreaCreator* FUN_1411f2c30(SearchAreaCreator* creator, uint32_t flags)
{
    creator->SearchAreaCreator::~SearchAreaCreator();
    if (flags & 1)
        GameHeapFree(creator);
    return creator;
}
}   // namespace f4m_1411f2c30

// @f4 0x1411f2c80
namespace f4m_1411f2c80 {
class CombatObjectBase;

// Interface for factory creators producing objects of type T0.
template <class T0>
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
//   AutoRegisterCreator<CombatPathingDebugData, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* AutoRegisterCreator_CombatPathingDebugData_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* object, uint32_t flags)
{
    object->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1411f2c80

// @f4 0x1411f2cd0
namespace f4m_1411f2cd0 {
class BSPathingRequest;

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
//   AutoRegisterCreator<CombatPathingRequestAdapter, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<BSPathingRequest>* AutoRegisterCreator_CombatPathingRequestAdapter_ScalarDeletingDestructor(IBSTCreator<BSPathingRequest>* creator, uint32_t flags)
{
    creator->IBSTCreator<BSPathingRequest>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1411f2cd0

// @f4 0x1411f2d20
namespace f4m_1411f2d20 {
class BSPathingRequest;

// Interface for factory creators producing objects of type T0.
template <class T0>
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
//   AutoRegisterCreator<CombatPathingRequestMultiGoal, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<BSPathingRequest>* AutoRegisterCreator_CombatPathingRequestMultiGoal_ScalarDeletingDestructor(IBSTCreator<BSPathingRequest>* object, uint32_t flags)
{
    object->IBSTCreator<BSPathingRequest>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1411f2d20

// @f4 0x1411f2d70
namespace f4m_1411f2d70 {
class BSPathingRequest;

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
//   AutoRegisterCreator<CombatPathingRequestStandard, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<BSPathingRequest>* AutoRegisterCreator_CombatPathingRequestStandard_ScalarDeletingDestructor(IBSTCreator<BSPathingRequest>* creator, uint32_t flags)
{
    creator->IBSTCreator<BSPathingRequest>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1411f2d70

// @f4 0x1411f2dc0
namespace f4m_1411f2dc0 {
// AutoRegisterCreator<CombatPathingSearchArea,BSTCreateFactoryManager<unsigned int,CombatObjectBase,512> >::`scalar deleting destructor'  // src: PDB 1.10.155
// Restores the creator's vftable and, when the delete flag is set, frees it through the memory manager.

struct AutoRegisterCreator
{
    const void* vftable;  // +0x00
};

extern const unsigned char DAT_142d096b8[];  // IBSTCreator<CombatObjectBase>::`vftable'
extern unsigned char DAT_1438cc980[];        // memory manager initialization buffer
extern unsigned int DAT_1438cce00;           // memory manager initialization fence

extern void FUN_141b0f2e0(void* buffer, const void* memory, bool aligned);  // MemoryManager::Deallocate
extern void FUN_141b0f450(void* buffer, unsigned int* fence);              // MemoryManager::UpdateInitState

AutoRegisterCreator* FUN_1411f2dc0(AutoRegisterCreator* self, int flags)
{
    self->vftable = DAT_142d096b8;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_1411f2dc0

// @f4 0x1411f2e10
namespace f4m_1411f2e10 {
extern const unsigned char DAT_142d096b8[];
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

extern void FUN_141b0f2e0(unsigned char* a1, void* a2, bool a3);
extern void FUN_141b0f450(unsigned char* a1, unsigned* a2);

// Scalar deleting destructor of AutoRegisterFactory<BSTDerivedCreator<
// CombatPathingDebugData, CombatObjectBase>, BSTCreateFactoryManager<
// unsigned int, CombatObjectBase, 512> >  // src: PDB 1.10.155
struct CombatFactoryRegistrar {
    const unsigned char* vftable;
};

CombatFactoryRegistrar* FUN_1411f2e10(CombatFactoryRegistrar* self, char flags)
{
    self->vftable = DAT_142d096b8;
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_1411f2e10

// @f4 0x1411f2e60
namespace f4m_1411f2e60 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

class BSPathingRequest;

// src: RTTI (IBSTCreator<BSPathingRequest>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* FUN_1411f2e60(unsigned int flags);
};

template <>
void* IBSTCreator<BSPathingRequest>::FUN_1411f2e60(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1411f2e60

// @f4 0x1411f2eb0
namespace f4m_1411f2eb0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

class BSPathingRequest;

// src: RTTI (IBSTCreator<BSPathingRequest>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* FUN_1411f2eb0(unsigned int flags);
};

template <>
void* IBSTCreator<BSPathingRequest>::FUN_1411f2eb0(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1411f2eb0

// @f4 0x1411f2f00
namespace f4m_1411f2f00 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

class BSPathingRequest;

// src: RTTI (IBSTCreator<BSPathingRequest>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* FUN_1411f2f00(unsigned int flags);
};

template <>
void* IBSTCreator<BSPathingRequest>::FUN_1411f2f00(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1411f2f00

// @f4 0x1411f2f50
namespace f4m_1411f2f50 {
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

	void* FUN_1411f2f50(unsigned int flags);
};

template <>
void* IBSTCreator<CombatObjectBase>::FUN_1411f2f50(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1411f2f50

// @f4 0x1411f2fa0
namespace f4m_1411f2fa0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (IPathBuilderFactoryBase, vtable slot 0 is its scalar deleting destructor)
class IPathBuilderFactoryBase
{
public:
	virtual ~IPathBuilderFactoryBase() {}

	void* FUN_1411f2fa0(unsigned int flags);
};

void* IPathBuilderFactoryBase::FUN_1411f2fa0(unsigned int flags)
{
	this->IPathBuilderFactoryBase::~IPathBuilderFactoryBase();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1411f2fa0

// @f4 0x1411f2ff0
namespace f4m_1411f2ff0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (IPathBuilderFactoryBase, vtable slot 0 is its scalar deleting destructor)
class IPathBuilderFactoryBase
{
public:
	virtual ~IPathBuilderFactoryBase() {}

	void* FUN_1411f2ff0(unsigned int flags);
};

void* IPathBuilderFactoryBase::FUN_1411f2ff0(unsigned int flags)
{
	this->IPathBuilderFactoryBase::~IPathBuilderFactoryBase();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1411f2ff0
