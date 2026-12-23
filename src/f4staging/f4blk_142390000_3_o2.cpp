// src/f4staging/f4blk_142390000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142393380
namespace f4m_142393380 {
// src: PC_PDB_2019 0x142393380 (function name, parameter names)
// src: PDB 1.10.155 (class, struct and member names, template arguments and layouts of the stand-in types; the gaps are named by offset)
namespace Scaleform
{
    namespace Render
    {
        typedef float CoordType;

        // src: PDB 1.10.155 (class, the linear heap the paged arrays take their pages from; not used here)
        class LinearHeap;

        namespace Math2D
        {
            // src: PDB 1.10.155 (function, the slope ratio of a segment: a value in [-0.5, 0.5) that grows with the segment's angle)
            inline CoordType SlopeRatio(CoordType x1, CoordType y1, CoordType x2, CoordType y2)
            {
                CoordType bx = x2 - x1;
                CoordType by = y2 - y1;
                CoordType den = ((CoordType)(bx * bx + by * by) * 2);
                if (den == 0)
                {
                    return 0;
                }
                CoordType a = (bx * bx) / den;
                if (bx < 0)
                {
                    a = -a;
                }
                if (by > 0)
                {
                    a = 1 - a;
                }
                return a - 0.5f;
            }

            template <class First, class Second>
            inline CoordType SlopeRatio(const First& v1, const Second& v2)
            {
                return SlopeRatio(v1.x, v1.y, v2.x, v2.y);
            }
        }

        // src: PDB 1.10.155 (class template, an array of fixed-size pages; the page allocation stays in the library)
        template <class ElemT, unsigned PageBits, unsigned PoolStep>
        class ArrayPaged
        {
        public:
            enum PageScale_e
            {
                PageShift = PageBits,
                PageSize = 1 << PageShift,
                PageMask = PageSize - 1
            };

            void PushBack(const ElemT& val)
            {
                *dataPtr() = val;
                ++Size;
            }

            ElemT& operator[](size_t i) { return Pages[i >> PageShift][i & PageMask]; }

        private:
            void allocPage(size_t nb);

            ElemT* dataPtr()
            {
                size_t nb = Size >> PageShift;
                if (nb >= NumPages)
                {
                    allocPage(nb);
                }
                return Pages[nb] + (Size & PageMask);
            }

            LinearHeap* pHeap;
            size_t Size;
            size_t NumPages;
            size_t MaxPages;
            ElemT** Pages;
        };

        // src: PDB 1.10.155 (class Hairliner: the output vertices at +0x70 and the fan edges at +0x278; the rest is named by offset)
        class Hairliner
        {
        public:
            // src: PDB 1.10.155 (struct)
            struct OutVertexType
            {
                CoordType x, y;
                unsigned alpha;
            };

            // src: PDB 1.10.155 (struct)
            struct FanEdgeType
            {
                unsigned node1, node2;
                CoordType slope;
            };

        private:
            void emitEdge(unsigned v1, unsigned v2);

            unsigned char unknown000[0x70];
            ArrayPaged<OutVertexType, 4, 16> OutVertices;
            unsigned char unknown098[0x278 - 0x70 - sizeof(ArrayPaged<OutVertexType, 4, 16>)];
            ArrayPaged<FanEdgeType, 4, 16> FanEdges;
        };

        void Hairliner::emitEdge(unsigned v1, unsigned v2)
        {
            FanEdgeType e;
            e.node1 = v1;
            e.node2 = v2;
            e.slope = Math2D::SlopeRatio(OutVertices[v1], OutVertices[v2]);
            FanEdges.PushBack(e);

            e.node1 = v2;
            e.node2 = v1;
            e.slope -= 1;
            if (e.slope < -1.0f)
            {
                e.slope += 2.0f;
            }
            FanEdges.PushBack(e);
        }
    }
}
}   // namespace f4m_142393380

// @f4 0x142393530
namespace f4m_142393530 {
struct Arg1;

struct Arg1
{
	char pad00[0x10];
	unsigned int u10;
};

void FUN_142393380(unsigned __int64, unsigned int);

void FUN_142393530(unsigned __int64 auiArg0, Arg1* apArg1, unsigned int auiArg2)
{
	unsigned int v0 = apArg1->u10;
	if (v0 != 0xffffffff)
	{
	if (v0 != (unsigned int)auiArg2)
	{
	FUN_142393380(auiArg0, v0);
	}
	}
	apArg1->u10 = (unsigned int)auiArg2;
}
}   // namespace f4m_142393530

