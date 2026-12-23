// src/f4staging/f4blk_1409a0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1409ab020
namespace f4m_1409ab020 {
extern "C" uint8_t DAT_145a5cff0;

struct _1409ab020_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409ab020_InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    _1409ab020_Vec3 pos;
};

struct _1409ab020_InnerB {
    uint32_t u00;
    uint8_t pad04[52];
    _1409ab020_Vec3 pos;
};

struct _1409ab020_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409ab020_InnerA inner;
};

struct _1409ab020_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409ab020_InnerB inner;
};

struct _1409ab020_Query {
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
    _1409ab020_Vec3 pos;
};

extern "C" uint64_t FUN_1409ab560(_1409ab020_Query* q, const _1409ab020_InnerB* bInner);
extern "C" uint64_t FUN_1409540f0(const _1409ab020_ShapeA* a, const _1409ab020_ShapeB* b);

inline bool IsPairFlagSet_1409ab020(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_1409ab020(const _1409ab020_ShapeA* a, const _1409ab020_ShapeB* b) {
    if (IsPairFlagSet_1409ab020(a->flags) && IsPairFlagSet_1409ab020(b->flags)) {
        float f0c = a->inner.f0c;
        float f10 = a->inner.f10;
        _1409ab020_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409ab020_Query q;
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
        return FUN_1409ab560(&q, &b->inner);
    }
    return FUN_1409540f0(a, b);
}
}   // namespace f4m_1409ab020

// @f4 0x1409ab100
namespace f4m_1409ab100 {
extern "C" uint8_t DAT_145a5cff0;

struct _1409ab100_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409ab100_InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    _1409ab100_Vec3 pos;
};

struct _1409ab100_InnerB {
    uint32_t u00;
    uint8_t pad04[44];
    _1409ab100_Vec3 pos;
};

struct _1409ab100_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409ab100_InnerA inner;
};

struct _1409ab100_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409ab100_InnerB inner;
};

struct _1409ab100_Query {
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
    _1409ab100_Vec3 pos;
};

extern "C" uint64_t FUN_1409ab640(_1409ab100_Query* q, const _1409ab100_InnerB* bInner);
extern "C" uint64_t FUN_140954380(const _1409ab100_ShapeA* a, const _1409ab100_ShapeB* b);

inline bool IsPairFlagSet_1409ab100(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_1409ab100(const _1409ab100_ShapeA* a, const _1409ab100_ShapeB* b) {
    if (IsPairFlagSet_1409ab100(a->flags) && IsPairFlagSet_1409ab100(b->flags)) {
        float f0c = a->inner.f0c;
        float f10 = a->inner.f10;
        _1409ab100_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409ab100_Query q;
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
        return FUN_1409ab640(&q, &b->inner);
    }
    return FUN_140954380(a, b);
}
}   // namespace f4m_1409ab100

// @f4 0x1409ab1e0
namespace f4m_1409ab1e0 {
extern "C" uint8_t DAT_145a5cff0;

struct _1409ab1e0_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409ab1e0_InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    _1409ab1e0_Vec3 pos;
};

struct _1409ab1e0_InnerB {
    uint32_t u00;
    uint8_t pad04[28];
    _1409ab1e0_Vec3 pos;
};

struct _1409ab1e0_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409ab1e0_InnerA inner;
};

struct _1409ab1e0_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409ab1e0_InnerB inner;
};

struct _1409ab1e0_Query {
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
    _1409ab1e0_Vec3 pos;
};

extern "C" uint64_t FUN_1409ab720(_1409ab1e0_Query* q, const _1409ab1e0_InnerB* bInner);
extern "C" uint64_t FUN_140954610(const _1409ab1e0_ShapeA* a, const _1409ab1e0_ShapeB* b);

inline bool IsPairFlagSet_1409ab1e0(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_1409ab1e0(const _1409ab1e0_ShapeA* a, const _1409ab1e0_ShapeB* b) {
    if (IsPairFlagSet_1409ab1e0(a->flags) && IsPairFlagSet_1409ab1e0(b->flags)) {
        float f0c = a->inner.f0c;
        float f10 = a->inner.f10;
        _1409ab1e0_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409ab1e0_Query q;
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
        return FUN_1409ab720(&q, &b->inner);
    }
    return FUN_140954610(a, b);
}
}   // namespace f4m_1409ab1e0

