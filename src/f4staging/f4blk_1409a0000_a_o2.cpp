// src/f4staging/f4blk_1409a0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1409aa0c0
namespace f4m_1409aa0c0 {
extern "C" uint8_t DAT_145a5cfec;

struct _1409aa0c0_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409aa0c0_InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    _1409aa0c0_Vec3 pos;
};

struct _1409aa0c0_InnerB {
    uint32_t u00;
    uint8_t pad04[40];
    _1409aa0c0_Vec3 pos;
};

struct _1409aa0c0_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409aa0c0_InnerA inner;
};

struct _1409aa0c0_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409aa0c0_InnerB inner;
};

struct _1409aa0c0_Query {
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
    _1409aa0c0_Vec3 pos;
};

extern "C" uint64_t FUN_1409aa600(_1409aa0c0_Query* q, const _1409aa0c0_InnerB* bInner);
extern "C" uint64_t FUN_140950720(const _1409aa0c0_ShapeA* a, const _1409aa0c0_ShapeB* b);

inline bool IsPairFlagSet_1409aa0c0(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_1409aa0c0(const _1409aa0c0_ShapeA* a, const _1409aa0c0_ShapeB* b) {
    if (IsPairFlagSet_1409aa0c0(a->flags) && IsPairFlagSet_1409aa0c0(b->flags)) {
        float f0c = a->inner.f0c;
        float f10 = a->inner.f10;
        _1409aa0c0_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409aa0c0_Query q;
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
        return FUN_1409aa600(&q, &b->inner);
    }
    return FUN_140950720(a, b);
}
}   // namespace f4m_1409aa0c0

// @f4 0x1409aa1a0
namespace f4m_1409aa1a0 {
extern "C" uint8_t DAT_145a5cfec;

struct _1409aa1a0_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409aa1a0_InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    _1409aa1a0_Vec3 pos;
};

struct _1409aa1a0_InnerB {
    uint32_t u00;
    uint8_t pad04[124];
    _1409aa1a0_Vec3 pos;
};

struct _1409aa1a0_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409aa1a0_InnerA inner;
};

struct _1409aa1a0_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    uint8_t pad04[12];
    _1409aa1a0_InnerB inner;
};

struct _1409aa1a0_Query {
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
    _1409aa1a0_Vec3 pos;
};

extern "C" uint64_t FUN_1409aa6e0(_1409aa1a0_Query* q, const _1409aa1a0_InnerB* bInner);
extern "C" uint64_t FUN_1409509b0(const _1409aa1a0_ShapeA* a, const _1409aa1a0_ShapeB* b);

inline bool IsPairFlagSet_1409aa1a0(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_1409aa1a0(const _1409aa1a0_ShapeA* a, const _1409aa1a0_ShapeB* b) {
    if (IsPairFlagSet_1409aa1a0(a->flags) && IsPairFlagSet_1409aa1a0(b->flags)) {
        float f0c = a->inner.f0c;
        float f10 = a->inner.f10;
        _1409aa1a0_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409aa1a0_Query q;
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
        return FUN_1409aa6e0(&q, &b->inner);
    }
    return FUN_1409509b0(a, b);
}
}   // namespace f4m_1409aa1a0

// @f4 0x1409aa280
namespace f4m_1409aa280 {
extern "C" uint8_t DAT_145a5cfec;

struct _1409aa280_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409aa280_InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    _1409aa280_Vec3 pos;
};

struct _1409aa280_InnerB {
    uint32_t u00;
    uint8_t pad04[48];
    _1409aa280_Vec3 pos;
};

struct _1409aa280_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409aa280_InnerA inner;
};

struct _1409aa280_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409aa280_InnerB inner;
};

struct _1409aa280_Query {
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
    _1409aa280_Vec3 pos;
};

extern "C" uint64_t FUN_1409aa7c0(_1409aa280_Query* q, const _1409aa280_InnerB* bInner);
extern "C" uint64_t FUN_140950c40(const _1409aa280_ShapeA* a, const _1409aa280_ShapeB* b);

inline bool IsPairFlagSet_1409aa280(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_1409aa280(const _1409aa280_ShapeA* a, const _1409aa280_ShapeB* b) {
    if (IsPairFlagSet_1409aa280(a->flags) && IsPairFlagSet_1409aa280(b->flags)) {
        float f0c = a->inner.f0c;
        float f10 = a->inner.f10;
        _1409aa280_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409aa280_Query q;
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
        return FUN_1409aa7c0(&q, &b->inner);
    }
    return FUN_140950c40(a, b);
}
}   // namespace f4m_1409aa280

