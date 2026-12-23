// src/f4staging/f4blk_140990000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>

// @f4 0x140991010
namespace f4m_140991010 {
extern "C" uint8_t DAT_145a5cffc;

struct _140991010_Vec3 {
    float x;
    float y;
    float z;
};

struct _140991010_InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    float f2c;
    _140991010_Vec3 pos;
};

struct _140991010_InnerB {
    uint32_t u00;
    uint8_t pad04[44];
    _140991010_Vec3 pos;
};

struct _140991010_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _140991010_InnerA inner;
};

struct _140991010_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _140991010_InnerB inner;
};

struct _140991010_Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    float f2c;
    _140991010_Vec3 pos;
};

extern "C" uint64_t FUN_140991710(_140991010_Query* q, const _140991010_InnerB* bInner);
extern "C" uint64_t FUN_1408cf520(const _140991010_ShapeA* a, const _140991010_ShapeB* b);

inline bool IsPairFlagSet_140991010(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_140991010(const _140991010_ShapeA* a, const _140991010_ShapeB* b) {
    if (IsPairFlagSet_140991010(a->flags) && IsPairFlagSet_140991010(b->flags)) {
        float f0c = a->inner.f0c;
        float f10 = a->inner.f10;
        _140991010_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _140991010_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = DAT_145a5cffc;
        q.u04 = a->inner.u04;
        q.u08 = a->inner.u08;
        q.f0c = f0c;
        q.f10 = f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.f24 = a->inner.f24;
        q.f28 = a->inner.f28;
        q.f2c = a->inner.f2c;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return FUN_140991710(&q, &b->inner);
    }
    return FUN_1408cf520(a, b);
}
}   // namespace f4m_140991010

// @f4 0x140991110
namespace f4m_140991110 {
extern "C" uint8_t DAT_145a5cffc;

struct _140991110_Vec3 {
    float x;
    float y;
    float z;
};

struct _140991110_InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    float f2c;
    _140991110_Vec3 pos;
};

struct _140991110_InnerB {
    uint32_t u00;
    uint8_t pad04[28];
    _140991110_Vec3 pos;
};

struct _140991110_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _140991110_InnerA inner;
};

struct _140991110_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _140991110_InnerB inner;
};

struct _140991110_Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    float f2c;
    _140991110_Vec3 pos;
};

extern "C" uint64_t FUN_140991810(_140991110_Query* q, const _140991110_InnerB* bInner);
extern "C" uint64_t FUN_1408cf890(const _140991110_ShapeA* a, const _140991110_ShapeB* b);

inline bool IsPairFlagSet_140991110(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_140991110(const _140991110_ShapeA* a, const _140991110_ShapeB* b) {
    if (IsPairFlagSet_140991110(a->flags) && IsPairFlagSet_140991110(b->flags)) {
        float f0c = a->inner.f0c;
        float f10 = a->inner.f10;
        _140991110_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _140991110_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = DAT_145a5cffc;
        q.u04 = a->inner.u04;
        q.u08 = a->inner.u08;
        q.f0c = f0c;
        q.f10 = f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.f24 = a->inner.f24;
        q.f28 = a->inner.f28;
        q.f2c = a->inner.f2c;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return FUN_140991810(&q, &b->inner);
    }
    return FUN_1408cf890(a, b);
}
}   // namespace f4m_140991110

// @f4 0x140991210
namespace f4m_140991210 {
extern "C" uint8_t DAT_145a5cffc;

struct _140991210_Vec3 {
    float x;
    float y;
    float z;
};

struct _140991210_InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    float f2c;
    _140991210_Vec3 pos;
};

struct _140991210_InnerB {
    uint32_t u00;
    uint8_t pad04[32];
    _140991210_Vec3 pos;
};

struct _140991210_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _140991210_InnerA inner;
};

struct _140991210_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _140991210_InnerB inner;
};

struct _140991210_Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    float f2c;
    _140991210_Vec3 pos;
};

extern "C" uint64_t FUN_140991910(_140991210_Query* q, const _140991210_InnerB* bInner);
extern "C" uint64_t FUN_1408cfc00(const _140991210_ShapeA* a, const _140991210_ShapeB* b);

inline bool IsPairFlagSet_140991210(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_140991210(const _140991210_ShapeA* a, const _140991210_ShapeB* b) {
    if (IsPairFlagSet_140991210(a->flags) && IsPairFlagSet_140991210(b->flags)) {
        float f0c = a->inner.f0c;
        float f10 = a->inner.f10;
        _140991210_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _140991210_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = DAT_145a5cffc;
        q.u04 = a->inner.u04;
        q.u08 = a->inner.u08;
        q.f0c = f0c;
        q.f10 = f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.f24 = a->inner.f24;
        q.f28 = a->inner.f28;
        q.f2c = a->inner.f2c;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return FUN_140991910(&q, &b->inner);
    }
    return FUN_1408cfc00(a, b);
}
}   // namespace f4m_140991210

// @f4 0x140991310
namespace f4m_140991310 {
extern "C" uint8_t DAT_145a5cffc;

struct _140991310_Vec3 {
    float x;
    float y;
    float z;
};

struct _140991310_InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    float f2c;
    _140991310_Vec3 pos;
};

struct _140991310_InnerB {
    uint32_t u00;
    uint8_t pad04[24];
    _140991310_Vec3 pos;
};

struct _140991310_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _140991310_InnerA inner;
};

struct _140991310_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _140991310_InnerB inner;
};

struct _140991310_Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    float f2c;
    _140991310_Vec3 pos;
};

