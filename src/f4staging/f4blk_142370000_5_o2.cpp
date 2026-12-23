// src/f4staging/f4blk_142370000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <math.h>

// @f4 0x142375060
namespace f4m_142375060 {
// Scaleform tessellator: transforms the mesh vertices of the tessellation by a 2x4 matrix and
// keeps the bounding box of the result. Field names and layout come from the 1.10.155 PDB.

namespace Scaleform
{
namespace Render
{

class LinearHeap;

struct PathType;
struct SrcVertexType;
struct EdgeType;
struct MonoChainType;
struct IntersectionType;
struct ScanChainType;
struct BaseLineType;
struct PendingEndType;
struct MonotoneType;
struct MonoVertexType;

// src: PDB 1.10.155
struct TessVertex
{
    float x;
    float y;
    unsigned int Idx;
    unsigned short Styles[2];
    unsigned short Flags;
    unsigned short Mesh;
};

// src: PDB 1.10.155
template <class T, int PageShiftLog2, int MaxPagesCount>
class ArrayPaged
{
public:
    enum
    {
        PageSize = 1 << PageShiftLog2,
        PageMask = PageSize - 1
    };

    T& operator[](uint64_t i) const { return Pages[i >> PageShiftLog2][i & PageMask]; }

    LinearHeap* pHeap;
    uint64_t Size;
    uint64_t NumPages;
    uint64_t MaxPages;
    T** Pages;
};

// src: PDB 1.10.155
template <class T>
class ArrayUnsafe
{
public:
    LinearHeap* pHeap;
    uint64_t Size;
    T* Data;
};

// src: PDB 1.10.155
template <class T>
struct Matrix2x4Data
{
    T M[2][4];
};

// src: PDB 1.10.155
template <class T>
struct Matrix2x4 : public Matrix2x4Data<T>
{
    inline void Transform(T* x, T* y) const
    {
        T tx = *x;
        T ty = *y;
        *x = this->M[0][0] * tx + this->M[0][1] * ty + this->M[0][3];
        *y = this->M[1][0] * tx + this->M[1][1] * ty + this->M[1][3];
    }
};

// src: PDB 1.10.155
struct TessBase
{
    void** vftable;
};

// src: PDB 1.10.155
class Tessellator : public TessBase
{
public:
    void FUN_142375060(const Matrix2x4<float>& m);

    LinearHeap* pHeap1;
    LinearHeap* pHeap2;
    int FillRule;
    float Epsilon;
    bool HasEpsilon;
    bool StrokerMode;
    bool InvasiveMerge;
    bool HasComplexFill;
    unsigned int VertexLimit;
    ArrayUnsafe<unsigned long> ComplexFlags;
    unsigned int MaxStyle;
    unsigned int unusedA;
    ArrayPaged<PathType, 4, 4> Paths;
    ArrayPaged<SrcVertexType, 4, 16> SrcVertices;
    unsigned int LastVertex;
    unsigned int unusedB;
    ArrayPaged<EdgeType, 4, 16> Edges;
    ArrayPaged<MonoChainType, 4, 16> MonoChains;
    ArrayUnsafe<MonoChainType*> MonoChainsSorted;
    ArrayPaged<unsigned int, 4, 16> Scanbeams;
    ArrayPaged<MonoChainType*, 4, 8> ActiveChains;
    ArrayPaged<MonoChainType*, 4, 8> InteriorChains;
    ArrayPaged<unsigned int, 4, 16> ValidChains;
    ArrayPaged<unsigned int, 4, 16> InteriorOrder;
    ArrayPaged<IntersectionType, 4, 4> Intersections;
    ArrayUnsafe<int> StyleCounts;
    float LastX;
    float MinX;
    float MinY;
    float MaxX;
    float MaxY;
    unsigned int unusedC;
    ArrayPaged<ScanChainType, 4, 8> ChainsBelow;
    ArrayPaged<ScanChainType, 4, 8> ChainsAbove;
    ArrayPaged<BaseLineType, 4, 4> BaseLines;
    ArrayPaged<PendingEndType, 4, 4> PendingEnds;
    ArrayPaged<MonotoneType, 4, 16> Monotones;
    ArrayPaged<MonoVertexType, 4, 16> MonoVertices;
    ArrayPaged<TessVertex, 4, 16> MeshVertices;
};

// src: Scaleform GFx 4.3.28, Render_Tessellator.cpp, Tessellator::Transform
// src: PDB 1.10.155
void Tessellator::FUN_142375060(const Matrix2x4<float>& m)
{
    MinX = 1.0e30f;
    MinY = 1.0e30f;
    MaxX = -1.0e30f;
    MaxY = -1.0e30f;

    for (uint64_t i = 0; i < MeshVertices.Size; i++)
    {
        TessVertex& v = MeshVertices[i];
        m.Transform(&v.x, &v.y);
        if (v.x < MinX)
            MinX = v.x;
        if (v.y < MinY)
            MinY = v.y;
        if (v.x > MaxX)
            MaxX = v.x;
        if (v.y > MaxY)
            MaxY = v.y;
    }
}

} // namespace Render
} // namespace Scaleform
}   // namespace f4m_142375060

