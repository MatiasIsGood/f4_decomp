// src/f4staging/f4blk_142380000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x142384160
namespace f4m_142384160 {
namespace Scaleform {
namespace Render {

class LinearHeap;

class TessBase { // src: PC_PDB_2019 0x142384160
public:
    virtual ~TessBase();
};

template <class T>
class ArrayUnsafe { // src: PC_PDB_2019 0x142384160
    LinearHeap* pHeap;
    size_t Size;
    T* Array;
};

template <class T, unsigned PageShift, unsigned PagePool>
class ArrayPaged { // src: PC_PDB_2019 0x142384160
public:
    const T& operator[](size_t index) const
    {
        return Pages[index >> PageShift][index & ((size_t(1) << PageShift) - 1)];
    }

private:
    LinearHeap* pHeap;
    size_t Size;
    size_t NumPages;
    size_t MaxPages;
    T** Pages;
};

struct TessVertex { // src: PC_PDB_2019 0x142384160
    float x;
    float y;
    unsigned Idx;
    uint16_t Styles[2];
    uint16_t Flags;
    uint16_t Mesh;
};

namespace Math2D {

float LinePointDistance(float x1, float y1, float x2, float y2, float x, float y); // src: PC_PDB_2019 0x1423738b0

}

class Tessellator : public TessBase { // src: PC_PDB_2019 0x142384160
    enum FillRuleType { FillNonZero, FillEvenOdd };
    struct PathType;
    struct SrcVertexType;
    struct EdgeType;
    struct MonoChainType;
    struct IntersectionType;
    struct ScanChainType;
    struct BaseLineType;
    struct PendingEndType;
    struct MonotoneType;

    struct MonoVertexType {
        unsigned srcVer;
        unsigned aaVer;
        MonoVertexType* next;
    };

    float triangleRatio(MonoVertexType* m1, MonoVertexType* m2, MonoVertexType* m3) const;

    LinearHeap* pHeap1;
    LinearHeap* pHeap2;
    FillRuleType FillRule;
    float Epsilon;
    bool HasEpsilon;
    bool StrokerMode;
    bool InvasiveMerge;
    bool HasComplexFill;
    unsigned VertexLimit;
    ArrayUnsafe<unsigned long> ComplexFlags;
    unsigned MaxStyle;
    ArrayPaged<PathType, 4, 4> Paths;
    ArrayPaged<SrcVertexType, 4, 16> SrcVertices;
    unsigned LastVertex;
    ArrayPaged<EdgeType, 4, 16> Edges;
    ArrayPaged<MonoChainType, 4, 16> MonoChains;
    ArrayUnsafe<MonoChainType*> MonoChainsSorted;
    ArrayPaged<unsigned, 4, 16> Scanbeams;
    ArrayPaged<MonoChainType*, 4, 8> ActiveChains;
    ArrayPaged<MonoChainType*, 4, 8> InteriorChains;
    ArrayPaged<unsigned, 4, 16> ValidChains;
    ArrayPaged<unsigned, 4, 16> InteriorOrder;
    ArrayPaged<IntersectionType, 4, 4> Intersections;
    ArrayUnsafe<int> StyleCounts;
    float LastX;
    float MinX;
    float MinY;
    float MaxX;
    float MaxY;
    ArrayPaged<ScanChainType, 4, 8> ChainsBelow;
    ArrayPaged<ScanChainType, 4, 8> ChainsAbove;
    ArrayPaged<BaseLineType, 4, 4> BaseLines;
    ArrayPaged<PendingEndType, 4, 4> PendingEnds;
    ArrayPaged<MonotoneType, 4, 16> Monotones;
    ArrayPaged<MonoVertexType, 4, 16> MonoVertices;
    ArrayPaged<TessVertex, 4, 16> MeshVertices;
};

// src: PC_PDB_2019 0x142384160
float Tessellator::triangleRatio(MonoVertexType* m1, MonoVertexType* m2, MonoVertexType* m3) const
{
    const unsigned vertexIndexMask = 0x0FFFFFFF;
    const size_t i3 = m3->srcVer & vertexIndexMask;
    const size_t i2 = m2->srcVer & vertexIndexMask;
    const size_t i1 = m1->srcVer & vertexIndexMask;
    const TessVertex& v3 = MeshVertices[i3];
    const TessVertex& v2 = MeshVertices[i2];
    const TessVertex& v1 = MeshVertices[i1];
    return Math2D::LinePointDistance(v1.x, v1.y, v2.x, v2.y, v3.x, v3.y);
}

}
}
}   // namespace f4m_142384160

