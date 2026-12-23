// src/f4staging/f4blk_1409a0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1409a90f0
namespace f4m_1409a90f0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_14094c1a0();

void FUN_1409a90f0(void)
{
    FUN_14094c1a0();
    return;
}
}   // namespace f4m_1409a90f0

// @f4 0x1409a9100
namespace f4m_1409a9100 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_14094c430();

void FUN_1409a9100(void)
{
    FUN_14094c430();
    return;
}
}   // namespace f4m_1409a9100

// @f4 0x1409a9110
namespace f4m_1409a9110 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_14094c6c0();

void FUN_1409a9110(void)
{
    FUN_14094c6c0();
    return;
}
}   // namespace f4m_1409a9110

// @f4 0x1409a9120
namespace f4m_1409a9120 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_14094c950();

void FUN_1409a9120(void)
{
    FUN_14094c950();
    return;
}
}   // namespace f4m_1409a9120

// @f4 0x1409a9130
namespace f4m_1409a9130 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_14094cbe0();

void FUN_1409a9130(void)
{
    FUN_14094cbe0();
    return;
}
}   // namespace f4m_1409a9130

// @f4 0x1409a9140
namespace f4m_1409a9140 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_14094ce70();

void FUN_1409a9140(void)
{
    FUN_14094ce70();
    return;
}
}   // namespace f4m_1409a9140

// @f4 0x1409a9150
namespace f4m_1409a9150 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_14099e820();

void FUN_1409a9150(void)
{
    FUN_14099e820();
    return;
}
}   // namespace f4m_1409a9150

// @f4 0x1409a9160
namespace f4m_1409a9160 {
extern "C" uint8_t DAT_145a5d000;

struct _1409a9160_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409a9160_InnerA {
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
    _1409a9160_Vec3 pos;
};

struct _1409a9160_InnerB {
    uint32_t u00;
    uint8_t pad04[44];
    _1409a9160_Vec3 pos;
};

struct _1409a9160_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409a9160_InnerA inner;
};

struct _1409a9160_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409a9160_InnerB inner;
};

struct _1409a9160_Query {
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
    _1409a9160_Vec3 pos;
};

extern "C" uint64_t FUN_1409a9c70(_1409a9160_Query* q, const _1409a9160_InnerB* bInner);
extern "C" uint64_t FUN_14094d270(const _1409a9160_ShapeA* a, const _1409a9160_ShapeB* b);

inline bool IsPairFlagSet_1409a9160(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_1409a9160(const _1409a9160_ShapeA* a, const _1409a9160_ShapeB* b) {
    if (IsPairFlagSet_1409a9160(a->flags) && IsPairFlagSet_1409a9160(b->flags)) {
        float f0c = a->inner.f0c;
        float f10 = a->inner.f10;
        _1409a9160_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409a9160_Query q;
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
        return FUN_1409a9c70(&q, &b->inner);
    }
    return FUN_14094d270(a, b);
}
}   // namespace f4m_1409a9160

// @f4 0x1409a9260
namespace f4m_1409a9260 {
extern "C" uint8_t DAT_145a5d000;

struct _1409a9260_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409a9260_InnerA {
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
    _1409a9260_Vec3 pos;
};

struct _1409a9260_InnerB {
    uint32_t u00;
    uint8_t pad04[40];
    _1409a9260_Vec3 pos;
};

struct _1409a9260_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409a9260_InnerA inner;
};

struct _1409a9260_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409a9260_InnerB inner;
};

struct _1409a9260_Query {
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
    _1409a9260_Vec3 pos;
};

extern "C" uint64_t FUN_1409a9870(_1409a9260_Query* q, const _1409a9260_InnerB* bInner);
extern "C" uint64_t FUN_14094d500(const _1409a9260_ShapeA* a, const _1409a9260_ShapeB* b);

inline bool IsPairFlagSet_1409a9260(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_1409a9260(const _1409a9260_ShapeA* a, const _1409a9260_ShapeB* b) {
    if (IsPairFlagSet_1409a9260(a->flags) && IsPairFlagSet_1409a9260(b->flags)) {
        float f0c = a->inner.f0c;
        float f10 = a->inner.f10;
        _1409a9260_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409a9260_Query q;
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
        return FUN_1409a9870(&q, &b->inner);
    }
    return FUN_14094d500(a, b);
}
}   // namespace f4m_1409a9260