// @f4 0x142375190
namespace f4m_142375190 {
// A matrix of 16-bit values allocated from a linear heap; elements are
// addressed row-major through Size. // src: PDB 1.10.155
struct ArrayMatrixUShort
{
    void* pHeap; // Scaleform::Render::LinearHeap*
    unsigned __int64 Size;
    unsigned short* Array;
};

// Returns the element at row i, column j of the matrix.
// Scaleform::Render::ArrayMatrix<unsigned short>::ValueAt // src: PDB 1.10.155
unsigned short FUN_142375190(ArrayMatrixUShort* m, unsigned __int64 i, unsigned __int64 j)
{
    return m->Array[j + i * m->Size];
}
}   // namespace f4m_142375190

// @f4 0x1423751b0
namespace f4m_1423751b0 {
// Reasoned: clears an array of 32-bit values (count at 0x08, data at 0x10).
struct FUN_1423751b0_Array
{
    void FUN_1423751b0();

    uint64_t  unk00;
    uint64_t  count; // 0x08
    uint32_t* data;  // 0x10
};

void FUN_1423751b0_Array::FUN_1423751b0()
{
    memset(data, 0, count * sizeof(uint32_t));
}
}   // namespace f4m_1423751b0

// @f4 0x1423751d0
namespace f4m_1423751d0 {
// src: PC_PDB_2019 0x1423751d0 (Scaleform/Render/Render_Tessellator.cpp)

namespace Scaleform {

typedef unsigned __int64 UPInt;
typedef unsigned short UInt16;

namespace Render {

class LinearHeap;

// src: Scaleform SDK (TessVertex)
struct TessVertex
{
    float x, y;
    UInt16 Idx[2];
    UInt16 Styles[2];
    UInt16 Flags;
    UInt16 Mesh;
};

// src: Scaleform SDK (ArrayPaged<T, PageSh, PtrPoolInc>)
template <class T, int PageSh, int PtrPoolInc>
class ArrayPaged
{
public:
    enum
    {
        PageSize = 1 << PageSh,
        PageMask = PageSize - 1
    };

    UPInt GetSize() const { return Size; }

    void PushBack(const T& val)
    {
        UPInt nb = Size >> PageSh;
        if (nb >= NumPages)
            allocPage(nb);
        Pages[nb][Size & PageMask] = val;
        ++Size;
    }

private:
    void allocPage(UPInt nb);

    LinearHeap* pHeap;      // 00
    UPInt Size;             // 08
    UPInt NumPages;         // 10
    UPInt MaxPages;         // 18
    T** Pages;              // 20
};

// src: Scaleform SDK (Tessellator, reduced)
class Tessellator
{
public:
    // src: Scaleform SDK (Tessellator::SrcVertexType)
    struct SrcVertexType
    {
        float x, y;
    };

    unsigned addEventVertex(const SrcVertexType& v1);

