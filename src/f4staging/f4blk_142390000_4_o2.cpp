// src/f4staging/f4blk_142390000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x142394680
namespace f4m_142394680 {
namespace Scaleform {
namespace Render {

typedef uint64_t UPInt;

struct Hairliner
{
    struct PathType
    {
        unsigned start, end;
    };

    struct SrcVertexType
    {
        float x, y;
    };

    struct OutVertexType
    {
        float x, y;
        unsigned alpha;
    };

    struct TriangleType
    {
        unsigned v1, v2, v3;
    };

    struct SrcEdgeType
    {
        unsigned lower, upper;
        float slope;
        SrcEdgeType* next;
    };

    struct MonoChainType
    {
        SrcEdgeType* edge;
        float ySort, xb, xt;
        unsigned flags, prevVertex;
    };

    struct HorizontalEdgeType
    {
        float x1, x2, y;
        unsigned lv, rv;
    };

    template <class T, unsigned Shift>
    struct ArrayPaged
    {
        char reserved[0x20];
        T** Pages;

        T& operator[](UPInt index)
        {
            return Pages[index >> Shift][index & ((1u << Shift) - 1)];
        }
        const T& operator[](UPInt index) const
        {
            return Pages[index >> Shift][index & ((1u << Shift) - 1)];
        }
    };

    char TessBase[8];
    void* pHeap;
    float Epsilon, IntersectionEpsilon, Width;
    char pad0[4];
    ArrayPaged<PathType, 4> Paths;
    ArrayPaged<SrcVertexType, 4> SrcVertices;
    ArrayPaged<OutVertexType, 4> OutVertices;
    ArrayPaged<TriangleType, 4> Triangles;
    unsigned LastVertex;
    char pad1[4];
    ArrayPaged<SrcEdgeType, 4> SrcEdges;
    ArrayPaged<MonoChainType, 4> MonoChains;
    ArrayPaged<MonoChainType*, 4> MonoChainsSorted;
    ArrayPaged<unsigned, 4> Scanbeams;
    ArrayPaged<HorizontalEdgeType, 2> HorizontalEdges;
    unsigned StartHorizontals;
    unsigned NumHorizontals;

    float calcX(const SrcEdgeType* edge, float y) const;
    void emitEdge(HorizontalEdgeType* he, unsigned vertex);
    unsigned processHorizontalEdges(MonoChainType* mc, unsigned vertex, float yb);
};

extern "C" unsigned FUN_1423914d0(Hairliner* self, const Hairliner::SrcVertexType& v);
extern "C" void FUN_142393380(Hairliner* self, unsigned v1, unsigned v2);

inline float Hairliner::calcX(const SrcEdgeType* edge, float y) const
{
    const SrcVertexType& lower = SrcVertices[edge->lower];
    return lower.x + (y - lower.y) * edge->slope;
}

inline void Hairliner::emitEdge(HorizontalEdgeType* he, unsigned vertex)
{
    if (he->rv != ~0U && he->rv != vertex)
        FUN_142393380(this, he->rv, vertex);
    he->rv = vertex;
}

unsigned Hairliner::processHorizontalEdges(MonoChainType* mc, unsigned vertex, float yb) // src: PC_PDB_2019 0x142394680
{
    unsigned i;
    bool xFlag = false;
    float x = 0;
    for (i = 0; i < NumHorizontals; ++i)
    {
        HorizontalEdgeType* he = &HorizontalEdges[StartHorizontals + i];
        if (vertex != ~0U && he->rv == ~0U && he->x1 == OutVertices[vertex].x)
        {
            he->lv = vertex;
            he->rv = vertex;
        }
        else if (vertex != ~0U && he->x2 == OutVertices[vertex].x)
        {
            emitEdge(he, vertex);
            if (he->lv == ~0U) he->lv = vertex;
        }
        else
        {
            if (!xFlag)
            {
                const SrcVertexType& lower = SrcVertices[mc->edge->lower];
                const SrcVertexType& upper = SrcVertices[mc->edge->upper];
                     if (yb == lower.y) x = lower.x;
                else if (yb == upper.y) x = upper.x;
                else x = calcX(mc->edge, yb);
                xFlag = true;
            }
            if (x == he->x1)
            {
                SrcVertexType v = { x, yb };
                if (vertex == ~0U) vertex = FUN_1423914d0(this, v);
                he->rv = vertex;
            }
            else if (x >= he->x1 && x <= he->x2)
            {
                SrcVertexType v = { x, yb };
                if (vertex == ~0U) vertex = FUN_1423914d0(this, v);
                emitEdge(he, vertex);
                if (he->lv == ~0U) he->lv = vertex;
            }
        }
    }
    return vertex;
}

} } // namespace Scaleform::Render
}   // namespace f4m_142394680

