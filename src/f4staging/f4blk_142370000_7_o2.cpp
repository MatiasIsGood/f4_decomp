// src/f4staging/f4blk_142370000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <cstdint>
#include <math.h>

// @f4 0x1423770d0
namespace f4m_1423770d0 {
// src: PC_PDB_2019 0x1423770d0
// Scaleform::Render::Tessellator::clearHeap1(), from
// Scaleform/Render/Render_Tessellator.cpp.

namespace Scaleform {
namespace Render {

// The linear heap the tessellator takes its pages from. Only Clear() is used
// here; the fields before pPagePool are kept so the layout is the real one.
struct PageType
{
    unsigned char* pStart;
    unsigned char* pEnd;
    unsigned char* pFree;
};

class LinearHeap
{
public:
    void Clear()
    {
        for (size_t i = 0; i < MaxPages; ++i)
        {
            pPagePool[i].pFree = pPagePool[i].pStart;
        }
        pLastPage = pPagePool;
    }

private:
    void*   pHeap;
    size_t  Granularity;
    PageType* pPagePool;
    PageType* pLastPage;
    size_t  MaxPages;
};

// Page-based array used by the tessellator; releasing it only drops the
// bookkeeping, because the pages live in the linear heap above.
template<class T, unsigned PageSh, unsigned PtrPoolInc>
class ArrayPaged
{
public:
    void ClearAndRelease()
    {
        Size = NumPages = MaxPages = 0;
        Pages = 0;
    }

private:
    LinearHeap* pHeap;
    size_t      Size;
    size_t      NumPages;
    size_t      MaxPages;
    T**         Pages;
};

// Unsafe array; its storage also lives in the linear heap.
template<class T>
class ArrayUnsafe
{
public:
    void ClearAndRelease()
    {
        Size = 0;
        Array = 0;
    }

private:
    LinearHeap* pHeap;
    size_t      Size;
    T*          Array;
};

// Jagged array of per-mesh triangle pages.
template<class T, unsigned PageSh, unsigned PtrPoolInc>
class ArrayJagged
{
public:
    void ClearAndRelease()
    {
        Arrays = 0;
        NumArrays = MaxArrays = 0;
    }

private:
    LinearHeap* pHeap;
    void*       Arrays;
    size_t      NumArrays;
    size_t      MaxArrays;
};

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
    struct TmpEdgeAAType;
    struct EdgeAAType;
    struct OuterEdgeType;
    struct StrokerEdgeType;
    struct InnerQuadType;
    struct StarVertexType;
    struct TriangleType;
    struct TessMesh;
    struct TessVertex;

private:
    void clearHeap1();

    LinearHeap*                                 pHeap1;
    LinearHeap*                                 pHeap2;
    FillRuleType                                FillRule;
    float                                       Epsilon;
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

    float                                       LastX;
    float                                       MinX;
    float                                       MinY;
    float                                       MaxX;
    float                                       MaxY;

    ArrayPaged<ScanChainType, 4, 8>             ChainsBelow;
    ArrayPaged<ScanChainType, 4, 8>             ChainsAbove;
    ArrayPaged<BaseLineType, 4, 4>              BaseLines;
    ArrayPaged<PendingEndType, 4, 4>            PendingEnds;

    ArrayPaged<MonotoneType, 4, 16>             Monotones;
    ArrayPaged<MonoVertexType, 4, 16>           MonoVertices;
    ArrayPaged<TessVertex, 4, 16>               MeshVertices;

    ArrayUnsafe<unsigned short>                 StyleMatrix;
    ArrayPaged<TessMesh, 4, 4>                  Meshes;
    ArrayJagged<TriangleType, 4, 16>            MeshTriangles;

    unsigned                                    MonoStyle;
    unsigned                                    MeshIdx;
    unsigned                                    FactorOneFlag;

