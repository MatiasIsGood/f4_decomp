// src/f4staging/f4blk_1410b0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include "BSTArray.h"
#include <new>
#include "NiRefObject.h"

// @f4 0x1410bb0b0
namespace f4m_1410bb0b0 {
class Actor;
class TESObjectREFR;
class TESForm;
class BGSObjectInstance;

class CombatUtilities
{
public:
    static bool IsOffensiveItem(const BGSObjectInstance& arItem);
    static float CalculateItemAccurateRange(Actor& arActor, TESObjectREFR* apTarget, const BGSObjectInstance& arItem, TESForm* apAmmo);
};

struct RangeContext
{
    Actor* pActor;
    TESObjectREFR** ppTarget;
};

struct MaxRangeFunctor
{
    void* unused;
    RangeContext* pContext;
    float* pMaxRange;

    int operator()(const BGSObjectInstance& arEquippedItem) const;
};

// src: PC_PDB_2019 0x1410bb0b0
int MaxRangeFunctor::operator()(const BGSObjectInstance& arEquippedItem) const
{
    if (CombatUtilities::IsOffensiveItem(arEquippedItem))
    {
        float range = CombatUtilities::CalculateItemAccurateRange(*pContext->pActor, *pContext->ppTarget, arEquippedItem, 0);
        float cur = *pMaxRange;
        *pMaxRange = cur > range ? cur : range;
    }
    return 1;
}
}   // namespace f4m_1410bb0b0

// @f4 0x1410bb130
namespace f4m_1410bb130 {
struct Form_1410bb130
{
    char pad00[0x1a];
    uint8_t type;           // 0x1a
    char pad1b[0x2cf - 0x1b];
    signed char kind;       // 0x2cf
};

struct Range_1410bb130
{
    float lo;
    float hi;
};

struct Inner_1410bb130 { void* first; };
struct Middle_1410bb130 { Inner_1410bb130* inner; };

void FUN_1410b7a30(void* a, Form_1410bb130** form, Range_1410bb130* out, int flags);

class Visitor_1410bb130
{
public:
    char pad00[8];
    Inner_1410bb130** source;      // 0x08
    float* maxValue;                // 0x10

    int FUN_1410bb130(Form_1410bb130** form);
};

int Visitor_1410bb130::FUN_1410bb130(Form_1410bb130** form)
{
    Form_1410bb130* f = *form;
    if (f->type == 0x2b && (unsigned)(f->kind + 1) <= 7)
    {
        Inner_1410bb130* in = *source;
        Range_1410bb130 r; r.lo = 0.0f; r.hi = 0.0f;
        FUN_1410b7a30(in->first, form, &r, 0);
        float v = r.hi;
        float cur = *maxValue;
        if (!(cur > v))
            cur = v;
        *maxValue = cur;
    }
    return 1;
}
}   // namespace f4m_1410bb130

// @f4 0x1410bb1c0
namespace f4m_1410bb1c0 {
extern "C" void FUN_1410b7a30(void* a, void* b, void* out, uint32_t flags);

struct Cls_1410bb1c0 {
    uint8_t unk00[8];
    void** unk08;
    float* unk10;
};

extern "C" int FUN_1410bb1c0(Cls_1410bb1c0* self, void** param)
{
    uint8_t* rax = static_cast<uint8_t*>(*param);
    if (rax[0x1a] == 0x2b && rax[0x2cf] != 8) {
        void** p = self->unk08;
        void* rcx = *p;
        uint64_t local = 0;
        rcx = *static_cast<void**>(rcx);
        FUN_1410b7a30(rcx, param, &local, 0);
        float* out = self->unk10;
        float xmm1 = *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(&local) + 4);
        float xmm0 = *out;
        if (!(xmm0 > xmm1)) {
            xmm0 = xmm1;
        }
        *out = xmm0;
    }
    return 1;
}
}   // namespace f4m_1410bb1c0

// @f4 0x1410bb250
namespace f4m_1410bb250 {
class Actor;

class TBO_InstanceData
{
	public:
		uint8_t unk000[0x110];   // 000
};

class TESObjectWEAP : public TESForm
{
	public:
		class InstanceData : public TBO_InstanceData
		{
			public:
				uint32_t uiFlags;           // 110
				uint8_t unk114[0x23];       // 114
				uint8_t eType;              // 137
		};

