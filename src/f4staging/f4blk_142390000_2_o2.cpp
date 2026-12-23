// src/f4staging/f4blk_142390000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x142392070
namespace f4m_142392070 {
// Bucket directory table: entry count at +0x10, capacity at +0x18, slot array at +0x20.
struct HashTbl_142392070 {
    void* allocator;
    unsigned char pad08[8];
    unsigned long long count;
    unsigned long long capacity;
    void** slots;
};

extern "C" void* FUN_14207ffe0(void* allocator, unsigned long long size);
extern "C" void* FUN_142936d44(void* dst, const void* src, unsigned long long size);

// src: reasoned name
void* ReserveSlot_142392070(HashTbl_142392070* table, unsigned long long index)
{
    if (index >= table->capacity) {
        if (table->slots != 0) {
            void** grown = (void**)FUN_14207ffe0(table->allocator, table->capacity * 16);
            FUN_142936d44(grown, table->slots, table->count * 8);
            table->slots = grown;
            table->capacity = table->capacity + table->capacity;
        } else {
            table->capacity = 0x8;
            table->slots = (void**)FUN_14207ffe0(table->allocator, 0x40);
        }
    }
    void* slot = FUN_14207ffe0(table->allocator, 0x200);
    table->slots[index] = slot;
    table->count = table->count + 1;
    return slot;
}
}   // namespace f4m_142392070

// @f4 0x142392110
namespace f4m_142392110 {
// Bucket directory table: entry count at +0x10, capacity at +0x18, slot array at +0x20.
struct HashTbl_142392110 {
    void* allocator;
    unsigned char pad08[8];
    unsigned long long count;
    unsigned long long capacity;
    void** slots;
};

extern "C" void* FUN_14207ffe0(void* allocator, unsigned long long size);
extern "C" void* FUN_142936d44(void* dst, const void* src, unsigned long long size);

// src: reasoned name
void* ReserveSlot_142392110(HashTbl_142392110* table, unsigned long long index)
{
    if (index >= table->capacity) {
        if (table->slots != 0) {
            void** grown = (void**)FUN_14207ffe0(table->allocator, table->capacity * 16);
            FUN_142936d44(grown, table->slots, table->count * 8);
            table->slots = grown;
            table->capacity = table->capacity + table->capacity;
        } else {
            table->capacity = 0x10;
            table->slots = (void**)FUN_14207ffe0(table->allocator, 0x80);
        }
    }
    void* slot = FUN_14207ffe0(table->allocator, 0xc0);
    table->slots[index] = slot;
    table->count = table->count + 1;
    return slot;
}
}   // namespace f4m_142392110

// @f4 0x1423921b0
namespace f4m_1423921b0 {
// Bucket directory table: entry count at +0x10, capacity at +0x18, slot array at +0x20.
struct HashTbl_1423921b0 {
    void* allocator;
    unsigned char pad08[8];
    unsigned long long count;
    unsigned long long capacity;
    void** slots;
};

extern "C" void* FUN_14207ffe0(void* allocator, unsigned long long size);
extern "C" void* FUN_142936d44(void* dst, const void* src, unsigned long long size);

// src: reasoned name
void* ReserveSlot_1423921b0(HashTbl_1423921b0* table, unsigned long long index)
{
    if (index >= table->capacity) {
        if (table->slots != 0) {
            void** grown = (void**)FUN_14207ffe0(table->allocator, table->capacity * 16);
            FUN_142936d44(grown, table->slots, table->count * 8);
            table->slots = grown;
            table->capacity = table->capacity + table->capacity;
        } else {
            table->capacity = 0x4;
            table->slots = (void**)FUN_14207ffe0(table->allocator, 0x20);
        }
    }
    void* slot = FUN_14207ffe0(table->allocator, 0x80);
    table->slots[index] = slot;
    table->count = table->count + 1;
    return slot;
}
}   // namespace f4m_1423921b0