    float                                       EdgeAAWidth;
    bool                                        EdgeAAFlag;
    float                                       IntersectionEpsilon;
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

void Tessellator::clearHeap1()
{
    Paths.ClearAndRelease();
    SrcVertices.ClearAndRelease();
    Edges.ClearAndRelease();
    MonoChains.ClearAndRelease();
    MonoChainsSorted.ClearAndRelease();
    Scanbeams.ClearAndRelease();
    ActiveChains.ClearAndRelease();
    InteriorChains.ClearAndRelease();
    ValidChains.ClearAndRelease();
    InteriorOrder.ClearAndRelease();
    Intersections.ClearAndRelease();
    StyleCounts.ClearAndRelease();
    ChainsBelow.ClearAndRelease();
    ChainsAbove.ClearAndRelease();
    BaseLines.ClearAndRelease();
    PendingEnds.ClearAndRelease();
    MeshTriangles.ClearAndRelease();

    LeftChain.ClearAndRelease();
    RightChain.ClearAndRelease();
    EdgeFans.ClearAndRelease();
    StartFan.ClearAndRelease();
    TmpEdgeFan.ClearAndRelease();
    EndFan.ClearAndRelease();
    OuterEdges.ClearAndRelease();
    StrokerEdges.ClearAndRelease();
    MonoStack.ClearAndRelease();
    InnerQuads.ClearAndRelease();
    StarVertices.ClearAndRelease();
    pHeap1->Clear();
}

} // namespace Render
} // namespace Scaleform
}   // namespace f4m_1423770d0

// @f4 0x1423773e0
namespace f4m_1423773e0 {
struct Object
{
    uint8_t unknown000[0xc];
    float unknown00c;
    float unknown010;
};

bool FUN_1423773e0(Object* first, Object* second)
{
    if (first->unknown00c != second->unknown00c)
        return second->unknown00c > first->unknown00c;
    return first->unknown010 < second->unknown010;
}
}   // namespace f4m_1423773e0

// @f4 0x142377410
namespace f4m_142377410 {
struct TargetStruct
{
    uint8_t unk00[0x10];
    float unk10;
    uint32_t unk14;
};

extern "C" bool FUN_142377410(TargetStruct* self, TargetStruct* other)
{
    if (self->unk10 == other->unk10)
    {
        return (self->unk14 < other->unk14);
    }

    return (other->unk10 > self->unk10);
}
}   // namespace f4m_142377410

// @f4 0x142377440
namespace f4m_142377440 {
// An object with a float key at +8.
struct FloatKey_142377440
{
	void* unk00;
	float m_key;  // 08

	bool FUN_142377440(const FloatKey_142377440& a_other) const;
};

// True when the other object's key is greater than this one's.
bool FloatKey_142377440::FUN_142377440(const FloatKey_142377440& a_other) const
{
	return a_other.m_key > m_key;
}
}   // namespace f4m_142377440

// @f4 0x142377450
namespace f4m_142377450 {
// Item keyed by a 3D position stored at 0x08.
struct PositionedItem
{
    void* owner;
    float x;  // 0x08
    float y;  // 0x0c
    float z;  // 0x10
};

// Orders items by position: x, then y, then z.
bool FUN_142377450(const PositionedItem* first, const PositionedItem* second)
{
    if (first->x != second->x)
        return first->x < second->x;
    if (first->y != second->y)
        return first->y < second->y;
    return first->z < second->z;
}
}   // namespace f4m_142377450

// @f4 0x142377490
namespace f4m_142377490 {
bool FUN_142377490(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg2);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value1);
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(value2);
    if (value3 != value4) {
        return value3 < value4;
    }
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(value2 + 0x8);
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(value1 + 0x8);
    return value6 < value5;
}
}   // namespace f4m_142377490

// @f4 0x1423774b0
namespace f4m_1423774b0 {
struct FormIdPair_1423774b0
{
    uint32_t first;   
    uint32_t second;  
};

bool FUN_1423774b0(const FormIdPair_1423774b0* a, const FormIdPair_1423774b0* b)
{
    uint32_t aFirst = a->first & 0x0FFFFFFF;
    uint32_t bFirst = b->first & 0x0FFFFFFF;

    if (aFirst != bFirst)
        return aFirst < bFirst;

    uint32_t aSecond = a->second & 0x0FFFFFFF;
    uint32_t bSecond = b->second & 0x0FFFFFFF;
    return aSecond < bSecond;
}
}   // namespace f4m_1423774b0

// @f4 0x1423774f0
namespace f4m_1423774f0 {
extern "C" {
    bool FUN_1423774f0(uint32_t* param_rcx, uint32_t param_rdx);
}

extern "C" bool FUN_1423774f0(uint32_t* param_rcx, uint32_t param_rdx) {
    uint32_t val_rcx = *param_rcx & 0x0FFFFFFF;
    uint32_t val_rdx = param_rdx & 0x0FFFFFFF;

    return val_rcx < val_rdx;
}
}   // namespace f4m_1423774f0

