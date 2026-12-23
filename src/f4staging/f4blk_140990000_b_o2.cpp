// src/f4staging/f4blk_140990000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <type_traits>

// @f4 0x14099b070
namespace f4m_14099b070 {
extern "C" uint8_t DAT_145a5cfe8;

struct _14099b070_Vec3 {
    float x;
    float y;
    float z;
};

struct _14099b070_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    _14099b070_Vec3 pos;
};

struct _14099b070_InnerB {
    uint32_t u00;
    uint8_t pad04[28];
    _14099b070_Vec3 pos;
};

struct _14099b070_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _14099b070_InnerA inner;
};

struct _14099b070_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _14099b070_InnerB inner;
};

struct _14099b070_Query {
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
    _14099b070_Vec3 pos;
};

extern "C" uint64_t FUN_14099b5b0(_14099b070_Query* q, const _14099b070_InnerB* bInner);
extern "C" uint64_t FUN_1408fdda0(const _14099b070_ShapeA* a, const _14099b070_ShapeB* b);

inline bool IsPairFlagSet_14099b070(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_14099b070(const _14099b070_ShapeA* a, const _14099b070_ShapeB* b) {
    if (IsPairFlagSet_14099b070(a->flags) && IsPairFlagSet_14099b070(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _14099b070_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _14099b070_Query q;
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
        return FUN_14099b5b0(&q, &b->inner);
    }
    return FUN_1408fdda0(a, b);
}
}   // namespace f4m_14099b070

// @f4 0x14099b150
namespace f4m_14099b150 {
extern "C" uint8_t DAT_145a5cfe8;

struct _14099b150_Vec3 {
    float x;
    float y;
    float z;
};

struct _14099b150_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    _14099b150_Vec3 pos;
};

struct _14099b150_InnerB {
    uint32_t u00;
    uint8_t pad04[32];
    _14099b150_Vec3 pos;
};

struct _14099b150_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _14099b150_InnerA inner;
};

struct _14099b150_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _14099b150_InnerB inner;
};

struct _14099b150_Query {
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
    _14099b150_Vec3 pos;
};

extern "C" uint64_t FUN_14099b690(_14099b150_Query* q, const _14099b150_InnerB* bInner);
extern "C" uint64_t FUN_1408fe110(const _14099b150_ShapeA* a, const _14099b150_ShapeB* b);

inline bool IsPairFlagSet_14099b150(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_14099b150(const _14099b150_ShapeA* a, const _14099b150_ShapeB* b) {
    if (IsPairFlagSet_14099b150(a->flags) && IsPairFlagSet_14099b150(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _14099b150_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _14099b150_Query q;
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
        return FUN_14099b690(&q, &b->inner);
    }
    return FUN_1408fe110(a, b);
}
}   // namespace f4m_14099b150

// @f4 0x14099b230
namespace f4m_14099b230 {
extern "C" uint8_t DAT_145a5cfe8;

struct _14099b230_Vec3 {
    float x;
    float y;
    float z;
};

struct _14099b230_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    _14099b230_Vec3 pos;
};

struct _14099b230_InnerB {
    uint32_t u00;
    uint8_t pad04[24];
    _14099b230_Vec3 pos;
};

struct _14099b230_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _14099b230_InnerA inner;
};

struct _14099b230_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _14099b230_InnerB inner;
};

struct _14099b230_Query {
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
    _14099b230_Vec3 pos;
};

extern "C" uint64_t FUN_1408ff5b0(_14099b230_Query* q, const _14099b230_InnerB* bInner);
extern "C" uint64_t FUN_1408fe480(const _14099b230_ShapeA* a, const _14099b230_ShapeB* b);