extern "C" uint64_t FUN_1408d1410(_140991310_Query* q, const _140991310_InnerB* bInner);
extern "C" uint64_t FUN_1408cff70(const _140991310_ShapeA* a, const _140991310_ShapeB* b);

inline bool IsPairFlagSet_140991310(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_140991310(const _140991310_ShapeA* a, const _140991310_ShapeB* b) {
    if (IsPairFlagSet_140991310(a->flags) && IsPairFlagSet_140991310(b->flags)) {
        float f0c = a->inner.f0c;
        float f10 = a->inner.f10;
        _140991310_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _140991310_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = DAT_145a5cffc;
        q.u04 = a->inner.u04;
        q.u08 = a->inner.u08;
        q.f0c = f0c;
        q.f10 = f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.f24 = a->inner.f24;
        q.f28 = a->inner.f28;
        q.f2c = a->inner.f2c;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return FUN_1408d1410(&q, &b->inner);
    }
    return FUN_1408cff70(a, b);
}
}   // namespace f4m_140991310

// @f4 0x140991410
namespace f4m_140991410 {
extern "C" uint8_t DAT_145a5cffc;

struct _140991410_Vec3 {
    float x;
    float y;
    float z;
};

struct _140991410_InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    float f2c;
    _140991410_Vec3 pos;
};

struct _140991410_InnerB {
    uint32_t u00;
    uint8_t pad04[92];
    _140991410_Vec3 pos;
};

struct _140991410_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _140991410_InnerA inner;
};

struct _140991410_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    uint8_t pad04[12];
    _140991410_InnerB inner;
};

struct _140991410_Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    float f2c;
    _140991410_Vec3 pos;
};

extern "C" uint64_t FUN_1408d1780(_140991410_Query* q, const _140991410_InnerB* bInner);
extern "C" uint64_t FUN_1408d02e0(const _140991410_ShapeA* a, const _140991410_ShapeB* b);

inline bool IsPairFlagSet_140991410(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_140991410(const _140991410_ShapeA* a, const _140991410_ShapeB* b) {
    if (IsPairFlagSet_140991410(a->flags) && IsPairFlagSet_140991410(b->flags)) {
        float f0c = a->inner.f0c;
        float f10 = a->inner.f10;
        _140991410_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _140991410_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = DAT_145a5cffc;
        q.u04 = a->inner.u04;
        q.u08 = a->inner.u08;
        q.f0c = f0c;
        q.f10 = f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.f24 = a->inner.f24;
        q.f28 = a->inner.f28;
        q.f2c = a->inner.f2c;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return FUN_1408d1780(&q, &b->inner);
    }
    return FUN_1408d02e0(a, b);
}
}   // namespace f4m_140991410

// @f4 0x140991510
namespace f4m_140991510 {
extern "C" uint8_t DAT_145a5cffc;

struct _140991510_Vec3 {
    float x;
    float y;
    float z;
};

struct _140991510_InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    float f2c;
    _140991510_Vec3 pos;
};

struct _140991510_InnerB {
    uint32_t u00;
    uint8_t pad04[32];
    _140991510_Vec3 pos;
};

struct _140991510_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _140991510_InnerA inner;
};

struct _140991510_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _140991510_InnerB inner;
};

struct _140991510_Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    float f2c;
    _140991510_Vec3 pos;
};

extern "C" uint64_t FUN_1408d1af0(_140991510_Query* q, const _140991510_InnerB* bInner);
extern "C" uint64_t FUN_1408d0650(const _140991510_ShapeA* a, const _140991510_ShapeB* b);

inline bool IsPairFlagSet_140991510(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_140991510(const _140991510_ShapeA* a, const _140991510_ShapeB* b) {
    if (IsPairFlagSet_140991510(a->flags) && IsPairFlagSet_140991510(b->flags)) {
        float f0c = a->inner.f0c;
        float f10 = a->inner.f10;
        _140991510_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _140991510_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = DAT_145a5cffc;
        q.u04 = a->inner.u04;
        q.u08 = a->inner.u08;
        q.f0c = f0c;
        q.f10 = f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.f24 = a->inner.f24;
        q.f28 = a->inner.f28;
        q.f2c = a->inner.f2c;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return FUN_1408d1af0(&q, &b->inner);
    }
    return FUN_1408d0650(a, b);
}
}   // namespace f4m_140991510

// @f4 0x140991610
namespace f4m_140991610 {
extern "C" uint8_t DAT_145a5cffc;

struct _140991610_Vec3 {
    float x;
    float y;
    float z;
};

struct _140991610_InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    float f2c;
    _140991610_Vec3 pos;
};

struct _140991610_InnerB {
    uint32_t u00;
    uint8_t pad04[36];
    _140991610_Vec3 pos;
};

struct _140991610_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _140991610_InnerA inner;
};

struct _140991610_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _140991610_InnerB inner;
};

struct _140991610_Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    float f2c;
    _140991610_Vec3 pos;
};

extern "C" uint64_t FUN_1408d1e60(_140991610_Query* q, const _140991610_InnerB* bInner);
extern "C" uint64_t FUN_1408d09c0(const _140991610_ShapeA* a, const _140991610_ShapeB* b);

