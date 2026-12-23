// src/f4staging/f4blk_140990000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"

// @f4 0x14099a070
namespace f4m_14099a070 {
extern "C" uint8_t DAT_145a5cfc4;

struct _14099a070_Vec3 {
    float x;
    float y;
    float z;
};

struct _14099a070_InnerA {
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
    _14099a070_Vec3 pos;
};

struct _14099a070_InnerB {
    uint32_t u00;
    uint8_t pad04[48];
    _14099a070_Vec3 pos;
};

struct _14099a070_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _14099a070_InnerA inner;
};

struct _14099a070_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _14099a070_InnerB inner;
};

struct _14099a070_Query {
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
    _14099a070_Vec3 pos;
};

extern "C" uint64_t FUN_14099a700(_14099a070_Query* q, const _14099a070_InnerB* bInner);
extern "C" uint64_t FUN_1408f9100(const _14099a070_ShapeA* a, const _14099a070_ShapeB* b);

inline bool IsPairFlagSet_14099a070(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_14099a070(const _14099a070_ShapeA* a, const _14099a070_ShapeB* b) {
    if (IsPairFlagSet_14099a070(a->flags) && IsPairFlagSet_14099a070(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _14099a070_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _14099a070_Query q;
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
        return FUN_14099a700(&q, &b->inner);
    }
    return FUN_1408f9100(a, b);
}
}   // namespace f4m_14099a070

// @f4 0x14099a160
namespace f4m_14099a160 {
extern "C" uint8_t DAT_145a5cfc4;

struct _14099a160_Vec3 {
    float x;
    float y;
    float z;
};

struct _14099a160_InnerA {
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
    _14099a160_Vec3 pos;
};

struct _14099a160_InnerB {
    uint32_t u00;
    uint8_t pad04[52];
    _14099a160_Vec3 pos;
};

struct _14099a160_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _14099a160_InnerA inner;
};

struct _14099a160_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _14099a160_InnerB inner;
};

struct _14099a160_Query {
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
    _14099a160_Vec3 pos;
};

extern "C" uint64_t FUN_140999d90(_14099a160_Query* q, const _14099a160_InnerB* bInner);
extern "C" uint64_t FUN_1408f9470(const _14099a160_ShapeA* a, const _14099a160_ShapeB* b);

inline bool IsPairFlagSet_14099a160(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_14099a160(const _14099a160_ShapeA* a, const _14099a160_ShapeB* b) {
    if (IsPairFlagSet_14099a160(a->flags) && IsPairFlagSet_14099a160(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _14099a160_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _14099a160_Query q;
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
        return FUN_140999d90(&q, &b->inner);
    }
    return FUN_1408f9470(a, b);
}
}   // namespace f4m_14099a160

// @f4 0x14099a250
namespace f4m_14099a250 {
extern "C" uint8_t DAT_145a5cfc4;

struct _14099a250_Vec3 {
    float x;
    float y;
    float z;
};

struct _14099a250_InnerA {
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
    _14099a250_Vec3 pos;
};

struct _14099a250_InnerB {
    uint32_t u00;
    uint8_t pad04[44];
    _14099a250_Vec3 pos;
};

struct _14099a250_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _14099a250_InnerA inner;
};

struct _14099a250_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _14099a250_InnerB inner;
};

struct _14099a250_Query {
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
    _14099a250_Vec3 pos;
};

extern "C" uint64_t FUN_14099a7f0(_14099a250_Query* q, const _14099a250_InnerB* bInner);
extern "C" uint64_t FUN_1408f97e0(const _14099a250_ShapeA* a, const _14099a250_ShapeB* b);

inline bool IsPairFlagSet_14099a250(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_14099a250(const _14099a250_ShapeA* a, const _14099a250_ShapeB* b) {
    if (IsPairFlagSet_14099a250(a->flags) && IsPairFlagSet_14099a250(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _14099a250_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _14099a250_Query q;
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
        return FUN_14099a7f0(&q, &b->inner);
    }
    return FUN_1408f97e0(a, b);
}
}   // namespace f4m_14099a250

// @f4 0x14099a340
namespace f4m_14099a340 {
extern "C" uint8_t DAT_145a5cfc4;

struct _14099a340_Vec3 {
    float x;
    float y;
    float z;
};

struct _14099a340_InnerA {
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
    _14099a340_Vec3 pos;
};

struct _14099a340_InnerB {
    uint32_t u00;
    uint8_t pad04[28];
    _14099a340_Vec3 pos;
};

struct _14099a340_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _14099a340_InnerA inner;
};

struct _14099a340_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _14099a340_InnerB inner;
};