// @f4 0x142392250
namespace f4m_142392250 {
// Bucket directory table: entry count at +0x10, capacity at +0x18, slot array at +0x20.
struct HashTbl_142392250 {
    void* allocator;
    unsigned char pad08[8];
    unsigned long long count;
    unsigned long long capacity;
    void** slots;
};

extern "C" void* FUN_14207ffe0(void* allocator, unsigned long long size);
extern "C" void* FUN_142936d44(void* dst, const void* src, unsigned long long size);

// src: reasoned name
void* ReserveSlot_142392250(HashTbl_142392250* table, unsigned long long index)
{
    if (index >= table->capacity) {
        if (table->slots != 0) {
            void** grown = (void**)FUN_14207ffe0(table->allocator, table->capacity * 16);
            FUN_142936d44(grown, table->slots, table->count * 8);
            table->slots = grown;
            table->capacity = table->capacity + table->capacity;
        } else {
            table->capacity = 0x10;
            table->slots = (void**)FUN_14207ffe0(table->allocator, 0x80);
        }
    }
    void* slot = FUN_14207ffe0(table->allocator, 0x180);
    table->slots[index] = slot;
    table->count = table->count + 1;
    return slot;
}
}   // namespace f4m_142392250

// @f4 0x1423922f0
namespace f4m_1423922f0 {
// Allocates size bytes from the block allocator.  src: reasoned name
void* FUN_14207ffe0(void* allocator, size_t size);

// Holds a null-terminated-by-count table of heap nodes addressed by index.
struct IndexedNodeTable {
    void* allocator;    // +0x00 block allocator the nodes come from
    uint64_t reserved;  // +0x08
    size_t count;       // +0x10 number of occupied slots
    size_t capacity;    // +0x18 number of slots allocated
    void** items;       // +0x20 slot table, each slot points at a node
};

// FUN_1423922f0: returns the node for the given index, growing the slot table and
// allocating the node when the index is past the current capacity.
void FUN_1423922f0(IndexedNodeTable* self, size_t index)
{
    if (index >= self->capacity)
    {
        if (self->items != nullptr)
        {
            void** items = static_cast<void**>(FUN_14207ffe0(self->allocator, self->capacity * 16));
            memcpy(items, self->items, self->count * 8);
            self->items = items;
            self->capacity *= 2;
        }
        else
        {
            self->capacity = 16;
            self->items = static_cast<void**>(FUN_14207ffe0(self->allocator, 0x80));
        }
    }

    self->items[index] = FUN_14207ffe0(self->allocator, 0x80);
    self->count++;
}
}   // namespace f4m_1423922f0

// @f4 0x142392390
namespace f4m_142392390 {
// Bucket directory table: entry count at +0x10, capacity at +0x18, slot array at +0x20.
struct HashTbl_142392390 {
    void* allocator;
    unsigned char pad08[8];
    unsigned long long count;
    unsigned long long capacity;
    void** slots;
};

extern "C" void* FUN_14207ffe0(void* allocator, unsigned long long size);
extern "C" void* FUN_142936d44(void* dst, const void* src, unsigned long long size);

// src: reasoned name
void* ReserveSlot_142392390(HashTbl_142392390* table, unsigned long long index)
{
    if (index >= table->capacity) {
        if (table->slots != 0) {
            void** grown = (void**)FUN_14207ffe0(table->allocator, table->capacity * 16);
            FUN_142936d44(grown, table->slots, table->count * 8);
            table->slots = grown;
            table->capacity = table->capacity + table->capacity;
        } else {
            table->capacity = 0x10;
            table->slots = (void**)FUN_14207ffe0(table->allocator, 0x80);
        }
    }
    void* slot = FUN_14207ffe0(table->allocator, 0xc0);
    table->slots[index] = slot;
    table->count = table->count + 1;
    return slot;
}
}   // namespace f4m_142392390

// @f4 0x142392430
namespace f4m_142392430 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_Hairliner.cpp, Hairliner::buildEdgeList
// src: PC_PDB_2019 0x142392430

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

    void CutAt(UPInt size)
    {
        if(size < Size) Size = size;
    }

    T& Back() { return (*this)[Size - 1]; }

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

}

namespace Alg {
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

    void decomposePath(const PathType& path);
    void buildEdgeList(unsigned start, unsigned numEdges, int step);
    unsigned nextScanbeam(CoordType yb, CoordType yt, unsigned startMc, unsigned numMc);
    void sweepScanbeam(const ChainPtrArray& aet, CoordType yb);
    void processInterior(CoordType yb);

public:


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


void Hairliner::buildEdgeList(unsigned start, unsigned numEdges, int step)
{
    SrcEdgeType e;
    unsigned i;
    unsigned startEdgeIdx = (unsigned)SrcEdges.GetSize();
    for(i = 0; i < numEdges; ++i)
    {
        e.lower = start;
        start  += step;
        e.upper = start;
        const SrcVertexType& v1 = SrcVertices[e.lower];
        const SrcVertexType& v2 = SrcVertices[e.upper];
        e.slope = (v2.x - v1.x) / (v2.y - v1.y);
        e.next  = 0;
        SrcEdges.PushBack(e);
        if(i)
        {
            SrcEdges[SrcEdges.GetSize()-2].next = &SrcEdges.Back();
        }
    }
    MonoChainType mc;
    mc.edge        = &SrcEdges[startEdgeIdx];
    mc.ySort       = SrcVertices[mc.edge->lower].y;
    mc.xb          = SrcVertices[mc.edge->lower].x;
    mc.xt          = mc.edge->slope;
    mc.flags       = 0;
    mc.prevVertex  = ~0U;
    MonoChains.PushBack(mc);
}

}}
}   // namespace f4m_142392430

