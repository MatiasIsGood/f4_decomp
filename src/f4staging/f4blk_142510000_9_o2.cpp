// src/f4staging/f4blk_142510000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "NiPoint3.h"
#include "BSTArray.h"

// @f4 0x142519110
namespace f4m_142519110 {
void FUN_142519130(void*, void*, void*);

void FUN_142519110(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_142519130(apArg2, apArg3, apArg3);
}
}   // namespace f4m_142519110

// @f4 0x142519120
namespace f4m_142519120 {
void FUN_142519260(void *first, void *second);

void FUN_142519120(void *, void *first, void *second) {
  FUN_142519260(first, second);
}
}   // namespace f4m_142519120

// @f4 0x142519260
namespace f4m_142519260 {
struct Sample_142519260
{
    float weight;
    float x;
    float y;
    float z;
};

struct Vec3_142519260
{
    float x;
    float y;
    float z;
};

class Iter_142519260
{
public:
    virtual void Dummy00();
    virtual bool First(Sample_142519260* out);
    virtual bool Next(Sample_142519260* out);

    bool FUN_142519260(Vec3_142519260* best);
};

// Finds the sample with the largest weight; returns whether that weight is positive.
bool Iter_142519260::FUN_142519260(Vec3_142519260* best)
{
    Sample_142519260 s;
    s.weight = 0.0f;
    bool result = false;
    if (First(&s)) {
        float bestWeight = s.weight;
        best->x = s.x;
        best->y = s.y;
        best->z = s.z;
        while (Next(&s)) {
            if (s.weight > bestWeight) {
                bestWeight = s.weight;
                best->x = s.x;
                best->y = s.y;
                best->z = s.z;
            }
        }
        result = bestWeight > 0.0f;
    }
    return result;
}
}   // namespace f4m_142519260

// @f4 0x142519340
namespace f4m_142519340 {
class NullMovementSelectIdleResult;

void FUN_142519340(NullMovementSelectIdleResult*)
{
}
}   // namespace f4m_142519340

// @f4 0x142519350
namespace f4m_142519350 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

void FUN_142519350(RefCounted* apObject)
{
	if (apObject && _InterlockedDecrement(&apObject->iRefCount) == 0)
		apObject->Dtor(1);
}
}   // namespace f4m_142519350

// @f4 0x142519370
namespace f4m_142519370 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

void FUN_142519370(RefCounted* apObject)
{
	if (apObject && _InterlockedDecrement(&apObject->iRefCount) == 0)
		apObject->Dtor(1);
}
}   // namespace f4m_142519370

// @f4 0x142519390
namespace f4m_142519390 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

void FUN_142519390(RefCounted* apObject)
{
	if (apObject && _InterlockedDecrement(&apObject->iRefCount) == 0)
		apObject->Dtor(1);
}
}   // namespace f4m_142519390

// @f4 0x1425193b0
namespace f4m_1425193b0 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

void FUN_1425193b0(RefCounted* apObject)
{
	if (apObject && _InterlockedDecrement(&apObject->iRefCount) == 0)
		apObject->Dtor(1);
}
}   // namespace f4m_1425193b0

// @f4 0x1425193d0
namespace f4m_1425193d0 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

void FUN_1425193d0(RefCounted* apObject)
{
	if (apObject && _InterlockedDecrement(&apObject->iRefCount) == 0)
		apObject->Dtor(1);
}
}   // namespace f4m_1425193d0

// @f4 0x142519600
namespace f4m_142519600 {
// The object the values are sent to.  src: reasoned name
struct ValueSink
{
    virtual void m_vfunc00();
    virtual void m_vfunc08(float value);
    virtual void m_vfunc10();
    virtual void m_vfunc18();
    virtual void m_vfunc20(int32_t value);
};

// The object holding the values.  src: reasoned name
struct ValueSource
{
    float m_afValues[8];  // 0x00
    int32_t m_uField20;   // 0x20
};

// src: reasoned name — sends the eight values and the trailing count.
void FUN_142519600(ValueSource* self, ValueSink* sink)
{
    sink->m_vfunc08(self->m_afValues[0]);
    sink->m_vfunc08(self->m_afValues[1]);
    sink->m_vfunc08(self->m_afValues[2]);
    sink->m_vfunc08(self->m_afValues[3]);
    sink->m_vfunc08(self->m_afValues[4]);
    sink->m_vfunc08(self->m_afValues[5]);
    sink->m_vfunc08(self->m_afValues[6]);
    sink->m_vfunc08(self->m_afValues[7]);
    sink->m_vfunc20(self->m_uField20);
}
}   // namespace f4m_142519600

