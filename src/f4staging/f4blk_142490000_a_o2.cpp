// src/f4staging/f4blk_142490000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSScrapArray.h"
#include <intrin.h>
#include <new>
#include "MemoryManager.h"
#include "BSTArray.h"
#include <stdint.h>

// @f4 0x14249a160
namespace f4m_14249a160 {
struct BSTSmartPointerIntrusiveRefCount;

class BSNavmesh;

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() throw() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& rhs) throw() : pPtr(rhs.pPtr) { if (pPtr) pPtr->IncRef(); }
    ~BSTSmartPointer() throw() { if (pPtr) pPtr->DecRef(); }
    bool operator!=(const BSTSmartPointer& rhs) const throw() { return pPtr != rhs.pPtr; }
    T* get() const throw() { return pPtr; }

    T* pPtr;
};

class BSNavmesh {
public:
    virtual void ScalarDeletingDestructor(unsigned int auiFlags) throw() = 0;
    bool GetMatchingEdge(unsigned short ausTriangle, int aiEdge, BSTSmartPointer<BSNavmesh>& arspMesh, unsigned short& arusTriangle, int& ariEdge) throw();

    void IncRef() throw() { _InterlockedIncrement(&iRefCount); }
    void DecRef() throw() { if (_InterlockedDecrement(&iRefCount) == 0) ScalarDeletingDestructor(1); }

    volatile long iRefCount;
};

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    bool empty() const throw() { return size == 0; }
    T& back() throw() { return static_cast<T*>(data)[size - 1]; }
    unsigned int push_back(const T& item) throw()
    {
        unsigned int index = AddUninitialized(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(this), capacity, sizeof(T));
        if (index != 0xFFFFFFFF)
            new (&static_cast<T*>(data)[index]) T(item);
        return index;
    }
};

struct BSFastNavmeshTriHandle {
    BSNavmesh* pNavmesh;
    unsigned short usTriangle;
};

struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle {
    int iEdgeIndex;
};

class FindMatchingEdgeFunctorKeepSmartPointers {
public:
    bool operator()(const BSFastNavmeshEdgeHandle& arSource, BSFastNavmeshEdgeHandle& arDest) throw();

    BSScrapArray<BSTSmartPointer<BSNavmesh> >& rKeepMeshes;
};

// src: PC_PDB_2019 0x14249a160
bool FindMatchingEdgeFunctorKeepSmartPointers::operator()(const BSFastNavmeshEdgeHandle& arSource, BSFastNavmeshEdgeHandle& arDest) throw()
{
    unsigned short ustri = 0xFFFF;
    BSTSmartPointer<BSNavmesh> spmesh;
    int iedge = -1;
    bool bResult = arSource.pNavmesh->GetMatchingEdge(arSource.usTriangle, arSource.iEdgeIndex, spmesh, ustri, iedge);
    if (bResult) {
        if (rKeepMeshes.empty() || rKeepMeshes.back() != spmesh)
            rKeepMeshes.push_back(spmesh);
        arDest.pNavmesh = spmesh.get();
        arDest.usTriangle = ustri;
        arDest.iEdgeIndex = iedge;
    }
    return bResult;
}
}   // namespace f4m_14249a160

// @f4 0x14249a4f0
namespace f4m_14249a4f0 {
// vftable of std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.  src: RTTI
extern const void* const DAT_142c496c8[];

// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
// Initialise the heap singleton.
void FUN_141b0f450(void* heap, int* state);
// Free a block: heap, block, aligned.
void FUN_141b0f2e0(void* heap, void* block, bool aligned);

// Stand-in for std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.
struct EventSink14249a4f0 {
    const void* const* vftable;

    EventSink14249a4f0* FUN_14249a4f0(uint32_t flags);
};

// src: RTTI - std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>, virtual function slot 0: scalar deleting destructor.
EventSink14249a4f0* EventSink14249a4f0::FUN_14249a4f0(uint32_t flags)
{
    vftable = DAT_142c496c8;
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_14249a4f0

// @f4 0x14249a540
namespace f4m_14249a540 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    uint8_t pad10[0x8];
    unsigned char m18; // +0x18
};

extern int DAT_1438cce00;
extern unsigned char DAT_142c49158[];
extern unsigned char DAT_14302df08[];
extern unsigned char DAT_1438cc980[];
extern void* DAT_1458ceb18;
void* FUN_140787700(void*, int);
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);

