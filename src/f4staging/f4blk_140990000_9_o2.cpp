// src/f4staging/f4blk_140990000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140999000
namespace f4m_140999000 {
extern "C" uint8_t DAT_145a5cfdc;

struct _140999000_Vec3 {
    float x;
    float y;
    float z;
};

struct _140999000_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    _140999000_Vec3 pos;
};

struct _140999000_InnerB {
    uint32_t u00;
    uint8_t pad04[32];
    _140999000_Vec3 pos;
};

struct _140999000_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _140999000_InnerA inner;
};

struct _140999000_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _140999000_InnerB inner;
};

struct _140999000_Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    _140999000_Vec3 pos;
};

extern "C" uint64_t FUN_1408c5a80(_140999000_Query* q, const _140999000_InnerB* bInner);
extern "C" uint64_t FUN_1408f4700(const _140999000_ShapeA* a, const _140999000_ShapeB* b);

inline bool IsPairFlagSet_140999000(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_140999000(const _140999000_ShapeA* a, const _140999000_ShapeB* b) {
    if (IsPairFlagSet_140999000(a->flags) && IsPairFlagSet_140999000(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _140999000_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _140999000_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = DAT_145a5cfdc;
        q.u04 = a->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = a->inner.f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.f24 = a->inner.f24;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return FUN_1408c5a80(&q, &b->inner);
    }
    return FUN_1408f4700(a, b);
}
}   // namespace f4m_140999000

// @f4 0x1409990f0
namespace f4m_1409990f0 {
extern "C" uint8_t DAT_145a5cfdc;

struct _1409990f0_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409990f0_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    _1409990f0_Vec3 pos;
};

struct _1409990f0_InnerB {
    uint32_t u00;
    uint8_t pad04[40];
    _1409990f0_Vec3 pos;
};

struct _1409990f0_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409990f0_InnerA inner;
};

struct _1409990f0_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409990f0_InnerB inner;
};

struct _1409990f0_Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    _1409990f0_Vec3 pos;
};

extern "C" uint64_t FUN_140999780(_1409990f0_Query* q, const _1409990f0_InnerB* bInner);
extern "C" uint64_t FUN_1408f4a70(const _1409990f0_ShapeA* a, const _1409990f0_ShapeB* b);

inline bool IsPairFlagSet_1409990f0(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_1409990f0(const _1409990f0_ShapeA* a, const _1409990f0_ShapeB* b) {
    if (IsPairFlagSet_1409990f0(a->flags) && IsPairFlagSet_1409990f0(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _1409990f0_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409990f0_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = DAT_145a5cfdc;
        q.u04 = a->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = a->inner.f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.f24 = a->inner.f24;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return FUN_140999780(&q, &b->inner);
    }
    return FUN_1408f4a70(a, b);
}
}   // namespace f4m_1409990f0

// @f4 0x1409991e0
namespace f4m_1409991e0 {
extern "C" uint8_t DAT_145a5cfdc;

struct _1409991e0_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409991e0_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    _1409991e0_Vec3 pos;
};

struct _1409991e0_InnerB {
    uint32_t u00;
    uint8_t pad04[124];
    _1409991e0_Vec3 pos;
};

struct _1409991e0_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409991e0_InnerA inner;
};

struct _1409991e0_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    uint8_t pad04[12];
    _1409991e0_InnerB inner;
};

struct _1409991e0_Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    _1409991e0_Vec3 pos;
};

extern "C" uint64_t FUN_140999870(_1409991e0_Query* q, const _1409991e0_InnerB* bInner);
extern "C" uint64_t FUN_1408f4de0(const _1409991e0_ShapeA* a, const _1409991e0_ShapeB* b);

inline bool IsPairFlagSet_1409991e0(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_1409991e0(const _1409991e0_ShapeA* a, const _1409991e0_ShapeB* b) {
    if (IsPairFlagSet_1409991e0(a->flags) && IsPairFlagSet_1409991e0(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _1409991e0_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409991e0_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = DAT_145a5cfdc;
        q.u04 = a->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = a->inner.f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.f24 = a->inner.f24;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return FUN_140999870(&q, &b->inner);
    }
    return FUN_1408f4de0(a, b);
}
}   // namespace f4m_1409991e0

// @f4 0x1409992d0
namespace f4m_1409992d0 {
extern "C" uint8_t DAT_145a5cfdc;

struct _1409992d0_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409992d0_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    _1409992d0_Vec3 pos;
};

struct _1409992d0_InnerB {
    uint32_t u00;
    uint8_t pad04[48];
    _1409992d0_Vec3 pos;
};

struct _1409992d0_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409992d0_InnerA inner;
};

