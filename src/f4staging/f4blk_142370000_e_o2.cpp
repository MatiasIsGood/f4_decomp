// src/f4staging/f4blk_142370000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x14237e160
namespace f4m_14237e160 {
// src: PC_PDB_2019 0x14237e160

namespace Scaleform {
namespace Render {

template <typename T, int N1, int N2>
struct ArrayPaged {
    void* f00;
    unsigned long long Size;
    unsigned long long NumPages;
    void* f18;
    T** Pages;

private:
    void allocPage(unsigned long long page);

public:
    void PushBack(const T& val) {
        unsigned long long page = Size >> N1;
        if (page >= NumPages) {
            allocPage(page);
        }
        Pages[page][Size & ((1 << N1) - 1)] = val;
        ++Size;
    }

    T& Back() {
        unsigned long long idx = Size - 1;
        return Pages[idx >> N1][idx & ((1 << N1) - 1)];
    }

    T& At(unsigned long long idx) {
        return Pages[idx >> N1][idx & ((1 << N1) - 1)];
    }
};

class Tessellator {
public:
    struct MonoVertexType {
        unsigned int v1;
        unsigned int v2;
        unsigned long long next;
    };

    struct MonotoneType {
        MonoVertexType* start;
        unsigned int lastIdx;
        unsigned int prevIdx1;
        unsigned int prevIdx2;
    };

    char f00[0x2f0];
    ArrayPaged<MonoVertexType, 4, 16> MonoVertices; // 0x2f0

    void growMonotone(MonotoneType* m, unsigned int v);
};

void Tessellator::growMonotone(MonotoneType* m, unsigned int v) {
    MonoVertexType mv;
    mv.v1 = v;
    mv.v2 = v;
    mv.next = 0;
    if (m->start == 0) {
        MonoVertices.PushBack(mv);
        m->start = &MonoVertices.Back();
        m->prevIdx1 = (unsigned int)-1;
        m->prevIdx2 = (unsigned int)-1;
        m->lastIdx = (unsigned int)(MonoVertices.Size - 1);
    } else {
        MonoVertexType& tail = MonoVertices.At(m->lastIdx);
        if (tail.v1 == v) {
            return;
        }
        MonoVertices.PushBack(mv);
        tail.next = (unsigned long long)&MonoVertices.Back();
        m->prevIdx2 = m->prevIdx1;
        m->prevIdx1 = m->lastIdx;
        m->lastIdx = (unsigned int)(MonoVertices.Size - 1);
    }
}

}
}
}   // namespace f4m_14237e160

// @f4 0x14237e570
namespace f4m_14237e570 {
namespace Scaleform
{
namespace Render
{

class LinearHeap;

template <class T>
class ArrayUnsafe
{
public:
    LinearHeap* pHeap;
    size_t Size;
    T* Data;
};

template <class T, int PageShift, int PtrPoolInc>
class ArrayPaged
{
public:
    enum
    {
        PageSize = 1 << PageShift,
        PageMask = PageSize - 1
    };

    size_t GetSize() const { return Size; }

    T& At(size_t i)
    {
        return Pages[i >> PageShift][i & PageMask];
    }

    const T& At(size_t i) const
    {
        return Pages[i >> PageShift][i & PageMask];
    }

    T& operator[](size_t i) { return At(i); }
    const T& operator[](size_t i) const { return At(i); }

    T& Back() { return At(Size - 1); }

    void PushBack(const T& val)
    {
        size_t np = Size >> PageShift;
        if (np >= NumPages)
            allocPage(np);
        Pages[np][Size & PageMask] = val;
        ++Size;
    }

    LinearHeap* pHeap;
    size_t Size;
    size_t NumPages;
    size_t MaxPages;
    T** Pages;

private:
    void allocPage(size_t nb);
};

struct TessVertex
{
    float x;
    float y;
    unsigned int idx;
    unsigned short styles[2];
    unsigned short flags;
    unsigned short mesh;
};

class TessBase
{
public:
    virtual ~TessBase();
};

class Tessellator : public TessBase
{
public:
    enum FillRuleType
    {
        FillNonZero = 0,
        FillEvenOdd = 1
    };