void* FUN_14249a540(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_14302df08;
    FUN_140787700(&apArg1->m18, apArg2);
    apArg1->m8 = DAT_142c49158;
    DAT_1458ceb18 = 0;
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
}   // namespace f4m_14249a540

// @f4 0x14249a5c0
namespace f4m_14249a5c0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AUEdgeFoundVisitor@BSPathing@@)
class BSPathing {
public:
    struct EdgeFoundVisitor {
    public:
        virtual ~EdgeFoundVisitor() {}
    };
};

// src: RTTI (.?AUCheckSphereVisitor@?A0xd30d6719@@; in an anonymous namespace in the original)
struct CheckSphereVisitor : public BSPathing::EdgeFoundVisitor {
public:
    virtual ~CheckSphereVisitor() {}
};

// src: RTTI (slot 0 of CheckSphereVisitor's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CheckSphereVisitor* object, unsigned int flags)
{
    object->CheckSphereVisitor::~CheckSphereVisitor();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_14249a5c0

// @f4 0x14249a610
namespace f4m_14249a610 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_14302def0[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_14249a610(void** self, uint32_t flags) {
    *self = DAT_14302def0;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_14249a610

// @f4 0x14249a660
namespace f4m_14249a660 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_14302def0[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_14249a660(void** self, uint32_t flags) {
    *self = DAT_14302def0;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_14249a660

// @f4 0x14249a6b0
namespace f4m_14249a6b0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (FindTriangleForLocationFilter, vtable slot 0 is its scalar deleting destructor)
class FindTriangleForLocationFilter
{
public:
	virtual ~FindTriangleForLocationFilter() {}

	void* FUN_14249a6b0(unsigned int flags);
};

void* FindTriangleForLocationFilter::FUN_14249a6b0(unsigned int flags)
{
	this->FindTriangleForLocationFilter::~FindTriangleForLocationFilter();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_14249a6b0

// @f4 0x14249a700
namespace f4m_14249a700 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (FindTriangleForLocationFilter, vtable slot 0 is its scalar deleting destructor)
class FindTriangleForLocationFilter
{
public:
	virtual ~FindTriangleForLocationFilter() {}

	void* FUN_14249a700(unsigned int flags);
};

void* FindTriangleForLocationFilter::FUN_14249a700(unsigned int flags)
{
	this->FindTriangleForLocationFilter::~FindTriangleForLocationFilter();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_14249a700

// @f4 0x14249a750
namespace f4m_14249a750 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14252a0e0(void*, int);

void* FUN_14249a750(void* apArg1, int apArg2)
{
    FUN_14252a0e0(apArg1, apArg2);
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
}   // namespace f4m_14249a750

// @f4 0x14249a7b0
namespace f4m_14249a7b0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (ITrianglePathSplitter, vtable slot 0 is its scalar deleting destructor)
class ITrianglePathSplitter
{
public:
	virtual ~ITrianglePathSplitter() {}

	void* FUN_14249a7b0(unsigned int flags);
};

void* ITrianglePathSplitter::FUN_14249a7b0(unsigned int flags)
{
	this->ITrianglePathSplitter::~ITrianglePathSplitter();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_14249a7b0

// @f4 0x14249a800
namespace f4m_14249a800 {
// src: PC_PDB_2019 0x14249a800
// `anonymous namespace'::PathSmootherRayCastBuildNodesForLargeZDelta::`scalar deleting destructor'
// Virtual function slot 0, 141 bytes, BSPathfinding/BSPathfind.cpp.
//
// A compiler-generated scalar deleting destructor: reset the vptr to this
// class's vftable, release the BSScrapArray's heap block when it is non-empty,
// chain through the BSTArrayBase and IPathSmootherRayCast destructors, then —
// when the low flag bit is set — hand the object back to MemoryManager's
// Deallocate (reinitialising the allocation fence first if needed).

extern "C" {
    extern char DAT_1438cc980[];        // cbuffer
    extern unsigned int DAT_1438cce00;  // uiinitFence
    void FUN_141b0f450(char*, unsigned int*);   // MemoryManager::UpdateInitState
    void FUN_141b0f2e0(char*, void*, bool);     // MemoryManager::Deallocate
    void FUN_141b10fc0(void*);                  // BSTArrayBase::~BSTArrayBase
    void FUN_141b114b0(void*);                  // BSScrapArrayAllocator::Deallocate
    void FUN_14252a0e0(void*);                  // IPathSmootherRayCast::~IPathSmootherRayCast
    extern char DAT_14302e0c0[];                // ??_7PathSmootherRayCastBuildNodesForLargeZDelta@?A0xd30d6719@@6B@
}

// BSScrapArrayAllocator: heap at +0, data at +8, capacity at +0x10 (+4 pad).
typedef struct {
    void* scrapHeap;       // +0x00
    void* data;            // +0x08
    unsigned int capacity; // +0x10
    char pad[4];           // +0x14
} Alloc;

// Target object: vptr at +0, an 8-byte field at +8,
// BSScrapArray allocator at +0x10, BSTArrayBase size at +0x28.
typedef struct {
    void* vptr;            // +0x00
    void* field8;          // +0x08
    Alloc alloc;           // +0x10 .. +0x28
    unsigned int size;     // +0x28
} Obj;

// src: PC_PDB_2019 0x14249a800
void* PathSmootherRayCastBuildNodesForLargeZDelta_scalar_deleting_destructor(Obj* obj, unsigned int flags)
{
    // Taking the address of the vptr slot (rather than assigning the member
    // directly) keeps the vftable LEA ahead of the allocator null test, as in
    // the original compiler-generated scalar deleting destructor.
    void** pv = &obj->vptr;
    unsigned int* pSize = &obj->size;
    *pv = DAT_14302e0c0;
    if (obj->alloc.data != 0) {
        FUN_141b114b0(&obj->alloc);
        *pSize = 0;
    }
    FUN_141b10fc0(pSize);
    FUN_14252a0e0(obj);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, obj, false);
    }
    return obj;
}
}   // namespace f4m_14249a800

// @f4 0x14249a920
namespace f4m_14249a920 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_142499aa0(void*, int);

void* FUN_14249a920(void* apArg1, int apArg2)
{
    FUN_142499aa0(apArg1, apArg2);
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
}   // namespace f4m_14249a920

// @f4 0x14249a980
namespace f4m_14249a980 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_142494390(void*, int);

void* FUN_14249a980(void* apArg1, int apArg2)
{
    FUN_142494390(apArg1, apArg2);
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
}   // namespace f4m_14249a980

// @f4 0x14249a9e0
namespace f4m_14249a9e0 {
struct ScrapArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// Appends a pointer-sized element to a scrap-allocated array and returns its index.
uint32_t FUN_14249a9e0(ScrapArray* array, void** element)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        void** slot = &static_cast<void**>(array->allocator.data)[index];
        if (slot) {
            *slot = *element;
        }
    }
    return index;
}
}   // namespace f4m_14249a9e0

// @f4 0x14249aa40
namespace f4m_14249aa40 {
struct ScrapArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// Appends a pointer-sized element to a scrap-allocated array and returns its index.
uint32_t FUN_14249aa40(ScrapArray* array, void** element)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        void** slot = &static_cast<void**>(array->allocator.data)[index];
        if (slot) {
            *slot = *element;
        }
    }
    return index;
}
}   // namespace f4m_14249aa40

// @f4 0x14249aaa0
namespace f4m_14249aaa0 {
struct BSNavmeshEdgeHandle
{
    BSNavmeshEdgeHandle(BSNavmeshEdgeHandle&& other) : first(other.first), second(other.second), third(other.third) {}

    uint64_t first;             // 0x00
    uint16_t second;            // 0x08
    char pad0a[6];
    uint32_t third;             // 0x10
    char pad14[4];
};

struct NiPoint3
{
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}

    float x, y, z;
};

struct BSNavmeshEdgeLocation : BSNavmeshEdgeHandle
{
    BSNavmeshEdgeLocation(BSNavmeshEdgeLocation&& other) : BSNavmeshEdgeHandle((BSNavmeshEdgeHandle&&)other), Location(other.Location) {}

    NiPoint3 Location;          // 0x18
};

// src: RTTI (BSTArrayAllocatorFunctor<BSScrapArrayAllocator>)
class BSScrapArrayAllocator
{
public:
    void* heap;                 // 0x00
    BSNavmeshEdgeLocation* data;    // 0x08
    uint32_t capacity;          // 0x10
};

class ScrapArray_14249aaa0 : public BSScrapArrayAllocator
{
public:
    uint32_t FUN_14249aaa0(BSNavmeshEdgeLocation&& amValue);

    BSTArrayBase base;          // 0x18
};

uint32_t ScrapArray_14249aaa0::FUN_14249aaa0(BSNavmeshEdgeLocation&& amValue)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    uint32_t index = base.AddUninitialized(functor, capacity, sizeof(BSNavmeshEdgeLocation));
    new (data + index) BSNavmeshEdgeLocation((BSNavmeshEdgeLocation&&)amValue);
    return index;
}
}   // namespace f4m_14249aaa0