// @f4 0x142384200
namespace f4m_142384200 {
// src: PC_PDB_2019 0x142384200
// Scaleform::Render::Tessellator::triangulateMonotoneAA(MonotoneType*),
// from Scaleform/Render/Render_Tessellator.cpp.

namespace Scaleform {
namespace Render {

typedef float    CoordType;
typedef int16_t  SInt16;
typedef uint16_t UInt16;
typedef uint32_t UInt32;
typedef size_t   UPInt;

class LinearHeap;

// Page-based array used by the tessellator. Pages are fixed-size blocks of
// 1 << PageSh elements; a page is allocated on first use.
template<class T, unsigned PageSh, unsigned PtrPoolInc>
class ArrayPaged
{
public:
    enum PageScale_e
    {
        PageShift = PageSh,
        PageSize  = 1 << PageShift,
        PageMask  = PageSize - 1
    };

    typedef T ValueType;

    void Clear()
    {
        Size = 0;
    }

    void PushBack(const T& val)
    {
        *dataPtr() = val;
        ++Size;
    }

    void PopBack()
    {
        if(Size) --Size;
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

    const T& Back() const
    {
        return (*this)[Size - 1];
    }

    T& Back()
    {
        return (*this)[Size - 1];
    }

private:
    void allocPage(UPInt nb);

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

// Jagged array: one page-based array per index.
template<class T, unsigned PageSh, unsigned PtrPoolInc>
class ArrayJagged
{
    struct ArrayType
    {
        UPInt   Size;
        UPInt   NumPages;
        UPInt   MaxPages;
        T**     Pages;
    };

public:
    enum PageScale_e
    {
        ArrayInc  = 16,

        PageShift = PageSh,
        PageSize  = 1 << PageShift,
        PageMask  = PageSize - 1
    };

    typedef T ValueType;

    UPInt GetSize(UPInt i) const
    {
        return Arrays[i].Size;
    }

private:
    void allocPage(ArrayType* a, UPInt nb);

    T* dataPtr(UPInt i)
    {
        ArrayType* a = &Arrays[i];
        UPInt nb = a->Size >> PageShift;
        if(nb >= a->NumPages)
        {
            allocPage(a, nb);
        }
        return a->Pages[nb] + (a->Size & PageMask);
    }

    LinearHeap* pHeap;
    ArrayType*  Arrays;
    UPInt       NumArrays;
    UPInt       MaxArrays;
};

template<class T>
class ArrayUnsafe
{
private:
    LinearHeap* pHeap;
    UPInt       Size;
    T*          Array;
};

template<class T>
class ArrayMatrix
{
public:
    const T& At(UPInt i, UPInt j) const { return Array[i * Size + j]; }
          T& At(UPInt i, UPInt j)       { return Array[i * Size + j]; }
    T   ValueAt(UPInt i, UPInt j) const { return Array[i * Size + j]; }

private:
    LinearHeap* pHeap;
    UPInt       Size;
    T*          Array;
};

enum TessStyleFlags
{
    TessStyleTranslucent = 0x0001,
    TessStyleOpaque      = 0x0002,
    TessStyleFactorHalf  = 0x0004,
    TessStyleFactorOne   = 0x0008,
    TessStyleMixColors   = 0x0010,
    TessStyleUseColor2   = 0x0020,
    TessStyleComplex     = 0x8000
};

struct TessMesh
{
    unsigned MeshIdx;
    unsigned Style1;
    unsigned Style2;
    unsigned Flags1;
    unsigned Flags2;
    unsigned StartVertex;
    unsigned VertexCount;
};

// The tessellator's polymorphic base; only the vfptr slot matters for layout.
class TessBase
{
protected:
    void* vfptr;
};

class Tessellator : public TessBase
{
public:
    enum FillRuleType
    {
        FillNonZero,
        FillEvenOdd,
        FillStroker
    };

    struct SrcVertexType
    {
        CoordType x, y;
    };

    struct MonoVertexType
    {
        unsigned        srcVer;
        unsigned        aaVer;
        MonoVertexType* next;
    };

    struct TriangleType
    {
        union
        {
            struct { MonoVertexType *v1, *v2, *v3; } m;
            struct { unsigned v1, v2, v3; } t;
        } d;
    };

private:
    enum EdgeFlags_e
    {
        EndChainFlag    = 1 << 1,
        VisibleChain    = 1 << 2,
        EventFlag       = 1 << 3,
        HasIntersection = 1 << 4
    };

    enum
    {
        LeftFlag    = 0x80000000U,
        VisitedFlag = 0x40000000U
    };

    static inline bool isLeft(unsigned v)        { return (v & LeftFlag) != 0; }

    struct PathType
    {
        unsigned start;
        unsigned end;
        unsigned leftStyle;
        unsigned rightStyle;
    };

    struct EdgeType
    {
        unsigned  lower;
        CoordType slope;
    };

    struct MonoChainType
    {
        unsigned    edge;
        unsigned    end;
        CoordType   ySort;
        CoordType   xb;
        CoordType   xt;
        SInt16      dir;
        UInt16      flags;
        UInt16      leftStyle;
        UInt16      rightStyle;
        UInt16      leftBelow;
        UInt16      leftAbove;
        UInt16      rightBelow;
        UInt16      rightAbove;
        unsigned    posIntr;
        unsigned    posScan;
    };

    struct IntersectionType;
    struct BaseLineType;
    struct ScanChainType;
    struct PendingEndType;
    struct MonotoneType;
    struct TmpEdgeAAType;
    struct EdgeAAType;
    struct OuterEdgeType;
    struct StrokerEdgeType;
    struct InnerQuadType;
    struct StarVertexType;
    struct TessVertex;

    void triangulateMonotoneAA(MonotoneType* m);
    void triangulateMountainAA();
    unsigned setMesh(unsigned style);

    LinearHeap*                                 pHeap1;
    LinearHeap*                                 pHeap2;
    FillRuleType                                FillRule;
    CoordType                                   Epsilon;
    bool                                        HasEpsilon;
    bool                                        StrokerMode;
    bool                                        InvasiveMerge;
    bool                                        HasComplexFill;
    unsigned                                    VertexLimit;

    ArrayUnsafe<unsigned long>                  ComplexFlags;
    unsigned                                    MaxStyle;
    ArrayPaged<PathType, 4, 4>                  Paths;
    ArrayPaged<SrcVertexType, 4, 16>            SrcVertices;
    unsigned                                    LastVertex;
    ArrayPaged<EdgeType, 4, 16>                 Edges;
    ArrayPaged<MonoChainType, 4, 16>            MonoChains;
    ArrayUnsafe<MonoChainType*>                 MonoChainsSorted;
    ArrayPaged<unsigned, 4, 16>                 Scanbeams;

    ArrayPaged<MonoChainType*, 4, 8>            ActiveChains;
    ArrayPaged<MonoChainType*, 4, 8>            InteriorChains;
    ArrayPaged<unsigned, 4, 16>                 ValidChains;
    ArrayPaged<unsigned, 4, 16>                 InteriorOrder;
    ArrayPaged<IntersectionType, 4, 4>          Intersections;

    ArrayUnsafe<int>                            StyleCounts;

    CoordType                                   LastX;
    CoordType                                   MinX;
    CoordType                                   MinY;
    CoordType                                   MaxX;
    CoordType                                   MaxY;

    ArrayPaged<ScanChainType, 4, 8>             ChainsBelow;
    ArrayPaged<ScanChainType, 4, 8>             ChainsAbove;
    ArrayPaged<BaseLineType, 4, 4>              BaseLines;
    ArrayPaged<PendingEndType, 4, 4>            PendingEnds;

    ArrayPaged<MonotoneType, 4, 16>             Monotones;
    ArrayPaged<MonoVertexType, 4, 16>           MonoVertices;
    ArrayPaged<TessVertex, 4, 16>               MeshVertices;

    ArrayMatrix<UInt16>                         StyleMatrix;
    ArrayPaged<TessMesh, 4, 4>                  Meshes;
    ArrayJagged<TriangleType, 4, 16>            MeshTriangles;

    unsigned                                    MonoStyle;
    unsigned                                    MeshIdx;
    unsigned                                    FactorOneFlag;

    CoordType                                   EdgeAAWidth;
    bool                                        EdgeAAFlag;
    CoordType                                   IntersectionEpsilon;
    ArrayPaged<MonoVertexType*, 4, 8>           LeftChain;
    ArrayPaged<MonoVertexType*, 4, 8>           RightChain;
    ArrayPaged<TmpEdgeAAType, 3, 4>             TmpEdgeFan;
    ArrayUnsafe<EdgeAAType>                     EdgeFans;
    ArrayPaged<unsigned, 3, 4>                  StartFan;
    ArrayPaged<unsigned, 3, 4>                  EndFan;
    ArrayPaged<OuterEdgeType, 4, 16>            OuterEdges;
    ArrayPaged<StrokerEdgeType, 4, 16>          StrokerEdges;

    ArrayPaged<MonoVertexType*, 4, 2>           MonoStack;
    ArrayPaged<InnerQuadType, 4, 16>            InnerQuads;

    ArrayPaged<StarVertexType, 4, 16>           StarVertices;

    int                                         FakeVar;
};

struct Tessellator::MonotoneType
{
    MonoVertexType* start;
    union
    {
        struct
        {
            unsigned    lastIdx;
            unsigned    prevIdx1;
            unsigned    prevIdx2;
        } m;
        struct
        {
            unsigned    startTriangle;
            unsigned    numTriangles;
            unsigned    meshIdx;
        } t;
    } d;
    unsigned        style;
    BaseLineType*   lowerBase;
};

void Tessellator::triangulateMonotoneAA(MonotoneType* m)
{
    MonoVertexType* vertex = m->start;
    MonoStyle = m->style;

    MeshIdx = setMesh(MonoStyle);
    FactorOneFlag = TessStyleOpaque |
        ((MonoStyle == Meshes[MeshIdx].Style1) ? TessStyleFactorOne : 0);
    Meshes[MeshIdx].Flags1 |= FactorOneFlag & TessStyleFactorOne;

    m->d.t.startTriangle = ~0U;
    m->d.t.numTriangles  = 0;
    m->d.t.meshIdx = MeshIdx;

    if(vertex == 0 || vertex->next == 0 || vertex->next->next == 0)
    {
        return;
    }

    m->d.t.startTriangle = (unsigned)MeshTriangles.GetSize(MeshIdx);

    MonoStack.Clear();
    MonoStack.PushBack(vertex); vertex = vertex->next;
    MonoStack.PushBack(vertex); vertex = vertex->next;

    while(vertex)
    {
        MonoVertexType* topStrip = vertex;
        MonoVertexType* topStack = MonoStack.Back();
        MonoStack.PushBack(topStrip);
        if(isLeft(topStrip->srcVer) != isLeft(topStack->srcVer))
        {
            triangulateMountainAA();
            MonoStack.Clear();
            MonoStack.PushBack(topStack);
            MonoStack.PushBack(topStrip);
        }
        vertex = vertex->next;
    }
    triangulateMountainAA();

    m->d.t.numTriangles = (unsigned)MeshTriangles.GetSize(MeshIdx) - m->d.t.startTriangle;
}

} // namespace Render
} // namespace Scaleform
}   // namespace f4m_142384200

// @f4 0x142384480
namespace f4m_142384480 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_Tessellator.cpp, Tessellator::triangulateMountainAA
// src: PC_PDB_2019 0x142384480

namespace Scaleform {

typedef size_t UPInt;
typedef unsigned short UInt16;

namespace Render {

typedef float CoordType;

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