    char unk000[0x210];
    float LastX;                                    // 210
    char unk214[0x318 - 0x214];
    ArrayPaged<TessVertex, 4, 16> MeshVertices;     // 318
};

unsigned Tessellator::addEventVertex(const SrcVertexType& v1)
{
    float x = v1.x;
    if (x > LastX) {
        LastX = x;
        TessVertex v;
        v.x = x;
        v.y = v1.y;
        v.Idx[0] = v.Idx[1] = 0xFFFF;
        v.Styles[0] = v.Styles[1] = 0xFFFF;
        v.Flags = 2;
        v.Mesh = 0;
        MeshVertices.PushBack(v);
    }
    return (unsigned)MeshVertices.GetSize() - 1;
}

}
}
}   // namespace f4m_1423751d0

// @f4 0x142375570
namespace f4m_142375570 {
// src: PC_PDB_2019 0x142375570 (function name, class names)
// src: PDB 1.10.155 (member, parameter, local and helper names, layouts, base classes, template arguments, slot 0)
namespace Scaleform
{
    namespace Render
    {
        class LinearHeap;

        // src: PDB 1.10.155 (members, PushBack, Back, operator[], GetSize, dataPtr, allocPage)
        template <class T, int Shift, int PoolGrowth>
        class ArrayPaged
        {
        public:
            void PushBack(const T& val)
            {
                *dataPtr() = val;
                ++Size;
            }

            unsigned __int64 GetSize() const { return Size; }

            T& operator[](unsigned __int64 i) { return Pages[i >> Shift][i & ((1 << Shift) - 1)]; }
            T& Back() { return (*this)[Size - 1]; }

        private:
            // the slot for the next element, adding a page when the last one is full
            T* dataPtr()
            {
                unsigned __int64 nb = Size >> Shift;
                if (nb >= NumPages)
                {
                    allocPage(nb);
                }
                return Pages[nb] + (Size & ((1 << Shift) - 1));
            }

            void allocPage(unsigned __int64 nb);

            LinearHeap* pHeap;
            unsigned __int64 Size;
            unsigned __int64 NumPages;
            unsigned __int64 MaxPages;
            T** Pages;
        };

        // src: PDB 1.10.155 (slot 0)
        class TessBase
        {
        public:
            virtual ~TessBase();
        };

        // src: PDB 1.10.155 (base, members, nested types, addPendingEnd)
        class Tessellator : public TessBase
        {
        public:
            // src: PDB 1.10.155 (members)
            struct BaseLineType
            {
                float y;
                unsigned int styleLeft;
                unsigned int vertexLeft;
                unsigned int vertexRight;
                unsigned int firstChain;
                unsigned int numChains;
                unsigned int leftAbove;
            };

            // src: PDB 1.10.155 (members)
            struct MonotoneType
            {
                uint8_t unknown000[0x14];
                unsigned int style;
                BaseLineType* lowerBase;
            };

            // src: PDB 1.10.155 (member)
            struct MonoChainType
            {
                uint8_t unknown000[0x1c];
                unsigned short leftBelow;
                uint8_t unknown01e[0xe];
            };

            // src: PDB 1.10.155 (members)
            struct ScanChainType
            {
                MonoChainType* chain;
                MonotoneType* monotone;
                unsigned int vertex;
            };

            // src: PDB 1.10.155 (members)
            struct PendingEndType
            {
                unsigned int vertex;
                MonotoneType* monotone;
            };

            void addPendingEnd(ScanChainType* dst, ScanChainType* pending, float y);

            uint8_t unknown008[0x270];
            ArrayPaged<BaseLineType, 4, 4> BaseLines;
            ArrayPaged<PendingEndType, 4, 4> PendingEnds;
            uint8_t unknown2c8[0x2a0];
        };