// @f4 0x14249ab30
namespace f4m_14249ab30 {
// BSScrapArrayAllocator: the heap block of a scrap array.  src: RTTI (class key)
class BSScrapArrayAllocator
{
public:
    void* heap;
    void** elements;
    uint32_t capacity;
};

typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> ScrapAllocatorFunctor;

// BSTArray<void*, BSScrapArrayAllocator>
struct ScrapPointerArray : BSScrapArrayAllocator
{
    BSTArrayBase count;
};

// Appends a pointer and hands back its index.
uint32_t FUN_14249ab30(ScrapPointerArray* array, void* const& value)
{
    const uint32_t available = array->capacity;
    ScrapAllocatorFunctor allocator(array);
    const uint32_t index = array->count.AddUninitialized(allocator, available, sizeof(value));
    new (array->elements + index) void*(value);
    return index;
}
}   // namespace f4m_14249ab30

// @f4 0x14249ab90
namespace f4m_14249ab90 {
extern uint8_t DAT_142c49db8;
uint32_t FUN_141b10d80(uint8_t *, uint8_t *, uint32_t, uint32_t);

inline uint32_t acc_0x10_0(uint8_t *r) { return *(uint32_t *)(r + 0x10); }

uint32_t FUN_14249ab90(uint8_t *self, uint8_t *a1)
{
    uint32_t v1;
    uint64_t *v2;
    struct { uint8_t **f0; uint8_t *f1; } m_s18;

    m_s18.f0 = (uint8_t **)(&DAT_142c49db8);
    m_s18.f1 = self;
    v1 = FUN_141b10d80((uint8_t *)(self + 0x18),(uint8_t *)&m_s18.f0, acc_0x10_0((uint8_t *)(self)),0x30);
    if ((v1 != 0xffffffff) && (v2 = (uint64_t *)((uint64_t)v1 * 0x30 + *(int64_t *)(self + 8)), v2 != (uint64_t *)0x0)) {
        *v2 = *(uint64_t *)a1;
        *(uint16_t *)(v2 + 1) = *(uint16_t *)(a1 + 8);
        *(uint32_t *)(v2 + 2) = *(uint32_t *)(a1 + 0x10);
        *(uint32_t *)(v2 + 3) = *(uint32_t *)(a1 + 0x18);
        *(uint32_t *)((int64_t)v2 + 0x1c) = *(uint32_t *)(a1 + 0x1c);
        *(uint32_t *)(v2 + 4) = *(uint32_t *)(a1 + 0x20);
        *(uint32_t *)(v2 + 5) = *(uint32_t *)(a1 + 0x28);
        *(uint32_t *)((int64_t)v2 + 0x2c) = *(uint32_t *)(a1 + 0x2c);
    }
    return v1;
}
}   // namespace f4m_14249ab90