// @f4 0x1425196a0
namespace f4m_1425196a0 {
// src: PC_PDB_2019 0x1425196a0
// BSPathingAvoidNode::Read: reads the node's two points, radius, cost and type from a pathing stream.

class BSPathingStreamRead
{
public:
    virtual ~BSPathingStreamRead();
    virtual void ReadFloat(float& arValue);
    virtual void v02();
    virtual void v03();
    virtual void ReadUInt32(unsigned int& arValue);
};

inline void ReadPoint(BSPathingStreamRead& arStream, NiPoint3& arPoint)
{
    arStream.ReadFloat(arPoint.x);
    arStream.ReadFloat(arPoint.y);
    arStream.ReadFloat(arPoint.z);
}

class BSPathingAvoidNode
{
public:
    enum AVOID_NODE_TYPE
    {
        AVOID_SPHERE = 0
    };

    void Read(BSPathingStreamRead& arStream);

    NiPoint3 Point1;
    NiPoint3 Point2;
    float fRadius;
    float fCost;
    AVOID_NODE_TYPE eType;
};

void BSPathingAvoidNode::Read(BSPathingStreamRead& arStream)
{
    ReadPoint(arStream, Point1);
    ReadPoint(arStream, Point2);
    arStream.ReadFloat(fRadius);
    arStream.ReadFloat(fCost);
    unsigned int uiType;
    arStream.ReadUInt32(uiType);
    eType = (AVOID_NODE_TYPE)uiType;
}
}   // namespace f4m_1425196a0

// @f4 0x142519750
namespace f4m_142519750 {
// src: PC_PDB_2019 0x142519750
// BSPathingAvoidNodeArray::GetCostForPoint (BSPathfinding/BSPathingAvoidNode.cpp): the avoidance cost of a point
// is the sum of the costs every avoid node in the array gives it.

// src: PC_PDB_2019 (BSPathingAvoidNode, 0x24 bytes; reduced)
class BSPathingAvoidNode
{
public:
    float GetCostForPoint(const NiPoint3& arPoint) const;

    NiPoint3 Center;           // 00
    char unk0C[0x24 - 0x0C];
};

// src: PC_PDB_2019 (BSTArrayRefCounted<T, Allocator>: a BSTArray with a reference count; reduced)
template <class T, class Allocator>
class BSTArrayRefCounted : public Allocator, public BSTArrayBase
{
public:
    uint32_t GetSize() const { return size; }
    const T& operator[](uint32_t index) const { return ((const T*)data)[index]; }
    const T* begin() const { return (const T*)data; }
    const T* end() const { return (const T*)data + size; }
};

class BSPathingAvoidNodeArray : public BSTArrayRefCounted<BSPathingAvoidNode, BSTArrayHeapAllocator>
{
public:
    float GetCostForPoint(const NiPoint3& arPoint) const;
};

float BSPathingAvoidNodeArray::GetCostForPoint(const NiPoint3& arPoint) const
{
    float fCost = 0.0f;
    uint32_t uiCount = GetSize();
    if (uiCount == 0)
        return fCost;
    const BSPathingAvoidNode* pNodes = begin();
    for (uint32_t i = 0; i < uiCount; ++i)
        fCost += pNodes[i].GetCostForPoint(arPoint);
    return fCost;
}
}   // namespace f4m_142519750

// @f4 0x142519b10
namespace f4m_142519b10 {
struct AvoidNodePoint
{
    AvoidNodePoint& operator=(const AvoidNodePoint& arOther)
    {
        x = arOther.x;
        y = arOther.y;
        z = arOther.z;
        return *this;
    }

