// src/f4staging/f4blk_142390000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>
#include <string.h>

// @f4 0x1423911e0
namespace f4m_1423911e0 {
// src: PC_PDB_2019 0x1423911e0 (function name, class names)
// src: PDB 1.10.155 (member, parameter and helper names, layouts, base classes, template arguments, slot 0)
namespace Scaleform
{
    namespace Alg
    {
        // src: PDB 1.10.155 (QuickSortSliced, with its instance's template arguments)
        template <class Container, class Order>
        void QuickSortSliced(Container& items, unsigned __int64 first, unsigned __int64 last, Order before);

        // src: PDB 1.10.155 (QuickSort)
        template <class Container, class Order>
        inline void QuickSort(Container& items, Order before)
        {
            QuickSortSliced(items, 0, items.GetSize(), before);
        }
    }

    namespace Render
    {
        class LinearHeap;

        // src: PDB 1.10.155 (members, GetSize, operator[], Clear, CutAt)
        template <class T, int Shift, int PoolGrowth>
        class ArrayPaged
        {
        public:
            unsigned __int64 GetSize() const { return Size; }

            T& operator[](unsigned __int64 i) { return Pages[i >> Shift][i & ((1 << Shift) - 1)]; }

            void Clear() { Size = 0; }

            void CutAt(unsigned __int64 newSize)
            {
                if (newSize < Size)
                {
                    Size = newSize;
                }
            }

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

        // src: PDB 1.10.155 (base, members, nested types, Tessellate, buildGraph, generateContourAA, generateTriangles)
        class Hairliner : public TessBase
        {
        public:
            struct TriangleType;

            // src: PDB 1.10.155 (members, Visited)
            struct FanEdgeType
            {
                enum
                {
                    Visited = 0x80000000U
                };

                unsigned int node1;
                unsigned int node2;
                float slope;
            };

            void Tessellate();

        private:
            void buildGraph();
            void generateContourAA(unsigned int startEdgeIdx);
            void generateTriangles(float width);

            // Hairliner::cmpEdges (src: PDB 1.10.155); the shared map has no name there
            static bool FUN_142392bf0(const FanEdgeType& a, const FanEdgeType& b);

            uint8_t unknown008[0x10];
            float Width;
            uint8_t unknown01c[0x7c];
            ArrayPaged<TriangleType, 4, 16> Triangles;
            uint8_t unknown0c0[0xe0];
            float MinX;
            float MinY;
            float MaxX;
            float MaxY;
            uint8_t unknown1b0[0xc8];
            ArrayPaged<FanEdgeType, 4, 16> FanEdges;
        };

        // sort the fan edges, drop repeated ones, then trace and fill every contour not yet visited
        void Hairliner::Tessellate()
        {
            // an empty box: the minimum at the top of the coordinate range, the maximum at its bottom
            MinX = 1e30f;
            MinY = 1e30f;
            MaxX = -1e30f;
            MaxY = -1e30f;
            Triangles.Clear();

            buildGraph();
            if (FanEdges.GetSize() < 2)
            {
                return;
            }

            Alg::QuickSort(FanEdges, FUN_142392bf0);

            unsigned __int64 n, kept;
            for (n = 1, kept = 1; n < FanEdges.GetSize(); ++n)
            {
                const FanEdgeType& prev = FanEdges[n - 1];
                const FanEdgeType& cur = FanEdges[n];
                if (prev.node1 != cur.node1 || prev.node2 != cur.node2)
                {
                    FanEdges[kept++] = cur;
                }
            }
            FanEdges.CutAt(kept);

            for (n = 0; n < FanEdges.GetSize(); ++n)
            {
                if ((FanEdges[n].node1 & FanEdgeType::Visited) == 0)
                {
                    generateContourAA((unsigned int)n);
                    generateTriangles(-Width);
                }
            }
        }
    }
}
}   // namespace f4m_1423911e0

// @f4 0x1423913a0
namespace f4m_1423913a0 {
// src: PC_PDB_2019 0x1423913a0 (function name, class names)
// src: PDB 1.10.155 (members, parameter names, layouts, base classes, template arguments)
namespace Scaleform
{
    namespace Render
    {
        class LinearHeap;

