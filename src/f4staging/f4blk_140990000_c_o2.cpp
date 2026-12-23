// src/f4staging/f4blk_140990000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14099c030
namespace f4m_14099c030 {
extern "C" uint8_t DAT_145a5cfe0;

struct _14099c030_Vec3 {
    float x;
    float y;
    float z;
};

struct _14099c030_InnerA {
    uint32_t u04;
    _14099c030_Vec3 v08;
    _14099c030_Vec3 pos;
};

struct _14099c030_InnerB;

struct _14099c030_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _14099c030_InnerA inner;
};

struct _14099c030_InnerB {
    uint32_t u00;
    uint8_t pad04[28];
    _14099c030_Vec3 pos;
};

struct _14099c030_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _14099c030_InnerB inner;
};

struct _14099c030_Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    _14099c030_Vec3 v08;
    _14099c030_Vec3 pos;
};

extern "C" uint64_t FUN_140904a80(_14099c030_Query* q, const _14099c030_InnerB* bInner);
extern "C" uint64_t FUN_140903490(const _14099c030_ShapeA* a, const _14099c030_ShapeB* b);

inline bool IsPairFlagSet_14099c030(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_14099c030(const _14099c030_ShapeA* a, const _14099c030_ShapeB* b) {
    if (IsPairFlagSet_14099c030(a->flags) && IsPairFlagSet_14099c030(b->flags)) {
        _14099c030_Vec3 v08 = a->inner.v08;
        _14099c030_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _14099c030_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = DAT_145a5cfe0;
        q.u04 = a->inner.u04;
        q.v08 = v08;
        q.pos = diff;
        return FUN_140904a80(&q, &b->inner);
    }
    return FUN_140903490(a, b);
}
}   // namespace f4m_14099c030

// @f4 0x14099c0e0
namespace f4m_14099c0e0 {
extern "C" uint8_t DAT_145a5cfe0;

struct _14099c0e0_Vec3 {
    float x;
    float y;
    float z;
};

struct _14099c0e0_InnerA {
    uint32_t u04;
    _14099c0e0_Vec3 v08;
    _14099c0e0_Vec3 pos;
};

struct _14099c0e0_InnerB;

struct _14099c0e0_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _14099c0e0_InnerA inner;
};

struct _14099c0e0_InnerB {
    uint32_t u00;
    uint8_t pad04[16];
    _14099c0e0_Vec3 pos;
};

struct _14099c0e0_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _14099c0e0_InnerB inner;
};

struct _14099c0e0_Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    _14099c0e0_Vec3 v08;
    _14099c0e0_Vec3 pos;
};

extern "C" uint64_t FUN_14098b610(_14099c0e0_Query* q, const _14099c0e0_InnerB* bInner);
extern "C" uint64_t FUN_14098ea90(const _14099c0e0_ShapeA* a, const _14099c0e0_ShapeB* b);

inline bool IsPairFlagSet_14099c0e0(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_14099c0e0(const _14099c0e0_ShapeA* a, const _14099c0e0_ShapeB* b) {
    if (IsPairFlagSet_14099c0e0(a->flags) && IsPairFlagSet_14099c0e0(b->flags)) {
        _14099c0e0_Vec3 v08 = a->inner.v08;
        _14099c0e0_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _14099c0e0_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = DAT_145a5cfe0;
        q.u04 = a->inner.u04;
        q.v08 = v08;
        q.pos = diff;
        return FUN_14098b610(&q, &b->inner);
    }
    return FUN_14098ea90(a, b);
}
}   // namespace f4m_14099c0e0

// @f4 0x14099c190
namespace f4m_14099c190 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_140903800();

void FUN_14099c190(void)
{
    FUN_140903800();
    return;
}
}   // namespace f4m_14099c190

// @f4 0x14099c1a0
namespace f4m_14099c1a0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_140903c90();

void FUN_14099c1a0(void)
{
    FUN_140903c90();
    return;
}
}   // namespace f4m_14099c1a0

// @f4 0x14099c1b0
namespace f4m_14099c1b0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_1409040f0();

void FUN_14099c1b0(void)
{
    FUN_1409040f0();
    return;
}
}   // namespace f4m_14099c1b0

// @f4 0x14099c1c0
namespace f4m_14099c1c0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_140904620();

void FUN_14099c1c0(void)
{
    FUN_140904620();
    return;
}
}   // namespace f4m_14099c1c0

// @f4 0x14099c1d0
namespace f4m_14099c1d0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_140904a80();

void FUN_14099c1d0(void)
{
    FUN_140904a80();
    return;
}
}   // namespace f4m_14099c1d0