// @f4 0x1409ab2c0
namespace f4m_1409ab2c0 {
extern "C" uint8_t DAT_145a5cff0;

struct _1409ab2c0_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409ab2c0_InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    _1409ab2c0_Vec3 pos;
};

struct _1409ab2c0_InnerB {
    uint32_t u00;
    uint8_t pad04[24];
    _1409ab2c0_Vec3 pos;
};

struct _1409ab2c0_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409ab2c0_InnerA inner;
};

struct _1409ab2c0_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409ab2c0_InnerB inner;
};

struct _1409ab2c0_Query {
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
    _1409ab2c0_Vec3 pos;
};

extern "C" uint64_t FUN_140955800(_1409ab2c0_Query* q, const _1409ab2c0_InnerB* bInner);
extern "C" uint64_t FUN_1409548a0(const _1409ab2c0_ShapeA* a, const _1409ab2c0_ShapeB* b);

inline bool IsPairFlagSet_1409ab2c0(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_1409ab2c0(const _1409ab2c0_ShapeA* a, const _1409ab2c0_ShapeB* b) {
    if (IsPairFlagSet_1409ab2c0(a->flags) && IsPairFlagSet_1409ab2c0(b->flags)) {
        float f0c = a->inner.f0c;
        float f10 = a->inner.f10;
        _1409ab2c0_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409ab2c0_Query q;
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
        return FUN_140955800(&q, &b->inner);
    }
    return FUN_1409548a0(a, b);
}
}   // namespace f4m_1409ab2c0

// @f4 0x1409ab3a0
namespace f4m_1409ab3a0 {
extern "C" uint8_t DAT_145a5cff0;

struct _1409ab3a0_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409ab3a0_InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    _1409ab3a0_Vec3 pos;
};

struct _1409ab3a0_InnerB {
    uint32_t u00;
    uint8_t pad04[92];
    _1409ab3a0_Vec3 pos;
};

struct _1409ab3a0_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409ab3a0_InnerA inner;
};

struct _1409ab3a0_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    uint8_t pad04[12];
    _1409ab3a0_InnerB inner;
};

struct _1409ab3a0_Query {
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
    _1409ab3a0_Vec3 pos;
};

extern "C" uint64_t FUN_140955a90(_1409ab3a0_Query* q, const _1409ab3a0_InnerB* bInner);
extern "C" uint64_t FUN_140954b30(const _1409ab3a0_ShapeA* a, const _1409ab3a0_ShapeB* b);

inline bool IsPairFlagSet_1409ab3a0(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_1409ab3a0(const _1409ab3a0_ShapeA* a, const _1409ab3a0_ShapeB* b) {
    if (IsPairFlagSet_1409ab3a0(a->flags) && IsPairFlagSet_1409ab3a0(b->flags)) {
        float f0c = a->inner.f0c;
        float f10 = a->inner.f10;
        _1409ab3a0_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409ab3a0_Query q;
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
        return FUN_140955a90(&q, &b->inner);
    }
    return FUN_140954b30(a, b);
}
}   // namespace f4m_1409ab3a0

// @f4 0x1409ab480
namespace f4m_1409ab480 {
extern "C" uint8_t DAT_145a5cff0;

struct _1409ab480_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409ab480_InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    _1409ab480_Vec3 pos;
};

struct _1409ab480_InnerB {
    uint32_t u00;
    uint8_t pad04[32];
    _1409ab480_Vec3 pos;
};

struct _1409ab480_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409ab480_InnerA inner;
};

struct _1409ab480_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409ab480_InnerB inner;
};

struct _1409ab480_Query {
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
    _1409ab480_Vec3 pos;
};

extern "C" uint64_t FUN_140955d20(_1409ab480_Query* q, const _1409ab480_InnerB* bInner);
extern "C" uint64_t FUN_140954dc0(const _1409ab480_ShapeA* a, const _1409ab480_ShapeB* b);