// @f4 0x14249ac20
namespace f4m_14249ac20 {
extern void* DAT_142c49db8;
extern void* DAT_142c496c8;

uint32_t FUN_141b10d80(void* a1, void* a2, uint32_t a3, uint32_t a4);
void FUN_141b10d00(void* a1);

struct S14249ac20_Elem {
    char m_o0[0x20];
    uint64_t m_o20;
    char m_o28[0x20];
    uint64_t m_o48;
    uint64_t m_o50;
    uint64_t m_o58;
    uint32_t m_o60;
    char m_o64[0x4];
    char m_o68[0x8];
    uint64_t m_o70;
    uint64_t m_o78;
    uint32_t m_o80;
    char m_o84[0x4];
    char m_o88[0x8];
};

struct S14249ac20_Arr {
    char m_o0[0x8];
    S14249ac20_Elem* m_o8;
    uint32_t m_o10;
    char m_o14[0x4];
    char m_o18[0x1];
};

struct S14249ac20_Functor {
    void* m_o0;
    void* m_o8;
};

uint32_t FUN_14249ac20(S14249ac20_Arr* a1) {
    S14249ac20_Functor functor;
    functor.m_o0 = &DAT_142c49db8;
    functor.m_o8 = a1;

    uint32_t idx = FUN_141b10d80(a1->m_o18, &functor, a1->m_o10, 0x90);
    functor.m_o0 = &DAT_142c496c8;
    if (idx != 0xffffffff) {
        S14249ac20_Elem* elem = a1->m_o8 + idx;
        if (elem) {
            elem->m_o20 = 0;
            elem->m_o48 = 0;
            elem->m_o50 = 0;
            elem->m_o58 = 0;
            elem->m_o60 = 0;
            FUN_141b10d00(elem->m_o68);
            elem->m_o70 = 0;
            elem->m_o78 = 0;
            elem->m_o80 = 0;
            FUN_141b10d00(elem->m_o88);
        }
    }
    return idx;
}
}   // namespace f4m_14249ac20