// @f4 0x14099c1e0
namespace f4m_14099c1e0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_140904ee0();

void FUN_14099c1e0(void)
{
    FUN_140904ee0();
    return;
}
}   // namespace f4m_14099c1e0

// @f4 0x14099c1f0
namespace f4m_14099c1f0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_14098b610();

void FUN_14099c1f0(void)
{
    FUN_14098b610();
    return;
}
}   // namespace f4m_14099c1f0

// @f4 0x14099c200
namespace f4m_14099c200 {
extern "C" uint8_t DAT_145a5cfbc;

struct _14099c200_Vec3 {
    float x;
    float y;
    float z;
};

struct _14099c200_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    _14099c200_Vec3 pos;
};

struct _14099c200_InnerB {
    uint32_t u00;
    uint8_t pad04[0x10];
    _14099c200_Vec3 pos;
};

struct _14099c200_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _14099c200_InnerA inner;
};

struct _14099c200_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _14099c200_InnerB inner;
};

struct _14099c200_Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    _14099c200_Vec3 pos;
};

extern "C" uint64_t FUN_14098b850(_14099c200_Query* q, const _14099c200_InnerB* bInner);
extern "C" uint64_t FUN_14098eba0(const _14099c200_ShapeA* a, const _14099c200_ShapeB* b);

inline bool IsPairFlagSet_14099c200(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_14099c200(const _14099c200_ShapeA* a, const _14099c200_ShapeB* b) {
    if (IsPairFlagSet_14099c200(a->flags) && IsPairFlagSet_14099c200(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _14099c200_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _14099c200_Query q;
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
        return FUN_14098b850(&q, &b->inner);
    }
    return FUN_14098eba0(a, b);
}
}   // namespace f4m_14099c200

// @f4 0x14099c2c0
namespace f4m_14099c2c0 {
extern "C" uint8_t DAT_145a5cfbc;

struct _14099c2c0_Vec3 {
    float x;
    float y;
    float z;
};

struct _14099c2c0_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    _14099c2c0_Vec3 pos;
};

struct _14099c2c0_InnerB {
    uint32_t u00;
    uint8_t pad04[40];
    _14099c2c0_Vec3 pos;
};

struct _14099c2c0_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _14099c2c0_InnerA inner;
};

struct _14099c2c0_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _14099c2c0_InnerB inner;
};

struct _14099c2c0_Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    _14099c2c0_Vec3 pos;
};

extern "C" uint64_t FUN_14099c800(_14099c2c0_Query* q, const _14099c2c0_InnerB* bInner);
extern "C" uint64_t FUN_14098ed10(const _14099c2c0_ShapeA* a, const _14099c2c0_ShapeB* b);

inline bool IsPairFlagSet_14099c2c0(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_14099c2c0(const _14099c2c0_ShapeA* a, const _14099c2c0_ShapeB* b) {
    if (IsPairFlagSet_14099c2c0(a->flags) && IsPairFlagSet_14099c2c0(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _14099c2c0_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _14099c2c0_Query q;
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
        return FUN_14099c800(&q, &b->inner);
    }
    return FUN_14098ed10(a, b);
}
}   // namespace f4m_14099c2c0

// @f4 0x14099c380
namespace f4m_14099c380 {
extern "C" uint8_t DAT_145a5cfbc;

struct _14099c380_Vec3 {
    float x;
    float y;
    float z;
};

struct _14099c380_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    _14099c380_Vec3 pos;
};

struct _14099c380_InnerB {
    uint32_t u00;
    uint8_t pad04[124];
    _14099c380_Vec3 pos;
};

struct _14099c380_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _14099c380_InnerA inner;
};

struct _14099c380_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    uint8_t pad04[12];
    _14099c380_InnerB inner;
};

struct _14099c380_Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    _14099c380_Vec3 pos;
};

extern "C" uint64_t FUN_14099c920(_14099c380_Query* q, const _14099c380_InnerB* bInner);
extern "C" uint64_t FUN_14098edc0(const _14099c380_ShapeA* a, const _14099c380_ShapeB* b);

inline bool IsPairFlagSet_14099c380(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_14099c380(const _14099c380_ShapeA* a, const _14099c380_ShapeB* b) {
    if (IsPairFlagSet_14099c380(a->flags) && IsPairFlagSet_14099c380(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _14099c380_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _14099c380_Query q;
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
        return FUN_14099c920(&q, &b->inner);
    }
    return FUN_14098edc0(a, b);
}
}   // namespace f4m_14099c380

// @f4 0x14099c440
namespace f4m_14099c440 {
extern "C" uint8_t DAT_145a5cfbc;

struct _14099c440_Vec3 {
    float x;
    float y;
    float z;
};

struct _14099c440_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    _14099c440_Vec3 pos;
};

struct _14099c440_InnerB {
    uint32_t u00;
    uint8_t pad04[48];
    _14099c440_Vec3 pos;
};

struct _14099c440_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _14099c440_InnerA inner;
};