// @f4 0x142377510
namespace f4m_142377510 {
// src: PC_PDB_2019 0x142377510

namespace Scaleform { namespace Render {

struct MonoVertexType {
    uint32_t unk00;
};

struct MeshVertex {
    uint8_t unk00[0x08];
    uint32_t EdgeStart; // +0x08
    uint8_t unk0c[0x06];
    uint16_t EdgeCount; // +0x12
};

struct EdgeAAType {
    MonoVertexType* pV1; // +0x00
    MonoVertexType* pV2; // +0x08
    uint16_t Style;      // +0x10
    uint16_t unk12;      // +0x12
    uint32_t unk14;      // +0x14
};

template <typename T, int PageShift = 4>
struct ArrayPaged {
    uint8_t unk00[0x08];
    uintptr_t Size;  // +0x08
    uint8_t unk10[0x10];
    T** Pages;       // +0x20

    T& operator[](uintptr_t i) const {
        return Pages[i >> PageShift][i & ((1 << PageShift) - 1)];
    }
};

template <typename T>
struct ArrayUnsafe {
    uint8_t unk00[0x10];
    T* Data; // +0x10
};

struct Tessellator {
    uint8_t unk00[0x318];
    ArrayPaged<MeshVertex, 4> MeshVertices; // +0x318
    uint8_t unk340[0xF0];
    ArrayUnsafe<EdgeAAType> EdgeFans;       // +0x430

    void collectFanEdges(const ArrayPaged<MonoVertexType*, 4>* chain,
                         const ArrayPaged<MonoVertexType*, 4>* oppos,
                         uint32_t style);
};

void Tessellator::collectFanEdges(const ArrayPaged<MonoVertexType*, 4>* chain,
                                  const ArrayPaged<MonoVertexType*, 4>* oppos,
                                  uint32_t style) {
    MonoVertexType* prev = oppos->Size ? (*oppos)[0] : (*chain)[chain->Size - 1];
    MonoVertexType* curr = (*chain)[0];
    if (chain->Size) {
        uint16_t oppStyle = static_cast<uint16_t>(style) ^ 0x8000;
        uintptr_t i = 1;
        do {
            MonoVertexType* next;
            if (i < chain->Size) {
                next = (*chain)[i];
            } else if (oppos->Size) {
                next = (*oppos)[oppos->Size - 1];
            } else {
                next = (*chain)[0];
            }
            MeshVertex& mv = MeshVertices[curr->unk00 & 0xfffffff];
            EdgeAAType* e = &EdgeFans.Data[mv.EdgeStart + mv.EdgeCount];
            e->pV1 = curr;
            e->pV2 = prev;
            e->unk12 = 0;
            e->Style = style;
            ++e;
            e->pV1 = curr;
            e->pV2 = next;
            e->unk12 = 0;
            e->Style = oppStyle;
            mv.EdgeCount += 2;
            prev = curr;
            curr = next;
            ++i;
        } while (i - 1 < chain->Size);
    }
}

}} // namespace Scaleform::Render
}   // namespace f4m_142377510