        // src: PDB 1.10.155 (member)
        template <class Type>
        class Matrix2x4Data
        {
        public:
            Type M[2][4];
        };

        // src: PDB 1.10.155 (member; 16-byte alignment as the library declares it)
        template <>
        class Matrix2x4Data<float>
        {
        public:
            __declspec(align(16)) float M[2][4];
        };

        // src: PDB 1.10.155 (base, Transform)
        template <class Type>
        class Matrix2x4 : public Matrix2x4Data<Type>
        {
        public:
            void Transform(Type* x, Type* y) const
            {
                Type oldX = *x;
                Type oldY = *y;
                *x = this->M[0][0] * oldX + this->M[0][1] * oldY + this->M[0][3];
                *y = this->M[1][0] * oldX + this->M[1][1] * oldY + this->M[1][3];
            }
        };

        // src: PDB 1.10.155 (members, GetSize, operator[])
        template <class T, unsigned Shift, unsigned PoolStep>
        class ArrayPaged
        {
        public:
            unsigned __int64 GetSize() const { return Size; }
            // the page is the index's upper bits, the slot its low Shift bits
            T& operator[](unsigned __int64 index) { return Pages[index >> Shift][index & ((1u << Shift) - 1)]; }

            LinearHeap* pHeap;
            unsigned __int64 Size;
            unsigned __int64 NumPages;
            unsigned __int64 MaxPages;
            T** Pages;
        };

        // src: PDB 1.10.155 (members, OutVertexType, Transform)
        class Hairliner
        {
        public:
            struct OutVertexType
            {
                float x;
                float y;
                unsigned int alpha;
            };

            void Transform(const Matrix2x4<float>& m);

            uint8_t unknown000[0x70];
            ArrayPaged<OutVertexType, 4, 16> OutVertices;
            uint8_t unknown098[0x108];
            float MinX;
            float MinY;
            float MaxX;
            float MaxY;
        };