        // a chain ending inside a styled monotone piece: the piece gets its lower base line (made on the first such end)
        // and the end is queued under it
        void Tessellator::addPendingEnd(ScanChainType* dst, ScanChainType* pending, float y)
        {
            if (dst && dst->monotone && dst->monotone->style)
            {
                MonotoneType* m = dst->monotone;
                if (m->lowerBase == 0)
                {
                    BaseLineType lowerBase;
                    lowerBase.y = y;
                    lowerBase.styleLeft = pending->chain->leftBelow;
                    lowerBase.vertexLeft = dst->vertex;
                    lowerBase.vertexRight = ~0U;
                    lowerBase.firstChain = (unsigned int)PendingEnds.GetSize();
                    lowerBase.numChains = 0;
                    lowerBase.leftAbove = ~0U;
                    BaseLines.PushBack(lowerBase);
                    m->lowerBase = &BaseLines.Back();
                }
                PendingEndType pe;
                pe.vertex = pending->vertex;
                pe.monotone = pending->monotone;
                PendingEnds.PushBack(pe);
                ++m->lowerBase->numChains;
            }
        }
    }
}
}   // namespace f4m_142375570

// @f4 0x1423756a0
namespace f4m_1423756a0 {
// A pair of 28-bit IDs.  src: reasoned name
struct Link {
    uint32_t from;
    uint32_t to;
};

// A block queue of links, 16 per block.  src: reasoned name
struct LinkQueue {
    void* unknown000;
    uint64_t size;
    uint64_t blockCount;
    void* unknown018;
    Link** blocks;
};

void FUN_142376bd0(LinkQueue* queue, uint64_t block);

// src: reasoned name
struct Graph {
    char unknown000[0x4c0];
    LinkQueue links;
};

// Queues a link between two different IDs.  src: reasoned name
void FUN_1423756a0(Graph* graph, uint32_t from, uint32_t to)
{
    Link link;
    link.from = from & 0xfffffff;
    link.to = to & 0xfffffff;
    if (link.from == link.to)
        return;
    LinkQueue* queue = &graph->links;
    uint64_t block = queue->size >> 4;
    if (block >= queue->blockCount)
        FUN_142376bd0(queue, block);
    queue->blocks[block][(uint32_t)queue->size & 0xf] = link;
    ++queue->size;
}
}   // namespace f4m_1423756a0