// @f4 0x142393560
namespace f4m_142393560 {
struct Arg1;

struct Arg1
{
	char pad00[0x18];
	unsigned int u18;
};

void FUN_142393380(unsigned __int64, unsigned int);

void FUN_142393560(unsigned __int64 auiArg0, Arg1* apArg1, unsigned int auiArg2)
{
	unsigned int v0 = apArg1->u18;
	if (v0 != 0xffffffff)
	{
	if (v0 != (unsigned int)auiArg2)
	{
	FUN_142393380(auiArg0, v0);
	}
	}
	apArg1->u18 = (unsigned int)auiArg2;
}
}   // namespace f4m_142393560

// @f4 0x142393670
namespace f4m_142393670 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_Hairliner.cpp, Hairliner::generateContourAA
// src: PC_PDB_2019 0x142393670

namespace Scaleform {

typedef size_t UPInt;
typedef ptrdiff_t SPInt;

namespace Render {

typedef float CoordType;
const CoordType MinCoord = -1e30f;

class LinearHeap;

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

    void Clear() { Size = 0; }

    void PushBack(const T& val)
    {
        *dataPtr() = val;
        ++Size;
    }

    void PopBack()
    {
        if(Size) --Size;
    }

    UPInt GetSize() const { return Size; }

    const T& operator [] (UPInt i) const { return Pages[i >> PageShift][i & PageMask]; }
    T& operator [] (UPInt i) { return Pages[i >> PageShift][i & PageMask]; }

    const T& Back() const { return (*this)[Size - 1]; }
    T& Back() { return (*this)[Size - 1]; }

private:
    void FUN_142376130(UPInt nb);