    const T& Back() const { return (*this)[Size-1]; }
    T&       Back()       { return (*this)[Size-1]; }

private:
    ArrayPaged(const ArrayPaged<T,PageSh,PtrPoolInc>& v);
    const ArrayPaged<T,PageSh,PtrPoolInc>& operator = (const ArrayPaged<T,PageSh,PtrPoolInc>& v);

    LinearHeap* pHeap;
    UPInt       Size;
    UPInt       NumPages;
    UPInt       MaxPages;
    T**         Pages;
};

struct TessVertex
{
    CoordType x, y;
    unsigned  Idx;
    UInt16    Styles[2];
    UInt16    Flags;
    UInt16    Mesh;
};

extern "C" float sqrtf(float);

namespace Math2D {

inline CoordType Distance(CoordType x1, CoordType y1,
                          CoordType x2, CoordType y2)
{
    CoordType dx = x2 - x1;
    CoordType dy = y2 - y1;
    return sqrtf(dx * dx + dy * dy);
}

CoordType LinePointDistance(CoordType x1, CoordType y1,
                            CoordType x2, CoordType y2,
                            CoordType x,  CoordType y)
{
    CoordType dx = x2-x1;
    CoordType dy = y2-y1;
    CoordType d = sqrtf(dx * dx + dy * dy);
    if(d == 0)
    {
        return Distance(x1, y1, x, y);
    }
    return ((x - x2) * dy - (y - y2) * dx) / d;
}

template<class V1, class V2, class V3>
inline CoordType LinePointDistance(const V1& v1, const V2& v2, const V3& v)
{
    return LinePointDistance(v1.x, v1.y, v2.x, v2.y, v.x, v.y);
}

template<class V1, class V2, class V3>
inline CoordType CrossProduct(const V1& v1, const V2& v2, const V3& v)
{
    return (v.x - v2.x)*(v2.y - v1.y) - (v.y - v2.y)*(v2.x - v1.x);
}

}

class TessBase
{
public:
    virtual ~TessBase();
};

class Tessellator : public TessBase
{
public:
    struct MonoVertexType
    {
        unsigned        srcVer;
        unsigned        aaVer;
        MonoVertexType* next;
    };

