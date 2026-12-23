// src/f4staging/f4blk_140990000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1409960a0
namespace f4m_1409960a0 {
extern "C" uint8_t DAT_145a5cfec;

struct _1409960a0_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409960a0_InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    _1409960a0_Vec3 pos;
};

struct _1409960a0_InnerB {
    uint32_t u00;
    uint8_t pad04[32];
    _1409960a0_Vec3 pos;
};

struct _1409960a0_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409960a0_InnerA inner;
};

struct _1409960a0_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409960a0_InnerB inner;
};

struct _1409960a0_Query {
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
    _1409960a0_Vec3 pos;
};

extern "C" uint64_t FUN_1409966c0(_1409960a0_Query* q, const _1409960a0_InnerB* bInner);
extern "C" uint64_t FUN_1408e4900(const _1409960a0_ShapeA* a, const _1409960a0_ShapeB* b);

inline bool IsPairFlagSet_1409960a0(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_1409960a0(const _1409960a0_ShapeA* a, const _1409960a0_ShapeB* b) {
    if (IsPairFlagSet_1409960a0(a->flags) && IsPairFlagSet_1409960a0(b->flags)) {
        float f0c = a->inner.f0c;
        float f10 = a->inner.f10;
        _1409960a0_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409960a0_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = DAT_145a5cfec;
        q.u04 = a->inner.u04;
        q.u08 = a->inner.u08;
        q.f0c = f0c;
        q.f10 = f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return FUN_1409966c0(&q, &b->inner);
    }
    return FUN_1408e4900(a, b);
}
}   // namespace f4m_1409960a0

// @f4 0x140996180
namespace f4m_140996180 {
extern "C" uint8_t DAT_145a5cfec;

struct _140996180_Vec3 {
    float x;
    float y;
    float z;
};

struct _140996180_InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    _140996180_Vec3 pos;
};

struct _140996180_InnerB {
    uint32_t u00;
    uint8_t pad04[24];
    _140996180_Vec3 pos;
};

struct _140996180_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _140996180_InnerA inner;
};

struct _140996180_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _140996180_InnerB inner;
};

struct _140996180_Query {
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
    _140996180_Vec3 pos;
};

extern "C" uint64_t FUN_1408e6110(_140996180_Query* q, const _140996180_InnerB* bInner);
extern "C" uint64_t FUN_1408e4c70(const _140996180_ShapeA* a, const _140996180_ShapeB* b);

inline bool IsPairFlagSet_140996180(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_140996180(const _140996180_ShapeA* a, const _140996180_ShapeB* b) {
    if (IsPairFlagSet_140996180(a->flags) && IsPairFlagSet_140996180(b->flags)) {
        float f0c = a->inner.f0c;
        float f10 = a->inner.f10;
        _140996180_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _140996180_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = DAT_145a5cfec;
        q.u04 = a->inner.u04;
        q.u08 = a->inner.u08;
        q.f0c = f0c;
        q.f10 = f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return FUN_1408e6110(&q, &b->inner);
    }
    return FUN_1408e4c70(a, b);
}
}   // namespace f4m_140996180

// @f4 0x140996260
namespace f4m_140996260 {
extern "C" uint8_t DAT_145a5cfec;

struct _140996260_Vec3 {
    float x;
    float y;
    float z;
};

struct _140996260_InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    _140996260_Vec3 pos;
};

struct _140996260_InnerB {
    uint32_t u00;
    uint8_t pad04[92];
    _140996260_Vec3 pos;
};

struct _140996260_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _140996260_InnerA inner;
};

struct _140996260_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    uint8_t pad04[12];
    _140996260_InnerB inner;
};

struct _140996260_Query {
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
    _140996260_Vec3 pos;
};

extern "C" uint64_t FUN_1408e6480(_140996260_Query* q, const _140996260_InnerB* bInner);
extern "C" uint64_t FUN_1408e4fe0(const _140996260_ShapeA* a, const _140996260_ShapeB* b);

