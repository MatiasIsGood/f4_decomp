// src/f4staging/f4blk_142370000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>
#include <cstring>
#include <string.h>
#include <stddef.h>
#include <math.h>

// @f4 0x14237f7f0
namespace f4m_14237f7f0 {
// src: PC_PDB_2019 0x14237f7f0

struct Node {
    uint8_t unk00[0x14];
    int16_t delta;
    uint16_t flags;
    uint16_t idx1;
    uint16_t idx2;
    uint16_t unk1c;
    uint16_t f1e;
    uint16_t unk20;
    uint16_t f22;
};

struct NodeList {
    uint64_t unk00;
    uint64_t count;
    uint8_t unk10[0x10];
    Node*** chunks;
};

struct Obj {
    uint8_t unk00[0x18];
    int32_t mode;
    uint8_t unk1c[0x1e4];
    uint64_t cap;
    int32_t* arr;

    void FUN_14237f7f0(const NodeList* list);
};

void Obj::FUN_14237f7f0(const NodeList* list) {
    memset(arr, 0, cap * 4);
    uint16_t prevVal = 0;
    for (uint64_t i = 0; i < list->count; ++i) {
        Node* node = list->chunks[i >> 4][i & 0xF];
        node->flags &= static_cast<uint16_t>(~4);
        if ((node->flags & 2) == 0) {
            uint32_t idx1 = node->idx1;
            uint32_t idx2 = node->idx2;
            if (mode == 0) {
                arr[idx1] += node->delta;
                arr[idx2] -= node->delta;
            } else {
                arr[idx1] ^= 1;
                arr[idx2] ^= 1;
            }
            uint64_t j = cap;
            uint16_t val;
            while (j != 0) {
                if (arr[j - 1] != 0) {
                    val = static_cast<uint16_t>(j) - 1;
                    goto got_val;
                }
                --j;
            }
            val = 0;
        got_val:
            node->f22 = val;
            node->f1e = prevVal;
            if (prevVal != val) {
                node->flags |= 4;
            }
            prevVal = val;
        }
    }
}
}   // namespace f4m_14237f7f0

// @f4 0x14237f930
namespace f4m_14237f930 {
extern const float DAT_142f00564;

namespace Scaleform {
namespace Alg {

template <class Array, class Less>
void QuickSortSliced(Array& array, size_t first, size_t last, Less less);

template <class Array, class Less>
void QuickSort(Array& array, Less less)
{
    QuickSortSliced(array, 0, array.GetSize(), less);
}

} // namespace Alg

namespace Render {

class LinearHeap
{
public:
    void* Alloc(size_t size);
};

template <class T>
class ArrayUnsafe
{
public:
    T& operator[](size_t i) { return Data[i]; }

    void Resize(size_t size)
    {
        if (size > Size) {
            T* elements = static_cast<T*>(pHeap->Alloc(size * sizeof(T)));
            memset(elements, 0, size * sizeof(T));
            if (Data && Size)
                memcpy(elements, Data, Size * sizeof(T));
            Data = elements;
        }
        Size = size;
    }

private:
    LinearHeap* pHeap;
    size_t Size;
    T* Data;
};

template <class T, unsigned PageShift, unsigned PtrPoolInc>
class ArrayPaged
{
public:
    size_t GetSize() const { return Size; }
    T& operator[](size_t i) { return Pages[i >> PageShift][i & PageMask]; }
    void Clear() { Size = 0; }

    void PushBack(const T& value)
    {
        size_t page = Size >> PageShift;
        if (page >= NumPages)
            allocPage(page);
        Pages[page][Size & PageMask] = value;
        ++Size;
    }

private:
    enum { PageSize = 1 << PageShift, PageMask = PageSize - 1 };