inline bool IsPairFlagSet_140991610(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_140991610(const _140991610_ShapeA* a, const _140991610_ShapeB* b) {
    if (IsPairFlagSet_140991610(a->flags) && IsPairFlagSet_140991610(b->flags)) {
        float f0c = a->inner.f0c;
        float f10 = a->inner.f10;
        _140991610_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _140991610_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = DAT_145a5cffc;
        q.u04 = a->inner.u04;
        q.u08 = a->inner.u08;
        q.f0c = f0c;
        q.f10 = f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.f24 = a->inner.f24;
        q.f28 = a->inner.f28;
        q.f2c = a->inner.f2c;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return FUN_1408d1e60(&q, &b->inner);
    }
    return FUN_1408d09c0(a, b);
}
}   // namespace f4m_140991610

// @f4 0x140991710
namespace f4m_140991710 {
extern "C" uint8_t DAT_145a5cffc;

struct _140991710_Vec3 {
    float x;
    float y;
    float z;
};

struct _140991710_InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    float f2c;
    _140991710_Vec3 pos;
};

struct _140991710_InnerB {
    uint32_t u00;
    uint8_t pad04[28];
    _140991710_Vec3 pos;
};

struct _140991710_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _140991710_InnerA inner;
};

struct _140991710_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _140991710_InnerB inner;
};

struct _140991710_Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    float f2c;
    _140991710_Vec3 pos;
};

extern "C" uint64_t FUN_1408d21d0(_140991710_Query* q, const _140991710_InnerB* bInner);
extern "C" uint64_t FUN_1408d0d30(const _140991710_ShapeA* a, const _140991710_ShapeB* b);

inline bool IsPairFlagSet_140991710(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_140991710(const _140991710_ShapeA* a, const _140991710_ShapeB* b) {
    if (IsPairFlagSet_140991710(a->flags) && IsPairFlagSet_140991710(b->flags)) {
        float f0c = a->inner.f0c;
        float f10 = a->inner.f10;
        _140991710_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _140991710_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = DAT_145a5cffc;
        q.u04 = a->inner.u04;
        q.u08 = a->inner.u08;
        q.f0c = f0c;
        q.f10 = f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.f24 = a->inner.f24;
        q.f28 = a->inner.f28;
        q.f2c = a->inner.f2c;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return FUN_1408d21d0(&q, &b->inner);
    }
    return FUN_1408d0d30(a, b);
}
}   // namespace f4m_140991710

// @f4 0x140991810
namespace f4m_140991810 {
extern "C" uint8_t DAT_145a5cffc;

struct _140991810_Vec3 {
    float x;
    float y;
    float z;
};

struct _140991810_InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    float f2c;
    _140991810_Vec3 pos;
};

struct _140991810_InnerB {
    uint32_t u00;
    uint8_t pad04[12];
    _140991810_Vec3 pos;
};

struct _140991810_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _140991810_InnerA inner;
};

struct _140991810_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _140991810_InnerB inner;
};

struct _140991810_Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    float f2c;
    _140991810_Vec3 pos;
};

extern "C" uint64_t FUN_1408d2540(_140991810_Query* q, const _140991810_InnerB* bInner);
extern "C" uint64_t FUN_1408d10a0(const _140991810_ShapeA* a, const _140991810_ShapeB* b);

inline bool IsPairFlagSet_140991810(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_140991810(const _140991810_ShapeA* a, const _140991810_ShapeB* b) {
    if (IsPairFlagSet_140991810(a->flags) && IsPairFlagSet_140991810(b->flags)) {
        float f0c = a->inner.f0c;
        float f10 = a->inner.f10;
        _140991810_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _140991810_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = DAT_145a5cffc;
        q.u04 = a->inner.u04;
        q.u08 = a->inner.u08;
        q.f0c = f0c;
        q.f10 = f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.f24 = a->inner.f24;
        q.f28 = a->inner.f28;
        q.f2c = a->inner.f2c;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return FUN_1408d2540(&q, &b->inner);
    }
    return FUN_1408d10a0(a, b);
}
}   // namespace f4m_140991810

// @f4 0x140991910
namespace f4m_140991910 {
extern "C" uint8_t DAT_145a5cffc;

struct _140991910_Vec3 {
    float x;
    float y;
    float z;
};

struct _140991910_InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    float f2c;
    _140991910_Vec3 pos;
};

struct _140991910_InnerB {
    uint32_t u00;
    uint8_t pad04[16];
    _140991910_Vec3 pos;
};

struct _140991910_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _140991910_InnerA inner;
};

struct _140991910_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _140991910_InnerB inner;
};

struct _140991910_Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    float f2c;
    _140991910_Vec3 pos;
};

extern "C" uint64_t FUN_140989c70(_140991910_Query* q, const _140991910_InnerB* bInner);
extern "C" uint64_t FUN_14098d410(const _140991910_ShapeA* a, const _140991910_ShapeB* b);

inline bool IsPairFlagSet_140991910(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_140991910(const _140991910_ShapeA* a, const _140991910_ShapeB* b) {
    if (IsPairFlagSet_140991910(a->flags) && IsPairFlagSet_140991910(b->flags)) {
        float f0c = a->inner.f0c;
        float f10 = a->inner.f10;
        _140991910_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _140991910_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = DAT_145a5cffc;
        q.u04 = a->inner.u04;
        q.u08 = a->inner.u08;
        q.f0c = f0c;
        q.f10 = f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.f24 = a->inner.f24;
        q.f28 = a->inner.f28;
        q.f2c = a->inner.f2c;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return FUN_140989c70(&q, &b->inner);
    }
    return FUN_14098d410(a, b);
}
}   // namespace f4m_140991910

// @f4 0x140991a10
namespace f4m_140991a10 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_1408d1410();

void FUN_140991a10(void)
{
    FUN_1408d1410();
    return;
}
}   // namespace f4m_140991a10