struct _14099c440_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _14099c440_InnerB inner;
};

struct _14099c440_Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    _14099c440_Vec3 pos;
};

extern "C" uint64_t FUN_14099ca40(_14099c440_Query* q, const _14099c440_InnerB* bInner);
extern "C" uint64_t FUN_14098ee70(const _14099c440_ShapeA* a, const _14099c440_ShapeB* b);

inline bool IsPairFlagSet_14099c440(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_14099c440(const _14099c440_ShapeA* a, const _14099c440_ShapeB* b) {
    if (IsPairFlagSet_14099c440(a->flags) && IsPairFlagSet_14099c440(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _14099c440_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _14099c440_Query q;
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
        return FUN_14099ca40(&q, &b->inner);
    }
    return FUN_14098ee70(a, b);
}
}   // namespace f4m_14099c440

// @f4 0x14099c500
namespace f4m_14099c500 {
extern "C" uint8_t DAT_145a5cfbc;

struct _14099c500_Vec3 {
    float x;
    float y;
    float z;
};

struct _14099c500_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    _14099c500_Vec3 pos;
};

struct _14099c500_InnerB {
    uint32_t u00;
    uint8_t pad04[52];
    _14099c500_Vec3 pos;
};

struct _14099c500_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _14099c500_InnerA inner;
};

struct _14099c500_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _14099c500_InnerB inner;
};

struct _14099c500_Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    _14099c500_Vec3 pos;
};

extern "C" uint64_t FUN_14099cb00(_14099c500_Query* q, const _14099c500_InnerB* bInner);
extern "C" uint64_t FUN_14098ef20(const _14099c500_ShapeA* a, const _14099c500_ShapeB* b);

inline bool IsPairFlagSet_14099c500(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_14099c500(const _14099c500_ShapeA* a, const _14099c500_ShapeB* b) {
    if (IsPairFlagSet_14099c500(a->flags) && IsPairFlagSet_14099c500(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _14099c500_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _14099c500_Query q;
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
        return FUN_14099cb00(&q, &b->inner);
    }
    return FUN_14098ef20(a, b);
}
}   // namespace f4m_14099c500

// @f4 0x14099c5c0
namespace f4m_14099c5c0 {
extern "C" uint8_t DAT_145a5cfbc;

struct _14099c5c0_Vec3 {
    float x;
    float y;
    float z;
};

struct _14099c5c0_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    _14099c5c0_Vec3 pos;
};

struct _14099c5c0_InnerB {
    uint32_t u00;
    uint8_t pad04[44];
    _14099c5c0_Vec3 pos;
};

struct _14099c5c0_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _14099c5c0_InnerA inner;
};

struct _14099c5c0_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _14099c5c0_InnerB inner;
};

struct _14099c5c0_Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    _14099c5c0_Vec3 pos;
};

extern "C" uint64_t FUN_14099cc20(_14099c5c0_Query* q, const _14099c5c0_InnerB* bInner);
extern "C" uint64_t FUN_14098efd0(const _14099c5c0_ShapeA* a, const _14099c5c0_ShapeB* b);

inline bool IsPairFlagSet_14099c5c0(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_14099c5c0(const _14099c5c0_ShapeA* a, const _14099c5c0_ShapeB* b) {
    if (IsPairFlagSet_14099c5c0(a->flags) && IsPairFlagSet_14099c5c0(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _14099c5c0_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _14099c5c0_Query q;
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
        return FUN_14099cc20(&q, &b->inner);
    }
    return FUN_14098efd0(a, b);
}
}   // namespace f4m_14099c5c0

// @f4 0x14099c680
namespace f4m_14099c680 {
extern "C" uint8_t DAT_145a5cfbc;

struct _14099c680_Vec3 {
    float x;
    float y;
    float z;
};

struct _14099c680_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    _14099c680_Vec3 pos;
};

struct _14099c680_InnerB {
    uint32_t u00;
    uint8_t pad04[28];
    _14099c680_Vec3 pos;
};

struct _14099c680_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _14099c680_InnerA inner;
};

struct _14099c680_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _14099c680_InnerB inner;
};

struct _14099c680_Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    _14099c680_Vec3 pos;
};

extern "C" uint64_t FUN_14099cd40(_14099c680_Query* q, const _14099c680_InnerB* bInner);
extern "C" uint64_t FUN_14098f080(const _14099c680_ShapeA* a, const _14099c680_ShapeB* b);

