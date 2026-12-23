// src/f4staging/f4blk_140990000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1409950f0
namespace f4m_1409950f0 {
extern "C" uint8_t DAT_145a5d000;

struct _1409950f0_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409950f0_InnerA {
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
    float f30;
    _1409950f0_Vec3 pos;
};

struct _1409950f0_InnerB {
    uint32_t u00;
    uint8_t pad04[52];
    _1409950f0_Vec3 pos;
};

struct _1409950f0_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409950f0_InnerA inner;
};

struct _1409950f0_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409950f0_InnerB inner;
};

struct _1409950f0_Query {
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
    float f30;
    _1409950f0_Vec3 pos;
};

extern "C" uint64_t FUN_1409956f0(_1409950f0_Query* q, const _1409950f0_InnerB* bInner);
extern "C" uint64_t FUN_1408dff80(const _1409950f0_ShapeA* a, const _1409950f0_ShapeB* b);

inline bool IsPairFlagSet_1409950f0(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_1409950f0(const _1409950f0_ShapeA* a, const _1409950f0_ShapeB* b) {
    if (IsPairFlagSet_1409950f0(a->flags) && IsPairFlagSet_1409950f0(b->flags)) {
        float f0c = a->inner.f0c;
        float f10 = a->inner.f10;
        _1409950f0_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409950f0_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = DAT_145a5d000;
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
        q.f30 = a->inner.f30;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return FUN_1409956f0(&q, &b->inner);
    }
    return FUN_1408dff80(a, b);
}
}   // namespace f4m_1409950f0

// @f4 0x1409951f0
namespace f4m_1409951f0 {
extern "C" uint8_t DAT_145a5d000;

struct _1409951f0_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409951f0_InnerA {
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
    float f30;
    _1409951f0_Vec3 pos;
};

struct _1409951f0_InnerB {
    uint32_t u00;
    uint8_t pad04[28];
    _1409951f0_Vec3 pos;
};

struct _1409951f0_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409951f0_InnerA inner;
};

struct _1409951f0_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409951f0_InnerB inner;
};

struct _1409951f0_Query {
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
    float f30;
    _1409951f0_Vec3 pos;
};

extern "C" uint64_t FUN_1409958f0(_1409951f0_Query* q, const _1409951f0_InnerB* bInner);
extern "C" uint64_t FUN_1408e02f0(const _1409951f0_ShapeA* a, const _1409951f0_ShapeB* b);

inline bool IsPairFlagSet_1409951f0(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_1409951f0(const _1409951f0_ShapeA* a, const _1409951f0_ShapeB* b) {
    if (IsPairFlagSet_1409951f0(a->flags) && IsPairFlagSet_1409951f0(b->flags)) {
        float f0c = a->inner.f0c;
        float f10 = a->inner.f10;
        _1409951f0_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409951f0_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = DAT_145a5d000;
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
        q.f30 = a->inner.f30;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return FUN_1409958f0(&q, &b->inner);
    }
    return FUN_1408e02f0(a, b);
}
}   // namespace f4m_1409951f0

// @f4 0x1409952f0
namespace f4m_1409952f0 {
extern "C" uint8_t DAT_145a5d000;

struct _1409952f0_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409952f0_InnerA {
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
    float f30;
    _1409952f0_Vec3 pos;
};

struct _1409952f0_InnerB {
    uint32_t u00;
    uint8_t pad04[32];
    _1409952f0_Vec3 pos;
};

struct _1409952f0_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409952f0_InnerA inner;
};

struct _1409952f0_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409952f0_InnerB inner;
};

struct _1409952f0_Query {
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
    float f30;
    _1409952f0_Vec3 pos;
};

extern "C" uint64_t FUN_1409959f0(_1409952f0_Query* q, const _1409952f0_InnerB* bInner);
extern "C" uint64_t FUN_1408e0660(const _1409952f0_ShapeA* a, const _1409952f0_ShapeB* b);

inline bool IsPairFlagSet_1409952f0(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_1409952f0(const _1409952f0_ShapeA* a, const _1409952f0_ShapeB* b) {
    if (IsPairFlagSet_1409952f0(a->flags) && IsPairFlagSet_1409952f0(b->flags)) {
        float f0c = a->inner.f0c;
        float f10 = a->inner.f10;
        _1409952f0_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409952f0_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = DAT_145a5d000;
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
        q.f30 = a->inner.f30;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return FUN_1409959f0(&q, &b->inner);
    }
    return FUN_1408e0660(a, b);
}
}   // namespace f4m_1409952f0