inline bool IsPairFlagSet_14099b230(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_14099b230(const _14099b230_ShapeA* a, const _14099b230_ShapeB* b) {
    if (IsPairFlagSet_14099b230(a->flags) && IsPairFlagSet_14099b230(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _14099b230_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _14099b230_Query q;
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
        return FUN_1408ff5b0(&q, &b->inner);
    }
    return FUN_1408fe480(a, b);
}
}   // namespace f4m_14099b230

// @f4 0x14099b310
namespace f4m_14099b310 {
extern "C" uint8_t DAT_145a5cfe8;

struct _14099b310_Vec3 {
    float x;
    float y;
    float z;
};

struct _14099b310_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    _14099b310_Vec3 pos;
};

struct _14099b310_InnerB {
    uint32_t u00;
    uint8_t pad04[92];
    _14099b310_Vec3 pos;
};

struct _14099b310_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _14099b310_InnerA inner;
};

struct _14099b310_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    uint8_t pad04[12];
    _14099b310_InnerB inner;
};

struct _14099b310_Query {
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
    _14099b310_Vec3 pos;
};

extern "C" uint64_t FUN_1408ff920(_14099b310_Query* q, const _14099b310_InnerB* bInner);
extern "C" uint64_t FUN_1408fe7f0(const _14099b310_ShapeA* a, const _14099b310_ShapeB* b);

inline bool IsPairFlagSet_14099b310(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_14099b310(const _14099b310_ShapeA* a, const _14099b310_ShapeB* b) {
    if (IsPairFlagSet_14099b310(a->flags) && IsPairFlagSet_14099b310(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _14099b310_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _14099b310_Query q;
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
        return FUN_1408ff920(&q, &b->inner);
    }
    return FUN_1408fe7f0(a, b);
}
}   // namespace f4m_14099b310

// @f4 0x14099b3f0
namespace f4m_14099b3f0 {
extern "C" uint8_t DAT_145a5cfe8;

struct _14099b3f0_Vec3 {
    float x;
    float y;
    float z;
};

struct _14099b3f0_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    _14099b3f0_Vec3 pos;
};

struct _14099b3f0_InnerB {
    uint32_t u00;
    uint8_t pad04[32];
    _14099b3f0_Vec3 pos;
};

struct _14099b3f0_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _14099b3f0_InnerA inner;
};

struct _14099b3f0_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _14099b3f0_InnerB inner;
};

struct _14099b3f0_Query {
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
    _14099b3f0_Vec3 pos;
};

extern "C" uint64_t FUN_1408ffc90(_14099b3f0_Query* q, const _14099b3f0_InnerB* bInner);
extern "C" uint64_t FUN_1408feb60(const _14099b3f0_ShapeA* a, const _14099b3f0_ShapeB* b);

inline bool IsPairFlagSet_14099b3f0(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_14099b3f0(const _14099b3f0_ShapeA* a, const _14099b3f0_ShapeB* b) {
    if (IsPairFlagSet_14099b3f0(a->flags) && IsPairFlagSet_14099b3f0(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _14099b3f0_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _14099b3f0_Query q;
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
        return FUN_1408ffc90(&q, &b->inner);
    }
    return FUN_1408feb60(a, b);
}
}   // namespace f4m_14099b3f0

// @f4 0x14099b4d0
namespace f4m_14099b4d0 {
extern "C" uint8_t DAT_145a5cfe8;

struct _14099b4d0_Vec3 {
    float x;
    float y;
    float z;
};

struct _14099b4d0_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    _14099b4d0_Vec3 pos;
};

struct _14099b4d0_InnerB {
    uint32_t u00;
    uint8_t pad04[36];
    _14099b4d0_Vec3 pos;
};

struct _14099b4d0_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _14099b4d0_InnerA inner;
};

struct _14099b4d0_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _14099b4d0_InnerB inner;
};

struct _14099b4d0_Query {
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
    _14099b4d0_Vec3 pos;
};

extern "C" uint64_t FUN_140900000(_14099b4d0_Query* q, const _14099b4d0_InnerB* bInner);
extern "C" uint64_t FUN_1408feed0(const _14099b4d0_ShapeA* a, const _14099b4d0_ShapeB* b);