    enum VertexFlags
    {
        VertexIndexMask = 0x0FFFFFFFU,
        LeftChainFlag = 0x80000000U
    };

    struct PathType;
    struct SrcVertexType;
    struct EdgeType;
    struct MonoChainType;
    struct IntersectionType;
    struct BaseLineType;

    struct PendingEndType
    {
        float y;
        unsigned int chain;
        unsigned int flags;
        unsigned int vertex;
    };

    struct MonoVertexType
    {
        unsigned int vertex;
        unsigned int flags;
        MonoVertexType* next;
    };

    struct MonotoneType
    {
        MonoVertexType* start;
        unsigned int lastVertex;
        unsigned int prevVertex1;
        unsigned int prevVertex2;
        PendingEndType* pending;
    };

    struct ScanChainType
    {
        MonoChainType* chain;
        MonotoneType* monotone;
        unsigned int vertex;
    };

private:
    void growMonotone(ScanChainType* scan, unsigned int vertex);
    void connectPendingToLeft(ScanChainType* scan, unsigned int vertex);
    void connectPendingToRight(ScanChainType* scan, unsigned int vertex);

    LinearHeap* pHeap1;
    LinearHeap* pHeap2;
    FillRuleType FillRule;
    float Epsilon;
    bool HasEpsilon;
    bool StrokerMode;
    bool InvasiveMerge;
    bool HasComplexFill;
    unsigned int VertexLimit;
    ArrayUnsafe<unsigned long> ComplexFlags;
    unsigned int MaxStyle;
    ArrayPaged<PathType, 4, 4> Paths;
    ArrayPaged<SrcVertexType, 4, 16> SrcVertices;
    unsigned int LastVertex;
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
    ArrayPaged<ScanChainType, 4, 8> ChainsBelow;
    ArrayPaged<ScanChainType, 4, 8> ChainsAbove;
    ArrayPaged<BaseLineType, 4, 4> BaseLines;
    ArrayPaged<PendingEndType, 4, 4> PendingEnds;
    ArrayPaged<MonotoneType, 4, 16> Monotones;
    ArrayPaged<MonoVertexType, 4, 16> MonoVertices;
    ArrayPaged<TessVertex, 4, 16> MeshVertices;
};

}
}

// src: PC_PDB_2019 0x14237e570
void Scaleform::Render::Tessellator::growMonotone(
    Scaleform::Render::Tessellator::ScanChainType* scan,
    unsigned int vertex)
{
    if (scan && scan->monotone) {
        MonotoneType* m = scan->monotone;
        if (m->pending) {
            if (m->pending->y == MeshVertices[vertex & VertexIndexMask].y) {
                m->pending->vertex = vertex & VertexIndexMask;
                return;
            }
            if (vertex & LeftChainFlag)
                connectPendingToLeft(scan, vertex);
            else
                connectPendingToRight(scan, vertex);
            return;
        }

        MonoVertexType v;
        v.vertex = vertex;
        v.flags = vertex;
        v.next = 0;

        if (m->start == 0) {
            MonoVertices.PushBack(v);
            m->start = &MonoVertices.Back();
            m->prevVertex1 = ~0U;
            m->prevVertex2 = ~0U;
            m->lastVertex = static_cast<unsigned int>(MonoVertices.GetSize() - 1);
        } else {
            MonoVertexType* last = &MonoVertices[m->lastVertex];
            if (last->vertex != vertex) {
                MonoVertices.PushBack(v);
                last->next = &MonoVertices.Back();
                m->prevVertex2 = m->prevVertex1;
                m->prevVertex1 = m->lastVertex;
                m->lastVertex = static_cast<unsigned int>(MonoVertices.GetSize() - 1);
            }
        }
    }
}
}   // namespace f4m_14237e570