// @f4 0x1423948c0
namespace f4m_1423948c0 {
// src: PC_PDB_2019 0x1423948c0
namespace Scaleform { namespace Render {
template<class T,int Shift,int Increment> class ArrayPaged {
public:
    void* heap;
    size_t size,pageCount,capacity;
    T** pages;
    T& operator[](size_t index) const { return pages[index >> Shift][index & ((1u<<Shift)-1)]; }
};
class Hairliner {
    struct MonoChainType { void* edge; float xb,xt; unsigned flags,position,lastVertex; };
    struct IntersectionType { MonoChainType* chain1; MonoChainType* chain2; float y; };
    char sweepState[0x1d8];
    ArrayPaged<MonoChainType*,4,8> chainsAtBottom;
    ArrayPaged<unsigned,4,16> validChains;
    ArrayPaged<IntersectionType,4,4> intersections;
    void sweepScanbeam(const ArrayPaged<MonoChainType*,4,8>&,float);
    unsigned addEventVertex(const MonoChainType*,float,bool);
    void emitEdge(unsigned,unsigned);
    void Connect(MonoChainType* chain,unsigned vertex) {
        if (chain->lastVertex != ~0u && chain->lastVertex != vertex) emitEdge(chain->lastVertex,vertex);
        chain->lastVertex = vertex;
    }
public: void processInterior(float yb);
};
void Hairliner::processInterior(float yb) {
    sweepScanbeam(chainsAtBottom,yb);
    for (size_t i=0; i<intersections.size; ++i) {
        IntersectionType& hit = intersections[i];
        if (hit.y > yb) {
            unsigned first = addEventVertex(hit.chain1,hit.y,true);
            Connect(hit.chain1,first);
            unsigned second = addEventVertex(hit.chain2,hit.y,true);
            Connect(hit.chain2,second);
        }
    }
}
}}
}   // namespace f4m_1423948c0

// @f4 0x142394ab0
namespace f4m_142394ab0 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_Hairliner.cpp, Hairliner::sweepScanbeam
// src: PC_PDB_2019 0x142394ab0

extern "C" double fabs(double);

namespace Scaleform {

typedef size_t UPInt;
typedef unsigned char UByte;

namespace Render {

typedef float CoordType;
const CoordType MinCoord = -1e30f;

inline float fabsf(float v) { return (float)fabs(v); }

class LinearHeap
{
public:
    void* Alloc(UPInt size);
};

template<class T, unsigned PageSh, unsigned PtrPoolInc> class ArrayPaged
{
public:
    enum PageScale_e
    {
        PageShift = PageSh,
        PageSize  = 1 << PageShift,
        PageMask  = PageSize - 1
    };

    typedef T ValueType;

    void PushBack(const T& val)
    {
        *dataPtr() = val;
        ++Size;
    }

    void Clear() { Size = 0; }

    void CutAt(UPInt size)
    {
        if(size < Size) Size = size;
    }

    UPInt GetSize() const
    {
        return Size;
    }

    const T& operator [] (UPInt i) const
    {
        return Pages[i >> PageShift][i & PageMask];
    }

    T& operator [] (UPInt i)
    {
        return Pages[i >> PageShift][i & PageMask];
    }

private:
    ArrayPaged(const ArrayPaged<T,PageSh,PtrPoolInc>& v);
    const ArrayPaged<T,PageSh,PtrPoolInc>& operator = (const ArrayPaged<T,PageSh,PtrPoolInc>& v);

    void FUN_142392110(UPInt nb);

    T* dataPtr()
    {
        UPInt nb = Size >> PageShift;
        if(nb >= NumPages)
        {
            FUN_142392110(nb);
        }
        return Pages[nb] + (Size & PageMask);
    }

    LinearHeap* pHeap;
    UPInt       Size;
    UPInt       NumPages;
    UPInt       MaxPages;
    T**         Pages;
};

}

namespace Render {

class TessBase
{
public:
    virtual ~TessBase();
};

class Hairliner : public TessBase
{
public:
    struct SrcVertexType
    {
        CoordType x, y;
    };

    struct OutVertexType
    {
        CoordType x, y;
        unsigned  alpha;
    };