// @f4 0x1409a9360
namespace f4m_1409a9360 {
extern "C" uint8_t DAT_145a5d000;

struct BoundFlags
{
    char bits;

    BoundFlags() : bits(0) {}
    bool IsActive() const { return (bool)(((uint32_t)bits >> 1) & 1); }
};

struct BoundHeader
{
    uint16_t type;
    uint8_t group;
    BoundFlags flags;

    BoundHeader() : type(0), group(DAT_145a5d000) {}
    bool IsActive() const { return flags.IsActive(); }
};

struct Offset3
{
    float x, y, z;
    Offset3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
};

struct BoundTarget : BoundHeader
{
    uint32_t head[3];
    float body[32];
    float center[3];
};

struct ShapeBound : BoundHeader
{
    uint32_t id;
    uint32_t kind;
    float body[10];
    float center[3];

    ShapeBound(const ShapeBound& src, const Offset3& d)
    {
        id = src.id;
        kind = src.kind;
        body[0] = src.body[0];
        body[1] = src.body[1];
        body[2] = src.body[2];
        body[3] = src.body[3];
        body[4] = src.body[4];
        body[5] = src.body[5];
        body[6] = src.body[6];
        body[7] = src.body[7];
        body[8] = src.body[8];
        body[9] = src.body[9];
        center[0] = d.x;
        center[1] = d.y;
        center[2] = d.z;
    }
};

bool FUN_14094d790(ShapeBound* a, BoundTarget* b);
bool FUN_1409a9970(ShapeBound* a, float* b);

bool FUN_1409a9360(ShapeBound* self, BoundTarget* other)
{
    if (self->IsActive() && other->IsActive())
    {
        Offset3 d(self->center[0] - other->center[0], self->center[1] - other->center[1], self->center[2] - other->center[2]);
        ShapeBound local(*self, d);
        return FUN_1409a9970(&local, other->body);
    }
    return FUN_14094d790(self, other);
}
}   // namespace f4m_1409a9360

// @f4 0x1409a9470
namespace f4m_1409a9470 {
extern "C" uint8_t DAT_145a5d000;

struct _1409a9470_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409a9470_InnerA {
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
    _1409a9470_Vec3 pos;
};

struct _1409a9470_InnerB {
    uint32_t u00;
    uint8_t pad04[48];
    _1409a9470_Vec3 pos;
};

struct _1409a9470_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409a9470_InnerA inner;
};

struct _1409a9470_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409a9470_InnerB inner;
};

struct _1409a9470_Query {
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
    _1409a9470_Vec3 pos;
};

extern "C" uint64_t FUN_1409a9a70(_1409a9470_Query* q, const _1409a9470_InnerB* bInner);
extern "C" uint64_t FUN_14094da20(const _1409a9470_ShapeA* a, const _1409a9470_ShapeB* b);

inline bool IsPairFlagSet_1409a9470(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_1409a9470(const _1409a9470_ShapeA* a, const _1409a9470_ShapeB* b) {
    if (IsPairFlagSet_1409a9470(a->flags) && IsPairFlagSet_1409a9470(b->flags)) {
        float f0c = a->inner.f0c;
        float f10 = a->inner.f10;
        _1409a9470_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409a9470_Query q;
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
        return FUN_1409a9a70(&q, &b->inner);
    }
    return FUN_14094da20(a, b);
}
}   // namespace f4m_1409a9470

// @f4 0x1409a9570
namespace f4m_1409a9570 {
extern "C" uint8_t DAT_145a5d000;

struct _1409a9570_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409a9570_InnerA {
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
    _1409a9570_Vec3 pos;
};

struct _1409a9570_InnerB {
    uint32_t u00;
    uint8_t pad04[52];
    _1409a9570_Vec3 pos;
};

struct _1409a9570_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409a9570_InnerA inner;
};

struct _1409a9570_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409a9570_InnerB inner;
};

struct _1409a9570_Query {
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
    _1409a9570_Vec3 pos;
};

extern "C" uint64_t FUN_1409a9b70(_1409a9570_Query* q, const _1409a9570_InnerB* bInner);
extern "C" uint64_t FUN_14094dcb0(const _1409a9570_ShapeA* a, const _1409a9570_ShapeB* b);