// @f4 0x142392660
namespace f4m_142392660 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_Hairliner.cpp, Hairliner::buildGraph
// src: PC_PDB_2019 0x142392660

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

    void decomposePath(const PathType& path);
    unsigned nextScanbeam(CoordType yb, CoordType yt, unsigned startMc, unsigned numMc);
    void sweepScanbeam(const ChainPtrArray& aet, CoordType yb);
    void processInterior(CoordType yb);

public:
    void buildGraph();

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

void Hairliner::buildGraph()
{
    UPInt i, j;

    if(SrcVertices.GetSize() == 0) return;

    for(i = 0; i < SrcVertices.GetSize(); ++i)
    {
        Scanbeams.PushBack((unsigned)i);
    }
    CmpScanbeams cmpScanbeams(SrcVertices);
    Alg::QuickSort(Scanbeams, cmpScanbeams);

    CoordType y1 = MinCoord;
    for(i = j = 0; i < Scanbeams.GetSize(); ++i)
    {
        SrcVertexType& v2 = SrcVertices[Scanbeams[i]];
        if(v2.y - y1 > fabsf(v2.y) * Epsilon)
        {
            Scanbeams[j++] = Scanbeams[i];
            y1 = v2.y;
        }
        else
        {
            v2.y = y1;
        }
    }
    Scanbeams.CutAt(j);

    for(i = 0; i < Paths.GetSize(); ++i)
    {
        decomposePath(Paths[i]);
    }

    for(i = 0; i < MonoChains.GetSize(); ++i)
        MonoChainsSorted.PushBack(&MonoChains[i]);

    Alg::QuickSort(HorizontalEdges, FUN_142392c10);
    Alg::QuickSort(MonoChainsSorted, FUN_142392c20);

    unsigned sb = 0;
    unsigned mc = 0;
    unsigned he = 0;
    CoordType yb, yt;

    yb = yt = SrcVertices[Scanbeams[0]].y;

    LastX = MinCoord;
    LastY = MinCoord;

    while(sb < Scanbeams.GetSize())
    {
        if(++sb < Scanbeams.GetSize())
        {
            yt = SrcVertices[Scanbeams[sb]].y;
        }

        unsigned startMc = mc;
        while(mc < MonoChainsSorted.GetSize() &&
              MonoChainsSorted[mc]->ySort <= yb) ++mc;

        StartHorizontals = he;
        while(he < HorizontalEdges.GetSize() &&
              HorizontalEdges[he].y <= yb) ++he;

        NumHorizontals = he - StartHorizontals;

        unsigned flags = nextScanbeam(yb, yt, startMc, mc - startMc);

        if(Intersections.GetSize())
        {
            processInterior(yb);
        }
        else
        {
            sweepScanbeam(ActiveChains, yb);
        }

        if(flags & RemoveEdgesFlag)
        {
            unsigned i, pos;
            for(i = pos = 0; i < ActiveChains.GetSize(); ++i)
            {
                MonoChainType* mc = ActiveChains[i];
                if((mc->flags & EndChainFlag) == 0)
                {
                    ActiveChains[pos++] = mc;
                }
            }
            ActiveChains.CutAt(pos);
        }
        yb = yt;
    }
}

}}
}   // namespace f4m_142392660

// @f4 0x142392bf0
namespace f4m_142392bf0 {
struct Entry_142392bf0 { unsigned key, unknown; float value; };

int FUN_142392bf0(const Entry_142392bf0* left, const Entry_142392bf0* right)
{
    return left->key != right->key ? left->key < right->key : left->value < right->value;
}
}   // namespace f4m_142392bf0

// @f4 0x142392c10
namespace f4m_142392c10 {
// Same code as 0x142377440 (matched). Original name unknown.

struct FloatKey_142392c10
{
	void* unk00;
	float m_key;