        // every output vertex through the matrix, with the bounds grown around the moved points
        void Hairliner::Transform(const Matrix2x4<float>& m)
        {
            // the bounds start inverted at plus and minus 1e30
            MinX = 1e30f;
            MinY = 1e30f;
            MaxX = -1e30f;
            MaxY = -1e30f;
            for (unsigned __int64 n = 0; n < OutVertices.GetSize(); ++n)
            {
                OutVertexType& vertex = OutVertices[n];
                m.Transform(&vertex.x, &vertex.y);
                if (vertex.x < MinX) MinX = vertex.x;
                if (vertex.y < MinY) MinY = vertex.y;
                if (vertex.x > MaxX) MaxX = vertex.x;
                if (vertex.y > MaxY) MaxY = vertex.y;
            }
        }
    }
}
}   // namespace f4m_1423913a0

// @f4 0x1423914d0
namespace f4m_1423914d0 {
struct Vec2f { float x, y; };
union Slot { float f; int i; };
struct Vec3Block { float x, y; Slot z; };

struct PointDeque {
    char pad0[8];
    unsigned long long count;      // 0x08 within deque (0x78 in owner)
    unsigned long long mapSize;    // 0x10
    char pad1[8];
    Vec3Block** map;               // 0x20
};

struct PointPath {
    char pad0[0x70];
    PointDeque points;
    char pad1[0x198 - 0x70 - sizeof(PointDeque)];
    float lastX;
    float lastY;
};

extern "C" void FUN_142392110(PointDeque* dq, unsigned long long blockIndex);

inline void PushBack(PointDeque* dq, const Vec3Block& v)
{
    unsigned long long block = dq->count >> 4;
    if (block >= dq->mapSize)
        FUN_142392110(dq, block);
    dq->map[block][(unsigned int)dq->count & 0xf] = v;
    ++dq->count;
}

// Appends a point (with weight 1) if it differs from the last one; returns last index.
int FUN_1423914d0(PointPath* self, const Vec2f* p)
{
    if (p->y != self->lastY || p->x != self->lastX) {
        self->lastX = p->x;
        self->lastY = p->y;
        Vec3Block pt;
        pt.x = p->x;
        pt.y = p->y;
        pt.z.i = 1;
        PushBack(&self->points, pt);
    }
    return (int)self->points.count - 1;
}
}   // namespace f4m_1423914d0

// @f4 0x1423915a0
namespace f4m_1423915a0 {
// src: PC_PDB_2019 0x1423915a0
namespace Scaleform {
namespace Render {

typedef float CoordType;
typedef uint64_t UPInt;

extern "C" void* FUN_142392110(void* hash, uint64_t index);

template<class T, unsigned PageSh, unsigned PtrPoolInc>
class ArrayPaged
{
public:
    T& operator [] (UPInt i)
    {
        UPInt nb = i >> PageSh;
        return Pages[nb][i & ((1u << PageSh) - 1)];
    }
    const T& operator [] (UPInt i) const
    {
        UPInt nb = i >> PageSh;
        return Pages[nb][i & ((1u << PageSh) - 1)];
    }
    UPInt GetSize() const { return Size; }
    void PushBack(const T& val) { *dataPtr() = val; ++Size; }
private:
    void allocPage(UPInt nb);
    T* dataPtr()
    {
        UPInt nb = Size >> PageSh;
        if (nb >= NumPages)
            ((void (*)(void*, UPInt))FUN_142392110)(this, nb);
        return Pages[nb] + (Size & ((1u << PageSh) - 1));
    }
    void* pHeap;
    UPInt Size;
    UPInt NumPages;
    UPInt MaxPages;
    T** Pages;
};

class TessBase
{
    void* pad[1];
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
        unsigned alpha;
    };
public:
    struct PathType { unsigned start, end; };
    struct SrcEdgeType
    {
        unsigned lower;
        unsigned upper;
        CoordType slope;
        SrcEdgeType* next;
    };
    struct MonoChainType
    {
        SrcEdgeType* edge;
        CoordType ySort;
        CoordType xb;
        CoordType xt;
        unsigned flags;
        unsigned prevVertex;
    };
    struct TriangleType { unsigned v1, v2, v3; };
    struct HorizontalEdgeType
    {
        CoordType x1, x2, y;
        unsigned lv, rv;
    };
    enum { EndChainFlag = 1, EventFlag = 2 };
    CoordType calcX(const SrcEdgeType* edge, CoordType y) const;
    unsigned addEventVertex(const MonoChainType* mc, CoordType yb, bool enforce);
private:
    unsigned addEventVertex(const SrcVertexType& v1);