// @f4 0x14237e810
namespace f4m_14237e810 {
namespace Scaleform {
namespace Render {

struct LinearHeap;

template <typename T>
struct ArrayPaged
{
    LinearHeap* pHeap;
    uint64_t Size;
    uint64_t NumPages;
    uint64_t Reserved;
    T** Pages;
};

template <typename T>
struct ArrayUnsafe
{
    LinearHeap* pHeap;
    uint64_t Size;
    T* Array;
};

struct PathType
{
    uint64_t first;
    uint64_t second;
};

struct SrcVertexType
{
    float x;
    float y;
};

struct MonoChainType
{
    uint32_t unk0;
    uint32_t unk4;
    float ySort;
    uint32_t unk12;
    uint32_t unk16;
    uint16_t unk20;
    uint8_t flags;
    uint8_t unk23;
    uint32_t unk24;
    uint32_t unk28;
    uint32_t unk32;
    uint32_t unk36;
    uint32_t unk40;
};

struct TessBase
{
    void* vtable;
};

struct Tessellator : TessBase // src: PC_PDB_2019 0x14237e810
{
    LinearHeap* pHeap1;
    LinearHeap* pHeap2;
    int32_t FillRule;
    float Epsilon;
    bool HasEpsilon;
    bool StrokerMode;
    bool InvasiveMerge;
    bool HasComplexFill;
    uint32_t VertexLimit;
    ArrayUnsafe<uint32_t> ComplexFlags;
    uint32_t MaxStyle;
    ArrayPaged<PathType> Paths;
    ArrayPaged<SrcVertexType> SrcVertices;
    uint32_t LastVertex;
    ArrayPaged<uint32_t> Edges;
    ArrayPaged<MonoChainType> MonoChains;
    ArrayUnsafe<MonoChainType*> MonoChainsSorted;
    ArrayPaged<uint32_t> Scanbeams;
    ArrayPaged<MonoChainType*> ActiveChains;
    ArrayPaged<MonoChainType*> InteriorChains;
    ArrayPaged<uint32_t> ValidChains;
    ArrayPaged<uint32_t> InteriorOrder;
    ArrayPaged<uint32_t> Intersections;
    ArrayUnsafe<int32_t> StyleCounts;
    float LastX;
    float MinX;
    float MinY;
    float MaxX;
    float MaxY;
    ArrayPaged<uint32_t> ChainsBelow;
    ArrayPaged<uint32_t> ChainsAbove;
    ArrayPaged<uint32_t> BaseLines;
    ArrayPaged<uint32_t> PendingEnds;
    ArrayPaged<uint32_t> Monotones;
    ArrayPaged<uint32_t> MonoVertices;
    ArrayPaged<uint32_t> MeshVertices;
    ArrayUnsafe<uint16_t> StyleMatrix;
    ArrayPaged<uint32_t> Meshes;
    struct ArrayJagged
    {
        uint64_t first;
        uint64_t second;
        uint64_t third;
        uint64_t fourth;
    } MeshTriangles;
    uint32_t MonoStyle;
    uint32_t MeshIdx;
    uint32_t FactorOneFlag;
    float EdgeAAWidth;
    bool EdgeAAFlag;
    float IntersectionEpsilon;
    ArrayPaged<uint32_t> LeftChain;
    ArrayPaged<uint32_t> RightChain;
    ArrayPaged<uint32_t> TmpEdgeFan;
    ArrayUnsafe<uint32_t> EdgeFans;
    ArrayPaged<uint32_t> StartFan;
    ArrayPaged<uint32_t> EndFan;
    ArrayPaged<uint32_t> OuterEdges;
    ArrayPaged<uint32_t> StrokerEdges;
    ArrayPaged<uint32_t> MonoStack;
    ArrayPaged<uint32_t> InnerQuads;
    ArrayPaged<uint32_t> StarVertices;
    int32_t FakeVar;

private:
    void monotonize();
};

} // namespace Render
} // namespace Scaleform

using Scaleform::Render::ArrayPaged;
using Scaleform::Render::ArrayUnsafe;
using Scaleform::Render::LinearHeap;
using Scaleform::Render::MonoChainType;
using Scaleform::Render::PathType;
using Scaleform::Render::SrcVertexType;
using Scaleform::Render::Tessellator;

extern "C" {
void* FUN_14207ffe0(LinearHeap*, uint64_t);
void FUN_14236f680(ArrayPaged<uint32_t>*, int, uint64_t, ArrayPaged<SrcVertexType>*);
void FUN_142370a70(ArrayUnsafe<MonoChainType*>*, int, uint64_t, bool (*)(const MonoChainType*, const MonoChainType*));
void FUN_142374420(ArrayUnsafe<int32_t>*, int);
void FUN_142376130(ArrayPaged<uint32_t>*, uint64_t);
void FUN_14237cad0(Tessellator*, PathType*);
uint32_t FUN_14237eef0(Tessellator*, float, float, uint32_t, uint32_t);
void FUN_14237f7f0(Tessellator*, ArrayPaged<MonoChainType*>*);
void FUN_142380900(Tessellator*, float, float, uint32_t);
void FUN_1423822a0(Tessellator*, ArrayPaged<MonoChainType*>*, float);
void FUN_142936d38(void*, int, uint64_t);
void FUN_142936d44(void*, const void*, uint64_t);
}
void FUN_142377450();

// src: PC_PDB_2019 0x14237e810
void Tessellator::monotonize()
{
    if (SrcVertices.Size != 0)
    {
        FUN_142374420(&StyleCounts, MaxStyle + 1);
        for (uint64_t i = 0; i < SrcVertices.Size; ++i)
        {
            ArrayPaged<uint32_t>* scanbeams = &Scanbeams;
            uint64_t pageIndex = scanbeams->Size >> 4;
            if (pageIndex >= scanbeams->NumPages)
                FUN_142376130(scanbeams, scanbeams->Size >> 4);
            scanbeams->Pages[pageIndex][scanbeams->Size & 0xF] = static_cast<uint32_t>(i);
            ++scanbeams->Size;
        }

        FUN_14236f680(&Scanbeams, 0, Scanbeams.Size, &SrcVertices);

        uint64_t scanIndex = 0;
        uint64_t writeIndex = 0;
        float previousY = -1.0e30f;
        uint32_t** scanbeamPages;
        for (; scanIndex < Scanbeams.Size; ++scanIndex)
        {
            scanbeamPages = Scanbeams.Pages;
            int64_t vertexOffset = scanbeamPages[scanIndex >> 4][scanIndex & 0xF] & 0xF;
            SrcVertexType* vertexPage = SrcVertices.Pages[
                static_cast<uint64_t>(scanbeamPages[scanIndex >> 4][scanIndex & 0xF]) >> 4];
            if (static_cast<float>(vertexPage[vertexOffset].y - previousY) >
                static_cast<float>(static_cast<float>(fabs(static_cast<double>(vertexPage[vertexOffset].y))) * Epsilon))
            {
                uint64_t outputPage = writeIndex >> 4;
                uint64_t outputOffset = writeIndex++ & 0xF;
                scanbeamPages[outputPage][outputOffset] = scanbeamPages[scanIndex >> 4][scanIndex & 0xF];
                previousY = vertexPage[vertexOffset].y;
            }
            else
            {
                vertexPage[vertexOffset].y = previousY;
            }
        }

        if (writeIndex < Scanbeams.Size)
            Scanbeams.Size = writeIndex;

        for (uint64_t pathIndex = 0; pathIndex < Paths.Size; ++pathIndex)
            FUN_14237cad0(this, &Paths.Pages[pathIndex >> 4][pathIndex & 0xF]);

        ArrayUnsafe<MonoChainType*>* sortedChains = &MonoChainsSorted;
        uint64_t chainSize = MonoChains.Size;
        if (chainSize > sortedChains->Size)
        {
            void* newArray = FUN_14207ffe0(sortedChains->pHeap, 8 * chainSize);
            FUN_142936d38(newArray, 0, 8 * chainSize);
            MonoChainType** oldArray = sortedChains->Array;
            if (oldArray != nullptr)
            {
                uint64_t oldSize = sortedChains->Size;
                if (oldSize != 0)
                    FUN_142936d44(newArray, oldArray, 8 * oldSize);
            }
            sortedChains->Array = static_cast<MonoChainType**>(newArray);
        }

        uint64_t chainIndex = 0;
        uint64_t chainPage = 0;
        uint64_t chainOffset = 0;
        for (sortedChains->Size = chainSize;
             chainIndex < MonoChains.Size;
             MonoChainsSorted.Array[chainIndex - 1] = &MonoChains.Pages[chainPage][chainOffset])
        {
            chainPage = chainIndex >> 4;
            chainOffset = chainIndex++ & 0xF;
        }

        FUN_142370a70(sortedChains, 0, sortedChains->Size,
                      reinterpret_cast<bool (*)(const MonoChainType*, const MonoChainType*)>(&FUN_142377450));

        uint32_t scanbeamIndex = 0;
        uint32_t chainCount = 0;
        uint32_t firstVertex = Scanbeams.Pages[0][0];
        float nextY = SrcVertices.Pages[firstVertex >> 4][firstVertex & 0xF].y;
        float scanY = nextY;
        uint64_t scanbeamSize = Scanbeams.Size;
        if (scanbeamSize != 0)
        {
            uint64_t sortedChainIndex = 0;
            do
            {
                if (++scanbeamIndex < scanbeamSize)
                {
                    uint32_t vertexIndex = Scanbeams.Pages[scanbeamIndex >> 4][scanbeamIndex & 0xF];
                    nextY = SrcVertices.Pages[vertexIndex >> 4][vertexIndex & 0xF].y;
                }

                uint32_t firstChain = chainCount;
                uint64_t sortedSize = MonoChainsSorted.Size;
                while (sortedChainIndex < sortedSize &&
                       scanY >= MonoChainsSorted.Array[sortedChainIndex]->ySort)
                {
                    sortedChainIndex = ++chainCount;
                }

                uint32_t scanbeamResult = FUN_14237eef0(this, scanY, nextY, firstChain, chainCount - firstChain);
                if (Intersections.Size != 0)
                {
                    FUN_142380900(this, scanY, nextY, scanbeamResult);
                }
                else
                {
                    if (scanbeamResult != 0)
                        FUN_14237f7f0(this, &ActiveChains);
                    FUN_1423822a0(this, &ActiveChains, scanY);
                }

                if ((scanbeamResult & 2) != 0)
                {
                    uint64_t activeIndex = 0;
                    uint64_t activeWriteIndex = 0;
                    for (; activeIndex < ActiveChains.Size; ++activeIndex)
                    {
                        MonoChainType* chain = ActiveChains.Pages[activeIndex >> 4][activeIndex & 0xF];
                        if ((chain->flags & 2) == 0)
                        {
                            ActiveChains.Pages[activeWriteIndex >> 4][activeWriteIndex & 0xF] = chain;
                            ++activeWriteIndex;
                        }
                    }
                    if (activeWriteIndex < ActiveChains.Size)
                        ActiveChains.Size = activeWriteIndex;
                }

                scanbeamSize = Scanbeams.Size;
                scanY = nextY;
            } while (scanbeamIndex < scanbeamSize);
        }
    }
}
}   // namespace f4m_14237e810

