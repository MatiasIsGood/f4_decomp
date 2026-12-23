// src/f4staging/f4blk_141800000_3_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141803790
namespace f4m_141803790 {
// src: PC_PDB_2019 0x141803790
struct hkGeometryProcessing
{
    struct IsoVertex
    {
        inline IsoVertex() : m_edge(-1), m_solution(0) {}
        inline IsoVertex(int e, float s) : m_edge(e), m_solution(s) {}
        int m_edge;
        float m_solution;
        static int solveTriangle(const float values[3], IsoVertex verticesOut[2], float orientation = 1.0f);
    };
};

template <typename T>
static inline T hkClamp(const T& x, const T& mi, const T& ma)
{
    if (x < mi) return mi;
    if (x > ma) return ma;
    return x;
}

template <typename T>
static inline void hkSwap(T& a, T& b)
{
    T t = a;
    a = b;
    b = t;
}

int hkGeometryProcessing::IsoVertex::solveTriangle(const float values[3], IsoVertex verticesOut[2], float orientation)
{
    int mask = 0;
    float solutions[3] = { 0.0f, 0.0f, 0.0f };
    for (int i = 0, j = 2; i < 3; j = i++)
    {
        if (values[j] != values[i] && values[j] * values[i] <= 0.0f)
        {
            mask |= 1 << j;
            solutions[j] = hkClamp(values[j] / (values[j] - values[i]), 0.0f, 1.0f);
        }
    }
    switch (mask)
    {
    case 3:
        verticesOut[0] = IsoVertex(0, solutions[0]);
        verticesOut[1] = IsoVertex(1, solutions[1]);
        if (orientation * values[1] < 0.0f) hkSwap(verticesOut[0], verticesOut[1]);
        break;
    case 5:
        verticesOut[0] = IsoVertex(2, solutions[2]);
        verticesOut[1] = IsoVertex(0, solutions[0]);
        if (orientation * values[0] < 0.0f) hkSwap(verticesOut[0], verticesOut[1]);
        break;
    case 6:
        verticesOut[0] = IsoVertex(1, solutions[1]);
        verticesOut[1] = IsoVertex(2, solutions[2]);
        if (orientation * values[2] < 0.0f) hkSwap(verticesOut[0], verticesOut[1]);
        break;
    default:
        mask = 0;
        break;
    }
    return mask;
}
}   // namespace f4m_141803790

// @f4 0x141803b90
namespace f4m_141803b90 {
struct hkContainerHeapAllocator;

template<typename T, typename Allocator>
class hkArray
{
public:
    int getSize() const { return m_size; }
    const T& operator[](int i) const { return m_data[i]; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

namespace hkGeometryProcessing
{
    struct SurfaceSampler
    {
        struct Element
        {
            float m_value;
            int m_index;
        };

        int searchElement(float value) const;

        hkArray<Element, hkContainerHeapAllocator> m_elements;
        float m_domain;
    };
}

// Binary search for the element whose value brackets the given one, then back up over earlier elements above it.
// src: PC_PDB_2019 0x141803b90
int hkGeometryProcessing::SurfaceSampler::searchElement(float value) const
{
    int lo = 0;
    int hi = m_elements.getSize() - 1;
    int index = -1;
    if (hi >= 0)
    {
        while (index < 0)
        {
            const int mid = (lo + hi) >> 1;
            if (lo < hi)
            {
                if (m_elements[mid].m_value > value)
                    hi = mid;
                else if (m_elements[mid].m_value >= value)
                    index = mid;
                else
                    lo = mid + 1;
            }
            else
            {
                index = mid;
            }
        }
        while (m_elements[index].m_value > value && index != 0)
            index--;
    }
    return index;
}
}   // namespace f4m_141803b90