inline bool IsPairFlagSet_140996260(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_140996260(const _140996260_ShapeA* a, const _140996260_ShapeB* b) {
    if (IsPairFlagSet_140996260(a->flags) && IsPairFlagSet_140996260(b->flags)) {
        float f0c = a->inner.f0c;
        float f10 = a->inner.f10;
        _140996260_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _140996260_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = DAT_145a5cfec;
        q.u04 = a->inner.u04;
        q.u08 = a->inner.u08;
        q.f0c = f0c;
        q.f10 = f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return FUN_1408e6480(&q, &b->inner);
    }
    return FUN_1408e4fe0(a, b);
}
}   // namespace f4m_140996260

// @f4 0x140996340
namespace f4m_140996340 {
extern "C" uint8_t DAT_145a5cfec;

struct _140996340_Vec3 {
    float x;
    float y;
    float z;
};

struct _140996340_InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    _140996340_Vec3 pos;
};

struct _140996340_InnerB {
    uint32_t u00;
    uint8_t pad04[32];
    _140996340_Vec3 pos;
};

struct _140996340_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _140996340_InnerA inner;
};

struct _140996340_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _140996340_InnerB inner;
};

struct _140996340_Query {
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
    _140996340_Vec3 pos;
};

extern "C" uint64_t FUN_1408e67f0(_140996340_Query* q, const _140996340_InnerB* bInner);
extern "C" uint64_t FUN_1408e5350(const _140996340_ShapeA* a, const _140996340_ShapeB* b);

inline bool IsPairFlagSet_140996340(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_140996340(const _140996340_ShapeA* a, const _140996340_ShapeB* b) {
    if (IsPairFlagSet_140996340(a->flags) && IsPairFlagSet_140996340(b->flags)) {
        float f0c = a->inner.f0c;
        float f10 = a->inner.f10;
        _140996340_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _140996340_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = DAT_145a5cfec;
        q.u04 = a->inner.u04;
        q.u08 = a->inner.u08;
        q.f0c = f0c;
        q.f10 = f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return FUN_1408e67f0(&q, &b->inner);
    }
    return FUN_1408e5350(a, b);
}
}   // namespace f4m_140996340

// @f4 0x140996420
namespace f4m_140996420 {
extern "C" uint8_t DAT_145a5cfec;

struct _140996420_Vec3 {
    float x;
    float y;
    float z;
};

struct _140996420_InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    _140996420_Vec3 pos;
};

struct _140996420_InnerB {
    uint32_t u00;
    uint8_t pad04[36];
    _140996420_Vec3 pos;
};

struct _140996420_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _140996420_InnerA inner;
};

struct _140996420_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _140996420_InnerB inner;
};

struct _140996420_Query {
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
    _140996420_Vec3 pos;
};

extern "C" uint64_t FUN_1408e6b60(_140996420_Query* q, const _140996420_InnerB* bInner);
extern "C" uint64_t FUN_1408e56c0(const _140996420_ShapeA* a, const _140996420_ShapeB* b);

inline bool IsPairFlagSet_140996420(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_140996420(const _140996420_ShapeA* a, const _140996420_ShapeB* b) {
    if (IsPairFlagSet_140996420(a->flags) && IsPairFlagSet_140996420(b->flags)) {
        float f0c = a->inner.f0c;
        float f10 = a->inner.f10;
        _140996420_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _140996420_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = DAT_145a5cfec;
        q.u04 = a->inner.u04;
        q.u08 = a->inner.u08;
        q.f0c = f0c;
        q.f10 = f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return FUN_1408e6b60(&q, &b->inner);
    }
    return FUN_1408e56c0(a, b);
}
}   // namespace f4m_140996420

// @f4 0x140996500
namespace f4m_140996500 {
extern "C" uint8_t DAT_145a5cfec;

struct _140996500_Vec3 {
    float x;
    float y;
    float z;
};

struct _140996500_InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    _140996500_Vec3 pos;
};

struct _140996500_InnerB {
    uint32_t u00;
    uint8_t pad04[28];
    _140996500_Vec3 pos;
};