struct _14099a340_Query {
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
    _14099a340_Vec3 pos;
};

extern "C" uint64_t FUN_14099a8e0(_14099a340_Query* q, const _14099a340_InnerB* bInner);
extern "C" uint64_t FUN_1408f9b50(const _14099a340_ShapeA* a, const _14099a340_ShapeB* b);

inline bool IsPairFlagSet_14099a340(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_14099a340(const _14099a340_ShapeA* a, const _14099a340_ShapeB* b) {
    if (IsPairFlagSet_14099a340(a->flags) && IsPairFlagSet_14099a340(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _14099a340_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _14099a340_Query q;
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
        return FUN_14099a8e0(&q, &b->inner);
    }
    return FUN_1408f9b50(a, b);
}
}   // namespace f4m_14099a340

// @f4 0x14099a430
namespace f4m_14099a430 {
extern "C" uint8_t DAT_145a5cfc4;

struct _14099a430_Vec3 {
    float x;
    float y;
    float z;
};

struct _14099a430_InnerA {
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
    _14099a430_Vec3 pos;
};

struct _14099a430_InnerB {
    uint32_t u00;
    uint8_t pad04[32];
    _14099a430_Vec3 pos;
};

struct _14099a430_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _14099a430_InnerA inner;
};

struct _14099a430_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _14099a430_InnerB inner;
};

struct _14099a430_Query {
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
    _14099a430_Vec3 pos;
};

extern "C" uint64_t FUN_14099a9d0(_14099a430_Query* q, const _14099a430_InnerB* bInner);
extern "C" uint64_t FUN_1408f9ec0(const _14099a430_ShapeA* a, const _14099a430_ShapeB* b);

inline bool IsPairFlagSet_14099a430(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_14099a430(const _14099a430_ShapeA* a, const _14099a430_ShapeB* b) {
    if (IsPairFlagSet_14099a430(a->flags) && IsPairFlagSet_14099a430(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _14099a430_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _14099a430_Query q;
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
        return FUN_14099a9d0(&q, &b->inner);
    }
    return FUN_1408f9ec0(a, b);
}
}   // namespace f4m_14099a430

// @f4 0x14099a520
namespace f4m_14099a520 {
extern "C" uint8_t DAT_145a5cfc4;

struct _14099a520_Vec3 {
    float x;
    float y;
    float z;
};

struct _14099a520_InnerA {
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
    _14099a520_Vec3 pos;
};

struct _14099a520_InnerB {
    uint32_t u00;
    uint8_t pad04[24];
    _14099a520_Vec3 pos;
};

struct _14099a520_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _14099a520_InnerA inner;
};

struct _14099a520_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _14099a520_InnerB inner;
};

struct _14099a520_Query {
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
    _14099a520_Vec3 pos;
};

extern "C" uint64_t FUN_1408fb360(_14099a520_Query* q, const _14099a520_InnerB* bInner);
extern "C" uint64_t FUN_1408fa230(const _14099a520_ShapeA* a, const _14099a520_ShapeB* b);

inline bool IsPairFlagSet_14099a520(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_14099a520(const _14099a520_ShapeA* a, const _14099a520_ShapeB* b) {
    if (IsPairFlagSet_14099a520(a->flags) && IsPairFlagSet_14099a520(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _14099a520_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _14099a520_Query q;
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
        return FUN_1408fb360(&q, &b->inner);
    }
    return FUN_1408fa230(a, b);
}
}   // namespace f4m_14099a520

// @f4 0x14099a610
namespace f4m_14099a610 {
extern "C" uint8_t DAT_145a5cfc4;

struct _14099a610_Vec3 {
    float x;
    float y;
    float z;
};

struct _14099a610_InnerA {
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
    _14099a610_Vec3 pos;
};

struct _14099a610_InnerB {
    uint32_t u00;
    uint8_t pad04[92];
    _14099a610_Vec3 pos;
};

struct _14099a610_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _14099a610_InnerA inner;
};

struct _14099a610_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    uint8_t pad04[12];
    _14099a610_InnerB inner;
};

struct _14099a610_Query {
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
    _14099a610_Vec3 pos;
};