	bool FUN_142392c10(const FloatKey_142392c10& a_other) const;
};

bool FloatKey_142392c10::FUN_142392c10(const FloatKey_142392c10& a_other) const
{
	return a_other.m_key > m_key;
}
}   // namespace f4m_142392c10

// @f4 0x142392c20
namespace f4m_142392c20 {
// Same code as 0x142377450 (matched). Original name unknown.

struct PositionedItem
{
    void* owner;
    float x;
    float y;
    float z;
};

bool FUN_142392c20(const PositionedItem* first, const PositionedItem* second)
{
    if (first->x != second->x)
        return first->x < second->x;
    if (first->y != second->y)
        return first->y < second->y;
    return first->z < second->z;
}
}   // namespace f4m_142392c20

// @f4 0x142392c70
namespace f4m_142392c70 {
struct PagedStorage {
    void* heap;
    size_t size;
    size_t pageCount;
    size_t pageCapacity;
    uint64_t** pages;
};

extern void FUN_142391df0(PagedStorage* storage, size_t pageIndex);

uint64_t* FUN_142392c70(PagedStorage* storage)
{
    const size_t elementsPerPage = 16;
    size_t pageIndex = storage->size / elementsPerPage;
    if (pageIndex >= storage->pageCount) {
        FUN_142391df0(storage, pageIndex);
    }
    return &storage->pages[pageIndex][storage->size % elementsPerPage];
}
}   // namespace f4m_142392c70

// @f4 0x142392cb0
namespace f4m_142392cb0 {
struct Element
{
    uint32_t unknown000;
    uint32_t unknown004;
    uint32_t unknown008;
};

struct Object
{
    uint8_t unknown000[0x8];
    uint64_t count;
    uint64_t capacity;
    uint8_t unknown018[0x8];
    Element** blocks;
};

void FUN_142391e90(Object* object, uint64_t blockIndex);

Element* FUN_142392cb0(Object* object)
{
    uint64_t blockIndex = object->count >> 4;
    if (blockIndex >= object->capacity)
    {
        FUN_142391e90(object, blockIndex);
    }
    uint32_t slot = (uint32_t)object->count & 0xf;
    Element* block = object->blocks[blockIndex];
    return &block[slot];
}
}   // namespace f4m_142392cb0

// @f4 0x142392d00
namespace f4m_142392d00 {
extern "C" void FUN_142391f30(void* self, uint64_t index);

struct Cls_142392d00 {
    uint8_t unk00[8];
    uint64_t flags;
    uint64_t count;
    uint8_t unk18[8];
    void** data;
};

extern "C" void* FUN_142392d00(Cls_142392d00* self)
{
    uint64_t idx = self->flags >> 2;
    if (idx >= self->count) {
        FUN_142391f30(self, idx);
    }
    uint32_t eax = static_cast<uint32_t>(self->flags) & 3;
    uint64_t rcx = static_cast<uint64_t>(eax) * 5;
    void** rdx = self->data;
    uint8_t* rax = static_cast<uint8_t*>(rdx[idx]);
    return rax + rcx * 4;
}
}   // namespace f4m_142392d00

// @f4 0x142392d50
namespace f4m_142392d50 {
struct Element
{
    uint8_t unknown000[0x18];
};

struct Object
{
    uint8_t unknown000[0x8];
    uint64_t count;
    uint64_t capacity;
    uint8_t unknown018[0x8];
    Element** blocks;
};

void FUN_142391fd0(Object* object, uint64_t blockIndex);

Element* FUN_142392d50(Object* object)
{
    uint64_t blockIndex = object->count >> 4;
    if (blockIndex >= object->capacity)
    {
        FUN_142391fd0(object, blockIndex);
    }
    uint32_t slot = (uint32_t)object->count & 0xf;
    Element* block = object->blocks[blockIndex];
    return &block[slot];
}
}   // namespace f4m_142392d50

// @f4 0x142392da0
namespace f4m_142392da0 {
extern "C" void FUN_142392070(void* self, uint64_t index);

struct Cls_142392da0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t* unk20;
};

extern "C" void* FUN_142392da0(Cls_142392da0* self)
{
    uint64_t index = self->unk08 >> 4;
    if (index >= self->unk10) {
        FUN_142392070(self, index);
    }
    uint64_t offset = (self->unk08 & 0xF) << 5;
    return reinterpret_cast<void*>(offset + self->unk20[index]);
}
}   // namespace f4m_142392da0