    struct TriangleType
    {
        unsigned v1, v2, v3;
    };

private:
    enum EdgeFlags_e
    {
        EndChainFlag        = 1 << 0,
        EventFlag           = 1 << 1,
        IntersectionFlag    = 1 << 2
    };

    enum ScanbeamFlags_e
    {
        InsertEdgesFlag = 1,
        RemoveEdgesFlag = 2
    };

    struct PathType
    {
        unsigned    start;
        unsigned    end;
    };

    struct SrcEdgeType
    {
        unsigned     lower;
        unsigned     upper;
        CoordType    slope;
        SrcEdgeType* next;
    };

    struct MonoChainType
    {
        SrcEdgeType* edge;
        CoordType    ySort;
        CoordType    xb;
        CoordType    xt;
        unsigned     flags;
        unsigned     prevVertex;
    };

    struct IntersectionType
    {
        MonoChainType* mc1;
        MonoChainType* mc2;
        CoordType y;
    };

    struct HorizontalEdgeType
    {
        CoordType x1;
        CoordType x2;
        CoordType y;
        unsigned  lv;
        unsigned  rv;
    };

    struct FanEdgeType
    {
        enum { Visited = 0x80000000U };
        unsigned node1, node2;
        CoordType slope;
    };

    typedef ArrayPaged<MonoChainType*, 4, 8>   ChainPtrArray;
    typedef ArrayPaged<SrcVertexType, 4, 16>   SrcVertexArray;

    struct CmpScanbeams
    {
        const SrcVertexArray& Ver;
        CmpScanbeams(const SrcVertexArray& v):Ver(v){}
        bool operator() (unsigned a, unsigned b) const
        {
            return Ver[a].y < Ver[b].y;
        }
    private: void operator=(CmpScanbeams&);
    };

    unsigned FUN_1423915a0(const MonoChainType* mc, CoordType yb, bool enforce);
    unsigned FUN_142394680(MonoChainType* mc, unsigned vertex, CoordType yb);
    void FUN_142393380(unsigned v1, unsigned v2);

    unsigned addEventVertex(const SrcVertexType& v1)
    {
        if(v1.y != LastY || v1.x != LastX)
        {
            LastX = v1.x;
            LastY = v1.y;
            OutVertexType v2 = { v1.x, v1.y, 1 };
            OutVertices.PushBack(v2);
        }
        return (unsigned)OutVertices.GetSize() - 1;
    }
    unsigned addEventVertex(const MonoChainType* mc, CoordType yb, bool enforce)
    {
        return FUN_1423915a0(mc, yb, enforce);
    }
    unsigned processHorizontalEdges(MonoChainType* mc, unsigned vertex, CoordType yb)
    {
        return FUN_142394680(mc, vertex, yb);
    }
    void emitEdge(unsigned v1, unsigned v2) { FUN_142393380(v1, v2); }
    void emitEdge(MonoChainType* mc, unsigned vertex)
    {
        if(mc->prevVertex != ~0U && mc->prevVertex != vertex)
        {
            emitEdge(mc->prevVertex, vertex);
        }
        mc->prevVertex = vertex;
    }

public:
    void sweepScanbeam(const ChainPtrArray& aet, CoordType yb);

private:
    LinearHeap*                             pHeap;
    CoordType                               Epsilon;
    CoordType                               IntersectionEpsilon;
    CoordType                               Width;

    ArrayPaged<PathType, 4, 4>              Paths;
    SrcVertexArray                          SrcVertices;
    ArrayPaged<OutVertexType, 4, 16>        OutVertices;
    ArrayPaged<TriangleType, 4, 16>         Triangles;
    unsigned                                LastVertex;
    ArrayPaged<SrcEdgeType, 4, 16>          SrcEdges;
    ArrayPaged<MonoChainType, 4, 8>         MonoChains;
    ChainPtrArray                           MonoChainsSorted;
    ArrayPaged<unsigned, 4, 16>             Scanbeams;
    ArrayPaged<HorizontalEdgeType, 2, 4>    HorizontalEdges;
    unsigned                                StartHorizontals;
    unsigned                                NumHorizontals;
    CoordType                               LastX;
    CoordType                               LastY;
    CoordType                               MinX;
    CoordType                               MinY;
    CoordType                               MaxX;
    CoordType                               MaxY;