struct _1409992d0_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409992d0_InnerB inner;
};

struct _1409992d0_Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    _1409992d0_Vec3 pos;
};

extern "C" uint64_t FUN_140999000(_1409992d0_Query* q, const _1409992d0_InnerB* bInner);
extern "C" uint64_t FUN_1408f5150(const _1409992d0_ShapeA* a, const _1409992d0_ShapeB* b);

inline bool IsPairFlagSet_1409992d0(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_1409992d0(const _1409992d0_ShapeA* a, const _1409992d0_ShapeB* b) {
    if (IsPairFlagSet_1409992d0(a->flags) && IsPairFlagSet_1409992d0(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _1409992d0_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409992d0_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = DAT_145a5cfdc;
        q.u04 = a->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = a->inner.f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.f24 = a->inner.f24;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return FUN_140999000(&q, &b->inner);
    }
    return FUN_1408f5150(a, b);
}
}   // namespace f4m_1409992d0

// @f4 0x1409993c0
namespace f4m_1409993c0 {
extern "C" uint8_t DAT_145a5cfdc;

struct _1409993c0_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409993c0_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    _1409993c0_Vec3 pos;
};

struct _1409993c0_InnerB {
    uint32_t u00;
    uint8_t pad04[52];
    _1409993c0_Vec3 pos;
};

struct _1409993c0_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409993c0_InnerA inner;
};

struct _1409993c0_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409993c0_InnerB inner;
};

struct _1409993c0_Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    _1409993c0_Vec3 pos;
};

extern "C" uint64_t FUN_140999960(_1409993c0_Query* q, const _1409993c0_InnerB* bInner);
extern "C" uint64_t FUN_1408f54c0(const _1409993c0_ShapeA* a, const _1409993c0_ShapeB* b);

inline bool IsPairFlagSet_1409993c0(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_1409993c0(const _1409993c0_ShapeA* a, const _1409993c0_ShapeB* b) {
    if (IsPairFlagSet_1409993c0(a->flags) && IsPairFlagSet_1409993c0(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _1409993c0_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409993c0_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = DAT_145a5cfdc;
        q.u04 = a->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = a->inner.f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.f24 = a->inner.f24;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return FUN_140999960(&q, &b->inner);
    }
    return FUN_1408f54c0(a, b);
}
}   // namespace f4m_1409993c0

// @f4 0x1409994b0
namespace f4m_1409994b0 {
extern "C" uint8_t DAT_145a5cfdc;

struct _1409994b0_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409994b0_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    _1409994b0_Vec3 pos;
};

struct _1409994b0_InnerB {
    uint32_t u00;
    uint8_t pad04[44];
    _1409994b0_Vec3 pos;
};

struct _1409994b0_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409994b0_InnerA inner;
};

struct _1409994b0_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409994b0_InnerB inner;
};

struct _1409994b0_Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    _1409994b0_Vec3 pos;
};

extern "C" uint64_t FUN_140999a50(_1409994b0_Query* q, const _1409994b0_InnerB* bInner);
extern "C" uint64_t FUN_1408f5830(const _1409994b0_ShapeA* a, const _1409994b0_ShapeB* b);

inline bool IsPairFlagSet_1409994b0(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_1409994b0(const _1409994b0_ShapeA* a, const _1409994b0_ShapeB* b) {
    if (IsPairFlagSet_1409994b0(a->flags) && IsPairFlagSet_1409994b0(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _1409994b0_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409994b0_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = DAT_145a5cfdc;
        q.u04 = a->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = a->inner.f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.f24 = a->inner.f24;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return FUN_140999a50(&q, &b->inner);
    }
    return FUN_1408f5830(a, b);
}
}   // namespace f4m_1409994b0

// @f4 0x1409995a0
namespace f4m_1409995a0 {
extern "C" uint8_t DAT_145a5cfdc;

struct _1409995a0_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409995a0_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    _1409995a0_Vec3 pos;
};

struct _1409995a0_InnerB {
    uint32_t u00;
    uint8_t pad04[28];
    _1409995a0_Vec3 pos;
};

struct _1409995a0_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409995a0_InnerA inner;
};

