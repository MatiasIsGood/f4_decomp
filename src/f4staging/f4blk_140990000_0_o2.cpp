// src/f4staging/f4blk_140990000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140990310
namespace f4m_140990310 {
struct Vector3 {
    float x;
    float y;
    float z;
};

struct Segment {
    uint16_t flags;
    uint8_t flag2;
    uint8_t flag3;
    Vector3 start;
    Vector3 delta;
    float lengthSquared;
    float extra;
};

struct SegmentSource {
    char header[8];
    Vector3 origin;
    float extra;
    Vector3 extent;
};

extern uint8_t DAT_145a5cfb8;
uint64_t FUN_140914fe0(void* context, Segment* segment);

// Builds a segment from an origin, an extent and a scalar, then passes it on.
uint64_t FUN_140990310(void* context, SegmentSource* source) {
    Segment segment;
    float startX = source->origin.x;
    float startY = source->origin.y;
    float startZ = source->origin.z;
    float endX = startX + source->extent.x;
    float endY = startY + source->extent.y;
    float endZ = startZ + source->extent.z;
    float dx = endX - startX;
    float dy = endY - startY;
    float dz = endZ - startZ;
    segment.flags = 0;
    segment.flag2 = DAT_145a5cfb8;
    segment.flag3 = 0;
    segment.start.x = startX;
    segment.start.y = startY;
    segment.start.z = startZ;
    segment.delta.x = dx;
    segment.delta.y = dy;
    segment.delta.z = dz;
    segment.lengthSquared = dx * dx + dy * dy + dz * dz;
    segment.extra = source->extra;
    return FUN_140914fe0(context, &segment);
}
}   // namespace f4m_140990310

// @f4 0x140990550
namespace f4m_140990550 {
struct Vector3 {
    float x;
    float y;
    float z;
};

struct Segment {
    uint16_t flags;
    uint8_t flag2;
    uint8_t flag3;
    Vector3 start;
    Vector3 delta;
    float lengthSquared;
    float extra;
};

struct SegmentSource {
    char header[8];
    Vector3 origin;
    float extra;
    Vector3 extent;
};

extern uint8_t DAT_145a5cfb8;
uint64_t FUN_1409193e0(void* context, Segment* segment);

// Builds a segment from an origin, an extent and a scalar, then passes it on.
uint64_t FUN_140990550(void* context, SegmentSource* source) {
    Segment segment;
    float startX = source->origin.x;
    float startY = source->origin.y;
    float startZ = source->origin.z;
    float endX = startX + source->extent.x;
    float endY = startY + source->extent.y;
    float endZ = startZ + source->extent.z;
    float dx = endX - startX;
    float dy = endY - startY;
    float dz = endZ - startZ;
    segment.flags = 0;
    segment.flag2 = DAT_145a5cfb8;
    segment.flag3 = 0;
    segment.start.x = startX;
    segment.start.y = startY;
    segment.start.z = startZ;
    segment.delta.x = dx;
    segment.delta.y = dy;
    segment.delta.z = dz;
    segment.lengthSquared = dx * dx + dy * dy + dz * dz;
    segment.extra = source->extra;
    return FUN_1409193e0(context, &segment);
}
}   // namespace f4m_140990550

// @f4 0x140990c10
namespace f4m_140990c10 {
extern "C" uint8_t DAT_145a5cffc;

struct _140990c10_Vec3 {
    float x;
    float y;
    float z;
};

struct _140990c10_InnerA {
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
    _140990c10_Vec3 pos;
};

struct _140990c10_InnerB {
    uint32_t u00;
    uint8_t pad04[0x28];
    _140990c10_Vec3 pos;
};

struct _140990c10_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _140990c10_InnerA inner;
};

struct _140990c10_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _140990c10_InnerB inner;
};

struct _140990c10_Query {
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
    _140990c10_Vec3 pos;
};

extern "C" uint64_t FUN_140991310(_140990c10_Query* q, const _140990c10_InnerB* bInner);
extern "C" uint64_t FUN_1408ce760(const _140990c10_ShapeA* a, const _140990c10_ShapeB* b);

inline bool IsPairFlagSet_140990c10(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_140990c10(const _140990c10_ShapeA* a, const _140990c10_ShapeB* b) {
    if (IsPairFlagSet_140990c10(a->flags) && IsPairFlagSet_140990c10(b->flags)) {
        float f0c = a->inner.f0c;
        float f10 = a->inner.f10;
        _140990c10_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _140990c10_Query q;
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
        return FUN_140991310(&q, &b->inner);
    }
    return FUN_1408ce760(a, b);
}
}   // namespace f4m_140990c10

