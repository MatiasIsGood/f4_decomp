// src/f4staging/f4blk_142510000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"

// @f4 0x14251a1c0
namespace f4m_14251a1c0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_14078a560(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_14251a1c0(void* apArg1, int apArg2)
{
    FUN_14078a560(apArg1, apArg2);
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
}   // namespace f4m_14251a1c0

// @f4 0x14251a220
namespace f4m_14251a220 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (INavmeshSearchFilterSet, vtable slot 0 is its scalar deleting destructor)
class INavmeshSearchFilterSet
{
public:
	virtual ~INavmeshSearchFilterSet() {}

	void* FUN_14251a220(unsigned int flags);
};

void* INavmeshSearchFilterSet::FUN_14251a220(unsigned int flags)
{
	this->INavmeshSearchFilterSet::~INavmeshSearchFilterSet();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_14251a220

// @f4 0x14251a270
namespace f4m_14251a270 {
extern const float DAT_142c48d60;  // the base factor

float FUN_142519750(void* source, const void* point);

// Scales *factor by the source's value at the point (+0xC of the record, FUN_142519750) plus DAT_142c48d60, when the
// holder has a source; always answers true.
bool FUN_14251a270(void** holder, const char* record, float* factor)
{
    if (*holder) {
        *factor = (FUN_142519750(*holder, record + 0xC) + DAT_142c48d60) * *factor;
    }
    return true;
}
}   // namespace f4m_14251a270

// @f4 0x14251a2b0
namespace f4m_14251a2b0 {
struct NiPoint3Value {
    float x, y, z;
};

struct BSFastNavmeshTriHandle {
    const void *mesh;
    unsigned short triangle;
};

struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle {
    int edge;
    bool operator==(const BSFastNavmeshEdgeHandle &rhs) const {
        return mesh == rhs.mesh && triangle == rhs.triangle && edge == rhs.edge;
    }
};

struct NavmeshSearchTraversalData {
    NiPoint3Value from;
    NiPoint3Value to;
    BSFastNavmeshEdgeHandle edge;
};

template <class T> class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    const T &operator[](unsigned i) const { return static_cast<const T *>(data)[i]; }
};

struct NavmeshSearchBadNodeFilter {
    const BSScrapArray<BSFastNavmeshEdgeHandle> &rBadNodes;
    float fBadNodeCostMultiplier;
    bool CanCrossEdge(const NavmeshSearchTraversalData &arTraversalData, float &arfInOutCost);
};

// src: PC_PDB_2019 0x14251a2b0
bool NavmeshSearchBadNodeFilter::CanCrossEdge(const NavmeshSearchTraversalData &arTraversalData,
                                              float &arfInOutCost) {
    bool bFound = false;
    const unsigned count = rBadNodes.size;
    for (unsigned i = 0; i < count && !bFound; ++i) {
        if (rBadNodes[i] == arTraversalData.edge) {
            arfInOutCost *= fBadNodeCostMultiplier;
            bFound = true;
        }
    }
    return true;
}
}   // namespace f4m_14251a2b0

// @f4 0x14251a590
namespace f4m_14251a590 {
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0x1a0];
	unsigned __int64 u1a8;
	float f1b0;
};

extern float DAT_1438a6a40;
extern void* DAT_143031150[];
void FUN_140782b70();

Object* FUN_14251a590(Object* apThis)
{
	FUN_140782b70();
	apThis->pVtable = DAT_143031150;
	apThis->u1a8 = 0;
	float v0 = DAT_1438a6a40;
	apThis->f1b0 = v0;
	return apThis;
}
}   // namespace f4m_14251a590

// @f4 0x14251a5e0
namespace f4m_14251a5e0 {
struct DispatchObject14251a5e0 { const void* dispatch; };
extern const char DAT_143031150[];
void FUN_140783260(DispatchObject14251a5e0* self);

void FUN_14251a5e0(DispatchObject14251a5e0* self)
{
    self->dispatch = DAT_143031150;
    FUN_140783260(self);
}
}   // namespace f4m_14251a5e0

// @f4 0x14251adb0
namespace f4m_14251adb0 {
class BSNavmeshSearch;

// src: RTTI (slot 2 of BSNavmeshSearch's vtable); the function's name is not known. Accepts an entry whose navmesh
// (+0x8) and 16-bit triangle (+0x10) are the ones the search holds at +0x188 and +0x190.
bool FUN_14251adb0(BSNavmeshSearch* object, const char* entry)
{
    const char* bytes = reinterpret_cast<const char*>(object);
    if (*reinterpret_cast<void* const*>(entry + 8) == *reinterpret_cast<void* const*>(bytes + 0x188) &&
        *reinterpret_cast<const uint16_t*>(entry + 0x10) == *reinterpret_cast<const uint16_t*>(bytes + 0x190)) {
        return true;
    }
    return false;
}
}   // namespace f4m_14251adb0