    T* dataPtr()
    {
        UPInt nb = Size >> PageShift;
        if(nb >= NumPages)
        {
            FUN_142376130(nb);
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

namespace Alg {

template<class Array, class Value, class Less>
UPInt LowerBoundSliced(const Array& arr, UPInt start, UPInt end, const Value& val, Less less)
{
    SPInt first = (SPInt)start;
    SPInt len   = (SPInt)(end - start);
    SPInt half;
    SPInt middle;

    while(len > 0)
    {
        half = len >> 1;
        middle = first + half;
        if(less(arr[middle], val))
        {
            first = middle + 1;
            len   = len - half - 1;
        }
        else
        {
            len = half;
        }
    }
    return (UPInt)first;
}

template<class Array, class Value, class Less>
UPInt LowerBound(const Array& arr, const Value& val, Less less)
{
    return LowerBoundSliced(arr, 0, arr.GetSize(), val, less);
}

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
    struct OutVertexType
    {
        CoordType x, y;
        unsigned  alpha;
    };

private:
    struct FanEdgeType
    {
        enum { Visited = 0x80000000U };
        unsigned node1, node2;
        CoordType slope;
    };

    static inline bool cmpNode1(const FanEdgeType& a, unsigned b);

    void generateContourAA(unsigned startEdgeIdx);

    LinearHeap*                             pHeap;
    char                                    pad0[112 - 16];
    ArrayPaged<OutVertexType, 4, 16>        OutVertices;
    char                                    pad1[592 - 152];
    ArrayPaged<unsigned, 4, 16>             ContourNodes;
    ArrayPaged<FanEdgeType, 4, 16>          FanEdges;
};

inline bool Hairliner::cmpNode1(const FanEdgeType& a, unsigned b)
{
    return (a.node1 & ~FanEdgeType::Visited) < b;
}

// src: PC_PDB_2019 0x142393670
void Hairliner::generateContourAA(unsigned startEdgeIdx)
{
    FanEdgeType* startEdge = &FanEdges[startEdgeIdx];
    FanEdgeType* edge = startEdge;
    CoordType prevX = MinCoord;
    CoordType prevY = MinCoord;

    ContourNodes.Clear();
    do
    {
        if(edge->node1 & FanEdgeType::Visited)
            break;

        unsigned thisNode = edge->node1 & ~FanEdgeType::Visited;

        const OutVertexType& v = OutVertices[thisNode];
        if(v.x != prevX || v.y != prevY)
        {
            ContourNodes.PushBack(thisNode);
            prevX = v.x;
            prevY = v.y;
        }
        edge->node1 |= FanEdgeType::Visited;

        UPInt startFan = Alg::LowerBound(FanEdges, edge->node2, cmpNode1);
        if(startFan >= FanEdges.GetSize()) break;

        UPInt fanSize = 0;
        while(startFan + fanSize < FanEdges.GetSize())
        {
            const FanEdgeType& e = FanEdges[startFan+fanSize];
            if((e.node1 & ~FanEdgeType::Visited) != edge->node2)
                break;
            ++fanSize;
        }

        if(fanSize == 1)
        {
            edge = &FanEdges[startFan];
        }
        else
        if(fanSize == 2)
        {
            FanEdgeType* e1 = &FanEdges[startFan];
            FanEdgeType* e2 = &FanEdges[startFan+1];
            if(e1->node2 == e2->node2)
            {
                edge = (e1->node1 & FanEdgeType::Visited) ? e2 : e1;
            }
            else
            {
                edge = (e1->node2 == thisNode) ? e2 : e1;
            }
        }
        else
        {
            unsigned i;
            for(i = 0; i < fanSize; ++i)
            {
                const FanEdgeType& e = FanEdges[startFan + i];
                if(e.node2 == thisNode)
                {
                    unsigned j;
                    for(j = 0; j < fanSize; ++j)
                    {
                        ++i;
                        if(i >= fanSize) i = 0;
                        edge = &FanEdges[startFan + i];
                        if(edge == startEdge || (edge->node1 & FanEdgeType::Visited) == 0)
                            break;
                    }
                    break;
                }
            }
        }
    }
    while(edge != startEdge);
    if(ContourNodes.GetSize())
    {
        const OutVertexType& v1 = OutVertices[ContourNodes[0]];
        const OutVertexType& v2 = OutVertices[ContourNodes.Back()];
        if(v1.x == v2.x && v1.y == v2.y)
        {
            ContourNodes.PopBack();
        }
    }
}

}}
}   // namespace f4m_142393670

// @f4 0x1423939c0
namespace f4m_1423939c0 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_Hairliner.cpp, Hairliner::generateTriangles
// src: PC_PDB_2019 0x1423939c0

extern "C" float sqrtf(float);

struct HashTbl_142392390;
void* ReserveSlot_142392390(HashTbl_142392390* t, size_t nb);

namespace Scaleform {

typedef size_t UPInt;

namespace Render {

typedef float CoordType;

class LinearHeap;

namespace Math2D
{
template<class V1, class V2>
inline CoordType Distance(const V1& v1, const V2& v2)
{
    CoordType dx = v2.x - v1.x;
    CoordType dy = v2.y - v1.y;
    return sqrtf(dx*dx + dy*dy);
}
}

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

    UPInt GetSize() const { return Size; }

    const T& operator [] (UPInt i) const { return Pages[i >> PageShift][i & PageMask]; }
    T& operator [] (UPInt i) { return Pages[i >> PageShift][i & PageMask]; }

    const T& Back() const { return (*this)[Size - 1]; }
    T& Back() { return (*this)[Size - 1]; }

private:
    T* dataPtr()
    {
        UPInt nb = Size >> PageShift;
        if(nb >= NumPages)
        {
            ReserveSlot_142392390((HashTbl_142392390*)this, nb);
        }
        return Pages[nb] + (Size & PageMask);
    }

    LinearHeap* pHeap;
    UPInt       Size;
    UPInt       NumPages;
    UPInt       MaxPages;
    T**         Pages;
};

class TessBase
{
public:
    virtual ~TessBase();
};

class Hairliner : public TessBase
{
public:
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
    unsigned addJoin(unsigned refVertex,
                     const OutVertexType& v1, const OutVertexType& v2, const OutVertexType& v3,
                     CoordType len1, CoordType len2, CoordType width);

    void generateTriangles(CoordType width);