extern "C" uint64_t FUN_1408fb6d0(_14099a610_Query* q, const _14099a610_InnerB* bInner);
extern "C" uint64_t FUN_1408fa5a0(const _14099a610_ShapeA* a, const _14099a610_ShapeB* b);

inline bool IsPairFlagSet_14099a610(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_14099a610(const _14099a610_ShapeA* a, const _14099a610_ShapeB* b) {
    if (IsPairFlagSet_14099a610(a->flags) && IsPairFlagSet_14099a610(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _14099a610_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _14099a610_Query q;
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
        return FUN_1408fb6d0(&q, &b->inner);
    }
    return FUN_1408fa5a0(a, b);
}
}   // namespace f4m_14099a610

// @f4 0x14099a700
namespace f4m_14099a700 {
extern "C" uint8_t DAT_145a5cfc4;

struct _14099a700_Vec3 {
    float x;
    float y;
    float z;
};

struct _14099a700_InnerA {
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
    _14099a700_Vec3 pos;
};

struct _14099a700_InnerB {
    uint32_t u00;
    uint8_t pad04[32];
    _14099a700_Vec3 pos;
};

struct _14099a700_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _14099a700_InnerA inner;
};

struct _14099a700_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _14099a700_InnerB inner;
};

struct _14099a700_Query {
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
    _14099a700_Vec3 pos;
};

extern "C" uint64_t FUN_1408fba40(_14099a700_Query* q, const _14099a700_InnerB* bInner);
extern "C" uint64_t FUN_1408fa910(const _14099a700_ShapeA* a, const _14099a700_ShapeB* b);

inline bool IsPairFlagSet_14099a700(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_14099a700(const _14099a700_ShapeA* a, const _14099a700_ShapeB* b) {
    if (IsPairFlagSet_14099a700(a->flags) && IsPairFlagSet_14099a700(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _14099a700_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _14099a700_Query q;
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
        return FUN_1408fba40(&q, &b->inner);
    }
    return FUN_1408fa910(a, b);
}
}   // namespace f4m_14099a700

// @f4 0x14099a7f0
namespace f4m_14099a7f0 {
extern "C" uint8_t DAT_145a5cfc4;

struct _14099a7f0_Vec3 {
    float x;
    float y;
    float z;
};

struct _14099a7f0_InnerA {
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
    _14099a7f0_Vec3 pos;
};

struct _14099a7f0_InnerB {
    uint32_t u00;
    uint8_t pad04[28];
    _14099a7f0_Vec3 pos;
};

struct _14099a7f0_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _14099a7f0_InnerA inner;
};

struct _14099a7f0_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _14099a7f0_InnerB inner;
};

struct _14099a7f0_Query {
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
    _14099a7f0_Vec3 pos;
};

extern "C" uint64_t FUN_1408fc120(_14099a7f0_Query* q, const _14099a7f0_InnerB* bInner);
extern "C" uint64_t FUN_1408fac80(const _14099a7f0_ShapeA* a, const _14099a7f0_ShapeB* b);

inline bool IsPairFlagSet_14099a7f0(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_14099a7f0(const _14099a7f0_ShapeA* a, const _14099a7f0_ShapeB* b) {
    if (IsPairFlagSet_14099a7f0(a->flags) && IsPairFlagSet_14099a7f0(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _14099a7f0_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _14099a7f0_Query q;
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
        return FUN_1408fc120(&q, &b->inner);
    }
    return FUN_1408fac80(a, b);
}
}   // namespace f4m_14099a7f0

// @f4 0x14099a8e0
namespace f4m_14099a8e0 {
extern "C" uint8_t DAT_145a5cfc4;

struct _14099a8e0_Vec3 {
    float x;
    float y;
    float z;
};

struct _14099a8e0_InnerA {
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
    _14099a8e0_Vec3 pos;
};

struct _14099a8e0_InnerB {
    uint32_t u00;
    uint8_t pad04[12];
    _14099a8e0_Vec3 pos;
};

struct _14099a8e0_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _14099a8e0_InnerA inner;
};

struct _14099a8e0_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _14099a8e0_InnerB inner;
};

struct _14099a8e0_Query {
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
    _14099a8e0_Vec3 pos;
};

extern "C" uint64_t FUN_1408fc490(_14099a8e0_Query* q, const _14099a8e0_InnerB* bInner);
extern "C" uint64_t FUN_1408faff0(const _14099a8e0_ShapeA* a, const _14099a8e0_ShapeB* b);