inline bool IsPairFlagSet_1409a9570(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_1409a9570(const _1409a9570_ShapeA* a, const _1409a9570_ShapeB* b) {
    if (IsPairFlagSet_1409a9570(a->flags) && IsPairFlagSet_1409a9570(b->flags)) {
        float f0c = a->inner.f0c;
        float f10 = a->inner.f10;
        _1409a9570_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409a9570_Query q;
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
        return FUN_1409a9b70(&q, &b->inner);
    }
    return FUN_14094dcb0(a, b);
}
}   // namespace f4m_1409a9570

// @f4 0x1409a9670
namespace f4m_1409a9670 {
extern "C" uint8_t DAT_145a5d000;

struct _1409a9670_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409a9670_InnerA {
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
    _1409a9670_Vec3 pos;
};

struct _1409a9670_InnerB {
    uint32_t u00;
    uint8_t pad04[28];
    _1409a9670_Vec3 pos;
};

struct _1409a9670_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409a9670_InnerA inner;
};

struct _1409a9670_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409a9670_InnerB inner;
};

struct _1409a9670_Query {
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
    _1409a9670_Vec3 pos;
};

extern "C" uint64_t FUN_1409a9d70(_1409a9670_Query* q, const _1409a9670_InnerB* bInner);
extern "C" uint64_t FUN_14094df40(const _1409a9670_ShapeA* a, const _1409a9670_ShapeB* b);

inline bool IsPairFlagSet_1409a9670(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_1409a9670(const _1409a9670_ShapeA* a, const _1409a9670_ShapeB* b) {
    if (IsPairFlagSet_1409a9670(a->flags) && IsPairFlagSet_1409a9670(b->flags)) {
        float f0c = a->inner.f0c;
        float f10 = a->inner.f10;
        _1409a9670_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409a9670_Query q;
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
        return FUN_1409a9d70(&q, &b->inner);
    }
    return FUN_14094df40(a, b);
}
}   // namespace f4m_1409a9670

// @f4 0x1409a9770
namespace f4m_1409a9770 {
extern "C" uint8_t DAT_145a5d000;

struct _1409a9770_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409a9770_InnerA {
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
    _1409a9770_Vec3 pos;
};

struct _1409a9770_InnerB {
    uint32_t u00;
    uint8_t pad04[32];
    _1409a9770_Vec3 pos;
};

struct _1409a9770_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409a9770_InnerA inner;
};

struct _1409a9770_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409a9770_InnerB inner;
};

struct _1409a9770_Query {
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
    _1409a9770_Vec3 pos;
};

extern "C" uint64_t FUN_1409a9e70(_1409a9770_Query* q, const _1409a9770_InnerB* bInner);
extern "C" uint64_t FUN_14094e1d0(const _1409a9770_ShapeA* a, const _1409a9770_ShapeB* b);

inline bool IsPairFlagSet_1409a9770(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_1409a9770(const _1409a9770_ShapeA* a, const _1409a9770_ShapeB* b) {
    if (IsPairFlagSet_1409a9770(a->flags) && IsPairFlagSet_1409a9770(b->flags)) {
        float f0c = a->inner.f0c;
        float f10 = a->inner.f10;
        _1409a9770_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409a9770_Query q;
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
        return FUN_1409a9e70(&q, &b->inner);
    }
    return FUN_14094e1d0(a, b);
}
}   // namespace f4m_1409a9770

// @f4 0x1409a9870
namespace f4m_1409a9870 {
extern "C" uint8_t DAT_145a5d000;

struct _1409a9870_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409a9870_InnerA {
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
    _1409a9870_Vec3 pos;
};

struct _1409a9870_InnerB {
    uint32_t u00;
    uint8_t pad04[24];
    _1409a9870_Vec3 pos;
};

struct _1409a9870_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409a9870_InnerA inner;
};

struct _1409a9870_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409a9870_InnerB inner;
};

struct _1409a9870_Query {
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
    _1409a9870_Vec3 pos;
};

extern "C" uint64_t FUN_14094f3c0(_1409a9870_Query* q, const _1409a9870_InnerB* bInner);
extern "C" uint64_t FUN_14094e460(const _1409a9870_ShapeA* a, const _1409a9870_ShapeB* b);