// @f4 0x142377680
namespace f4m_142377680 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_Tessellator.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x142377680
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef unsigned short      UInt16;
typedef unsigned long       UInt32;
}
namespace Scaleform { namespace Render {
typedef float CoordType;
}}
namespace Scaleform { namespace Render {
class LinearHeap
{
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
    void Clear()
    {
        Size = 0;
    }
    void PushBack(const T& val)
    {
        *dataPtr() = val;
        ++Size;
    }
    UPInt GetSize() const
    {
        return Size;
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
template<class T, unsigned PageSh, unsigned PtrPoolInc> class ArrayJagged
{
    struct ArrayType
    {
    };
private:
    LinearHeap* pHeap;
    ArrayType*  Arrays;
    UPInt       NumArrays;
    UPInt       MaxArrays;
};
template<class T> class ArrayUnsafe
{
private:
    LinearHeap* pHeap;
    UPInt       Size;
    T*          Array;
};
template<class T> class ArrayMatrix
{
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
        unsigned        srcVer;
        MonoVertexType* next;
    };
    struct TriangleType
    {
    };
private:
    enum
    {
        LeftFlag    = 0x80000000U,
        VisitedFlag = 0x40000000U
    };
    static inline bool     isLeft(unsigned v)        { return (v & LeftFlag) != 0; }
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
    };
    struct ScanChainType
    {
    };
    struct PendingEndType
    {
    };
private:
    typedef ArrayPaged<SrcVertexType, 4, 16>   SrcVertexArray;
    typedef ArrayPaged<TessVertex, 4, 16>      MeshVertexArray;
    typedef ArrayPaged<MonoChainType*, 4, 8>   ChainPtrArray;
    typedef ArrayPaged<ScanChainType, 4, 8>    ScanChainArray;
    typedef ArrayPaged<PendingEndType, 4, 4>   PendingEndArray;
    typedef ArrayPaged<MonoVertexType*, 4, 8>  ChainVertexArray;
    typedef ArrayJagged<TriangleType, 4, 16>   TriangleArray;
    void collectFanEdges(const ChainVertexArray& chain,
                         const ChainVertexArray& oppos, unsigned style);
    void     collectFanEdges(MonotoneType* m);
    LinearHeap*                                 pHeap1;
    LinearHeap*                                 pHeap2;
    FillRuleType                                FillRule;
    CoordType                                   Epsilon;
    bool                                        HasEpsilon;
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
    ChainVertexArray                            LeftChain;
    ChainVertexArray                            RightChain;
};
}}
namespace Scaleform { namespace Render {
void Tessellator::collectFanEdges(MonotoneType* m)
{
    LeftChain.Clear();
    RightChain.Clear();
    MonoVertexType* thisVer = m->start;
    while(thisVer)
    {
        if(isLeft(thisVer->srcVer))
        {
            LeftChain.PushBack(thisVer);
        }
        else
        {
            RightChain.PushBack(thisVer);
        }
        thisVer = thisVer->next;
    }
    if (LeftChain.GetSize())
    {
        collectFanEdges(LeftChain, RightChain, m->style | 0x8000U);
    }
    if (RightChain.GetSize())
    {
        collectFanEdges(RightChain, LeftChain, m->style);
    }
}
}}
}   // namespace f4m_142377680

// @f4 0x142377780
namespace f4m_142377780 {
namespace Scaleform {
namespace Render {

struct TessVertex
{
    float x;
    float y;
};

namespace Math2D {
template <class First, class Middle, class Last>
float TurnRatio(const First& first, const Middle& middle, const Last& last,
                float firstLength, float lastLength)
{
    const float ax = middle.x - first.x;
    const float ay = middle.y - first.y;
    const float bx = last.x - middle.x;
    const float by = last.y - middle.y;
    float ratio = (ax * bx + ay * by) / (firstLength * lastLength * 2);
    if (bx * ay > by * ax) {
        ratio = 1 - ratio;
    }
    return ratio - 0.5f;
}

inline float Distance(float ax, float ay, float bx, float by)
{
    const float dx = bx - ax;
    const float dy = by - ay;
    return sqrtf(dx * dx + dy * dy);
}

template <class A, class B>
inline float Distance(const A& a, const B& b)
{
    const float dx = b.x - a.x;
    const float dy = b.y - a.y;
    return sqrtf(dx * dx + dy * dy);
}

inline bool Intersection(float ax, float ay, float bx, float by,
                         float cx, float cy, float dx, float dy,
                         float* x, float* y, float epsilon)
{
    const float numerator = (ay - cy) * (dx - cx) - (ax - cx) * (dy - cy);
    const float denominator = (bx - ax) * (dy - cy) - (by - ay) * (dx - cx);
    if (fabsf(denominator) < epsilon) {
        return false;
    }
    const float t = numerator / denominator;
    *x = ax + t * (bx - ax);
    *y = ay + t * (by - ay);
    return true;
}
}

class Tessellator
{
    unsigned char precedingMembers[0x3ac];
    float EdgeAAWidth;
    bool EdgeAAFlag;
    float IntersectionEpsilon;

