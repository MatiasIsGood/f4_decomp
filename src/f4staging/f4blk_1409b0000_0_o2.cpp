// src/f4staging/f4blk_1409b0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>

// @f4 0x1409b0020
namespace f4m_1409b0020 {
extern "C" uint8_t DAT_145a5cfe0;

struct _1409b0020_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409b0020_InnerA {
    uint32_t u04;
    _1409b0020_Vec3 v08;
    _1409b0020_Vec3 pos;
};

struct _1409b0020_InnerB;

struct _1409b0020_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409b0020_InnerA inner;
};

struct _1409b0020_InnerB {
    uint32_t u00;
    uint8_t pad04[52];
    _1409b0020_Vec3 pos;
};

struct _1409b0020_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409b0020_InnerB inner;
};

struct _1409b0020_Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    _1409b0020_Vec3 v08;
    _1409b0020_Vec3 pos;
};

extern "C" uint64_t FUN_1409b04f0(_1409b0020_Query* q, const _1409b0020_InnerB* bInner);
extern "C" uint64_t FUN_1409675c0(const _1409b0020_ShapeA* a, const _1409b0020_ShapeB* b);

inline bool IsPairFlagSet_1409b0020(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_1409b0020(const _1409b0020_ShapeA* a, const _1409b0020_ShapeB* b) {
    if (IsPairFlagSet_1409b0020(a->flags) && IsPairFlagSet_1409b0020(b->flags)) {
        _1409b0020_Vec3 v08 = a->inner.v08;
        _1409b0020_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409b0020_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = DAT_145a5cfe0;
        q.u04 = a->inner.u04;
        q.v08 = v08;
        q.pos = diff;
        return FUN_1409b04f0(&q, &b->inner);
    }
    return FUN_1409675c0(a, b);
}
}   // namespace f4m_1409b0020

// @f4 0x1409b00d0
namespace f4m_1409b00d0 {
extern "C" uint8_t DAT_145a5cfe0;

struct _1409b00d0_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409b00d0_InnerA {
    uint32_t u04;
    _1409b00d0_Vec3 v08;
    _1409b00d0_Vec3 pos;
};

struct _1409b00d0_InnerB;

struct _1409b00d0_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409b00d0_InnerA inner;
};

struct _1409b00d0_InnerB {
    uint32_t u00;
    uint8_t pad04[44];
    _1409b00d0_Vec3 pos;
};

struct _1409b00d0_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409b00d0_InnerB inner;
};

struct _1409b00d0_Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    _1409b00d0_Vec3 v08;
    _1409b00d0_Vec3 pos;
};

extern "C" uint64_t FUN_1409b05a0(_1409b00d0_Query* q, const _1409b00d0_InnerB* bInner);
extern "C" uint64_t FUN_140967850(const _1409b00d0_ShapeA* a, const _1409b00d0_ShapeB* b);

inline bool IsPairFlagSet_1409b00d0(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_1409b00d0(const _1409b00d0_ShapeA* a, const _1409b00d0_ShapeB* b) {
    if (IsPairFlagSet_1409b00d0(a->flags) && IsPairFlagSet_1409b00d0(b->flags)) {
        _1409b00d0_Vec3 v08 = a->inner.v08;
        _1409b00d0_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409b00d0_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = DAT_145a5cfe0;
        q.u04 = a->inner.u04;
        q.v08 = v08;
        q.pos = diff;
        return FUN_1409b05a0(&q, &b->inner);
    }
    return FUN_140967850(a, b);
}
}   // namespace f4m_1409b00d0

// @f4 0x1409b0180
namespace f4m_1409b0180 {
extern "C" uint8_t DAT_145a5cfe0;

struct _1409b0180_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409b0180_InnerA {
    uint32_t u04;
    _1409b0180_Vec3 v08;
    _1409b0180_Vec3 pos;
};

struct _1409b0180_InnerB;

struct _1409b0180_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409b0180_InnerA inner;
};

struct _1409b0180_InnerB {
    uint32_t u00;
    uint8_t pad04[28];
    _1409b0180_Vec3 pos;
};

struct _1409b0180_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409b0180_InnerB inner;
};

struct _1409b0180_Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    _1409b0180_Vec3 v08;
    _1409b0180_Vec3 pos;
};

extern "C" uint64_t FUN_1409afd50(_1409b0180_Query* q, const _1409b0180_InnerB* bInner);
extern "C" uint64_t FUN_140967ae0(const _1409b0180_ShapeA* a, const _1409b0180_ShapeB* b);

inline bool IsPairFlagSet_1409b0180(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_1409b0180(const _1409b0180_ShapeA* a, const _1409b0180_ShapeB* b) {
    if (IsPairFlagSet_1409b0180(a->flags) && IsPairFlagSet_1409b0180(b->flags)) {
        _1409b0180_Vec3 v08 = a->inner.v08;
        _1409b0180_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409b0180_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = DAT_145a5cfe0;
        q.u04 = a->inner.u04;
        q.v08 = v08;
        q.pos = diff;
        return FUN_1409afd50(&q, &b->inner);
    }
    return FUN_140967ae0(a, b);
}
}   // namespace f4m_1409b0180

// @f4 0x1409b0230
namespace f4m_1409b0230 {
extern "C" uint8_t DAT_145a5cfe0;

struct _1409b0230_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409b0230_InnerA {
    uint32_t u04;
    _1409b0230_Vec3 v08;
    _1409b0230_Vec3 pos;
};

struct _1409b0230_InnerB;

struct _1409b0230_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409b0230_InnerA inner;
};

struct _1409b0230_InnerB {
    uint32_t u00;
    uint8_t pad04[32];
    _1409b0230_Vec3 pos;
};

struct _1409b0230_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409b0230_InnerB inner;
};

struct _1409b0230_Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    _1409b0230_Vec3 v08;
    _1409b0230_Vec3 pos;
};

extern "C" uint64_t FUN_1409b0650(_1409b0230_Query* q, const _1409b0230_InnerB* bInner);
extern "C" uint64_t FUN_140967d70(const _1409b0230_ShapeA* a, const _1409b0230_ShapeB* b);

inline bool IsPairFlagSet_1409b0230(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_1409b0230(const _1409b0230_ShapeA* a, const _1409b0230_ShapeB* b) {
    if (IsPairFlagSet_1409b0230(a->flags) && IsPairFlagSet_1409b0230(b->flags)) {
        _1409b0230_Vec3 v08 = a->inner.v08;
        _1409b0230_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409b0230_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = DAT_145a5cfe0;
        q.u04 = a->inner.u04;
        q.v08 = v08;
        q.pos = diff;
        return FUN_1409b0650(&q, &b->inner);
    }
    return FUN_140967d70(a, b);
}
}   // namespace f4m_1409b0230