    void allocPage(size_t page)
    {
        if (page >= MaxPages) {
            if (Pages) {
                T** pages = static_cast<T**>(pHeap->Alloc(2 * MaxPages * sizeof(T*)));
                memcpy(pages, Pages, NumPages * sizeof(T*));
                Pages = pages;
                MaxPages *= 2;
            } else {
                MaxPages = PtrPoolInc;
                Pages = static_cast<T**>(pHeap->Alloc(PtrPoolInc * sizeof(T*)));
            }
        }
        Pages[page] = static_cast<T*>(pHeap->Alloc(PageSize * sizeof(T)));
        ++NumPages;
    }

    LinearHeap* pHeap;
    size_t Size;
    size_t NumPages;
    size_t MaxPages;
    T** Pages;
};

struct TessVertex
{
    float x, y;
    unsigned idx;
    uint16_t Styles[2];
    uint16_t Flags;
    uint16_t Mesh;
};

static inline float slopeRatio(const TessVertex& start, const TessVertex& end)
{
    float dx = end.x - start.x;
    float dy = end.y - start.y;
    float magnitude = (dx * dx + dy * dy) * 2.0f;
    if (magnitude == 0.0f)
        return 0.0f;
    float slope = dx * dx / magnitude;
    if (dx < 0.0f)
        slope = -slope;
    if (dy > 0.0f)
        slope = 1.0f - slope;
    return slope - 0.5f;
}

class Tessellator
{
    enum { VertexMask = 0x0FFFFFFF };

    struct BaseLineType;
    struct MonoVertexType
    {
        unsigned srcVer;
        unsigned aaVer;
        MonoVertexType* next;
    };

    struct MonotoneType
    {
        MonoVertexType* start;
        unsigned lastIdx;
        unsigned prevIdx1;
        unsigned prevIdx2;
        unsigned style;
        BaseLineType* lowerBase;
    };

    struct EdgeAAType
    {
        MonoVertexType* center;
        MonoVertexType* ray;
        uint16_t style;
        uint16_t slope;
    };

    struct TmpEdgeAAType
    {
        MonoVertexType* center;
        MonoVertexType* ray;
        float slope;
        unsigned style;
    };

    void processEdgeAA();
    unsigned countFanEdges(MonotoneType* monotone);
    void collectFanEdges(MonotoneType* monotone);
    static bool cmpEdgeAA(const TmpEdgeAAType& a, const TmpEdgeAAType& b);
    void processFan(unsigned first, unsigned last);
    void triangulateMonotoneAA(MonotoneType* monotone);
    void unflipTriangles();
    void emitTriangles();