inline bool IsPairFlagSet_14099b4d0(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_14099b4d0(const _14099b4d0_ShapeA* a, const _14099b4d0_ShapeB* b) {
    if (IsPairFlagSet_14099b4d0(a->flags) && IsPairFlagSet_14099b4d0(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _14099b4d0_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _14099b4d0_Query q;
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
        return FUN_140900000(&q, &b->inner);
    }
    return FUN_1408feed0(a, b);
}
}   // namespace f4m_14099b4d0

// @f4 0x14099b5b0
namespace f4m_14099b5b0 {
extern "C" uint8_t DAT_145a5cfe8;

struct _14099b5b0_Vec3 {
    float x;
    float y;
    float z;
};

struct _14099b5b0_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    _14099b5b0_Vec3 pos;
};

struct _14099b5b0_InnerB {
    uint32_t u00;
    uint8_t pad04[12];
    _14099b5b0_Vec3 pos;
};

struct _14099b5b0_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _14099b5b0_InnerA inner;
};

struct _14099b5b0_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _14099b5b0_InnerB inner;
};

struct _14099b5b0_Query {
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
    _14099b5b0_Vec3 pos;
};

extern "C" uint64_t FUN_1409006e0(_14099b5b0_Query* q, const _14099b5b0_InnerB* bInner);
extern "C" uint64_t FUN_1408ff240(const _14099b5b0_ShapeA* a, const _14099b5b0_ShapeB* b);

inline bool IsPairFlagSet_14099b5b0(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_14099b5b0(const _14099b5b0_ShapeA* a, const _14099b5b0_ShapeB* b) {
    if (IsPairFlagSet_14099b5b0(a->flags) && IsPairFlagSet_14099b5b0(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _14099b5b0_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _14099b5b0_Query q;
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
        return FUN_1409006e0(&q, &b->inner);
    }
    return FUN_1408ff240(a, b);
}
}   // namespace f4m_14099b5b0

// @f4 0x14099b690
namespace f4m_14099b690 {
extern "C" uint8_t DAT_145a5cfe8;

struct _14099b690_Vec3 {
    float x;
    float y;
    float z;
};

struct _14099b690_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    _14099b690_Vec3 pos;
};

struct _14099b690_InnerB {
    uint32_t u00;
    uint8_t pad04[16];
    _14099b690_Vec3 pos;
};

struct _14099b690_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _14099b690_InnerA inner;
};

struct _14099b690_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _14099b690_InnerB inner;
};

struct _14099b690_Query {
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
    _14099b690_Vec3 pos;
};

extern "C" uint64_t FUN_14098b3f0(_14099b690_Query* q, const _14099b690_InnerB* bInner);
extern "C" uint64_t FUN_14098e8b0(const _14099b690_ShapeA* a, const _14099b690_ShapeB* b);

inline bool IsPairFlagSet_14099b690(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_14099b690(const _14099b690_ShapeA* a, const _14099b690_ShapeB* b) {
    if (IsPairFlagSet_14099b690(a->flags) && IsPairFlagSet_14099b690(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _14099b690_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _14099b690_Query q;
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
        return FUN_14098b3f0(&q, &b->inner);
    }
    return FUN_14098e8b0(a, b);
}
}   // namespace f4m_14099b690

// @f4 0x14099b770
namespace f4m_14099b770 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_1408ff5b0();

void FUN_14099b770(void)
{
    FUN_1408ff5b0();
    return;
}
}   // namespace f4m_14099b770

// @f4 0x14099b780
namespace f4m_14099b780 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_1408ff920();

void FUN_14099b780(void)
{
    FUN_1408ff920();
    return;
}
}   // namespace f4m_14099b780

// @f4 0x14099b790
namespace f4m_14099b790 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_1408ffc90();

void FUN_14099b790(void)
{
    FUN_1408ffc90();
    return;
}
}   // namespace f4m_14099b790

// @f4 0x14099b7a0
namespace f4m_14099b7a0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_140900000();

void FUN_14099b7a0(void)
{
    FUN_140900000();
    return;
}
}   // namespace f4m_14099b7a0

// @f4 0x14099b7b0
namespace f4m_14099b7b0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_140900370();

void FUN_14099b7b0(void)
{
    FUN_140900370();
    return;
}
}   // namespace f4m_14099b7b0

// @f4 0x14099b7c0
namespace f4m_14099b7c0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_1409006e0();

void FUN_14099b7c0(void)
{
    FUN_1409006e0();
    return;
}
}   // namespace f4m_14099b7c0