// @f4 0x1409b02e0
namespace f4m_1409b02e0 {
extern "C" uint8_t DAT_145a5cfe0;

struct _1409b02e0_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409b02e0_InnerA {
    uint32_t u04;
    _1409b02e0_Vec3 v08;
    _1409b02e0_Vec3 pos;
};

struct _1409b02e0_InnerB;

struct _1409b02e0_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409b02e0_InnerA inner;
};

struct _1409b02e0_InnerB {
    uint32_t u00;
    uint8_t pad04[24];
    _1409b02e0_Vec3 pos;
};

struct _1409b02e0_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409b02e0_InnerB inner;
};

struct _1409b02e0_Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    _1409b02e0_Vec3 v08;
    _1409b02e0_Vec3 pos;
};

extern "C" uint64_t FUN_140968cd0(_1409b02e0_Query* q, const _1409b02e0_InnerB* bInner);
extern "C" uint64_t FUN_140968000(const _1409b02e0_ShapeA* a, const _1409b02e0_ShapeB* b);

inline bool IsPairFlagSet_1409b02e0(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_1409b02e0(const _1409b02e0_ShapeA* a, const _1409b02e0_ShapeB* b) {
    if (IsPairFlagSet_1409b02e0(a->flags) && IsPairFlagSet_1409b02e0(b->flags)) {
        _1409b02e0_Vec3 v08 = a->inner.v08;
        _1409b02e0_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409b02e0_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = DAT_145a5cfe0;
        q.u04 = a->inner.u04;
        q.v08 = v08;
        q.pos = diff;
        return FUN_140968cd0(&q, &b->inner);
    }
    return FUN_140968000(a, b);
}
}   // namespace f4m_1409b02e0

// @f4 0x1409b0390
namespace f4m_1409b0390 {
extern "C" uint8_t DAT_145a5cfe0;

struct _1409b0390_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409b0390_InnerA {
    uint32_t u04;
    _1409b0390_Vec3 v08;
    _1409b0390_Vec3 pos;
};

struct _1409b0390_InnerB;

struct _1409b0390_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409b0390_InnerA inner;
};

struct _1409b0390_InnerB {
    uint32_t u00;
    uint8_t pad04[92];
    _1409b0390_Vec3 pos;
};

struct _1409b0390_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    uint8_t pad04[12];
    _1409b0390_InnerB inner;
};

struct _1409b0390_Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    _1409b0390_Vec3 v08;
    _1409b0390_Vec3 pos;
};

extern "C" uint64_t FUN_1409690b0(_1409b0390_Query* q, const _1409b0390_InnerB* bInner);
extern "C" uint64_t FUN_140968290(const _1409b0390_ShapeA* a, const _1409b0390_ShapeB* b);

inline bool IsPairFlagSet_1409b0390(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_1409b0390(const _1409b0390_ShapeA* a, const _1409b0390_ShapeB* b) {
    if (IsPairFlagSet_1409b0390(a->flags) && IsPairFlagSet_1409b0390(b->flags)) {
        _1409b0390_Vec3 v08 = a->inner.v08;
        _1409b0390_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409b0390_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = DAT_145a5cfe0;
        q.u04 = a->inner.u04;
        q.v08 = v08;
        q.pos = diff;
        return FUN_1409690b0(&q, &b->inner);
    }
    return FUN_140968290(a, b);
}
}   // namespace f4m_1409b0390

// @f4 0x1409b0440
namespace f4m_1409b0440 {
extern "C" uint8_t FUN_145a5cfe0;

struct _1409b0440_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409b0440_InnerA {
    uint32_t u04;
    _1409b0440_Vec3 v08;
    _1409b0440_Vec3 pos;
};

struct _1409b0440_InnerB {
    uint32_t u00;
    uint8_t pad04[32];
    _1409b0440_Vec3 pos;
};

struct _1409b0440_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409b0440_InnerA inner;
};

struct _1409b0440_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409b0440_InnerB inner;
};

struct _1409b0440_Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    _1409b0440_Vec3 v08;
    _1409b0440_Vec3 pos;
};

extern "C" uint64_t FUN_140969470(_1409b0440_Query* q, const _1409b0440_InnerB* bInner);
extern "C" uint64_t FUN_140968520(const _1409b0440_ShapeA* a, const _1409b0440_ShapeB* b);

inline bool IsPairFlagSet_1409b0440(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_1409b0440(const _1409b0440_ShapeA* a, const _1409b0440_ShapeB* b) {
    if (IsPairFlagSet_1409b0440(a->flags) && IsPairFlagSet_1409b0440(b->flags)) {
        _1409b0440_Vec3 v08 = a->inner.v08;
        _1409b0440_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409b0440_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = FUN_145a5cfe0;
        q.u04 = a->inner.u04;
        q.v08 = v08;
        q.pos = diff;
        return FUN_140969470(&q, &b->inner);
    }
    return FUN_140968520(a, b);
}
}   // namespace f4m_1409b0440

// @f4 0x1409b04f0
namespace f4m_1409b04f0 {
extern "C" uint8_t DAT_145a5cfe0;

struct _1409b04f0_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409b04f0_InnerA {
    uint32_t u04;
    _1409b04f0_Vec3 v08;
    _1409b04f0_Vec3 pos;
};

struct _1409b04f0_InnerB;

struct _1409b04f0_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409b04f0_InnerA inner;
};

struct _1409b04f0_InnerB {
    uint32_t u00;
    uint8_t pad04[36];
    _1409b04f0_Vec3 pos;
};

struct _1409b04f0_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409b04f0_InnerB inner;
};

struct _1409b04f0_Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    _1409b04f0_Vec3 v08;
    _1409b04f0_Vec3 pos;
};

extern "C" uint64_t FUN_140969930(_1409b04f0_Query* q, const _1409b04f0_InnerB* bInner);
extern "C" uint64_t FUN_1409687b0(const _1409b04f0_ShapeA* a, const _1409b04f0_ShapeB* b);

inline bool IsPairFlagSet_1409b04f0(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_1409b04f0(const _1409b04f0_ShapeA* a, const _1409b04f0_ShapeB* b) {
    if (IsPairFlagSet_1409b04f0(a->flags) && IsPairFlagSet_1409b04f0(b->flags)) {
        _1409b04f0_Vec3 v08 = a->inner.v08;
        _1409b04f0_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409b04f0_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = DAT_145a5cfe0;
        q.u04 = a->inner.u04;
        q.v08 = v08;
        q.pos = diff;
        return FUN_140969930(&q, &b->inner);
    }
    return FUN_1409687b0(a, b);
}
}   // namespace f4m_1409b04f0

// @f4 0x1409b05a0
namespace f4m_1409b05a0 {
extern "C" uint8_t DAT_145a5cfe0;

struct _1409b05a0_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409b05a0_InnerA {
    uint32_t u04;
    _1409b05a0_Vec3 v08;
    _1409b05a0_Vec3 pos;
};

struct _1409b05a0_InnerB;

struct _1409b05a0_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409b05a0_InnerA inner;
};

