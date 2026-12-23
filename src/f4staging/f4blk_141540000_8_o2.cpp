// src/f4staging/f4blk_141540000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>

// @f4 0x141548c80
namespace f4m_141548c80 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

// src: PC_PDB_2019 0x141548d80

struct FilterBits_141548c80 {
    char pad0[0x20];
    const unsigned int* m_bits;
};

struct QueryObject_141548c80 {
    char pad0[8];
    FilterBits_141548c80* m_filter;
};

struct Aabb_141548c80 {
    __m128 m_min;
    __m128 m_max;
};

struct Wrapper_141548c80 {
    QueryObject_141548c80* m_query;
    char pad0[8];
    Aabb_141548c80 m_aabb;
};

struct NodeContext_141548c80 {
    Aabb_141548c80 m_aabb;
    unsigned int m_key;
    char pad0[0xc];
    const void* m_node;
    char pad1[8];
};

static __forceinline bool overlaps(const Aabb_141548c80& a, const Aabb_141548c80& b)
{
    __m128 x = _mm_cmple_ps(a.m_min, b.m_max);
    __m128 y = _mm_cmple_ps(b.m_min, a.m_max);
    return (_mm_movemask_ps(_mm_and_ps(x, y)) & 7) == 7;
}

static __forceinline unsigned int processNode(const Wrapper_141548c80& q, const NodeContext_141548c80& node)
{
    QueryObject_141548c80* query = q.m_query;
    if (query->m_filter)
    {
        int key = node.m_key;
        int word = key / 32;
        int bit = key % 32;
        if (((query->m_filter->m_bits[word] >> bit) & 1) == 0)
            return 0;
    }
    return overlaps(node.m_aabb, q.m_aabb) ? 1u : 0u;
}

// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::IfProcessChildren<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::AabbOverlapsNoEarlyExitWrapper<hkn in the 2019 PC symbols; placeholder name kept (template: hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::IfProcessChildren<hkcdTreeQueries<hkcdTreeQueriesStacks:)
extern "C" int FUN_141548c80(Wrapper_141548c80& q, const NodeContext_141548c80* children)
{
    unsigned int first = processNode(q, children[0]);
    bool second = processNode(q, children[1]) != 0;
    return (second ? 2 : 0) | (first ? 1 : 0);
}
}   // namespace f4m_141548c80

// @f4 0x141548d80
namespace f4m_141548d80 {
// src: PC_PDB_2019 0x141548d80

struct FilterBits {
    char pad0[0x20];
    const unsigned int* m_bits;
};

struct QueryObject {
    char pad0[8];
    FilterBits* m_filter;
};

struct Aabb {
    __m128 m_min;
    __m128 m_max;
};

struct Wrapper {
    QueryObject* m_query;
    char pad0[8];
    Aabb m_aabb;
};

struct NodeContext {
    Aabb m_aabb;
    unsigned int m_key;
    char pad0[0xc];
    const void* m_node;
    char pad1[8];
};

static __forceinline bool overlaps(const Aabb& a, const Aabb& b)
{
    __m128 x = _mm_cmple_ps(a.m_min, b.m_max);
    __m128 y = _mm_cmple_ps(b.m_min, a.m_max);
    return (_mm_movemask_ps(_mm_and_ps(x, y)) & 7) == 7;
}

static __forceinline unsigned int processNode(const Wrapper& q, const NodeContext& node)
{
    QueryObject* query = q.m_query;
    if (query->m_filter)
    {
        int key = node.m_key;
        int word = key / 32;
        int bit = key % 32;
        if (((query->m_filter->m_bits[word] >> bit) & 1) == 0)
            return 0;
    }
    return overlaps(node.m_aabb, q.m_aabb) ? 1u : 0u;
}

extern "C" int FUN_141548d80(Wrapper& q, const NodeContext* children)
{
    unsigned int first = processNode(q, children[0]);
    bool second = processNode(q, children[1]) != 0;
    return (second ? 2 : 0) | (first ? 1 : 0);
}
}   // namespace f4m_141548d80