    bool computeMiter(const TessVertex& first, const TessVertex& middle, const TessVertex& last,
                      TessVertex* miter, TessVertex* bevel);
};

// src: PC_PDB_2019 0x142377780
bool Tessellator::computeMiter(const TessVertex& first, const TessVertex& middle,
                              const TessVertex& last, TessVertex* miter, TessVertex* bevel)
{
    float x = middle.x;
    float y = middle.y;
    const float firstLength = Math2D::Distance(first, middle);
    const float lastLength = Math2D::Distance(middle, last);
    float turn = Math2D::TurnRatio(first, middle, last, firstLength, lastLength);
    const bool outside = turn < 0;
    const float epsilon = (firstLength + lastLength) * IntersectionEpsilon;
    const float firstOffsetX = EdgeAAWidth * (middle.y - first.y) / firstLength;
    const float firstOffsetY = EdgeAAWidth * (first.x - middle.x) / firstLength;
    const float lastOffsetX = EdgeAAWidth * (last.y - middle.y) / lastLength;
    const float lastOffsetY = EdgeAAWidth * (middle.x - last.x) / lastLength;
    bool split = false;

    turn = fabsf(turn);
    if (turn < 0.125f) {
        if (firstLength > lastLength) {
            x = middle.x + firstOffsetX;
            y = middle.y + firstOffsetY;
        } else {
            x = middle.x + lastOffsetX;
            y = middle.y + lastOffsetY;
        }
    } else {
        if (Math2D::Intersection(first.x + firstOffsetX, first.y + firstOffsetY,
                                 middle.x + firstOffsetX, middle.y + firstOffsetY,
                                 middle.x + lastOffsetX, middle.y + lastOffsetY,
                                 last.x + lastOffsetX, last.y + lastOffsetY,
                                 &x, &y, epsilon)) {
            const float distance = Math2D::Distance(middle.x, middle.y, x, y);
            float limit;
            if (outside) {
                limit = EdgeAAWidth * 4.0f;
            } else {
                limit = (firstLength < lastLength ? firstLength : lastLength) / turn;
            }
            if (distance > limit) {
                if (bevel) {
                    const float extension = outside ? 2.0f : 0.0f;
                    x = middle.x + firstOffsetX - extension * firstOffsetY;
                    y = middle.y + firstOffsetY + extension * firstOffsetX;
                    bevel->x = middle.x + lastOffsetX + extension * lastOffsetY;
                    bevel->y = middle.y + lastOffsetY - extension * lastOffsetX;
                    split = true;
                } else {
                    limit /= distance;
                    x = middle.x + (x - middle.x) * limit;
                    y = middle.y + (y - middle.y) * limit;
                }
            }
        } else {
            x = middle.x;
            y = middle.y;
        }
    }
    miter->x = x;
    miter->y = y;
    return split;
}

} // namespace Render
} // namespace Scaleform
}   // namespace f4m_142377780

// @f4 0x142377ba0
namespace f4m_142377ba0 {
namespace Scaleform {
namespace Render {

class LinearHeap;

template <class T, unsigned PageShift, unsigned PtrPoolInc>
class ArrayPaged
{
public:
    typedef T ValueType;

    size_t GetSize() const { return Size; }
    T& operator[](size_t i) { return Pages[i >> PageShift][i & PageMask]; }
    const T& operator[](size_t i) const { return Pages[i >> PageShift][i & PageMask]; }
    T& Back() { return (*this)[Size - 1]; }

    void PopBack()
    {
        if (Size)
            --Size;
    }

    void CutAt(size_t size)
    {
        if (size < Size)
            Size = size;
    }

    void PushBack(const T& value)
    {
        size_t page = Size >> PageShift;
        if (page >= NumPages)
            allocPage(page);
        Pages[page][Size & PageMask] = value;
        ++Size;
    }

private:
    enum { PageMask = (1 << PageShift) - 1 };
    void allocPage(size_t page);

    LinearHeap* pHeap;
    size_t Size;
    size_t NumPages;
    size_t MaxPages;
    T** Pages;
};

template <class Chains>
class TessBaseLineIterator
{
public:
    typedef typename Chains::ValueType ChainType;

    template <class BaseLine>
    TessBaseLineIterator(const Chains& pending, const BaseLine* base, const ChainType* initial)
        : Pending(&pending), ChainIndex(base->firstChain), Remaining(base->numChains),
          RightVertex(base->vertexRight), Chain(initial), Vertex1(base->vertexLeft),
          Vertex2(pending[base->firstChain].vertex), Style(base->styleLeft), First(true)
    {
    }

    template <class GetStyle>
    bool Next(GetStyle getStyle)
    {
        First = false;
        if (!Remaining)
            return false;
        --Remaining;
        Vertex1 = Vertex2;
        Chain = &(*Pending)[ChainIndex++];
        Vertex2 = Remaining ? (*Pending)[ChainIndex].vertex : RightVertex;
        Style = getStyle(Chain);
        return true;
    }

private:
    const Chains* Pending;
    unsigned ChainIndex;
public:
    unsigned Remaining;

private:
    unsigned RightVertex;

public:
    const ChainType* Chain;
    unsigned Vertex1;
    unsigned Vertex2;
    unsigned Style;
    bool First;
};

template <class Pending>
unsigned pendingStyle(const Pending* pending)
{
    return pending->monotone ? pending->monotone->style : 0;
}

class Tessellator
{
    enum { LeftFlag = 0x80000000u };
    static const unsigned InvalidVertex = ~0u;

