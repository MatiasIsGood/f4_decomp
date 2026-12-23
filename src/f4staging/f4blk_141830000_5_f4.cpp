// src/f4staging/f4blk_141830000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <new>

// @f4 0x1418357d0
namespace f4m_1418357d0 {
template <typename T, typename A>
class hkArray {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hkContainerHeapAllocator;

struct hkGeometryUtils {
    struct Node {
        struct Triangle;
        struct Edge {
            Edge(Edge const& other);
            uint32_t m_endpointIndex;
            hkArray<Triangle, hkContainerHeapAllocator> m_triangles;
            hkArray<uint32_t, hkContainerHeapAllocator> m_triangleIndices;
            int m_numIncoming;
            int m_numOutgoing;
            bool m_nonManifold;
            bool m_inconsistentWinding;
            bool m_processed;
        };
    };
};

namespace hkTrait {
template <int V>
struct TraitBool {};
}

struct hkArrayUtil {
    template <typename T>
    static void constructWithArray(T* t, int n, T const* tcopy, hkTrait::TraitBool<0> formal);
};

// src: PC_PDB_2019 0x1418357d0
template <>
void hkArrayUtil::constructWithArray<hkGeometryUtils::Node::Edge>(hkGeometryUtils::Node::Edge* t, int n,
                                                                  hkGeometryUtils::Node::Edge const* tcopy,
                                                                  hkTrait::TraitBool<0> formal)
{
    for (int i = 0; i < n; ++i) {
        ::new (static_cast<void*>(&t[i])) hkGeometryUtils::Node::Edge(tcopy[i]);
    }
}
}   // namespace f4m_1418357d0