    unsigned char beforeMonotones[712];
    ArrayPaged<MonotoneType, 4, 16> Monotones;
    ArrayPaged<MonoVertexType, 4, 16> MonoVertices;
    ArrayPaged<TessVertex, 4, 16> MeshVertices;
    unsigned char beforeTmpEdgeFan[200];
    ArrayPaged<TmpEdgeAAType, 3, 4> TmpEdgeFan;
    ArrayUnsafe<EdgeAAType> EdgeFans;
};

// src: PC_PDB_2019 0x14237f930
void Tessellator::processEdgeAA()
{
    unsigned edgeCount = 0;
    for (size_t i = 0; i < Monotones.GetSize(); ++i)
        edgeCount += countFanEdges(&Monotones[i]);
    EdgeFans.Resize(edgeCount);

    unsigned edgeOffset = 0;
    for (size_t i = 0; i < MeshVertices.GetSize(); ++i) {
        TessVertex& vertex = MeshVertices[i];
        vertex.idx = edgeOffset;
        edgeOffset += vertex.Mesh;
        vertex.Mesh = 0;
    }

    for (size_t i = 0; i < Monotones.GetSize(); ++i)
        collectFanEdges(&Monotones[i]);

    for (size_t numVertices = MeshVertices.GetSize(), i = 0; i < numVertices; ++i) {
        TessVertex& vertex = MeshVertices[i];
        TmpEdgeFan.Clear();
        for (size_t j = 0; j < vertex.Mesh; ++j) {
            const EdgeAAType& edge = EdgeFans[vertex.idx + j];
            TmpEdgeAAType tmp;
            tmp.center = edge.center;
            tmp.ray = edge.ray;
            tmp.style = edge.style;
            unsigned rayVertex = tmp.ray->srcVer & VertexMask;
            unsigned centerVertex = tmp.center->srcVer & VertexMask;
            tmp.slope = slopeRatio(MeshVertices[centerVertex], MeshVertices[rayVertex]);
            TmpEdgeFan.PushBack(tmp);
        }

        Alg::QuickSort(TmpEdgeFan, cmpEdgeAA);

        float lastSlope = DAT_142f00564;
        unsigned slope = 0;
        for (size_t j = 0; j < TmpEdgeFan.GetSize(); ++j) {
            EdgeAAType& edge = EdgeFans[vertex.idx + j];
            const TmpEdgeAAType& tmp = TmpEdgeFan[j];
            edge.center = tmp.center;
            edge.ray = tmp.ray;
            edge.style = static_cast<uint16_t>(tmp.style);
            edge.slope = static_cast<uint16_t>(slope);
            if (tmp.slope != lastSlope) {
                ++slope;
                lastSlope = tmp.slope;
            }
        }
        processFan(vertex.idx, vertex.idx + vertex.Mesh);
        vertex.idx = ~0u;
        vertex.Mesh = 0xFFFF;
    }

    for (size_t i = 0; i < Monotones.GetSize(); ++i)
        triangulateMonotoneAA(&Monotones[i]);
    unflipTriangles();
    emitTriangles();
}

} // namespace Render
} // namespace Scaleform
}   // namespace f4m_14237f930

// @f4 0x14237fe90
namespace f4m_14237fe90 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_Tessellator.cpp:2578, Tessellator::processFan

namespace Scaleform {

typedef unsigned short      UInt16;
typedef unsigned long       UInt32;
typedef unsigned __int64    UPInt;

// src: Kernel/SF_Alg.h (Swap)
namespace Alg {
template<class T> void Swap(T& a, T& b) { T c = a; a = b; b = c; }
}

namespace Render {

typedef float CoordType;

class LinearHeap;

// src: Render/Render_TessDefs.h:27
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

// src: Render/Render_TessDefs.h:43
inline unsigned TessStyleIsComplex(unsigned flags) { return (flags & TessStyleComplex); }

// src: Render/Render_ToleranceParams.h:21
struct ToleranceParams
{
    float      Epsilon;
    float      CurveTolerance;
    float      CollinearityTolerance;
    float      IntersectionEpsilon;
    float      FillLowerScale;
    float      FillUpperScale;
    float      FillAliasedLowerScale;
    float      FillAliasedUpperScale;
    float      StrokeLowerScale;
    float      StrokeUpperScale;
    float      HintedStrokeLowerScale;
    float      HintedStrokeUpperScale;
    float      Scale9LowerScale;
    float      Scale9UpperScale;
    float      EdgeAAScale;
    float      MorphTolerance;
    float      MinDet3D;
    float      MinScale3D;
    unsigned   CurveRecursionLimit;
};

// src: Render/Render_Math2D.h:82
namespace Math2D
{
inline CoordType Distance(CoordType x1, CoordType y1, CoordType x2, CoordType y2)
{
    CoordType dx = x2 - x1;
    CoordType dy = y2 - y1;
    return sqrtf(dx * dx + dy * dy);
}
template<class V1, class V2>
inline CoordType Distance(const V1& v1, const V2& v2)
{
    CoordType dx = v2.x - v1.x;
    CoordType dy = v2.y - v1.y;
    return sqrtf(dx * dx + dy * dy);
}
template<class V1, class V2, class V3>
inline CoordType TurnRatio(const V1& v1, const V2& v2, const V3& v3, CoordType len1, CoordType len2)
{
    CoordType ax = v2.x - v1.x;
    CoordType ay = v2.y - v1.y;
    CoordType bx = v3.x - v2.x;
    CoordType by = v3.y - v2.y;
    CoordType a = (ax * bx + ay * by) / (len1 * len2 * 2);
    if (bx * ay > by * ax) a = 1 - a;
    return a - 0.5f;
}
inline bool Intersection(CoordType ax, CoordType ay, CoordType bx, CoordType by,
                         CoordType cx, CoordType cy, CoordType dx, CoordType dy,
                         CoordType* x, CoordType* y, CoordType epsilon)
{
    CoordType na  = (ay - cy) * (dx - cx) - (ax - cx) * (dy - cy);
    CoordType den = (bx - ax) * (dy - cy) - (by - ay) * (dx - cx);
    if (fabsf(den) < epsilon)
    {
        return false;
    }
    CoordType u = na / den;
    *x = ax + u * (bx - ax);
    *y = ay + u * (by - ay);
    return true;
}
}

// src: Render/Render_TessDefs.h:46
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

// src: Render/Render_TessDefs.h:58
struct TessVertex
{
    CoordType x, y;
    unsigned  Idx;
    UInt16    Styles[2];
    UInt16    Flags;
    UInt16    Mesh;
};

// src: Render/Render_Containers.h:169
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