    static inline unsigned verIdx(unsigned v) { return v & 0x0FFFFFFF; }


private:
    void FUN_142384480();
private:
    inline CoordType triangleRatio(MonoVertexType* m1, MonoVertexType* m2, MonoVertexType* m3) const;
    void addTriangleAA(MonoVertexType* v1, MonoVertexType* v2, MonoVertexType* v3, CoordType cp);

    char                                       Pad0[0x318 - 8];
    ArrayPaged<TessVertex, 4, 16>              MeshVertices;
    char                                       Pad1[0x3ac - 0x340];
    CoordType                                  EdgeAAWidth;
    char                                       Pad2[0x4e8 - 0x3b0];
    ArrayPaged<MonoVertexType*, 4, 2>          MonoStack;
};

inline CoordType
Tessellator::triangleRatio(MonoVertexType* m1, MonoVertexType* m2, MonoVertexType* m3) const
{
    return Math2D::LinePointDistance(MeshVertices[verIdx(m1->srcVer)],
                                     MeshVertices[verIdx(m2->srcVer)],
                                     MeshVertices[verIdx(m3->srcVer)]);
}

void Tessellator::FUN_142384480()
{
    if (MonoStack.GetSize() > 2)
    {
        UPInt i;
        CoordType s = 0;
        unsigned ear = ~0U;

        const TessVertex& v1 = MeshVertices[verIdx(MonoStack[0]->srcVer)];
        const TessVertex& v2 = MeshVertices[verIdx(MonoStack.Back()->srcVer)];
        for(i = 1; i+1 < MonoStack.GetSize(); ++i)
        {
            const TessVertex& v = MeshVertices[verIdx(MonoStack[i]->srcVer)];
            s += Math2D::CrossProduct(v1, v2, v);
        }
        int      d = (s > 0) ? +1 : -1;
        unsigned n1 = 0;
        unsigned n2 = (unsigned)MonoStack.GetSize();

        while(n2 > n1+3)
        {
            CoordType s1, s2, s3, s4;
            s1 = triangleRatio(MonoStack[n1+2], MonoStack[n1+0], MonoStack[n1+1]);
            s2 = triangleRatio(MonoStack[n1+3], MonoStack[n1+1], MonoStack[n1+2]);
            s3 = triangleRatio(MonoStack[n2-1], MonoStack[n2-3], MonoStack[n2-2]);
            s4 = triangleRatio(MonoStack[n2-2], MonoStack[n2-4], MonoStack[n2-3]);

            ear = ~0U;
            if (d > 0)
            {
                s = -EdgeAAWidth;
                if(s1 < 0 && s2 < 0)
                {
                    if(s1 < s) { s = s1; ear = n1+1; }
                    if(s2 < s) { s = s2; ear = n1+2; }
                }
                if(s2 < 0 && s4 < 0)
                {
                    if(s3 < s) { s = s3; ear = n2-2; }
                    if(s4 < s) { s = s4; ear = n2-3; }
                }
            }
            else
            {
                s = +EdgeAAWidth;
                if(s1 > 0 && s2 > 0)
                {
                    if(s1 > s) { s = s1; ear = n1+1; }
                    if(s2 > s) { s = s2; ear = n1+2; }
                }
                if(s3 > 0 && s4 > 0)
                {
                    if(s3 > s) { s = s3; ear = n2-2; }
                    if(s4 > s) { s = s4; ear = n2-3; }
                }
            }

            if(ear != ~0U)
            {
                addTriangleAA(MonoStack[ear-d], MonoStack[ear], MonoStack[ear+d], 0);
                if (ear == n1+1)
                {
                    MonoStack[n1+1] = MonoStack[n1+0]; ++n1;
                }
                else if(ear == n1+2)
                {
                    MonoStack[n1+2] = MonoStack[n1+1];
                    MonoStack[n1+1] = MonoStack[n1+0]; ++n1;
                }
                else if(ear == n2-2)
                {
                    MonoStack[n2-2] = MonoStack[n2-1]; --n2;
                }
                else
                {
                    MonoStack[n2-3] = MonoStack[n2-2];
                    MonoStack[n2-2] = MonoStack[n2-1]; --n2;
                }
            }
            else
            {
                s = 0;
                for (i = n1+1; i+1 < n2; ++i)
                {
                    s1 = triangleRatio(MonoStack[i+1], MonoStack[i-1], MonoStack[i]);
                    if (d > 0) { if (s1 < s) { s = s1; ear = (unsigned)i; }}
                    else       { if (s1 > s) { s = s1; ear = (unsigned)i; }}
                }
                if(ear == ~0U)
                {
                    return;
                }
                addTriangleAA(MonoStack[ear-d], MonoStack[ear], MonoStack[ear+d], 0);
                for (i = ear+1; i < n2; ++i)
                {
                    MonoStack[i-1] = MonoStack[i];
                }
                n2--;
            }
        }
        addTriangleAA(MonoStack[n1+1-d], MonoStack[n1+1], MonoStack[n1+1+d], 0);
    }
}

}}
}   // namespace f4m_142384480