    ChainPtrArray                           ActiveChains;
    ChainPtrArray                           ChainsAtBottom;
    ArrayPaged<unsigned, 4, 16>             ValidChains;
    ArrayPaged<IntersectionType, 4, 4>      Intersections;
    ArrayPaged<unsigned, 4, 16>             ContourNodes;
    ArrayPaged<FanEdgeType, 4, 16>          FanEdges;
};

void Hairliner::sweepScanbeam(const ChainPtrArray& aet, CoordType yb)
{
    UPInt i;
    for(i = 0; i < aet.GetSize(); ++i)
    {
        MonoChainType* mc = aet[i];
        unsigned thisVertex = addEventVertex(mc, yb, (mc->flags & EndChainFlag) != 0);
        if(NumHorizontals)
        {
            thisVertex = processHorizontalEdges(mc, thisVertex, yb);
        }
        if(thisVertex != ~0U) emitEdge(mc, thisVertex);
    }
    for(i = 0; i < NumHorizontals; ++i)
    {
        HorizontalEdgeType* he = &HorizontalEdges[StartHorizontals + i];
        if(he->lv != ~0U)
        {
            const OutVertexType& v = OutVertices[he->lv];
            if(v.x != he->x1)
            {
                SrcVertexType v = { he->x1, yb };
                emitEdge(he->lv, addEventVertex(v));
            }
        }
        if(he->rv != ~0U)
        {
            const OutVertexType& v = OutVertices[he->rv];
            if(v.x != he->x2)
            {
                SrcVertexType v = { he->x2, yb };
                emitEdge(he->rv, addEventVertex(v));
            }
        }
        if(he->lv == ~0U && he->rv == ~0U)
        {
            SrcVertexType v1 = { he->x1, yb };
            SrcVertexType v2 = { he->x2, yb };
            emitEdge(addEventVertex(v1), addEventVertex(v2));
        }
    }
}

}}
}   // namespace f4m_142394ab0

// @f4 0x142394ef0
namespace f4m_142394ef0 {
// Queries the object's two virtual extents and forwards them, with the squared scaled radius of the shape and the
// caller's values, to the full routine.

struct ScaledShape
{
	uint32_t unk00;  // 00
	float radius;    // 04
};

class ExtentSource
{
public:
	virtual void Unk00();
	virtual void Unk08();
	virtual float GetFirstExtent();
	virtual float GetSecondExtent();

	void FUN_142394ef0(const ScaledShape* a_shape, float a_value0, float a_value1, float a_value2, float a_value3,
		float a_value4, float a_value5);
	void FUN_142394fc0(float a_radiusSquared, float a_firstExtent, float a_secondExtent, float a_value0,
		float a_value1, float a_value2, float a_value3, float a_value4, float a_value5, int32_t a_mode);
};

void ExtentSource::FUN_142394ef0(const ScaledShape* a_shape, float a_value0, float a_value1, float a_value2,
	float a_value3, float a_value4, float a_value5)
{
	float firstExtent = GetFirstExtent();
	float secondExtent = GetSecondExtent();
	float scaledRadius = a_shape->radius * 0.25f;
	FUN_142394fc0(scaledRadius * scaledRadius, firstExtent, secondExtent, a_value0, a_value1, a_value2, a_value3,
		a_value4, a_value5, 0);
}
}   // namespace f4m_142394ef0