inline bool IsPairFlagSet_1409ab480(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_1409ab480(const _1409ab480_ShapeA* a, const _1409ab480_ShapeB* b) {
    if (IsPairFlagSet_1409ab480(a->flags) && IsPairFlagSet_1409ab480(b->flags)) {
        float f0c = a->inner.f0c;
        float f10 = a->inner.f10;
        _1409ab480_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409ab480_Query q;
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
        return FUN_140955d20(&q, &b->inner);
    }
    return FUN_140954dc0(a, b);
}
}   // namespace f4m_1409ab480

// @f4 0x1409ab560
namespace f4m_1409ab560 {
struct ShapeHeader {
    uint16_t kind;
    uint8_t filter;
    int8_t flags;

    bool HasLocalOrigin() const
    {
        return (static_cast<uint8_t>(static_cast<uint32_t>(flags) >> 1) & 1) ? true : false;
    }
};

struct Point3 {
    float x, y, z;

    Point3 operator-(const Point3& other) const
    {
        Point3 difference = { x - other.x, y - other.y, z - other.z };
        return difference;
    }
};

struct SourcePayload {
    uint32_t shapeId;
    uint32_t materialId;
    float radius;
    Point3 axis;
    Point3 extent;
    Point3 origin;
};

struct SourceShape {
    ShapeHeader header;
    SourcePayload payload;
};

struct TargetPayload {
    uint32_t geometryTag;
    Point3 lower;
    Point3 upper;
    Point3 orientation;
    Point3 origin;
};

struct TargetShape {
    ShapeHeader header;
    TargetPayload payload;
};

extern uint8_t DAT_145a5cff0;
bool FUN_140955050(const SourceShape*, const TargetShape*);
bool FUN_140955fb0(const SourceShape*, const TargetPayload*);

bool FUN_1409ab560(const SourceShape* first, const TargetShape* second)
{
    if (first->header.HasLocalOrigin() && second->header.HasLocalOrigin()) {
        const TargetPayload& relativeTo = second->payload;
        const SourcePayload& source = first->payload;
        const Point3 relativeOrigin = source.origin - relativeTo.origin;
        SourceShape local = {
            { 0, DAT_145a5cff0, 0 },
            {
                source.shapeId, source.materialId, source.radius,
                { source.axis.x, source.axis.y, source.axis.z },
                { source.extent.x, source.extent.y, source.extent.z },
                { relativeOrigin.x, relativeOrigin.y, relativeOrigin.z }
            }
        };
        return FUN_140955fb0(&local, &relativeTo);
    }

    return FUN_140955050(first, second);
}
}   // namespace f4m_1409ab560

// @f4 0x1409ab640
namespace f4m_1409ab640 {
extern "C" uint8_t DAT_145a5cff0;

struct _1409ab640_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409ab640_InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    _1409ab640_Vec3 pos;
};

struct _1409ab640_InnerB {
    uint32_t u00;
    uint8_t pad04[28];
    _1409ab640_Vec3 pos;
};

struct _1409ab640_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409ab640_InnerA inner;
};

struct _1409ab640_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409ab640_InnerB inner;
};

struct _1409ab640_Query {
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
    _1409ab640_Vec3 pos;
};

extern "C" uint64_t FUN_140956240(_1409ab640_Query* q, const _1409ab640_InnerB* bInner);
extern "C" uint64_t FUN_1409552e0(const _1409ab640_ShapeA* a, const _1409ab640_ShapeB* b);

inline bool IsPairFlagSet_1409ab640(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_1409ab640(const _1409ab640_ShapeA* a, const _1409ab640_ShapeB* b) {
    if (IsPairFlagSet_1409ab640(a->flags) && IsPairFlagSet_1409ab640(b->flags)) {
        float f0c = a->inner.f0c;
        float f10 = a->inner.f10;
        _1409ab640_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409ab640_Query q;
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
        return FUN_140956240(&q, &b->inner);
    }
    return FUN_1409552e0(a, b);
}
}   // namespace f4m_1409ab640

// @f4 0x1409ab720
namespace f4m_1409ab720 {
extern "C" uint8_t DAT_145a5cff0;

struct _1409ab720_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409ab720_InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    _1409ab720_Vec3 pos;
};