    void Clear()
    {
        Size = 0;
    }

    void PushBack(const T& val)
    {
        *dataPtr() = val;
        ++Size;
    }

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

    const T& Back() const
    {
        return (*this)[Size - 1];
    }

    T& Back()
    {
        return (*this)[Size - 1];
    }

private:
    ArrayPaged(const ArrayPaged<T,PageSh,PtrPoolInc>& v);
    const ArrayPaged<T,PageSh,PtrPoolInc>& operator = (const ArrayPaged<T,PageSh,PtrPoolInc>& v);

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

// src: Render/Render_Containers.h:489
template<class T> class ArrayUnsafe
{
public:
    typedef T ValueType;

    const T& operator [] (UPInt i) const { return Array[i]; }
          T& operator [] (UPInt i)       { return Array[i]; }

private:
    ArrayUnsafe(const ArrayUnsafe<T>& v);
    const ArrayUnsafe<T>& operator = (const ArrayUnsafe<T>& v);

    LinearHeap* pHeap;
    UPInt       Size;
    T*          Array;
};

// src: Render/Render_Containers.h:540
template<class T> class ArrayMatrix
{
public:
    typedef T ValueType;

    const T& At(UPInt i, UPInt j) const       { return Array[i * Size + j]; }
          T& At(UPInt i, UPInt j)             { return Array[i * Size + j]; }
    T        ValueAt(UPInt i, UPInt j) const  { return Array[i * Size + j]; }

private:
    ArrayMatrix(const ArrayMatrix<T>& v);
    const ArrayMatrix<T>& operator = (const ArrayMatrix<T>& v);

    LinearHeap* pHeap;
    UPInt       Size;
    T*          Array;
};

// src: Render/Render_Containers.h:282
template<class T, unsigned PageSh, unsigned PtrPoolInc> class ArrayJagged
{
    struct ArrayType
    {
    };

public:
    typedef T ValueType;

    void AddArray();

private:
    ArrayJagged(const ArrayJagged<T,PageSh,PtrPoolInc>& v);
    const ArrayJagged<T,PageSh,PtrPoolInc>& operator = (const ArrayJagged<T,PageSh,PtrPoolInc>& v);

    LinearHeap* pHeap;
    ArrayType*  Arrays;
    UPInt       NumArrays;
    UPInt       MaxArrays;
};

class TessBase
{
public:
    virtual ~TessBase();
};

class Tessellator : public TessBase
{
public:
    // src: Render/Render_Tessellator.h:37
    enum FillRuleType
    {
        FillNonZero,
        FillEvenOdd,
        FillStroker
    };

    void SetFillRule(FillRuleType f);
    void SetToleranceParam(const ToleranceParams& param);
    void SetEdgeAAWidth(CoordType w);

    struct TriangleType
    {
    };