struct _1409995a0_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409995a0_InnerB inner;
};

struct _1409995a0_Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    _1409995a0_Vec3 pos;
};

extern "C" uint64_t FUN_140999b40(_1409995a0_Query* q, const _1409995a0_InnerB* bInner);
extern "C" uint64_t FUN_1408f5ba0(const _1409995a0_ShapeA* a, const _1409995a0_ShapeB* b);

inline bool IsPairFlagSet_1409995a0(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_1409995a0(const _1409995a0_ShapeA* a, const _1409995a0_ShapeB* b) {
    if (IsPairFlagSet_1409995a0(a->flags) && IsPairFlagSet_1409995a0(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _1409995a0_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409995a0_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = DAT_145a5cfdc;
        q.u04 = a->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = a->inner.f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.f24 = a->inner.f24;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return FUN_140999b40(&q, &b->inner);
    }
    return FUN_1408f5ba0(a, b);
}
}   // namespace f4m_1409995a0

// @f4 0x140999690
namespace f4m_140999690 {
extern "C" uint8_t DAT_145a5cfdc;

struct _140999690_Vec3 {
    float x;
    float y;
    float z;
};

struct _140999690_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    _140999690_Vec3 pos;
};

struct _140999690_InnerB {
    uint32_t u00;
    uint8_t pad04[32];
    _140999690_Vec3 pos;
};

struct _140999690_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _140999690_InnerA inner;
};

struct _140999690_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _140999690_InnerB inner;
};

struct _140999690_Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    _140999690_Vec3 pos;
};

extern "C" uint64_t FUN_140999c30(_140999690_Query* q, const _140999690_InnerB* bInner);
extern "C" uint64_t FUN_1408f5f10(const _140999690_ShapeA* a, const _140999690_ShapeB* b);

inline bool IsPairFlagSet_140999690(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_140999690(const _140999690_ShapeA* a, const _140999690_ShapeB* b) {
    if (IsPairFlagSet_140999690(a->flags) && IsPairFlagSet_140999690(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _140999690_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _140999690_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = DAT_145a5cfdc;
        q.u04 = a->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = a->inner.f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.f24 = a->inner.f24;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return FUN_140999c30(&q, &b->inner);
    }
    return FUN_1408f5f10(a, b);
}
}   // namespace f4m_140999690

// @f4 0x140999780
namespace f4m_140999780 {
extern "C" uint8_t DAT_145a5cfdc;

struct _140999780_Vec3 {
    float x;
    float y;
    float z;
};

struct _140999780_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    _140999780_Vec3 pos;
};

struct _140999780_InnerB {
    uint32_t u00;
    uint8_t pad04[24];
    _140999780_Vec3 pos;
};

struct _140999780_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _140999780_InnerA inner;
};

struct _140999780_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _140999780_InnerB inner;
};

struct _140999780_Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    _140999780_Vec3 pos;
};

extern "C" uint64_t FUN_1408f73b0(_140999780_Query* q, const _140999780_InnerB* bInner);
extern "C" uint64_t FUN_1408f6280(const _140999780_ShapeA* a, const _140999780_ShapeB* b);

inline bool IsPairFlagSet_140999780(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_140999780(const _140999780_ShapeA* a, const _140999780_ShapeB* b) {
    if (IsPairFlagSet_140999780(a->flags) && IsPairFlagSet_140999780(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _140999780_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _140999780_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = DAT_145a5cfdc;
        q.u04 = a->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = a->inner.f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.f24 = a->inner.f24;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return FUN_1408f73b0(&q, &b->inner);
    }
    return FUN_1408f6280(a, b);
}
}   // namespace f4m_140999780

// @f4 0x140999870
namespace f4m_140999870 {
extern "C" uint8_t DAT_145a5cfdc;

struct _140999870_Vec3 {
    float x;
    float y;
    float z;
};

struct _140999870_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    _140999870_Vec3 pos;
};

struct _140999870_InnerB {
    uint32_t u00;
    uint8_t pad04[92];
    _140999870_Vec3 pos;
};

struct _140999870_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _140999870_InnerA inner;
};