// @f4 0x14099b7d0
namespace f4m_14099b7d0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_14098b3f0();

void FUN_14099b7d0(void)
{
    FUN_14098b3f0();
    return;
}
}   // namespace f4m_14099b7d0

// @f4 0x14099b7e0
namespace f4m_14099b7e0 {
extern "C" uint8_t DAT_145a5cfe0;

struct _14099b7e0_Vec3 {
    float x;
    float y;
    float z;
};

struct _14099b7e0_Inner {
    uint32_t u04;
    _14099b7e0_Vec3 v08;
    _14099b7e0_Vec3 pos;
};

struct _14099b7e0_Shape {
    uint8_t pad00[3];
    int8_t flags;
    _14099b7e0_Inner inner;
};

struct _14099b7e0_Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    _14099b7e0_Vec3 v08;
    _14099b7e0_Vec3 pos;
};

extern "C" uint64_t FUN_140904ee0(_14099b7e0_Query* q, const _14099b7e0_Inner* bInner);
extern "C" uint64_t FUN_140900b50(const _14099b7e0_Shape* a, const _14099b7e0_Shape* b);

inline bool IsPairFlagSet_14099b7e0(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_14099b7e0(const _14099b7e0_Shape* a, const _14099b7e0_Shape* b) {
    if (IsPairFlagSet_14099b7e0(a->flags) && IsPairFlagSet_14099b7e0(b->flags)) {
        _14099b7e0_Vec3 v08 = a->inner.v08;
        _14099b7e0_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _14099b7e0_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = DAT_145a5cfe0;
        q.u04 = a->inner.u04;
        q.v08 = v08;
        q.pos = diff;
        return FUN_140904ee0(&q, &b->inner);
    }
    return FUN_140900b50(a, b);
}
}   // namespace f4m_14099b7e0

// @f4 0x14099b890
namespace f4m_14099b890 {
extern "C" uint8_t DAT_145a5cfe0;

struct _14099b890_Vec3 {
    float x;
    float y;
    float z;
};

struct _14099b890_InnerA {
    uint32_t u04;
    _14099b890_Vec3 v08;
    _14099b890_Vec3 pos;
};

struct _14099b890_InnerB;

struct _14099b890_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _14099b890_InnerA inner;
};

struct _14099b890_InnerB {
    uint32_t u00;
    uint8_t pad04[40];
    _14099b890_Vec3 pos;
};

struct _14099b890_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _14099b890_InnerB inner;
};

struct _14099b890_Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    _14099b890_Vec3 v08;
    _14099b890_Vec3 pos;
};

extern "C" uint64_t FUN_14099bd70(_14099b890_Query* q, const _14099b890_InnerB* bInner);
extern "C" uint64_t FUN_140900ec0(const _14099b890_ShapeA* a, const _14099b890_ShapeB* b);

inline bool IsPairFlagSet_14099b890(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_14099b890(const _14099b890_ShapeA* a, const _14099b890_ShapeB* b) {
    if (IsPairFlagSet_14099b890(a->flags) && IsPairFlagSet_14099b890(b->flags)) {
        _14099b890_Vec3 v08 = a->inner.v08;
        _14099b890_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _14099b890_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = DAT_145a5cfe0;
        q.u04 = a->inner.u04;
        q.v08 = v08;
        q.pos = diff;
        return FUN_14099bd70(&q, &b->inner);
    }
    return FUN_140900ec0(a, b);
}
}   // namespace f4m_14099b890

// @f4 0x14099b940
namespace f4m_14099b940 {
struct Point3
{
    float x;
    float y;
    float z;
};

struct ExtentVolume
{
    uint16_t categoryAndLayer;
    uint8_t mode;
    int8_t flags;
    uint32_t geometry;
    Point3 extents;
    Point3 position;

    bool IsLocal() const { return (flags & 2) ? true : false; }
};

struct QueryShape
{
    std::aligned_storage<0x80, 4>::type bounds;
    Point3 position;
};

struct QueryVolume
{
    uint16_t categoryAndLayer;
    uint8_t mode;
    int8_t flags;
    Point3 origin;
    QueryShape shape;