		uint8_t unk020[0x178];   // 020
		InstanceData weaponData; // 198
};

class BGSObjectInstance
{
	public:
		TESForm* pObject;                 // 00
		TBO_InstanceData* pInstanceData;  // 08
};

class BGSEquippedItem
{
	public:
		BGSObjectInstance item;   // 00
};

class CombatRange
{
	public:
		CombatRange() : fMinRange( 0.0f ), fMaxRange( 0.0f ) {}

		float fMinRange;   // 0
		float fMaxRange;   // 4
};

class CombatUtilities
{
	public:
		static bool IsOffensiveItem( const BGSObjectInstance& arInstance );
		static void CalculateItemRanges( Actor* apActor, const BGSObjectInstance& arInstance, CombatRange& arRange, TESForm* apAmmo );
};

// What the lambda's captured reference points at: its first member is the actor.
struct CombatActorRef
{
	Actor* pActor;   // 00
};

// The closure of <lambda_3a5c52fbee94af996709c5742eba377f> (CombatUtilities.cpp).
struct ItemRangeClosure
{
	void* unk00;                 // 00
	CombatActorRef** ppOwner;    // 08
	float* pfMaxRange;           // 10

	int FUN_1410bb250( const BGSEquippedItem& arEquippedItem ) const;
};

inline bool IsWeaponExcluded( const TESObjectWEAP* apWeapon, const BGSObjectInstance& arInstance )
{
	if ( (uint8_t)( apWeapon->weaponData.eType - 10 ) <= 1 )
	{
		return true;
	}
	return arInstance.pInstanceData ? ( ( static_cast<const TESObjectWEAP::InstanceData*>( arInstance.pInstanceData )->uiFlags >> 23 ) & 1 ) != 0
	                                : ( ( apWeapon->weaponData.uiFlags >> 23 ) & 1 ) != 0;
}

// src: PC_PDB_2019 0x1410bb250
// <lambda_3a5c52fbee94af996709c5742eba377f>::operator()( arEquippedItem ): a lambda has no nameable type, so the
// body is written as a function taking its closure.
// The longest range the actor reaches with the item.
static __forceinline float GetItemMaxRange( Actor* apActor, const BGSObjectInstance& arInstance )
{
	CombatRange range;
	CombatUtilities::CalculateItemRanges( apActor, arInstance, range, 0 );
	return range.fMaxRange;
}

int ItemRangeClosure::FUN_1410bb250( const BGSEquippedItem& arEquippedItem ) const
{
	const ItemRangeClosure* pSelf = this;
	const BGSEquippedItem* const& rpItem = &arEquippedItem;
	if ( CombatUtilities::IsOffensiveItem( rpItem->item ) )
	{
		TESForm* pObject = rpItem->item.pObject;
		if ( pObject->cFormType == 0x2b )
		{
			TESObjectWEAP* pWeapon = static_cast<TESObjectWEAP*>( pObject );
			if ( IsWeaponExcluded( pWeapon, rpItem->item ) )
			{
				return 1;
			}
		}
		CombatActorRef* pOwner = *pSelf->ppOwner;
		float fRange = GetItemMaxRange( pOwner->pActor, rpItem->item );
		float& rfMax = *pSelf->pfMaxRange;
		rfMax = rfMax > fRange ? rfMax : fRange;
	}
	return 1;
}
}   // namespace f4m_1410bb250

// @f4 0x1410bb3d0
namespace f4m_1410bb3d0 {
struct Form_1410bb3d0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector_1410bb3d0
{
    void* unk00;
};

void FUN_1400115b0(void* collector, Form_1410bb3d0** form);

struct Functor_1410bb3d0
{
    const uint8_t* formType;
    Collector_1410bb3d0** collector;

    uint32_t operator()(Form_1410bb3d0** form) const
    {
        if ((*form)->formType == *formType)
            FUN_1400115b0((*collector)->unk00, form);
        return 1;
    }
};

uint32_t FUN_1410bb3d0(Functor_1410bb3d0* self, Form_1410bb3d0** form)
{
    return (*self)(form);
}
}   // namespace f4m_1410bb3d0