struct _1409b05a0_InnerB {
    uint32_t u00;
    uint8_t pad04[28];
    _1409b05a0_Vec3 pos;
};

struct _1409b05a0_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409b05a0_InnerB inner;
};

struct _1409b05a0_Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    _1409b05a0_Vec3 v08;
    _1409b05a0_Vec3 pos;
};

extern "C" uint64_t FUN_140969cf0(_1409b05a0_Query* q, const _1409b05a0_InnerB* bInner);
extern "C" uint64_t FUN_140968a40(const _1409b05a0_ShapeA* a, const _1409b05a0_ShapeB* b);

inline bool IsPairFlagSet_1409b05a0(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_1409b05a0(const _1409b05a0_ShapeA* a, const _1409b05a0_ShapeB* b) {
    if (IsPairFlagSet_1409b05a0(a->flags) && IsPairFlagSet_1409b05a0(b->flags)) {
        _1409b05a0_Vec3 v08 = a->inner.v08;
        _1409b05a0_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409b05a0_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = DAT_145a5cfe0;
        q.u04 = a->inner.u04;
        q.v08 = v08;
        q.pos = diff;
        return FUN_140969cf0(&q, &b->inner);
    }
    return FUN_140968a40(a, b);
}
}   // namespace f4m_1409b05a0

// @f4 0x1409b0650
namespace f4m_1409b0650 {
extern "C" uint32_t DAT_145a5cfb8;
extern "C" uint32_t DAT_145a5cfbc;
extern "C" uint32_t DAT_145a5cfc4;
extern "C" uint32_t DAT_145a5cfd4;
extern "C" uint32_t DAT_145a5cfd8;
extern "C" uint32_t DAT_145a5cfdc;
extern "C" uint32_t DAT_145a5cfe0;
extern "C" uint32_t DAT_145a5cff8;

class __declspec(align(16)) NiMatrix3 {
public:
    __m128 row[3];
};

class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(const NiPoint3& r) : x(r.x), y(r.y), z(r.z) {}
    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
    NiPoint3 operator+(const NiPoint3& rhs) const { return NiPoint3(x + rhs.x, y + rhs.y, z + rhs.z); }
    NiPoint3 operator-(const NiPoint3& rhs) const { return NiPoint3(x - rhs.x, y - rhs.y, z - rhs.z); }
    float SqrLength() const { return x * x + y * y + z * z; }
};

namespace CombatMathUtilities {

class LineSegment {
public:
    NiPoint3 Point;
    NiPoint3 Direction;
    float fLengthSquared;

    LineSegment() {}
    LineSegment(const LineSegment& r) : Point(r.Point), Direction(r.Direction), fLengthSquared(r.fLengthSquared) {}
    LineSegment(const NiPoint3& arP1, const NiPoint3& arP2)
        : Point(arP1), Direction(arP2 - arP1) {
        fLengthSquared = Direction.SqrLength();
    }
};

class Shape {
public:
    uint16_t usUnk00;
    uint8_t ucType;
    union {
        char cFlags;
        struct {
            bool bFlag0 : 1;
            bool bMoved : 1;
        };
    };

    Shape() {}
    explicit Shape(uint32_t a_type) : usUnk00(0), ucType(static_cast<uint8_t>(a_type)), cFlags(0) {}
    bool IsMoved() const { return ((static_cast<uint32_t>(cFlags) >> 1) & 1) != 0; }
};

template <class Derived>
class ShapeT : public Shape {
public:
    ShapeT() {}
    explicit ShapeT(uint32_t a_type) : Shape(a_type) {}
};

class Point : public ShapeT<Point> {
public:
    NiPoint3 Position;
};

class Sphere : public ShapeT<Sphere> {
public:
    NiPoint3 Center;
    float fRadius;
};

class AABB : public ShapeT<AABB> {
public:
    NiPoint3 Min;
    NiPoint3 Max;
};

class Capsule : public ShapeT<Capsule> {
public:
    LineSegment Segment;
    float fRadius;

    Capsule(const NiPoint3& arP1, const NiPoint3& arP2, float afRadius)
        : ShapeT<Capsule>(DAT_145a5cfb8), Segment(arP1, arP2), fRadius(afRadius) {}
};

class Cone : public ShapeT<Cone> {
public:
    NiPoint3 Apex;
    NiPoint3 Axis;
    float fAngleCos;
    float fAngleSin;
    float fLength;
};

class HalfSpace : public ShapeT<HalfSpace> {
public:
    NiPoint3 Normal;
    float fConstant;
    NiPoint3 PointOnPlane;
};

class __declspec(align(16)) Box : public ShapeT<Box> {
public:
    NiMatrix3 Orientation;
    NiPoint3 Center;
    NiPoint3 HalfExtents;
};

template <class T> class SweptShape;

namespace {
template <class T> struct SweptTypeID;
template <> struct SweptTypeID<Sphere> { static __forceinline uint32_t Get() { return DAT_145a5cfbc; } };
template <> struct SweptTypeID<Cone> { static __forceinline uint32_t Get() { return DAT_145a5cfc4; } };
template <> struct SweptTypeID<Box> { static __forceinline uint32_t Get() { return DAT_145a5cfd8; } };
template <> struct SweptTypeID<Capsule> { static __forceinline uint32_t Get() { return DAT_145a5cfdc; } };
template <> struct SweptTypeID<Point> { static __forceinline uint32_t Get() { return DAT_145a5cfe0; } };
template <> struct SweptTypeID<SweptShape<Cone> >;
template <> struct SweptTypeID<SweptShape<Box> >;
}  // namespace

template <class T>
class SweptShape : public ShapeT<SweptShape<T> > {
public:
    T mShape;
    NiPoint3 Translation;

    SweptShape(const T& arShape, const NiPoint3& arTrans)
        : ShapeT<SweptShape<T> >(SweptTypeID<T>::Get()), mShape(arShape), Translation(arTrans) {
        this->bMoved = false;
    }
};

namespace {
template <> struct SweptTypeID<SweptShape<Cone> > { static __forceinline uint32_t Get() { return DAT_145a5cff8; } };
template <> struct SweptTypeID<SweptShape<Box> > { static __forceinline uint32_t Get() { return DAT_145a5cfd4; } };
}  // namespace

class Parallelogram {
public:
    LineSegment Segment;
    NiPoint3 Translation;