// @f4 0x142392de0
namespace f4m_142392de0 {
struct Element
{
    uint32_t unknown000;
    uint32_t unknown004;
    uint32_t unknown008;
};

struct Object
{
    uint8_t unknown000[0x8];
    uint64_t count;
    uint64_t capacity;
    uint8_t unknown018[0x8];
    Element** blocks;
};

void FUN_142392110(Object* object, uint64_t blockIndex);

Element* FUN_142392de0(Object* object)
{
    uint64_t blockIndex = object->count >> 4;
    if (blockIndex >= object->capacity)
    {
        FUN_142392110(object, blockIndex);
    }
    uint32_t slot = (uint32_t)object->count & 0xf;
    Element* block = object->blocks[blockIndex];
    return &block[slot];
}
}   // namespace f4m_142392de0

// @f4 0x142392e30
namespace f4m_142392e30 {
struct PagedStorage {
    void* heap;
    size_t size;
    size_t pageCount;
    size_t pageCapacity;
    uint64_t** pages;
};

extern void FUN_1423921b0(PagedStorage* storage, size_t pageIndex);

uint64_t* FUN_142392e30(PagedStorage* storage)
{
    const size_t elementsPerPage = 16;
    size_t pageIndex = storage->size / elementsPerPage;
    if (pageIndex >= storage->pageCount) {
        FUN_1423921b0(storage, pageIndex);
    }
    return &storage->pages[pageIndex][storage->size % elementsPerPage];
}
}   // namespace f4m_142392e30

// @f4 0x142392e70
namespace f4m_142392e70 {
// FUN_142392e70: returns the slot for the next element of a paged array (16 entries of 24
// bytes per page), adding a page when needed.

struct PagedEntry
{
    unsigned char data[0x18];
};

struct PagedArray
{
    PagedEntry* FUN_142392e70();
    void FUN_142392250(unsigned long long a_page);

    void* unk00;
    unsigned long long size;
    unsigned long long pageCount;
    void* unk18;
    PagedEntry** pages;
};

PagedEntry* PagedArray::FUN_142392e70()
{
    unsigned long long page = size >> 4;
    if (page >= pageCount) {
        FUN_142392250(page);
    }
    return &pages[page][static_cast<unsigned int>(size) & 0xf];
}
}   // namespace f4m_142392e70

// @f4 0x142392ec0
namespace f4m_142392ec0 {
struct PagedStorage {
    void* heap;
    size_t size;
    size_t pageCount;
    size_t pageCapacity;
    uint64_t** pages;
};

extern void FUN_1423922f0(PagedStorage* storage, size_t pageIndex);

uint64_t* FUN_142392ec0(PagedStorage* storage)
{
    const size_t elementsPerPage = 16;
    size_t pageIndex = storage->size / elementsPerPage;
    if (pageIndex >= storage->pageCount) {
        FUN_1423922f0(storage, pageIndex);
    }
    return &storage->pages[pageIndex][storage->size % elementsPerPage];
}
}   // namespace f4m_142392ec0

// @f4 0x142392f00
namespace f4m_142392f00 {
struct Element
{
    uint32_t unknown000;
    uint32_t unknown004;
    uint32_t unknown008;
};

struct Object
{
    uint8_t unknown000[0x8];
    uint64_t count;
    uint64_t capacity;
    uint8_t unknown018[0x8];
    Element** blocks;
};

void FUN_142392390(Object* object, uint64_t blockIndex);

Element* FUN_142392f00(Object* object)
{
    uint64_t blockIndex = object->count >> 4;
    if (blockIndex >= object->capacity)
    {
        FUN_142392390(object, blockIndex);
    }
    uint32_t slot = (uint32_t)object->count & 0xf;
    Element* block = object->blocks[blockIndex];
    return &block[slot];
}
}   // namespace f4m_142392f00

// @f4 0x142392f50
namespace f4m_142392f50 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_Hairliner.cpp, Hairliner::decomposePath (forwardMax/reverseMax end tests follow the game)
// src: PC_PDB_2019 0x142392f50