// @f4 0x14249ace0
namespace f4m_14249ace0 {
struct IPathingNodeGenerator;  // IPathingNodeGenerator
class ScrapHeap;

// BSTArray<IPathingNodeGenerator*, BSScrapArrayAllocator>
struct IPathingNodeGeneratorPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t IPathingNodeGeneratorPtrArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(IPathingNodeGenerator*));
}
}   // namespace f4m_14249ace0

// @f4 0x14249ad20
namespace f4m_14249ad20 {
struct ISmoothingRayValidator;  // ISmoothingRayValidator
class ScrapHeap;

// BSTArray<ISmoothingRayValidator*, BSScrapArrayAllocator>
struct ISmoothingRayValidatorPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t ISmoothingRayValidatorPtrArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(ISmoothingRayValidator*));
}
}   // namespace f4m_14249ad20

// @f4 0x14249ad60
namespace f4m_14249ad60 {
struct BSFastNavmeshEdgeLocation;  // BSFastNavmeshEdgeLocation
class ScrapHeap;

// BSTArray<BSFastNavmeshEdgeLocation, BSScrapArrayAllocator>
struct BSFastNavmeshEdgeLocationArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSFastNavmeshEdgeLocationArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 40  /* sizeof(BSFastNavmeshEdgeLocation) */);
}
}   // namespace f4m_14249ad60

// @f4 0x14249ada0
namespace f4m_14249ada0 {
struct BSNavmeshEdgeLocation;  // BSNavmeshEdgeLocation
class ScrapHeap;

// BSTArray<BSNavmeshEdgeLocation, BSScrapArrayAllocator>
struct BSNavmeshEdgeLocationArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSNavmeshEdgeLocationArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 40  /* sizeof(BSNavmeshEdgeLocation) */);
}
}   // namespace f4m_14249ada0

// @f4 0x14249ade0
namespace f4m_14249ade0 {
struct CrossedTriangle;  // CrossedTriangle
class ScrapHeap;

// BSTArray<CrossedTriangle, BSScrapArrayAllocator>
struct CrossedTriangleArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t CrossedTriangleArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(CrossedTriangle) */);
}
}   // namespace f4m_14249ade0