// @f4 0x142394fc0
namespace f4m_142394fc0 {
namespace Scaleform {
namespace Render {

class TessBase {
public:
    virtual ~TessBase();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void AddVertex(float x, float y);
};

const int CurveRecursionLimit = 12;
const float CurveCollinearityEpsilon = 1e-10f;
const float CurveAngleTolerance = 0.25f;
const float Pi = 3.14159265f;

inline float CalcSqDistance(float x1, float y1, float x2, float y2) {
    float dx = x2 - x1;
    float dy = y2 - y1;
    return dx * dx + dy * dy;
}

void TessellateCubicRecursively(TessBase* con, float toleranceSq, float x1, float y1, float x2, float y2, float x3,
                                float y3, float x4, float y4, int level);

// Subdivides a cubic Bezier curve until each piece is flat enough, adding the end points to the tessellator.
// src: PC_PDB_2019 0x142394fc0
void TessellateCubicRecursively(TessBase* con, float toleranceSq, float x1, float y1, float x2, float y2, float x3,
                                float y3, float x4, float y4, int level) {
    if (level > CurveRecursionLimit) {
        return;
    }

    // The mid-points of the line segments.
    float x12 = (x1 + x2) / 2;
    float y12 = (y1 + y2) / 2;
    float x23 = (x2 + x3) / 2;
    float y23 = (y2 + y3) / 2;
    float x34 = (x3 + x4) / 2;
    float y34 = (y3 + y4) / 2;
    float x123 = (x12 + x23) / 2;
    float y123 = (y12 + y23) / 2;
    float x234 = (x23 + x34) / 2;
    float y234 = (y23 + y34) / 2;
    float x1234 = (x123 + x234) / 2;
    float y1234 = (y123 + y234) / 2;

    // Try to approximate the whole curve by a single straight line.
    float dx = x4 - x1;
    float dy = y4 - y1;

    float d2 = fabs(((x2 - x4) * dy - (y2 - y4) * dx));
    float d3 = fabs(((x3 - x4) * dy - (y3 - y4) * dx));
    float da1, da2, k;

    switch ((int(d2 > CurveCollinearityEpsilon) << 1) + int(d3 > CurveCollinearityEpsilon)) {
    case 0:
        // All collinear, or p1 == p4.
        k = dx * dx + dy * dy;
        if (k == 0) {
            d2 = CalcSqDistance(x1, y1, x2, y2);
            d3 = CalcSqDistance(x4, y4, x3, y3);
        } else {
            k = 1 / k;
            da1 = x2 - x1;
            da2 = y2 - y1;
            d2 = k * (da1 * dx + da2 * dy);
            da1 = x3 - x1;
            da2 = y3 - y1;
            d3 = k * (da1 * dx + da2 * dy);
            if (d2 > 0 && d2 < 1 && d3 > 0 && d3 < 1) {
                // Simple collinear case, 1---2---3---4.
                con->AddVertex(x4, y4);
                return;
            }
            if (d2 <= 0) {
                d2 = CalcSqDistance(x2, y2, x1, y1);
            } else if (d2 >= 1) {
                d2 = CalcSqDistance(x2, y2, x4, y4);
            } else {
                d2 = CalcSqDistance(x2, y2, x1 + d2 * dx, y1 + d2 * dy);
            }
            if (d3 <= 0) {
                d3 = CalcSqDistance(x3, y3, x1, y1);
            } else if (d3 >= 1) {
                d3 = CalcSqDistance(x3, y3, x4, y4);
            } else {
                d3 = CalcSqDistance(x3, y3, x1 + d3 * dx, y1 + d3 * dy);
            }
        }
        if (d2 < toleranceSq || d3 < toleranceSq) {
            con->AddVertex(x4, y4);
            return;
        }
        break;

    case 1:
        // p1, p2 and p4 are collinear, p3 is significant.
        if (d3 * d3 <= toleranceSq * (dx * dx + dy * dy)) {
            da1 = fabs(atan2(y4 - y3, x4 - x3) - atan2(y3 - y2, x3 - x2));
            if (da1 >= Pi) {
                da1 = 2 * Pi - da1;
            }
            if (da1 < CurveAngleTolerance) {
                con->AddVertex(x4, y4);
                return;
            }
        }
        break;

    case 2:
        // p1, p3 and p4 are collinear, p2 is significant.
        if (d2 * d2 <= toleranceSq * (dx * dx + dy * dy)) {
            da1 = fabs(atan2(y3 - y2, x3 - x2) - atan2(y2 - y1, x2 - x1));
            if (da1 >= Pi) {
                da1 = 2 * Pi - da1;
            }
            if (da1 < CurveAngleTolerance) {
                con->AddVertex(x4, y4);
                return;
            }
        }
        break;

    case 3:
        // The regular case.
        if ((d2 + d3) * (d2 + d3) <= toleranceSq * (dx * dx + dy * dy)) {
            k = atan2(y3 - y2, x3 - x2);
            da1 = fabs(k - atan2(y2 - y1, x2 - x1));
            da2 = fabs(atan2(y4 - y3, x4 - x3) - k);
            if (da1 >= Pi) {
                da1 = 2 * Pi - da1;
            }
            if (da2 >= Pi) {
                da2 = 2 * Pi - da2;
            }
            if (da1 + da2 < CurveAngleTolerance) {
                con->AddVertex(x4, y4);
                return;
            }
        }
        break;
    }

    // Continue the subdivision.
    TessellateCubicRecursively(con, toleranceSq, x1, y1, x12, y12, x123, y123, x1234, y1234, level + 1);
    TessellateCubicRecursively(con, toleranceSq, x1234, y1234, x234, y234, x34, y34, x4, y4, level + 1);
}

}  // namespace Render
}  // namespace Scaleform
}   // namespace f4m_142394fc0