    Parallelogram(const LineSegment& arSeg, const NiPoint3& arTrans)
        : Segment(arSeg), Translation(arTrans) {}
};

float CalculateDistanceSquared(const LineSegment& arSeg1, const LineSegment& arSeg2);
float CalculateDistanceSquared(const LineSegment& arSeg, const NiPoint3& arPt);
float CalculateDistanceSquared(const Parallelogram& arPara, const LineSegment& arSeg);

template <class S1, class S2>
bool CheckIntersection(const S1& arShape1, const S2& arShape2);

template <>
__forceinline bool CheckIntersection<Capsule, Capsule>(const Capsule& arC1, const Capsule& arC2) {
    float r = arC1.fRadius + arC2.fRadius;
    float distSq = CalculateDistanceSquared(arC1.Segment, arC2.Segment);
    if (distSq <= r * r) {
        return true;
    }
    return false;
}

template <>
__forceinline bool CheckIntersection<Capsule, Point>(const Capsule& arC1, const Point& arP2) {
    float r = arC1.fRadius;
    float distSq = CalculateDistanceSquared(arC1.Segment, arP2.Position);
    if (distSq <= r * r) {
        return true;
    }
    return false;
}

template <>
__forceinline bool CheckIntersection<Point, Capsule>(const Point& arP1, const Capsule& arC2) {
    float r = arC2.fRadius;
    float distSq = CalculateDistanceSquared(arC2.Segment, arP1.Position);
    if (distSq <= r * r) {
        return true;
    }
    return false;
}

template <>
__forceinline bool CheckIntersection<Sphere, Capsule>(const Sphere& arS1, const Capsule& arC2) {
    float r = arS1.fRadius + arC2.fRadius;
    float distSq = CalculateDistanceSquared(arC2.Segment, arS1.Center);
    if (distSq <= r * r) {
        return true;
    }
    return false;
}

template <>
__forceinline bool CheckIntersection<SweptShape<Sphere>, Capsule>(const SweptShape<Sphere>& arS1, const Capsule& arS2) {
    return CheckIntersection<Capsule, Capsule>(Capsule(arS1.mShape.Center, arS1.mShape.Center + arS1.Translation, arS1.mShape.fRadius), arS2);
}

template <>
__forceinline bool CheckIntersection<SweptShape<Sphere>, Point>(const SweptShape<Sphere>& arS1, const Point& arS2) {
    return CheckIntersection<Capsule, Point>(Capsule(arS1.mShape.Center, arS1.mShape.Center + arS1.Translation, arS1.mShape.fRadius), arS2);
}

template <class T1>
__forceinline bool CheckIntersectionSweptSphere2(const SweptShape<T1>& arS1, const Sphere& arS2) {
    return CheckIntersection<T1, Capsule>(arS1.mShape, Capsule(arS2.Center, arS2.Center + (-arS1.Translation), arS2.fRadius));
}

template <class S1, class S2>
struct CheckIntersectionDispatcher3 {
    static bool CheckIntersection(const S1& arShape1, const S2& arShape2);
};

template <class S1, class S2>
struct CheckIntersectionDispatcher {
    static bool CheckIntersection(const Shape& arShape1, const Shape& arShape2);
};

// src: PC_PDB_2019 0x1409b0650
template <>
bool CheckIntersectionDispatcher<SweptShape<Point>, SweptShape<Sphere> >::CheckIntersection(const Shape& arShape1, const Shape& arShape2) {
    const SweptShape<Point>& s1 = static_cast<const SweptShape<Point>&>(arShape1);
    const SweptShape<Sphere>& s2 = static_cast<const SweptShape<Sphere>&>(arShape2);
    if (arShape1.IsMoved() && arShape2.IsMoved()) {
        SweptShape<Point> rel(s1.mShape, s1.Translation - s2.Translation);
        return CheckIntersectionSweptSphere2(rel, s2.mShape);
    }
    return CheckIntersectionDispatcher3<SweptShape<Point>, SweptShape<Sphere> >::CheckIntersection(s1, s2);
}



}  // namespace CombatMathUtilities
}   // namespace f4m_1409b0650

// @f4 0x1409b07c0
namespace f4m_1409b07c0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_140968cd0();

void FUN_1409b07c0(void)
{
    FUN_140968cd0();
    return;
}
}   // namespace f4m_1409b07c0

// @f4 0x1409b07d0
namespace f4m_1409b07d0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_1409690b0();

void FUN_1409b07d0(void)
{
    FUN_1409690b0();
    return;
}
}   // namespace f4m_1409b07d0

// @f4 0x1409b07e0
namespace f4m_1409b07e0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_140969470();

void FUN_1409b07e0(void)
{
    FUN_140969470();
    return;
}
}   // namespace f4m_1409b07e0

// @f4 0x1409b07f0
namespace f4m_1409b07f0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_140969930();

void FUN_1409b07f0(void)
{
    FUN_140969930();
    return;
}
}   // namespace f4m_1409b07f0

// @f4 0x1409b0800
namespace f4m_1409b0800 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_140969cf0();

void FUN_1409b0800(void)
{
    FUN_140969cf0();
    return;
}
}   // namespace f4m_1409b0800

// @f4 0x1409b0810
namespace f4m_1409b0810 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_14096a0b0();

void FUN_1409b0810(void)
{
    FUN_14096a0b0();
    return;
}
}   // namespace f4m_1409b0810

// @f4 0x1409b0820
namespace f4m_1409b0820 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_14099fbf0();

void FUN_1409b0820(void)
{
    FUN_14099fbf0();
    return;
}
}   // namespace f4m_1409b0820

// @f4 0x1409b0830
namespace f4m_1409b0830 {
extern "C" uint32_t DAT_145a5cfb8;
extern "C" uint32_t DAT_145a5cfbc;
extern "C" uint32_t DAT_145a5cfc4;
extern "C" uint32_t DAT_145a5cfd4;
extern "C" uint32_t DAT_145a5cfd8;
extern "C" uint32_t DAT_145a5cfdc;
extern "C" uint32_t DAT_145a5cfe0;
extern "C" uint32_t DAT_145a5cff8;

class __declspec(align(16)) NiMatrix3 {
public:
    __m128 row[3];
};

class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(const NiPoint3& r) : x(r.x), y(r.y), z(r.z) {}
    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
    NiPoint3 operator+(const NiPoint3& rhs) const { return NiPoint3(x + rhs.x, y + rhs.y, z + rhs.z); }
    NiPoint3 operator-(const NiPoint3& rhs) const { return NiPoint3(x - rhs.x, y - rhs.y, z - rhs.z); }
    float SqrLength() const { return x * x + y * y + z * z; }
};

namespace CombatMathUtilities {

class LineSegment {
public:
    NiPoint3 Point;
    NiPoint3 Direction;
    float fLengthSquared;

    LineSegment() {}
    LineSegment(const LineSegment& r) : Point(r.Point), Direction(r.Direction), fLengthSquared(r.fLengthSquared) {}
    LineSegment(const NiPoint3& arP1, const NiPoint3& arP2)
        : Point(arP1), Direction(arP2 - arP1) {
        fLengthSquared = Direction.SqrLength();
    }
};

class Shape {
public:
    uint16_t usUnk00;
    uint8_t ucType;
    union {
        char cFlags;
        struct {
            bool bFlag0 : 1;
            bool bMoved : 1;
        };
    };