struct _140999870_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    uint8_t pad04[12];
    _140999870_InnerB inner;
};

struct _140999870_Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    _140999870_Vec3 pos;
};

extern "C" uint64_t FUN_1408f7720(_140999870_Query* q, const _140999870_InnerB* bInner);
extern "C" uint64_t FUN_1408f65f0(const _140999870_ShapeA* a, const _140999870_ShapeB* b);

inline bool IsPairFlagSet_140999870(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_140999870(const _140999870_ShapeA* a, const _140999870_ShapeB* b) {
    if (IsPairFlagSet_140999870(a->flags) && IsPairFlagSet_140999870(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _140999870_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _140999870_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = DAT_145a5cfdc;
        q.u04 = a->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = a->inner.f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.f24 = a->inner.f24;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return FUN_1408f7720(&q, &b->inner);
    }
    return FUN_1408f65f0(a, b);
}
}   // namespace f4m_140999870

// @f4 0x140999960
namespace f4m_140999960 {
extern "C" uint8_t DAT_145a5cfdc;

struct _140999960_Vec3 {
    float x;
    float y;
    float z;
};

struct _140999960_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    _140999960_Vec3 pos;
};

struct _140999960_InnerB {
    uint32_t u00;
    uint8_t pad04[36];
    _140999960_Vec3 pos;
};

struct _140999960_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _140999960_InnerA inner;
};

struct _140999960_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _140999960_InnerB inner;
};

struct _140999960_Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    _140999960_Vec3 pos;
};

extern "C" uint64_t FUN_1408f7a90(_140999960_Query* q, const _140999960_InnerB* bInner);
extern "C" uint64_t FUN_1408f6960(const _140999960_ShapeA* a, const _140999960_ShapeB* b);

inline bool IsPairFlagSet_140999960(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_140999960(const _140999960_ShapeA* a, const _140999960_ShapeB* b) {
    if (IsPairFlagSet_140999960(a->flags) && IsPairFlagSet_140999960(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _140999960_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _140999960_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = DAT_145a5cfdc;
        q.u04 = a->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = a->inner.f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.f24 = a->inner.f24;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return FUN_1408f7a90(&q, &b->inner);
    }
    return FUN_1408f6960(a, b);
}
}   // namespace f4m_140999960

// @f4 0x140999a50
namespace f4m_140999a50 {
extern "C" uint8_t DAT_145a5cfdc;

struct _140999a50_Vec3 {
    float x;
    float y;
    float z;
};

struct _140999a50_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    _140999a50_Vec3 pos;
};

struct _140999a50_InnerB {
    uint32_t u00;
    uint8_t pad04[28];
    _140999a50_Vec3 pos;
};

struct _140999a50_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _140999a50_InnerA inner;
};

struct _140999a50_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _140999a50_InnerB inner;
};

struct _140999a50_Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    _140999a50_Vec3 pos;
};

extern "C" uint64_t FUN_1408f7e00(_140999a50_Query* q, const _140999a50_InnerB* bInner);
extern "C" uint64_t FUN_1408f6cd0(const _140999a50_ShapeA* a, const _140999a50_ShapeB* b);

inline bool IsPairFlagSet_140999a50(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_140999a50(const _140999a50_ShapeA* a, const _140999a50_ShapeB* b) {
    if (IsPairFlagSet_140999a50(a->flags) && IsPairFlagSet_140999a50(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _140999a50_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _140999a50_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = DAT_145a5cfdc;
        q.u04 = a->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = a->inner.f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.f24 = a->inner.f24;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return FUN_1408f7e00(&q, &b->inner);
    }
    return FUN_1408f6cd0(a, b);
}
}   // namespace f4m_140999a50

// @f4 0x140999b40
namespace f4m_140999b40 {
extern "C" uint8_t DAT_145a5cfdc;

struct _140999b40_Vec3 {
    float x;
    float y;
    float z;
};

struct _140999b40_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    _140999b40_Vec3 pos;
};

struct _140999b40_InnerB {
    uint32_t u00;
    uint8_t pad04[12];
    _140999b40_Vec3 pos;
};

struct _140999b40_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _140999b40_InnerA inner;
};