// @f4 0x14237ec40
namespace f4m_14237ec40 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_Tessellator.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x14237ec40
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
    CoordType x, y;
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
    };
private:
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
private:
    typedef ArrayPaged<SrcVertexType, 4, 16>   SrcVertexArray;
    typedef ArrayPaged<TessVertex, 4, 16>      MeshVertexArray;
    typedef ArrayPaged<MonoChainType*, 4, 8>   ChainPtrArray;
    typedef ArrayPaged<ScanChainType, 4, 8>    ScanChainArray;
    typedef ArrayPaged<PendingEndType, 4, 4>   PendingEndArray;
    typedef ArrayJagged<TriangleType, 4, 16>   TriangleArray;
    void moveVertexAA(const TessVertex& refVer, TessVertex* aaVer,
                      const TessVertex& v2, const TessVertex& v3);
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
    CoordType                                   IntersectionEpsilon;
};
}}
namespace Scaleform { namespace Render {
template<class V1, class V2, class V3, class V4>
inline static bool TessIntersection(const V1& v1, const V2& v2,
                                       const V3& v3, const V4& v4,
                                       CoordType* x, CoordType* y,
                                       CoordType epsilon)
{
    CoordType nom = (v1.y-v3.y) * (v4.x-v3.x) - (v1.x-v3.x) * (v4.y-v3.y);
    CoordType den = (v2.x-v1.x) * (v4.y-v3.y) - (v2.y-v1.y) * (v4.x-v3.x);
    if(fabs(den) < epsilon)
    {
        return false;
    }
    CoordType k = nom / den;
    if(k <= 0 || k >= 1)
    {
        return false;
    }
    *x = v1.x + k * (v2.x-v1.x);
    *y = v1.y + k * (v2.y-v1.y);
    return true;
}
void Tessellator::moveVertexAA(const TessVertex& refVer, TessVertex* aaVer,
                               const TessVertex& v2, const TessVertex& v3)
{
    CoordType x, y;
    CoordType epsilon = (fabsf(refVer.x - aaVer->x) +
                         fabsf(refVer.y - aaVer->y) +
                         fabsf(v2.x     - v3.x) +
                         fabsf(v2.y     - v3.y)) * IntersectionEpsilon;
    if(TessIntersection(refVer, *aaVer, v2, v3, &x, &y, epsilon))
    {
        aaVer->x = x + (refVer.x - x) * 0.125f;
        aaVer->y = y + (refVer.y - y) * 0.125f;
    }
    else
    {
        aaVer->x = refVer.x;
        aaVer->y = refVer.y;
    }
}
}}
}   // namespace f4m_14237ec40