    bool IsLocal() const { return (flags & 2) ? true : false; }
};

extern uint8_t DAT_145a5cfe0;
bool FUN_14099be20(const ExtentVolume* volume, const QueryShape* shape);
bool FUN_140901230(const ExtentVolume* volume, const QueryVolume* query);

bool FUN_14099b940(const ExtentVolume* volume, const QueryVolume* query)
{
    if (volume->IsLocal() && query->IsLocal())
    {
        Point3 position = {
            volume->position.x - query->shape.position.x,
            volume->position.y - query->shape.position.y,
            volume->position.z - query->shape.position.z
        };
        ExtentVolume relative = {
            0, DAT_145a5cfe0, 0, volume->geometry, volume->extents, position
        };
        return FUN_14099be20(&relative, &query->shape);
    }
    return FUN_140901230(volume, query);
}
}   // namespace f4m_14099b940

// @f4 0x14099ba00
namespace f4m_14099ba00 {
extern "C" uint8_t DAT_145a5cfe0;

struct _14099ba00_Vec3 {
    float x;
    float y;
    float z;
};

struct _14099ba00_InnerA {
    uint32_t u04;
    _14099ba00_Vec3 v08;
    _14099ba00_Vec3 pos;
};

struct _14099ba00_InnerB;

struct _14099ba00_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _14099ba00_InnerA inner;
};

struct _14099ba00_InnerB {
    uint32_t u00;
    uint8_t pad04[48];
    _14099ba00_Vec3 pos;
};

struct _14099ba00_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _14099ba00_InnerB inner;
};

struct _14099ba00_Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    _14099ba00_Vec3 v08;
    _14099ba00_Vec3 pos;
};

extern "C" uint64_t FUN_14099bed0(_14099ba00_Query* q, const _14099ba00_InnerB* bInner);
extern "C" uint64_t FUN_1409015a0(const _14099ba00_ShapeA* a, const _14099ba00_ShapeB* b);

inline bool IsPairFlagSet_14099ba00(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_14099ba00(const _14099ba00_ShapeA* a, const _14099ba00_ShapeB* b) {
    if (IsPairFlagSet_14099ba00(a->flags) && IsPairFlagSet_14099ba00(b->flags)) {
        _14099ba00_Vec3 v08 = a->inner.v08;
        _14099ba00_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _14099ba00_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = DAT_145a5cfe0;
        q.u04 = a->inner.u04;
        q.v08 = v08;
        q.pos = diff;
        return FUN_14099bed0(&q, &b->inner);
    }
    return FUN_1409015a0(a, b);
}
}   // namespace f4m_14099ba00

// @f4 0x14099bab0
namespace f4m_14099bab0 {
extern "C" uint8_t DAT_145a5cfe0;

struct _14099bab0_Vec3 {
    float x;
    float y;
    float z;
};

struct _14099bab0_InnerA {
    uint32_t u04;
    _14099bab0_Vec3 v08;
    _14099bab0_Vec3 pos;
};

struct _14099bab0_InnerB;

struct _14099bab0_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _14099bab0_InnerA inner;
};

struct _14099bab0_InnerB {
    uint32_t u00;
    uint8_t pad04[52];
    _14099bab0_Vec3 pos;
};

struct _14099bab0_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _14099bab0_InnerB inner;
};

struct _14099bab0_Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    _14099bab0_Vec3 v08;
    _14099bab0_Vec3 pos;
};

extern "C" uint64_t FUN_14099bf80(_14099bab0_Query* q, const _14099bab0_InnerB* bInner);
extern "C" uint64_t FUN_140901910(const _14099bab0_ShapeA* a, const _14099bab0_ShapeB* b);

inline bool IsPairFlagSet_14099bab0(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_14099bab0(const _14099bab0_ShapeA* a, const _14099bab0_ShapeB* b) {
    if (IsPairFlagSet_14099bab0(a->flags) && IsPairFlagSet_14099bab0(b->flags)) {
        _14099bab0_Vec3 v08 = a->inner.v08;
        _14099bab0_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _14099bab0_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = DAT_145a5cfe0;
        q.u04 = a->inner.u04;
        q.v08 = v08;
        q.pos = diff;
        return FUN_14099bf80(&q, &b->inner);
    }
    return FUN_140901910(a, b);
}
}   // namespace f4m_14099bab0