struct _140999b40_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _140999b40_InnerB inner;
};

struct _140999b40_Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    _140999b40_Vec3 pos;
};

extern "C" uint64_t FUN_1408f8170(_140999b40_Query* q, const _140999b40_InnerB* bInner);
extern "C" uint64_t FUN_1408f7040(const _140999b40_ShapeA* a, const _140999b40_ShapeB* b);

inline bool IsPairFlagSet_140999b40(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_140999b40(const _140999b40_ShapeA* a, const _140999b40_ShapeB* b) {
    if (IsPairFlagSet_140999b40(a->flags) && IsPairFlagSet_140999b40(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _140999b40_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _140999b40_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = DAT_145a5cfdc;
        q.u04 = a->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = a->inner.f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.f24 = a->inner.f24;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return FUN_1408f8170(&q, &b->inner);
    }
    return FUN_1408f7040(a, b);
}
}   // namespace f4m_140999b40

// @f4 0x140999c30
namespace f4m_140999c30 {
extern "C" uint8_t DAT_145a5cfdc;

struct _140999c30_Vec3 {
    float x;
    float y;
    float z;
};

struct _140999c30_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    _140999c30_Vec3 pos;
};

struct _140999c30_InnerB {
    uint32_t u00;
    uint8_t pad04[16];
    _140999c30_Vec3 pos;
};

struct _140999c30_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _140999c30_InnerA inner;
};

struct _140999c30_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _140999c30_InnerB inner;
};

struct _140999c30_Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    _140999c30_Vec3 pos;
};

extern "C" uint64_t FUN_14098af90(_140999c30_Query* q, const _140999c30_InnerB* bInner);
extern "C" uint64_t FUN_14098e4f0(const _140999c30_ShapeA* a, const _140999c30_ShapeB* b);

inline bool IsPairFlagSet_140999c30(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_140999c30(const _140999c30_ShapeA* a, const _140999c30_ShapeB* b) {
    if (IsPairFlagSet_140999c30(a->flags) && IsPairFlagSet_140999c30(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _140999c30_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _140999c30_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = DAT_145a5cfdc;
        q.u04 = a->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = a->inner.f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.f24 = a->inner.f24;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return FUN_14098af90(&q, &b->inner);
    }
    return FUN_14098e4f0(a, b);
}
}   // namespace f4m_140999c30

// @f4 0x140999d20
namespace f4m_140999d20 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_1408f73b0();

void FUN_140999d20(void)
{
    FUN_1408f73b0();
    return;
}
}   // namespace f4m_140999d20

// @f4 0x140999d30
namespace f4m_140999d30 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_1408f7720();

void FUN_140999d30(void)
{
    FUN_1408f7720();
    return;
}
}   // namespace f4m_140999d30

// @f4 0x140999d40
namespace f4m_140999d40 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_1408c5a80();

void FUN_140999d40(void)
{
    FUN_1408c5a80();
    return;
}
}   // namespace f4m_140999d40

// @f4 0x140999d50
namespace f4m_140999d50 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_1408f7a90();

void FUN_140999d50(void)
{
    FUN_1408f7a90();
    return;
}
}   // namespace f4m_140999d50

// @f4 0x140999d60
namespace f4m_140999d60 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_1408f7e00();

void FUN_140999d60(void)
{
    FUN_1408f7e00();
    return;
}
}   // namespace f4m_140999d60

// @f4 0x140999d70
namespace f4m_140999d70 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_1408f8170();

void FUN_140999d70(void)
{
    FUN_1408f8170();
    return;
}
}   // namespace f4m_140999d70

// @f4 0x140999d80
namespace f4m_140999d80 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_14098af90();

void FUN_140999d80(void)
{
    FUN_14098af90();
    return;
}
}   // namespace f4m_140999d80

// @f4 0x140999d90
namespace f4m_140999d90 {
extern "C" uint8_t DAT_145a5cfc4;

struct _140999d90_Vec3 {
    float x;
    float y;
    float z;
};

struct _140999d90_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    _140999d90_Vec3 pos;
};

