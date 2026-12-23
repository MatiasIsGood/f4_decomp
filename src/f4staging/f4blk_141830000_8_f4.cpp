// src/f4staging/f4blk_141830000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141838df0
namespace f4m_141838df0 {
struct hkcdFourAabb {
    hkVector4f m_lx, m_hx, m_ly, m_hy, m_lz, m_hz;
};

class hkcdSimdTree : public hkBaseObject {
public:
    struct Node : hkcdFourAabb {
        unsigned m_data[4];
    };
    hkArray<Node> m_nodes;
    virtual void checkIntegrity() const;
};

class hkcdDynamicSimdTree : public hkcdSimdTree {
public:
    struct Location {
        unsigned m_node : 30;
        unsigned m_child : 2;
    };
    hkInplaceArray<int, 64> m_freeLeaves, m_freeNodes;
    hkArray<Location> m_nodesParents, m_leafLocations;
    __forceinline unsigned getLeafData(const Location* target) const {
        const Location& loc = *target;
        unsigned parent = loc.m_node;
        unsigned child = loc.m_child;
        return m_nodes.begin()[parent].m_data[child];
    }
    virtual void checkIntegrity() const;
};

extern const int DAT_142dcb9d0[16];

static __forceinline void reportTreeError(int id, const char* message, int line) {
    char buffer[512];
    hkErrStream stream(buffer, sizeof(buffer));
    stream << message;
    if (hkError::messageError(id, buffer, "DataStructures\\SimdTree\\hkcdSimdTree.cpp", line))
        __debugbreak();
}

// src: PC_PDB_2019 0x141838df0
void hkcdDynamicSimdTree::checkIntegrity() const {
    hkcdSimdTree::checkIntegrity();
    for (int i = 0; i < m_leafLocations.getSize(); ++i) {
        const Location& loc = m_leafLocations[i];
        if (loc.m_node && loc.m_node != 0xfffffff) {
            unsigned value = getLeafData(&loc);
            unsigned encoded = (unsigned(i) << 1) | 1;
            if (value != encoded) reportTreeError(0x237bbadd, "Invalid leaf informations.", 1218);
        }
    }

    hkInplaceArray<int, 64> stack;
    stack.pushBackUnchecked(1);
    hkArray<hkUint8> visited;
    visited.setSize(m_nodes.getSize(), 0);
    do {
        const hkLong current = stack.back();
        stack.popBack();
        const Node& node = m_nodes.begin()[current];
        visited.begin()[current] = 1;
        for (int child = 0; child < 4; ++child) {
            unsigned data = node.m_data[child];
            if (!data) continue;
            if (data & 1) {
                unsigned index = data >> 1;
                const Location& loc = m_leafLocations[index];
                if (loc.m_node != unsigned(current) || loc.m_child != unsigned(child))
                    reportTreeError(0x236bb5de, "Invalid handle location.", 1240);
                if (index >= unsigned(m_leafLocations.getSize()))
                    reportTreeError(0x236bb5df, "Leaf data out-of-range.", 1244);
            } else {
                unsigned index = data >> 1;
                Location loc = m_nodesParents[index];
                if (loc.m_node != unsigned(current) || loc.m_child != unsigned(child))
                    reportTreeError(0x236bb5dd, "Invalid parent.", 1253);
                stack.pushBack(index);
            }
        }
    } while (stack.getSize());

    for (int i = 0; i < m_nodes.getSize(); ++i) {
        if (!visited[i]) continue;
        const Node& node = m_nodes[i];
        __m128i children = _mm_load_si128(reinterpret_cast<const __m128i*>(node.m_data));
        int mask = _mm_movemask_ps(_mm_castsi128_ps(_mm_cmpgt_epi32(children, _mm_setzero_si128())));
        const Location& parent = m_nodesParents[i];
        if (mask) {
            if (!parent.m_node && i != 1)
                reportTreeError(0xb35ef6ef, "Invalid parent from valid node.", 1271);
            if (parent.m_node && DAT_142dcb9d0[mask] < 2)
                reportTreeError(0xb35ef6ef, "Node contains only one valid child.", 1276);
        } else if (parent.m_node)
            reportTreeError(0xb35ef6ef, "Valid parent from invalid node.", 1281);
    }
}
}   // namespace f4m_141838df0