// @f4 0x1409aa360
namespace f4m_1409aa360 {
extern "C" uint8_t DAT_145a5cfec;

struct _1409aa360_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409aa360_InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    _1409aa360_Vec3 pos;
};

struct _1409aa360_InnerB {
    uint32_t u00;
    uint8_t pad04[52];
    _1409aa360_Vec3 pos;
};

struct _1409aa360_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409aa360_InnerA inner;
};

struct _1409aa360_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409aa360_InnerB inner;
};

struct _1409aa360_Query {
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
    _1409aa360_Vec3 pos;
};

extern "C" uint64_t FUN_1409aa8a0(_1409aa360_Query* q, const _1409aa360_InnerB* bInner);
extern "C" uint64_t FUN_140950ed0(const _1409aa360_ShapeA* a, const _1409aa360_ShapeB* b);

inline bool IsPairFlagSet_1409aa360(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_1409aa360(const _1409aa360_ShapeA* a, const _1409aa360_ShapeB* b) {
    if (IsPairFlagSet_1409aa360(a->flags) && IsPairFlagSet_1409aa360(b->flags)) {
        float f0c = a->inner.f0c;
        float f10 = a->inner.f10;
        _1409aa360_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409aa360_Query q;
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
        return FUN_1409aa8a0(&q, &b->inner);
    }
    return FUN_140950ed0(a, b);
}
}   // namespace f4m_1409aa360

// @f4 0x1409aa440
namespace f4m_1409aa440 {
extern "C" uint8_t DAT_145a5cfec;

struct _1409aa440_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409aa440_InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    _1409aa440_Vec3 pos;
};

struct _1409aa440_InnerB {
    uint32_t u00;
    uint8_t pad04[44];
    _1409aa440_Vec3 pos;
};

struct _1409aa440_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409aa440_InnerA inner;
};

struct _1409aa440_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409aa440_InnerB inner;
};

struct _1409aa440_Query {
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
    _1409aa440_Vec3 pos;
};

extern "C" uint64_t FUN_1409aa980(_1409aa440_Query* q, const _1409aa440_InnerB* bInner);
extern "C" uint64_t FUN_140951160(const _1409aa440_ShapeA* a, const _1409aa440_ShapeB* b);

inline bool IsPairFlagSet_1409aa440(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_1409aa440(const _1409aa440_ShapeA* a, const _1409aa440_ShapeB* b) {
    if (IsPairFlagSet_1409aa440(a->flags) && IsPairFlagSet_1409aa440(b->flags)) {
        float f0c = a->inner.f0c;
        float f10 = a->inner.f10;
        _1409aa440_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409aa440_Query q;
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
        return FUN_1409aa980(&q, &b->inner);
    }
    return FUN_140951160(a, b);
}
}   // namespace f4m_1409aa440

// @f4 0x1409aa520
namespace f4m_1409aa520 {
extern "C" uint8_t DAT_145a5cfec;

struct _1409aa520_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409aa520_InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    _1409aa520_Vec3 pos;
};

struct _1409aa520_InnerB {
    uint32_t u00;
    uint8_t pad04[32];
    _1409aa520_Vec3 pos;
};

struct _1409aa520_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409aa520_InnerA inner;
};

struct _1409aa520_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409aa520_InnerB inner;
};

struct _1409aa520_Query {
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
    _1409aa520_Vec3 pos;
};

extern "C" uint64_t FUN_1409aab40(_1409aa520_Query* q, const _1409aa520_InnerB* bInner);
extern "C" uint64_t FUN_1409513f0(const _1409aa520_ShapeA* a, const _1409aa520_ShapeB* b);

inline bool IsPairFlagSet_1409aa520(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_1409aa520(const _1409aa520_ShapeA* a, const _1409aa520_ShapeB* b) {
    if (IsPairFlagSet_1409aa520(a->flags) && IsPairFlagSet_1409aa520(b->flags)) {
        float f0c = a->inner.f0c;
        float f10 = a->inner.f10;
        _1409aa520_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409aa520_Query q;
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
        return FUN_1409aab40(&q, &b->inner);
    }
    return FUN_1409513f0(a, b);
}
}   // namespace f4m_1409aa520