    struct MonoVertexType
    {
        unsigned        srcVer;
        unsigned        aaVer;
        MonoVertexType* next;
    };

    struct EdgeAAType
    {
        MonoVertexType* cntVer;
        MonoVertexType* rayVer;
        UInt16          style;
        UInt16          slope;
    };

    struct InnerQuadType
    {
        EdgeAAType* e1;
        EdgeAAType* e2;
    };

    struct OuterEdgeType
    {
        EdgeAAType* edge;
        unsigned    outVer;
    };

    struct StarVertexType
    {
        unsigned cntVer;
        unsigned starVer;
    };

private:
    enum
    {
        LeftFlag    = 0x80000000U,
        VisitedFlag = 0x40000000U
    };

    static inline unsigned verIdx(unsigned v)        { return v & 0x0FFFFFFF; }
    static inline UInt16   styleIdx(unsigned v)      { return UInt16(v & 0x7FFFU); }
    static inline unsigned styleIsLeft(unsigned v)   { return v & 0x8000; }

    bool computeMiter(const TessVertex& v1,
                      const TessVertex& v2,
                      const TessVertex& v3,
                      TessVertex* newVer1,
                      TessVertex* newVer2);

    unsigned setMesh(unsigned style1, unsigned style2);

    void processFan(unsigned start, unsigned end);