namespace Scaleform { namespace Render {

typedef float CoordType;
typedef size_t UPInt;

class LinearHeap;

struct SrcVertexType { CoordType x, y; };

struct HorizontalEdgeType
{
    CoordType x1;
    CoordType x2;
    CoordType y;
    unsigned  lv;
    unsigned  rv;
};

class ArrayPagedSrc
{
public:
    const SrcVertexType& operator [] (UPInt i) const { return Pages[i >> 4][i & 15]; }
private:
    LinearHeap*    pHeap;
    UPInt          Size;
    UPInt          NumPages;
    UPInt          MaxPages;
    SrcVertexType** Pages;
};

class ArrayPagedU
{
public:
    void PushBack(const unsigned& val)
    {
        *dataPtr() = val;
        ++Size;
    }
    void FUN_142376130(UPInt nb);
private:
    unsigned* dataPtr()
    {
        UPInt nb = Size >> 4;
        if (nb >= NumPages)
            FUN_142376130(nb);
        return Pages[nb] + (Size & 15);
    }
    LinearHeap* pHeap;
    UPInt       Size;
    UPInt       NumPages;
    UPInt       MaxPages;
    unsigned**  Pages;
};

class ArrayPagedH
{
public:
    void PushBack(const HorizontalEdgeType& val)
    {
        *dataPtr() = val;
        ++Size;
    }
    void FUN_142391f30(UPInt nb);
private:
    HorizontalEdgeType* dataPtr()
    {
        UPInt nb = Size >> 2;
        if (nb >= NumPages)
            FUN_142391f30(nb);
        return Pages[nb] + (Size & 3);
    }
    LinearHeap*          pHeap;
    UPInt                Size;
    UPInt                NumPages;
    UPInt                MaxPages;
    HorizontalEdgeType** Pages;
};

struct PathType
{
    unsigned start, end;
};

class Hairliner
{
public:
    void decomposePath(const PathType& path);
    void FUN_142392430(unsigned idx, unsigned numEdges, int dir);

private:
    inline bool forwardMin(int idx, int start) const;
    inline bool reverseMin(int idx, int end) const;
    inline bool forwardMax(int idx, int end) const;
    inline bool reverseMax(int idx, int start) const;

    char           pad0[72];
    ArrayPagedSrc  SrcVertices;
    char           pad1[320 - 112];
    ArrayPagedU    Scanbeams;
    ArrayPagedH    HorizontalEdges;
};

inline bool Hairliner::forwardMin(int idx, int start) const
{
    CoordType y = SrcVertices[idx].y;
    if(idx <= start) return SrcVertices[idx+1].y > y;
    return SrcVertices[idx-1].y >= y && SrcVertices[idx+1].y > y;
}

inline bool Hairliner::reverseMin(int idx, int end) const
{
    CoordType y = SrcVertices[idx].y;
    if(idx >= end) return SrcVertices[idx-1].y > y;
    return SrcVertices[idx-1].y > y && SrcVertices[idx+1].y >= y;
}

inline bool Hairliner::forwardMax(int idx, int end) const
{
    if(idx >= end) return true;
    return SrcVertices[idx+1].y <= SrcVertices[idx].y;
}

inline bool Hairliner::reverseMax(int idx, int start) const
{
    if(idx <= start) return true;
    return SrcVertices[idx-1].y <= SrcVertices[idx].y;
}

void Hairliner::decomposePath(const PathType& path)
{
    int start = path.start;
    int end   = path.end;
    unsigned i;
    CoordType y1 = SrcVertices[start].y;
    Scanbeams.PushBack(start);
    for(i = start+1; i <= (unsigned)end; ++i)
    {
        const SrcVertexType& v1 = SrcVertices[i-1];
        const SrcVertexType& v2 = SrcVertices[i];
        if(v2.y != y1)
        {
            Scanbeams.PushBack(i);
            y1 = v2.y;
        }
        else
        if(v1.x != v2.x)
        {
            HorizontalEdgeType he;
            he.x1 = v1.x;
            he.x2 = v2.x;
            he.y  = v2.y;
            he.lv = ~0U;
            he.rv = ~0U;
            if(he.x1 > he.x2) { CoordType t = he.x1; he.x1 = he.x2; he.x2 = t; }
            HorizontalEdges.PushBack(he);
        }
    }

    int min, max;
    int numEdges;

    for(min = start; min < end; ++min)
    {
        if(forwardMin(min, start))
        {
            numEdges = 1;
            max = min + 1;
            while(!forwardMax(max, end))
            {
                ++numEdges;
                ++max;
            }
            FUN_142392430(min, numEdges, +1);
            min += numEdges - 1;
        }
    }

    for(min = end; min > start; --min)
    {
        if(reverseMin(min, end))
        {
            numEdges = 1;
            max = min - 1;
            while(!reverseMax(max, start))
            {
                ++numEdges;
                --max;
            }
            FUN_142392430(min, numEdges, -1);
            min -= numEdges - 1;
        }
    }
}

}}
}   // namespace f4m_142392f50