inline bool IsPairFlagSet_14099c680(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_14099c680(const _14099c680_ShapeA* a, const _14099c680_ShapeB* b) {
    if (IsPairFlagSet_14099c680(a->flags) && IsPairFlagSet_14099c680(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _14099c680_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _14099c680_Query q;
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
        return FUN_14099cd40(&q, &b->inner);
    }
    return FUN_14098f080(a, b);
}
}   // namespace f4m_14099c680

// @f4 0x14099c740
namespace f4m_14099c740 {
extern "C" uint8_t DAT_145a5cfbc;

struct _14099c740_Vec3 {
    float x;
    float y;
    float z;
};

struct _14099c740_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    _14099c740_Vec3 pos;
};

struct _14099c740_InnerB {
    uint32_t u00;
    uint8_t pad04[32];
    _14099c740_Vec3 pos;
};

struct _14099c740_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _14099c740_InnerA inner;
};

struct _14099c740_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _14099c740_InnerB inner;
};

struct _14099c740_Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    _14099c740_Vec3 pos;
};

extern "C" uint64_t FUN_14099c200(_14099c740_Query* q, const _14099c740_InnerB* bInner);
extern "C" uint64_t FUN_14098f130(const _14099c740_ShapeA* a, const _14099c740_ShapeB* b);