// @f4 0x1409953f0
namespace f4m_1409953f0 {
struct Point3
{
    float x;
    float y;
    float z;
};

struct VolumeBasis
{
    float radius;
    float basis[3][3];
};

struct VolumeShape
{
    uint32_t geometry;
    uint32_t filter;
    VolumeBasis basis;
};

struct Volume
{
    uint16_t categoryAndLayer;
    uint8_t mode;
    int8_t flags;
    VolumeShape shape;
    Point3 position;

    bool IsLocal() const { return (flags & 2) ? true : false; }
};

struct QueryShape
{
    uint32_t geometry;
    uint32_t filter;
    float bounds[5];
    Point3 position;
};

struct QueryVolume
{
    uint16_t categoryAndLayer;
    uint8_t mode;
    int8_t flags;
    QueryShape shape;

    bool IsLocal() const { return (flags & 2) ? true : false; }
};

extern uint8_t DAT_145a5d000;
bool FUN_1408e1e70(const Volume* volume, const QueryShape* query);
bool FUN_1408e09d0(const Volume* volume, const QueryVolume* query);

bool FUN_1409953f0(const Volume* volume, const QueryVolume* query)
{
    if (volume->IsLocal() && query->IsLocal())
    {
        Point3 position = {
            volume->position.x - query->shape.position.x,
            volume->position.y - query->shape.position.y,
            volume->position.z - query->shape.position.z
        };
        Volume relative = { 0, DAT_145a5d000, 0,
                            { volume->shape.geometry, volume->shape.filter, volume->shape.basis },
                            position };
        return FUN_1408e1e70(&relative, &query->shape);
    }
    return FUN_1408e09d0(volume, query);
}
}   // namespace f4m_1409953f0

// @f4 0x1409954f0
namespace f4m_1409954f0 {
extern "C" uint8_t DAT_145a5d000;

struct _1409954f0_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409954f0_InnerA {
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
    float f30;
    _1409954f0_Vec3 pos;
};

struct _1409954f0_InnerB {
    uint32_t u00;
    uint8_t pad04[92];
    _1409954f0_Vec3 pos;
};

struct _1409954f0_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409954f0_InnerA inner;
};

struct _1409954f0_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    uint8_t pad04[12];
    _1409954f0_InnerB inner;
};

struct _1409954f0_Query {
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
    float f30;
    _1409954f0_Vec3 pos;
};

extern "C" uint64_t FUN_1408e21e0(_1409954f0_Query* q, const _1409954f0_InnerB* bInner);
extern "C" uint64_t FUN_1408e0d40(const _1409954f0_ShapeA* a, const _1409954f0_ShapeB* b);

inline bool IsPairFlagSet_1409954f0(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_1409954f0(const _1409954f0_ShapeA* a, const _1409954f0_ShapeB* b) {
    if (IsPairFlagSet_1409954f0(a->flags) && IsPairFlagSet_1409954f0(b->flags)) {
        float f0c = a->inner.f0c;
        float f10 = a->inner.f10;
        _1409954f0_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409954f0_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = DAT_145a5d000;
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
        q.f30 = a->inner.f30;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return FUN_1408e21e0(&q, &b->inner);
    }
    return FUN_1408e0d40(a, b);
}
}   // namespace f4m_1409954f0

// @f4 0x1409955f0
namespace f4m_1409955f0 {
extern "C" uint8_t DAT_145a5d000;

struct _1409955f0_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409955f0_InnerA {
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
    float f30;
    _1409955f0_Vec3 pos;
};

struct _1409955f0_InnerB {
    uint32_t u00;
    uint8_t pad04[32];
    _1409955f0_Vec3 pos;
};

struct _1409955f0_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409955f0_InnerA inner;
};

struct _1409955f0_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409955f0_InnerB inner;
};

struct _1409955f0_Query {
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
    float f30;
    _1409955f0_Vec3 pos;
};