    LinearHeap*                             pHeap;
    char                                    pad0[112 - 16];
    ArrayPaged<OutVertexType, 4, 16>        OutVertices;
    ArrayPaged<TriangleType, 4, 16>         Triangles;
    char                                    pad1[592 - 192];
    ArrayPaged<unsigned, 4, 16>             ContourNodes;
};

void Hairliner::generateTriangles(CoordType width)
{
    if(ContourNodes.GetSize() < 2) return;

    TriangleType tri;
    unsigned i;
    unsigned thisRef = ContourNodes.Back();
    const OutVertexType* v1 = &OutVertices[ContourNodes[ContourNodes.GetSize() - 2]];
    const OutVertexType* v2 = &OutVertices[thisRef];
    const OutVertexType* v3;
    CoordType len1 = Math2D::Distance(*v1, *v2);
    CoordType len2;
    unsigned  prevRef  = ~0U;
    unsigned  prevAA   = ~0U;
    unsigned  startRef = ~0U;
    unsigned  startAA  = ~0U;
    for(i = 0; i < ContourNodes.GetSize(); ++i)
    {
        v3   = &OutVertices[ContourNodes[i]];
        len2 = Math2D::Distance(*v2, *v3);
        unsigned nv = addJoin(thisRef, *v1, *v2, *v3, len1, len2, width);
        if(prevRef == ~0U)
        {
            startRef = thisRef;
            startAA  = (unsigned)OutVertices.GetSize() - nv;
        }
        else
        {
            tri.v1 = prevRef;
            tri.v2 = prevAA;
            tri.v3 = (unsigned)OutVertices.GetSize() - nv;
            Triangles.PushBack(tri);
            tri.v1 = prevRef;
            tri.v2 = (unsigned)OutVertices.GetSize() - nv;
            tri.v3 = thisRef;
            Triangles.PushBack(tri);
        }
        v1   = v2;
        v2   = v3;
        len1 = len2;
        prevRef = thisRef;
        thisRef = ContourNodes[i];
        prevAA  = (unsigned)OutVertices.GetSize() - 1;
    }
    if(prevRef != ~0U)
    {
        tri.v1 = prevRef;
        tri.v2 = prevAA;
        tri.v3 = startAA;
        Triangles.PushBack(tri);
        tri.v1 = prevRef;
        tri.v2 = startAA;
        tri.v3 = startRef;
        Triangles.PushBack(tri);
    }
}

}}
}   // namespace f4m_1423939c0