// @f4 0x1410bb570
namespace f4m_1410bb570 {
class ScrapHeap;
class BSScrapArrayAllocator {
public:
 ScrapHeap* pScrapHeap;
 void* pBuffer;
 unsigned int uiAllocSize;
};
class BSNavmesh;
struct BSFastNavmeshTriHandle {
 BSNavmesh* pNavMesh;
 unsigned short usTriangle;
 BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle& h):pNavMesh(h.pNavMesh),usTriangle(h.usTriangle) {}
};
struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle {
 int iEdgeIndex;
 BSFastNavmeshEdgeHandle(const BSFastNavmeshEdgeHandle& h):BSFastNavmeshTriHandle(h),iEdgeIndex(h.iEdgeIndex) {}
};
template<class A,class B> struct BSTTuple {
 A first; B second;
 BSTTuple(A a,B b):first(a),second(b) {}
};
template<class T,class Allocator> class BSTArray : public Allocator,public BSTArrayBase {
public:
 template<class A,class B> unsigned int Add(A aP0,B aP1);
};
typedef BSTTuple<BSFastNavmeshEdgeHandle,float> EdgeCost;
// src: PC_PDB_2019 0x1410bb570
template<> template<>
unsigned int BSTArray<EdgeCost,BSScrapArrayAllocator>::Add<BSFastNavmeshEdgeHandle,float>(BSFastNavmeshEdgeHandle aP0,float aP1) {
 BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
 unsigned int index=AddUninitialized(allocator,uiAllocSize,sizeof(EdgeCost));
 if(index!=~0u) {
  BSFastNavmeshEdgeHandle handle(aP0);
  new (static_cast<EdgeCost*>(pBuffer)+index) EdgeCost(handle,aP1);
 }
 return index;
}
}   // namespace f4m_1410bb570

// @f4 0x1410bb5f0
namespace f4m_1410bb5f0 {
// src: PC_PDB_2019 0x1410bb5f0

class NiPoint3
{
public:
    NiPoint3(const NiPoint3& aSrc) : x(aSrc.x), y(aSrc.y), z(aSrc.z) {}

    float x;    // 0x00
    float y;    // 0x04
    float z;    // 0x08
};

class LineSegment
{
public:
    LineSegment(const LineSegment& aSrc)
        : Start(aSrc.Start), Vector(aSrc.Vector), fSquaredLength(aSrc.fSquaredLength) {}

    NiPoint3 Start;         // 0x00
    NiPoint3 Vector;        // 0x0c
    float fSquaredLength;   // 0x18
};

template <class T, class U>
struct BSTTuple
{
    BSTTuple(T aFirst, U aSecond) : first(aFirst), second(aSecond) {}

    T first;
    U second;
};

class BSScrapArrayAllocator
{
public:
    void* unk00;        // 0x00
    void* data;         // 0x08
    uint32_t capacity;  // 0x10

    uint32_t GetCapacity() const { return capacity; }
    void* GetData() { return data; }
};

template <class T, class Allocator>
class BSTArray
{
public:
    template <class U, class V>
    unsigned int Add(U aFirst, V aSecond)
    {
        BSTArrayAllocatorFunctor<Allocator> functor(&allocator);
        uint32_t index = base.AddUninitialized(functor, allocator.GetCapacity(), sizeof(T));
        if (index != uint32_t(-1))
        {
            T value(aFirst, aSecond);
            T* pEntry = static_cast<T*>(allocator.GetData()) + index;
            if (pEntry)
            {
                new (pEntry) T(value);
            }
        }
        return index;
    }

    Allocator allocator;    // 0x00
    BSTArrayBase base;      // 0x18
};

typedef BSTTuple<LineSegment, float> SegmentFloatPair;
typedef BSTArray<SegmentFloatPair, BSScrapArrayAllocator> SegmentFloatArray;

template unsigned int SegmentFloatArray::Add<LineSegment, float>(LineSegment aFirst, float aSecond);
}   // namespace f4m_1410bb5f0

// @f4 0x1410bb6b0
namespace f4m_1410bb6b0 {
// addr: 0x1410bb720
// src: PC_PDB_2019 0x1410bb720
// src: public symbol name, PC_PDB_2019 0x1410bb720

struct BSFastNavmeshEdgeHandle_1410bb720
{
    unsigned long long a;
    unsigned short b;
    unsigned short pad[7];
};

struct BSScrapArrayAllocator_1410bb720
{
    void* allocator;
    BSFastNavmeshEdgeHandle_1410bb720* data;
    unsigned int cap;
    unsigned int pad;
};

struct BSTArray_1410bb720 : public BSScrapArrayAllocator_1410bb720
{
    unsigned int size;
    unsigned int FUN_140783b90(const BSFastNavmeshEdgeHandle_1410bb720& v);
};

unsigned int FUN_1410bb6b0(BSTArray_1410bb720& arArray, const BSFastNavmeshEdgeHandle_1410bb720& arValue)
{
    unsigned int result = 0xFFFFFFFF;
    for (unsigned int i = 0; i < arArray.size; i++) {
        if (result != 0xFFFFFFFF) break;
        if (arArray.data[i].a == arValue.a && arArray.data[i].b == arValue.b) result = i;
    }
    unsigned int r = result;
    if (r == 0xFFFFFFFF) r = arArray.FUN_140783b90(arValue);
    return r;
}
}   // namespace f4m_1410bb6b0

