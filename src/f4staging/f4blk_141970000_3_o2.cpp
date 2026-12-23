// src/f4staging/f4blk_141970000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141973630
namespace f4m_141973630 {
// src: PC_PDB_2019 0x141973630

struct Vertex_141973630
{
    char pad00[0x10];
    int m_x;   // 0x10
    int m_y;   // 0x14

    int compare(const Vertex_141973630& other) const
    {
        if (m_x < other.m_x) return -1;
        if (m_x > other.m_x) return 1;
        if (m_y < other.m_y) return -1;
        if (m_y > other.m_y) return 1;
        return 0;
    }
};

struct Triangle_141973630
{
    char pad00[0x10];
    Vertex_141973630* m_vertices[3];   // 0x10
    uintptr_t m_links[3];              // 0x28

    Vertex_141973630* vertex(int i) const { return m_vertices[i]; }
    unsigned ip1mod3(unsigned i) const { return (0x09 >> (i << 1)) & 3; }
    uintptr_t link(int i) const { return m_links[i]; }
};

struct Edge_141973630
{
    Triangle_141973630* m_triangle;   // 0x00
    int m_index;                      // 0x08

    Edge_141973630(Triangle_141973630* t, int i) : m_triangle(t), m_index(i) {}
    Edge_141973630(uintptr_t uid) : m_triangle(nullptr), m_index(0)
    {
        m_index = (int)(uid & 3);
        uintptr_t cleared = uid & ~(uintptr_t)3;
        m_triangle = *(Triangle_141973630**)&cleared;
    }

    Triangle_141973630* triangle() const { return m_triangle; }
    bool isValid() const { return triangle() != nullptr; }
    Edge_141973630 link() const { return Edge_141973630(m_triangle->link(m_index)); }
    Vertex_141973630& start() const { return *m_triangle->vertex(m_index); }
    Vertex_141973630& end() const { return *m_triangle->vertex((int)m_triangle->ip1mod3((unsigned)m_index)); }
    bool isNaked() const { return !link().isValid(); }
    bool isOrdered() const
    {
        int c = start().compare(end());
        if (c < 0) return true;
        if (c > 0) return false;
        return true;
    }
    bool isMaster() const { return isOrdered() || isNaked(); }

    Edge_141973630 master() const;
};

Edge_141973630 Edge_141973630::master() const
{
    if (isMaster()) return Edge_141973630(m_triangle, m_index);
    return link();
}
}   // namespace f4m_141973630

// @f4 0x1419737f0
namespace f4m_1419737f0 {
// Layouts this function needs; include/ does not declare these types yet. Field names are
// offsets, not meanings: this function only writes the fields named here.

struct Owner {
    char unknown_00[0x38];
    char field_38;   // the sub-object the called function takes; only its address is used here
};

// The record the called function returns. The entry is dropped when it returns null.
#pragma pack(push, 1)
struct EntryNode {
    char unknown_00[0x10];
    void* field_10;
    void* field_18;
    void* field_20;
    char unknown_28[0x1a];
    unsigned short field_42;
    unsigned short field_44;
};
#pragma pack(pop)

extern EntryNode* FUN_141965750(void* container, void* value10, void* value18, void* value20);

void FUN_1419737f0(Owner* self, void* value10, void* value18, void* value20)
{
    EntryNode* node = FUN_141965750(&self->field_38, value10, value18, value20);

    if (node != 0) {
        node->field_10 = value10;
        node->field_18 = value18;
        node->field_42 = 0;
        node->field_44 = 0;
        node->field_20 = value20;
    }
}
}   // namespace f4m_1419737f0