// @f4 0x142375720
namespace f4m_142375720 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_Tessellator.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x142375720
namespace Scaleform {
typedef size_t              UPInt;
typedef ptrdiff_t           SPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef unsigned short      UInt16;
typedef unsigned long       UInt32;
}
namespace Scaleform { namespace Render {
typedef float CoordType;
namespace Math2D
{
inline CoordType Distance(CoordType x1, CoordType y1,
                          CoordType x2, CoordType y2)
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
    return sqrtf(dx*dx + dy*dy);
}
template<class V1, class V2, class V3>
inline CoordType TurnRatio(const V1& v1, const V2& v2, const V3& v3,
                           CoordType len1, CoordType len2)
{
    CoordType ax = v2.x - v1.x;
    CoordType ay = v2.y - v1.y;
    CoordType bx = v3.x - v2.x;
    CoordType by = v3.y - v2.y;
    CoordType a = (ax*bx + ay*by) / (len1 * len2 * 2);
    if(bx*ay > by*ax) a = 1-a;
    return a - 0.5f;
}
inline bool Intersection(CoordType ax, CoordType ay,
                         CoordType bx, CoordType by,
                         CoordType cx, CoordType cy,
                         CoordType dx, CoordType dy,
                         CoordType* x, CoordType* y,
                         CoordType epsilon)
{
    CoordType na  = (ay-cy) * (dx-cx) - (ax-cx) * (dy-cy);
    CoordType den = (bx-ax) * (dy-cy) - (by-ay) * (dx-cx);
    if(fabsf(den) < epsilon)
    {
        return false;
    }
    CoordType u = na / den;
    *x = ax + u * (bx-ax);
    *y = ay + u * (by-ay);
    return true;
}
}}}
namespace Scaleform { namespace Render {
class LinearHeap
{
public:
private:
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
    UPInt GetSize() const
    {
        return Size;
    }
    const T& operator [] (UPInt i) const
    {
        return Pages[i >> PageShift][i & PageMask];
    }
private:
    LinearHeap* pHeap;
    UPInt       Size;
    UPInt       NumPages;
    UPInt       MaxPages;
    T**         Pages;
};
template<class T, unsigned PageSh, unsigned PtrPoolInc> class ArrayJagged
{
    struct ArrayType
    {
        UPInt   Size;
        UPInt   NumPages;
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
    void PushBack(UPInt i, const T& val)
    {
        *dataPtr(i) = val;
        ++Arrays[i].Size;
    }
private:
    void allocPage(ArrayType* a, UPInt nb)
    ;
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
template<class T> class ArrayUnsafe
{
public:
private:
    LinearHeap* pHeap;
    UPInt       Size;
    T*          Array;
};
template<class T> class ArrayMatrix
{
public:
private:
    LinearHeap* pHeap;
    UPInt       Size;
    T*          Array;
};
}}
namespace Scaleform { namespace Render {
struct TessMesh
{
};
struct TessVertex
{
    CoordType x, y;
    unsigned  Idx;
    UInt16    Styles[2];
    UInt16    Flags;
};
class TessBase
{
public:
    virtual unsigned    GetVertices(TessMesh* mesh, TessVertex* vertices, unsigned num) const = 0;
};
}}
namespace Scaleform { namespace Render {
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
    };
    struct MonoVertexType
    {
    };
    struct TriangleType
    {
        union
        {
            struct { unsigned v1, v2, v3; } t;
        } d;
    };
private:
    static inline unsigned verIdx(unsigned v)        { return v & 0x0FFFFFFF; }
    struct PathType
    {
    };
    struct EdgeType
    {
    };
    struct MonoChainType
    {
    };
    struct IntersectionType
    {
    };
    struct BaseLineType
    {
    };
    struct MonotoneType
    {
    };
    struct ScanChainType
    {
    };
    struct PendingEndType
    {
    };
    struct StrokerEdgeType
    {
        unsigned node1, node2;
    };
public:
private:
    typedef ArrayPaged<SrcVertexType, 4, 16>   SrcVertexArray;
    typedef ArrayPaged<TessVertex, 4, 16>      MeshVertexArray;
    typedef ArrayPaged<MonoChainType*, 4, 8>   ChainPtrArray;
    typedef ArrayPaged<ScanChainType, 4, 8>    ScanChainArray;
    typedef ArrayPaged<PendingEndType, 4, 4>   PendingEndArray;
    typedef ArrayJagged<TriangleType, 4, 16>   TriangleArray;
    unsigned addStrokerJoin(const StrokerEdgeType* e1, const StrokerEdgeType* e2);
    void     emitStrokerVertex(CoordType x, CoordType y);
    LinearHeap*                                 pHeap1;
    LinearHeap*                                 pHeap2;
    FillRuleType                                FillRule;
    CoordType                                   Epsilon;
    unsigned                                    VertexLimit;
    ArrayUnsafe<UInt32>                         ComplexFlags;
    unsigned                                    MaxStyle;
    ArrayPaged<PathType, 4, 4>                  Paths;
    SrcVertexArray                              SrcVertices;
    unsigned                                    LastVertex;
    ArrayPaged<EdgeType, 4, 16>                 Edges;
    ArrayPaged<MonoChainType, 4, 16>            MonoChains;
    ArrayUnsafe<MonoChainType*>                 MonoChainsSorted;
    ArrayPaged<unsigned, 4, 16>                 Scanbeams;
    ChainPtrArray                               ActiveChains;
    ChainPtrArray                               InteriorChains;
    ArrayPaged<unsigned, 4, 16>                 ValidChains;
    ArrayPaged<unsigned, 4, 16>                 InteriorOrder;
    ArrayPaged<IntersectionType, 4, 4>          Intersections;
    ArrayUnsafe<int>                            StyleCounts;
    CoordType                                   LastX;
    CoordType                                   MinX;
    CoordType                                   MinY;
    CoordType                                   MaxX;
    CoordType                                   MaxY;
    ScanChainArray                              ChainsBelow;
    ScanChainArray                              ChainsAbove;
    ArrayPaged<BaseLineType, 4, 4>              BaseLines;
    PendingEndArray                             PendingEnds;
    ArrayPaged<MonotoneType, 4, 16>             Monotones;
    ArrayPaged<MonoVertexType, 4, 16>           MonoVertices;
    MeshVertexArray                             MeshVertices;
    ArrayMatrix<UInt16>                         StyleMatrix;
    ArrayPaged<TessMesh, 4, 4>                  Meshes;
    TriangleArray                               MeshTriangles;
    unsigned                                    MonoStyle;
    unsigned                                    MeshIdx;
    unsigned                                    FactorOneFlag;
    CoordType                                   EdgeAAWidth;
    bool                                        EdgeAAFlag;
    CoordType                                   IntersectionEpsilon;
};
}}
namespace Scaleform { namespace Render {
unsigned Tessellator::addStrokerJoin(const StrokerEdgeType* e1, const StrokerEdgeType* e2)
{
    unsigned refVertex = verIdx(e1->node2);
    const TessVertex& v1 = MeshVertices[verIdx(e1->node1)];
    const TessVertex& v2 = MeshVertices[refVertex];
    const TessVertex& v3 = MeshVertices[verIdx(e2->node2)];
    CoordType width = -2*EdgeAAWidth;
    CoordType len1 = Math2D::Distance(v1, v2);
    CoordType len2 = Math2D::Distance(v2, v3);
    CoordType turn = Math2D::TurnRatio(v1, v2, v3, len1, len2);
    CoordType epsilon = (len1 + len2) * IntersectionEpsilon;
    CoordType dx1 = width * (v1.y - v2.y) / len1;
    CoordType dy1 = width * (v2.x - v1.x) / len1;
    CoordType dx2 = width * (v2.y - v3.y) / len2;
    CoordType dy2 = width * (v3.x - v2.x) / len2;
    CoordType xi = v2.x;
    CoordType yi = v2.y;
    unsigned nv = 1;
    if (fabsf(turn) < 0.125f)
    {
        if(len1 > len2) emitStrokerVertex(v2.x + dx1, v2.y + dy1);
        else            emitStrokerVertex(v2.x + dx2, v2.y + dy2);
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
            if(turn > 0)
            {
                lim = ((len1 < len2) ? len1 : len2) / turn;
                if(d1 > lim)
                {
                    emitStrokerVertex(v2.x + dx1, v2.y + dy1);
                    emitStrokerVertex(v2.x + dx2, v2.y + dy2);
                    nv = 2;
                }
                else
                {
                    emitStrokerVertex(xi, yi);
                }
            }
            else
            {
                lim = -width * 4;
                if(d1 <= lim)
                {
                    emitStrokerVertex(xi, yi);
                }
                else
                {
                    emitStrokerVertex(v2.x + dx1 - 2*dy1, v2.y + dy1 + 2*dx1);
                    emitStrokerVertex(v2.x + dx2 + 2*dy2, v2.y + dy2 - 2*dx2);
                    TriangleType tri;
                    tri.d.t.v1 = refVertex;
                    tri.d.t.v2 = (unsigned)MeshVertices.GetSize() - 2;
                    tri.d.t.v3 = (unsigned)MeshVertices.GetSize() - 1;
                    MeshTriangles.PushBack(0, tri);
                    nv = 2;
                }
            }
        }
        else
        {
            emitStrokerVertex(v2.x + dx1, v2.y + dy1);
            emitStrokerVertex(v2.x + dx2, v2.y + dy2);
            nv = 2;
        }
    }
    return nv;
}
}}
}   // namespace f4m_142375720