    void* pHeap;                                   // 0x08
    CoordType Epsilon;                             // 0x10
    CoordType IntersectionEpsilon;                 // 0x14
    CoordType Width;                               // 0x18
    ArrayPaged<PathType, 4, 4> Paths;              // 0x20
    ArrayPaged<SrcVertexType, 4, 16> SrcVertices;  // 0x48
    ArrayPaged<OutVertexType, 4, 16> OutVertices;  // 0x70
    ArrayPaged<TriangleType, 4, 16> Triangles;     // 0x98
    unsigned LastVertex;                           // 0xc0
    uint8_t padC4[4];
    ArrayPaged<SrcEdgeType, 4, 16> SrcEdges;       // 0xc8
    ArrayPaged<MonoChainType, 4, 8> MonoChains;    // 0xf0
    ArrayPaged<MonoChainType*, 4, 8> MonoChainsSorted; // 0x118
    ArrayPaged<unsigned, 4, 16> Scanbeams;         // 0x140
    ArrayPaged<HorizontalEdgeType, 2, 4> HorizontalEdges; // 0x168
    unsigned StartHorizontals;                     // 0x190
    unsigned NumHorizontals;                       // 0x194
    CoordType LastX;                               // 0x198
    CoordType LastY;                               // 0x19c
    uint8_t tail[0x260];
};

} // namespace Render
} // namespace Scaleform

typedef Scaleform::Render::Hairliner Hairliner;
typedef Scaleform::Render::Hairliner::SrcVertexType SrcVertex;
typedef Scaleform::Render::Hairliner::SrcEdgeType SrcEdge;
typedef Scaleform::Render::Hairliner::MonoChainType MonoChain;

extern double DAT_142c5ac20;

inline float Hairliner::calcX(const SrcEdge* edge, float y) const
{
    const SrcVertex& lower = SrcVertices[edge->lower];
    return lower.x + (y - lower.y) * edge->slope;
}

unsigned int Hairliner::addEventVertex(const MonoChain* mc, float yb, bool enforce)
{
    if (!enforce)
    {
        if ((mc->flags & EventFlag) != 0 && SrcVertices[mc->edge->lower].y == yb)
            return this->addEventVertex(SrcVertices[mc->edge->lower]);
        else
            return ~0U;
    }
    else
    {
        if ((mc->flags & EndChainFlag) != 0 && SrcVertices[mc->edge->upper].y == yb)
            return this->addEventVertex(SrcVertices[mc->edge->upper]);

        if (SrcVertices[mc->edge->lower].y == yb)
            return this->addEventVertex(SrcVertices[mc->edge->lower]);

        float x = calcX(mc->edge, yb);
        if (yb != LastY)
        {
            LastX = x;
            LastY = yb;
            OutVertexType v2 = { x, yb, 1 };
            OutVertices.PushBack(v2);
        }
        else if (fabsf(x - LastX) > Epsilon)
        {
            LastX = x;
            LastY = yb;
            OutVertexType v2 = { x, yb, 1 };
            OutVertices.PushBack(v2);
        }
    }
    return (unsigned int)OutVertices.GetSize() - 1;
}
}   // namespace f4m_1423915a0

// @f4 0x142391780
namespace f4m_142391780 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_Hairliner.cpp, Hairliner::addJoin (Math2D helpers from Render_Math2D.h)
// src: PC_PDB_2019 0x142391780

