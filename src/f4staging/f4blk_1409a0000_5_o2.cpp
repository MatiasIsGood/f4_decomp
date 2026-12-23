// src/f4staging/f4blk_1409a0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <xmmintrin.h>

// @f4 0x1409a5090
namespace f4m_1409a5090 {
extern "C" uint8_t DAT_145a5cffc;

struct _1409a5090_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409a5090_InnerA {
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
    _1409a5090_Vec3 pos;
};

struct _1409a5090_InnerB {
    uint32_t u00;
    uint8_t pad04[40];
    _1409a5090_Vec3 pos;
};

struct _1409a5090_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409a5090_InnerA inner;
};

struct _1409a5090_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409a5090_InnerB inner;
};

struct _1409a5090_Query {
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
    _1409a5090_Vec3 pos;
};

extern "C" uint64_t FUN_1409a5790(_1409a5090_Query* q, const _1409a5090_InnerB* bInner);
extern "C" uint64_t FUN_140940a10(const _1409a5090_ShapeA* a, const _1409a5090_ShapeB* b);

inline bool IsPairFlagSet_1409a5090(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_1409a5090(const _1409a5090_ShapeA* a, const _1409a5090_ShapeB* b) {
    if (IsPairFlagSet_1409a5090(a->flags) && IsPairFlagSet_1409a5090(b->flags)) {
        float f0c = a->inner.f0c;
        float f10 = a->inner.f10;
        _1409a5090_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409a5090_Query q;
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
        return FUN_1409a5790(&q, &b->inner);
    }
    return FUN_140940a10(a, b);
}
}   // namespace f4m_1409a5090

// @f4 0x1409a5190
namespace f4m_1409a5190 {
extern "C" uint8_t DAT_145a5cffc;

struct _1409a5190_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409a5190_InnerA {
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
    _1409a5190_Vec3 pos;
};

struct _1409a5190_InnerB {
    uint32_t u00;
    uint8_t pad04[124];
    _1409a5190_Vec3 pos;
};

struct _1409a5190_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409a5190_InnerA inner;
};

struct _1409a5190_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    uint8_t pad04[12];
    _1409a5190_InnerB inner;
};

struct _1409a5190_Query {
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
    _1409a5190_Vec3 pos;
};

extern "C" uint64_t FUN_1409a5890(_1409a5190_Query* q, const _1409a5190_InnerB* bInner);
extern "C" uint64_t FUN_140940ca0(const _1409a5190_ShapeA* a, const _1409a5190_ShapeB* b);

inline bool IsPairFlagSet_1409a5190(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_1409a5190(const _1409a5190_ShapeA* a, const _1409a5190_ShapeB* b) {
    if (IsPairFlagSet_1409a5190(a->flags) && IsPairFlagSet_1409a5190(b->flags)) {
        float f0c = a->inner.f0c;
        float f10 = a->inner.f10;
        _1409a5190_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409a5190_Query q;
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
        return FUN_1409a5890(&q, &b->inner);
    }
    return FUN_140940ca0(a, b);
}
}   // namespace f4m_1409a5190

// @f4 0x1409a5290
namespace f4m_1409a5290 {
extern "C" uint8_t DAT_145a5cffc;

struct _1409a5290_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409a5290_InnerA {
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
    _1409a5290_Vec3 pos;
};

struct _1409a5290_InnerB {
    uint32_t u00;
    uint8_t pad04[48];
    _1409a5290_Vec3 pos;
};

struct _1409a5290_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409a5290_InnerA inner;
};

struct _1409a5290_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409a5290_InnerB inner;
};

struct _1409a5290_Query {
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
    _1409a5290_Vec3 pos;
};

extern "C" uint64_t FUN_1409a5990(_1409a5290_Query* q, const _1409a5290_InnerB* bInner);
extern "C" uint64_t FUN_140940f30(const _1409a5290_ShapeA* a, const _1409a5290_ShapeB* b);