struct _1409ab720_InnerB {
    uint32_t u00;
    uint8_t pad04[12];
    _1409ab720_Vec3 pos;
};

struct _1409ab720_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409ab720_InnerA inner;
};

struct _1409ab720_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409ab720_InnerB inner;
};

struct _1409ab720_Query {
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
    _1409ab720_Vec3 pos;
};

extern "C" uint64_t FUN_1409564d0(_1409ab720_Query* q, const _1409ab720_InnerB* bInner);
extern "C" uint64_t FUN_140955570(const _1409ab720_ShapeA* a, const _1409ab720_ShapeB* b);

inline bool IsPairFlagSet_1409ab720(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_1409ab720(const _1409ab720_ShapeA* a, const _1409ab720_ShapeB* b) {
    if (IsPairFlagSet_1409ab720(a->flags) && IsPairFlagSet_1409ab720(b->flags)) {
        float f0c = a->inner.f0c;
        float f10 = a->inner.f10;
        _1409ab720_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409ab720_Query q;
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
        return FUN_1409564d0(&q, &b->inner);
    }
    return FUN_140955570(a, b);
}
}   // namespace f4m_1409ab720

// @f4 0x1409ab800
namespace f4m_1409ab800 {
extern "C" uint8_t DAT_145a5cff0;

struct _1409ab800_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409ab800_InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    _1409ab800_Vec3 pos;
};

struct _1409ab800_InnerB {
    uint32_t u00;
    uint8_t pad04[16];
    _1409ab800_Vec3 pos;
};

struct _1409ab800_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409ab800_InnerA inner;
};

struct _1409ab800_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409ab800_InnerB inner;
};

struct _1409ab800_Query {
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
    _1409ab800_Vec3 pos;
};

extern "C" uint64_t FUN_14099ee80(_1409ab800_Query* q, const _1409ab800_InnerB* bInner);
extern "C" uint64_t FUN_1409a2490(const _1409ab800_ShapeA* a, const _1409ab800_ShapeB* b);

inline bool IsPairFlagSet_1409ab800(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_1409ab800(const _1409ab800_ShapeA* a, const _1409ab800_ShapeB* b) {
    if (IsPairFlagSet_1409ab800(a->flags) && IsPairFlagSet_1409ab800(b->flags)) {
        float f0c = a->inner.f0c;
        float f10 = a->inner.f10;
        _1409ab800_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409ab800_Query q;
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
        return FUN_14099ee80(&q, &b->inner);
    }
    return FUN_1409a2490(a, b);
}
}   // namespace f4m_1409ab800

// @f4 0x1409ab8e0
namespace f4m_1409ab8e0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_140955800();

void FUN_1409ab8e0(void)
{
    FUN_140955800();
    return;
}
}   // namespace f4m_1409ab8e0

// @f4 0x1409ab8f0
namespace f4m_1409ab8f0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_140955a90();

void FUN_1409ab8f0(void)
{
    FUN_140955a90();
    return;
}
}   // namespace f4m_1409ab8f0

// @f4 0x1409ab900
namespace f4m_1409ab900 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_140955d20();

void FUN_1409ab900(void)
{
    FUN_140955d20();
    return;
}
}   // namespace f4m_1409ab900

// @f4 0x1409ab910
namespace f4m_1409ab910 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_140955fb0();

void FUN_1409ab910(void)
{
    FUN_140955fb0();
    return;
}
}   // namespace f4m_1409ab910

// @f4 0x1409ab920
namespace f4m_1409ab920 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_140956240();

void FUN_1409ab920(void)
{
    FUN_140956240();
    return;
}
}   // namespace f4m_1409ab920

// @f4 0x1409ab930
namespace f4m_1409ab930 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_1409564d0();

void FUN_1409ab930(void)
{
    FUN_1409564d0();
    return;
}
}   // namespace f4m_1409ab930

// @f4 0x1409ab940
namespace f4m_1409ab940 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_14099ee80();

void FUN_1409ab940(void)
{
    FUN_14099ee80();
    return;
}
}   // namespace f4m_1409ab940