// @f4 0x14237ee30
namespace f4m_14237ee30 {
struct Cls_14237ee30 {
    uint8_t unk00[0x230];
    uint64_t unk230;
    uint8_t unk238[0x10];
    uint64_t* unk248;
    uint8_t unk250[8];
    uint64_t unk258;
    uint8_t unk260[0x10];
    uint64_t* unk270;
};

struct Entry_14237ee30 {
    uint8_t unk00[0x10];
    uint32_t unk10;
};

extern "C" uint32_t FUN_14237ee30(Cls_14237ee30* self, uint32_t a, uint32_t b, uint32_t c)
{
    Entry_14237ee30* r10 = nullptr;
    Entry_14237ee30* r11 = nullptr;
    uint32_t ebx = a;
    if (static_cast<uint64_t>(ebx) < self->unk230) {
        uint64_t* rax = self->unk248;
        uint64_t rdx = static_cast<uint64_t>(ebx) >> 4;
        ebx &= 0xf;
        rax = reinterpret_cast<uint64_t*>(rax[rdx]);
        uint64_t rcx = static_cast<uint64_t>(ebx) * 3;
        r10 = reinterpret_cast<Entry_14237ee30*>(reinterpret_cast<uint8_t*>(rax) + rcx * 8);
    }
    uint32_t ecx = b;
    if (static_cast<uint64_t>(ecx) < self->unk258) {
        uint64_t* rax = self->unk270;
        uint64_t rdx = static_cast<uint64_t>(ecx) >> 4;
        ecx &= 0xf;
        rax = reinterpret_cast<uint64_t*>(rax[rdx]);
        uint64_t rcx = static_cast<uint64_t>(ecx) * 3;
        r11 = reinterpret_cast<Entry_14237ee30*>(reinterpret_cast<uint8_t*>(rax) + rcx * 8);
    }
    if (r10 != nullptr) {
        if (r11 != nullptr) {
            if (r10->unk10 == r11->unk10) {
                return 0;
            }
        }
    }
    if (r11 != nullptr) {
        if (r11->unk10 == c) {
            return 2;
        }
    }
    if (r10 != nullptr) {
        if (r10->unk10 == c) {
            return 3;
        }
    }
    return 0;
}
}   // namespace f4m_14237ee30