inline bool IsPairFlagSet_1409a5290(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_1409a5290(const _1409a5290_ShapeA* a, const _1409a5290_ShapeB* b) {
    if (IsPairFlagSet_1409a5290(a->flags) && IsPairFlagSet_1409a5290(b->flags)) {
        float f0c = a->inner.f0c;
        float f10 = a->inner.f10;
        _1409a5290_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409a5290_Query q;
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
        return FUN_1409a5990(&q, &b->inner);
    }
    return FUN_140940f30(a, b);
}
}   // namespace f4m_1409a5290

// @f4 0x1409a5390
namespace f4m_1409a5390 {
extern "C" uint8_t DAT_145a5cffc;

struct _1409a5390_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409a5390_InnerA {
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
    _1409a5390_Vec3 pos;
};

struct _1409a5390_InnerB {
    uint32_t u00;
    uint8_t pad04[52];
    _1409a5390_Vec3 pos;
};

struct _1409a5390_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409a5390_InnerA inner;
};

struct _1409a5390_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409a5390_InnerB inner;
};

struct _1409a5390_Query {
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
    _1409a5390_Vec3 pos;
};

extern "C" uint64_t FUN_1409a5a90(_1409a5390_Query* q, const _1409a5390_InnerB* bInner);
extern "C" uint64_t FUN_1409411c0(const _1409a5390_ShapeA* a, const _1409a5390_ShapeB* b);

inline bool IsPairFlagSet_1409a5390(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_1409a5390(const _1409a5390_ShapeA* a, const _1409a5390_ShapeB* b) {
    if (IsPairFlagSet_1409a5390(a->flags) && IsPairFlagSet_1409a5390(b->flags)) {
        float f0c = a->inner.f0c;
        float f10 = a->inner.f10;
        _1409a5390_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409a5390_Query q;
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
        return FUN_1409a5a90(&q, &b->inner);
    }
    return FUN_1409411c0(a, b);
}
}   // namespace f4m_1409a5390

// @f4 0x1409a5490
namespace f4m_1409a5490 {
extern "C" uint8_t DAT_145a5cffc;

struct _1409a5490_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409a5490_InnerA {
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
    _1409a5490_Vec3 pos;
};

struct _1409a5490_InnerB {
    uint32_t u00;
    uint8_t pad04[44];
    _1409a5490_Vec3 pos;
};

struct _1409a5490_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409a5490_InnerA inner;
};

struct _1409a5490_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409a5490_InnerB inner;
};

struct _1409a5490_Query {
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
    _1409a5490_Vec3 pos;
};

extern "C" uint64_t FUN_1409a5b90(_1409a5490_Query* q, const _1409a5490_InnerB* bInner);
extern "C" uint64_t FUN_140941450(const _1409a5490_ShapeA* a, const _1409a5490_ShapeB* b);

inline bool IsPairFlagSet_1409a5490(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_1409a5490(const _1409a5490_ShapeA* a, const _1409a5490_ShapeB* b) {
    if (IsPairFlagSet_1409a5490(a->flags) && IsPairFlagSet_1409a5490(b->flags)) {
        float f0c = a->inner.f0c;
        float f10 = a->inner.f10;
        _1409a5490_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409a5490_Query q;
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
        return FUN_1409a5b90(&q, &b->inner);
    }
    return FUN_140941450(a, b);
}
}   // namespace f4m_1409a5490

// @f4 0x1409a5590
namespace f4m_1409a5590 {
extern "C" uint8_t DAT_145a5cffc;

struct _1409a5590_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409a5590_InnerA {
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
    _1409a5590_Vec3 pos;
};

struct _1409a5590_InnerB {
    uint32_t u00;
    uint8_t pad04[28];
    _1409a5590_Vec3 pos;
};

struct _1409a5590_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409a5590_InnerA inner;
};

struct _1409a5590_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409a5590_InnerB inner;
};

struct _1409a5590_Query {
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
    _1409a5590_Vec3 pos;
};

