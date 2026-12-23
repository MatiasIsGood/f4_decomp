// src/f4staging/f4blk_141590000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141592a70
namespace f4m_141592a70 {
struct NodeCtx_141592a70 {
    hkAabb child0;
    hkVector4f pad20;
    hkVector4f pad30;
    hkAabb child1;
};

struct Query_141592a70 {
    uint64_t u00;
    uint64_t u08;
    hkAabb queryAabb;
    hkAabb smallestNonHitAabb;

    int Call(const NodeCtx_141592a70& ctx);
};

// src: PC_PDB_2019 0x141592a70
int Query_141592a70::Call(const NodeCtx_141592a70& ctx) {
    hkBool32 h0 = queryAabb.overlapsUpdateSmallestNonExtraHitAabb(ctx.child0, smallestNonHitAabb);
    hkBool32 h1 = queryAabb.overlapsUpdateSmallestNonExtraHitAabb(ctx.child1, smallestNonHitAabb);
    return (h0 ? 1 : 0) | (h1 ? 2 : 0);
}
}   // namespace f4m_141592a70

// @f4 0x141592b60
namespace f4m_141592b60 {
struct NodeCtx_141592b60 {
    hkAabb child0;
    hkVector4f pad20;
    hkVector4f pad30;
    hkAabb child1;
};

struct Query_141592b60 {
    uint64_t u00;
    uint64_t u08;
    hkAabb queryAabb;
    hkAabb smallestNonHitAabb;

    int Call(const NodeCtx_141592b60& ctx);
};

// src: PC_PDB_2019 0x141592b60
int Query_141592b60::Call(const NodeCtx_141592b60& ctx) {
    hkBool32 h0 = queryAabb.overlapsUpdateSmallestNonExtraHitAabb(ctx.child0, smallestNonHitAabb);
    hkBool32 h1 = queryAabb.overlapsUpdateSmallestNonExtraHitAabb(ctx.child1, smallestNonHitAabb);
    return (h0 ? 1 : 0) | (h1 ? 2 : 0);
}
}   // namespace f4m_141592b60