// @f4 0x14099bb60
namespace f4m_14099bb60 {
extern "C" uint8_t DAT_145a5cfe0;

struct _14099bb60_Vec3 {
    float x;
    float y;
    float z;
};

struct _14099bb60_InnerA {
    uint32_t u04;
    _14099bb60_Vec3 v08;
    _14099bb60_Vec3 pos;
};

struct _14099bb60_InnerB;

struct _14099bb60_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _14099bb60_InnerA inner;
};

struct _14099bb60_InnerB {
    uint32_t u00;
    uint8_t pad04[44];
    _14099bb60_Vec3 pos;
};

struct _14099bb60_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _14099bb60_InnerB inner;
};

struct _14099bb60_Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    _14099bb60_Vec3 v08;
    _14099bb60_Vec3 pos;
};

extern "C" uint64_t FUN_14099c030(_14099bb60_Query* q, const _14099bb60_InnerB* bInner);
extern "C" uint64_t FUN_140901c80(const _14099bb60_ShapeA* a, const _14099bb60_ShapeB* b);

inline bool IsPairFlagSet_14099bb60(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_14099bb60(const _14099bb60_ShapeA* a, const _14099bb60_ShapeB* b) {
    if (IsPairFlagSet_14099bb60(a->flags) && IsPairFlagSet_14099bb60(b->flags)) {
        _14099bb60_Vec3 v08 = a->inner.v08;
        _14099bb60_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _14099bb60_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = DAT_145a5cfe0;
        q.u04 = a->inner.u04;
        q.v08 = v08;
        q.pos = diff;
        return FUN_14099c030(&q, &b->inner);
    }
    return FUN_140901c80(a, b);
}
}   // namespace f4m_14099bb60

// @f4 0x14099bc10
namespace f4m_14099bc10 {
extern "C" uint8_t DAT_145a5cfe0;

struct _14099bc10_Vec3 {
    float x;
    float y;
    float z;
};

struct _14099bc10_InnerA {
    uint32_t u04;
    _14099bc10_Vec3 v08;
    _14099bc10_Vec3 pos;
};

struct _14099bc10_InnerB;

struct _14099bc10_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _14099bc10_InnerA inner;
};

struct _14099bc10_InnerB {
    uint32_t u00;
    uint8_t pad04[28];
    _14099bc10_Vec3 pos;
};

struct _14099bc10_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _14099bc10_InnerB inner;
};

struct _14099bc10_Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    _14099bc10_Vec3 v08;
    _14099bc10_Vec3 pos;
};

extern "C" uint64_t FUN_14099b7e0(_14099bc10_Query* q, const _14099bc10_InnerB* bInner);
extern "C" uint64_t FUN_140901ff0(const _14099bc10_ShapeA* a, const _14099bc10_ShapeB* b);

inline bool IsPairFlagSet_14099bc10(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_14099bc10(const _14099bc10_ShapeA* a, const _14099bc10_ShapeB* b) {
    if (IsPairFlagSet_14099bc10(a->flags) && IsPairFlagSet_14099bc10(b->flags)) {
        _14099bc10_Vec3 v08 = a->inner.v08;
        _14099bc10_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _14099bc10_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = DAT_145a5cfe0;
        q.u04 = a->inner.u04;
        q.v08 = v08;
        q.pos = diff;
        return FUN_14099b7e0(&q, &b->inner);
    }
    return FUN_140901ff0(a, b);
}
}   // namespace f4m_14099bc10

// @f4 0x14099bcc0
namespace f4m_14099bcc0 {
extern "C" uint8_t DAT_145a5cfe0;

struct _14099bcc0_Vec3 {
    float x;
    float y;
    float z;
};

struct _14099bcc0_InnerA {
    uint32_t u04;
    _14099bcc0_Vec3 v08;
    _14099bcc0_Vec3 pos;
};

struct _14099bcc0_InnerB;

struct _14099bcc0_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _14099bcc0_InnerA inner;
};