inline bool IsPairFlagSet_1409a9870(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_1409a9870(const _1409a9870_ShapeA* a, const _1409a9870_ShapeB* b) {
    if (IsPairFlagSet_1409a9870(a->flags) && IsPairFlagSet_1409a9870(b->flags)) {
        float f0c = a->inner.f0c;
        float f10 = a->inner.f10;
        _1409a9870_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409a9870_Query q;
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
        return FUN_14094f3c0(&q, &b->inner);
    }
    return FUN_14094e460(a, b);
}
}   // namespace f4m_1409a9870

// @f4 0x1409a9970
namespace f4m_1409a9970 {
extern "C" uint8_t FUN_145a5d000;

struct _1409a9970_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409a9970_InnerA {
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
    _1409a9970_Vec3 pos;
};

struct _1409a9970_InnerB {
    uint32_t u00;
    uint8_t pad04[92];
    _1409a9970_Vec3 pos;
};

struct _1409a9970_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409a9970_InnerA inner;
};

struct _1409a9970_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    uint8_t pad04[12];
    _1409a9970_InnerB inner;
};

struct _1409a9970_Query {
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
    _1409a9970_Vec3 pos;
};

extern "C" uint64_t FUN_14094f650(_1409a9970_Query* q, const _1409a9970_InnerB* bInner);
extern "C" uint64_t FUN_14094e6f0(const _1409a9970_ShapeA* a, const _1409a9970_ShapeB* b);

inline bool IsPairFlagSet_1409a9970(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_1409a9970(const _1409a9970_ShapeA* a, const _1409a9970_ShapeB* b) {
    if (IsPairFlagSet_1409a9970(a->flags) && IsPairFlagSet_1409a9970(b->flags)) {
        float f0c = a->inner.f0c;
        float f10 = a->inner.f10;
        _1409a9970_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409a9970_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = FUN_145a5d000;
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
        return FUN_14094f650(&q, &b->inner);
    }
    return FUN_14094e6f0(a, b);
}
}   // namespace f4m_1409a9970

// @f4 0x1409a9a70
namespace f4m_1409a9a70 {
extern "C" uint8_t DAT_145a5d000;

struct _1409a9a70_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409a9a70_InnerA {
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
    _1409a9a70_Vec3 pos;
};

struct _1409a9a70_InnerB {
    uint32_t u00;
    uint8_t pad04[32];
    _1409a9a70_Vec3 pos;
};

struct _1409a9a70_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409a9a70_InnerA inner;
};

struct _1409a9a70_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409a9a70_InnerB inner;
};

struct _1409a9a70_Query {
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
    _1409a9a70_Vec3 pos;
};

extern "C" uint64_t FUN_14094f8e0(_1409a9a70_Query* q, const _1409a9a70_InnerB* bInner);
extern "C" uint64_t FUN_14094e980(const _1409a9a70_ShapeA* a, const _1409a9a70_ShapeB* b);

inline bool IsPairFlagSet_1409a9a70(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_1409a9a70(const _1409a9a70_ShapeA* a, const _1409a9a70_ShapeB* b) {
    if (IsPairFlagSet_1409a9a70(a->flags) && IsPairFlagSet_1409a9a70(b->flags)) {
        float f0c = a->inner.f0c;
        float f10 = a->inner.f10;
        _1409a9a70_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409a9a70_Query q;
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
        return FUN_14094f8e0(&q, &b->inner);
    }
    return FUN_14094e980(a, b);
}
}   // namespace f4m_1409a9a70

// @f4 0x1409a9b70
namespace f4m_1409a9b70 {
struct Vec3 {
    float x;
    float y;
    float z;
};

// Transform block handed to the trail emitter: a signed flag byte at +3,
// two dwords, ten floats and a position vector at +0x34.
struct Xform {
    unsigned short m00;        // +0x00
    unsigned char m02;         // +0x02
    signed char m03;           // +0x03
    unsigned int m04;          // +0x04
    unsigned int m08;          // +0x08
    float f0c;                 // +0x0C
    float f10;                 // +0x10
    float f14;                 // +0x14
    float f18;                 // +0x18
    float f1c;                 // +0x1C
    float f20;                 // +0x20
    float f24;                 // +0x24
    float f28;                 // +0x28
    float f2c;                 // +0x2C
    float f30;                 // +0x30
    Vec3 pos;                  // +0x34