// @f4 0x140991a20
namespace f4m_140991a20 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_1408d1780();

void FUN_140991a20(void)
{
    FUN_1408d1780();
    return;
}
}   // namespace f4m_140991a20

// @f4 0x140991a30
namespace f4m_140991a30 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_1408d1af0();

void FUN_140991a30(void)
{
    FUN_1408d1af0();
    return;
}
}   // namespace f4m_140991a30

// @f4 0x140991a40
namespace f4m_140991a40 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_1408d1e60();

void FUN_140991a40(void)
{
    FUN_1408d1e60();
    return;
}
}   // namespace f4m_140991a40

// @f4 0x140991a50
namespace f4m_140991a50 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_1408d21d0();

void FUN_140991a50(void)
{
    FUN_1408d21d0();
    return;
}
}   // namespace f4m_140991a50

// @f4 0x140991a60
namespace f4m_140991a60 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_1408d2540();

void FUN_140991a60(void)
{
    FUN_1408d2540();
    return;
}
}   // namespace f4m_140991a60

// @f4 0x140991a70
namespace f4m_140991a70 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_140989c70();

void FUN_140991a70(void)
{
    FUN_140989c70();
    return;
}
}   // namespace f4m_140991a70

// @f4 0x140991a80
namespace f4m_140991a80 {
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
    NiPoint3(const NiPoint3& p) : x(p.x), y(p.y), z(p.z) {}
    NiPoint3 operator-(const NiPoint3& p) const { return NiPoint3(x - p.x, y - p.y, z - p.z); }
};

struct NiMatrix3 {
    __m128 rows[3];
    NiMatrix3(const NiMatrix3& m) {
        rows[0] = m.rows[0];
        rows[1] = m.rows[1];
        rows[2] = m.rows[2];
    }
};

extern unsigned char DAT_145a5cfd4;

namespace CombatMathUtilities {
struct ShapeFlags {
    unsigned char flag0 : 1;
    unsigned char moving : 1;
    unsigned char remaining : 6;

    ShapeFlags() : flag0(0), moving(0), remaining(0) {}
};
static_assert(sizeof(ShapeFlags) == 1, "Shape flags occupy one byte");

class Shape {
public:
    unsigned short index;
    unsigned char type;
    ShapeFlags flags;

    Shape(unsigned char shapeType) : index(0), type(shapeType), flags() {}
    bool HasFlag(unsigned bit) const {
        const char packed = *reinterpret_cast<const char*>(&flags);
        return ((static_cast<unsigned>(packed) >> bit) & 1) != 0;
    }
    void SetMoving(bool enabled) { flags.moving = enabled; }
};

class Box : public Shape {
public:
    NiMatrix3 Orientation;
    NiPoint3 Center, HalfExtents;
};

template<class T> class SweptShape : public Shape {
public:
    T shape;
    NiPoint3 sweep;
    SweptShape(const T& shape, const NiPoint3& sweep, bool abMoving = false);
};

template<>
inline SweptShape<SweptShape<Box> >::SweptShape(
    const SweptShape<Box>& baseShape, const NiPoint3& translation, bool abMoving)
    : Shape(DAT_145a5cfd4), shape(baseShape), sweep(translation)
{
    SetMoving(abMoving);
}

template<class S1, class S2> class CalculateDistanceDispatcher {
public:
    static float CalculateDistance(const Shape& arShape1, const Shape& arShape2);
};
typedef SweptShape<SweptShape<Box> > SweptBox2;
}

extern float FUN_140992500(const CombatMathUtilities::Shape&, const CombatMathUtilities::Shape&);
extern float FUN_1408d2a70(const CombatMathUtilities::SweptBox2&, const CombatMathUtilities::SweptBox2&);

namespace CombatMathUtilities {
template<>
// src: PC_PDB_2019 0x140991a80
float CalculateDistanceDispatcher<SweptBox2, SweptBox2>::CalculateDistance(const Shape& arShape1, const Shape& arShape2)
{
    const SweptBox2& first = static_cast<const SweptBox2&>(arShape1);
    const SweptBox2& second = static_cast<const SweptBox2&>(arShape2);
    if (first.HasFlag(1) && second.HasFlag(1)) {
        SweptBox2 relative(first.shape, first.sweep - second.sweep);
        return FUN_140992500(relative, second.shape);
    }
    return FUN_1408d2a70(first, second);
}
}
}   // namespace f4m_140991a80

// @f4 0x140991bd0
namespace f4m_140991bd0 {
struct NiPoint3
{
	float x;
	float y;
	float z;

	NiPoint3() {}
	NiPoint3(float a_x, float a_y, float a_z) : x(a_x), y(a_y), z(a_z) {}
	NiPoint3 operator+(const NiPoint3& a_other) const { return NiPoint3(x + a_other.x, y + a_other.y, z + a_other.z); }
	NiPoint3 operator-(const NiPoint3& a_other) const { return NiPoint3(x - a_other.x, y - a_other.y, z - a_other.z); }
	float SqrLength() const { return x * x + y * y + z * z; }
};

// A global setting byte that every new query shape of this kind takes as its flag.
extern unsigned char DAT_145a5cfd4;

// The flag bits of a query shape (bit 1: active).
struct QueryFlags
{
	union
	{
		char m_bits;
		struct
		{
			bool m_bit0 : 1;
			bool m_active : 1;
			bool m_bit2 : 1;
			bool m_bit3 : 1;
			bool m_bit4 : 1;
			bool m_bit5 : 1;
			bool m_bit6 : 1;
			bool m_bit7 : 1;
		};
	};