    Shape() {}
    explicit Shape(uint32_t a_type) : usUnk00(0), ucType(static_cast<uint8_t>(a_type)), cFlags(0) {}
    bool IsMoved() const { return ((static_cast<uint32_t>(cFlags) >> 1) & 1) != 0; }
};

template <class Derived>
class ShapeT : public Shape {
public:
    ShapeT() {}
    explicit ShapeT(uint32_t a_type) : Shape(a_type) {}
};

class Point : public ShapeT<Point> {
public:
    NiPoint3 Position;
};

class Sphere : public ShapeT<Sphere> {
public:
    NiPoint3 Center;
    float fRadius;
};

class AABB : public ShapeT<AABB> {
public:
    NiPoint3 Min;
    NiPoint3 Max;
};

class Capsule : public ShapeT<Capsule> {
public:
    LineSegment Segment;
    float fRadius;

    Capsule(const NiPoint3& arP1, const NiPoint3& arP2, float afRadius)
        : ShapeT<Capsule>(DAT_145a5cfb8), Segment(arP1, arP2), fRadius(afRadius) {}
};

class Cone : public ShapeT<Cone> {
public:
    NiPoint3 Apex;
    NiPoint3 Axis;
    float fAngleCos;
    float fAngleSin;
    float fLength;
};

class HalfSpace : public ShapeT<HalfSpace> {
public:
    NiPoint3 Normal;
    float fConstant;
    NiPoint3 PointOnPlane;
};

class __declspec(align(16)) Box : public ShapeT<Box> {
public:
    NiMatrix3 Orientation;
    NiPoint3 Center;
    NiPoint3 HalfExtents;
};

template <class T> class SweptShape;

namespace {
template <class T> struct SweptTypeID;
template <> struct SweptTypeID<Sphere> { static __forceinline uint32_t Get() { return DAT_145a5cfbc; } };
template <> struct SweptTypeID<Cone> { static __forceinline uint32_t Get() { return DAT_145a5cfc4; } };
template <> struct SweptTypeID<Box> { static __forceinline uint32_t Get() { return DAT_145a5cfd8; } };
template <> struct SweptTypeID<Capsule> { static __forceinline uint32_t Get() { return DAT_145a5cfdc; } };
template <> struct SweptTypeID<Point> { static __forceinline uint32_t Get() { return DAT_145a5cfe0; } };
template <> struct SweptTypeID<SweptShape<Cone> >;
template <> struct SweptTypeID<SweptShape<Box> >;
}  // namespace

template <class T>
class SweptShape : public ShapeT<SweptShape<T> > {
public:
    T mShape;
    NiPoint3 Translation;

    SweptShape(const T& arShape, const NiPoint3& arTrans)
        : ShapeT<SweptShape<T> >(SweptTypeID<T>::Get()), mShape(arShape), Translation(arTrans) {
        this->bMoved = false;
    }
};

namespace {
template <> struct SweptTypeID<SweptShape<Cone> > { static __forceinline uint32_t Get() { return DAT_145a5cff8; } };
template <> struct SweptTypeID<SweptShape<Box> > { static __forceinline uint32_t Get() { return DAT_145a5cfd4; } };
}  // namespace

class Parallelogram {
public:
    LineSegment Segment;
    NiPoint3 Translation;

    Parallelogram(const LineSegment& arSeg, const NiPoint3& arTrans)
        : Segment(arSeg), Translation(arTrans) {}
};

float CalculateDistanceSquared(const LineSegment& arSeg1, const LineSegment& arSeg2);
float CalculateDistanceSquared(const LineSegment& arSeg, const NiPoint3& arPt);
float CalculateDistanceSquared(const Parallelogram& arPara, const LineSegment& arSeg);

template <class S1, class S2>
bool CheckIntersection(const S1& arShape1, const S2& arShape2);

template <>
__forceinline bool CheckIntersection<Capsule, Capsule>(const Capsule& arC1, const Capsule& arC2) {
    float r = arC1.fRadius + arC2.fRadius;
    float distSq = CalculateDistanceSquared(arC1.Segment, arC2.Segment);
    if (distSq <= r * r) {
        return true;
    }
    return false;
}

template <>
__forceinline bool CheckIntersection<Capsule, Point>(const Capsule& arC1, const Point& arP2) {
    float r = arC1.fRadius;
    float distSq = CalculateDistanceSquared(arC1.Segment, arP2.Position);
    if (distSq <= r * r) {
        return true;
    }
    return false;
}

template <>
__forceinline bool CheckIntersection<Point, Capsule>(const Point& arP1, const Capsule& arC2) {
    float r = arC2.fRadius;
    float distSq = CalculateDistanceSquared(arC2.Segment, arP1.Position);
    if (distSq <= r * r) {
        return true;
    }
    return false;
}

template <>
__forceinline bool CheckIntersection<Sphere, Capsule>(const Sphere& arS1, const Capsule& arC2) {
    float r = arS1.fRadius + arC2.fRadius;
    float distSq = CalculateDistanceSquared(arC2.Segment, arS1.Center);
    if (distSq <= r * r) {
        return true;
    }
    return false;
}

template <>
__forceinline bool CheckIntersection<SweptShape<Sphere>, Capsule>(const SweptShape<Sphere>& arS1, const Capsule& arS2) {
    return CheckIntersection<Capsule, Capsule>(Capsule(arS1.mShape.Center, arS1.mShape.Center + arS1.Translation, arS1.mShape.fRadius), arS2);
}

template <>
__forceinline bool CheckIntersection<SweptShape<Sphere>, Point>(const SweptShape<Sphere>& arS1, const Point& arS2) {
    return CheckIntersection<Capsule, Point>(Capsule(arS1.mShape.Center, arS1.mShape.Center + arS1.Translation, arS1.mShape.fRadius), arS2);
}

template <class T1>
__forceinline bool CheckIntersectionSweptSphere2(const SweptShape<T1>& arS1, const Sphere& arS2) {
    return CheckIntersection<T1, Capsule>(arS1.mShape, Capsule(arS2.Center, arS2.Center + (-arS1.Translation), arS2.fRadius));
}

template <class S1, class S2>
struct CheckIntersectionDispatcher3 {
    static bool CheckIntersection(const S1& arShape1, const S2& arShape2);
};

template <class S1, class S2>
struct CheckIntersectionDispatcher {
    static bool CheckIntersection(const Shape& arShape1, const Shape& arShape2);
};

// src: PC_PDB_2019 0x1409b0830
template <>
bool CheckIntersectionDispatcher<SweptShape<Sphere>, SweptShape<Sphere> >::CheckIntersection(const Shape& arShape1, const Shape& arShape2) {
    const SweptShape<Sphere>& s1 = static_cast<const SweptShape<Sphere>&>(arShape1);
    const SweptShape<Sphere>& s2 = static_cast<const SweptShape<Sphere>&>(arShape2);
    if (arShape1.IsMoved() && arShape2.IsMoved()) {
        return CheckIntersectionSweptSphere2(SweptShape<Sphere>(s1.mShape, s1.Translation - s2.Translation), s2.mShape);
    }
    return CheckIntersectionDispatcher3<SweptShape<Sphere>, SweptShape<Sphere> >::CheckIntersection(s1, s2);
}



}  // namespace CombatMathUtilities
}   // namespace f4m_1409b0830