inline bool IsPairFlagSet_14099c740(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_14099c740(const _14099c740_ShapeA* a, const _14099c740_ShapeB* b) {
    if (IsPairFlagSet_14099c740(a->flags) && IsPairFlagSet_14099c740(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _14099c740_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _14099c740_Query q;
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
        return FUN_14099c200(&q, &b->inner);
    }
    return FUN_14098f130(a, b);
}
}   // namespace f4m_14099c740

// @f4 0x14099c800
namespace f4m_14099c800 {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  NiPoint3() {}
  NiPoint3(const NiPoint3& p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
  NiPoint3 operator+(const NiPoint3 &v) const {
    return NiPoint3(x + v.x, y + v.y, z + v.z);
  }
  NiPoint3 operator-(const NiPoint3 &v) const {
    return NiPoint3(x - v.x, y - v.y, z - v.z);
  }
  float LengthSquared() const { return x * x + y * y + z * z; }
};
extern unsigned char DAT_145a5cfb8;
namespace CombatMathUtilities {

class Shape {
public:
    unsigned short type;
    unsigned char category;
    signed char flags;
    Shape() : type(0), category(DAT_145a5cfb8), flags(0) {}
    bool HasFlag(unsigned index) const { return ((unsigned(flags) >> index) & 1) != 0; }
};
struct Segment {
  NiPoint3 start, direction;
  float lengthSquared;
  Segment(const NiPoint3 &from, const NiPoint3 &to)
      : start(from), direction(to - from), lengthSquared(direction.LengthSquared()) {}
};
class Sphere : public Shape {
public:
  NiPoint3 center;
  float radius;
};
class Capsule : public Shape {
public:
  Segment axis;
  float radius;
  Capsule(const Sphere& sphere, const NiPoint3& displacement)
      : axis(sphere.center, sphere.center + displacement), radius(sphere.radius) {}

};
template<class T> class SweptShape : public Shape {
public:
  T baseShape;
  NiPoint3 sweep;
  SweptShape(const SweptShape& original, const NiPoint3& displacement)
      : Shape(original), baseShape(original.baseShape), sweep(displacement) {}
};
class AABB : public Shape {
    NiPoint3 minimum, maximum;
};
template<class A, class B> class CalculateDistanceDispatcher {
public:
    static float CalculateDistance(const Shape&, const Shape&);
};
typedef SweptShape<Sphere> SweptSphere;
typedef SweptShape<AABB> SweptAABB;
extern float FUN_14098f1e0(const SweptSphere&, const SweptAABB&);
extern float FUN_140910140(const Capsule&, const AABB&);

template<>
// src: PC_PDB_2019 0x14099c800
float CalculateDistanceDispatcher<SweptSphere, SweptAABB>::CalculateDistance(
    const Shape& arShape1, const Shape& arShape2)
{
    const SweptSphere& first = static_cast<const SweptSphere&>(arShape1);
    const SweptAABB& second = static_cast<const SweptAABB&>(arShape2);
    if (first.HasFlag(1) && second.HasFlag(1)) {
        SweptSphere relative(first, first.sweep - second.sweep);
        Capsule capsule(relative.baseShape, relative.sweep);
        return FUN_140910140(capsule, second.baseShape);
    }
    return FUN_14098f1e0(first, second);
}
}
}   // namespace f4m_14099c800

// @f4 0x14099c920
namespace f4m_14099c920 {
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

// A line segment: start, direction (end - start) and the direction's squared length.
struct SegmentShape
{
	NiPoint3 m_start;
	NiPoint3 m_direction;
	float m_lengthSquared;

	SegmentShape(const NiPoint3& a_start, const NiPoint3& a_end)
	{
		m_direction = a_end - a_start;
		m_lengthSquared = m_direction.SqrLength();
		m_start = a_start;
	}
};

extern bool DAT_145a5cfb8;

// A shape header: kind, a flag from a global setting.
struct ShapeHeader
{
	unsigned short m_kind;
	bool m_flag;
	bool m_unk03;

	ShapeHeader() : m_kind(0), m_flag(DAT_145a5cfb8), m_unk03(false) {}
};

// A capsule built on the stack: the header, the segment and the radius.
struct CapsuleShape : ShapeHeader
{
	SegmentShape m_segment;
	float m_radius;

	CapsuleShape(const NiPoint3& a_start, const NiPoint3& a_end, float a_radius) :
		m_segment(a_start, a_end), m_radius(a_radius)
	{
	}
};

// The part of the target handed on to the query (at +0x10 in the target).
struct QueryTarget70Part
{
	int m_unk00;  // 10 in the target
	int m_unk04;  // 14 in the target
	int m_unk08;  // 18 in the target
	int m_unk0C;  // 1C in the target
	int m_unk10;  // 20 in the target
	int m_unk14;  // 24 in the target
	int m_unk18;  // 28 in the target
	int m_unk1C;  // 2C in the target
	int m_unk20;  // 30 in the target
	int m_unk24;  // 34 in the target
	int m_unk28;  // 38 in the target
	int m_unk2C;  // 3C in the target
	int m_unk30;  // 40 in the target
	int m_unk34;  // 44 in the target
	int m_unk38;  // 48 in the target
	int m_unk3C;  // 4C in the target
	int m_unk40;  // 50 in the target
	int m_unk44;  // 54 in the target
	int m_unk48;  // 58 in the target
	int m_unk4C;  // 5C in the target
	int m_unk50;  // 60 in the target
	int m_unk54;  // 64 in the target
	int m_unk58;  // 68 in the target
	int m_unk5C;  // 6C in the target
};

// The target: flag bits at +3, the part at +0x10, its position at +0x70.
struct QueryTarget70
{
	unsigned char m_unk00;   // 00
	unsigned char m_unk01;   // 01
	unsigned char m_unk02;   // 02
	char m_bits;             // 03
	int m_unk04;             // 04
	int m_unk08;             // 08
	int m_unk0C;             // 0C
	QueryTarget70Part m_part;  // 10
	NiPoint3 m_position;     // 70

	bool IsActive() const { return (((unsigned int)m_bits >> 1) & 1) != 0; }
};

// A bounding sphere: centre and radius.
struct NiBound
{
	NiPoint3 m_center;
	float m_radius;

	NiBound(const NiBound& a_other) : m_center(a_other.m_center), m_radius(a_other.m_radius) {}
};

// A capsule query shape: flag bits at +3 (bit 1: active), start at +8, radius at +0x14, end at +0x18.
struct CapsuleQuery
{
	unsigned char m_unk00;   // 00
	unsigned char m_unk01;   // 01
	unsigned char m_unk02;   // 02
	char m_bits;             // 03
	int m_unk04;             // 04
	NiBound m_bound;         // 08
	NiPoint3 m_end;          // 18

	bool IsActive() const { return (((unsigned int)m_bits >> 1) & 1) != 0; }
};

void FUN_140910670(CapsuleShape* a_capsule, QueryTarget70Part* a_target);
void FUN_14098f290(CapsuleQuery* a_shape, QueryTarget70* a_target);

// When both are active, queries a capsule from the shape's start to its end placed relative to the target (header
// kind 0, flag from the global setting); otherwise falls back to FUN_14098f290.
void FUN_14099c920(CapsuleQuery* a_shape, QueryTarget70* a_target)
{
	if (a_shape->IsActive() && a_target->IsActive())
	{
		NiBound bound = a_shape->m_bound;
		CapsuleShape capsule(bound.m_center, bound.m_center + (a_shape->m_end - a_target->m_position), bound.m_radius);
		FUN_140910670(&capsule, &a_target->m_part);
	}
	else
	{
		FUN_14098f290(a_shape, a_target);
	}
}
}   // namespace f4m_14099c920

// @f4 0x14099ca40
namespace f4m_14099ca40 {
extern "C" uint8_t FUN_145a5cfbc;

struct _14099ca40_Vec3 {
    float x;
    float y;
    float z;
};

struct _14099ca40_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    _14099ca40_Vec3 pos;
};

struct _14099ca40_InnerB {
    uint32_t u00;
    uint8_t pad04[32];
    _14099ca40_Vec3 pos;
};

struct _14099ca40_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _14099ca40_InnerA inner;
};