    float x;
    float y;
    float z;
};

class BSPathingAvoidNode
{
public:
    AvoidNodePoint kPointA;
    AvoidNodePoint kPointB;
    float unk18;
    float unk1C;
    uint32_t unk20;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    struct const_iterator {
        const_iterator(const T* apCurrent) : pCurrent(apCurrent) {}
        const T& operator*() const { return *pCurrent; }
        const_iterator& operator++()
        {
            ++pCurrent;
            return *this;
        }
        bool operator!=(const const_iterator& arOther) const { return pCurrent != arOther.pCurrent; }
        const T* pCurrent;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data) + size); }
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(Allocator::data)[auiIndex]; }

    uint32_t Add(const T& arItem);
    bool SetSize(uint32_t auiSize);

    template <class T2, class Allocator2>
    bool CopyTo(BSTArray<T2, Allocator2>& arDestArray) const;
};

// src: PC_PDB_2019 0x142519b10
template <>
template <>
bool BSTArray<BSPathingAvoidNode, BSTArrayHeapAllocator>::CopyTo<BSPathingAvoidNode, BSTArrayHeapAllocator>(BSTArray<BSPathingAvoidNode, BSTArrayHeapAllocator>& arDestArray) const
{
    bool bResult = false;
    if (arDestArray.size >= size)
    {
        uint32_t uiIndex = 0;
        for (auto& rItem : *this)
            arDestArray[uiIndex++] = rItem;
        arDestArray.SetSize(size);
        bResult = true;
    }
    else
    {
        const uint32_t uiCapacity = arDestArray.capacity;
        if (uiCapacity >= size || arDestArray.SetAllocSize(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&arDestArray), uiCapacity, size, sizeof(BSPathingAvoidNode)))
        {
            const uint32_t uiDestSize = arDestArray.size;
            uint32_t uiIndex = 0;
            for (auto& rItem : *this)
            {
                if (uiIndex < uiDestSize)
                    arDestArray[uiIndex++] = rItem;
                else
                    arDestArray.Add(rItem);
            }
            bResult = true;
        }
    }
    return bResult;
}
}   // namespace f4m_142519b10

// @f4 0x142519d00
namespace f4m_142519d00 {
// An object; slot 4 writes a 32-bit value and returns a status.
struct Source142519d00 {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void* GetValue(uint32_t* value);
};

// Read the source's value into `*value` (through a local) and pass its status back.
void* FUN_142519d00(Source142519d00* source, uint32_t* value)
{
    uint32_t result;
    void* status = source->GetValue(&result);
    *value = result;
    return status;
}
}   // namespace f4m_142519d00

// @f4 0x142519db0
namespace f4m_142519db0 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_143030f80[];
}

void FUN_142519db0(void* self)
{
    *(void**)self = DAT_143030f80;
}
}   // namespace f4m_142519db0