// @f4 0x1409b09b0
namespace f4m_1409b09b0 {
extern "C" uint8_t DAT_145a5cfbc;

struct _1409b09b0_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409b09b0_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    _1409b09b0_Vec3 pos;
};

struct _1409b09b0_InnerB {
    uint32_t u00;
    uint8_t pad04[40];
    _1409b09b0_Vec3 pos;
};

struct _1409b09b0_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409b09b0_InnerA inner;
};

struct _1409b09b0_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409b09b0_InnerB inner;
};

struct _1409b09b0_Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    _1409b09b0_Vec3 pos;
};

extern "C" uint64_t FUN_1409b0ef0(_1409b09b0_Query* q, const _1409b09b0_InnerB* bInner);
extern "C" uint64_t FUN_1409a32d0(const _1409b09b0_ShapeA* a, const _1409b09b0_ShapeB* b);

inline bool IsPairFlagSet_1409b09b0(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_1409b09b0(const _1409b09b0_ShapeA* a, const _1409b09b0_ShapeB* b) {
    if (IsPairFlagSet_1409b09b0(a->flags) && IsPairFlagSet_1409b09b0(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _1409b09b0_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409b09b0_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = DAT_145a5cfbc;
        q.u04 = a->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = a->inner.f10;
        q.f14 = a->inner.f14;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return FUN_1409b0ef0(&q, &b->inner);
    }
    return FUN_1409a32d0(a, b);
}
}   // namespace f4m_1409b09b0

// @f4 0x1409b0a70
namespace f4m_1409b0a70 {
extern "C" uint8_t DAT_145a5cfbc;

struct _1409b0a70_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409b0a70_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    _1409b0a70_Vec3 pos;
};

struct _1409b0a70_InnerB {
    uint32_t u00;
    uint8_t pad04[124];
    _1409b0a70_Vec3 pos;
};

struct _1409b0a70_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409b0a70_InnerA inner;
};

struct _1409b0a70_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    uint8_t pad04[12];
    _1409b0a70_InnerB inner;
};

struct _1409b0a70_Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    _1409b0a70_Vec3 pos;
};

extern "C" uint64_t FUN_1409b1010(_1409b0a70_Query* q, const _1409b0a70_InnerB* bInner);
extern "C" uint64_t FUN_1409a3380(const _1409b0a70_ShapeA* a, const _1409b0a70_ShapeB* b);

inline bool IsPairFlagSet_1409b0a70(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_1409b0a70(const _1409b0a70_ShapeA* a, const _1409b0a70_ShapeB* b) {
    if (IsPairFlagSet_1409b0a70(a->flags) && IsPairFlagSet_1409b0a70(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _1409b0a70_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409b0a70_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = DAT_145a5cfbc;
        q.u04 = a->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = a->inner.f10;
        q.f14 = a->inner.f14;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return FUN_1409b1010(&q, &b->inner);
    }
    return FUN_1409a3380(a, b);
}
}   // namespace f4m_1409b0a70

// @f4 0x1409b0b30
namespace f4m_1409b0b30 {
extern "C" uint8_t DAT_145a5cfbc;

struct _1409b0b30_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409b0b30_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    _1409b0b30_Vec3 pos;
};

struct _1409b0b30_InnerB {
    uint32_t u00;
    uint8_t pad04[48];
    _1409b0b30_Vec3 pos;
};

struct _1409b0b30_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409b0b30_InnerA inner;
};

struct _1409b0b30_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409b0b30_InnerB inner;
};

struct _1409b0b30_Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    _1409b0b30_Vec3 pos;
};

extern "C" uint64_t FUN_1409b1130(_1409b0b30_Query* q, const _1409b0b30_InnerB* bInner);
extern "C" uint64_t FUN_1409a3430(const _1409b0b30_ShapeA* a, const _1409b0b30_ShapeB* b);

inline bool IsPairFlagSet_1409b0b30(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_1409b0b30(const _1409b0b30_ShapeA* a, const _1409b0b30_ShapeB* b) {
    if (IsPairFlagSet_1409b0b30(a->flags) && IsPairFlagSet_1409b0b30(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _1409b0b30_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409b0b30_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = DAT_145a5cfbc;
        q.u04 = a->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = a->inner.f10;
        q.f14 = a->inner.f14;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return FUN_1409b1130(&q, &b->inner);
    }
    return FUN_1409a3430(a, b);
}
}   // namespace f4m_1409b0b30

// @f4 0x1409b0bf0
namespace f4m_1409b0bf0 {
extern "C" uint8_t DAT_145a5cfbc;

struct _1409b0bf0_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409b0bf0_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    _1409b0bf0_Vec3 pos;
};

struct _1409b0bf0_InnerB {
    uint32_t u00;
    uint8_t pad04[52];
    _1409b0bf0_Vec3 pos;
};

struct _1409b0bf0_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409b0bf0_InnerA inner;
};

struct _1409b0bf0_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409b0bf0_InnerB inner;
};

struct _1409b0bf0_Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    _1409b0bf0_Vec3 pos;
};

extern "C" uint64_t FUN_1409b1260(_1409b0bf0_Query* q, const _1409b0bf0_InnerB* bInner);
extern "C" uint64_t FUN_1409a34e0(const _1409b0bf0_ShapeA* a, const _1409b0bf0_ShapeB* b);

inline bool IsPairFlagSet_1409b0bf0(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_1409b0bf0(const _1409b0bf0_ShapeA* a, const _1409b0bf0_ShapeB* b) {
    if (IsPairFlagSet_1409b0bf0(a->flags) && IsPairFlagSet_1409b0bf0(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _1409b0bf0_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409b0bf0_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = DAT_145a5cfbc;
        q.u04 = a->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = a->inner.f10;
        q.f14 = a->inner.f14;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return FUN_1409b1260(&q, &b->inner);
    }
    return FUN_1409a34e0(a, b);
}
}   // namespace f4m_1409b0bf0

// @f4 0x1409b0cb0
namespace f4m_1409b0cb0 {
extern "C" uint8_t DAT_145a5cfbc;

struct _1409b0cb0_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409b0cb0_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    _1409b0cb0_Vec3 pos;
};

struct _1409b0cb0_InnerB {
    uint32_t u00;
    uint8_t pad04[44];
    _1409b0cb0_Vec3 pos;
};

struct _1409b0cb0_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409b0cb0_InnerA inner;
};

struct _1409b0cb0_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409b0cb0_InnerB inner;
};

struct _1409b0cb0_Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    _1409b0cb0_Vec3 pos;
};

extern "C" uint64_t FUN_1409b1380(_1409b0cb0_Query* q, const _1409b0cb0_InnerB* bInner);
extern "C" uint64_t FUN_1409a3590(const _1409b0cb0_ShapeA* a, const _1409b0cb0_ShapeB* b);