// @f4 0x142375bc0
namespace f4m_142375bc0 {
struct LinearHeap;

// Allocates size bytes from the heap's current page.
void* FUN_14207ffe0(LinearHeap* heap, size_t size);

struct WordArray {
    LinearHeap* heap;
    size_t count;
    uint32_t* data;

    void Resize(size_t newCount)
    {
        if (newCount > count) {
            uint32_t* newData = static_cast<uint32_t*>(FUN_14207ffe0(heap, newCount * sizeof(uint32_t)));
            memset(newData, 0, newCount * sizeof(uint32_t));
            if (data && count)
                memcpy(newData, data, count * sizeof(uint32_t));
            data = newData;
        }
        count = newCount;
    }
};

struct IndexBitSet {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    uint8_t unk20;
    uint8_t unk21;
    uint8_t unk22;
    uint8_t modified;
    WordArray words;
    uint32_t maxIndex;

    void FUN_142375bc0(uint32_t index, bool set);
};

// Grows the word array until it covers the index, optionally sets the bit, and tracks the largest index seen.
void IndexBitSet::FUN_142375bc0(uint32_t index, bool set)
{
    if (index == 0)
        return;
    size_t bit = index;
    while (words.count * 32 <= bit)
        words.Resize(words.count ? words.count * 2 : 8);
    if (set) {
        words.data[bit >> 5] |= 1 << (index & 31);
        modified = 1;
    }
    if (maxIndex < index)
        maxIndex = index;
}
}   // namespace f4m_142375bc0