struct _14099ca40_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _14099ca40_InnerB inner;
};

struct _14099ca40_Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    _14099ca40_Vec3 pos;
};

extern "C" uint64_t FUN_14098f760(_14099ca40_Query* q, const _14099ca40_InnerB* bInner);
extern "C" uint64_t FUN_14098f340(const _14099ca40_ShapeA* a, const _14099ca40_ShapeB* b);

inline bool IsPairFlagSet_14099ca40(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_14099ca40(const _14099ca40_ShapeA* a, const _14099ca40_ShapeB* b) {
    if (IsPairFlagSet_14099ca40(a->flags) && IsPairFlagSet_14099ca40(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _14099ca40_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _14099ca40_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = FUN_145a5cfbc;
        q.u04 = a->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = a->inner.f10;
        q.f14 = a->inner.f14;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return FUN_14098f760(&q, &b->inner);
    }
    return FUN_14098f340(a, b);
}
}   // namespace f4m_14099ca40

// @f4 0x14099cb00
namespace f4m_14099cb00 {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  NiPoint3() {}
  NiPoint3(const NiPoint3& p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
  NiPoint3 operator+(const NiPoint3 &v) const {
    return NiPoint3(x + v.x, y + v.y, z + v.z);
  }
  NiPoint3 operator-(const NiPoint3 &v) const {
    return NiPoint3(x - v.x, y - v.y, z - v.z);
  }
  float LengthSquared() const { return x * x + y * y + z * z; }
};
extern unsigned char DAT_145a5cfb8;
namespace CombatMathUtilities {

class Shape {
public:
    unsigned short type;
    unsigned char category;
    signed char flags;
    Shape() : type(0), category(DAT_145a5cfb8), flags(0) {}
    bool HasFlag(unsigned index) const { return ((unsigned(flags) >> index) & 1) != 0; }
};
struct Segment {
  NiPoint3 start, direction;
  float lengthSquared;
  Segment(const NiPoint3 &from, const NiPoint3 &to)
      : start(from), direction(to - from), lengthSquared(direction.LengthSquared()) {}
};
class Sphere : public Shape {
public:
  NiPoint3 center;
  float radius;
};
class Capsule : public Shape {
public:
  Segment axis;
  float radius;
  Capsule(const Sphere& sphere, const NiPoint3& displacement)
      : axis(sphere.center, sphere.center + displacement), radius(sphere.radius) {}

};
template<class T> class SweptShape : public Shape {
public:
  T baseShape;
  NiPoint3 sweep;
  SweptShape(const SweptShape& original, const NiPoint3& displacement)
      : Shape(original), baseShape(original.baseShape), sweep(displacement) {}
};
class Cone : public Shape {
    NiPoint3 origin, axis;
    float axisLength, baseRadius, topRadius;
};
template<class A, class B> class CalculateDistanceDispatcher {
public:
    static float CalculateDistance(const Shape&, const Shape&);
};
typedef SweptShape<Sphere> SweptSphere;
typedef SweptShape<Cone> SweptCone;
extern float FUN_14098f3f0(const SweptSphere&, const SweptCone&);
extern float FUN_140910b70(const Capsule&, const Cone&);

template<>
// src: PC_PDB_2019 0x14099cb00
float CalculateDistanceDispatcher<SweptSphere, SweptCone>::CalculateDistance(
    const Shape& arShape1, const Shape& arShape2)
{
    const SweptSphere& first = static_cast<const SweptSphere&>(arShape1);
    const SweptCone& second = static_cast<const SweptCone&>(arShape2);
    if (first.HasFlag(1) && second.HasFlag(1)) {
        SweptSphere relative(first, first.sweep - second.sweep);
        Capsule capsule(relative.baseShape, relative.sweep);
        return FUN_140910b70(capsule, second.baseShape);
    }
    return FUN_14098f3f0(first, second);
}
}
}   // namespace f4m_14099cb00

// @f4 0x14099cc20
namespace f4m_14099cc20 {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  NiPoint3() {}
  NiPoint3(const NiPoint3& p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
  NiPoint3 operator+(const NiPoint3 &v) const {
    return NiPoint3(x + v.x, y + v.y, z + v.z);
  }
  NiPoint3 operator-(const NiPoint3 &v) const {
    return NiPoint3(x - v.x, y - v.y, z - v.z);
  }
  float LengthSquared() const { return x * x + y * y + z * z; }
};
extern unsigned char DAT_145a5cfb8;
namespace CombatMathUtilities {

class Shape {
public:
    unsigned short type;
    unsigned char category;
    signed char flags;
    Shape() : type(0), category(DAT_145a5cfb8), flags(0) {}
    bool HasFlag(unsigned index) const { return ((unsigned(flags) >> index) & 1) != 0; }
};
struct Segment {
  NiPoint3 start, direction;
  float lengthSquared;
  Segment(const NiPoint3 &from, const NiPoint3 &to)
      : start(from), direction(to - from), lengthSquared(direction.LengthSquared()) {}
};
class Sphere : public Shape {
public:
  NiPoint3 center;
  float radius;
};
class Capsule : public Shape {
public:
  Segment axis;
  float radius;
  Capsule(const Sphere& sphere, const NiPoint3& displacement)
      : axis(sphere.center, sphere.center + displacement), radius(sphere.radius) {}

};
template<class T> class SweptShape : public Shape {
public:
  T baseShape;
  NiPoint3 sweep;
  SweptShape(const SweptShape& original, const NiPoint3& displacement)
      : Shape(original), baseShape(original.baseShape), sweep(displacement) {}
};
struct Plane { NiPoint3 normal; float constant; };
class HalfSpace : public Shape {
    Plane m_Plane;
    NiPoint3 Point;
};
template<class A, class B> class CalculateDistanceDispatcher {
public:
    static float CalculateDistance(const Shape&, const Shape&);
};
typedef SweptShape<Sphere> SweptSphere;
typedef SweptShape<HalfSpace> SweptHalfSpace;
extern float FUN_14098f4a0(const SweptSphere&, const SweptHalfSpace&);
extern float FUN_140911070(const Capsule&, const HalfSpace&);

template<>
// src: PC_PDB_2019 0x14099cc20
float CalculateDistanceDispatcher<SweptSphere, SweptHalfSpace>::CalculateDistance(
    const Shape& arShape1, const Shape& arShape2)
{
    const SweptSphere& first = static_cast<const SweptSphere&>(arShape1);
    const SweptHalfSpace& second = static_cast<const SweptHalfSpace&>(arShape2);
    if (first.HasFlag(1) && second.HasFlag(1)) {
        SweptSphere relative(first, first.sweep - second.sweep);
        Capsule capsule(relative.baseShape, relative.sweep);
        return FUN_140911070(capsule, second.baseShape);
    }
    return FUN_14098f4a0(first, second);
}
}
}   // namespace f4m_14099cc20

// @f4 0x14099cd40
namespace f4m_14099cd40 {
extern "C" uint8_t DAT_145a5cfbc;

struct _14099cd40_Vec3 {
    float x;
    float y;
    float z;
};

struct _14099cd40_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    _14099cd40_Vec3 pos;
};

struct _14099cd40_InnerB {
    uint32_t u00;
    uint8_t pad04[12];
    _14099cd40_Vec3 pos;
};

struct _14099cd40_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _14099cd40_InnerA inner;
};