namespace Scaleform { namespace Render {

typedef float CoordType;
typedef size_t UPInt;

class LinearHeap;

namespace Math2D {
inline CoordType Distance(CoordType x1, CoordType y1, CoordType x2, CoordType y2)
{
    CoordType dx = x2 - x1;
    CoordType dy = y2 - y1;
    return sqrtf(dx * dx + dy * dy);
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
    if(fabs(den) < epsilon)
    {
        return false;
    }
    CoordType u = na / den;
    *x = ax + u * (bx-ax);
    *y = ay + u * (by-ay);
    return true;
}
}

struct OutVertexType
{
    CoordType x, y;
    unsigned  alpha;
};

struct TriangleType
{
    unsigned v1, v2, v3;
};

class ArrayPagedOut
{
public:
    void PushBack(const OutVertexType& val)
    {
        *dataPtr() = val;
        ++Size;
    }
    UPInt GetSize() const { return Size; }
    void FUN_142392110(UPInt nb);
private:
    OutVertexType* dataPtr()
    {
        UPInt nb = Size >> 4;
        if (nb >= NumPages)
            FUN_142392110(nb);
        return Pages[nb] + (Size & 15);
    }
    LinearHeap*     pHeap;
    UPInt           Size;
    UPInt           NumPages;
    UPInt           MaxPages;
    OutVertexType** Pages;
};

class ArrayPagedTri
{
public:
    void PushBack(const TriangleType& val)
    {
        *dataPtr() = val;
        ++Size;
    }
    void FUN_142392390(UPInt nb);
private:
    TriangleType* dataPtr()
    {
        UPInt nb = Size >> 4;
        if (nb >= NumPages)
            FUN_142392390(nb);
        return Pages[nb] + (Size & 15);
    }
    LinearHeap*    pHeap;
    UPInt          Size;
    UPInt          NumPages;
    UPInt          MaxPages;
    TriangleType** Pages;
};

CoordType FUN_14238faa0(const OutVertexType& v1, const OutVertexType& v2, const OutVertexType& v3,
                        CoordType len1, CoordType len2);

class Hairliner
{
public:
    unsigned addJoin(unsigned refVertex,
                     const OutVertexType& v1,
                     const OutVertexType& v2,
                     const OutVertexType& v3,
                     CoordType len1, CoordType len2,
                     CoordType width);
private:
    char            pad0[16];
    CoordType       Epsilon;
    CoordType       IntersectionEpsilon;
    char            pad1[112 - 24];
    ArrayPagedOut   OutVertices;
    ArrayPagedTri   Triangles;
};

unsigned Hairliner::addJoin(unsigned refVertex,
                            const OutVertexType& v1,
                            const OutVertexType& v2,
                            const OutVertexType& v3,
                            CoordType len1, CoordType len2,
                            CoordType width)
{
    CoordType turn = FUN_14238faa0(v1, v2, v3, len1, len2);
    CoordType epsilon = (len1 + len2) * IntersectionEpsilon;
    CoordType dx1 = width * (v1.y - v2.y) / len1;
    CoordType dy1 = width * (v2.x - v1.x) / len1;
    CoordType dx2 = width * (v2.y - v3.y) / len2;
    CoordType dy2 = width * (v3.x - v2.x) / len2;
    CoordType xi = v2.x;
    CoordType yi = v2.y;
    OutVertexType o1, o2;
    TriangleType tri;
    unsigned nv = 1;

    o1.alpha = o2.alpha = 0;
    if (fabs(turn) < 0.125f)
    {
        if(len1 > len2) { o1.x = v2.x + dx1; o1.y = v2.y + dy1; }
        else            { o1.x = v2.x + dx2; o1.y = v2.y + dy2; }
        OutVertices.PushBack(o1);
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
                    o1.x = v2.x + dx1;
                    o1.y = v2.y + dy1;
                    o2.x = v2.x + dx2;
                    o2.y = v2.y + dy2;
                    OutVertices.PushBack(o1);
                    OutVertices.PushBack(o2);
                    nv = 2;
                }
                else
                {
                    o1.x = xi;
                    o1.y = yi;
                    OutVertices.PushBack(o1);
                }
            }
            else
            {
                lim = -width * 4;
                if(d1 <= lim)
                {
                    o1.x = xi;
                    o1.y = yi;
                    OutVertices.PushBack(o1);
                }
                else
                {
                    o1.x = v2.x + dx1 - 2*dy1;
                    o1.y = v2.y + dy1 + 2*dx1;
                    o2.x = v2.x + dx2 + 2*dy2;
                    o2.y = v2.y + dy2 - 2*dx2;
                    OutVertices.PushBack(o1);
                    OutVertices.PushBack(o2);
                    tri.v1 = refVertex;
                    tri.v2 = (unsigned)OutVertices.GetSize() - 2;
                    tri.v3 = (unsigned)OutVertices.GetSize() - 1;
                    Triangles.PushBack(tri);
                    nv = 2;
                }
            }
        }
        else
        {
            o1.x = v2.x + dx1 - dy1;
            o1.y = v2.y + dy1 + dx1;
            o2.x = v2.x + dx2 + dy2;
            o2.y = v2.y + dy2 - dx2;
            OutVertices.PushBack(o1);
            OutVertices.PushBack(o2);
            tri.v1 = refVertex;
            tri.v2 = (unsigned)OutVertices.GetSize() - 2;
            tri.v3 = (unsigned)OutVertices.GetSize() - 1;
            Triangles.PushBack(tri);
            nv = 2;
        }
    }
    return nv;
}

}}
}   // namespace f4m_142391780