// @f4 0x142384e40
namespace f4m_142384e40 {
namespace Scaleform {
namespace Render {

class LinearHeap;

template <class T, unsigned PageShift, unsigned InitialPages>
class ArrayPaged {
public:
    T& operator[](size_t index) { return Pages[index >> PageShift][index & ((1u << PageShift) - 1)]; }

private:
    LinearHeap* Heap;
    size_t Size;
    size_t NumPages;
    size_t MaxPages;
    T** Pages;
};

template <class T, unsigned PageShift, unsigned InitialPages>
class ArrayJagged {
public:
    size_t GetSize() const { return Size; }
    size_t GetSize(size_t array) const { return Arrays[array].Size; }
    T& At(size_t array, size_t index) {
        return Arrays[array].Pages[index >> PageShift][index & ((1u << PageShift) - 1)];
    }

private:
    struct ArrayType {
        size_t Size;
        size_t NumPages;
        size_t MaxPages;
        T** Pages;
    };

    LinearHeap* Heap;
    ArrayType* Arrays;
    size_t Size;
    size_t Capacity;
};

struct TessVertex {
    float x;
    float y;
    unsigned Index;
    unsigned short Styles[2];
    unsigned short Flags;
    unsigned short Mesh;
};

class Tessellator {
    struct MonoVertexType {
        unsigned ver;
        unsigned aaVer;
        MonoVertexType* next;
    };