// @f4 0x1409aa600
namespace f4m_1409aa600 {
extern "C" uint8_t DAT_145a5cfec;

struct _1409aa600_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409aa600_InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    _1409aa600_Vec3 pos;
};

struct _1409aa600_InnerB {
    uint32_t u00;
    uint8_t pad04[24];
    _1409aa600_Vec3 pos;
};

struct _1409aa600_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409aa600_InnerA inner;
};

struct _1409aa600_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409aa600_InnerB inner;
};

struct _1409aa600_Query {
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
    _1409aa600_Vec3 pos;
};

extern "C" uint64_t FUN_1409525e0(_1409aa600_Query* q, const _1409aa600_InnerB* bInner);
extern "C" uint64_t FUN_140951680(const _1409aa600_ShapeA* a, const _1409aa600_ShapeB* b);

inline bool IsPairFlagSet_1409aa600(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_1409aa600(const _1409aa600_ShapeA* a, const _1409aa600_ShapeB* b) {
    if (IsPairFlagSet_1409aa600(a->flags) && IsPairFlagSet_1409aa600(b->flags)) {
        float f0c = a->inner.f0c;
        float f10 = a->inner.f10;
        _1409aa600_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409aa600_Query q;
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
        return FUN_1409525e0(&q, &b->inner);
    }
    return FUN_140951680(a, b);
}
}   // namespace f4m_1409aa600

// @f4 0x1409aa6e0
namespace f4m_1409aa6e0 {
struct NiPoint3
{
    NiPoint3() {}
    NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
    NiPoint3 operator-(const NiPoint3& other) const { return NiPoint3(x - other.x, y - other.y, z - other.z); }

    float x;
    float y;
    float z;
};

// A 48-byte location record; bit 1 of the flags byte marks a location given relative to a parent space.
struct PathLocation
{
    bool IsRelative() const { return ((uint32_t)flags >> 1) & 1; }

    uint16_t type;       // +0x00
    uint8_t space;       // +0x02
    int8_t flags;        // +0x03
    uint32_t cellID;     // +0x04
    uint32_t worldID;    // +0x08
    float data[6];       // +0x0c
    NiPoint3 position;   // +0x24
};

// The parent space a relative location is measured from.
struct PathSpace
{
    char m_pad[0x60];
    NiPoint3 origin;     // +0x60
};

struct PathSpaceOwner
{
    char m_pad[0x3];
    int8_t flags;        // +0x03
    char m_pad2[0xc];
    PathSpace space;     // +0x10

    bool IsRelative() const { return ((uint32_t)flags >> 1) & 1; }
};

extern uint8_t DAT_145a5cfec;
void FUN_140952870(const PathLocation* location, const PathSpace* space);
void FUN_140951910(const PathLocation* location, const PathSpaceOwner* owner);

// src: reasoned name. When both sides are relative, re-expresses the location against the owner's space
// before handing it on; otherwise passes it through unchanged.
void ConvertPathLocation(const PathLocation* location, const PathSpaceOwner* owner)
{
    if (location->IsRelative() && owner->IsRelative())
    {
        NiPoint3 offset = location->position - owner->space.origin;
        PathLocation local;
        local.type = 0;
        local.space = DAT_145a5cfec;
        local.flags = 0;
        local.cellID = location->cellID;
        local.worldID = location->worldID;
        local.data[0] = location->data[0];
        local.data[1] = location->data[1];
        local.data[2] = location->data[2];
        local.data[3] = location->data[3];
        local.data[4] = location->data[4];
        local.data[5] = location->data[5];
        local.position = offset;
        FUN_140952870(&local, &owner->space);
    }
    else
    {
        FUN_140951910(location, owner);
    }
}
}   // namespace f4m_1409aa6e0

// @f4 0x1409aa7c0
namespace f4m_1409aa7c0 {
extern "C" uint8_t DAT_145a5cfec;

struct _1409aa7c0_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409aa7c0_InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    _1409aa7c0_Vec3 pos;
};

struct _1409aa7c0_InnerB {
    uint32_t u00;
    uint8_t pad04[32];
    _1409aa7c0_Vec3 pos;
};

struct _1409aa7c0_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409aa7c0_InnerA inner;
};

struct _1409aa7c0_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409aa7c0_InnerB inner;
};