struct _140996500_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _140996500_InnerA inner;
};

struct _140996500_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _140996500_InnerB inner;
};

struct _140996500_Query {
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
    _140996500_Vec3 pos;
};

extern "C" uint64_t FUN_1408e6ed0(_140996500_Query* q, const _140996500_InnerB* bInner);
extern "C" uint64_t FUN_1408e5a30(const _140996500_ShapeA* a, const _140996500_ShapeB* b);

inline bool IsPairFlagSet_140996500(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_140996500(const _140996500_ShapeA* a, const _140996500_ShapeB* b) {
    if (IsPairFlagSet_140996500(a->flags) && IsPairFlagSet_140996500(b->flags)) {
        float f0c = a->inner.f0c;
        float f10 = a->inner.f10;
        _140996500_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _140996500_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = DAT_145a5cfec;
        q.u04 = a->inner.u04;
        q.u08 = a->inner.u08;
        q.f0c = f0c;
        q.f10 = f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return FUN_1408e6ed0(&q, &b->inner);
    }
    return FUN_1408e5a30(a, b);
}
}   // namespace f4m_140996500

// @f4 0x1409965e0
namespace f4m_1409965e0 {
extern "C" uint8_t DAT_145a5cfec;

struct _1409965e0_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409965e0_InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    _1409965e0_Vec3 pos;
};

struct _1409965e0_InnerB {
    uint32_t u00;
    uint8_t pad04[12];
    _1409965e0_Vec3 pos;
};

struct _1409965e0_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409965e0_InnerA inner;
};

struct _1409965e0_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409965e0_InnerB inner;
};

struct _1409965e0_Query {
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
    _1409965e0_Vec3 pos;
};

extern "C" uint64_t FUN_1408e7240(_1409965e0_Query* q, const _1409965e0_InnerB* bInner);
extern "C" uint64_t FUN_1408e5da0(const _1409965e0_ShapeA* a, const _1409965e0_ShapeB* b);

inline bool IsPairFlagSet_1409965e0(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_1409965e0(const _1409965e0_ShapeA* a, const _1409965e0_ShapeB* b) {
    if (IsPairFlagSet_1409965e0(a->flags) && IsPairFlagSet_1409965e0(b->flags)) {
        float f0c = a->inner.f0c;
        float f10 = a->inner.f10;
        _1409965e0_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409965e0_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = DAT_145a5cfec;
        q.u04 = a->inner.u04;
        q.u08 = a->inner.u08;
        q.f0c = f0c;
        q.f10 = f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return FUN_1408e7240(&q, &b->inner);
    }
    return FUN_1408e5da0(a, b);
}
}   // namespace f4m_1409965e0

// @f4 0x1409966c0
namespace f4m_1409966c0 {
extern "C" uint8_t DAT_145a5cfec;

struct _1409966c0_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409966c0_InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    _1409966c0_Vec3 pos;
};

struct _1409966c0_InnerB {
    uint32_t u00;
    uint8_t pad04[16];
    _1409966c0_Vec3 pos;
};

struct _1409966c0_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409966c0_InnerA inner;
};

struct _1409966c0_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409966c0_InnerB inner;
};

struct _1409966c0_Query {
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
    _1409966c0_Vec3 pos;
};

extern "C" uint64_t FUN_14098a710(_1409966c0_Query* q, const _1409966c0_InnerB* bInner);
extern "C" uint64_t FUN_14098dd70(const _1409966c0_ShapeA* a, const _1409966c0_ShapeB* b);

inline bool IsPairFlagSet_1409966c0(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_1409966c0(const _1409966c0_ShapeA* a, const _1409966c0_ShapeB* b) {
    if (IsPairFlagSet_1409966c0(a->flags) && IsPairFlagSet_1409966c0(b->flags)) {
        float f0c = a->inner.f0c;
        float f10 = a->inner.f10;
        _1409966c0_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409966c0_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = DAT_145a5cfec;
        q.u04 = a->inner.u04;
        q.u08 = a->inner.u08;
        q.f0c = f0c;
        q.f10 = f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return FUN_14098a710(&q, &b->inner);
    }
    return FUN_14098dd70(a, b);
}
}   // namespace f4m_1409966c0

