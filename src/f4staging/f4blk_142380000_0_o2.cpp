// src/f4staging/f4blk_142380000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142380900
namespace f4m_142380900 {
// src: PC_PDB_2019 0x142380900 (function name, class names)
// src: PDB 1.10.155 (members, parameter and helper names, layouts, base classes, template arguments, slot 0)
namespace Scaleform
{
    namespace Render
    {
        class LinearHeap;

        // src: PDB 1.10.155 (members, GetSize, operator[])
        template <class T, int Shift, int PoolGrowth>
        class ArrayPaged
        {
        public:
            unsigned __int64 GetSize() const { return Size; }

            const T& operator[](unsigned __int64 i) const { return Pages[i >> Shift][i & ((1 << Shift) - 1)]; }

        private:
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

        // src: PDB 1.10.155 (base, members, nested types, processInterior and its callees)
        class Tessellator : public TessBase
        {
        public:

            struct MonoChainType;

            // src: PDB 1.10.155 (members)
            struct IntersectionType
            {
                unsigned int pos1;
                unsigned int pos2;
                float y;
            };

            typedef ArrayPaged<MonoChainType*, 4, 8> MonoChainList;

            void processInterior(float yb, float yTop, unsigned int perceiveFlag);

        private:
            void swapChains(unsigned int from, unsigned int to);
            void perceiveStyles(const MonoChainList& chains);
            void sweepScanbeam(const MonoChainList& chains, float bottom);

            uint8_t unknown008[0x128];
            MonoChainList ActiveChains;
            MonoChainList InteriorChains;
            uint8_t unknown180[0x50];
            ArrayPaged<IntersectionType, 4, 4> Intersections;
            uint8_t unknown1f8[0x370];
        };

        // the scan beam's interior is swept in slices: each slice ends at the next intersection height above the
        // last one; the intersections of a slice swap their chains once the slice is swept
        void Tessellator::processInterior(float yb, float yTop, unsigned int perceiveFlag)
        {
            unsigned int first = 0;
            unsigned int last = 0;
            float top = yb;

            // the intersections at the bottom line come first
            while (last < Intersections.GetSize())
            {
                top = Intersections[last].y;
                if (top > yb)
                {
                    break;
                }
                perceiveFlag = 1;
                ++last;
            }
            swapChains(first, last);
            if (perceiveFlag)
            {
                perceiveStyles(InteriorChains);
            }

            while (last < Intersections.GetSize())
            {
                float next = top;
                first = last;
                while (last < Intersections.GetSize())
                {
                    next = Intersections[last].y;
                    if (next > top)
                    {
                        break;
                    }
                    ++last;
                }
                perceiveStyles(InteriorChains);
                sweepScanbeam(InteriorChains, yb);
                swapChains(first, last);
                yb = top;
                top = next;
            }

            perceiveStyles(ActiveChains);
            if (top < yTop)
            {
                sweepScanbeam(ActiveChains, top);
            }
        }
    }
}
}   // namespace f4m_142380900

// @f4 0x142380a90
namespace f4m_142380a90 {
namespace Scaleform {
namespace Alg {

template <class Array, class Less>
void QuickSortSliced(Array& array, size_t first, size_t last, Less less);

template <class Array, class Less>
void QuickSort(Array& array, Less less)
{
    QuickSortSliced(array, 0, array.GetSize(), less);
}

template <class Array, class Value, class Less>
size_t LowerBound(const Array& array, const Value& value, Less less)
{
    size_t first = 0;
    ptrdiff_t length = array.GetSize();
    while (length > 0) {
        ptrdiff_t half = length >> 1;
        size_t middle = first + half;
        if (less(array[middle], value)) {
            first = middle + 1;
            length -= half + 1;
        } else {
            length = half;
        }
    }
    return first;
}

} // namespace Alg

namespace Render {

class LinearHeap;
struct TessVertex;

template <class T, unsigned PageShift, unsigned PtrPoolInc>
class ArrayPaged
{
public:
    size_t GetSize() const { return Size; }
    T& operator[](size_t i) { return Pages[i >> PageShift][i & PageMask]; }
    const T& operator[](size_t i) const { return Pages[i >> PageShift][i & PageMask]; }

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

class Tessellator
{
    enum { VertexMask = 0x0FFFFFFF, LeftFlag = 0x80000000u, VisitedFlag = 0x40000000 };

    struct BaseLineType;
    struct MonoVertexType
    {
        unsigned srcVer;
        unsigned aaVer;
        MonoVertexType* next;

        bool IsLeft() const { return (srcVer & LeftFlag) != 0; }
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

    struct StrokerEdgeType
    {
        unsigned node1;
        unsigned node2;
    };

    static bool cmpStrokerEdges(const StrokerEdgeType& a, const StrokerEdgeType& b)
    {
        unsigned firstA = a.node1 & VertexMask;
        unsigned firstB = b.node1 & VertexMask;
        if (firstA != firstB)
            return firstA < firstB;
        return (a.node2 & VertexMask) < (b.node2 & VertexMask);
    }
    static bool cmpStrokerEdgeVertex(const StrokerEdgeType& a, unsigned vertex)
    {
        return (a.node1 & VertexMask) < (vertex & VertexMask);
    }