// @f4 0x140990d10
namespace f4m_140990d10 {
extern "C" uint8_t DAT_145a5cffc;

struct _140990d10_Vec3 {
    float x;
    float y;
    float z;
};

struct _140990d10_InnerA {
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
    _140990d10_Vec3 pos;
};

struct _140990d10_InnerB {
    uint32_t u00;
    uint8_t pad04[124];
    _140990d10_Vec3 pos;
};

struct _140990d10_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _140990d10_InnerA inner;
};

struct _140990d10_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    uint8_t pad04[12];
    _140990d10_InnerB inner;
};

struct _140990d10_Query {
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
    _140990d10_Vec3 pos;
};

extern "C" uint64_t FUN_140991410(_140990d10_Query* q, const _140990d10_InnerB* bInner);
extern "C" uint64_t FUN_1408cead0(const _140990d10_ShapeA* a, const _140990d10_ShapeB* b);

inline bool IsPairFlagSet_140990d10(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_140990d10(const _140990d10_ShapeA* a, const _140990d10_ShapeB* b) {
    if (IsPairFlagSet_140990d10(a->flags) && IsPairFlagSet_140990d10(b->flags)) {
        float f0c = a->inner.f0c;
        float f10 = a->inner.f10;
        _140990d10_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _140990d10_Query q;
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
        return FUN_140991410(&q, &b->inner);
    }
    return FUN_1408cead0(a, b);
}
}   // namespace f4m_140990d10

// @f4 0x140990e10
namespace f4m_140990e10 {
extern "C" uint8_t DAT_145a5cffc;

struct _140990e10_Vec3 {
    float x;
    float y;
    float z;
};

struct _140990e10_InnerA {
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
    _140990e10_Vec3 pos;
};

struct _140990e10_InnerB {
    uint32_t u00;
    uint8_t pad04[48];
    _140990e10_Vec3 pos;
};

struct _140990e10_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _140990e10_InnerA inner;
};

struct _140990e10_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _140990e10_InnerB inner;
};

struct _140990e10_Query {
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
    _140990e10_Vec3 pos;
};

extern "C" uint64_t FUN_140991510(_140990e10_Query* q, const _140990e10_InnerB* bInner);
extern "C" uint64_t FUN_1408cee40(const _140990e10_ShapeA* a, const _140990e10_ShapeB* b);

inline bool IsPairFlagSet_140990e10(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_140990e10(const _140990e10_ShapeA* a, const _140990e10_ShapeB* b) {
    if (IsPairFlagSet_140990e10(a->flags) && IsPairFlagSet_140990e10(b->flags)) {
        float f0c = a->inner.f0c;
        float f10 = a->inner.f10;
        _140990e10_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _140990e10_Query q;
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
        return FUN_140991510(&q, &b->inner);
    }
    return FUN_1408cee40(a, b);
}
}   // namespace f4m_140990e10

// @f4 0x140990f10
namespace f4m_140990f10 {
extern "C" uint8_t DAT_145a5cffc;

struct _140990f10_Vec3 {
    float x;
    float y;
    float z;
};

struct _140990f10_InnerA {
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
    _140990f10_Vec3 pos;
};

struct _140990f10_InnerB {
    uint32_t u00;
    uint8_t pad04[52];
    _140990f10_Vec3 pos;
};

struct _140990f10_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _140990f10_InnerA inner;
};

struct _140990f10_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _140990f10_InnerB inner;
};

struct _140990f10_Query {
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
    _140990f10_Vec3 pos;
};

extern "C" uint64_t FUN_140991610(_140990f10_Query* q, const _140990f10_InnerB* bInner);
extern "C" uint64_t FUN_1408cf1b0(const _140990f10_ShapeA* a, const _140990f10_ShapeB* b);

inline bool IsPairFlagSet_140990f10(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_140990f10(const _140990f10_ShapeA* a, const _140990f10_ShapeB* b) {
    if (IsPairFlagSet_140990f10(a->flags) && IsPairFlagSet_140990f10(b->flags)) {
        float f0c = a->inner.f0c;
        float f10 = a->inner.f10;
        _140990f10_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _140990f10_Query q;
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
        return FUN_140991610(&q, &b->inner);
    }
    return FUN_1408cf1b0(a, b);
}
}   // namespace f4m_140990f10