// @f4 0x14249ae20
namespace f4m_14249ae20 {
struct FastNavMeshEdgeLocationProxy;  // FastNavMeshEdgeLocationProxy
class ScrapHeap;

// BSTArray<FastNavMeshEdgeLocationProxy, BSScrapArrayAllocator>
struct FastNavMeshEdgeLocationProxyArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t FastNavMeshEdgeLocationProxyArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 48  /* sizeof(FastNavMeshEdgeLocationProxy) */);
}
}   // namespace f4m_14249ae20

// @f4 0x14249ae60
namespace f4m_14249ae60 {
struct TrianglePathSegment;  // TrianglePathSegment
class ScrapHeap;

// BSTArray<TrianglePathSegment, BSScrapArrayAllocator>
struct TrianglePathSegmentArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t TrianglePathSegmentArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 144  /* sizeof(TrianglePathSegment) */);
}
}   // namespace f4m_14249ae60

// @f4 0x14249aeb0
namespace f4m_14249aeb0 {
void FUN_141b117f0(void* target, uint8_t type, uint32_t a, uint32_t b);

// Reasoned: forwards to the target at 0x08 as type 16.
struct FUN_14249aeb0_Owner
{
    void FUN_14249aeb0(uint32_t a, uint32_t b);

    uint64_t unk00;
    void*    target; // 0x08
};

void FUN_14249aeb0_Owner::FUN_14249aeb0(uint32_t a, uint32_t b)
{
    FUN_141b117f0(target, 0x10, a, b);
}
}   // namespace f4m_14249aeb0

// @f4 0x14249aed0
namespace f4m_14249aed0 {
struct Pair2 {
    void* a;
    void* b;
};

struct Triple {
    uint8_t* a;
    uint8_t* b;
    uint8_t* c;
};

struct Obj {
    uint8_t unk00[0x08];
    uint8_t b08;
    uint8_t b09;
    uint8_t unk0A[0x06];
    uint8_t b10;
    uint8_t unk11[0x4F];
    uint8_t b60;
};

extern bool FUN_142496400(Pair2* p, uint8_t* b08, Triple* t);
extern void FUN_142557e00(uint8_t* b10);

// src: reasoned from disassembly
bool FUN_14249aed0(Obj* obj, void* a2, void* a3, void* a4, uint32_t* a5) {
    *a5 = 0;
    Pair2 p;
    p.a = a2;
    p.b = a3;
    Triple t;
    t.a = &obj->b09;
    t.b = &obj->b10;
    t.c = &obj->b60;
    bool ok = FUN_142496400(&p, &obj->b08, &t);
    if (ok) {
        FUN_142557e00(&obj->b10);
    }
    return ok;
}
}   // namespace f4m_14249aed0

// @f4 0x14249af40
namespace f4m_14249af40 {
struct BSScrapArrayAllocator {
    void* heap;
    void* data;
    uint32_t capacity;
};

struct RefObj {
    virtual void* Delete(uint32_t flags);
    volatile long refCount;
};

void FUN_141b114b0(BSScrapArrayAllocator*) throw();

struct PtrArray : BSScrapArrayAllocator {
    uint32_t size;
};

struct Holder_14249af40 {
    BSScrapArrayAllocator first;    // 0x00
    uint32_t firstSize;             // 0x18
    PtrArray second;                // 0x20
    void Clear(bool freeMemory);
};

void FUN_14249af40(Holder_14249af40* self, bool freeMemory)
{
    if (self->first.data) {
        if (freeMemory)
            FUN_141b114b0(&self->first);
        self->firstSize = 0;
    }
    PtrArray* arr = &self->second;
    RefObj** e = (RefObj**)arr->data;
    if (e) {
        uint32_t n = arr->size;
        if (n) {
            uint64_t i = n;
            do {
                RefObj* p = *e;
                if (p && _InterlockedDecrement(&p->refCount) == 0)
                    p->Delete(1);
                ++e;
            } while (--i != 0);
        }
        if (freeMemory)
            FUN_141b114b0(arr);
        arr->size = 0;
    }
}
}   // namespace f4m_14249af40

// @f4 0x14249afe0
namespace f4m_14249afe0 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void FUN_141b114b0(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void FUN_14249afe0(bool enable);
};

void NiCamera::FUN_14249afe0(bool enable)
{
    if (unk08) {
        if (enable) {
            FUN_141b114b0(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_14249afe0