struct _14099cd40_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _14099cd40_InnerB inner;
};

struct _14099cd40_Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    _14099cd40_Vec3 pos;
};

extern "C" uint64_t FUN_14098f9b0(_14099cd40_Query* q, const _14099cd40_InnerB* bInner);
extern "C" uint64_t FUN_14098f550(const _14099cd40_ShapeA* a, const _14099cd40_ShapeB* b);

inline bool IsPairFlagSet_14099cd40(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_14099cd40(const _14099cd40_ShapeA* a, const _14099cd40_ShapeB* b) {
    if (IsPairFlagSet_14099cd40(a->flags) && IsPairFlagSet_14099cd40(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _14099cd40_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _14099cd40_Query q;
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
        return FUN_14098f9b0(&q, &b->inner);
    }
    return FUN_14098f550(a, b);
}
}   // namespace f4m_14099cd40

// @f4 0x14099ce00
namespace f4m_14099ce00 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_14098f600();

void FUN_14099ce00(void)
{
    FUN_14098f600();
    return;
}
}   // namespace f4m_14099ce00

// @f4 0x14099ce10
namespace f4m_14099ce10 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_14098f6b0();

void FUN_14099ce10(void)
{
    FUN_14098f6b0();
    return;
}
}   // namespace f4m_14099ce10

// @f4 0x14099ce20
namespace f4m_14099ce20 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_14098f760();

void FUN_14099ce20(void)
{
    FUN_14098f760();
    return;
}
}   // namespace f4m_14099ce20