extern "C" uint64_t FUN_1409a5c90(_1409a5590_Query* q, const _1409a5590_InnerB* bInner);
extern "C" uint64_t FUN_1409416e0(const _1409a5590_ShapeA* a, const _1409a5590_ShapeB* b);

inline bool IsPairFlagSet_1409a5590(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_1409a5590(const _1409a5590_ShapeA* a, const _1409a5590_ShapeB* b) {
    if (IsPairFlagSet_1409a5590(a->flags) && IsPairFlagSet_1409a5590(b->flags)) {
        float f0c = a->inner.f0c;
        float f10 = a->inner.f10;
        _1409a5590_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409a5590_Query q;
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
        return FUN_1409a5c90(&q, &b->inner);
    }
    return FUN_1409416e0(a, b);
}
}   // namespace f4m_1409a5590

// @f4 0x1409a5690
namespace f4m_1409a5690 {
extern "C" uint8_t DAT_145a5cffc;

struct _1409a5690_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409a5690_InnerA {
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
    _1409a5690_Vec3 pos;
};

struct _1409a5690_InnerB {
    uint32_t u00;
    uint8_t pad04[32];
    _1409a5690_Vec3 pos;
};

struct _1409a5690_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409a5690_InnerA inner;
};

struct _1409a5690_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409a5690_InnerB inner;
};

struct _1409a5690_Query {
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
    _1409a5690_Vec3 pos;
};

extern "C" uint64_t FUN_1409a5d90(_1409a5690_Query* q, const _1409a5690_InnerB* bInner);
extern "C" uint64_t FUN_140941970(const _1409a5690_ShapeA* a, const _1409a5690_ShapeB* b);

inline bool IsPairFlagSet_1409a5690(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_1409a5690(const _1409a5690_ShapeA* a, const _1409a5690_ShapeB* b) {
    if (IsPairFlagSet_1409a5690(a->flags) && IsPairFlagSet_1409a5690(b->flags)) {
        float f0c = a->inner.f0c;
        float f10 = a->inner.f10;
        _1409a5690_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409a5690_Query q;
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
        return FUN_1409a5d90(&q, &b->inner);
    }
    return FUN_140941970(a, b);
}
}   // namespace f4m_1409a5690

// @f4 0x1409a5790
namespace f4m_1409a5790 {
extern "C" uint8_t DAT_145a5cffc;

struct _1409a5790_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409a5790_InnerA {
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
    _1409a5790_Vec3 pos;
};

struct _1409a5790_InnerB {
    uint32_t u00;
    uint8_t pad04[24];
    _1409a5790_Vec3 pos;
};

struct _1409a5790_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409a5790_InnerA inner;
};

struct _1409a5790_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409a5790_InnerB inner;
};

struct _1409a5790_Query {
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
    _1409a5790_Vec3 pos;
};

extern "C" uint64_t FUN_140942b60(_1409a5790_Query* q, const _1409a5790_InnerB* bInner);
extern "C" uint64_t FUN_140941c00(const _1409a5790_ShapeA* a, const _1409a5790_ShapeB* b);

inline bool IsPairFlagSet_1409a5790(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_1409a5790(const _1409a5790_ShapeA* a, const _1409a5790_ShapeB* b) {
    if (IsPairFlagSet_1409a5790(a->flags) && IsPairFlagSet_1409a5790(b->flags)) {
        float f0c = a->inner.f0c;
        float f10 = a->inner.f10;
        _1409a5790_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409a5790_Query q;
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
        return FUN_140942b60(&q, &b->inner);
    }
    return FUN_140941c00(a, b);
}
}   // namespace f4m_1409a5790

// @f4 0x1409a5890
namespace f4m_1409a5890 {
// A shape's placement: a header, a 3x3 rotation and a translation.
struct ShapeTransform
{
    uint16_t unk00;
    uint8_t unk02;
    int8_t flags;
    uint32_t unk04;
    uint32_t unk08;
    float rotate[9];
    NiPoint3 translate;