// @f4 0x1409967a0
namespace f4m_1409967a0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_1408e6110();

void FUN_1409967a0(void)
{
    FUN_1408e6110();
    return;
}
}   // namespace f4m_1409967a0

// @f4 0x1409967b0
namespace f4m_1409967b0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_1408e6480();

void FUN_1409967b0(void)
{
    FUN_1408e6480();
    return;
}
}   // namespace f4m_1409967b0

// @f4 0x1409967c0
namespace f4m_1409967c0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_1408e67f0();

void FUN_1409967c0(void)
{
    FUN_1408e67f0();
    return;
}
}   // namespace f4m_1409967c0

// @f4 0x1409967d0
namespace f4m_1409967d0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_1408e6b60();

void FUN_1409967d0(void)
{
    FUN_1408e6b60();
    return;
}
}   // namespace f4m_1409967d0

// @f4 0x1409967e0
namespace f4m_1409967e0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_1408e6ed0();

void FUN_1409967e0(void)
{
    FUN_1408e6ed0();
    return;
}
}   // namespace f4m_1409967e0

// @f4 0x1409967f0
namespace f4m_1409967f0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_1408e7240();

void FUN_1409967f0(void)
{
    FUN_1408e7240();
    return;
}
}   // namespace f4m_1409967f0

// @f4 0x140996800
namespace f4m_140996800 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_14098a710();

void FUN_140996800(void)
{
    FUN_14098a710();
    return;
}
}   // namespace f4m_140996800

// @f4 0x140996810
namespace f4m_140996810 {
extern "C" uint8_t DAT_145a5cff0;

struct _140996810_Vec3 {
    float x;
    float y;
    float z;
};

struct _140996810_InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    _140996810_Vec3 pos;
};

struct _140996810_InnerB {
    uint32_t u00;
    uint8_t pad04[32];
    _140996810_Vec3 pos;
};

struct _140996810_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _140996810_InnerA inner;
};

struct _140996810_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _140996810_InnerB inner;
};

struct _140996810_Query {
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
    _140996810_Vec3 pos;
};

extern "C" uint64_t FUN_140997380(_140996810_Query* q, const _140996810_InnerB* bInner);
extern "C" uint64_t FUN_1408e7750(const _140996810_ShapeA* a, const _140996810_ShapeB* b);

inline bool IsPairFlagSet_140996810(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_140996810(const _140996810_ShapeA* a, const _140996810_ShapeB* b) {
    if (IsPairFlagSet_140996810(a->flags) && IsPairFlagSet_140996810(b->flags)) {
        float f0c = a->inner.f0c;
        float f10 = a->inner.f10;
        _140996810_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _140996810_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = DAT_145a5cff0;
        q.u04 = a->inner.u04;
        q.u08 = a->inner.u08;
        q.f0c = f0c;
        q.f10 = f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.f24 = a->inner.f24;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return FUN_140997380(&q, &b->inner);
    }
    return FUN_1408e7750(a, b);
}
}   // namespace f4m_140996810

// @f4 0x1409968f0
namespace f4m_1409968f0 {
extern "C" uint8_t FUN_145a5cff0;

struct _1409968f0_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409968f0_InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    _1409968f0_Vec3 pos;
};

struct _1409968f0_InnerB {
    uint32_t u00;
    uint8_t pad04[40];
    _1409968f0_Vec3 pos;
};

struct _1409968f0_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409968f0_InnerA inner;
};

struct _1409968f0_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409968f0_InnerB inner;
};

struct _1409968f0_Query {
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
    _1409968f0_Vec3 pos;
};

extern "C" uint64_t FUN_140996e40(_1409968f0_Query* q, const _1409968f0_InnerB* bInner);
extern "C" uint64_t FUN_1408e7ac0(const _1409968f0_ShapeA* a, const _1409968f0_ShapeB* b);