// @f4 0x14099ce30
namespace f4m_14099ce30 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_14098f850();

void FUN_14099ce30(void)
{
    FUN_14098f850();
    return;
}
}   // namespace f4m_14099ce30

// @f4 0x14099ce40
namespace f4m_14099ce40 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_14098f900();

void FUN_14099ce40(void)
{
    FUN_14098f900();
    return;
}
}   // namespace f4m_14099ce40

// @f4 0x14099ce50
namespace f4m_14099ce50 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_14098f9b0();

void FUN_14099ce50(void)
{
    FUN_14098f9b0();
    return;
}
}   // namespace f4m_14099ce50

// @f4 0x14099ce60
namespace f4m_14099ce60 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_14098b850();

void FUN_14099ce60(void)
{
    FUN_14098b850();
    return;
}
}   // namespace f4m_14099ce60

// @f4 0x14099cea0
namespace f4m_14099cea0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_140905300();

void FUN_14099cea0(void)
{
    FUN_140905300();
    return;
}
}   // namespace f4m_14099cea0

// @f4 0x14099ceb0
namespace f4m_14099ceb0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_140905670();

void FUN_14099ceb0(void)
{
    FUN_140905670();
    return;
}
}   // namespace f4m_14099ceb0

// @f4 0x14099cec0
namespace f4m_14099cec0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_1409059e0();

void FUN_14099cec0(void)
{
    FUN_1409059e0();
    return;
}
}   // namespace f4m_14099cec0

// @f4 0x14099ced0
namespace f4m_14099ced0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_140905d50();

void FUN_14099ced0(void)
{
    FUN_140905d50();
    return;
}
}   // namespace f4m_14099ced0

// @f4 0x14099cee0
namespace f4m_14099cee0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_1409060c0();

void FUN_14099cee0(void)
{
    FUN_1409060c0();
    return;
}
}   // namespace f4m_14099cee0

// @f4 0x14099cef0
namespace f4m_14099cef0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_140906430();

void FUN_14099cef0(void)
{
    FUN_140906430();
    return;
}
}   // namespace f4m_14099cef0

// @f4 0x14099cf00
namespace f4m_14099cf00 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_1409067a0();

void FUN_14099cf00(void)
{
    FUN_1409067a0();
    return;
}
}   // namespace f4m_14099cf00

// @f4 0x14099cf10
namespace f4m_14099cf10 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_140906b10();

void FUN_14099cf10(void)
{
    FUN_140906b10();
    return;
}
}   // namespace f4m_14099cf10

// @f4 0x14099cf20
namespace f4m_14099cf20 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_140906e80();

void FUN_14099cf20(void)
{
    FUN_140906e80();
    return;
}
}   // namespace f4m_14099cf20

// @f4 0x14099cf30
namespace f4m_14099cf30 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_1409071f0();

void FUN_14099cf30(void)
{
    FUN_1409071f0();
    return;
}
}   // namespace f4m_14099cf30

// @f4 0x14099cf40
namespace f4m_14099cf40 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_140907560();

void FUN_14099cf40(void)
{
    FUN_140907560();
    return;
}
}   // namespace f4m_14099cf40

// @f4 0x14099cf50
namespace f4m_14099cf50 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_1409078d0();

void FUN_14099cf50(void)
{
    FUN_1409078d0();
    return;
}
}   // namespace f4m_14099cf50

// @f4 0x14099cf60
namespace f4m_14099cf60 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_140907c40();

void FUN_14099cf60(void)
{
    FUN_140907c40();
    return;
}
}   // namespace f4m_14099cf60

// @f4 0x14099cf70
namespace f4m_14099cf70 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_14098fb90();

void FUN_14099cf70(void)
{
    FUN_14098fb90();
    return;
}
}   // namespace f4m_14099cf70

// @f4 0x14099cf80
namespace f4m_14099cf80 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_1409080c0();

void FUN_14099cf80(void)
{
    FUN_1409080c0();
    return;
}
}   // namespace f4m_14099cf80

// @f4 0x14099cf90
namespace f4m_14099cf90 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_1409084f0();

void FUN_14099cf90(void)
{
    FUN_1409084f0();
    return;
}
}   // namespace f4m_14099cf90

// @f4 0x14099cfa0
namespace f4m_14099cfa0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_1409089e0();

void FUN_14099cfa0(void)
{
    FUN_1409089e0();
    return;
}
}   // namespace f4m_14099cfa0

// @f4 0x14099cfb0
namespace f4m_14099cfb0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_140908e10();

void FUN_14099cfb0(void)
{
    FUN_140908e10();
    return;
}
}   // namespace f4m_14099cfb0