extern "C" uint64_t FUN_1408e2550(_1409955f0_Query* q, const _1409955f0_InnerB* bInner);
extern "C" uint64_t FUN_1408e10b0(const _1409955f0_ShapeA* a, const _1409955f0_ShapeB* b);

inline bool IsPairFlagSet_1409955f0(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_1409955f0(const _1409955f0_ShapeA* a, const _1409955f0_ShapeB* b) {
    if (IsPairFlagSet_1409955f0(a->flags) && IsPairFlagSet_1409955f0(b->flags)) {
        float f0c = a->inner.f0c;
        float f10 = a->inner.f10;
        _1409955f0_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409955f0_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = DAT_145a5d000;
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
        q.f30 = a->inner.f30;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return FUN_1408e2550(&q, &b->inner);
    }
    return FUN_1408e10b0(a, b);
}
}   // namespace f4m_1409955f0

// @f4 0x1409956f0
namespace f4m_1409956f0 {
extern "C" uint8_t DAT_145a5d000;

struct _1409956f0_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409956f0_InnerA {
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
    float f30;
    _1409956f0_Vec3 pos;
};

struct _1409956f0_InnerB {
    uint32_t u00;
    uint8_t pad04[36];
    _1409956f0_Vec3 pos;
};

struct _1409956f0_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409956f0_InnerA inner;
};

struct _1409956f0_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409956f0_InnerB inner;
};

struct _1409956f0_Query {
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
    float f30;
    _1409956f0_Vec3 pos;
};

extern "C" uint64_t FUN_1408e28c0(_1409956f0_Query* q, const _1409956f0_InnerB* bInner);
extern "C" uint64_t FUN_1408e1420(const _1409956f0_ShapeA* a, const _1409956f0_ShapeB* b);

inline bool IsPairFlagSet_1409956f0(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_1409956f0(const _1409956f0_ShapeA* a, const _1409956f0_ShapeB* b) {
    if (IsPairFlagSet_1409956f0(a->flags) && IsPairFlagSet_1409956f0(b->flags)) {
        float f0c = a->inner.f0c;
        float f10 = a->inner.f10;
        _1409956f0_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409956f0_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = DAT_145a5d000;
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
        q.f30 = a->inner.f30;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return FUN_1408e28c0(&q, &b->inner);
    }
    return FUN_1408e1420(a, b);
}
}   // namespace f4m_1409956f0

// @f4 0x1409957f0
namespace f4m_1409957f0 {
extern "C" uint8_t DAT_145a5d000;

struct _1409957f0_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409957f0_InnerA {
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
    float f30;
    _1409957f0_Vec3 pos;
};

struct _1409957f0_InnerB {
    uint32_t u00;
    uint8_t pad04[28];
    _1409957f0_Vec3 pos;
};

struct _1409957f0_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409957f0_InnerA inner;
};

struct _1409957f0_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409957f0_InnerB inner;
};

struct _1409957f0_Query {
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
    float f30;
    _1409957f0_Vec3 pos;
};

extern "C" uint64_t FUN_1408e2c30(_1409957f0_Query* q, const _1409957f0_InnerB* bInner);
extern "C" uint64_t FUN_1408e1790(const _1409957f0_ShapeA* a, const _1409957f0_ShapeB* b);

inline bool IsPairFlagSet_1409957f0(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_1409957f0(const _1409957f0_ShapeA* a, const _1409957f0_ShapeB* b) {
    if (IsPairFlagSet_1409957f0(a->flags) && IsPairFlagSet_1409957f0(b->flags)) {
        float f0c = a->inner.f0c;
        float f10 = a->inner.f10;
        _1409957f0_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409957f0_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = DAT_145a5d000;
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
        q.f30 = a->inner.f30;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return FUN_1408e2c30(&q, &b->inner);
    }
    return FUN_1408e1790(a, b);
}
}   // namespace f4m_1409957f0

// @f4 0x1409958f0
namespace f4m_1409958f0 {
extern "C" uint8_t DAT_145a5d000;

struct _1409958f0_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409958f0_InnerA {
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
    float f30;
    _1409958f0_Vec3 pos;
};

struct _1409958f0_InnerB {
    uint32_t u00;
    uint8_t pad04[12];
    _1409958f0_Vec3 pos;
};

struct _1409958f0_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409958f0_InnerA inner;
};