// @f4 0x142375cd0
namespace f4m_142375cd0 {
// src: PC_PDB_2019 0x142375cd0
// Scaleform::Render::Tessellator::addTriangleAA(MonoVertexType*, MonoVertexType*,
// MonoVertexType*, CoordType), from Scaleform/Render/Render_Tessellator.cpp.
// This build has SF_RENDER_ENABLE_EDGEAA and SF_RENDER_ENABLE_MOUNTAINS.

// Grows the page pointer table of one array in a jagged array.
void InsertSplitArenaPointerTableBlock(void* const* pArenaRef,
                                       size_t* pBlock, size_t page);

namespace Scaleform {
namespace Render {

typedef float    CoordType;
typedef int16_t  SInt16;
typedef uint16_t UInt16;
typedef size_t   UPInt;

const CoordType MaxCoord =  1.0e30f;
const CoordType MinCoord = -1.0e30f;

namespace Math2D
{

// Signed area of the triangle (v1, v2, v); positive means counterclockwise.
template<class V1, class V2, class V3>
inline CoordType CrossProduct(const V1& v1, const V2& v2, const V3& v)
{
    return (v.x - v2.x)*(v2.y - v1.y) - (v.y - v2.y)*(v2.x - v1.x);
}

} // namespace Math2D

class LinearHeap
{
public:
    void* Alloc(UPInt size);
};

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