// @f4 0x1410bb720
namespace f4m_1410bb720 {
// addr: 0x1410bb720
// src: PC_PDB_2019 0x1410bb720
// src: public symbol name, PC_PDB_2019 0x1410bb720

struct BSFastNavmeshEdgeHandle_1410bb720
{
    unsigned long long a;
    unsigned short b;
    unsigned short pad[7];
};

struct BSScrapArrayAllocator_1410bb720
{
    void* allocator;
    BSFastNavmeshEdgeHandle_1410bb720* data;
    unsigned int cap;
    unsigned int pad;
};

struct BSTArray_1410bb720 : public BSScrapArrayAllocator_1410bb720
{
    unsigned int size;
    unsigned int FUN_140783b90(const BSFastNavmeshEdgeHandle_1410bb720& v);
};

unsigned int FUN_1410bb720(BSTArray_1410bb720& arArray, const BSFastNavmeshEdgeHandle_1410bb720& arValue)
{
    unsigned int result = 0xFFFFFFFF;
    for (unsigned int i = 0; i < arArray.size; i++) {
        if (result != 0xFFFFFFFF) break;
        if (arArray.data[i].a == arValue.a && arArray.data[i].b == arValue.b) result = i;
    }
    unsigned int r = result;
    if (r == 0xFFFFFFFF) r = arArray.FUN_140783b90(arValue);
    return r;
}
}   // namespace f4m_1410bb720

// @f4 0x1410bb790
namespace f4m_1410bb790 {
struct BSFastNavmeshTriHandle {
    uint64_t handle;
    uint16_t index;

    bool operator==(const BSFastNavmeshTriHandle& rhs) const {
        return handle == rhs.handle && index == rhs.index;
    }
};

struct BSFastNavmeshEdgeHandle : public BSFastNavmeshTriHandle {
    int iEdgeIndex;
    int pad14;
};

class BSScrapArrayAllocator {
public:
    void* scrapHeap;
    void* data;
    uint32_t capacity;
    uint32_t pad14;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add(const T& a_value);

    const T& operator[](uint32_t a_index) const {
        return reinterpret_cast<const T*>(this->data)[a_index];
    }
};

typedef struct {
    bool operator()(const BSFastNavmeshEdgeHandle& a, const BSFastNavmeshEdgeHandle& b) const {
        return static_cast<const BSFastNavmeshTriHandle&>(a) == static_cast<const BSFastNavmeshTriHandle&>(b);
    }
} Functor;

template <class T, class Allocator, class Predicate>
inline unsigned int Find(const BSTArray<T, Allocator>& arArray, const T& arValue, const Predicate& arFunctor)
{
    unsigned int index = (unsigned int)-1;
    for (unsigned int i = 0; i < arArray.size && index == (unsigned int)-1; ++i) {
        if (arFunctor(arArray[i], arValue)) {
            index = i;
        }
    }
    return index;
}

// src: PC_PDB_2019 0x1410bb790
template <class T, class Predicate, class Allocator>
unsigned int AddUnique(BSTArray<T, Allocator>& arArray, const T& arValue, const Predicate& arFunctor)
{
    unsigned int index = Find(arArray, arValue, arFunctor);
    if (index == (unsigned int)-1) {
        index = arArray.Add(arValue);
    }
    return index;
}

template unsigned int AddUnique<BSFastNavmeshEdgeHandle, Functor, BSScrapArrayAllocator>(
    BSTArray<BSFastNavmeshEdgeHandle, BSScrapArrayAllocator>& arArray,
    const BSFastNavmeshEdgeHandle& arValue,
    const Functor& arFunctor
);
}   // namespace f4m_1410bb790

// @f4 0x1410bb800
namespace f4m_1410bb800 {
// A point or vector in game space.  src: modding community (Buffout 4 PDB)
class NiPoint3 {
public:
    NiPoint3() {}
    NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}
    NiPoint3& operator=(const NiPoint3& other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }

    NiPoint3 operator+(const NiPoint3& other) const { return NiPoint3(x + other.x, y + other.y, z + other.z); }
    NiPoint3 operator-(const NiPoint3& other) const { return NiPoint3(x - other.x, y - other.y, z - other.z); }
    NiPoint3 operator*(float scale) const { return NiPoint3(x * scale, y * scale, z * scale); }
    NiPoint3& operator+=(const NiPoint3& other)
    {
        x += other.x;
        y += other.y;
        z += other.z;
        return *this;
    }
    NiPoint3& operator*=(float scale)
    {
        x *= scale;
        y *= scale;
        z *= scale;
        return *this;
    }

    float x;
    float y;
    float z;
};

// One navmesh triangle: its three vertex indices and the triangles across its three edges.
struct BSNavmeshTriangle {
    uint16_t vertices[3];
    uint16_t neighbours[3];
    uint32_t flags;
    uint32_t coverFlags;
    uint32_t extraInfo;
};

struct BSNavmeshVertexArray : BSTArrayHeapAllocator, BSTArrayBase {
};

struct BSNavmeshTriangleArray : BSTArrayHeapAllocator, BSTArrayBase {
};

struct BSFastNavmeshEdgeHandle;

// The kind of extra information an edge carries; -1 when it has none.  src: modding community (Buffout 4 PDB)
enum EDGE_EXTRA_INFO_TYPE {
    EDGE_EXTRA_INFO_NONE = -1
};

// A navmesh of one cell.  src: RTTI
class BSNavmesh : public NiRefObject {
public:
    // BSNavmesh::FindExitEdge  // src: modding community (Buffout 4 PDB)
    int FUN_1424b46f0(uint16_t triangle, NiPoint3& from, NiPoint3& to, NiPoint3& exitPoint);
    // BSNavmesh::GetEdgeVertices  // src: modding community (Buffout 4 PDB)
    bool FUN_1424aedf0(uint16_t triangle, int edge, NiPoint3* start, NiPoint3* end);
    // BSNavmesh::ComputeTriangleZForLocation  // src: modding community (Buffout 4 PDB)
    bool FUN_1424b3360(uint16_t triangle, NiPoint3& location, float& z);
    // BSNavmesh::GetEdgeType  // src: modding community (Buffout 4 PDB)
    static EDGE_EXTRA_INFO_TYPE FUN_1424af6b0(BSFastNavmeshEdgeHandle& edge);
    // BSNavmesh::GetMatchingEdge  // src: modding community (Buffout 4 PDB)
    static bool FUN_1424af450(BSFastNavmeshEdgeHandle& edge, BSFastNavmeshEdgeHandle& matchingEdge);

    BSNavmeshVertexArray vertices;
    BSNavmeshTriangleArray triangles;
};

// A triangle of a navmesh.  src: modding community (Buffout 4 PDB)
struct BSFastNavmeshTriHandle {
    BSFastNavmeshTriHandle() {}
    BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle& other) : navmesh(other.navmesh), triangle(other.triangle) {}
    BSFastNavmeshTriHandle& operator=(const BSFastNavmeshTriHandle& other)
    {
        navmesh = other.navmesh;
        triangle = other.triangle;
        return *this;
    }

    BSNavmesh* navmesh;
    uint16_t triangle;
};

// One edge (0-2) of a navmesh triangle.  src: modding community (Buffout 4 PDB)
struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle {
    int edge;
};

// An edge and a point on it.  src: modding community (Buffout 4 PDB)
struct BSFastNavmeshEdgeLocation : BSFastNavmeshEdgeHandle {
    NiPoint3 location;
};

namespace BSNavmeshMath {
// BSNavmeshMath::LineSegmentToLine2DIntersection  // src: modding community (Buffout 4 PDB)
bool FUN_1424c75f0(NiPoint3& segmentStart, NiPoint3& segmentEnd, NiPoint3& lineStart, NiPoint3& lineEnd, float& t);
}

// Finds the matching edge of the neighbouring triangle through the edge handles.  src: modding community (Buffout 4 PDB)
struct FindMatchingEdgeFunctorUseHandles {
    bool operator()(BSFastNavmeshEdgeHandle& edge, BSFastNavmeshEdgeHandle& matchingEdge)
    {
        return BSNavmesh::FUN_1424af450(edge, matchingEdge);
    }
};

namespace CombatNavmeshUtilities {
// Line of sight across the navmesh: blocked by edges of extra-info type 1 or 2.  src: modding community (Buffout 4 PDB)
struct CheckNavmeshLineOfSightFilter {
    bool operator()(BSFastNavmeshEdgeLocation&, BSFastNavmeshEdgeHandle&, EDGE_EXTRA_INFO_TYPE edgeType)
    {
        return edgeType != 1 && edgeType != 2;
    }
};
}