// @f4 0x1409ab950
namespace f4m_1409ab950 {
extern "C" uint8_t DAT_145a5cfe4;

struct _1409ab950_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409ab950_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    _1409ab950_Vec3 pos;
};

struct _1409ab950_InnerB {
    uint32_t u00;
    uint8_t pad04[24];
    _1409ab950_Vec3 pos;
};

struct _1409ab950_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409ab950_InnerA inner;
};

struct _1409ab950_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409ab950_InnerB inner;
};

struct _1409ab950_Query {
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
    _1409ab950_Vec3 pos;
};

extern "C" uint64_t FUN_140958a40(_1409ab950_Query* q, const _1409ab950_InnerB* bInner);
extern "C" uint64_t FUN_140956760(const _1409ab950_ShapeA* a, const _1409ab950_ShapeB* b);

inline bool IsPairFlagSet_1409ab950(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_1409ab950(const _1409ab950_ShapeA* a, const _1409ab950_ShapeB* b) {
    if (IsPairFlagSet_1409ab950(a->flags) && IsPairFlagSet_1409ab950(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _1409ab950_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409ab950_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = DAT_145a5cfe4;
        q.u04 = a->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = a->inner.f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return FUN_140958a40(&q, &b->inner);
    }
    return FUN_140956760(a, b);
}
}   // namespace f4m_1409ab950

// @f4 0x1409aba20
namespace f4m_1409aba20 {
extern "C" uint8_t DAT_145a5cfe4;

struct _1409aba20_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409aba20_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    _1409aba20_Vec3 pos;
};

struct _1409aba20_InnerB {
    uint32_t u00;
    uint8_t pad04[40];
    _1409aba20_Vec3 pos;
};

struct _1409aba20_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409aba20_InnerA inner;
};

struct _1409aba20_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409aba20_InnerB inner;
};

struct _1409aba20_Query {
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
    _1409aba20_Vec3 pos;
};

extern "C" uint64_t FUN_1409ab950(_1409aba20_Query* q, const _1409aba20_InnerB* bInner);
extern "C" uint64_t FUN_1409569f0(const _1409aba20_ShapeA* a, const _1409aba20_ShapeB* b);

inline bool IsPairFlagSet_1409aba20(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_1409aba20(const _1409aba20_ShapeA* a, const _1409aba20_ShapeB* b) {
    if (IsPairFlagSet_1409aba20(a->flags) && IsPairFlagSet_1409aba20(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _1409aba20_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409aba20_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = DAT_145a5cfe4;
        q.u04 = a->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = a->inner.f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return FUN_1409ab950(&q, &b->inner);
    }
    return FUN_1409569f0(a, b);
}
}   // namespace f4m_1409aba20

// @f4 0x1409abaf0
namespace f4m_1409abaf0 {
extern "C" uint8_t DAT_145a5cfe4;

struct _1409abaf0_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409abaf0_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    _1409abaf0_Vec3 pos;
};

struct _1409abaf0_InnerB {
    uint32_t u00;
    uint8_t pad04[124];
    _1409abaf0_Vec3 pos;
};

struct _1409abaf0_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409abaf0_InnerA inner;
};

struct _1409abaf0_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    uint8_t pad04[12];
    _1409abaf0_InnerB inner;
};

struct _1409abaf0_Query {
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
    _1409abaf0_Vec3 pos;
};

extern "C" uint64_t FUN_1409abfe0(_1409abaf0_Query* q, const _1409abaf0_InnerB* bInner);
extern "C" uint64_t FUN_140956c80(const _1409abaf0_ShapeA* a, const _1409abaf0_ShapeB* b);

inline bool IsPairFlagSet_1409abaf0(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_1409abaf0(const _1409abaf0_ShapeA* a, const _1409abaf0_ShapeB* b) {
    if (IsPairFlagSet_1409abaf0(a->flags) && IsPairFlagSet_1409abaf0(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _1409abaf0_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409abaf0_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = DAT_145a5cfe4;
        q.u04 = a->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = a->inner.f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return FUN_1409abfe0(&q, &b->inner);
    }
    return FUN_140956c80(a, b);
}
}   // namespace f4m_1409abaf0

// @f4 0x1409abbd0
namespace f4m_1409abbd0 {
extern "C" uint8_t DAT_145a5cfe4;

struct _1409abbd0_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409abbd0_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    _1409abbd0_Vec3 pos;
};

struct _1409abbd0_InnerB {
    uint32_t u00;
    uint8_t pad04[48];
    _1409abbd0_Vec3 pos;
};

struct _1409abbd0_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409abbd0_InnerA inner;
};