struct _14099bcc0_InnerB {
    uint32_t u00;
    uint8_t pad04[32];
    _14099bcc0_Vec3 pos;
};

struct _14099bcc0_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _14099bcc0_InnerB inner;
};

struct _14099bcc0_Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    _14099bcc0_Vec3 v08;
    _14099bcc0_Vec3 pos;
};

extern "C" uint64_t FUN_14099c0e0(_14099bcc0_Query* q, const _14099bcc0_InnerB* bInner);
extern "C" uint64_t FUN_140902360(const _14099bcc0_ShapeA* a, const _14099bcc0_ShapeB* b);

inline bool IsPairFlagSet_14099bcc0(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_14099bcc0(const _14099bcc0_ShapeA* a, const _14099bcc0_ShapeB* b) {
    if (IsPairFlagSet_14099bcc0(a->flags) && IsPairFlagSet_14099bcc0(b->flags)) {
        _14099bcc0_Vec3 v08 = a->inner.v08;
        _14099bcc0_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _14099bcc0_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = DAT_145a5cfe0;
        q.u04 = a->inner.u04;
        q.v08 = v08;
        q.pos = diff;
        return FUN_14099c0e0(&q, &b->inner);
    }
    return FUN_140902360(a, b);
}
}   // namespace f4m_14099bcc0

// @f4 0x14099bd70
namespace f4m_14099bd70 {
extern "C" uint8_t DAT_145a5cfe0;

struct _14099bd70_Vec3 {
    float x;
    float y;
    float z;
};

struct _14099bd70_InnerA {
    uint32_t u04;
    _14099bd70_Vec3 v08;
    _14099bd70_Vec3 pos;
};

struct _14099bd70_InnerB;

struct _14099bd70_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _14099bd70_InnerA inner;
};

struct _14099bd70_InnerB {
    uint32_t u00;
    uint8_t pad04[24];
    _14099bd70_Vec3 pos;
};

struct _14099bd70_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _14099bd70_InnerB inner;
};

struct _14099bd70_Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    _14099bd70_Vec3 v08;
    _14099bd70_Vec3 pos;
};

extern "C" uint64_t FUN_140903800(_14099bd70_Query* q, const _14099bd70_InnerB* bInner);
extern "C" uint64_t FUN_1409026d0(const _14099bd70_ShapeA* a, const _14099bd70_ShapeB* b);

inline bool IsPairFlagSet_14099bd70(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_14099bd70(const _14099bd70_ShapeA* a, const _14099bd70_ShapeB* b) {
    if (IsPairFlagSet_14099bd70(a->flags) && IsPairFlagSet_14099bd70(b->flags)) {
        _14099bd70_Vec3 v08 = a->inner.v08;
        _14099bd70_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _14099bd70_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = DAT_145a5cfe0;
        q.u04 = a->inner.u04;
        q.v08 = v08;
        q.pos = diff;
        return FUN_140903800(&q, &b->inner);
    }
    return FUN_1409026d0(a, b);
}
}   // namespace f4m_14099bd70

// @f4 0x14099be20
namespace f4m_14099be20 {
extern "C" uint8_t DAT_145a5cfe0;

struct _14099be20_Vec3 {
    float x;
    float y;
    float z;
};

struct _14099be20_InnerA {
    uint32_t u04;
    _14099be20_Vec3 v08;
    _14099be20_Vec3 pos;
};

struct _14099be20_InnerB;

struct _14099be20_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _14099be20_InnerA inner;
};

struct _14099be20_InnerB {
    uint32_t u00;
    uint8_t pad04[92];
    _14099be20_Vec3 pos;
};

struct _14099be20_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    uint8_t pad04[12];
    _14099be20_InnerB inner;
};

struct _14099be20_Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    _14099be20_Vec3 v08;
    _14099be20_Vec3 pos;
};

extern "C" uint64_t FUN_140903c90(_14099be20_Query* q, const _14099be20_InnerB* bInner);
extern "C" uint64_t FUN_140902a40(const _14099be20_ShapeA* a, const _14099be20_ShapeB* b);