inline bool IsPairFlagSet_1409968f0(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_1409968f0(const _1409968f0_ShapeA* a, const _1409968f0_ShapeB* b) {
    if (IsPairFlagSet_1409968f0(a->flags) && IsPairFlagSet_1409968f0(b->flags)) {
        float f0c = a->inner.f0c;
        float f10 = a->inner.f10;
        _1409968f0_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409968f0_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = FUN_145a5cff0;
        q.u04 = a->inner.u04;
        q.u08 = a->inner.u08;
        q.f0c = f0c;
        q.f10 = f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.f24 = a->inner.f24;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return FUN_140996e40(&q, &b->inner);
    }
    return FUN_1408e7ac0(a, b);
}
}   // namespace f4m_1409968f0

// @f4 0x1409969d0
namespace f4m_1409969d0 {
extern "C" uint8_t DAT_145a5cff0;

struct _1409969d0_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409969d0_InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    _1409969d0_Vec3 pos;
};

struct _1409969d0_InnerB {
    uint32_t u00;
    uint8_t pad04[124];
    _1409969d0_Vec3 pos;
};

struct _1409969d0_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409969d0_InnerA inner;
};

struct _1409969d0_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    uint8_t pad04[12];
    _1409969d0_InnerB inner;
};

struct _1409969d0_Query {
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
    _1409969d0_Vec3 pos;
};

extern "C" uint64_t FUN_140996f20(_1409969d0_Query* q, const _1409969d0_InnerB* bInner);
extern "C" uint64_t FUN_1408e7e30(const _1409969d0_ShapeA* a, const _1409969d0_ShapeB* b);

inline bool IsPairFlagSet_1409969d0(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_1409969d0(const _1409969d0_ShapeA* a, const _1409969d0_ShapeB* b) {
    if (IsPairFlagSet_1409969d0(a->flags) && IsPairFlagSet_1409969d0(b->flags)) {
        float f0c = a->inner.f0c;
        float f10 = a->inner.f10;
        _1409969d0_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409969d0_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = DAT_145a5cff0;
        q.u04 = a->inner.u04;
        q.u08 = a->inner.u08;
        q.f0c = f0c;
        q.f10 = f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.f24 = a->inner.f24;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return FUN_140996f20(&q, &b->inner);
    }
    return FUN_1408e7e30(a, b);
}
}   // namespace f4m_1409969d0

// @f4 0x140996ac0
namespace f4m_140996ac0 {
extern "C" uint8_t DAT_145a5cff0;

struct _140996ac0_Vec3 {
    float x;
    float y;
    float z;
};

struct _140996ac0_InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    _140996ac0_Vec3 pos;
};

struct _140996ac0_InnerB {
    uint32_t u00;
    uint8_t pad04[48];
    _140996ac0_Vec3 pos;
};

struct _140996ac0_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _140996ac0_InnerA inner;
};

struct _140996ac0_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _140996ac0_InnerB inner;
};

struct _140996ac0_Query {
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
    _140996ac0_Vec3 pos;
};

extern "C" uint64_t FUN_140997000(_140996ac0_Query* q, const _140996ac0_InnerB* bInner);
extern "C" uint64_t FUN_1408e81a0(const _140996ac0_ShapeA* a, const _140996ac0_ShapeB* b);

inline bool IsPairFlagSet_140996ac0(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_140996ac0(const _140996ac0_ShapeA* a, const _140996ac0_ShapeB* b) {
    if (IsPairFlagSet_140996ac0(a->flags) && IsPairFlagSet_140996ac0(b->flags)) {
        float f0c = a->inner.f0c;
        float f10 = a->inner.f10;
        _140996ac0_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _140996ac0_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = DAT_145a5cff0;
        q.u04 = a->inner.u04;
        q.u08 = a->inner.u08;
        q.f0c = f0c;
        q.f10 = f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.f24 = a->inner.f24;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return FUN_140997000(&q, &b->inner);
    }
    return FUN_1408e81a0(a, b);
}
}   // namespace f4m_140996ac0