	QueryFlags()
	{
		m_bit0 = false;
		m_active = false;
		m_bit2 = false;
		m_bit3 = false;
		m_bit4 = false;
		m_bit5 = false;
		m_bit6 = false;
		m_bit7 = false;
	}

	bool IsActive() const { return (((unsigned int)m_bits >> 1) & 1) != 0; }
};

// The header of a query shape with its position at +0x90: kind, a flag from its global setting and the flag bits
// (all clear when made).
struct QueryHeader90
{
	unsigned short m_kind;  // 00
	unsigned char m_flag;   // 02
	QueryFlags m_flags;     // 03

	QueryHeader90() : m_kind(0), m_flag(DAT_145a5cfd4), m_flags() {}
};

// A query shape with three __m128 rows at +0x30 and its position at +0x90.
__declspec(align(16)) struct QueryShape90 : QueryHeader90
{
	int m_unk04;             // 04
	int m_unk08;             // 08
	int m_unk0C;             // 0C
	int m_value10;           // 10
	int m_unk14;             // 14
	int m_unk18;             // 18
	int m_unk1C;             // 1C
	int m_value20;           // 20
	int m_unk24;             // 24
	int m_unk28;             // 28
	int m_unk2C;             // 2C
	__m128 m_row30;          // 30
	__m128 m_row40;          // 40
	__m128 m_row50;          // 50
	float m_value60;         // 60
	float m_value64;         // 64
	float m_value68;         // 68
	float m_value6C;         // 6C
	float m_value70;         // 70
	float m_value74;         // 74
	int m_unk78;             // 78
	int m_unk7C;             // 7C
	float m_value80;         // 80
	float m_value84;         // 84
	float m_value88;         // 88
	int m_unk8C;             // 8C
	NiPoint3 m_position;     // 90

	QueryShape90(const QueryShape90& a_source, const NiPoint3& a_position) :
		QueryHeader90()
	{
		m_value10 = a_source.m_value10;
		m_value20 = a_source.m_value20;
		m_row30 = a_source.m_row30;
		m_row40 = a_source.m_row40;
		m_row50 = a_source.m_row50;
		m_value60 = a_source.m_value60;
		m_value64 = a_source.m_value64;
		m_value68 = a_source.m_value68;
		m_value6C = a_source.m_value6C;
		m_value70 = a_source.m_value70;
		m_value74 = a_source.m_value74;
		m_value80 = a_source.m_value80;
		m_value84 = a_source.m_value84;
		m_value88 = a_source.m_value88;
		m_position.x = a_position.x;
		m_position.y = a_position.y;
		m_position.z = a_position.z;
		m_flags.m_active = false;
	}
	bool IsActive() const { return m_flags.IsActive(); }
};

// The part of the target handed on to the query (at +0x4 in the target).
struct QueryTarget30Part
{
	int m_unk00;  // 04 in the target
	int m_unk04;  // 08 in the target
	int m_unk08;  // 0C in the target
	int m_unk0C;  // 10 in the target
	int m_unk10;  // 14 in the target
	int m_unk14;  // 18 in the target
	int m_unk18;  // 1C in the target
	int m_unk1C;  // 20 in the target
	int m_unk20;  // 24 in the target
	int m_unk24;  // 28 in the target
	int m_unk28;  // 2C in the target
};

// The target: flag bits at +3, the part at +0x4, its position at +0x30.
struct QueryTarget30
{
	unsigned char m_unk00;   // 00
	unsigned char m_unk01;   // 01
	unsigned char m_unk02;   // 02
	char m_bits;             // 03
	QueryTarget30Part m_part;  // 04
	NiPoint3 m_position;     // 30

	bool IsActive() const { return (((unsigned int)m_bits >> 1) & 1) != 0; }
};

void FUN_1409923b0(QueryShape90* a_shape, QueryTarget30Part* a_target, QueryShape90* a_source);
void FUN_1408d2de0(QueryShape90* a_shape, QueryTarget30* a_target);

// When both are active, queries a copy of the shape placed relative to the target (kind 0, flag from the global
// setting, active bit cleared); otherwise falls back to FUN_1408d2de0.
void FUN_140991bd0(QueryShape90* a_shape, QueryTarget30* a_target)
{
	if (a_shape->IsActive() && a_target->IsActive())
	{
		QueryShape90 local(*a_shape, a_shape->m_position - a_target->m_position);
		FUN_1409923b0(&local, &a_target->m_part, a_shape);
	}
	else
	{
		FUN_1408d2de0(a_shape, a_target);
	}
}
}   // namespace f4m_140991bd0

// @f4 0x140991d20
namespace f4m_140991d20 {
struct NiPoint3
{
	float x;
	float y;
	float z;

	NiPoint3() {}
	NiPoint3(float a_x, float a_y, float a_z) : x(a_x), y(a_y), z(a_z) {}
	NiPoint3 operator+(const NiPoint3& a_other) const { return NiPoint3(x + a_other.x, y + a_other.y, z + a_other.z); }
	NiPoint3 operator-(const NiPoint3& a_other) const { return NiPoint3(x - a_other.x, y - a_other.y, z - a_other.z); }
	float SqrLength() const { return x * x + y * y + z * z; }
};

// A global setting byte that every new query shape of this kind takes as its flag.
extern unsigned char DAT_145a5cfd4;

// The flag bits of a query shape (bit 1: active).
struct QueryFlags
{
	union
	{
		char m_bits;
		struct
		{
			bool m_bit0 : 1;
			bool m_active : 1;
			bool m_bit2 : 1;
			bool m_bit3 : 1;
			bool m_bit4 : 1;
			bool m_bit5 : 1;
			bool m_bit6 : 1;
			bool m_bit7 : 1;
		};
	};