    struct BaseLineType
    {
        float y;
        unsigned styleLeft;
        unsigned vertexLeft;
        unsigned vertexRight;
        unsigned firstChain;
        unsigned numChains;
        unsigned leftAbove;
    };

    struct MonoVertexType
    {
        unsigned srcVer;
        unsigned aaVer;
        MonoVertexType* next;

        explicit MonoVertexType(unsigned vertex) : srcVer(vertex), aaVer(vertex), next(0) {}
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

    struct MonoChainType;
    struct ScanChainType
    {
        MonoChainType* chain;
        MonotoneType* monotone;
        unsigned vertex;
    };

    struct PendingEndType
    {
        unsigned vertex;
        MonotoneType* monotone;

        PendingEndType(unsigned vertex, MonotoneType* monotone) : vertex(vertex), monotone(monotone) {}
    };

    MonotoneType* startMonotone(unsigned style);

    __forceinline void growMonotone(MonotoneType* monotone, unsigned vertex)
    {
        MonoVertexType node(vertex);
        if (!monotone->start) {
            MonoVertices.PushBack(node);
            monotone->start = &MonoVertices.Back();
            monotone->prevIdx1 = monotone->prevIdx2 = InvalidVertex;
            monotone->lastIdx = static_cast<unsigned>(MonoVertices.GetSize() - 1);
        } else {
            MonoVertexType* last = &MonoVertices[monotone->lastIdx];
            if (last->srcVer != vertex) {
                MonoVertices.PushBack(node);
                last->next = &MonoVertices.Back();
                monotone->prevIdx2 = monotone->prevIdx1;
                monotone->prevIdx1 = monotone->lastIdx;
                monotone->lastIdx = static_cast<unsigned>(MonoVertices.GetSize() - 1);
            }
        }
    }

    __forceinline void growMonotone(MonotoneType* monotone, unsigned left, unsigned right)
    {
        if (left != InvalidVertex)
            growMonotone(monotone, left | LeftFlag);
        if (right != InvalidVertex)
            growMonotone(monotone, right & ~LeftFlag);
    }

    void connectPendingToLeft(ScanChainType* scan, unsigned vertex);

    unsigned char unknownBeforePending[0x278];
    ArrayPaged<BaseLineType, 4, 4> BaseLines;
    ArrayPaged<PendingEndType, 4, 4> PendingEnds;
    ArrayPaged<MonotoneType, 4, 16> Monotones;
    ArrayPaged<MonoVertexType, 4, 16> MonoVertices;
};

// src: PC_PDB_2019 0x142377ba0
void Tessellator::connectPendingToLeft(ScanChainType* scan, unsigned vertex)
{
    MonotoneType* monotone = scan->monotone;
    unsigned style = monotone->style;
    BaseLineType* base = monotone->lowerBase;
    monotone->lowerBase = 0;

    PendingEndType first(base->vertexLeft, scan->monotone);
    TessBaseLineIterator<ArrayPaged<PendingEndType, 4, 4> > it(PendingEnds, base, &first);
    do {
        PendingEndType* pending = const_cast<PendingEndType*>(it.Chain);
        if (it.Vertex1 != it.Vertex2) {
            if (it.First) {
                growMonotone(scan->monotone, it.Vertex2);
                growMonotone(scan->monotone, vertex, vertex);
            } else {
                if (it.Style != style || !pending->monotone) {
                    pending->monotone = startMonotone(style);
                    growMonotone(pending->monotone, it.Vertex1, it.Vertex2);
                }
                if (it.Remaining) {
                    growMonotone(pending->monotone, vertex, vertex);
                } else {
                    scan->monotone = pending->monotone;
                    growMonotone(scan->monotone, vertex | LeftFlag);
                }
            }
        }
    } while (it.Next(pendingStyle<PendingEndType>));

    if (base == &BaseLines.Back()) {
        PendingEnds.CutAt(base->firstChain);
        BaseLines.PopBack();
    }
}

}
}
}   // namespace f4m_142377ba0