// @f4 0x142519fe0
namespace f4m_142519fe0 {
class BSNavmesh;
class BSNavmeshInfo;

// src: PC_PDB_2019 (BSFastNavmeshEdgeHandle, 24 bytes: the navmesh first)
struct BSFastNavmeshEdgeHandle
{
    BSNavmesh* pNavmesh;
    char cEdgeData[0x10];
};

// src: PC_PDB_2019 (BSFastNavmeshTriHandle, 16 bytes: the navmesh first)
struct BSFastNavmeshTriHandle
{
    BSNavmesh* pNavmesh;
    char cTriData[0x08];
};

// src: reasoned (a navmesh triangle: its traversal flag index at 0x14)
struct BSNavmeshTriangle
{
    char cTriangleData[0x14];
    uint8_t ucTraversalFlags;   // 0x14
};

// src: PC_PDB_2019 (NavmeshSearchTraversalData, 88 bytes)
struct NavmeshSearchTraversalData
{
    NiPoint3 FromNodeCenter;                   // 0x00
    NiPoint3 ToNodeCenter;                     // 0x0c
    BSFastNavmeshEdgeHandle hFromTriAndEdge;   // 0x18
    BSFastNavmeshTriHandle hToTri;             // 0x30
    BSNavmeshTriangle* pFromTriangle;          // 0x40
    BSNavmeshTriangle* pToTriangle;            // 0x48
    float fCostUpToFromNode;                   // 0x50
};

BSNavmeshInfo* FUN_1424acdf0(BSNavmesh* apNavmesh);   // the navmesh's info

enum EDGE_EXTRA_INFO_TYPE
{
    EDGE_EXTRA_INFO_TYPE_NONE = -1,
    EDGE_EXTRA_INFO_TYPE_PORTAL = 0,
    EDGE_EXTRA_INFO_TYPE_LEDGE_UP = 1,
    EDGE_EXTRA_INFO_TYPE_LEDGE_DOWN = 2,
};

class BSNavmesh
{
public:
    static EDGE_EXTRA_INFO_TYPE GetEdgeType(const BSFastNavmeshEdgeHandle& arEdge);
};

class BSNavmeshFlagFilters
{
public:
    bool CanTraverse(unsigned int auiFromFlags, unsigned int auiToFlags, float& arfInOutCost) const;
};

// The navmesh infos of a high-level path.
class BSNavmeshInfoList
{
public:
    void* pVTable;
    BSNavmeshInfo** pInfos;     // 0x08
    uint64_t uiCapacity;        // 0x10
    uint32_t uiSize;            // 0x18

    bool Contains(const BSNavmeshInfo* apInfo) const
    {
        uint32_t uiIndex = (uint32_t)-1;
        const uint32_t uiCount = uiSize;
        for (uint32_t i = 0; i < uiCount && uiIndex == (uint32_t)-1; ++i)
        {
            if (pInfos[i] == apInfo)
                uiIndex = i;
        }
        return uiIndex != (uint32_t)-1;
    }
};

// src: PC_PDB_2019 (NavmeshSearchHighLevelSolutionFilter, 280 bytes)
class NavmeshSearchHighLevelSolutionFilter
{
public:
    // Leaving a navmesh is allowed only into one on the high-level path.
    bool CanCrossEdge(const NavmeshSearchTraversalData& arTraversalData, float& arfInOutCost)
    {
        bool bAllowed = true;
        if (arTraversalData.hFromTriAndEdge.pNavmesh != arTraversalData.hToTri.pNavmesh)
            bAllowed = pSolution->Contains(FUN_1424acdf0(arTraversalData.hToTri.pNavmesh));
        return bAllowed;
    }

    const BSNavmeshInfoList* pSolution;   // 0x00
    char cFilterData[0x110];
};

// src: PC_PDB_2019 (NavmeshSearchTriangleFlagFilter)
class NavmeshSearchTriangleFlagFilter
{
public:
    bool CanCrossEdge(const NavmeshSearchTraversalData& arTraversalData, float& arfInOutCost) const
    {
        return FlagFilters.CanTraverse(arTraversalData.pFromTriangle->ucTraversalFlags, arTraversalData.pToTriangle->ucTraversalFlags, arfInOutCost);
    }

    BSNavmeshFlagFilters FlagFilters;
    char cFilterData[0x58 - sizeof(BSNavmeshFlagFilters)];
};

// src: PC_PDB_2019 (NavmeshSearchLedgeFilter)
class NavmeshSearchLedgeFilter
{
public:
    // Ledges can only be dropped down, never climbed.
    bool CanCrossEdge(const NavmeshSearchTraversalData& arTraversalData, float& arfInOutCost) const
    {
        switch (BSNavmesh::GetEdgeType(arTraversalData.hFromTriAndEdge))
        {
        case EDGE_EXTRA_INFO_TYPE_NONE:
        case EDGE_EXTRA_INFO_TYPE_PORTAL:
        case EDGE_EXTRA_INFO_TYPE_LEDGE_DOWN:
            return true;
        default:
            return false;
        }
    }