    void addStrokerEdge(unsigned from, unsigned to)
    {
        StrokerEdgeType edge = {from & VertexMask, to & VertexMask};
        if (edge.node1 != edge.node2)
            StrokerEdges.PushBack(edge);
    }

    unsigned addStrokerJoin(const StrokerEdgeType* edge, const StrokerEdgeType* next);
    void emitStrokerTrapezoid(const StrokerEdgeType* edge, unsigned first, unsigned last);
    void processStrokerEdges();

    unsigned char sweepState[712];
    ArrayPaged<MonotoneType, 4, 16> Monotones;
    ArrayPaged<MonoVertexType, 4, 16> MonoVertices;
    ArrayPaged<TessVertex, 4, 16> MeshVertices;
    unsigned char tessellationState[384];
    ArrayPaged<StrokerEdgeType, 4, 16> StrokerEdges;
};

// src: PC_PDB_2019 0x142380a90
void Tessellator::processStrokerEdges()
{
    for (size_t i = 0; i < Monotones.GetSize(); ++i) {
        const MonoVertexType* vertex = Monotones[i].start;
        if (!vertex)
            continue;
        unsigned left = vertex->srcVer;
        vertex = vertex->next;
        if (!vertex)
            continue;
        unsigned right = vertex->srcVer;
        addStrokerEdge(left, right);
        for (vertex = vertex->next; vertex; vertex = vertex->next) {
            if (vertex->IsLeft()) {
                addStrokerEdge(vertex->srcVer, left);
                left = vertex->srcVer;
            } else {
                addStrokerEdge(right, vertex->srcVer);
                right = vertex->srcVer;
            }
        }
        addStrokerEdge(right, left);
    }

    if (StrokerEdges.GetSize() < 2)
        return;
    Alg::QuickSort(StrokerEdges, cmpStrokerEdges);

    for (size_t i = 0; i < StrokerEdges.GetSize(); ++i) {
        StrokerEdgeType& edge = StrokerEdges[i];
        if (edge.node1 & VisitedFlag)
            continue;
        StrokerEdgeType reverse = {edge.node2, edge.node1};
        size_t j = Alg::LowerBound(StrokerEdges, reverse, cmpStrokerEdges);
        if (j < StrokerEdges.GetSize()) {
            StrokerEdgeType& other = StrokerEdges[j];
            if (edge.node1 == other.node2 && edge.node2 == other.node1) {
                edge.node1 |= VisitedFlag;
                other.node1 |= VisitedFlag;
            }
        }
    }

    for (size_t i = 0; i < StrokerEdges.GetSize(); ++i) {
        StrokerEdgeType* start = &StrokerEdges[i];
        if (start->node1 & VisitedFlag)
            continue;
        StrokerEdgeType* edge = start;
        unsigned firstJoin = ~0u;
        unsigned previousJoin = ~0u;
        for (;;) {
            size_t j = Alg::LowerBound(StrokerEdges, edge->node2, cmpStrokerEdgeVertex);
            StrokerEdgeType* next = 0;
            for (; j < StrokerEdges.GetSize(); ++j) {
                StrokerEdgeType& other = StrokerEdges[j];
                if (!(other.node1 & VisitedFlag) &&
                    (other.node1 & VertexMask) == (edge->node2 & VertexMask)) {
                    next = &other;
                    break;
                }
            }
            if (!next)
                break;
            unsigned joinSize = addStrokerJoin(edge, next);
            if (previousJoin != ~0u) {
                emitStrokerTrapezoid(edge, previousJoin, unsigned(MeshVertices.GetSize()) - joinSize);
                edge->node1 |= VisitedFlag;
            } else {
                firstJoin = unsigned(MeshVertices.GetSize()) - joinSize;
            }
            if (next == start) {
                emitStrokerTrapezoid(start, unsigned(MeshVertices.GetSize()) - 1, firstJoin);
                start->node1 |= VisitedFlag;
                break;
            }
            previousJoin = unsigned(MeshVertices.GetSize()) - 1;
            edge = next;
        }
    }
}

} // namespace Render
} // namespace Scaleform
}   // namespace f4m_142380a90

// @f4 0x142380f70
namespace f4m_142380f70 {
void FUN_142380f70(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg2 + 0x8);
    if (!(value1 == 0xffffffffu)) {
        const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg1 + 0x2f8);
        if (!(value1 != (value2 - 1))) {
            const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + 0x2f8);
            if (!(value3 == 0)) {
                *reinterpret_cast<uint64_t*>(arg1 + 0x2f8) = (value3 - 1);
                const uint32_t value5 = *reinterpret_cast<const uint32_t*>(arg2 + 0xc);
                const uint32_t value6 = *reinterpret_cast<const uint32_t*>(arg2 + 0x10);
                *reinterpret_cast<uint32_t*>(arg2 + 0x10) = 0xffffffffu;
                *reinterpret_cast<uint32_t*>(arg2 + 0x8) = value5;
                *reinterpret_cast<uint32_t*>(arg2 + 0xc) = value6;
                if (!(value5 != 0xffffffffu)) {
                    *reinterpret_cast<uint64_t*>(arg2) = 0;
                    return;
                }
                const uint64_t value10 = *reinterpret_cast<const uint64_t*>(arg1 + 0x310);
                const uint64_t value11 = *reinterpret_cast<const uint64_t*>(value10 + ((static_cast<uint64_t>(value5) >> 4) * 8));
                *reinterpret_cast<uint64_t*>(value11 + ((static_cast<uint64_t>((static_cast<uint32_t>(static_cast<uint64_t>(value5)) & 15)) + static_cast<uint64_t>((static_cast<uint32_t>(static_cast<uint64_t>(value5)) & 15))) * 8) + 0x8) = 0;
                return;
            }
            const uint32_t value4 = *reinterpret_cast<const uint32_t*>(arg2 + 0xc);
            const uint32_t value5 = *reinterpret_cast<const uint32_t*>(arg2 + 0x10);
            *reinterpret_cast<uint32_t*>(arg2 + 0x10) = 0xffffffffu;
            *reinterpret_cast<uint32_t*>(arg2 + 0x8) = value4;
            *reinterpret_cast<uint32_t*>(arg2 + 0xc) = value5;
            if (!(value4 != 0xffffffffu)) {
                *reinterpret_cast<uint64_t*>(arg2) = 0;
                return;
            }
            const uint64_t value9 = *reinterpret_cast<const uint64_t*>(arg1 + 0x310);
            const uint64_t value10 = *reinterpret_cast<const uint64_t*>(value9 + ((static_cast<uint64_t>(value4) >> 4) * 8));
            *reinterpret_cast<uint64_t*>(value10 + ((static_cast<uint64_t>((static_cast<uint32_t>(static_cast<uint64_t>(value4)) & 15)) + static_cast<uint64_t>((static_cast<uint32_t>(static_cast<uint64_t>(value4)) & 15))) * 8) + 0x8) = 0;
            return;
        }
        const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg2 + 0xc);
        const uint32_t value4 = *reinterpret_cast<const uint32_t*>(arg2 + 0x10);
        *reinterpret_cast<uint32_t*>(arg2 + 0x10) = 0xffffffffu;
        *reinterpret_cast<uint32_t*>(arg2 + 0x8) = value3;
        *reinterpret_cast<uint32_t*>(arg2 + 0xc) = value4;
        if (!(value3 != 0xffffffffu)) {
            *reinterpret_cast<uint64_t*>(arg2) = 0;
            return;
        }
        const uint64_t value8 = *reinterpret_cast<const uint64_t*>(arg1 + 0x310);
        const uint64_t value9 = *reinterpret_cast<const uint64_t*>(value8 + ((static_cast<uint64_t>(value3) >> 4) * 8));
        *reinterpret_cast<uint64_t*>(value9 + ((static_cast<uint64_t>((static_cast<uint32_t>(static_cast<uint64_t>(value3)) & 15)) + static_cast<uint64_t>((static_cast<uint32_t>(static_cast<uint64_t>(value3)) & 15))) * 8) + 0x8) = 0;
        return;
    }
    return;
}
}   // namespace f4m_142380f70