    bool IsBlended() const { return (((unsigned int)m03 >> 1) & 1) != 0; }
};

extern unsigned char DAT_145a5d000;

void FUN_14094fb70(Xform* xform, void* other);
void FUN_14094ec10(Xform* self, void* other);

// Steps one trail segment between two transforms: the scratch transform takes
// the header default, copies the ten floats and offsets its position by the
// parameter triple.  Non-blended inputs go straight to the plain emitter.
void FUN_1409a9b70(Xform* self, float* other)
{
    if (self->IsBlended() && ((const Xform*)other)->IsBlended()) {
        ++other;
        Vec3 delta;
        delta.x = self->pos.x - other[10];
        delta.y = self->pos.y - other[11];
        delta.z = self->pos.z - other[12];

        Xform x;
        x.m00 = 0;
        x.m02 = DAT_145a5d000;
        x.m03 = 0;
        x.m04 = self->m04;
        x.m08 = self->m08;
        x.f0c = self->f0c;
        x.f10 = self->f10;
        x.f14 = self->f14;
        x.f18 = self->f18;
        x.f1c = self->f1c;
        x.f20 = self->f20;
        x.f24 = self->f24;
        x.f28 = self->f28;
        x.f2c = self->f2c;
        x.f30 = self->f30;
        x.pos = delta;

        FUN_14094fb70(&x, other);
    } else {
        FUN_14094ec10(self, other);
    }
}
}   // namespace f4m_1409a9b70

// @f4 0x1409a9c70
namespace f4m_1409a9c70 {
extern "C" uint8_t DAT_145a5d000;

struct _1409a9c70_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409a9c70_InnerA {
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
    _1409a9c70_Vec3 pos;
};

struct _1409a9c70_InnerB {
    uint32_t u00;
    uint8_t pad04[28];
    _1409a9c70_Vec3 pos;
};

struct _1409a9c70_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409a9c70_InnerA inner;
};

struct _1409a9c70_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409a9c70_InnerB inner;
};

struct _1409a9c70_Query {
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
    _1409a9c70_Vec3 pos;
};

extern "C" uint64_t FUN_14094fe00(_1409a9c70_Query* q, const _1409a9c70_InnerB* bInner);
extern "C" uint64_t FUN_14094eea0(const _1409a9c70_ShapeA* a, const _1409a9c70_ShapeB* b);

inline bool IsPairFlagSet_1409a9c70(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_1409a9c70(const _1409a9c70_ShapeA* a, const _1409a9c70_ShapeB* b) {
    if (IsPairFlagSet_1409a9c70(a->flags) && IsPairFlagSet_1409a9c70(b->flags)) {
        float f0c = a->inner.f0c;
        float f10 = a->inner.f10;
        _1409a9c70_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409a9c70_Query q;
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
        return FUN_14094fe00(&q, &b->inner);
    }
    return FUN_14094eea0(a, b);
}
}   // namespace f4m_1409a9c70

// @f4 0x1409a9d70
namespace f4m_1409a9d70 {
extern "C" uint8_t DAT_145a5d000;

struct _1409a9d70_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409a9d70_InnerA {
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
    _1409a9d70_Vec3 pos;
};

struct _1409a9d70_InnerB {
    uint32_t u00;
    uint8_t pad04[12];
    _1409a9d70_Vec3 pos;
};

struct _1409a9d70_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409a9d70_InnerA inner;
};

struct _1409a9d70_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409a9d70_InnerB inner;
};

struct _1409a9d70_Query {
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
    _1409a9d70_Vec3 pos;
};

extern "C" uint64_t FUN_140950090(_1409a9d70_Query* q, const _1409a9d70_InnerB* bInner);
extern "C" uint64_t FUN_14094f130(const _1409a9d70_ShapeA* a, const _1409a9d70_ShapeB* b);

inline bool IsPairFlagSet_1409a9d70(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_1409a9d70(const _1409a9d70_ShapeA* a, const _1409a9d70_ShapeB* b) {
    if (IsPairFlagSet_1409a9d70(a->flags) && IsPairFlagSet_1409a9d70(b->flags)) {
        float f0c = a->inner.f0c;
        float f10 = a->inner.f10;
        _1409a9d70_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409a9d70_Query q;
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
        return FUN_140950090(&q, &b->inner);
    }
    return FUN_14094f130(a, b);
}
}   // namespace f4m_1409a9d70