// @f4 0x14237eef0
namespace f4m_14237eef0 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_Tessellator.cpp, Tessellator::nextScanbeam
// src: PC_PDB_2019 0x14237eef0

extern "C" double fabs(double);

namespace Scaleform {

typedef size_t UPInt;
typedef __int64 SPInt;
typedef unsigned short UInt16;
typedef short SInt16;

namespace Render {

typedef float CoordType;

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

template<class T> class ArrayUnsafe
{
public:
    const T& operator [] (UPInt i) const { return Data[i]; }
          T& operator [] (UPInt i)       { return Data[i]; }
private:
    UPInt Size;
    UPInt Reserved;
    T*    Data;
};

}

namespace Alg {
template <typename T> inline void Swap(T &a, T &b) { T temp(a); a = b; b = temp; }
template<class Array, class Less>
void InsertionSortSliced(Array& arr, UPInt start, UPInt end, Less less);

template<class Array, class Less>
void InsertionSort(Array& arr, Less less)
{
    InsertionSortSliced(arr, 0, arr.GetSize(), less);
}
}

namespace Render {

class TessBase
{
public:
    virtual ~TessBase();
};

class Tessellator : public TessBase
{
public:
    struct SrcVertexType
    {
        CoordType x, y;
    };

    enum EdgeFlags_e
    {
        EndChainFlag    = 1 << 1,
        VisibleChain    = 1 << 2,
        EventFlag       = 1 << 3,
        HasIntersection = 1 << 4
    };