// A ray along a navmesh, from a location on it to a point.  src: modding community (Buffout 4 PDB)
class BSNavmeshRaycast {
public:
    // BSNavmeshRaycast::Cast  // src: modding community (Buffout 4 PDB)
    template <class MatchEdgeFunctor, class TraversalFunctor>
    bool Cast(MatchEdgeFunctor& matchEdge, TraversalFunctor& canTraverse, BSFastNavmeshEdgeLocation& result);

    BSFastNavmeshEdgeLocation* start;
    NiPoint3* end;
};

// How far past an edge the ray steps into the next triangle, as a fraction of the way to its centre.
extern const float DAT_14302e784;

// Walks the ray from triangle to triangle until it reaches the end point, a closed edge, or the step limit; result
// gets the last edge reached (or the end point, with its height on the navmesh, when the walk succeeds).
template <class MatchEdgeFunctor, class TraversalFunctor>
bool BSNavmeshRaycast::Cast(MatchEdgeFunctor& matchEdge, TraversalFunctor& canTraverse, BSFastNavmeshEdgeLocation& result)
{
    bool success = start->navmesh != NULL;
    if (success) {
        NiPoint3 position = start->location;
        NiPoint3 target = *end;
        BSFastNavmeshEdgeLocation current = *start;
        uint32_t steps = 0;
        do {
            current.edge = current.navmesh->FUN_1424b46f0(current.triangle, position, target, current.location);
            if (current.edge == -1) {
                break;
            }
            success = ++steps < 1000;
            if (!success) {
                break;
            }
            EDGE_EXTRA_INFO_TYPE edgeType = BSNavmesh::FUN_1424af6b0(current);
            BSFastNavmeshEdgeHandle next;
            success = matchEdge(current, next) && canTraverse(current, next, edgeType);
            if (!success) {
                break;
            }
            if (edgeType != EDGE_EXTRA_INFO_NONE) {
                NiPoint3 edgeStart;
                NiPoint3 edgeEnd;
                success = next.navmesh->FUN_1424aedf0(next.triangle, next.edge, &edgeStart, &edgeEnd);
                if (!success) {
                    break;
                }
                float t = 0.5f;
                BSNavmeshMath::FUN_1424c75f0(edgeStart, edgeEnd, position, target, t);
                if (t > 1.0f) {
                    t = 1.0f;
                } else if (!(t >= 0.0f)) {
                    t = 0.0f;
                }
                position = edgeStart + (edgeEnd - edgeStart) * t;

                // Step slightly into the new triangle, toward its centre.
                BSNavmeshTriangle& triangle = static_cast<BSNavmeshTriangle*>(next.navmesh->triangles.data)[next.triangle];
                NiPoint3* vertices = static_cast<NiPoint3*>(next.navmesh->vertices.data);
                NiPoint3 centre = vertices[triangle.vertices[0]];
                centre += vertices[triangle.vertices[1]];
                centre += vertices[triangle.vertices[2]];
                centre *= 0.333333f;
                position += (centre - position) * DAT_14302e784;

                // When the end point is behind the edge, the walk ends here.
                NiPoint3 edgeDirection = edgeEnd - edgeStart;
                NiPoint3 toTarget = target - position;
                if (!(toTarget.y * edgeDirection.x - toTarget.x * edgeDirection.y > 0.0f)) {
                    target = position;
                }
            }
            static_cast<BSFastNavmeshEdgeHandle&>(current) = next;
        } while (current.edge != -1);

        result = current;
        if (success) {
            result.edge = -1;
            float z = target.z;
            current.navmesh->FUN_1424b3360(current.triangle, target, z);
            result.location.x = target.x;
            result.location.y = target.y;
            result.location.z = z;
        }
    }
    return success;
}

template bool BSNavmeshRaycast::Cast<FindMatchingEdgeFunctorUseHandles, CombatNavmeshUtilities::CheckNavmeshLineOfSightFilter>(
    FindMatchingEdgeFunctorUseHandles& matchEdge, CombatNavmeshUtilities::CheckNavmeshLineOfSightFilter& canTraverse, BSFastNavmeshEdgeLocation& result);
}   // namespace f4m_1410bb800

// @f4 0x1410bbc60
namespace f4m_1410bbc60 {
// A point or vector in game space.  src: modding community (Buffout 4 PDB)
class NiPoint3 {
public:
    NiPoint3() {}
    NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}
    NiPoint3& operator=(const NiPoint3& other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }

    NiPoint3 operator+(const NiPoint3& other) const { return NiPoint3(x + other.x, y + other.y, z + other.z); }
    NiPoint3 operator-(const NiPoint3& other) const { return NiPoint3(x - other.x, y - other.y, z - other.z); }
    NiPoint3 operator*(float scale) const { return NiPoint3(x * scale, y * scale, z * scale); }
    NiPoint3& operator+=(const NiPoint3& other)
    {
        x += other.x;
        y += other.y;
        z += other.z;
        return *this;
    }
    NiPoint3& operator*=(float scale)
    {
        x *= scale;
        y *= scale;
        z *= scale;
        return *this;
    }

    float x;
    float y;
    float z;
};

// One navmesh triangle: its three vertex indices and the triangles across its three edges.
struct BSNavmeshTriangle {
    uint16_t vertices[3];
    uint16_t neighbours[3];
    uint32_t flags;
    uint32_t coverFlags;
    uint32_t extraInfo;
};

struct BSNavmeshVertexArray : BSTArrayHeapAllocator, BSTArrayBase {
};

struct BSNavmeshTriangleArray : BSTArrayHeapAllocator, BSTArrayBase {
};

struct BSFastNavmeshEdgeHandle;

// The kind of extra information an edge carries; -1 when it has none.  src: modding community (Buffout 4 PDB)
enum EDGE_EXTRA_INFO_TYPE {
    EDGE_EXTRA_INFO_NONE = -1
};

// A navmesh of one cell.  src: RTTI
class BSNavmesh : public NiRefObject {
public:
    // BSNavmesh::FindExitEdge  // src: modding community (Buffout 4 PDB)
    int FUN_1424b46f0(uint16_t triangle, NiPoint3& from, NiPoint3& to, NiPoint3& exitPoint);
    // BSNavmesh::GetEdgeVertices  // src: modding community (Buffout 4 PDB)
    bool FUN_1424aedf0(uint16_t triangle, int edge, NiPoint3* start, NiPoint3* end);
    // BSNavmesh::ComputeTriangleZForLocation  // src: modding community (Buffout 4 PDB)
    bool FUN_1424b3360(uint16_t triangle, NiPoint3& location, float& z);
    // BSNavmesh::GetEdgeType  // src: modding community (Buffout 4 PDB)
    static EDGE_EXTRA_INFO_TYPE FUN_1424af6b0(BSFastNavmeshEdgeHandle& edge);
    // BSNavmesh::GetMatchingEdge  // src: modding community (Buffout 4 PDB)
    static bool FUN_1424af450(BSFastNavmeshEdgeHandle& edge, BSFastNavmeshEdgeHandle& matchingEdge);

    BSNavmeshVertexArray vertices;
    BSNavmeshTriangleArray triangles;
};

// A triangle of a navmesh.  src: modding community (Buffout 4 PDB)
struct BSFastNavmeshTriHandle {
    BSFastNavmeshTriHandle() {}
    BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle& other) : navmesh(other.navmesh), triangle(other.triangle) {}
    BSFastNavmeshTriHandle& operator=(const BSFastNavmeshTriHandle& other)
    {
        navmesh = other.navmesh;
        triangle = other.triangle;
        return *this;
    }

    BSNavmesh* navmesh;
    uint16_t triangle;
};

// One edge (0-2) of a navmesh triangle.  src: modding community (Buffout 4 PDB)
struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle {
    int edge;
};

// An edge and a point on it.  src: modding community (Buffout 4 PDB)
struct BSFastNavmeshEdgeLocation : BSFastNavmeshEdgeHandle {
    NiPoint3 location;
};

namespace BSNavmeshMath {
// BSNavmeshMath::LineSegmentToLine2DIntersection  // src: modding community (Buffout 4 PDB)
bool FUN_1424c75f0(NiPoint3& segmentStart, NiPoint3& segmentEnd, NiPoint3& lineStart, NiPoint3& lineEnd, float& t);
}

// Finds the matching edge of the neighbouring triangle through the edge handles.  src: modding community (Buffout 4 PDB)
struct FindMatchingEdgeFunctorUseHandles {
    bool operator()(BSFastNavmeshEdgeHandle& edge, BSFastNavmeshEdgeHandle& matchingEdge)
    {
        return BSNavmesh::FUN_1424af450(edge, matchingEdge);
    }
};