    bool IsTransformed() const { return (static_cast<uint32_t>(flags) >> 1) & 1; }
};

struct ShapeOrigin;

struct ShapeOwner
{
    uint8_t unk00;
    uint8_t unk01;
    uint8_t unk02;
    int8_t flags;

    bool IsTransformed() const { return (static_cast<uint32_t>(flags) >> 1) & 1; }
    const ShapeOrigin* GetOrigin() const
    {
        return reinterpret_cast<const ShapeOrigin*>(reinterpret_cast<const uint8_t*>(this) + 0x10);
    }
};

inline const NiPoint3& GetOriginCenter(const ShapeOrigin* origin)
{
    return *reinterpret_cast<const NiPoint3*>(reinterpret_cast<const uint8_t*>(origin) + 0x60);
}

extern uint8_t DAT_145a5cffc;

void FUN_140941e90(const ShapeTransform* shape, const ShapeOwner* owner);
void FUN_140942df0(const ShapeTransform* shape, const ShapeOrigin* origin);

// When both are transformed, runs the query with the shape moved into the owner's origin space.
void FUN_1409a5890(const ShapeTransform* shape, const ShapeOwner* owner)
{
    if (shape->IsTransformed() && owner->IsTransformed())
    {
        const ShapeOrigin* origin = owner->GetOrigin();
        const NiPoint3& center = GetOriginCenter(origin);
        float x = shape->translate.x - center.x;
        float y = shape->translate.y - center.y;
        float z = shape->translate.z - center.z;
        ShapeTransform local;
        local.unk00 = 0;
        local.unk02 = DAT_145a5cffc;
        local.flags = 0;
        local.unk04 = shape->unk04;
        local.unk08 = shape->unk08;
        for (int i = 0; i < 9; ++i)
            local.rotate[i] = shape->rotate[i];
        local.translate.x = x;
        local.translate.y = y;
        local.translate.z = z;
        FUN_140942df0(&local, origin);
    }
    else
    {
        FUN_140941e90(shape, owner);
    }
}
}   // namespace f4m_1409a5890

// @f4 0x1409a5990
namespace f4m_1409a5990 {
extern "C" uint8_t DAT_145a5cffc;

struct _1409a5990_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409a5990_InnerA {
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
    _1409a5990_Vec3 pos;
};

struct _1409a5990_InnerB {
    uint32_t u00;
    uint8_t pad04[32];
    _1409a5990_Vec3 pos;
};

struct _1409a5990_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409a5990_InnerA inner;
};

struct _1409a5990_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409a5990_InnerB inner;
};

struct _1409a5990_Query {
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
    _1409a5990_Vec3 pos;
};

extern "C" uint64_t FUN_140943080(_1409a5990_Query* q, const _1409a5990_InnerB* bInner);
extern "C" uint64_t FUN_140942120(const _1409a5990_ShapeA* a, const _1409a5990_ShapeB* b);

inline bool IsPairFlagSet_1409a5990(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_1409a5990(const _1409a5990_ShapeA* a, const _1409a5990_ShapeB* b) {
    if (IsPairFlagSet_1409a5990(a->flags) && IsPairFlagSet_1409a5990(b->flags)) {
        float f0c = a->inner.f0c;
        float f10 = a->inner.f10;
        _1409a5990_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409a5990_Query q;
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
        return FUN_140943080(&q, &b->inner);
    }
    return FUN_140942120(a, b);
}
}   // namespace f4m_1409a5990

// @f4 0x1409a5a90
namespace f4m_1409a5a90 {
extern "C" uint8_t DAT_145a5cffc;

struct _1409a5a90_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409a5a90_InnerA {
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
    _1409a5a90_Vec3 pos;
};

struct _1409a5a90_InnerB {
    uint32_t u00;
    uint8_t pad04[36];
    _1409a5a90_Vec3 pos;
};

struct _1409a5a90_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409a5a90_InnerA inner;
};

struct _1409a5a90_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409a5a90_InnerB inner;
};

struct _1409a5a90_Query {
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
    _1409a5a90_Vec3 pos;
};