    enum ScanbeamFlags_e
    {
        InsertEdgesFlag = 1,
        RemoveEdgesFlag = 2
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

    struct IntersectionType
    {
        unsigned  pos1;
        unsigned  pos2;
        CoordType y;
    };

    typedef ArrayPaged<MonoChainType*, 4, 8>   ChainPtrArray;

private:
    static inline bool cmpActiveChains(const MonoChainType* a, const MonoChainType* b);
    static bool cmpIntersectionY(const IntersectionType& a, const IntersectionType& b);
    void setupIntersections();
    inline CoordType calcX(const EdgeType* edge, CoordType y) const;

public:
    unsigned nextScanbeam(CoordType yb, CoordType yt, unsigned startMc, unsigned numMc);

private:
    LinearHeap*                             pHeap1;
    LinearHeap*                             pHeap2;
    int                                     FillRule;
    CoordType                               Epsilon;
    bool                                    HasEpsilon;
    char                                    Pad1[0x70 - 0x21];
    ArrayPaged<SrcVertexType, 4, 16>        SrcVertices;
    char                                    Pad2[0xa0 - 0x98];
    ArrayPaged<EdgeType, 4, 16>             Edges;
    char                                    Pad3[0xf0 - 0xc8];
    ArrayUnsafe<MonoChainType*>             MonoChainsSorted;
    char                                    Pad4[0x130 - 0x108];
    ChainPtrArray                           ActiveChains;
    char                                    Pad5[0x180 - 0x158];
    ArrayPaged<unsigned, 4, 16>             ValidChains;
    char                                    Pad6[0x1d0 - 0x1a8];
    ArrayPaged<IntersectionType, 4, 4>      Intersections;
};

inline CoordType Tessellator::calcX(const EdgeType* edge, CoordType y) const
{
    const SrcVertexType& lower = SrcVertices[edge->lower];
    return lower.x + (y - lower.y) * edge->slope;
}

inline bool Tessellator::cmpActiveChains(const MonoChainType* a, const MonoChainType* b)
{
    if(a->xb != b->xb) return a->xb < b->xb;
    return a->xt < b->xt;
}

unsigned Tessellator::nextScanbeam(CoordType yb, CoordType yt,
                                   unsigned startMc, unsigned numMc)
{
    UPInt i, j;
    MonoChainType* mc;
    const SrcVertexType* lower;
    const SrcVertexType* upper;
    unsigned retFlags = 0;

    if(numMc) retFlags = InsertEdgesFlag;

    EdgeType* edge;
    ValidChains.Clear();
    for(i = 0; i < ActiveChains.GetSize(); ++i)
    {
        mc = ActiveChains[i];

        mc->flags &= ~EventFlag;

        edge = &Edges[mc->edge];
        if(SrcVertices[edge->lower+mc->dir].y == yb)
        {
            if(mc->edge < mc->end)
            {
                edge     = &Edges[++mc->edge];
                lower    = &SrcVertices[edge->lower];
                upper    = &SrcVertices[edge->lower+mc->dir];
                mc->xb   = lower->x;
                mc->xt   = (upper->y == yt) ? upper->x : calcX(edge, yt);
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
            lower  = &SrcVertices[edge->lower];
            upper  = &SrcVertices[edge->lower+mc->dir];
            mc->xb = mc->xt;
            mc->xt = (upper->y == yt) ? upper->x : calcX(edge, yt);
            ValidChains.PushBack((unsigned)i);
        }
    }

    if (numMc)
    {
        for(i = 0; i < numMc; ++i)
        {
            mc        = MonoChainsSorted[startMc+i];
            edge      = &Edges[mc->edge];
            lower     = &SrcVertices[edge->lower];
            upper     = &SrcVertices[edge->lower+mc->dir];
            mc->xb    = lower->x;
            mc->flags = EventFlag;
            mc->xt    = (upper->y == yt) ? upper->x : calcX(edge, yt);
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
    IntersectionType intr;
    for(i = 1; i < ValidChains.GetSize(); ++i)
    {
        SPInt j;
        for(j = i - 1; j >= 0; --j)
        {
            MonoChainType* mc1 = ActiveChains[ValidChains[j  ]];
            MonoChainType* mc2 = ActiveChains[ValidChains[j+1]];

            if(mc1->xt <= mc2->xt) break;

            if(Intersections.GetSize() == 0)
            {
                setupIntersections();
            }

            CoordType nom = mc1->xb - mc2->xb;
            CoordType den = mc2->xt - mc2->xb - mc1->xt + mc1->xb;

            intr.pos1 = mc1->posIntr;
            intr.pos2 = mc2->posIntr;
            intr.y    = (den == 0) ? yb : yb + height * nom / den;
            if(intr.y < yb)
            {
                intr.y = yb;
            }
            if(intr.y > yt)
            {
                intr.y = yt;
            }
            Intersections.PushBack(intr);
            Alg::Swap(ActiveChains[ValidChains[j  ]],
                      ActiveChains[ValidChains[j+1]]);
        }
    }

    if(Intersections.GetSize() > 1)
    {
        Alg::InsertionSort(Intersections, cmpIntersectionY);
        if (HasEpsilon)
        {
            CoordType y = yb;
            for (i = 0; i < Intersections.GetSize(); ++i)
            {
                if (Intersections[i].y - y < Epsilon * fabsf(y))
                    Intersections[i].y = y;
                y = Intersections[i].y;
            }
        }
    }

    return retFlags;
}

}}
}   // namespace f4m_14237eef0