struct _1409958f0_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409958f0_InnerB inner;
};

struct _1409958f0_Query {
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
    float f30;
    _1409958f0_Vec3 pos;
};

extern "C" uint64_t FUN_1408e2fa0(_1409958f0_Query* q, const _1409958f0_InnerB* bInner);
extern "C" uint64_t FUN_1408e1b00(const _1409958f0_ShapeA* a, const _1409958f0_ShapeB* b);

inline bool IsPairFlagSet_1409958f0(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_1409958f0(const _1409958f0_ShapeA* a, const _1409958f0_ShapeB* b) {
    if (IsPairFlagSet_1409958f0(a->flags) && IsPairFlagSet_1409958f0(b->flags)) {
        float f0c = a->inner.f0c;
        float f10 = a->inner.f10;
        _1409958f0_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409958f0_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = DAT_145a5d000;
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
        q.f30 = a->inner.f30;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return FUN_1408e2fa0(&q, &b->inner);
    }
    return FUN_1408e1b00(a, b);
}
}   // namespace f4m_1409958f0

// @f4 0x1409959f0
namespace f4m_1409959f0 {
extern "C" uint8_t DAT_145a5d000;

struct _1409959f0_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409959f0_InnerA {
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
    float f30;
    _1409959f0_Vec3 pos;
};

struct _1409959f0_InnerB {
    uint32_t u00;
    uint8_t pad04[16];
    _1409959f0_Vec3 pos;
};

struct _1409959f0_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409959f0_InnerA inner;
};

struct _1409959f0_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409959f0_InnerB inner;
};

struct _1409959f0_Query {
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
    float f30;
    _1409959f0_Vec3 pos;
};

extern "C" uint64_t FUN_14098a4f0(_1409959f0_Query* q, const _1409959f0_InnerB* bInner);
extern "C" uint64_t FUN_14098db90(const _1409959f0_ShapeA* a, const _1409959f0_ShapeB* b);

inline bool IsPairFlagSet_1409959f0(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_1409959f0(const _1409959f0_ShapeA* a, const _1409959f0_ShapeB* b) {
    if (IsPairFlagSet_1409959f0(a->flags) && IsPairFlagSet_1409959f0(b->flags)) {
        float f0c = a->inner.f0c;
        float f10 = a->inner.f10;
        _1409959f0_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409959f0_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = DAT_145a5d000;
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
        q.f30 = a->inner.f30;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return FUN_14098a4f0(&q, &b->inner);
    }
    return FUN_14098db90(a, b);
}
}   // namespace f4m_1409959f0

// @f4 0x140995af0
namespace f4m_140995af0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_1408e1e70();

void FUN_140995af0(void)
{
    FUN_1408e1e70();
    return;
}
}   // namespace f4m_140995af0

// @f4 0x140995b00
namespace f4m_140995b00 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_1408e21e0();

void FUN_140995b00(void)
{
    FUN_1408e21e0();
    return;
}
}   // namespace f4m_140995b00

// @f4 0x140995b10
namespace f4m_140995b10 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_1408e2550();

void FUN_140995b10(void)
{
    FUN_1408e2550();
    return;
}
}   // namespace f4m_140995b10

// @f4 0x140995b20
namespace f4m_140995b20 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_1408e28c0();

void FUN_140995b20(void)
{
    FUN_1408e28c0();
    return;
}
}   // namespace f4m_140995b20

// @f4 0x140995b30
namespace f4m_140995b30 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_1408e2c30();

void FUN_140995b30(void)
{
    FUN_1408e2c30();
    return;
}
}   // namespace f4m_140995b30

// @f4 0x140995b40
namespace f4m_140995b40 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_1408e2fa0();

void FUN_140995b40(void)
{
    FUN_1408e2fa0();
    return;
}
}   // namespace f4m_140995b40

// @f4 0x140995b50
namespace f4m_140995b50 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_14098a4f0();

void FUN_140995b50(void)
{
    FUN_14098a4f0();
    return;
}
}   // namespace f4m_140995b50

// @f4 0x140995b60
namespace f4m_140995b60 {
extern "C" uint8_t DAT_145a5cfec;

struct _140995b60_Vec3 {
    float x;
    float y;
    float z;
};

struct _140995b60_InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    _140995b60_Vec3 pos;
};