	QueryFlags()
	{
		m_bit0 = false;
		m_active = false;
		m_bit2 = false;
		m_bit3 = false;
		m_bit4 = false;
		m_bit5 = false;
		m_bit6 = false;
		m_bit7 = false;
	}

	bool IsActive() const { return (((unsigned int)m_bits >> 1) & 1) != 0; }
};

// The header of a query shape with its position at +0x90: kind, a flag from its global setting and the flag bits
// (all clear when made).
struct QueryHeader90
{
	unsigned short m_kind;  // 00
	unsigned char m_flag;   // 02
	QueryFlags m_flags;     // 03

	QueryHeader90() : m_kind(0), m_flag(DAT_145a5cfd4), m_flags() {}
};

// A query shape with three __m128 rows at +0x30 and its position at +0x90.
__declspec(align(16)) struct QueryShape90 : QueryHeader90
{
	int m_unk04;             // 04
	int m_unk08;             // 08
	int m_unk0C;             // 0C
	int m_value10;           // 10
	int m_unk14;             // 14
	int m_unk18;             // 18
	int m_unk1C;             // 1C
	int m_value20;           // 20
	int m_unk24;             // 24
	int m_unk28;             // 28
	int m_unk2C;             // 2C
	__m128 m_row30;          // 30
	__m128 m_row40;          // 40
	__m128 m_row50;          // 50
	float m_value60;         // 60
	float m_value64;         // 64
	float m_value68;         // 68
	float m_value6C;         // 6C
	float m_value70;         // 70
	float m_value74;         // 74
	int m_unk78;             // 78
	int m_unk7C;             // 7C
	float m_value80;         // 80
	float m_value84;         // 84
	float m_value88;         // 88
	int m_unk8C;             // 8C
	NiPoint3 m_position;     // 90

	QueryShape90(const QueryShape90& a_source, const NiPoint3& a_position) :
		QueryHeader90()
	{
		m_value10 = a_source.m_value10;
		m_value20 = a_source.m_value20;
		m_row30 = a_source.m_row30;
		m_row40 = a_source.m_row40;
		m_row50 = a_source.m_row50;
		m_value60 = a_source.m_value60;
		m_value64 = a_source.m_value64;
		m_value68 = a_source.m_value68;
		m_value6C = a_source.m_value6C;
		m_value70 = a_source.m_value70;
		m_value74 = a_source.m_value74;
		m_value80 = a_source.m_value80;
		m_value84 = a_source.m_value84;
		m_value88 = a_source.m_value88;
		m_position.x = a_position.x;
		m_position.y = a_position.y;
		m_position.z = a_position.z;
		m_flags.m_active = false;
	}
	bool IsActive() const { return m_flags.IsActive(); }
};

// The part of the target handed on to the query (at +0x4 in the target).
struct QueryTarget38Part
{
	int m_unk00;  // 04 in the target
	int m_unk04;  // 08 in the target
	int m_unk08;  // 0C in the target
	int m_unk0C;  // 10 in the target
	int m_unk10;  // 14 in the target
	int m_unk14;  // 18 in the target
	int m_unk18;  // 1C in the target
	int m_unk1C;  // 20 in the target
	int m_unk20;  // 24 in the target
	int m_unk24;  // 28 in the target
	int m_unk28;  // 2C in the target
	int m_unk2C;  // 30 in the target
	int m_unk30;  // 34 in the target
};

// The target: flag bits at +3, the part at +0x4, its position at +0x38.
struct QueryTarget38
{
	unsigned char m_unk00;   // 00
	unsigned char m_unk01;   // 01
	unsigned char m_unk02;   // 02
	char m_bits;             // 03
	QueryTarget38Part m_part;  // 04
	NiPoint3 m_position;     // 38

	bool IsActive() const { return (((unsigned int)m_bits >> 1) & 1) != 0; }
};

void FUN_140992650(QueryShape90* a_shape, QueryTarget38Part* a_target, QueryShape90* a_source);
void FUN_1408d3150(QueryShape90* a_shape, QueryTarget38* a_target);

// When both are active, queries a copy of the shape placed relative to the target (kind 0, flag from the global
// setting, active bit cleared); otherwise falls back to FUN_1408d3150.
void FUN_140991d20(QueryShape90* a_shape, QueryTarget38* a_target)
{
	if (a_shape->IsActive() && a_target->IsActive())
	{
		QueryShape90 local(*a_shape, a_shape->m_position - a_target->m_position);
		FUN_140992650(&local, &a_target->m_part, a_shape);
	}
	else
	{
		FUN_1408d3150(a_shape, a_target);
	}
}
}   // namespace f4m_140991d20

// @f4 0x140991e70
namespace f4m_140991e70 {
struct NiPoint3
{
	float x;
	float y;
	float z;