inline bool IsPairFlagSet_14099a8e0(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_14099a8e0(const _14099a8e0_ShapeA* a, const _14099a8e0_ShapeB* b) {
    if (IsPairFlagSet_14099a8e0(a->flags) && IsPairFlagSet_14099a8e0(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _14099a8e0_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _14099a8e0_Query q;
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
        return FUN_1408fc490(&q, &b->inner);
    }
    return FUN_1408faff0(a, b);
}
}   // namespace f4m_14099a8e0

// @f4 0x14099a9d0
namespace f4m_14099a9d0 {
// A collision primitive: a 4-byte header (the type byte comes from a per-class static) and the shape data.
struct PrimitiveHeader {
    uint16_t unk00;  // 00
    uint8_t type;    // 02
    char flags;      // 03 (bit 1: oriented)

    bool IsOriented() const { return (((uint32_t)flags >> 1) & 1) != 0; }
};

extern uint8_t DAT_145a5cfc4;  // type byte of this primitive class

struct OrientedBoxPrimitive {
    PrimitiveHeader header;  // 00
    uint32_t data;           // 04
    float rotation[9];       // 08
    NiPoint3 center;         // 2C
};

struct OtherPrimitiveShape {
    char unk00[0x14];
    NiPoint3 center;  // 14
};

struct OtherPrimitive {
    PrimitiveHeader header;     // 00
    OtherPrimitiveShape shape;  // 04
};

bool FUN_14098b1d0(const OrientedBoxPrimitive* box, const OtherPrimitiveShape* shape);
bool FUN_14098e6d0(const OrientedBoxPrimitive* box, const OtherPrimitive* other);

// src: reasoned; no name is known, so the placeholder stays.
// When both primitives are oriented, tests them with the box moved into the other one's frame (centre relative to it).
bool FUN_14099a9d0(const OrientedBoxPrimitive* box, const OtherPrimitive* other)
{
    if (box->header.IsOriented() && other->header.IsOriented()) {
        NiPoint3 offset;
        offset.x = box->center.x - other->shape.center.x;
        offset.y = box->center.y - other->shape.center.y;
        offset.z = box->center.z - other->shape.center.z;
        OrientedBoxPrimitive local;
        local.header.flags = 0;
        local.header.unk00 = 0;
        local.header.type = DAT_145a5cfc4;
        local.data = box->data;
        local.rotation[0] = box->rotation[0];
        local.rotation[1] = box->rotation[1];
        local.rotation[2] = box->rotation[2];
        local.rotation[3] = box->rotation[3];
        local.rotation[4] = box->rotation[4];
        local.rotation[5] = box->rotation[5];
        local.rotation[6] = box->rotation[6];
        local.rotation[7] = box->rotation[7];
        local.rotation[8] = box->rotation[8];
        local.center.x = offset.x;
        local.center.y = offset.y;
        local.center.z = offset.z;
        return FUN_14098b1d0(&local, &other->shape);
    }
    return FUN_14098e6d0(box, other);
}
}   // namespace f4m_14099a9d0

// @f4 0x14099aac0
namespace f4m_14099aac0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_1408fb360();

void FUN_14099aac0(void)
{
    FUN_1408fb360();
    return;
}
}   // namespace f4m_14099aac0

// @f4 0x14099aad0
namespace f4m_14099aad0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_1408fb6d0();

void FUN_14099aad0(void)
{
    FUN_1408fb6d0();
    return;
}
}   // namespace f4m_14099aad0

// @f4 0x14099aae0
namespace f4m_14099aae0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_1408fba40();

void FUN_14099aae0(void)
{
    FUN_1408fba40();
    return;
}
}   // namespace f4m_14099aae0

// @f4 0x14099aaf0
namespace f4m_14099aaf0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_1408fbdb0();

void FUN_14099aaf0(void)
{
    FUN_1408fbdb0();
    return;
}
}   // namespace f4m_14099aaf0

// @f4 0x14099ab00
namespace f4m_14099ab00 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_1408fc120();

void FUN_14099ab00(void)
{
    FUN_1408fc120();
    return;
}
}   // namespace f4m_14099ab00

// @f4 0x14099ab10
namespace f4m_14099ab10 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_1408fc490();

void FUN_14099ab10(void)
{
    FUN_1408fc490();
    return;
}
}   // namespace f4m_14099ab10