    char cFilterData[0x08];
};

class NavmeshSearchDoorFilter
{
public:
    bool CanCrossEdge(const NavmeshSearchTraversalData& arTraversalData, float& arfInOutCost) const;

    char cFilterData[0x10];
};

class NavmeshSearchBadNodeFilter
{
public:
    bool CanCrossEdge(const NavmeshSearchTraversalData& arTraversalData, float& arfInOutCost);

    char cFilterData[0x10];
};

class NavmeshSearchAvoidNodeFilter
{
public:
    bool CanCrossEdge(const NavmeshSearchTraversalData& arTraversalData, float& arfInOutCost);

    char cFilterData[0x08];
};

class NavmeshSearchEdgeLengthFilter
{
public:
    bool CanCrossEdge(const NavmeshSearchTraversalData& arTraversalData, float& arfInOutCost);

    float fPreferredLength;
};

// src: PC_PDB_2019 (NavmeshSearchDistFromCenterFilter; its fields reasoned: keeps the search within a radius of a point)
class NavmeshSearchDistFromCenterFilter
{
public:
    bool CanCrossEdge(const NavmeshSearchTraversalData& arTraversalData, float& arfInOutCost) const
    {
        bool bInside = true;
        if (fMaxDistanceSquared > 0.0f)
        {
            const float fDX = arTraversalData.ToNodeCenter.x - pCenter->x;
            const float fDY = arTraversalData.ToNodeCenter.y - pCenter->y;
            const float fDZ = arTraversalData.ToNodeCenter.z - pCenter->z;
            bInside = fDX * fDX + fDY * fDY + fDZ * fDZ <= fMaxDistanceSquared;
        }
        return bInside;
    }

    const NiPoint3* pCenter;        // 0x00
    float fMaxDistanceSquared;      // 0x08
};

// src: PC_PDB_2019 (INavmeshSearchFilterSet)
class INavmeshSearchFilterSet
{
public:
    virtual bool CanCrossEdge(const NavmeshSearchTraversalData& arTraversalData, float& arfInOutCost) = 0;
};

// src: PC_PDB_2019 (BSNavmeshSearchFilters, 448 bytes)
class BSNavmeshSearchFilters : public INavmeshSearchFilterSet
{
public:
    virtual bool CanCrossEdge(const NavmeshSearchTraversalData& arTraversalData, float& arfInOutCost);

    NavmeshSearchHighLevelSolutionFilter HighLevelSolutionFilter;   // 0x008
    NavmeshSearchLedgeFilter LedgeFilter;                           // 0x120
    NavmeshSearchDistFromCenterFilter DistFromCenterFilter;         // 0x128
    NavmeshSearchDoorFilter DoorFilter;                             // 0x138
    NavmeshSearchBadNodeFilter BadNodeFilter;                       // 0x148
    NavmeshSearchTriangleFlagFilter TriangleFlagsFilter;            // 0x158
    NavmeshSearchAvoidNodeFilter AvoidNodeFilter;                   // 0x1b0
    NavmeshSearchEdgeLengthFilter EdgeLengthFilter;                 // 0x1b8
};

// src: PC_PDB_2019 0x142519fe0
bool BSNavmeshSearchFilters::CanCrossEdge(const NavmeshSearchTraversalData& arTraversalData, float& arfInOutCost)
{
    return HighLevelSolutionFilter.CanCrossEdge(arTraversalData, arfInOutCost)
        && TriangleFlagsFilter.CanCrossEdge(arTraversalData, arfInOutCost)
        && DistFromCenterFilter.CanCrossEdge(arTraversalData, arfInOutCost)
        && LedgeFilter.CanCrossEdge(arTraversalData, arfInOutCost)
        && DoorFilter.CanCrossEdge(arTraversalData, arfInOutCost)
        && BadNodeFilter.CanCrossEdge(arTraversalData, arfInOutCost)
        && AvoidNodeFilter.CanCrossEdge(arTraversalData, arfInOutCost)
        && EdgeLengthFilter.CanCrossEdge(arTraversalData, arfInOutCost);
}
}   // namespace f4m_142519fe0