struct _140999d90_InnerB {
    uint32_t u00;
    uint8_t pad04[36];
    _140999d90_Vec3 pos;
};

struct _140999d90_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _140999d90_InnerA inner;
};

struct _140999d90_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _140999d90_InnerB inner;
};

struct _140999d90_Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    _140999d90_Vec3 pos;
};

extern "C" uint64_t FUN_1408fbdb0(_140999d90_Query* q, const _140999d90_InnerB* bInner);
extern "C" uint64_t FUN_1408f86b0(const _140999d90_ShapeA* a, const _140999d90_ShapeB* b);

inline bool IsPairFlagSet_140999d90(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_140999d90(const _140999d90_ShapeA* a, const _140999d90_ShapeB* b) {
    if (IsPairFlagSet_140999d90(a->flags) && IsPairFlagSet_140999d90(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _140999d90_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _140999d90_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = DAT_145a5cfc4;
        q.u04 = a->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = a->inner.f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.f24 = a->inner.f24;
        q.f28 = a->inner.f28;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return FUN_1408fbdb0(&q, &b->inner);
    }
    return FUN_1408f86b0(a, b);
}
}   // namespace f4m_140999d90

// @f4 0x140999e80
namespace f4m_140999e80 {
extern "C" uint8_t DAT_145a5cfc4;

struct _140999e80_Vec3 {
    float x;
    float y;
    float z;
};

struct _140999e80_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    _140999e80_Vec3 pos;
};

struct _140999e80_InnerB {
    uint32_t u00;
    uint8_t pad04[40];
    _140999e80_Vec3 pos;
};

struct _140999e80_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _140999e80_InnerA inner;
};

struct _140999e80_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _140999e80_InnerB inner;
};

struct _140999e80_Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    _140999e80_Vec3 pos;
};

extern "C" uint64_t FUN_14099a520(_140999e80_Query* q, const _140999e80_InnerB* bInner);
extern "C" uint64_t FUN_1408f8a20(const _140999e80_ShapeA* a, const _140999e80_ShapeB* b);

inline bool IsPairFlagSet_140999e80(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_140999e80(const _140999e80_ShapeA* a, const _140999e80_ShapeB* b) {
    if (IsPairFlagSet_140999e80(a->flags) && IsPairFlagSet_140999e80(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _140999e80_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _140999e80_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = DAT_145a5cfc4;
        q.u04 = a->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = a->inner.f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.f24 = a->inner.f24;
        q.f28 = a->inner.f28;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return FUN_14099a520(&q, &b->inner);
    }
    return FUN_1408f8a20(a, b);
}
}   // namespace f4m_140999e80

// @f4 0x140999f70
namespace f4m_140999f70 {
extern "C" uint8_t DAT_145a5cfc4;

struct _140999f70_Vec3 {
    float x;
    float y;
    float z;
};

struct _140999f70_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    _140999f70_Vec3 pos;
};

struct _140999f70_InnerB {
    uint32_t u00;
    uint8_t pad04[124];
    _140999f70_Vec3 pos;
};

struct _140999f70_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _140999f70_InnerA inner;
};

struct _140999f70_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    uint8_t pad04[12];
    _140999f70_InnerB inner;
};

struct _140999f70_Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    _140999f70_Vec3 pos;
};

extern "C" uint64_t FUN_14099a610(_140999f70_Query* q, const _140999f70_InnerB* bInner);
extern "C" uint64_t FUN_1408f8d90(const _140999f70_ShapeA* a, const _140999f70_ShapeB* b);

inline bool IsPairFlagSet_140999f70(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_140999f70(const _140999f70_ShapeA* a, const _140999f70_ShapeB* b) {
    if (IsPairFlagSet_140999f70(a->flags) && IsPairFlagSet_140999f70(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _140999f70_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _140999f70_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = DAT_145a5cfc4;
        q.u04 = a->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = a->inner.f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.f24 = a->inner.f24;
        q.f28 = a->inner.f28;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return FUN_14099a610(&q, &b->inner);
    }
    return FUN_1408f8d90(a, b);
}
}   // namespace f4m_140999f70