struct _1409aa7c0_Query {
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
    _1409aa7c0_Vec3 pos;
};

extern "C" uint64_t FUN_140952b00(_1409aa7c0_Query* q, const _1409aa7c0_InnerB* bInner);
extern "C" uint64_t FUN_140951ba0(const _1409aa7c0_ShapeA* a, const _1409aa7c0_ShapeB* b);

inline bool IsPairFlagSet_1409aa7c0(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_1409aa7c0(const _1409aa7c0_ShapeA* a, const _1409aa7c0_ShapeB* b) {
    if (IsPairFlagSet_1409aa7c0(a->flags) && IsPairFlagSet_1409aa7c0(b->flags)) {
        float f0c = a->inner.f0c;
        float f10 = a->inner.f10;
        _1409aa7c0_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409aa7c0_Query q;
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
        return FUN_140952b00(&q, &b->inner);
    }
    return FUN_140951ba0(a, b);
}
}   // namespace f4m_1409aa7c0

// @f4 0x1409aa8a0
namespace f4m_1409aa8a0 {
extern "C" uint8_t DAT_145a5cfec;

struct _1409aa8a0_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409aa8a0_InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    _1409aa8a0_Vec3 pos;
};

struct _1409aa8a0_InnerB {
    uint32_t u00;
    uint8_t pad04[36];
    _1409aa8a0_Vec3 pos;
};

struct _1409aa8a0_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409aa8a0_InnerA inner;
};

struct _1409aa8a0_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409aa8a0_InnerB inner;
};

struct _1409aa8a0_Query {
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
    _1409aa8a0_Vec3 pos;
};

extern "C" uint64_t FUN_140952d90(_1409aa8a0_Query* q, const _1409aa8a0_InnerB* bInner);
extern "C" uint64_t FUN_140951e30(const _1409aa8a0_ShapeA* a, const _1409aa8a0_ShapeB* b);

inline bool IsPairFlagSet_1409aa8a0(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_1409aa8a0(const _1409aa8a0_ShapeA* a, const _1409aa8a0_ShapeB* b) {
    if (IsPairFlagSet_1409aa8a0(a->flags) && IsPairFlagSet_1409aa8a0(b->flags)) {
        float f0c = a->inner.f0c;
        float f10 = a->inner.f10;
        _1409aa8a0_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409aa8a0_Query q;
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
        return FUN_140952d90(&q, &b->inner);
    }
    return FUN_140951e30(a, b);
}
}   // namespace f4m_1409aa8a0

// @f4 0x1409aa980
namespace f4m_1409aa980 {
extern "C" uint8_t DAT_145a5cfec;

struct _1409aa980_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409aa980_InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    _1409aa980_Vec3 pos;
};

struct _1409aa980_InnerB {
    uint32_t u00;
    uint8_t pad04[28];
    _1409aa980_Vec3 pos;
};

struct _1409aa980_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409aa980_InnerA inner;
};

struct _1409aa980_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409aa980_InnerB inner;
};

struct _1409aa980_Query {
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
    _1409aa980_Vec3 pos;
};

extern "C" uint64_t FUN_140953020(_1409aa980_Query* q, const _1409aa980_InnerB* bInner);
extern "C" uint64_t FUN_1409520c0(const _1409aa980_ShapeA* a, const _1409aa980_ShapeB* b);

inline bool IsPairFlagSet_1409aa980(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_1409aa980(const _1409aa980_ShapeA* a, const _1409aa980_ShapeB* b) {
    if (IsPairFlagSet_1409aa980(a->flags) && IsPairFlagSet_1409aa980(b->flags)) {
        float f0c = a->inner.f0c;
        float f10 = a->inner.f10;
        _1409aa980_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409aa980_Query q;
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
        return FUN_140953020(&q, &b->inner);
    }
    return FUN_1409520c0(a, b);
}
}   // namespace f4m_1409aa980

// @f4 0x1409aaa60
namespace f4m_1409aaa60 {
extern "C" uint8_t DAT_145a5cfec;

struct _1409aaa60_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409aaa60_InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    _1409aaa60_Vec3 pos;
};

struct _1409aaa60_InnerB {
    uint32_t u00;
    uint8_t pad04[12];
    _1409aaa60_Vec3 pos;
};

struct _1409aaa60_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409aaa60_InnerA inner;
};

struct _1409aaa60_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409aaa60_InnerB inner;
};