// @f4 0x140996ba0
namespace f4m_140996ba0 {
extern "C" uint8_t DAT_145a5cff0;

struct _140996ba0_Vec3 {
    float x;
    float y;
    float z;
};

struct _140996ba0_InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    _140996ba0_Vec3 pos;
};

struct _140996ba0_InnerB {
    uint32_t u00;
    uint8_t pad04[52];
    _140996ba0_Vec3 pos;
};

struct _140996ba0_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _140996ba0_InnerA inner;
};

struct _140996ba0_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _140996ba0_InnerB inner;
};

struct _140996ba0_Query {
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
    _140996ba0_Vec3 pos;
};

extern "C" uint64_t FUN_1409970e0(_140996ba0_Query* q, const _140996ba0_InnerB* bInner);
extern "C" uint64_t FUN_1408e8510(const _140996ba0_ShapeA* a, const _140996ba0_ShapeB* b);

inline bool IsPairFlagSet_140996ba0(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_140996ba0(const _140996ba0_ShapeA* a, const _140996ba0_ShapeB* b) {
    if (IsPairFlagSet_140996ba0(a->flags) && IsPairFlagSet_140996ba0(b->flags)) {
        float f0c = a->inner.f0c;
        float f10 = a->inner.f10;
        _140996ba0_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _140996ba0_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = DAT_145a5cff0;
        q.u04 = a->inner.u04;
        q.u08 = a->inner.u08;
        q.f0c = f0c;
        q.f10 = f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.f24 = a->inner.f24;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return FUN_1409970e0(&q, &b->inner);
    }
    return FUN_1408e8510(a, b);
}
}   // namespace f4m_140996ba0

// @f4 0x140996c80
namespace f4m_140996c80 {
extern "C" uint8_t DAT_145a5cff0;

struct _140996c80_Vec3 {
    float x;
    float y;
    float z;
};

struct _140996c80_InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    _140996c80_Vec3 pos;
};

struct _140996c80_InnerB {
    uint32_t u00;
    uint8_t pad04[44];
    _140996c80_Vec3 pos;
};

struct _140996c80_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _140996c80_InnerA inner;
};

struct _140996c80_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _140996c80_InnerB inner;
};

struct _140996c80_Query {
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
    _140996c80_Vec3 pos;
};

extern "C" uint64_t FUN_1409971c0(_140996c80_Query* q, const _140996c80_InnerB* bInner);
extern "C" uint64_t FUN_1408e8880(const _140996c80_ShapeA* a, const _140996c80_ShapeB* b);

inline bool IsPairFlagSet_140996c80(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_140996c80(const _140996c80_ShapeA* a, const _140996c80_ShapeB* b) {
    if (IsPairFlagSet_140996c80(a->flags) && IsPairFlagSet_140996c80(b->flags)) {
        float f0c = a->inner.f0c;
        float f10 = a->inner.f10;
        _140996c80_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _140996c80_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = DAT_145a5cff0;
        q.u04 = a->inner.u04;
        q.u08 = a->inner.u08;
        q.f0c = f0c;
        q.f10 = f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.f24 = a->inner.f24;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return FUN_1409971c0(&q, &b->inner);
    }
    return FUN_1408e8880(a, b);
}
}   // namespace f4m_140996c80

// @f4 0x140996d60
namespace f4m_140996d60 {
extern "C" uint8_t DAT_145a5cff0;

struct _140996d60_Vec3 {
    float x;
    float y;
    float z;
};

struct _140996d60_InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    _140996d60_Vec3 pos;
};

struct _140996d60_InnerB {
    uint32_t u00;
    uint8_t pad04[28];
    _140996d60_Vec3 pos;
};

struct _140996d60_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _140996d60_InnerA inner;
};

struct _140996d60_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _140996d60_InnerB inner;
};

struct _140996d60_Query {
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
    _140996d60_Vec3 pos;
};

extern "C" uint64_t FUN_1409972a0(_140996d60_Query* q, const _140996d60_InnerB* bInner);
extern "C" uint64_t FUN_1408e8bf0(const _140996d60_ShapeA* a, const _140996d60_ShapeB* b);