    void PushBack(const T& val)
    {
        *dataPtr() = val;
        ++Size;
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

template<class T>
class ArrayUnsafe
{
private:
    LinearHeap* pHeap;
    size_t      Size;
    T*          Array;
};

// Fixed n-by-n matrix of style flags kept in the linear heap.
template<class T>
class ArrayMatrix
{
public:
    typedef T ValueType;

    __forceinline void Resize(UPInt size)
    {
        Size = size;
        Array = (T*)pHeap->Alloc(size * size * sizeof(T));
        memset(Array, 0xFF, size * size * sizeof(T));
    }

private:
    LinearHeap* pHeap;
    UPInt       Size;
    T*          Array;
};

// Array of independently growing arrays, used for the per-mesh triangles.
template<class T, unsigned PageSh, unsigned PtrPoolInc>
class ArrayJagged
{
public:
    enum PageScale_e
    {
        PageShift = PageSh,
        PageSize  = 1 << PageShift,
        PageMask  = PageSize - 1
    };

    typedef T ValueType;

    void AddArray();

    void PushBack(UPInt i, const T& val)
    {
        *dataPtr(i) = val;
        ++Arrays[i].Size;
    }

private:
    struct ArrayType
    {
        UPInt   Size;
        UPInt   NumPages;
        UPInt   MaxPages;
        T**     Pages;
    };

    void allocPage(ArrayType* a, UPInt nb)
    {
        InsertSplitArenaPointerTableBlock((void* const*)this, (UPInt*)a, nb);
    }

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

struct TessVertex
{
    CoordType x, y;
    unsigned  Idx;
    UInt16    Styles[2];
    UInt16    Flags;
    UInt16    Mesh;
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
    struct ScanChainType;
    struct BaseLineType;
    struct PendingEndType;
    struct TmpEdgeAAType;
    struct EdgeAAType;
    struct OuterEdgeType;
    struct StrokerEdgeType;
    struct InnerQuadType;
    struct StarVertexType;

    struct MonotoneType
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
        }               d;
        unsigned        style;
        BaseLineType*   lowerBase;
    };

    static unsigned verIdx(unsigned v)
    {
        return v & 0x0FFFFFFF;
    }

    unsigned emitVertex(unsigned meshIdx, unsigned ver, unsigned style, unsigned flags);
    void     moveVertexAA(const TessVertex& refVer, TessVertex* aaVer,
                          const TessVertex& v2, const TessVertex& v3);
    void     addTriangleAA(MonoVertexType* v1, MonoVertexType* v2,
                           MonoVertexType* v3, CoordType cp);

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

//-----------------------------------------------------------------------
void Tessellator::addTriangleAA(MonoVertexType* v1,
                                MonoVertexType* v2,
                                MonoVertexType* v3,
                                CoordType cp)
{
    // The new monotone-mountains triangulation passes a zero cross product.
    (void)cp;

    TriangleType tri;
    if (EdgeAAFlag)
    {
        const TessVertex& refV1 = MeshVertices[verIdx(v1->srcVer)];
        const TessVertex& refV2 = MeshVertices[verIdx(v2->srcVer)];
        const TessVertex& refV3 = MeshVertices[verIdx(v3->srcVer)];
        TessVertex* aaV1 = &MeshVertices[verIdx(v1->aaVer)];
        TessVertex* aaV2 = &MeshVertices[verIdx(v2->aaVer)];
        TessVertex* aaV3 = &MeshVertices[verIdx(v3->aaVer)];

        // Move the anti-aliasing vertices inward while they sit outside
        // the opposite edge of the triangle.
        //------------------
        if (Math2D::CrossProduct(refV2, refV3, *aaV1) >= 0)
            moveVertexAA(refV1, aaV1, refV2, refV3);

        if (Math2D::CrossProduct(refV3, refV1, *aaV2) >= 0)
            moveVertexAA(refV2, aaV2, refV3, refV1);

        if (Math2D::CrossProduct(refV1, refV2, *aaV3) >= 0)
            moveVertexAA(refV3, aaV3, refV1, refV2);

        tri.d.m.v1 = v1;
        tri.d.m.v2 = v2;
        tri.d.m.v3 = v3;
    }
    else
    {
        tri.d.t.v1 = emitVertex(MeshIdx, verIdx(v1->srcVer), MonoStyle, FactorOneFlag);
        tri.d.t.v2 = emitVertex(MeshIdx, verIdx(v2->srcVer), MonoStyle, FactorOneFlag);
        tri.d.t.v3 = emitVertex(MeshIdx, verIdx(v3->srcVer), MonoStyle, FactorOneFlag);
    }
    MeshTriangles.PushBack(MeshIdx, tri);
}

} // namespace Render
} // namespace Scaleform
}   // namespace f4m_142375cd0

// @f4 0x142375fe0
namespace f4m_142375fe0 {
extern void* FUN_14207ffe0(void*, size_t);
// src: REASONED from the split arena and table arguments, doubling growth, and installed pointer.
void InsertSplitArenaPointerTableBlock(void* const* arena, uintptr_t* table, size_t index) {
    if(index >= table[2]) {
        if(table[3]) {
            void* storage=FUN_14207ffe0(*arena, 16*table[2]);
            memcpy(storage,reinterpret_cast<const void*>(table[3]),8*table[1]);
            table[3]=reinterpret_cast<uintptr_t>(storage);
            table[2]*=2;
        } else {
            table[2]=16;
            table[3]=reinterpret_cast<uintptr_t>(FUN_14207ffe0(*arena,128));
        }
    }
    void* entry=FUN_14207ffe0(*arena,0x180);
    reinterpret_cast<void**>(table[3])[index]=entry;
    ++table[1];
}
}   // namespace f4m_142375fe0