// @f4 0x142393d70
namespace f4m_142393d70 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_Hairliner.cpp, Hairliner::nextScanbeam
// src: PC_PDB_2019 0x142393d70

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

    void allocPage(UPInt nb)
    {
        if(nb >= MaxPages)
        {
            if(Pages)
            {
                T** newPages = (T**)pHeap->Alloc((MaxPages * 2) * sizeof(T*));
                memcpy(newPages, Pages, NumPages * sizeof(T*));
                Pages = newPages;
                MaxPages *= 2;
            }
            else
            {
                Pages = (T**)pHeap->Alloc((MaxPages = PtrPoolInc) * sizeof(T*));
            }
        }
        Pages[nb] = (T*)pHeap->Alloc(PageSize * sizeof(T));
        NumPages++;
    }

    T* dataPtr()
    {
        UPInt nb = Size >> PageShift;
        if(nb >= NumPages)
        {
            allocPage(nb);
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

namespace Alg {
template <typename T> inline void Swap(T &a, T &b) { T temp(a); a = b; b = temp; }
template<class Array, class Less>
void QuickSortSliced(Array& arr, UPInt start, UPInt end, Less less);

template<class Array, class Less>
void QuickSort(Array& arr, Less less)
{
    QuickSortSliced(arr, 0, arr.GetSize(), less);
}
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

    static bool FUN_142392c20(const MonoChainType* a, const MonoChainType* b);
    static bool FUN_142392c10(const HorizontalEdgeType& a, const HorizontalEdgeType& b);

    inline CoordType calcX(const SrcEdgeType* edge, CoordType y) const;
    static inline bool cmpActiveChains(const MonoChainType* a, const MonoChainType* b);

public:
    unsigned nextScanbeam(CoordType yb, CoordType yt, unsigned startMc, unsigned numMc);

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

inline CoordType Hairliner::calcX(const SrcEdgeType* edge, CoordType y) const
{
    const SrcVertexType& lower = SrcVertices[edge->lower];
    return lower.x + (y - lower.y) * edge->slope;
}

inline bool Hairliner::cmpActiveChains(const MonoChainType* a, const MonoChainType* b)
{
    if(a->xb != b->xb) return a->xb < b->xb;
    return a->xt < b->xt;
}

unsigned Hairliner::nextScanbeam(CoordType yb, CoordType yt, unsigned startMc, unsigned numMc)
{
    UPInt i, j;
    MonoChainType* mc;
    const SrcVertexType* lower;
    const SrcVertexType* upper;
    IntersectionType in;
    unsigned retFlags = 0;

    if(numMc) retFlags = InsertEdgesFlag;

    ValidChains.Clear();
    for(i = 0; i < ActiveChains.GetSize(); ++i)
    {
        mc = ActiveChains[i];
        mc->flags &= ~EventFlag;

        if(SrcVertices[mc->edge->upper].y == yb)
        {
            if(mc->edge->next)
            {
                mc->edge = mc->edge->next;
                lower    = &SrcVertices[mc->edge->lower];
                upper    = &SrcVertices[mc->edge->upper];
                mc->xb   = lower->x;
                mc->xt   = (upper->y == yt) ? upper->x : calcX(mc->edge, yt);
                ValidChains.PushBack((unsigned)i);
            }
            else
            {
                mc->xb     = mc->xt;
                mc->flags |= EndChainFlag;
                retFlags  |= RemoveEdgesFlag;
            }
            mc->flags |= EventFlag;
        }
        else
        {
            lower  = &SrcVertices[mc->edge->lower];
            upper  = &SrcVertices[mc->edge->upper];
            mc->xb = mc->xt;
            mc->xt = (upper->y == yt) ? upper->x : calcX(mc->edge, yt);
            ValidChains.PushBack((unsigned)i);
        }
    }

    if (numMc)
    {
        for(i = 0; i < numMc; ++i)
        {
            mc        = MonoChainsSorted[startMc+i];
            lower     = &SrcVertices[mc->edge->lower];
            upper     = &SrcVertices[mc->edge->lower];
            mc->xb    = lower->x;
            mc->flags = EventFlag;
            mc->xt    = (upper->y == yt) ? upper->x : calcX(mc->edge, yt);
            ActiveChains.PushBack(0);
        }

        i = ActiveChains.GetSize();
        j = ActiveChains.GetSize() - numMc;
        while(numMc)
        {
            if (j == 0 || 
                cmpActiveChains(ActiveChains[j-1], MonoChainsSorted[startMc+numMc-1]))
            {
                ActiveChains[--i] = MonoChainsSorted[startMc + (--numMc)];
            }
            else
            {
                ActiveChains[--i] = ActiveChains[--j];
            }
        }
    }

    Intersections.Clear();

    if(retFlags & InsertEdgesFlag)
    {
        ValidChains.Clear();
        for(i = 0; i < ActiveChains.GetSize(); ++i)
        {
            if((ActiveChains[i]->flags & EndChainFlag) == 0) 
            {
                ValidChains.PushBack((unsigned)i);
            }
        }
    }

    CoordType height = yt - yb;
    for(i = 1; i < ValidChains.GetSize(); ++i)
    {
        int j;
        for(j = (int)i - 1; j >= 0; --j)
        {
            in.mc1 = ActiveChains[ValidChains[j  ]];
            in.mc2 = ActiveChains[ValidChains[j+1]];

            if(in.mc1->xt <= in.mc2->xt) break;

            if(Intersections.GetSize() == 0)
            {
                ChainsAtBottom.Clear();
                for (UPInt k = 0; k < ActiveChains.GetSize(); ++k)
                {
                    ChainsAtBottom.PushBack(ActiveChains[k]);
                }
            }

            CoordType nom = in.mc1->xb - in.mc2->xb;
            CoordType den = in.mc2->xt - in.mc2->xb - in.mc1->xt + in.mc1->xb;

            in.y    = (den == 0) ? yb : yb + height * nom / den;
            if(in.y < yb)
            {
                in.y = yb;
            }
            if(in.y > yt)
            {
                in.y = yt;
            }
            Intersections.PushBack(in);
            Alg::Swap(ActiveChains[ValidChains[j  ]], 
                      ActiveChains[ValidChains[j+1]]);
        }
    }

    return retFlags;
}

}}
}   // namespace f4m_142393d70