extern "C" uint64_t FUN_140943310(_1409a5a90_Query* q, const _1409a5a90_InnerB* bInner);
extern "C" uint64_t FUN_1409423b0(const _1409a5a90_ShapeA* a, const _1409a5a90_ShapeB* b);

inline bool IsPairFlagSet_1409a5a90(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_1409a5a90(const _1409a5a90_ShapeA* a, const _1409a5a90_ShapeB* b) {
    if (IsPairFlagSet_1409a5a90(a->flags) && IsPairFlagSet_1409a5a90(b->flags)) {
        float f0c = a->inner.f0c;
        float f10 = a->inner.f10;
        _1409a5a90_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409a5a90_Query q;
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
        return FUN_140943310(&q, &b->inner);
    }
    return FUN_1409423b0(a, b);
}
}   // namespace f4m_1409a5a90

// @f4 0x1409a5b90
namespace f4m_1409a5b90 {
extern "C" uint8_t DAT_145a5cffc;

struct _1409a5b90_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409a5b90_InnerA {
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
    _1409a5b90_Vec3 pos;
};

struct _1409a5b90_InnerB {
    uint32_t u00;
    uint8_t pad04[28];
    _1409a5b90_Vec3 pos;
};

struct _1409a5b90_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409a5b90_InnerA inner;
};

struct _1409a5b90_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409a5b90_InnerB inner;
};

struct _1409a5b90_Query {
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
    _1409a5b90_Vec3 pos;
};

extern "C" uint64_t FUN_1409435a0(_1409a5b90_Query* q, const _1409a5b90_InnerB* bInner);
extern "C" uint64_t FUN_140942640(const _1409a5b90_ShapeA* a, const _1409a5b90_ShapeB* b);

inline bool IsPairFlagSet_1409a5b90(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_1409a5b90(const _1409a5b90_ShapeA* a, const _1409a5b90_ShapeB* b) {
    if (IsPairFlagSet_1409a5b90(a->flags) && IsPairFlagSet_1409a5b90(b->flags)) {
        float f0c = a->inner.f0c;
        float f10 = a->inner.f10;
        _1409a5b90_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409a5b90_Query q;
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
        return FUN_1409435a0(&q, &b->inner);
    }
    return FUN_140942640(a, b);
}
}   // namespace f4m_1409a5b90

// @f4 0x1409a5c90
namespace f4m_1409a5c90 {
extern "C" uint8_t DAT_145a5cffc;

struct _1409a5c90_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409a5c90_InnerA {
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
    _1409a5c90_Vec3 pos;
};

struct _1409a5c90_InnerB {
    uint32_t u00;
    uint8_t pad04[12];
    _1409a5c90_Vec3 pos;
};

struct _1409a5c90_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409a5c90_InnerA inner;
};

struct _1409a5c90_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409a5c90_InnerB inner;
};

struct _1409a5c90_Query {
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
    _1409a5c90_Vec3 pos;
};

extern "C" uint64_t FUN_140943830(_1409a5c90_Query* q, const _1409a5c90_InnerB* bInner);
extern "C" uint64_t FUN_1409428d0(const _1409a5c90_ShapeA* a, const _1409a5c90_ShapeB* b);

inline bool IsPairFlagSet_1409a5c90(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_1409a5c90(const _1409a5c90_ShapeA* a, const _1409a5c90_ShapeB* b) {
    if (IsPairFlagSet_1409a5c90(a->flags) && IsPairFlagSet_1409a5c90(b->flags)) {
        float f0c = a->inner.f0c;
        float f10 = a->inner.f10;
        _1409a5c90_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409a5c90_Query q;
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
        return FUN_140943830(&q, &b->inner);
    }
    return FUN_1409428d0(a, b);
}
}   // namespace f4m_1409a5c90

// @f4 0x1409a5d90
namespace f4m_1409a5d90 {
extern "C" uint8_t DAT_145a5cffc;

struct _1409a5d90_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409a5d90_InnerA {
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
    _1409a5d90_Vec3 pos;
};

struct _1409a5d90_InnerB {
    uint32_t u00;
    uint8_t pad04[16];
    _1409a5d90_Vec3 pos;
};

struct _1409a5d90_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409a5d90_InnerA inner;
};