struct _140995b60_InnerB {
    uint32_t u00;
    uint8_t pad04[28];
    _140995b60_Vec3 pos;
};

struct _140995b60_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _140995b60_InnerA inner;
};

struct _140995b60_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _140995b60_InnerB inner;
};

struct _140995b60_Query {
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
    _140995b60_Vec3 pos;
};

extern "C" uint64_t FUN_1409965e0(_140995b60_Query* q, const _140995b60_InnerB* bInner);
extern "C" uint64_t FUN_1408e3460(const _140995b60_ShapeA* a, const _140995b60_ShapeB* b);

inline bool IsPairFlagSet_140995b60(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_140995b60(const _140995b60_ShapeA* a, const _140995b60_ShapeB* b) {
    if (IsPairFlagSet_140995b60(a->flags) && IsPairFlagSet_140995b60(b->flags)) {
        float f0c = a->inner.f0c;
        float f10 = a->inner.f10;
        _140995b60_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _140995b60_Query q;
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
        return FUN_1409965e0(&q, &b->inner);
    }
    return FUN_1408e3460(a, b);
}
}   // namespace f4m_140995b60

// @f4 0x140995c40
namespace f4m_140995c40 {
extern "C" uint8_t DAT_145a5cfec;

struct _140995c40_Vec3 {
    float x;
    float y;
    float z;
};

struct _140995c40_InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    _140995c40_Vec3 pos;
};

struct _140995c40_InnerB {
    uint32_t u00;
    uint8_t pad04[40];
    _140995c40_Vec3 pos;
};

struct _140995c40_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _140995c40_InnerA inner;
};

struct _140995c40_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _140995c40_InnerB inner;
};

struct _140995c40_Query {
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
    _140995c40_Vec3 pos;
};

extern "C" uint64_t FUN_140996180(_140995c40_Query* q, const _140995c40_InnerB* bInner);
extern "C" uint64_t FUN_1408e37d0(const _140995c40_ShapeA* a, const _140995c40_ShapeB* b);

inline bool IsPairFlagSet_140995c40(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_140995c40(const _140995c40_ShapeA* a, const _140995c40_ShapeB* b) {
    if (IsPairFlagSet_140995c40(a->flags) && IsPairFlagSet_140995c40(b->flags)) {
        float f0c = a->inner.f0c;
        float f10 = a->inner.f10;
        _140995c40_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _140995c40_Query q;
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
        return FUN_140996180(&q, &b->inner);
    }
    return FUN_1408e37d0(a, b);
}
}   // namespace f4m_140995c40

// @f4 0x140995d20
namespace f4m_140995d20 {
extern "C" uint8_t DAT_145a5cfec;

struct _140995d20_Vec3 {
    float x;
    float y;
    float z;
};

struct _140995d20_InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    _140995d20_Vec3 pos;
};

struct _140995d20_InnerB {
    uint32_t u00;
    uint8_t pad04[124];
    _140995d20_Vec3 pos;
};

struct _140995d20_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _140995d20_InnerA inner;
};

struct _140995d20_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    uint8_t pad04[12];
    _140995d20_InnerB inner;
};

struct _140995d20_Query {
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
    _140995d20_Vec3 pos;
};

extern "C" uint64_t FUN_140996260(_140995d20_Query* q, const _140995d20_InnerB* bInner);
extern "C" uint64_t FUN_1408e3b40(const _140995d20_ShapeA* a, const _140995d20_ShapeB* b);

inline bool IsPairFlagSet_140995d20(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_140995d20(const _140995d20_ShapeA* a, const _140995d20_ShapeB* b) {
    if (IsPairFlagSet_140995d20(a->flags) && IsPairFlagSet_140995d20(b->flags)) {
        float f0c = a->inner.f0c;
        float f10 = a->inner.f10;
        _140995d20_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _140995d20_Query q;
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
        return FUN_140996260(&q, &b->inner);
    }
    return FUN_1408e3b40(a, b);
}
}   // namespace f4m_140995d20