	NiPoint3() {}
	NiPoint3(float a_x, float a_y, float a_z) : x(a_x), y(a_y), z(a_z) {}
	NiPoint3 operator+(const NiPoint3& a_other) const { return NiPoint3(x + a_other.x, y + a_other.y, z + a_other.z); }
	NiPoint3 operator-(const NiPoint3& a_other) const { return NiPoint3(x - a_other.x, y - a_other.y, z - a_other.z); }
	float SqrLength() const { return x * x + y * y + z * z; }
};

// A global setting byte that every new query shape of this kind takes as its flag.
extern unsigned char DAT_145a5cfd4;

// The flag bits of a query shape (bit 1: active).
struct QueryFlags
{
	union
	{
		char m_bits;
		struct
		{
			bool m_bit0 : 1;
			bool m_active : 1;
			bool m_bit2 : 1;
			bool m_bit3 : 1;
			bool m_bit4 : 1;
			bool m_bit5 : 1;
			bool m_bit6 : 1;
			bool m_bit7 : 1;
		};
	};

	QueryFlags()
	{
		m_bit0 = false;
		m_active = false;
		m_bit2 = false;
		m_bit3 = false;
		m_bit4 = false;
		m_bit5 = false;
		m_bit6 = false;
		m_bit7 = false;
	}

	bool IsActive() const { return (((unsigned int)m_bits >> 1) & 1) != 0; }
};

// The header of a query shape with its position at +0x90: kind, a flag from its global setting and the flag bits
// (all clear when made).
struct QueryHeader90
{
	unsigned short m_kind;  // 00
	unsigned char m_flag;   // 02
	QueryFlags m_flags;     // 03

	QueryHeader90() : m_kind(0), m_flag(DAT_145a5cfd4), m_flags() {}
};

// A query shape with three __m128 rows at +0x30 and its position at +0x90.
__declspec(align(16)) struct QueryShape90 : QueryHeader90
{
	int m_unk04;             // 04
	int m_unk08;             // 08
	int m_unk0C;             // 0C
	int m_value10;           // 10
	int m_unk14;             // 14
	int m_unk18;             // 18
	int m_unk1C;             // 1C
	int m_value20;           // 20
	int m_unk24;             // 24
	int m_unk28;             // 28
	int m_unk2C;             // 2C
	__m128 m_row30;          // 30
	__m128 m_row40;          // 40
	__m128 m_row50;          // 50
	float m_value60;         // 60
	float m_value64;         // 64
	float m_value68;         // 68
	float m_value6C;         // 6C
	float m_value70;         // 70
	float m_value74;         // 74
	int m_unk78;             // 78
	int m_unk7C;             // 7C
	float m_value80;         // 80
	float m_value84;         // 84
	float m_value88;         // 88
	int m_unk8C;             // 8C
	NiPoint3 m_position;     // 90

	QueryShape90(const QueryShape90& a_source, const NiPoint3& a_position) :
		QueryHeader90()
	{
		m_value10 = a_source.m_value10;
		m_value20 = a_source.m_value20;
		m_row30 = a_source.m_row30;
		m_row40 = a_source.m_row40;
		m_row50 = a_source.m_row50;
		m_value60 = a_source.m_value60;
		m_value64 = a_source.m_value64;
		m_value68 = a_source.m_value68;
		m_value6C = a_source.m_value6C;
		m_value70 = a_source.m_value70;
		m_value74 = a_source.m_value74;
		m_value80 = a_source.m_value80;
		m_value84 = a_source.m_value84;
		m_value88 = a_source.m_value88;
		m_position.x = a_position.x;
		m_position.y = a_position.y;
		m_position.z = a_position.z;
		m_flags.m_active = false;
	}
	bool IsActive() const { return m_flags.IsActive(); }
};

// The part of the target handed on to the query (at +0x4 in the target).
struct QueryTarget3CPart
{
	int m_unk00;  // 04 in the target
	int m_unk04;  // 08 in the target
	int m_unk08;  // 0C in the target
	int m_unk0C;  // 10 in the target
	int m_unk10;  // 14 in the target
	int m_unk14;  // 18 in the target
	int m_unk18;  // 1C in the target
	int m_unk1C;  // 20 in the target
	int m_unk20;  // 24 in the target
	int m_unk24;  // 28 in the target
	int m_unk28;  // 2C in the target
	int m_unk2C;  // 30 in the target
	int m_unk30;  // 34 in the target
	int m_unk34;  // 38 in the target
};

// The target: flag bits at +3, the part at +0x4, its position at +0x3C.
struct QueryTarget3C
{
	unsigned char m_unk00;   // 00
	unsigned char m_unk01;   // 01
	unsigned char m_unk02;   // 02
	char m_bits;             // 03
	QueryTarget3CPart m_part;  // 04
	NiPoint3 m_position;     // 3C

	bool IsActive() const { return (((unsigned int)m_bits >> 1) & 1) != 0; }
};

void FUN_1409927a0(QueryShape90* a_shape, QueryTarget3CPart* a_target, QueryShape90* a_source);
void FUN_1408d34c0(QueryShape90* a_shape, QueryTarget3C* a_target);

// When both are active, queries a copy of the shape placed relative to the target (kind 0, flag from the global
// setting, active bit cleared); otherwise falls back to FUN_1408d34c0.
void FUN_140991e70(QueryShape90* a_shape, QueryTarget3C* a_target)
{
	if (a_shape->IsActive() && a_target->IsActive())
	{
		QueryShape90 local(*a_shape, a_shape->m_position - a_target->m_position);
		FUN_1409927a0(&local, &a_target->m_part, a_shape);
	}
	else
	{
		FUN_1408d34c0(a_shape, a_target);
	}
}
}   // namespace f4m_140991e70

// @f4 0x140991fc0
namespace f4m_140991fc0 {
struct NiPoint3
{
	float x;
	float y;
	float z;