struct _1409aaa60_Query {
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
    _1409aaa60_Vec3 pos;
};

extern "C" uint64_t FUN_1409532b0(_1409aaa60_Query* q, const _1409aaa60_InnerB* bInner);
extern "C" uint64_t FUN_140952350(const _1409aaa60_ShapeA* a, const _1409aaa60_ShapeB* b);

inline bool IsPairFlagSet_1409aaa60(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_1409aaa60(const _1409aaa60_ShapeA* a, const _1409aaa60_ShapeB* b) {
    if (IsPairFlagSet_1409aaa60(a->flags) && IsPairFlagSet_1409aaa60(b->flags)) {
        float f0c = a->inner.f0c;
        float f10 = a->inner.f10;
        _1409aaa60_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409aaa60_Query q;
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
        return FUN_1409532b0(&q, &b->inner);
    }
    return FUN_140952350(a, b);
}
}   // namespace f4m_1409aaa60

// @f4 0x1409aab40
namespace f4m_1409aab40 {
extern "C" uint8_t DAT_145a5cfec;

struct _1409aab40_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409aab40_InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    _1409aab40_Vec3 pos;
};

struct _1409aab40_InnerB {
    uint32_t u00;
    uint8_t pad04[16];
    _1409aab40_Vec3 pos;
};

struct _1409aab40_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409aab40_InnerA inner;
};

struct _1409aab40_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409aab40_InnerB inner;
};

struct _1409aab40_Query {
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
    _1409aab40_Vec3 pos;
};

extern "C" uint64_t FUN_14099ec60(_1409aab40_Query* q, const _1409aab40_InnerB* bInner);
extern "C" uint64_t FUN_1409a22b0(const _1409aab40_ShapeA* a, const _1409aab40_ShapeB* b);

inline bool IsPairFlagSet_1409aab40(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_1409aab40(const _1409aab40_ShapeA* a, const _1409aab40_ShapeB* b) {
    if (IsPairFlagSet_1409aab40(a->flags) && IsPairFlagSet_1409aab40(b->flags)) {
        float f0c = a->inner.f0c;
        float f10 = a->inner.f10;
        _1409aab40_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409aab40_Query q;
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
        return FUN_14099ec60(&q, &b->inner);
    }
    return FUN_1409a22b0(a, b);
}
}   // namespace f4m_1409aab40

// @f4 0x1409aac20
namespace f4m_1409aac20 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_1409525e0();

void FUN_1409aac20(void)
{
    FUN_1409525e0();
    return;
}
}   // namespace f4m_1409aac20

// @f4 0x1409aac30
namespace f4m_1409aac30 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_140952870();

void FUN_1409aac30(void)
{
    FUN_140952870();
    return;
}
}   // namespace f4m_1409aac30

// @f4 0x1409aac40
namespace f4m_1409aac40 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_140952b00();

void FUN_1409aac40(void)
{
    FUN_140952b00();
    return;
}
}   // namespace f4m_1409aac40

// @f4 0x1409aac50
namespace f4m_1409aac50 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_140952d90();

void FUN_1409aac50(void)
{
    FUN_140952d90();
    return;
}
}   // namespace f4m_1409aac50

// @f4 0x1409aac60
namespace f4m_1409aac60 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_140953020();

void FUN_1409aac60(void)
{
    FUN_140953020();
    return;
}
}   // namespace f4m_1409aac60

// @f4 0x1409aac70
namespace f4m_1409aac70 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_1409532b0();

void FUN_1409aac70(void)
{
    FUN_1409532b0();
    return;
}
}   // namespace f4m_1409aac70

// @f4 0x1409aac80
namespace f4m_1409aac80 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_14099ec60();

void FUN_1409aac80(void)
{
    FUN_14099ec60();
    return;
}
}   // namespace f4m_1409aac80

// @f4 0x1409aac90
namespace f4m_1409aac90 {
extern "C" uint8_t DAT_145a5cff0;

struct _1409aac90_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409aac90_InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    _1409aac90_Vec3 pos;
};

struct _1409aac90_InnerB {
    uint32_t u00;
    uint8_t pad04[32];
    _1409aac90_Vec3 pos;
};

struct _1409aac90_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409aac90_InnerA inner;
};

struct _1409aac90_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409aac90_InnerB inner;
};

struct _1409aac90_Query {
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
    _1409aac90_Vec3 pos;
};