// @f4 0x142391df0
namespace f4m_142391df0 {
// Bucket directory table: entry count at +0x10, capacity at +0x18, slot array at +0x20.
struct HashTbl_142391df0 {
    void* allocator;
    unsigned char pad08[8];
    unsigned long long count;
    unsigned long long capacity;
    void** slots;
};

extern "C" void* FUN_14207ffe0(void* allocator, unsigned long long size);
extern "C" void* FUN_142936d44(void* dst, const void* src, unsigned long long size);

// src: reasoned name
void* ReserveSlot_142391df0(HashTbl_142391df0* table, unsigned long long index)
{
    if (index >= table->capacity) {
        if (table->slots != 0) {
            void** grown = (void**)FUN_14207ffe0(table->allocator, table->capacity * 16);
            FUN_142936d44(grown, table->slots, table->count * 8);
            table->slots = grown;
            table->capacity = table->capacity + table->capacity;
        } else {
            table->capacity = 8;
            table->slots = (void**)FUN_14207ffe0(table->allocator, 0x40);
        }
    }
    void* slot = FUN_14207ffe0(table->allocator, 0x80);
    table->slots[index] = slot;
    table->count = table->count + 1;
    return slot;
}
}   // namespace f4m_142391df0

// @f4 0x142391e90
namespace f4m_142391e90 {
extern "C" void* FUN_14207ffe0(void* self, uint64_t size);
extern "C" void* FUN_142936d44(void* dst, const void* src, uint64_t size);

struct Cls_142391e90 {
    void* unk00;
    uint8_t unk08[8];
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

extern "C" void FUN_142391e90(Cls_142391e90* self, uint64_t index)
{
    uint64_t cap = self->unk18;
    if (index >= cap) {
        if (self->unk20 != nullptr) {
            void* old = FUN_14207ffe0(self->unk00, cap << 4);
            uint64_t count = self->unk10;
            void* prev = self->unk20;
            void* dst = old;
            void* rbx = old;
            FUN_142936d44(dst, prev, count << 3);
            uint64_t newCap = self->unk18;
            self->unk20 = rbx;
            newCap += newCap;
            self->unk18 = newCap;
        } else {
            self->unk18 = 0x10;
            void* p = FUN_14207ffe0(self->unk00, 0x80);
            self->unk20 = p;
        }
    }
    void* item = FUN_14207ffe0(self->unk00, 0xc0);
    void** arr = static_cast<void**>(self->unk20);
    arr[index] = item;
    ++self->unk10;
}
}   // namespace f4m_142391e90

// @f4 0x142391f30
namespace f4m_142391f30 {
struct Allocator;

struct PointerList {
    Allocator* allocator;
    uint64_t field_8;
    uint64_t count;
    uint64_t capacity;
    void** items;
};

extern void* FUN_14207ffe0(Allocator* allocator, uint64_t size);

void FUN_142391f30(PointerList* list, uint64_t index)
{
    if (index >= list->capacity) {
        if (list->items) {
            void** grown = static_cast<void**>(FUN_14207ffe0(list->allocator, list->capacity * 16));
            memcpy(grown, list->items, list->count * 8);
            list->items = grown;
            list->capacity = list->capacity * 2;
        } else {
            list->capacity = 4;
            list->items = static_cast<void**>(FUN_14207ffe0(list->allocator, 0x20));
        }
    }
    list->items[index] = FUN_14207ffe0(list->allocator, 0x50);
    list->count++;
}
}   // namespace f4m_142391f30

// @f4 0x142391fd0
namespace f4m_142391fd0 {
// Bucket directory table: entry count at +0x10, capacity at +0x18, slot array at +0x20.
struct HashTbl_142391fd0 {
    void* allocator;
    unsigned char pad08[8];
    unsigned long long count;
    unsigned long long capacity;
    void** slots;
};

extern "C" void* FUN_14207ffe0(void* allocator, unsigned long long size);
extern "C" void* FUN_142936d44(void* dst, const void* src, unsigned long long size);

// src: reasoned name
void* ReserveSlot_142391fd0(HashTbl_142391fd0* table, unsigned long long index)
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
    void* slot = FUN_14207ffe0(table->allocator, 0x180);
    table->slots[index] = slot;
    table->count = table->count + 1;
    return slot;
}
}   // namespace f4m_142391fd0