// @f4 0x1409a9e70
namespace f4m_1409a9e70 {
extern "C" uint8_t DAT_145a5d000;

struct _1409a9e70_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409a9e70_InnerA {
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
    _1409a9e70_Vec3 pos;
};

struct _1409a9e70_InnerB {
    uint32_t u00;
    uint8_t pad04[16];
    _1409a9e70_Vec3 pos;
};

struct _1409a9e70_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409a9e70_InnerA inner;
};

struct _1409a9e70_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409a9e70_InnerB inner;
};

struct _1409a9e70_Query {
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
    _1409a9e70_Vec3 pos;
};

extern "C" uint64_t FUN_14099ea40(_1409a9e70_Query* q, const _1409a9e70_InnerB* bInner);
extern "C" uint64_t FUN_1409a20d0(const _1409a9e70_ShapeA* a, const _1409a9e70_ShapeB* b);

inline bool IsPairFlagSet_1409a9e70(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_1409a9e70(const _1409a9e70_ShapeA* a, const _1409a9e70_ShapeB* b) {
    if (IsPairFlagSet_1409a9e70(a->flags) && IsPairFlagSet_1409a9e70(b->flags)) {
        float f0c = a->inner.f0c;
        float f10 = a->inner.f10;
        _1409a9e70_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409a9e70_Query q;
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
        return FUN_14099ea40(&q, &b->inner);
    }
    return FUN_1409a20d0(a, b);
}
}   // namespace f4m_1409a9e70

// @f4 0x1409a9f70
namespace f4m_1409a9f70 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_14094f3c0();

void FUN_1409a9f70(void)
{
    FUN_14094f3c0();
    return;
}
}   // namespace f4m_1409a9f70

// @f4 0x1409a9f80
namespace f4m_1409a9f80 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_14094f650();

void FUN_1409a9f80(void)
{
    FUN_14094f650();
    return;
}
}   // namespace f4m_1409a9f80

// @f4 0x1409a9f90
namespace f4m_1409a9f90 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_14094f8e0();

void FUN_1409a9f90(void)
{
    FUN_14094f8e0();
    return;
}
}   // namespace f4m_1409a9f90

// @f4 0x1409a9fa0
namespace f4m_1409a9fa0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_14094fb70();

void FUN_1409a9fa0(void)
{
    FUN_14094fb70();
    return;
}
}   // namespace f4m_1409a9fa0

// @f4 0x1409a9fb0
namespace f4m_1409a9fb0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_14094fe00();

void FUN_1409a9fb0(void)
{
    FUN_14094fe00();
    return;
}
}   // namespace f4m_1409a9fb0

// @f4 0x1409a9fc0
namespace f4m_1409a9fc0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_140950090();

void FUN_1409a9fc0(void)
{
    FUN_140950090();
    return;
}
}   // namespace f4m_1409a9fc0

// @f4 0x1409a9fd0
namespace f4m_1409a9fd0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_14099ea40();

void FUN_1409a9fd0(void)
{
    FUN_14099ea40();
    return;
}
}   // namespace f4m_1409a9fd0

// @f4 0x1409a9fe0
namespace f4m_1409a9fe0 {
extern "C" uint8_t DAT_145a5cfec;

struct _1409a9fe0_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409a9fe0_InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    _1409a9fe0_Vec3 pos;
};

struct _1409a9fe0_InnerB {
    uint32_t u00;
    uint8_t pad04[28];
    _1409a9fe0_Vec3 pos;
};

struct _1409a9fe0_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409a9fe0_InnerA inner;
};

struct _1409a9fe0_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409a9fe0_InnerB inner;
};

struct _1409a9fe0_Query {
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
    _1409a9fe0_Vec3 pos;
};

extern "C" uint64_t FUN_1409aaa60(_1409a9fe0_Query* q, const _1409a9fe0_InnerB* bInner);
extern "C" uint64_t FUN_140950490(const _1409a9fe0_ShapeA* a, const _1409a9fe0_ShapeB* b);

inline bool IsPairFlagSet_1409a9fe0(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_1409a9fe0(const _1409a9fe0_ShapeA* a, const _1409a9fe0_ShapeB* b) {
    if (IsPairFlagSet_1409a9fe0(a->flags) && IsPairFlagSet_1409a9fe0(b->flags)) {
        float f0c = a->inner.f0c;
        float f10 = a->inner.f10;
        _1409a9fe0_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409a9fe0_Query q;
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
        return FUN_1409aaa60(&q, &b->inner);
    }
    return FUN_140950490(a, b);
}
}   // namespace f4m_1409a9fe0