    struct TriangleType {
        MonoVertexType* ver1;
        MonoVertexType* ver2;
        MonoVertexType* ver3;
    };

    unsigned char workingGeometry[0x318];
    ArrayPaged<TessVertex, 4, 16> MeshVertices;
    unsigned char meshWork[0x40];
    ArrayJagged<TriangleType, 4, 16> MeshTriangles;
    unsigned char tessellationParams[0x14];
    float IntersectionEpsilon;

    void unflipTriangles();
};

static inline float reversedCrossProduct(const TessVertex& a, const TessVertex& b, const TessVertex& c) {
    return (b.y - a.y) * (c.x - b.x) - (b.x - a.x) * (c.y - b.y);
}

void Tessellator::unflipTriangles() { // src: shared symbol map
    const unsigned vertexMask = 0x0FFFFFFF;
    unsigned pass = 0;
    bool flipped;
    do {
        if (pass >= 8)
            break;
        flipped = false;
        for (size_t mesh = 0; mesh < MeshTriangles.GetSize(); ++mesh) {
            const size_t triangleCount = MeshTriangles.GetSize(mesh);
            for (size_t index = 0; index < triangleCount; ++index) {
                const TriangleType& triangle = MeshTriangles.At(mesh, index);
                const TessVertex& a = MeshVertices[triangle.ver1->ver & vertexMask];
                const TessVertex& b = MeshVertices[triangle.ver2->ver & vertexMask];
                const TessVertex& c = MeshVertices[triangle.ver3->ver & vertexMask];
                TessVertex& aa = MeshVertices[triangle.ver1->aaVer & vertexMask];
                TessVertex& ab = MeshVertices[triangle.ver2->aaVer & vertexMask];
                TessVertex& ac = MeshVertices[triangle.ver3->aaVer & vertexMask];

                if (reversedCrossProduct(aa, ab, ac) >= 0.0f) {
                    const float dx1 = ab.x - aa.x;
                    const float dy1 = ab.y - aa.y;
                    const float dx2 = ac.x - ab.x;
                    const float dy2 = ac.y - ab.y;
                    const float len1 = dy1 * dy1 + dx1 * dx1;
                    const float len2 = dy2 * dy2 + dx2 * dx2;
                    const float dx3 = aa.x - ac.x;
                    const float dy3 = aa.y - ac.y;
                    const float len3 = dy3 * dy3 + dx3 * dx3;
                    const float epsilon = sqrtf(len2 + len1 + len3) * IntersectionEpsilon;
                    int longest;
                    if (len1 > len2)
                        longest = len1 > len3 ? 1 : 3;
                    else
                        longest = len2 > len3 ? 2 : 3;

                    // Intersect the opposite vertex's return path with the longest edge.
                    // On a hit, move it one eighth of the way from the edge toward its original position.
                    switch (longest) {
                    case 1: {
                        const float moveX = c.x - ac.x;
                        const float moveY = c.y - ac.y;
                        const float denominator = (ab.y - aa.y) * moveX - (ab.x - aa.x) * moveY;
                        if (!(epsilon > static_cast<float>(fabs(static_cast<double>(denominator))))) {
                            const float t = ((ac.y - aa.y) * (ab.x - aa.x) -
                                             (ac.x - aa.x) * (ab.y - aa.y)) / denominator;
                            if (!(t <= 0.0f || t >= 1.0f)) {
                                const float x = moveX * t + ac.x;
                                const float y = moveY * t + ac.y;
                                ac.x = (c.x - x) * 0.125f + x;
                                ac.y = (c.y - y) * 0.125f + y;
                                break;
                            }
                        }
                        ac.x = c.x;
                        ac.y = c.y;
                        break;
                    }
                    case 2: {
                        const float moveX = a.x - aa.x;
                        const float moveY = a.y - aa.y;
                        const float denominator = (ac.y - ab.y) * moveX - (ac.x - ab.x) * moveY;
                        if (!(epsilon > static_cast<float>(fabs(static_cast<double>(denominator))))) {
                            const float t = ((aa.y - ab.y) * (ac.x - ab.x) -
                                             (aa.x - ab.x) * (ac.y - ab.y)) / denominator;
                            if (!(t <= 0.0f || t >= 1.0f)) {
                                const float x = moveX * t + aa.x;
                                const float y = moveY * t + aa.y;
                                aa.x = (a.x - x) * 0.125f + x;
                                aa.y = (a.y - y) * 0.125f + y;
                                break;
                            }
                        }
                        aa.x = a.x;
                        aa.y = a.y;
                        break;
                    }
                    case 3: {
                        const float denominator = dy3 * (b.x - ab.x) - dx3 * (b.y - ab.y);
                        if (!(epsilon > static_cast<float>(fabs(static_cast<double>(denominator))))) {
                            const float t = ((ab.y - ac.y) * dx3 - (ab.x - ac.x) * dy3) / denominator;
                            if (!(t <= 0.0f || t >= 1.0f)) {
                                const float x = ab.x + t * (b.x - ab.x);
                                const float y = ab.y + t * (b.y - ab.y);
                                ab.x = (b.x - x) * 0.125f + x;
                                ab.y = (b.y - y) * 0.125f + y;
                                break;
                            }
                        }
                        ab.x = b.x;
                        ab.y = b.y;
                        break;
                    }
                    }

                    // If the triangle is still flipped, restore the original positions.
                    float area = ab.y - aa.y;
                    area *= ac.x - ab.x;
                    float otherArea = ab.x - aa.x;
                    otherArea *= ac.y - ab.y;
                    area -= otherArea;
                    if (area >= 0.0f) {
                        aa.x = a.x;
                        aa.y = a.y;
                        ab.x = b.x;
                        ab.y = b.y;
                        ac.x = c.x;
                        ac.y = c.y;
                    }
                    flipped = true;
                }
            }
        }
        ++pass;
    } while (flipped);
}

} // namespace Render
} // namespace Scaleform
}   // namespace f4m_142384e40