struct _1409abbd0_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409abbd0_InnerB inner;
};

struct _1409abbd0_Query {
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
    _1409abbd0_Vec3 pos;
};

extern "C" uint64_t FUN_1409ac0b0(_1409abbd0_Query* q, const _1409abbd0_InnerB* bInner);
extern "C" uint64_t FUN_140956f10(const _1409abbd0_ShapeA* a, const _1409abbd0_ShapeB* b);

inline bool IsPairFlagSet_1409abbd0(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_1409abbd0(const _1409abbd0_ShapeA* a, const _1409abbd0_ShapeB* b) {
    if (IsPairFlagSet_1409abbd0(a->flags) && IsPairFlagSet_1409abbd0(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _1409abbd0_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409abbd0_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = DAT_145a5cfe4;
        q.u04 = a->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = a->inner.f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return FUN_1409ac0b0(&q, &b->inner);
    }
    return FUN_140956f10(a, b);
}
}   // namespace f4m_1409abbd0

// @f4 0x1409abca0
namespace f4m_1409abca0 {
extern "C" uint8_t DAT_145a5cfe4;

struct _1409abca0_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409abca0_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    _1409abca0_Vec3 pos;
};

struct _1409abca0_InnerB {
    uint32_t u00;
    uint8_t pad04[52];
    _1409abca0_Vec3 pos;
};

struct _1409abca0_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409abca0_InnerA inner;
};

struct _1409abca0_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409abca0_InnerB inner;
};

struct _1409abca0_Query {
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
    _1409abca0_Vec3 pos;
};

extern "C" uint64_t FUN_1409ac180(_1409abca0_Query* q, const _1409abca0_InnerB* bInner);
extern "C" uint64_t FUN_1409571a0(const _1409abca0_ShapeA* a, const _1409abca0_ShapeB* b);

inline bool IsPairFlagSet_1409abca0(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_1409abca0(const _1409abca0_ShapeA* a, const _1409abca0_ShapeB* b) {
    if (IsPairFlagSet_1409abca0(a->flags) && IsPairFlagSet_1409abca0(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _1409abca0_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409abca0_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = DAT_145a5cfe4;
        q.u04 = a->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = a->inner.f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return FUN_1409ac180(&q, &b->inner);
    }
    return FUN_1409571a0(a, b);
}
}   // namespace f4m_1409abca0

// @f4 0x1409abd70
namespace f4m_1409abd70 {
extern "C" uint8_t DAT_145a5cfe4;

struct _1409abd70_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409abd70_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    _1409abd70_Vec3 pos;
};

struct _1409abd70_InnerB {
    uint32_t u00;
    uint8_t pad04[44];
    _1409abd70_Vec3 pos;
};

struct _1409abd70_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409abd70_InnerA inner;
};

struct _1409abd70_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409abd70_InnerB inner;
};

struct _1409abd70_Query {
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
    _1409abd70_Vec3 pos;
};

extern "C" uint64_t FUN_1409ac250(_1409abd70_Query* q, const _1409abd70_InnerB* bInner);
extern "C" uint64_t FUN_140957430(const _1409abd70_ShapeA* a, const _1409abd70_ShapeB* b);

inline bool IsPairFlagSet_1409abd70(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_1409abd70(const _1409abd70_ShapeA* a, const _1409abd70_ShapeB* b) {
    if (IsPairFlagSet_1409abd70(a->flags) && IsPairFlagSet_1409abd70(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _1409abd70_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409abd70_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = DAT_145a5cfe4;
        q.u04 = a->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = a->inner.f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return FUN_1409ac250(&q, &b->inner);
    }
    return FUN_140957430(a, b);
}
}   // namespace f4m_1409abd70

// @f4 0x1409abe40
namespace f4m_1409abe40 {
extern "C" uint8_t DAT_145a5cfe4;

struct _1409abe40_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409abe40_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    _1409abe40_Vec3 pos;
};

struct _1409abe40_InnerB {
    uint32_t u00;
    uint8_t pad04[28];
    _1409abe40_Vec3 pos;
};

struct _1409abe40_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409abe40_InnerA inner;
};