inline bool IsPairFlagSet_140996d60(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_140996d60(const _140996d60_ShapeA* a, const _140996d60_ShapeB* b) {
    if (IsPairFlagSet_140996d60(a->flags) && IsPairFlagSet_140996d60(b->flags)) {
        float f0c = a->inner.f0c;
        float f10 = a->inner.f10;
        _140996d60_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _140996d60_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = DAT_145a5cff0;
        q.u04 = a->inner.u04;
        q.u08 = a->inner.u08;
        q.f0c = f0c;
        q.f10 = f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.f24 = a->inner.f24;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return FUN_1409972a0(&q, &b->inner);
    }
    return FUN_1408e8bf0(a, b);
}
}   // namespace f4m_140996d60

// @f4 0x140996e40
namespace f4m_140996e40 {
extern "C" uint8_t DAT_145a5cff0;

struct _140996e40_Vec3 {
    float x;
    float y;
    float z;
};

struct _140996e40_InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    _140996e40_Vec3 pos;
};

struct _140996e40_InnerB {
    uint32_t u00;
    uint8_t pad04[24];
    _140996e40_Vec3 pos;
};

struct _140996e40_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _140996e40_InnerA inner;
};

struct _140996e40_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _140996e40_InnerB inner;
};

struct _140996e40_Query {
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
    _140996e40_Vec3 pos;
};

extern "C" uint64_t FUN_1408ea400(_140996e40_Query* q, const _140996e40_InnerB* bInner);
extern "C" uint64_t FUN_1408e8f60(const _140996e40_ShapeA* a, const _140996e40_ShapeB* b);

inline bool IsPairFlagSet_140996e40(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_140996e40(const _140996e40_ShapeA* a, const _140996e40_ShapeB* b) {
    if (IsPairFlagSet_140996e40(a->flags) && IsPairFlagSet_140996e40(b->flags)) {
        float f0c = a->inner.f0c;
        float f10 = a->inner.f10;
        _140996e40_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _140996e40_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = DAT_145a5cff0;
        q.u04 = a->inner.u04;
        q.u08 = a->inner.u08;
        q.f0c = f0c;
        q.f10 = f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.f24 = a->inner.f24;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return FUN_1408ea400(&q, &b->inner);
    }
    return FUN_1408e8f60(a, b);
}
}   // namespace f4m_140996e40

// @f4 0x140996f20
namespace f4m_140996f20 {
extern "C" uint8_t DAT_145a5cff0;

struct _140996f20_Vec3 {
    float x;
    float y;
    float z;
};

struct _140996f20_InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    _140996f20_Vec3 pos;
};

struct _140996f20_InnerB {
    uint32_t u00;
    uint8_t pad04[92];
    _140996f20_Vec3 pos;
};

struct _140996f20_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _140996f20_InnerA inner;
};

struct _140996f20_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    uint8_t pad04[12];
    _140996f20_InnerB inner;
};

struct _140996f20_Query {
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
    _140996f20_Vec3 pos;
};

extern "C" uint64_t FUN_1408ea770(_140996f20_Query* q, const _140996f20_InnerB* bInner);
extern "C" uint64_t FUN_1408e92d0(const _140996f20_ShapeA* a, const _140996f20_ShapeB* b);

inline bool IsPairFlagSet_140996f20(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_140996f20(const _140996f20_ShapeA* a, const _140996f20_ShapeB* b) {
    if (IsPairFlagSet_140996f20(a->flags) && IsPairFlagSet_140996f20(b->flags)) {
        float f0c = a->inner.f0c;
        float f10 = a->inner.f10;
        _140996f20_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _140996f20_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = DAT_145a5cff0;
        q.u04 = a->inner.u04;
        q.u08 = a->inner.u08;
        q.f0c = f0c;
        q.f10 = f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.f24 = a->inner.f24;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return FUN_1408ea770(&q, &b->inner);
    }
    return FUN_1408e92d0(a, b);
}
}   // namespace f4m_140996f20