// @f4 0x14099ab20
namespace f4m_14099ab20 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_14098b1d0();

void FUN_14099ab20(void)
{
    FUN_14098b1d0();
    return;
}
}   // namespace f4m_14099ab20

// @f4 0x14099ab30
namespace f4m_14099ab30 {
extern "C" uint8_t DAT_145a5cfe8;

struct _14099ab30_Vec3 {
    float x;
    float y;
    float z;
};

struct _14099ab30_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    _14099ab30_Vec3 pos;
};

struct _14099ab30_InnerB {
    uint32_t u00;
    uint8_t pad04[28];
    _14099ab30_Vec3 pos;
};

struct _14099ab30_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _14099ab30_InnerA inner;
};

struct _14099ab30_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _14099ab30_InnerB inner;
};

struct _14099ab30_Query {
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
    _14099ab30_Vec3 pos;
};

extern "C" uint64_t FUN_140900370(_14099ab30_Query* q, const _14099ab30_InnerB* bInner);
extern "C" uint64_t FUN_1408fc900(const _14099ab30_ShapeA* a, const _14099ab30_ShapeB* b);

inline bool IsPairFlagSet_14099ab30(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_14099ab30(const _14099ab30_ShapeA* a, const _14099ab30_ShapeB* b) {
    if (IsPairFlagSet_14099ab30(a->flags) && IsPairFlagSet_14099ab30(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _14099ab30_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _14099ab30_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = DAT_145a5cfe8;
        q.u04 = a->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = a->inner.f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return FUN_140900370(&q, &b->inner);
    }
    return FUN_1408fc900(a, b);
}
}   // namespace f4m_14099ab30

// @f4 0x14099ac10
namespace f4m_14099ac10 {
extern "C" uint8_t DAT_145a5cfe8;

struct _14099ac10_Vec3 {
    float x;
    float y;
    float z;
};

struct _14099ac10_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    _14099ac10_Vec3 pos;
};

struct _14099ac10_InnerB {
    uint32_t u00;
    uint8_t pad04[40];
    _14099ac10_Vec3 pos;
};

struct _14099ac10_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _14099ac10_InnerA inner;
};

struct _14099ac10_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _14099ac10_InnerB inner;
};

struct _14099ac10_Query {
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
    _14099ac10_Vec3 pos;
};

extern "C" uint64_t FUN_14099b230(_14099ac10_Query* q, const _14099ac10_InnerB* bInner);
extern "C" uint64_t FUN_1408fcc70(const _14099ac10_ShapeA* a, const _14099ac10_ShapeB* b);

inline bool IsPairFlagSet_14099ac10(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_14099ac10(const _14099ac10_ShapeA* a, const _14099ac10_ShapeB* b) {
    if (IsPairFlagSet_14099ac10(a->flags) && IsPairFlagSet_14099ac10(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _14099ac10_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _14099ac10_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = DAT_145a5cfe8;
        q.u04 = a->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = a->inner.f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return FUN_14099b230(&q, &b->inner);
    }
    return FUN_1408fcc70(a, b);
}
}   // namespace f4m_14099ac10

// @f4 0x14099acf0
namespace f4m_14099acf0 {
extern "C" uint8_t DAT_145a5cfe8;

struct _14099acf0_Vec3 {
    float x;
    float y;
    float z;
};

struct _14099acf0_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    _14099acf0_Vec3 pos;
};

struct _14099acf0_InnerB {
    uint32_t u00;
    uint8_t pad04[124];
    _14099acf0_Vec3 pos;
};

struct _14099acf0_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _14099acf0_InnerA inner;
};

struct _14099acf0_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    uint8_t pad04[12];
    _14099acf0_InnerB inner;
};

struct _14099acf0_Query {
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
    _14099acf0_Vec3 pos;
};

extern "C" uint64_t FUN_14099b310(_14099acf0_Query* q, const _14099acf0_InnerB* bInner);
extern "C" uint64_t FUN_1408fcfe0(const _14099acf0_ShapeA* a, const _14099acf0_ShapeB* b);