	NiPoint3() {}
	NiPoint3(float a_x, float a_y, float a_z) : x(a_x), y(a_y), z(a_z) {}
	NiPoint3 operator+(const NiPoint3& a_other) const { return NiPoint3(x + a_other.x, y + a_other.y, z + a_other.z); }
	NiPoint3 operator-(const NiPoint3& a_other) const { return NiPoint3(x - a_other.x, y - a_other.y, z - a_other.z); }
	float SqrLength() const { return x * x + y * y + z * z; }
};

// A global setting byte that every new query shape of this kind takes as its flag.
extern unsigned char DAT_145a5cfd4;

// The flag bits of a query shape (bit 1: active).
struct QueryFlags
{
	union
	{
		char m_bits;
		struct
		{
			bool m_bit0 : 1;
			bool m_active : 1;
			bool m_bit2 : 1;
			bool m_bit3 : 1;
			bool m_bit4 : 1;
			bool m_bit5 : 1;
			bool m_bit6 : 1;
			bool m_bit7 : 1;
		};
	};

	QueryFlags()
	{
		m_bit0 = false;
		m_active = false;
		m_bit2 = false;
		m_bit3 = false;
		m_bit4 = false;
		m_bit5 = false;
		m_bit6 = false;
		m_bit7 = false;
	}

	bool IsActive() const { return (((unsigned int)m_bits >> 1) & 1) != 0; }
};

// The header of a query shape with its position at +0x90: kind, a flag from its global setting and the flag bits
// (all clear when made).
struct QueryHeader90
{
	unsigned short m_kind;  // 00
	unsigned char m_flag;   // 02
	QueryFlags m_flags;     // 03

	QueryHeader90() : m_kind(0), m_flag(DAT_145a5cfd4), m_flags() {}
};

// A query shape with three __m128 rows at +0x30 and its position at +0x90.
__declspec(align(16)) struct QueryShape90 : QueryHeader90
{
	int m_unk04;             // 04
	int m_unk08;             // 08
	int m_unk0C;             // 0C
	int m_value10;           // 10
	int m_unk14;             // 14
	int m_unk18;             // 18
	int m_unk1C;             // 1C
	int m_value20;           // 20
	int m_unk24;             // 24
	int m_unk28;             // 28
	int m_unk2C;             // 2C
	__m128 m_row30;          // 30
	__m128 m_row40;          // 40
	__m128 m_row50;          // 50
	float m_value60;         // 60
	float m_value64;         // 64
	float m_value68;         // 68
	float m_value6C;         // 6C
	float m_value70;         // 70
	float m_value74;         // 74
	int m_unk78;             // 78
	int m_unk7C;             // 7C
	float m_value80;         // 80
	float m_value84;         // 84
	float m_value88;         // 88
	int m_unk8C;             // 8C
	NiPoint3 m_position;     // 90

	QueryShape90(const QueryShape90& a_source, const NiPoint3& a_position) :
		QueryHeader90()
	{
		m_value10 = a_source.m_value10;
		m_value20 = a_source.m_value20;
		m_row30 = a_source.m_row30;
		m_row40 = a_source.m_row40;
		m_row50 = a_source.m_row50;
		m_value60 = a_source.m_value60;
		m_value64 = a_source.m_value64;
		m_value68 = a_source.m_value68;
		m_value6C = a_source.m_value6C;
		m_value70 = a_source.m_value70;
		m_value74 = a_source.m_value74;
		m_value80 = a_source.m_value80;
		m_value84 = a_source.m_value84;
		m_value88 = a_source.m_value88;
		m_position.x = a_position.x;
		m_position.y = a_position.y;
		m_position.z = a_position.z;
		m_flags.m_active = false;
	}
	bool IsActive() const { return m_flags.IsActive(); }
};

// The part of the target handed on to the query (at +0x4 in the target).
struct QueryTarget34Part
{
	int m_unk00;  // 04 in the target
	int m_unk04;  // 08 in the target
	int m_unk08;  // 0C in the target
	int m_unk0C;  // 10 in the target
	int m_unk10;  // 14 in the target
	int m_unk14;  // 18 in the target
	int m_unk18;  // 1C in the target
	int m_unk1C;  // 20 in the target
	int m_unk20;  // 24 in the target
	int m_unk24;  // 28 in the target
	int m_unk28;  // 2C in the target
	int m_unk2C;  // 30 in the target
};

// The target: flag bits at +3, the part at +0x4, its position at +0x34.
struct QueryTarget34
{
	unsigned char m_unk00;   // 00
	unsigned char m_unk01;   // 01
	unsigned char m_unk02;   // 02
	char m_bits;             // 03
	QueryTarget34Part m_part;  // 04
	NiPoint3 m_position;     // 34

	bool IsActive() const { return (((unsigned int)m_bits >> 1) & 1) != 0; }
};

void FUN_1409928f0(QueryShape90* a_shape, QueryTarget34Part* a_target, QueryShape90* a_source);
void FUN_1408d3830(QueryShape90* a_shape, QueryTarget34* a_target);

// When both are active, queries a copy of the shape placed relative to the target (kind 0, flag from the global
// setting, active bit cleared); otherwise falls back to FUN_1408d3830.
void FUN_140991fc0(QueryShape90* a_shape, QueryTarget34* a_target)
{
	if (a_shape->IsActive() && a_target->IsActive())
	{
		QueryShape90 local(*a_shape, a_shape->m_position - a_target->m_position);
		FUN_1409928f0(&local, &a_target->m_part, a_shape);
	}
	else
	{
		FUN_1408d3830(a_shape, a_target);
	}
}
}   // namespace f4m_140991fc0