// @f4 0x140995e00
namespace f4m_140995e00 {
extern "C" uint8_t DAT_145a5cfec;

struct _140995e00_Vec3 {
    float x;
    float y;
    float z;
};

struct _140995e00_InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    _140995e00_Vec3 pos;
};

struct _140995e00_InnerB {
    uint32_t u00;
    uint8_t pad04[48];
    _140995e00_Vec3 pos;
};

struct _140995e00_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _140995e00_InnerA inner;
};

struct _140995e00_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _140995e00_InnerB inner;
};

struct _140995e00_Query {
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
    _140995e00_Vec3 pos;
};

extern "C" uint64_t FUN_140996340(_140995e00_Query* q, const _140995e00_InnerB* bInner);
extern "C" uint64_t FUN_1408e3eb0(const _140995e00_ShapeA* a, const _140995e00_ShapeB* b);

inline bool IsPairFlagSet_140995e00(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_140995e00(const _140995e00_ShapeA* a, const _140995e00_ShapeB* b) {
    if (IsPairFlagSet_140995e00(a->flags) && IsPairFlagSet_140995e00(b->flags)) {
        float f0c = a->inner.f0c;
        float f10 = a->inner.f10;
        _140995e00_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _140995e00_Query q;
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
        return FUN_140996340(&q, &b->inner);
    }
    return FUN_1408e3eb0(a, b);
}
}   // namespace f4m_140995e00

// @f4 0x140995ee0
namespace f4m_140995ee0 {
extern "C" uint8_t DAT_145a5cfec;

struct _140995ee0_Vec3 {
    float x;
    float y;
    float z;
};

struct _140995ee0_InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    _140995ee0_Vec3 pos;
};

struct _140995ee0_InnerB {
    uint32_t u00;
    uint8_t pad04[52];
    _140995ee0_Vec3 pos;
};

struct _140995ee0_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _140995ee0_InnerA inner;
};

struct _140995ee0_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _140995ee0_InnerB inner;
};

struct _140995ee0_Query {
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
    _140995ee0_Vec3 pos;
};

extern "C" uint64_t FUN_140996420(_140995ee0_Query* q, const _140995ee0_InnerB* bInner);
extern "C" uint64_t FUN_1408e4220(const _140995ee0_ShapeA* a, const _140995ee0_ShapeB* b);

inline bool IsPairFlagSet_140995ee0(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_140995ee0(const _140995ee0_ShapeA* a, const _140995ee0_ShapeB* b) {
    if (IsPairFlagSet_140995ee0(a->flags) && IsPairFlagSet_140995ee0(b->flags)) {
        float f0c = a->inner.f0c;
        float f10 = a->inner.f10;
        _140995ee0_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _140995ee0_Query q;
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
        return FUN_140996420(&q, &b->inner);
    }
    return FUN_1408e4220(a, b);
}
}   // namespace f4m_140995ee0

// @f4 0x140995fc0
namespace f4m_140995fc0 {
extern "C" uint8_t DAT_145a5cfec;

struct _140995fc0_Vec3 {
    float x;
    float y;
    float z;
};

struct _140995fc0_InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    _140995fc0_Vec3 pos;
};

struct _140995fc0_InnerB {
    uint32_t u00;
    uint8_t pad04[44];
    _140995fc0_Vec3 pos;
};

struct _140995fc0_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _140995fc0_InnerA inner;
};

struct _140995fc0_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _140995fc0_InnerB inner;
};

struct _140995fc0_Query {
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
    _140995fc0_Vec3 pos;
};

extern "C" uint64_t FUN_140996500(_140995fc0_Query* q, const _140995fc0_InnerB* bInner);
extern "C" uint64_t FUN_1408e4590(const _140995fc0_ShapeA* a, const _140995fc0_ShapeB* b);

inline bool IsPairFlagSet_140995fc0(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_140995fc0(const _140995fc0_ShapeA* a, const _140995fc0_ShapeB* b) {
    if (IsPairFlagSet_140995fc0(a->flags) && IsPairFlagSet_140995fc0(b->flags)) {
        float f0c = a->inner.f0c;
        float f10 = a->inner.f10;
        _140995fc0_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _140995fc0_Query q;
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
        return FUN_140996500(&q, &b->inner);
    }
    return FUN_1408e4590(a, b);
}
}   // namespace f4m_140995fc0