inline bool IsPairFlagSet_1409b0cb0(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_1409b0cb0(const _1409b0cb0_ShapeA* a, const _1409b0cb0_ShapeB* b) {
    if (IsPairFlagSet_1409b0cb0(a->flags) && IsPairFlagSet_1409b0cb0(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _1409b0cb0_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409b0cb0_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = DAT_145a5cfbc;
        q.u04 = a->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = a->inner.f10;
        q.f14 = a->inner.f14;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return FUN_1409b1380(&q, &b->inner);
    }
    return FUN_1409a3590(a, b);
}
}   // namespace f4m_1409b0cb0

// @f4 0x1409b0d70
namespace f4m_1409b0d70 {
extern "C" uint8_t DAT_145a5cfbc;

struct _1409b0d70_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409b0d70_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    _1409b0d70_Vec3 pos;
};

struct _1409b0d70_InnerB {
    uint32_t u00;
    uint8_t pad04[28];
    _1409b0d70_Vec3 pos;
};

struct _1409b0d70_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409b0d70_InnerA inner;
};

struct _1409b0d70_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409b0d70_InnerB inner;
};

struct _1409b0d70_Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    _1409b0d70_Vec3 pos;
};

extern "C" uint64_t FUN_1409b14a0(_1409b0d70_Query* q, const _1409b0d70_InnerB* bInner);
extern "C" uint64_t FUN_1409a3640(const _1409b0d70_ShapeA* a, const _1409b0d70_ShapeB* b);

inline bool IsPairFlagSet_1409b0d70(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_1409b0d70(const _1409b0d70_ShapeA* a, const _1409b0d70_ShapeB* b) {
    if (IsPairFlagSet_1409b0d70(a->flags) && IsPairFlagSet_1409b0d70(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _1409b0d70_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409b0d70_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = DAT_145a5cfbc;
        q.u04 = a->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = a->inner.f10;
        q.f14 = a->inner.f14;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return FUN_1409b14a0(&q, &b->inner);
    }
    return FUN_1409a3640(a, b);
}
}   // namespace f4m_1409b0d70

// @f4 0x1409b0e30
namespace f4m_1409b0e30 {
extern "C" uint8_t DAT_145a5cfbc;

struct _1409b0e30_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409b0e30_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    _1409b0e30_Vec3 pos;
};

struct _1409b0e30_InnerB {
    uint32_t u00;
    uint8_t pad04[32];
    _1409b0e30_Vec3 pos;
};

struct _1409b0e30_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409b0e30_InnerA inner;
};

struct _1409b0e30_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409b0e30_InnerB inner;
};

struct _1409b0e30_Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    _1409b0e30_Vec3 pos;
};

extern "C" uint64_t FUN_1409b0830(_1409b0e30_Query* q, const _1409b0e30_InnerB* bInner);
extern "C" uint64_t FUN_1409a36f0(const _1409b0e30_ShapeA* a, const _1409b0e30_ShapeB* b);