// @f4 0x142380ff0
namespace f4m_142380ff0 {
uint64_t FUN_142381e70(uint64_t, uint32_t);

void FUN_142380ff0(uint64_t argument1,int64_t argument2,int argument3)

{
  uint64_t *value1;
  uint64_t value2;
  uint64_t *destination3;
  int64_t *destination4;
  
  if (argument3 != 0) {
    destination4 = *(int64_t **)(argument2 + 8);
    if (destination4 == (int64_t *)0x0) {
      value2 = FUN_142381e70((uint64_t)(argument1),(uint32_t)(argument3));
      *(uint64_t *)(argument2 + 8) = value2;
      return;
    }
    if ((*(int *)((int64_t)destination4 + 0x14) != argument3) && (*destination4 != 0)) {
      destination3 = (uint64_t *)FUN_142381e70((uint64_t)(argument1),(uint32_t)(argument3));
      value1 = *(uint64_t **)(argument2 + 8);
      *destination3 = *value1;
      destination3[1] = value1[1];
      destination3[2] = value1[2];
      destination3[3] = value1[3];
      destination4 = *(int64_t **)(argument2 + 8);
      *destination4 = 0;
      destination4[1] = -1;
      *(uint32_t *)(destination4 + 2) = 0xffffffff;
      destination4[3] = 0;
    }
    *(int *)((int64_t)destination4 + 0x14) = argument3;
  }
  return;
}
}   // namespace f4m_142380ff0