inline bool IsPairFlagSet_14099be20(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_14099be20(const _14099be20_ShapeA* a, const _14099be20_ShapeB* b) {
    if (IsPairFlagSet_14099be20(a->flags) && IsPairFlagSet_14099be20(b->flags)) {
        _14099be20_Vec3 v08 = a->inner.v08;
        _14099be20_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _14099be20_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = DAT_145a5cfe0;
        q.u04 = a->inner.u04;
        q.v08 = v08;
        q.pos = diff;
        return FUN_140903c90(&q, &b->inner);
    }
    return FUN_140902a40(a, b);
}
}   // namespace f4m_14099be20

// @f4 0x14099bed0
namespace f4m_14099bed0 {
extern "C" uint8_t DAT_145a5cfe0;

struct _14099bed0_Vec3 {
    float x;
    float y;
    float z;
};

struct _14099bed0_InnerA {
    uint32_t u04;
    _14099bed0_Vec3 v08;
    _14099bed0_Vec3 pos;
};

struct _14099bed0_InnerB;

struct _14099bed0_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _14099bed0_InnerA inner;
};

struct _14099bed0_InnerB {
    uint32_t u00;
    uint8_t pad04[32];
    _14099bed0_Vec3 pos;
};

struct _14099bed0_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _14099bed0_InnerB inner;
};

struct _14099bed0_Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    _14099bed0_Vec3 v08;
    _14099bed0_Vec3 pos;
};

extern "C" uint64_t FUN_1409040f0(_14099bed0_Query* q, const _14099bed0_InnerB* bInner);
extern "C" uint64_t FUN_140902db0(const _14099bed0_ShapeA* a, const _14099bed0_ShapeB* b);

inline bool IsPairFlagSet_14099bed0(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_14099bed0(const _14099bed0_ShapeA* a, const _14099bed0_ShapeB* b) {
    if (IsPairFlagSet_14099bed0(a->flags) && IsPairFlagSet_14099bed0(b->flags)) {
        _14099bed0_Vec3 v08 = a->inner.v08;
        _14099bed0_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _14099bed0_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = DAT_145a5cfe0;
        q.u04 = a->inner.u04;
        q.v08 = v08;
        q.pos = diff;
        return FUN_1409040f0(&q, &b->inner);
    }
    return FUN_140902db0(a, b);
}
}   // namespace f4m_14099bed0

// @f4 0x14099bf80
namespace f4m_14099bf80 {
extern "C" uint8_t DAT_145a5cfe0;

struct _14099bf80_Vec3 {
    float x;
    float y;
    float z;
};

struct _14099bf80_InnerA {
    uint32_t u04;
    _14099bf80_Vec3 v08;
    _14099bf80_Vec3 pos;
};

struct _14099bf80_InnerB;

struct _14099bf80_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _14099bf80_InnerA inner;
};

struct _14099bf80_InnerB {
    uint32_t u00;
    uint8_t pad04[36];
    _14099bf80_Vec3 pos;
};

struct _14099bf80_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _14099bf80_InnerB inner;
};

struct _14099bf80_Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    _14099bf80_Vec3 v08;
    _14099bf80_Vec3 pos;
};

extern "C" uint64_t FUN_140904620(_14099bf80_Query* q, const _14099bf80_InnerB* bInner);
extern "C" uint64_t FUN_140903120(const _14099bf80_ShapeA* a, const _14099bf80_ShapeB* b);

inline bool IsPairFlagSet_14099bf80(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_14099bf80(const _14099bf80_ShapeA* a, const _14099bf80_ShapeB* b) {
    if (IsPairFlagSet_14099bf80(a->flags) && IsPairFlagSet_14099bf80(b->flags)) {
        _14099bf80_Vec3 v08 = a->inner.v08;
        _14099bf80_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _14099bf80_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = DAT_145a5cfe0;
        q.u04 = a->inner.u04;
        q.v08 = v08;
        q.pos = diff;
        return FUN_140904620(&q, &b->inner);
    }
    return FUN_140903120(a, b);
}
}   // namespace f4m_14099bf80