    // src: Render/Render_Tessellator.h:443 (fields before MeshVertices kept as one pad)
    LinearHeap*                             pHeap1;
    LinearHeap*                             pHeap2;
    FillRuleType                            FillRule;
    CoordType                               Epsilon;
    bool                                    HasEpsilon;
    bool                                    StrokerMode;
    bool                                    InvasiveMerge;
    bool                                    HasComplexFill;
    unsigned                                VertexLimit;
    ArrayUnsafe<UInt32>                     ComplexFlags;
    unsigned                                MaxStyle;
    char pad0[0x318 - 0x44];
    ArrayPaged<TessVertex, 4, 16>           MeshVertices;
    ArrayMatrix<UInt16>                     StyleMatrix;
    ArrayPaged<TessMesh, 4, 4>              Meshes;
    ArrayJagged<TriangleType, 4, 16>        MeshTriangles;
    unsigned                                MonoStyle;
    unsigned                                MeshIdx;
    unsigned                                FactorOneFlag;
    CoordType                               EdgeAAWidth;
    bool                                    EdgeAAFlag;
    char pad1a[3];
    CoordType                               IntersectionEpsilon;
    char pad1b[0x430 - 0x3b8];
    ArrayUnsafe<EdgeAAType>                 EdgeFans;
    ArrayPaged<unsigned, 3, 4>              StartFan;
    ArrayPaged<unsigned, 3, 4>              EndFan;
    ArrayPaged<OuterEdgeType, 4, 16>        OuterEdges;
    char pad2[0x510 - 0x498 - 40];
    ArrayPaged<InnerQuadType, 4, 16>        InnerQuads;
    ArrayPaged<StarVertexType, 4, 16>       StarVertices;
};

// @f4-second-body 0x142374770
// src: Render/Render_Tessellator.cpp:185
void Tessellator::SetToleranceParam(const ToleranceParams& param)
{
    Epsilon = param.Epsilon;
    HasEpsilon = Epsilon > 0;
    IntersectionEpsilon = param.IntersectionEpsilon;
}

// @f4-second-body 0x1423746a0
// src: Render/Render_Tessellator.cpp:196
void Tessellator::SetEdgeAAWidth(CoordType w)
{
    EdgeAAWidth = w;
    EdgeAAFlag = w > 0;
}

// @f4-second-body 0x1423746c0
// src: Render/Render_Tessellator.cpp:205
void Tessellator::SetFillRule(FillRuleType f)
{
    if (f == FillStroker)
    {
        FillRule    = FillNonZero;
        StrokerMode = true;
    }
    else
    {
        FillRule    = f;
        StrokerMode = false;
    }
}

// @f4-second-body 0x142381360
// src: Render/Render_Tessellator.cpp:2018
unsigned Tessellator::setMesh(unsigned style1, unsigned style2)
{
    if (!HasComplexFill)
        return 0;

    if (StyleMatrix.ValueAt(style1, style2) == 0xFFFFU)
    {
        UInt32 cf1 = ComplexFlags[style1 >> 5] & (1 << (style1 & 31));
        UInt32 cf2 = ComplexFlags[style2 >> 5] & (1 << (style2 & 31));

        if (cf1 | cf2)
        {
            if (cf1) cf1 = TessStyleComplex;
            if (cf2) cf2 = TessStyleComplex;

            if (cf1 == 0)
            {
                Alg::Swap(style1, style2);
                Alg::Swap(cf1, cf2);
            }

            UInt16 meshIdx = (UInt16)Meshes.GetSize();
            UInt16 meshSt1 = StyleMatrix.ValueAt(style1, style1);

            if (cf2 == 0 &&
                meshSt1 != 0xFFFF && 
                TessStyleIsComplex(Meshes[meshSt1].Flags2) == 0)
            {
                meshIdx = meshSt1;
            }
            else
            {
                TessMesh mesh;
                mesh.MeshIdx = (unsigned)Meshes.GetSize();
                mesh.Style1  =       style1;
                mesh.Style2  = cf2 ? style2:0;
                mesh.Flags1  = cf1;
                mesh.Flags2  = cf2;
                mesh.VertexCount = 0;
                mesh.StartVertex = 0;
                Meshes.PushBack(mesh);
                MeshTriangles.AddArray();
            }
            StyleMatrix.At(style1, style2) = meshIdx;
            StyleMatrix.At(style2, style1) = meshIdx;

            if (InvasiveMerge)
            {
                if (StyleMatrix.ValueAt(style1, style1) == 0xFFFFU)
                    StyleMatrix.At(style1, style1) = meshIdx;

                if (StyleMatrix.ValueAt(style2, style2) == 0xFFFFU)
                    StyleMatrix.At(style2, style2) = meshIdx;
            }
            else
            {
                if (StyleMatrix.ValueAt(style1, style1) == 0xFFFFU && cf1 && !cf2)
                    StyleMatrix.At(style1, style1) = meshIdx;
            }
        }
        else
        {
            StyleMatrix.At(style1, style1) = 0;
            StyleMatrix.At(style2, style2) = 0;
            StyleMatrix.At(style1, style2) = 0;
            StyleMatrix.At(style2, style1) = 0;
        }
    }
    return StyleMatrix.ValueAt(style1, style2);
}

// @f4-second-body 0x142377780
// src: Render/Render_Tessellator.cpp:2480
bool Tessellator::computeMiter(const TessVertex& v1,
                               const TessVertex& v2,
                               const TessVertex& v3,
                               TessVertex* newVer1,
                               TessVertex* newVer2)
{
    CoordType xi = v2.x;
    CoordType yi = v2.y;

    CoordType len1 = Math2D::Distance(v1, v2);
    CoordType len2 = Math2D::Distance(v2, v3);
    CoordType turn = Math2D::TurnRatio(v1, v2, v3, len1, len2);
    bool      left = turn < 0;
    CoordType epsilon = (len1 + len2) * IntersectionEpsilon;
    CoordType dx1 = EdgeAAWidth * (v2.y - v1.y) / len1;
    CoordType dy1 = EdgeAAWidth * (v1.x - v2.x) / len1;
    CoordType dx2 = EdgeAAWidth * (v3.y - v2.y) / len2;
    CoordType dy2 = EdgeAAWidth * (v2.x - v3.x) / len2;
    bool      bevel = false;

    turn = fabsf(turn);

    if (turn < 0.125f)
    {
        if(len1 > len2) { xi = v2.x + dx1; yi = v2.y + dy1; }
        else            { xi = v2.x + dx2; yi = v2.y + dy2; }
    }
    else
    {
        if (Math2D::Intersection(v1.x + dx1, v1.y + dy1,
                                 v2.x + dx1, v2.y + dy1,
                                 v2.x + dx2, v2.y + dy2,
                                 v3.x + dx2, v3.y + dy2,
                                 &xi, &yi, epsilon))
        {
            CoordType d1 = Math2D::Distance(v2.x, v2.y, xi, yi);
            CoordType lim;
            if (left)
            {
                lim = EdgeAAWidth * 4.0f;
            }
            else
            {
                lim = ((len1 < len2) ? len1 : len2) / turn;
            }
            if(d1 > lim)
            {
                if (newVer2)
                {
                    CoordType k = left ? 2.0f : 0.0f;
                    xi          = v2.x + dx1 - k*dy1;
                    yi          = v2.y + dy1 + k*dx1;
                    newVer2->x  = v2.x + dx2 + k*dy2;
                    newVer2->y  = v2.y + dy2 - k*dx2;
                    bevel = true;
                }
                else
                {
                    lim /= d1;
                    xi = v2.x + (xi - v2.x) * lim;
                    yi = v2.y + (yi - v2.y) * lim;
                }
            }
        }
        else
        {
            xi = v2.x;
            yi = v2.y;
        }
    }
    newVer1->x = xi;
    newVer1->y = yi;
    return bevel;
}

void Tessellator::processFan(unsigned start, unsigned end)
{
    if (start == end) return;

    UPInt    i;
    unsigned i1;
    unsigned i2;
    unsigned nv = end - start;
    unsigned ev;
    TessVertex v1;
    EdgeAAType* e1;
    EdgeAAType* e2;

    i1 = end-1;
    StartFan.Clear();
    EndFan.Clear();
    for(i2 = start; i2 < end; ++i2)
    {
        e1 = &EdgeFans[i1];
        e2 = &EdgeFans[i2];
        if (verIdx(e1->rayVer->srcVer) == verIdx(e2->rayVer->srcVer))
        {
            if (styleIdx(e1->style) != styleIdx(e2->style))
            {
                StartFan.PushBack(i2);
                EndFan.PushBack(i1);
            }
        }
        else
        {
            if (e1->slope != e2->slope &&
                !styleIsLeft(e1->style) && styleIsLeft(e2->style))
            {
                StartFan.PushBack(i2);
                EndFan.PushBack(i1);
            }
        }
        i1 = i2;
    }

    if (StartFan.GetSize() == 0)
    {
        i2      = verIdx(EdgeFans[start].cntVer->srcVer);
        v1.x    = MeshVertices[i2].x;
        v1.y    = MeshVertices[i2].y;
        v1.Idx  = ~0U;
        v1.Styles[0] =
        v1.Styles[1] = styleIdx(EdgeFans[start].style);
        v1.Flags= TessStyleOpaque;
        v1.Mesh = 0xFFFFU;
        for(i = start; i < end; ++i)
        {
            EdgeFans[i].cntVer->aaVer = (unsigned)MeshVertices.GetSize();
        }
        MeshVertices.PushBack(v1);
        return;
    }

    EndFan.PushBack(EndFan[0]);

    unsigned endVer = (unsigned)StarVertices.GetSize();
    StarVertexType sv;
    sv.cntVer = verIdx(EdgeFans[start].cntVer->srcVer);

    for(i = 0; i < StartFan.GetSize(); ++i)
    {
        i1 = StartFan[i];
        i2 = EndFan[i+1];
        e1 = &EdgeFans[i1];
        e2 = &EdgeFans[i2];

        v1.Styles[0] = v1.Styles[1] = styleIdx(e1->style);
        if (verIdx(e1->rayVer->srcVer) != verIdx(e1->cntVer->srcVer) &&
            verIdx(e2->rayVer->srcVer) != verIdx(e1->cntVer->srcVer))
        {
            computeMiter(MeshVertices[verIdx(e1->rayVer->srcVer)],
                         MeshVertices[verIdx(e1->cntVer->srcVer)],
                         MeshVertices[verIdx(e2->rayVer->srcVer)],
                         &v1, 0);
        }
        else
        {
            v1.x = MeshVertices[verIdx(e1->cntVer->srcVer)].x;
            v1.y = MeshVertices[verIdx(e1->cntVer->srcVer)].y;
        }

        ev = (unsigned)MeshVertices.GetSize();
        if(i2 < i1) i2 += nv;
        for(; i1 <= i2; ++i1)
        {
            EdgeFans[(i1 < end) ? i1 : i1 - nv].cntVer->aaVer = ev;
        }
        v1.Idx     = ~0U;
        v1.Styles[0] =
        v1.Styles[1] = styleIdx(e1->style);
        v1.Flags   = TessStyleOpaque;
        v1.Mesh    = 0xFFFFU;
        sv.starVer = ev;
        MeshVertices.PushBack(v1);
        StarVertices.PushBack(sv);

        e2 = &EdgeFans[EndFan[i]];
        if(verIdx(e1->rayVer->srcVer) == verIdx(e2->rayVer->srcVer))
        {
            if ((e2->rayVer->aaVer & VisitedFlag) == 0)
            {
                InnerQuadType q;
                q.e1 = e1;
                q.e2 = e2;
                InnerQuads.PushBack(q);
                e1->cntVer->aaVer |= VisitedFlag;
            }
        }
        else
        {
            TessVertex v2;
            bool bevel = false;

            if (verIdx(e1->rayVer->srcVer) != verIdx(e1->cntVer->srcVer) &&
                verIdx(e2->rayVer->srcVer) != verIdx(e1->cntVer->srcVer))
            {
                bevel = computeMiter(MeshVertices[verIdx(e2->rayVer->srcVer)],
                                     MeshVertices[verIdx(e1->cntVer->srcVer)],
                                     MeshVertices[verIdx(e1->rayVer->srcVer)],
                                     &v1, &v2);
            }
            else
            {
                v1.x = MeshVertices[verIdx(e1->cntVer->srcVer)].x;
                v1.y = MeshVertices[verIdx(e1->cntVer->srcVer)].y;
            }

            unsigned vi1 = (unsigned)MeshVertices.GetSize();
            unsigned vi2 = vi1;
            v1.Idx       =
            v2.Idx       = ~0U;
            v1.Styles[0] =
            v1.Styles[1] = styleIdx(e2->style);
            v2.Styles[0] =
            v2.Styles[1] = styleIdx(e1->style);
            v1.Flags     =
            v2.Flags     = 0;
            v1.Mesh      =
            v2.Mesh      = 0xFFFFU;

            if (v1.Styles[0] != v2.Styles[0])
            {
                setMesh(v1.Styles[0], v2.Styles[1]);
            }

            MeshVertices.PushBack(v1);
            if (bevel)
            {
                vi2 = (unsigned)MeshVertices.GetSize();
                MeshVertices.PushBack(v2);
            }

            StarVertices.PushBack(StarVertices.Back());
            if (bevel)
            {
                StarVertices.PushBack(StarVertices.Back());
                StarVertices[StarVertices.GetSize() - 3].starVer = vi1;
                StarVertices[StarVertices.GetSize() - 2].starVer = vi2;
            }
            else
            {
                StarVertices[StarVertices.GetSize() - 2].starVer = vi1;
            }

            OuterEdgeType oe;
            oe.edge   = e1;
            oe.outVer = vi2;
            OuterEdges.PushBack(oe);
            oe.edge   = e2;
            oe.outVer = vi1 | VisitedFlag;
            OuterEdges.PushBack(oe);
        }
    }

    if (endVer+3 > StarVertices.GetSize())
    {
        StarVertices.CutAt(endVer);
    }
}

} // namespace Render
} // namespace Scaleform
}   // namespace f4m_14237fe90