// @f4 0x14251ade0
namespace f4m_14251ade0 {
class BSNavmesh;
class ScrapHeap;
struct BSFastNavmeshTriHandle {
    BSNavmesh* mesh;
    unsigned short triangle;
};
// BSTArrayBase::SetAllocSize is not yet declared by the shared header.
extern "C" bool FUN_141b10f40(BSTArrayBase*, const BSTArrayBase::IAllocatorFunctor&, unsigned, unsigned, unsigned);
template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool SetAllocSize(unsigned requested) {
        BSTArrayAllocatorFunctor<Allocator> allocator(this);
        return FUN_141b10f40(this, allocator, capacity, requested, sizeof(T));
    }
};
template <class T> class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {};

struct SearchedTriangleVisitor {
    BSScrapArray<BSFastNavmeshTriHandle>& triangles;
};
struct NavmeshSearchTreeNode;
extern "C" int FUN_14251b010(const NavmeshSearchTreeNode*, SearchedTriangleVisitor&);
struct NavmeshSearchTree {
    unsigned count, nodeCapacity;
    NavmeshSearchTreeNode* root;
    void ForEach(SearchedTriangleVisitor& visitor) const {
        if (root)
            FUN_14251b010(root, visitor);
    }
};
class BSNavmeshSearch {
    const NavmeshSearchTree& GetNodeMap() const {
        // The B-tree policy inside the A* search base.
        return *reinterpret_cast<const NavmeshSearchTree*>(reinterpret_cast<const char*>(this) + 0x50);
    }
public:
    bool GetSearchedTriangles(BSScrapArray<BSFastNavmeshTriHandle>& triangles);
};

// src: PC_PDB_2019 0x14251ade0
bool BSNavmeshSearch::GetSearchedTriangles(BSScrapArray<BSFastNavmeshTriHandle>& triangles) {
    const unsigned extra = GetNodeMap().count;
    const unsigned previous = triangles.size;
    if (previous + extra > triangles.capacity) triangles.SetAllocSize(previous + extra);
    SearchedTriangleVisitor visitor = { triangles };
    GetNodeMap().ForEach(visitor);
    return true;
}
}   // namespace f4m_14251ade0

// @f4 0x14251ae80
namespace f4m_14251ae80 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    Object3* m0;
};

struct Object2
{
    uint8_t pad0[0x8];
    void* m8;
    unsigned short m10;
};

struct Object3
{
    uint8_t pad0[0x8];
    void* m8;
    int m10;
    uint8_t pad14[0x4];
    unsigned char m18;
};

struct Object4
{
    void* m0;
    unsigned short m8;
};

struct StackObj20
{
    void* m0;
    void* m8;
};

extern unsigned char DAT_142c49db8[];
uint32_t FUN_141b10d80(void*, void*, uint32_t, uint32_t);

uint32_t FUN_14251ae80(Object* apArg1, void* apArg2, Object2* apArg3)
{
    StackObj20 tmp;
    Object3* value = apArg1->m0;
    void* value2 = apArg3->m8;
    unsigned short value3 = apArg3->m10;
    uint32_t value4 = value->m10;
    tmp.m0 = DAT_142c49db8;
    tmp.m8 = value;
    uint32_t result = FUN_141b10d80((uint8_t*)value + 0x18, &tmp, value4, 0x10);
    if (result != 0xFFFFFFFF)
    {
        uint64_t offset = ((uint64_t)result) << 4;
        void* dst = (uint8_t*)value->m8 + offset;
        if (dst != 0)
        {
            Object4* sub = (Object4*)dst;
            sub->m0 = value2;
            sub->m8 = value3;
        }
    }
    return 1;
}
}   // namespace f4m_14251ae80

// @f4 0x14251af00
namespace f4m_14251af00 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x8];
    void* m8;
    int m10;
    uint8_t pad14[0x4];
    unsigned char m18;
};

struct Object2
{
    void* m0;
    unsigned short m8;
};

struct Object3
{
    void* m0;
    unsigned short m8;
};

struct StackObj20
{
    void* m0;
    void* m8;
};

extern unsigned char DAT_142c49db8[];
int FUN_141b10d80(void*, void*, int, int);

int FUN_14251af00(Object* apArg1, Object2* apArg2)
{
    StackObj20 tmp;
    tmp.m0 = DAT_142c49db8;
    tmp.m8 = apArg1;
    unsigned int result = FUN_141b10d80(&apArg1->m18, &tmp, apArg1->m10, 0x10);
    if (result != -1)
    {
        void* __restrict value = apArg2->m0;
        unsigned short value2 = apArg2->m8;
        Object3* dst = (Object3*)((uint8_t*)apArg1->m8 + (((uint64_t)result) << 4));
        if (dst != 0)
        {
            dst->m0 = value;
            dst->m8 = value2;
        }
    }
    return result;
}
}   // namespace f4m_14251af00

// @f4 0x14251af70
namespace f4m_14251af70 {
struct Array_14251af70 : public BSScrapArrayAllocator, public BSTArrayBase {
};

void FUN_141b10f40(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Makes room for `extra` more 16-byte items in a scrap-heap array (FUN_141b10f40) when its capacity is too small.
void FUN_14251af70(Array_14251af70* array, uint32_t extra)
{
    uint32_t needed = array->size + extra;
    uint32_t capacity = array->capacity;
    if (needed > capacity) {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(array);
        FUN_141b10f40(array, functor, capacity, needed, 0x10);
    }
}
}   // namespace f4m_14251af70