inline bool IsPairFlagSet_1409b0e30(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_1409b0e30(const _1409b0e30_ShapeA* a, const _1409b0e30_ShapeB* b) {
    if (IsPairFlagSet_1409b0e30(a->flags) && IsPairFlagSet_1409b0e30(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _1409b0e30_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409b0e30_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = DAT_145a5cfbc;
        q.u04 = a->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = a->inner.f10;
        q.f14 = a->inner.f14;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return FUN_1409b0830(&q, &b->inner);
    }
    return FUN_1409a36f0(a, b);
}
}   // namespace f4m_1409b0e30

// @f4 0x1409b0ef0
namespace f4m_1409b0ef0 {
extern "C" uint32_t DAT_145a5cfb8;
extern "C" uint32_t DAT_145a5cfbc;
extern "C" uint32_t DAT_145a5cfc4;
extern "C" uint32_t DAT_145a5cfd4;
extern "C" uint32_t DAT_145a5cfd8;
extern "C" uint32_t DAT_145a5cfdc;
extern "C" uint32_t DAT_145a5cfe0;
extern "C" uint32_t DAT_145a5cff8;

class __declspec(align(16)) NiMatrix3 {
public:
    __m128 row[3];
};

class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(const NiPoint3& r) : x(r.x), y(r.y), z(r.z) {}
    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
    NiPoint3 operator+(const NiPoint3& rhs) const { return NiPoint3(x + rhs.x, y + rhs.y, z + rhs.z); }
    NiPoint3 operator-(const NiPoint3& rhs) const { return NiPoint3(x - rhs.x, y - rhs.y, z - rhs.z); }
    float SqrLength() const { return x * x + y * y + z * z; }
};

namespace CombatMathUtilities {

class LineSegment {
public:
    NiPoint3 Point;
    NiPoint3 Direction;
    float fLengthSquared;

    LineSegment() {}
    LineSegment(const LineSegment& r) : Point(r.Point), Direction(r.Direction), fLengthSquared(r.fLengthSquared) {}
    LineSegment(const NiPoint3& arP1, const NiPoint3& arP2)
        : Point(arP1), Direction(arP2 - arP1) {
        fLengthSquared = Direction.SqrLength();
    }
};

class Shape {
public:
    uint16_t usUnk00;
    uint8_t ucType;
    union {
        char cFlags;
        struct {
            bool bFlag0 : 1;
            bool bMoved : 1;
        };
    };

    Shape() {}
    explicit Shape(uint32_t a_type) : usUnk00(0), ucType(static_cast<uint8_t>(a_type)), cFlags(0) {}
    bool IsMoved() const { return ((static_cast<uint32_t>(cFlags) >> 1) & 1) != 0; }
};

template <class Derived>
class ShapeT : public Shape {
public:
    ShapeT() {}
    explicit ShapeT(uint32_t a_type) : Shape(a_type) {}
};

class Point : public ShapeT<Point> {
public:
    NiPoint3 Position;
};

class Sphere : public ShapeT<Sphere> {
public:
    NiPoint3 Center;
    float fRadius;
};

class AABB : public ShapeT<AABB> {
public:
    NiPoint3 Min;
    NiPoint3 Max;
};

class Capsule : public ShapeT<Capsule> {
public:
    LineSegment Segment;
    float fRadius;

    Capsule(const NiPoint3& arP1, const NiPoint3& arP2, float afRadius)
        : ShapeT<Capsule>(DAT_145a5cfb8), Segment(arP1, arP2), fRadius(afRadius) {}
};

class Cone : public ShapeT<Cone> {
public:
    NiPoint3 Apex;
    NiPoint3 Axis;
    float fAngleCos;
    float fAngleSin;
    float fLength;
};

class HalfSpace : public ShapeT<HalfSpace> {
public:
    NiPoint3 Normal;
    float fConstant;
    NiPoint3 PointOnPlane;
};

class __declspec(align(16)) Box : public ShapeT<Box> {
public:
    NiMatrix3 Orientation;
    NiPoint3 Center;
    NiPoint3 HalfExtents;
};

template <class T> class SweptShape;

namespace {
template <class T> struct SweptTypeID;
template <> struct SweptTypeID<Sphere> { static __forceinline uint32_t Get() { return DAT_145a5cfbc; } };
template <> struct SweptTypeID<Cone> { static __forceinline uint32_t Get() { return DAT_145a5cfc4; } };
template <> struct SweptTypeID<Box> { static __forceinline uint32_t Get() { return DAT_145a5cfd8; } };
template <> struct SweptTypeID<Capsule> { static __forceinline uint32_t Get() { return DAT_145a5cfdc; } };
template <> struct SweptTypeID<Point> { static __forceinline uint32_t Get() { return DAT_145a5cfe0; } };
template <> struct SweptTypeID<SweptShape<Cone> >;
template <> struct SweptTypeID<SweptShape<Box> >;
}  // namespace

template <class T>
class SweptShape : public ShapeT<SweptShape<T> > {
public:
    T mShape;
    NiPoint3 Translation;

    SweptShape(const T& arShape, const NiPoint3& arTrans)
        : ShapeT<SweptShape<T> >(SweptTypeID<T>::Get()), mShape(arShape), Translation(arTrans) {
        this->bMoved = false;
    }
};

namespace {
template <> struct SweptTypeID<SweptShape<Cone> > { static __forceinline uint32_t Get() { return DAT_145a5cff8; } };
template <> struct SweptTypeID<SweptShape<Box> > { static __forceinline uint32_t Get() { return DAT_145a5cfd4; } };
}  // namespace

class Parallelogram {
public:
    LineSegment Segment;
    NiPoint3 Translation;

    Parallelogram(const LineSegment& arSeg, const NiPoint3& arTrans)
        : Segment(arSeg), Translation(arTrans) {}
};

float CalculateDistanceSquared(const LineSegment& arSeg1, const LineSegment& arSeg2);
float CalculateDistanceSquared(const LineSegment& arSeg, const NiPoint3& arPt);
float CalculateDistanceSquared(const Parallelogram& arPara, const LineSegment& arSeg);

template <class S1, class S2>
bool CheckIntersection(const S1& arShape1, const S2& arShape2);

template <>
__forceinline bool CheckIntersection<Capsule, Capsule>(const Capsule& arC1, const Capsule& arC2) {
    float r = arC1.fRadius + arC2.fRadius;
    return r * r >= CalculateDistanceSquared(arC1.Segment, arC2.Segment);
}

template <>
__forceinline bool CheckIntersection<Capsule, Point>(const Capsule& arC1, const Point& arP2) {
    return arC1.fRadius * arC1.fRadius >= CalculateDistanceSquared(arC1.Segment, arP2.Position);
}

template <>
__forceinline bool CheckIntersection<Point, Capsule>(const Point& arP1, const Capsule& arC2) {
    return arC2.fRadius * arC2.fRadius >= CalculateDistanceSquared(arC2.Segment, arP1.Position);
}

template <>
__forceinline bool CheckIntersection<Sphere, Capsule>(const Sphere& arS1, const Capsule& arC2) {
    float r = arS1.fRadius + arC2.fRadius;
    return r * r >= CalculateDistanceSquared(arC2.Segment, arS1.Center);
}

template <>
__forceinline bool CheckIntersection<SweptShape<Sphere>, AABB>(const SweptShape<Sphere>& arS1, const AABB& arS2) {
    Capsule cap(arS1.mShape.Center, arS1.mShape.Center + arS1.Translation, arS1.mShape.fRadius);
    return CheckIntersection<Capsule, AABB>(cap, arS2);
}

template <>
__forceinline bool CheckIntersection<SweptShape<Sphere>, Cone>(const SweptShape<Sphere>& arS1, const Cone& arS2) {
    Capsule cap(arS1.mShape.Center, arS1.mShape.Center + arS1.Translation, arS1.mShape.fRadius);
    return CheckIntersection<Capsule, Cone>(cap, arS2);
}

template <>
__forceinline bool CheckIntersection<SweptShape<Sphere>, HalfSpace>(const SweptShape<Sphere>& arS1, const HalfSpace& arS2) {
    Capsule cap(arS1.mShape.Center, arS1.mShape.Center + arS1.Translation, arS1.mShape.fRadius);
    return CheckIntersection<Capsule, HalfSpace>(cap, arS2);
}

template <>
__forceinline bool CheckIntersection<SweptShape<Sphere>, Capsule>(const SweptShape<Sphere>& arS1, const Capsule& arS2) {
    Capsule cap(arS1.mShape.Center, arS1.mShape.Center + arS1.Translation, arS1.mShape.fRadius);
    return CheckIntersection<Capsule, Capsule>(cap, arS2);
}

template <>
__forceinline bool CheckIntersection<SweptShape<Sphere>, Point>(const SweptShape<Sphere>& arS1, const Point& arS2) {
    Capsule cap(arS1.mShape.Center, arS1.mShape.Center + arS1.Translation, arS1.mShape.fRadius);
    return CheckIntersection<Capsule, Point>(cap, arS2);
}

template <>
__forceinline bool CheckIntersection<SweptShape<Capsule>, Capsule>(const SweptShape<Capsule>& arS1, const Capsule& arS2) {
    Parallelogram para(arS1.mShape.Segment, arS1.Translation);
    float distSq = CalculateDistanceSquared(para, arS2.Segment);
    float r = arS1.mShape.fRadius + arS2.fRadius;
    return r * r >= distSq;
}

template <class S1, class S2>
struct CheckIntersectionDispatcher3 {
    static bool CheckIntersection(const S1& arShape1, const S2& arShape2);
};

template <class S1, class S2>
struct CheckIntersectionDispatcher {
    static bool CheckIntersection(const Shape& arShape1, const Shape& arShape2);
};

// src: PC_PDB_2019 0x1409b0ef0
template <>
bool CheckIntersectionDispatcher<SweptShape<Sphere>, SweptShape<AABB> >::CheckIntersection(const Shape& arShape1, const Shape& arShape2) {
    const SweptShape<Sphere>& s1 = static_cast<const SweptShape<Sphere>&>(arShape1);
    const SweptShape<AABB>& s2 = static_cast<const SweptShape<AABB>&>(arShape2);
    if (arShape1.IsMoved() && arShape2.IsMoved()) {
        SweptShape<Sphere> rel(s1.mShape, s1.Translation - s2.Translation);
        return CombatMathUtilities::CheckIntersection<SweptShape<Sphere>, AABB>(rel, s2.mShape);
    }
    return CheckIntersectionDispatcher3<SweptShape<Sphere>, SweptShape<AABB> >::CheckIntersection(s1, s2);
}

}  // namespace CombatMathUtilities
}   // namespace f4m_1409b0ef0