inline bool IsPairFlagSet_14099acf0(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_14099acf0(const _14099acf0_ShapeA* a, const _14099acf0_ShapeB* b) {
    if (IsPairFlagSet_14099acf0(a->flags) && IsPairFlagSet_14099acf0(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _14099acf0_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _14099acf0_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = DAT_145a5cfe8;
        q.u04 = a->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = a->inner.f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return FUN_14099b310(&q, &b->inner);
    }
    return FUN_1408fcfe0(a, b);
}
}   // namespace f4m_14099acf0

// @f4 0x14099add0
namespace f4m_14099add0 {
extern "C" uint8_t DAT_145a5cfe8;

struct _14099add0_Vec3 {
    float x;
    float y;
    float z;
};

struct _14099add0_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    _14099add0_Vec3 pos;
};

struct _14099add0_InnerB {
    uint32_t u00;
    uint8_t pad04[48];
    _14099add0_Vec3 pos;
};

struct _14099add0_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _14099add0_InnerA inner;
};

struct _14099add0_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _14099add0_InnerB inner;
};

struct _14099add0_Query {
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
    _14099add0_Vec3 pos;
};

extern "C" uint64_t FUN_14099b3f0(_14099add0_Query* q, const _14099add0_InnerB* bInner);
extern "C" uint64_t FUN_1408fd350(const _14099add0_ShapeA* a, const _14099add0_ShapeB* b);

inline bool IsPairFlagSet_14099add0(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_14099add0(const _14099add0_ShapeA* a, const _14099add0_ShapeB* b) {
    if (IsPairFlagSet_14099add0(a->flags) && IsPairFlagSet_14099add0(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _14099add0_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _14099add0_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = DAT_145a5cfe8;
        q.u04 = a->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = a->inner.f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return FUN_14099b3f0(&q, &b->inner);
    }
    return FUN_1408fd350(a, b);
}
}   // namespace f4m_14099add0

// @f4 0x14099aeb0
namespace f4m_14099aeb0 {
extern "C" uint8_t DAT_145a5cfe8;

struct _14099aeb0_Vec3 {
    float x;
    float y;
    float z;
};

struct _14099aeb0_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    _14099aeb0_Vec3 pos;
};

struct _14099aeb0_InnerB {
    uint32_t u00;
    uint8_t pad04[52];
    _14099aeb0_Vec3 pos;
};

struct _14099aeb0_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _14099aeb0_InnerA inner;
};

struct _14099aeb0_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _14099aeb0_InnerB inner;
};

struct _14099aeb0_Query {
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
    _14099aeb0_Vec3 pos;
};

extern "C" uint64_t FUN_14099b4d0(_14099aeb0_Query* q, const _14099aeb0_InnerB* bInner);
extern "C" uint64_t FUN_1408fd6c0(const _14099aeb0_ShapeA* a, const _14099aeb0_ShapeB* b);

inline bool IsPairFlagSet_14099aeb0(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_14099aeb0(const _14099aeb0_ShapeA* a, const _14099aeb0_ShapeB* b) {
    if (IsPairFlagSet_14099aeb0(a->flags) && IsPairFlagSet_14099aeb0(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _14099aeb0_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _14099aeb0_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = DAT_145a5cfe8;
        q.u04 = a->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = a->inner.f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return FUN_14099b4d0(&q, &b->inner);
    }
    return FUN_1408fd6c0(a, b);
}
}   // namespace f4m_14099aeb0

// @f4 0x14099af90
namespace f4m_14099af90 {
extern "C" uint8_t DAT_145a5cfe8;

struct _14099af90_Vec3 {
    float x;
    float y;
    float z;
};

struct _14099af90_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    _14099af90_Vec3 pos;
};

struct _14099af90_InnerB {
    uint32_t u00;
    uint8_t pad04[44];
    _14099af90_Vec3 pos;
};

struct _14099af90_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _14099af90_InnerA inner;
};

struct _14099af90_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _14099af90_InnerB inner;
};

struct _14099af90_Query {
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
    _14099af90_Vec3 pos;
};

extern "C" uint64_t FUN_14099ab30(_14099af90_Query* q, const _14099af90_InnerB* bInner);
extern "C" uint64_t FUN_1408fda30(const _14099af90_ShapeA* a, const _14099af90_ShapeB* b);

inline bool IsPairFlagSet_14099af90(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_14099af90(const _14099af90_ShapeA* a, const _14099af90_ShapeB* b) {
    if (IsPairFlagSet_14099af90(a->flags) && IsPairFlagSet_14099af90(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _14099af90_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _14099af90_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = DAT_145a5cfe8;
        q.u04 = a->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = a->inner.f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return FUN_14099ab30(&q, &b->inner);
    }
    return FUN_1408fda30(a, b);
}
}   // namespace f4m_14099af90