namespace CombatNavmeshUtilities {
// Line of sight for combat pathing: blocked by edges of extra-info type 1.  src: modding community (Buffout 4 PDB)
struct CheckPathingLineOfSightFilter {
    bool operator()(BSFastNavmeshEdgeLocation&, BSFastNavmeshEdgeHandle&, EDGE_EXTRA_INFO_TYPE edgeType)
    {
        return edgeType != 1;
    }
};
}

// A ray along a navmesh, from a location on it to a point.  src: modding community (Buffout 4 PDB)
class BSNavmeshRaycast {
public:
    // BSNavmeshRaycast::Cast  // src: modding community (Buffout 4 PDB)
    template <class MatchEdgeFunctor, class TraversalFunctor>
    bool Cast(MatchEdgeFunctor& matchEdge, TraversalFunctor& canTraverse, BSFastNavmeshEdgeLocation& result);

    BSFastNavmeshEdgeLocation* start;
    NiPoint3* end;
};

// How far past an edge the ray steps into the next triangle, as a fraction of the way to its centre.
extern const float DAT_14302e784;

// Walks the ray from triangle to triangle until it reaches the end point, a closed edge, or the step limit; result
// gets the last edge reached (or the end point, with its height on the navmesh, when the walk succeeds).
template <class MatchEdgeFunctor, class TraversalFunctor>
bool BSNavmeshRaycast::Cast(MatchEdgeFunctor& matchEdge, TraversalFunctor& canTraverse, BSFastNavmeshEdgeLocation& result)
{
    bool success = start->navmesh != NULL;
    if (success) {
        NiPoint3 position = start->location;
        NiPoint3 target = *end;
        BSFastNavmeshEdgeLocation current = *start;
        uint32_t steps = 0;
        do {
            current.edge = current.navmesh->FUN_1424b46f0(current.triangle, position, target, current.location);
            if (current.edge == -1) {
                break;
            }
            success = ++steps < 1000;
            if (!success) {
                break;
            }
            EDGE_EXTRA_INFO_TYPE edgeType = BSNavmesh::FUN_1424af6b0(current);
            BSFastNavmeshEdgeHandle next;
            success = matchEdge(current, next) && canTraverse(current, next, edgeType);
            if (!success) {
                break;
            }
            if (edgeType != EDGE_EXTRA_INFO_NONE) {
                NiPoint3 edgeStart;
                NiPoint3 edgeEnd;
                success = next.navmesh->FUN_1424aedf0(next.triangle, next.edge, &edgeStart, &edgeEnd);
                if (!success) {
                    break;
                }
                float t = 0.5f;
                BSNavmeshMath::FUN_1424c75f0(edgeStart, edgeEnd, position, target, t);
                if (t > 1.0f) {
                    t = 1.0f;
                } else if (!(t >= 0.0f)) {
                    t = 0.0f;
                }
                position = edgeStart + (edgeEnd - edgeStart) * t;

                // Step slightly into the new triangle, toward its centre.
                BSNavmeshTriangle& triangle = static_cast<BSNavmeshTriangle*>(next.navmesh->triangles.data)[next.triangle];
                NiPoint3* vertices = static_cast<NiPoint3*>(next.navmesh->vertices.data);
                NiPoint3 centre = vertices[triangle.vertices[0]];
                centre += vertices[triangle.vertices[1]];
                centre += vertices[triangle.vertices[2]];
                centre *= 0.333333f;
                position += (centre - position) * DAT_14302e784;

                // When the end point is behind the edge, the walk ends here.
                NiPoint3 edgeDirection = edgeEnd - edgeStart;
                NiPoint3 toTarget = target - position;
                if (!(toTarget.y * edgeDirection.x - toTarget.x * edgeDirection.y > 0.0f)) {
                    target = position;
                }
            }
            static_cast<BSFastNavmeshEdgeHandle&>(current) = next;
        } while (current.edge != -1);

        result = current;
        if (success) {
            result.edge = -1;
            float z = target.z;
            current.navmesh->FUN_1424b3360(current.triangle, target, z);
            result.location.x = target.x;
            result.location.y = target.y;
            result.location.z = z;
        }
    }
    return success;
}

template bool BSNavmeshRaycast::Cast<FindMatchingEdgeFunctorUseHandles, CombatNavmeshUtilities::CheckPathingLineOfSightFilter>(
    FindMatchingEdgeFunctorUseHandles& matchEdge, CombatNavmeshUtilities::CheckPathingLineOfSightFilter& canTraverse, BSFastNavmeshEdgeLocation& result);
}   // namespace f4m_1410bbc60