// @f4 0x141973840
namespace f4m_141973840 {
struct hkContainerHeapAllocator;
struct hkgpTriangulatorBase;
struct hkgpTriangulatorBase__TriangleBase;
struct hkgpTriangulatorBase__DefaultEdgeData_hkContainerHeapAllocator_;
struct hkgpTriangulatorBase__SparseEdgeDataPolicy_hkgpTriangulatorBase__DefaultEdgeData_hkContainerHeapAllocator__hkContainerHeapAllocator_;

template <typename A, typename V, typename T, typename E, typename P, int I, int J, int K, int L>
struct hkgpTriangulatorType;

struct hkgpTriangulatorBase__VertexBase
{
    unsigned char pad00[0x10];
    int x;
    int y;
    unsigned __int64 flags;
};

typedef hkgpTriangulatorType<hkContainerHeapAllocator, hkgpTriangulatorBase__VertexBase, hkgpTriangulatorBase__TriangleBase, hkgpTriangulatorBase__DefaultEdgeData_hkContainerHeapAllocator_, hkgpTriangulatorBase__SparseEdgeDataPolicy_hkgpTriangulatorBase__DefaultEdgeData_hkContainerHeapAllocator__hkContainerHeapAllocator_, -1, 4, 15, 0> Triangulator141973840;

struct TriangulatorVertex141973840
{
    unsigned char pad00[0x10];
    int x;
    int y;
    unsigned __int64 flags;
};

struct VertexList141973840
{
    unsigned char pad00[0x20];
};

extern "C" TriangulatorVertex141973840* FUN_141965940(VertexList141973840* list);

template <>
struct hkgpTriangulatorType<hkContainerHeapAllocator, hkgpTriangulatorBase__VertexBase, hkgpTriangulatorBase__TriangleBase, hkgpTriangulatorBase__DefaultEdgeData_hkContainerHeapAllocator_, hkgpTriangulatorBase__SparseEdgeDataPolicy_hkgpTriangulatorBase__DefaultEdgeData_hkContainerHeapAllocator__hkContainerHeapAllocator_, -1, 4, 15, 0>
{
    typedef TriangulatorVertex141973840 Vertex;

    Vertex* newVertex(int x, int y, unsigned int constraint);
};

// src: PC_PDB_2019 0x141973840
Triangulator141973840::Vertex* Triangulator141973840::newVertex(int x, int y, unsigned int constraint)
{
    Vertex* vertex = FUN_141965940((VertexList141973840*)((unsigned char*)this + 0x20));
    if (vertex)
    {
        unsigned int value = constraint;
        vertex->x = x;
        vertex->y = y;
        unsigned int low = value & 1;
        unsigned __int64 wide = low;
        unsigned __int64 shifted = wide;
        unsigned __int64 masked = wide;
        shifted >>= 2;
        masked &= 3;
        shifted = ~shifted;
        shifted <<= 2;
        vertex->flags = masked | shifted;
    }
    return vertex;
}
}   // namespace f4m_141973840

// @f4 0x141973b90
namespace f4m_141973b90 {
// src: Havok 2014 SDK Common/Internal/GeometryProcessing/Triangulator/hkgpTriangulator.inl:169-182 (notInCircle); minimal class shell, names per PDB
struct hkContainerHeapAllocator;
template<class T0, class T1, class T2, class T3, class T4, int V5, int V6, int V7, int V8> class hkgpTriangulatorType;
class hkgpTriangulatorBase
{
public:
    struct TriangleBase { };
    struct VertexBase { };
    template<class T0> struct DefaultEdgeData { };
    template<class T0, class T1> struct SparseEdgeDataPolicy { };
};
template<> class hkgpTriangulatorType<hkContainerHeapAllocator,hkgpTriangulatorBase::VertexBase,hkgpTriangulatorBase::TriangleBase,hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>,hkgpTriangulatorBase::SparseEdgeDataPolicy<hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>,hkContainerHeapAllocator>,-1,4,15,0>
{
public:
    static unsigned int notInCircle(int ax, int ay, int bx, int by, int cx, int cy, int dx, int dy);
};
typedef hkgpTriangulatorType<hkContainerHeapAllocator,hkgpTriangulatorBase::VertexBase,hkgpTriangulatorBase::TriangleBase,hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>,hkgpTriangulatorBase::SparseEdgeDataPolicy<hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>,hkContainerHeapAllocator>,-1,4,15,0> hkgpTri;

unsigned int hkgpTri::notInCircle(int ax, int ay, int bx, int by, int cx, int cy, int dx, int dy)
{
    ax -= dx; ay -= dy;
    bx -= dx; by -= dy;
    cx -= dx; cy -= dy;
    const __int64 d0 = (__int64)(ax * by - bx * ay);
    const __int64 d1 = (__int64)(bx * cy - cx * by);
    const __int64 d2 = (__int64)(cx * ay - ax * cy);
    const __int64 l0 = (__int64)(ax * ax + ay * ay);
    const __int64 l1 = (__int64)(bx * bx + by * by);
    const __int64 l2 = (__int64)(cx * cx + cy * cy);
    return (unsigned int)(((l0 * d1 + l1 * d2 + l2 * d0) * (__int64)(-1)) >= 0);
}
}   // namespace f4m_141973b90