struct _1409a5d90_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409a5d90_InnerB inner;
};

struct _1409a5d90_Query {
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
    _1409a5d90_Vec3 pos;
};

extern "C" uint64_t FUN_14099e140(_1409a5d90_Query* q, const _1409a5d90_InnerB* bInner);
extern "C" uint64_t FUN_1409a1950(const _1409a5d90_ShapeA* a, const _1409a5d90_ShapeB* b);

inline bool IsPairFlagSet_1409a5d90(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_1409a5d90(const _1409a5d90_ShapeA* a, const _1409a5d90_ShapeB* b) {
    if (IsPairFlagSet_1409a5d90(a->flags) && IsPairFlagSet_1409a5d90(b->flags)) {
        float f0c = a->inner.f0c;
        float f10 = a->inner.f10;
        _1409a5d90_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409a5d90_Query q;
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
        return FUN_14099e140(&q, &b->inner);
    }
    return FUN_1409a1950(a, b);
}
}   // namespace f4m_1409a5d90

// @f4 0x1409a5e90
namespace f4m_1409a5e90 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_140942b60();

void FUN_1409a5e90(void)
{
    FUN_140942b60();
    return;
}
}   // namespace f4m_1409a5e90

// @f4 0x1409a5ea0
namespace f4m_1409a5ea0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_140942df0();

void FUN_1409a5ea0(void)
{
    FUN_140942df0();
    return;
}
}   // namespace f4m_1409a5ea0

// @f4 0x1409a5eb0
namespace f4m_1409a5eb0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_140943080();

void FUN_1409a5eb0(void)
{
    FUN_140943080();
    return;
}
}   // namespace f4m_1409a5eb0

// @f4 0x1409a5ec0
namespace f4m_1409a5ec0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_140943310();

void FUN_1409a5ec0(void)
{
    FUN_140943310();
    return;
}
}   // namespace f4m_1409a5ec0

// @f4 0x1409a5ed0
namespace f4m_1409a5ed0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_1409435a0();

void FUN_1409a5ed0(void)
{
    FUN_1409435a0();
    return;
}
}   // namespace f4m_1409a5ed0

// @f4 0x1409a5ee0
namespace f4m_1409a5ee0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_140943830();

void FUN_1409a5ee0(void)
{
    FUN_140943830();
    return;
}
}   // namespace f4m_1409a5ee0

// @f4 0x1409a5ef0
namespace f4m_1409a5ef0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_14099e140();

void FUN_1409a5ef0(void)
{
    FUN_14099e140();
    return;
}
}   // namespace f4m_1409a5ef0

// @f4 0x1409a5f00
namespace f4m_1409a5f00 {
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
    static float FUN_1409a5f00(const Shape& arShape1, const Shape& arShape2);
};
typedef SweptShape<SweptShape<Box> > SweptBox2;
}

extern float FUN_1409a6980(const CombatMathUtilities::Shape&, const CombatMathUtilities::Shape&);
extern float FUN_140943c90(const CombatMathUtilities::SweptBox2&, const CombatMathUtilities::SweptBox2&);

namespace CombatMathUtilities {
template<>
// src: PC_PDB_2019 0x1409a5f00
float CalculateDistanceDispatcher<SweptBox2, SweptBox2>::FUN_1409a5f00(const Shape& arShape1, const Shape& arShape2)
{
    const SweptBox2& first = static_cast<const SweptBox2&>(arShape1);
    const SweptBox2& second = static_cast<const SweptBox2&>(arShape2);
    if (first.HasFlag(1) && second.HasFlag(1)) {
        SweptBox2 relative(first.shape, first.sweep - second.sweep);
        return FUN_1409a6980(relative, second.shape);
    }
    return FUN_140943c90(first, second);
}
}
}   // namespace f4m_1409a5f00