struct _1409abe40_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409abe40_InnerB inner;
};

struct _1409abe40_Query {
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
    _1409abe40_Vec3 pos;
};

extern "C" uint64_t FUN_1409ac320(_1409abe40_Query* q, const _1409abe40_InnerB* bInner);
extern "C" uint64_t FUN_1409576c0(const _1409abe40_ShapeA* a, const _1409abe40_ShapeB* b);

inline bool IsPairFlagSet_1409abe40(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_1409abe40(const _1409abe40_ShapeA* a, const _1409abe40_ShapeB* b) {
    if (IsPairFlagSet_1409abe40(a->flags) && IsPairFlagSet_1409abe40(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _1409abe40_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409abe40_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = DAT_145a5cfe4;
        q.u04 = a->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = a->inner.f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return FUN_1409ac320(&q, &b->inner);
    }
    return FUN_1409576c0(a, b);
}
}   // namespace f4m_1409abe40

// @f4 0x1409abf10
namespace f4m_1409abf10 {
extern "C" uint8_t DAT_145a5cfe4;

struct _1409abf10_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409abf10_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    _1409abf10_Vec3 pos;
};

struct _1409abf10_InnerB {
    uint32_t u00;
    uint8_t pad04[32];
    _1409abf10_Vec3 pos;
};

struct _1409abf10_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409abf10_InnerA inner;
};

struct _1409abf10_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409abf10_InnerB inner;
};

struct _1409abf10_Query {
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
    _1409abf10_Vec3 pos;
};

extern "C" uint64_t FUN_1409ac3f0(_1409abf10_Query* q, const _1409abf10_InnerB* bInner);
extern "C" uint64_t FUN_140957950(const _1409abf10_ShapeA* a, const _1409abf10_ShapeB* b);

inline bool IsPairFlagSet_1409abf10(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_1409abf10(const _1409abf10_ShapeA* a, const _1409abf10_ShapeB* b) {
    if (IsPairFlagSet_1409abf10(a->flags) && IsPairFlagSet_1409abf10(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _1409abf10_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409abf10_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = DAT_145a5cfe4;
        q.u04 = a->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = a->inner.f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return FUN_1409ac3f0(&q, &b->inner);
    }
    return FUN_140957950(a, b);
}
}   // namespace f4m_1409abf10

// @f4 0x1409abfe0
namespace f4m_1409abfe0 {
extern "C" uint8_t DAT_145a5cfe4;

struct _1409abfe0_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409abfe0_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    _1409abfe0_Vec3 pos;
};

struct _1409abfe0_InnerB {
    uint32_t u00;
    uint8_t pad04[92];
    _1409abfe0_Vec3 pos;
};

struct _1409abfe0_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409abfe0_InnerA inner;
};

struct _1409abfe0_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    uint8_t pad04[12];
    _1409abfe0_InnerB inner;
};

struct _1409abfe0_Query {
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
    _1409abfe0_Vec3 pos;
};

extern "C" uint64_t FUN_140958eb0(_1409abfe0_Query* q, const _1409abfe0_InnerB* bInner);
extern "C" uint64_t FUN_140957be0(const _1409abfe0_ShapeA* a, const _1409abfe0_ShapeB* b);

inline bool IsPairFlagSet_1409abfe0(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_1409abfe0(const _1409abfe0_ShapeA* a, const _1409abfe0_ShapeB* b) {
    if (IsPairFlagSet_1409abfe0(a->flags) && IsPairFlagSet_1409abfe0(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _1409abfe0_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409abfe0_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = DAT_145a5cfe4;
        q.u04 = a->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = a->inner.f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return FUN_140958eb0(&q, &b->inner);
    }
    return FUN_140957be0(a, b);
}
}   // namespace f4m_1409abfe0