extern "C" uint64_t FUN_1409ab800(_1409aac90_Query* q, const _1409aac90_InnerB* bInner);
extern "C" uint64_t FUN_1409536b0(const _1409aac90_ShapeA* a, const _1409aac90_ShapeB* b);

inline bool IsPairFlagSet_1409aac90(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_1409aac90(const _1409aac90_ShapeA* a, const _1409aac90_ShapeB* b) {
    if (IsPairFlagSet_1409aac90(a->flags) && IsPairFlagSet_1409aac90(b->flags)) {
        float f0c = a->inner.f0c;
        float f10 = a->inner.f10;
        _1409aac90_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409aac90_Query q;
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
        return FUN_1409ab800(&q, &b->inner);
    }
    return FUN_1409536b0(a, b);
}
}   // namespace f4m_1409aac90

// @f4 0x1409aad70
namespace f4m_1409aad70 {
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
    float extentX;
    Point3 origin;
};

struct TargetShape {
    ShapeHeader header;
    TargetPayload payload;
};

extern uint8_t DAT_145a5cff0;
bool FUN_140953940(const SourceShape*, const TargetShape*);
bool FUN_1409ab2c0(const SourceShape*, const TargetPayload*);

bool FUN_1409aad70(const SourceShape* first, const TargetShape* second)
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
        return FUN_1409ab2c0(&local, &relativeTo);
    }

    return FUN_140953940(first, second);
}
}   // namespace f4m_1409aad70

// @f4 0x1409aae50
namespace f4m_1409aae50 {
extern "C" uint8_t DAT_145a5cff0;

struct _1409aae50_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409aae50_InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    _1409aae50_Vec3 pos;
};

struct _1409aae50_InnerB {
    uint32_t u00;
    uint8_t pad04[124];
    _1409aae50_Vec3 pos;
};

struct _1409aae50_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409aae50_InnerA inner;
};

struct _1409aae50_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    uint8_t pad04[12];
    _1409aae50_InnerB inner;
};

struct _1409aae50_Query {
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
    _1409aae50_Vec3 pos;
};

extern "C" uint64_t FUN_1409ab3a0(_1409aae50_Query* q, const _1409aae50_InnerB* bInner);
extern "C" uint64_t FUN_140953bd0(const _1409aae50_ShapeA* a, const _1409aae50_ShapeB* b);

inline bool IsPairFlagSet_1409aae50(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_1409aae50(const _1409aae50_ShapeA* a, const _1409aae50_ShapeB* b) {
    if (IsPairFlagSet_1409aae50(a->flags) && IsPairFlagSet_1409aae50(b->flags)) {
        float f0c = a->inner.f0c;
        float f10 = a->inner.f10;
        _1409aae50_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409aae50_Query q;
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
        return FUN_1409ab3a0(&q, &b->inner);
    }
    return FUN_140953bd0(a, b);
}
}   // namespace f4m_1409aae50

// @f4 0x1409aaf40
namespace f4m_1409aaf40 {
extern "C" uint8_t DAT_145a5cff0;

struct _1409aaf40_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409aaf40_InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    _1409aaf40_Vec3 pos;
};

struct _1409aaf40_InnerB {
    uint32_t u00;
    uint8_t pad04[48];
    _1409aaf40_Vec3 pos;
};

struct _1409aaf40_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409aaf40_InnerA inner;
};

struct _1409aaf40_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409aaf40_InnerB inner;
};

struct _1409aaf40_Query {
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
    _1409aaf40_Vec3 pos;
};

extern "C" uint64_t FUN_1409ab480(_1409aaf40_Query* q, const _1409aaf40_InnerB* bInner);
extern "C" uint64_t FUN_140953e60(const _1409aaf40_ShapeA* a, const _1409aaf40_ShapeB* b);

inline bool IsPairFlagSet_1409aaf40(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_1409aaf40(const _1409aaf40_ShapeA* a, const _1409aaf40_ShapeB* b) {
    if (IsPairFlagSet_1409aaf40(a->flags) && IsPairFlagSet_1409aaf40(b->flags)) {
        float f0c = a->inner.f0c;
        float f10 = a->inner.f10;
        _1409aaf40_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409aaf40_Query q;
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
        return FUN_1409ab480(&q, &b->inner);
    }
    return FUN_140953e60(a, b);
}
}   // namespace f4m_1409aaf40
