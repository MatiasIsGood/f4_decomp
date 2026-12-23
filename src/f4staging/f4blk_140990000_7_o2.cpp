// src/f4staging/f4blk_140990000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140997000
namespace f4m_140997000 {
extern "C" uint8_t DAT_145a5cff0;

struct _140997000_Vec3 {
    float x;
    float y;
    float z;
};

struct _140997000_InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    _140997000_Vec3 pos;
};

struct _140997000_InnerB {
    uint32_t u00;
    uint8_t pad04[32];
    _140997000_Vec3 pos;
};

struct _140997000_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _140997000_InnerA inner;
};

struct _140997000_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _140997000_InnerB inner;
};

struct _140997000_Query {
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
    _140997000_Vec3 pos;
};

extern "C" uint64_t FUN_1408eaae0(_140997000_Query* q, const _140997000_InnerB* bInner);
extern "C" uint64_t FUN_1408e9640(const _140997000_ShapeA* a, const _140997000_ShapeB* b);

inline bool IsPairFlagSet_140997000(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_140997000(const _140997000_ShapeA* a, const _140997000_ShapeB* b) {
    if (IsPairFlagSet_140997000(a->flags) && IsPairFlagSet_140997000(b->flags)) {
        float f0c = a->inner.f0c;
        float f10 = a->inner.f10;
        _140997000_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _140997000_Query q;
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
        return FUN_1408eaae0(&q, &b->inner);
    }
    return FUN_1408e9640(a, b);
}
}   // namespace f4m_140997000

// @f4 0x1409970e0
namespace f4m_1409970e0 {
extern "C" uint8_t DAT_145a5cff0;

struct _1409970e0_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409970e0_InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    _1409970e0_Vec3 pos;
};

struct _1409970e0_InnerB {
    uint32_t u00;
    uint8_t pad04[36];
    _1409970e0_Vec3 pos;
};

struct _1409970e0_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409970e0_InnerA inner;
};

struct _1409970e0_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409970e0_InnerB inner;
};

struct _1409970e0_Query {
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
    _1409970e0_Vec3 pos;
};

extern "C" uint64_t FUN_1408eae50(_1409970e0_Query* q, const _1409970e0_InnerB* bInner);
extern "C" uint64_t FUN_1408e99b0(const _1409970e0_ShapeA* a, const _1409970e0_ShapeB* b);

inline bool IsPairFlagSet_1409970e0(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_1409970e0(const _1409970e0_ShapeA* a, const _1409970e0_ShapeB* b) {
    if (IsPairFlagSet_1409970e0(a->flags) && IsPairFlagSet_1409970e0(b->flags)) {
        float f0c = a->inner.f0c;
        float f10 = a->inner.f10;
        _1409970e0_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409970e0_Query q;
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
        return FUN_1408eae50(&q, &b->inner);
    }
    return FUN_1408e99b0(a, b);
}
}   // namespace f4m_1409970e0

// @f4 0x1409971c0
namespace f4m_1409971c0 {
extern "C" uint8_t DAT_145a5cff0;

struct _1409971c0_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409971c0_InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    _1409971c0_Vec3 pos;
};

struct _1409971c0_InnerB {
    uint32_t u00;
    uint8_t pad04[28];
    _1409971c0_Vec3 pos;
};

struct _1409971c0_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409971c0_InnerA inner;
};

struct _1409971c0_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409971c0_InnerB inner;
};

struct _1409971c0_Query {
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
    _1409971c0_Vec3 pos;
};

extern "C" uint64_t FUN_1408eb1c0(_1409971c0_Query* q, const _1409971c0_InnerB* bInner);
extern "C" uint64_t FUN_1408e9d20(const _1409971c0_ShapeA* a, const _1409971c0_ShapeB* b);

inline bool IsPairFlagSet_1409971c0(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_1409971c0(const _1409971c0_ShapeA* a, const _1409971c0_ShapeB* b) {
    if (IsPairFlagSet_1409971c0(a->flags) && IsPairFlagSet_1409971c0(b->flags)) {
        float f0c = a->inner.f0c;
        float f10 = a->inner.f10;
        _1409971c0_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409971c0_Query q;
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
        return FUN_1408eb1c0(&q, &b->inner);
    }
    return FUN_1408e9d20(a, b);
}
}   // namespace f4m_1409971c0

// @f4 0x1409972a0
namespace f4m_1409972a0 {
extern "C" uint8_t DAT_145a5cff0;

struct _1409972a0_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409972a0_InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    _1409972a0_Vec3 pos;
};

struct _1409972a0_InnerB {
    uint32_t u00;
    uint8_t pad04[12];
    _1409972a0_Vec3 pos;
};

struct _1409972a0_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409972a0_InnerA inner;
};

struct _1409972a0_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409972a0_InnerB inner;
};

struct _1409972a0_Query {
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
    _1409972a0_Vec3 pos;
};

extern "C" uint64_t FUN_1408eb530(_1409972a0_Query* q, const _1409972a0_InnerB* bInner);
extern "C" uint64_t FUN_1408ea090(const _1409972a0_ShapeA* a, const _1409972a0_ShapeB* b);

inline bool IsPairFlagSet_1409972a0(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_1409972a0(const _1409972a0_ShapeA* a, const _1409972a0_ShapeB* b) {
    if (IsPairFlagSet_1409972a0(a->flags) && IsPairFlagSet_1409972a0(b->flags)) {
        float f0c = a->inner.f0c;
        float f10 = a->inner.f10;
        _1409972a0_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409972a0_Query q;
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
        return FUN_1408eb530(&q, &b->inner);
    }
    return FUN_1408ea090(a, b);
}
}   // namespace f4m_1409972a0

// @f4 0x140997380
namespace f4m_140997380 {
extern "C" uint8_t DAT_145a5cff0;

struct _140997380_Vec3 {
    float x;
    float y;
    float z;
};

struct _140997380_InnerA {
    uint32_t u04;
    uint32_t u08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    _140997380_Vec3 pos;
};

struct _140997380_InnerB {
    uint32_t u00;
    uint8_t pad04[16];
    _140997380_Vec3 pos;
};

struct _140997380_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _140997380_InnerA inner;
};

struct _140997380_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _140997380_InnerB inner;
};

struct _140997380_Query {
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
    _140997380_Vec3 pos;
};

extern "C" uint64_t FUN_14098a930(_140997380_Query* q, const _140997380_InnerB* bInner);
extern "C" uint64_t FUN_14098df50(const _140997380_ShapeA* a, const _140997380_ShapeB* b);

inline bool IsPairFlagSet_140997380(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_140997380(const _140997380_ShapeA* a, const _140997380_ShapeB* b) {
    if (IsPairFlagSet_140997380(a->flags) && IsPairFlagSet_140997380(b->flags)) {
        float f0c = a->inner.f0c;
        float f10 = a->inner.f10;
        _140997380_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _140997380_Query q;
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
        return FUN_14098a930(&q, &b->inner);
    }
    return FUN_14098df50(a, b);
}
}   // namespace f4m_140997380

// @f4 0x140997460
namespace f4m_140997460 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_1408ea400();

void FUN_140997460(void)
{
    FUN_1408ea400();
    return;
}
}   // namespace f4m_140997460

// @f4 0x140997470
namespace f4m_140997470 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_1408ea770();

void FUN_140997470(void)
{
    FUN_1408ea770();
    return;
}
}   // namespace f4m_140997470

// @f4 0x140997480
namespace f4m_140997480 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_1408eaae0();

void FUN_140997480(void)
{
    FUN_1408eaae0();
    return;
}
}   // namespace f4m_140997480

// @f4 0x140997490
namespace f4m_140997490 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_1408eae50();

void FUN_140997490(void)
{
    FUN_1408eae50();
    return;
}
}   // namespace f4m_140997490

// @f4 0x1409974a0
namespace f4m_1409974a0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_1408eb1c0();

void FUN_1409974a0(void)
{
    FUN_1408eb1c0();
    return;
}
}   // namespace f4m_1409974a0

// @f4 0x1409974b0
namespace f4m_1409974b0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_1408eb530();

void FUN_1409974b0(void)
{
    FUN_1408eb530();
    return;
}
}   // namespace f4m_1409974b0

// @f4 0x1409974c0
namespace f4m_1409974c0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_14098a930();

void FUN_1409974c0(void)
{
    FUN_14098a930();
    return;
}
}   // namespace f4m_1409974c0

// @f4 0x1409974d0
namespace f4m_1409974d0 {
extern "C" uint8_t DAT_145a5cfe4;

struct _1409974d0_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409974d0_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    _1409974d0_Vec3 pos;
};

struct _1409974d0_InnerB {
    uint32_t u00;
    uint8_t pad04[24];
    _1409974d0_Vec3 pos;
};

struct _1409974d0_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409974d0_InnerA inner;
};

struct _1409974d0_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409974d0_InnerB inner;
};

struct _1409974d0_Query {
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
    _1409974d0_Vec3 pos;
};

extern "C" uint64_t FUN_1408ee6b0(_1409974d0_Query* q, const _1409974d0_InnerB* bInner);
extern "C" uint64_t FUN_1408eb8a0(const _1409974d0_ShapeA* a, const _1409974d0_ShapeB* b);

inline bool IsPairFlagSet_1409974d0(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_1409974d0(const _1409974d0_ShapeA* a, const _1409974d0_ShapeB* b) {
    if (IsPairFlagSet_1409974d0(a->flags) && IsPairFlagSet_1409974d0(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _1409974d0_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409974d0_Query q;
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
        return FUN_1408ee6b0(&q, &b->inner);
    }
    return FUN_1408eb8a0(a, b);
}
}   // namespace f4m_1409974d0

// @f4 0x1409975a0
namespace f4m_1409975a0 {
extern "C" uint8_t DAT_145a5cfe4;

struct _1409975a0_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409975a0_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    _1409975a0_Vec3 pos;
};

struct _1409975a0_InnerB {
    uint32_t u00;
    uint8_t pad04[40];
    _1409975a0_Vec3 pos;
};

struct _1409975a0_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409975a0_InnerA inner;
};

struct _1409975a0_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409975a0_InnerB inner;
};

struct _1409975a0_Query {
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
    _1409975a0_Vec3 pos;
};

extern "C" uint64_t FUN_1409974d0(_1409975a0_Query* q, const _1409975a0_InnerB* bInner);
extern "C" uint64_t FUN_1408ebc10(const _1409975a0_ShapeA* a, const _1409975a0_ShapeB* b);

inline bool IsPairFlagSet_1409975a0(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_1409975a0(const _1409975a0_ShapeA* a, const _1409975a0_ShapeB* b) {
    if (IsPairFlagSet_1409975a0(a->flags) && IsPairFlagSet_1409975a0(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _1409975a0_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409975a0_Query q;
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
        return FUN_1409974d0(&q, &b->inner);
    }
    return FUN_1408ebc10(a, b);
}
}   // namespace f4m_1409975a0

// @f4 0x140997670
namespace f4m_140997670 {
extern "C" uint8_t DAT_145a5cfe4;

struct _140997670_Vec3 {
    float x;
    float y;
    float z;
};

struct _140997670_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    _140997670_Vec3 pos;
};

struct _140997670_InnerB {
    uint32_t u00;
    uint8_t pad04[124];
    _140997670_Vec3 pos;
};

struct _140997670_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _140997670_InnerA inner;
};

struct _140997670_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    uint8_t pad04[12];
    _140997670_InnerB inner;
};

struct _140997670_Query {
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
    _140997670_Vec3 pos;
};

extern "C" uint64_t FUN_140997b60(_140997670_Query* q, const _140997670_InnerB* bInner);
extern "C" uint64_t FUN_1408ebf80(const _140997670_ShapeA* a, const _140997670_ShapeB* b);

inline bool IsPairFlagSet_140997670(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_140997670(const _140997670_ShapeA* a, const _140997670_ShapeB* b) {
    if (IsPairFlagSet_140997670(a->flags) && IsPairFlagSet_140997670(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _140997670_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _140997670_Query q;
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
        return FUN_140997b60(&q, &b->inner);
    }
    return FUN_1408ebf80(a, b);
}
}   // namespace f4m_140997670

// @f4 0x140997750
namespace f4m_140997750 {
extern "C" uint8_t DAT_145a5cfe4;

struct _140997750_Vec3 {
    float x;
    float y;
    float z;
};

struct _140997750_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    _140997750_Vec3 pos;
};

struct _140997750_InnerB {
    uint32_t u00;
    uint8_t pad04[48];
    _140997750_Vec3 pos;
};

struct _140997750_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _140997750_InnerA inner;
};

struct _140997750_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _140997750_InnerB inner;
};

struct _140997750_Query {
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
    _140997750_Vec3 pos;
};

extern "C" uint64_t FUN_140997c30(_140997750_Query* q, const _140997750_InnerB* bInner);
extern "C" uint64_t FUN_1408ec2f0(const _140997750_ShapeA* a, const _140997750_ShapeB* b);

inline bool IsPairFlagSet_140997750(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_140997750(const _140997750_ShapeA* a, const _140997750_ShapeB* b) {
    if (IsPairFlagSet_140997750(a->flags) && IsPairFlagSet_140997750(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _140997750_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _140997750_Query q;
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
        return FUN_140997c30(&q, &b->inner);
    }
    return FUN_1408ec2f0(a, b);
}
}   // namespace f4m_140997750

// @f4 0x140997820
namespace f4m_140997820 {
extern "C" uint8_t DAT_145a5cfe4;

struct _140997820_Vec3 {
    float x;
    float y;
    float z;
};

struct _140997820_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    _140997820_Vec3 pos;
};

struct _140997820_InnerB {
    uint32_t u00;
    uint8_t pad04[52];
    _140997820_Vec3 pos;
};

struct _140997820_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _140997820_InnerA inner;
};

struct _140997820_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _140997820_InnerB inner;
};

struct _140997820_Query {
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
    _140997820_Vec3 pos;
};

extern "C" uint64_t FUN_140997d00(_140997820_Query* q, const _140997820_InnerB* bInner);
extern "C" uint64_t FUN_1408ec660(const _140997820_ShapeA* a, const _140997820_ShapeB* b);

inline bool IsPairFlagSet_140997820(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_140997820(const _140997820_ShapeA* a, const _140997820_ShapeB* b) {
    if (IsPairFlagSet_140997820(a->flags) && IsPairFlagSet_140997820(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _140997820_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _140997820_Query q;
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
        return FUN_140997d00(&q, &b->inner);
    }
    return FUN_1408ec660(a, b);
}
}   // namespace f4m_140997820

// @f4 0x1409978f0
namespace f4m_1409978f0 {
extern uint8_t DAT_145a5cfe4;

struct NiPoint3
{
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    NiPoint3 operator-(const NiPoint3& other) const { return NiPoint3(x - other.x, y - other.y, z - other.z); }
};

struct SweptAabbShape
{
    uint16_t unk00;    // 00
    uint8_t shapeType; // 02
    int8_t flags;      // 03
    uint32_t unk04;    // 04
    float unk08;       // 08
    float unk0C;       // 0C
    float unk10;       // 10
    float unk14;       // 14
    float unk18;       // 18
    float unk1C;       // 1C
    NiPoint3 center;   // 20

    // Copies the box of another shape with a new center; the copy gets a fresh header.
    SweptAabbShape(const SweptAabbShape& source, const NiPoint3& newCenter)
        : unk00(0), shapeType(DAT_145a5cfe4), flags(0), unk04(source.unk04), unk08(source.unk08), unk0C(source.unk0C),
          unk10(source.unk10), unk14(source.unk14), unk18(source.unk18), unk1C(source.unk1C), center(newCenter)
    {
    }

    bool IsSwept() const { return (static_cast<uint32_t>(flags) >> 1) & 1; }
};

struct SweptShape
{
    uint16_t unk00;        // 00
    uint8_t shapeType;     // 02
    int8_t flags;          // 03
    SweptAabbShape inner;  // 04
    NiPoint3 offset;       // 30
};

struct DualSweptShape
{
    uint16_t unk00;     // 00
    uint8_t shapeType;  // 02
    int8_t flags;       // 03
    SweptShape inner;   // 04

    bool IsSwept() const { return (static_cast<uint32_t>(flags) >> 1) & 1; }
};

float FUN_140997dd0(const SweptAabbShape* shape, const SweptShape* swept);
float FUN_1408ec9d0(const SweptAabbShape* shape, const DualSweptShape* swept);

// When both shapes are swept, moves the box by the inner sweep offset and tests it against the inner swept shape;
// otherwise runs the general solver.
float FUN_1409978f0(const SweptAabbShape* shape, const DualSweptShape* swept)
{
    if (shape->IsSwept() && swept->IsSwept())
    {
        SweptAabbShape moved(*shape, shape->center - swept->inner.offset);
        return FUN_140997dd0(&moved, &swept->inner);
    }
    return FUN_1408ec9d0(shape, swept);
}
}   // namespace f4m_1409978f0

// @f4 0x1409979c0
namespace f4m_1409979c0 {
struct NiPoint3 {
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    NiPoint3 operator-(const NiPoint3& other) const { return NiPoint3(x - other.x, y - other.y, z - other.z); }
};

// Default option byte for newly built query shapes.
extern uint8_t DAT_145a5cfe4;

// Common header of every query shape.
struct ShapeHeader {
    uint16_t kind;    // 00
    uint8_t options;  // 02
    int8_t flags;     // 03

    bool HasLocalTransform() const { return (static_cast<uint32_t>(flags) >> 1) & 1; }
};

// Box-like query shape: id, axis, extents and centre.
struct ShapeQuery {
    ShapeHeader header;  // 00
    uint32_t id;         // 04
    float axisX;         // 08
    float axisY;         // 0C
    float axisZ;         // 10
    float extentX;       // 14
    float extentY;       // 18
    float extentZ;       // 1C
    NiPoint3 position;   // 20

    ShapeQuery() {}

    // Copies the shape's id, axis and extents with a new centre and a fresh header.
    ShapeQuery(const ShapeQuery& source, const NiPoint3& centre)
    {
        header.flags = 0;
        header.kind = 0;
        header.options = DAT_145a5cfe4;
        id = source.id;
        axisX = source.axisX;
        axisY = source.axisY;
        axisZ = source.axisZ;
        extentX = source.extentX;
        extentY = source.extentY;
        extentZ = source.extentZ;
        position = centre;
    }
};

// Shape that carries its own local query shape.
struct TransformedShape {
    ShapeHeader header;     // 00
    ShapeQuery localShape;  // 04
};

bool FUN_140997ea0(const ShapeQuery* shape, const ShapeQuery* other);
bool FUN_1408ecd40(const ShapeQuery* shape, const TransformedShape* other);

// Moves the shape into the other shape's local frame before testing them.
bool FUN_1409979c0(const ShapeQuery* shape, const TransformedShape* other)
{
    if (shape->header.HasLocalTransform() && other->header.HasLocalTransform()) {
        const ShapeQuery& local = other->localShape;
        ShapeQuery relative(*shape, shape->position - local.position);
        return FUN_140997ea0(&relative, &local);
    }
    return FUN_1408ecd40(shape, other);
}
}   // namespace f4m_1409979c0

// @f4 0x140997a90
namespace f4m_140997a90 {
extern "C" uint8_t DAT_145a5cfe4;

struct _140997a90_Vec3 {
    float x;
    float y;
    float z;
};

struct _140997a90_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    _140997a90_Vec3 pos;
};

struct _140997a90_InnerB {
    uint32_t u00;
    uint8_t pad04[32];
    _140997a90_Vec3 pos;
};

struct _140997a90_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _140997a90_InnerA inner;
};

struct _140997a90_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _140997a90_InnerB inner;
};

struct _140997a90_Query {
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
    _140997a90_Vec3 pos;
};

extern "C" uint64_t FUN_140997f70(_140997a90_Query* q, const _140997a90_InnerB* bInner);
extern "C" uint64_t FUN_1408ed0b0(const _140997a90_ShapeA* a, const _140997a90_ShapeB* b);

inline bool IsPairFlagSet_140997a90(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_140997a90(const _140997a90_ShapeA* a, const _140997a90_ShapeB* b) {
    if (IsPairFlagSet_140997a90(a->flags) && IsPairFlagSet_140997a90(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _140997a90_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _140997a90_Query q;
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
        return FUN_140997f70(&q, &b->inner);
    }
    return FUN_1408ed0b0(a, b);
}
}   // namespace f4m_140997a90

// @f4 0x140997b60
namespace f4m_140997b60 {
extern "C" uint8_t DAT_145a5cfe4;

struct _140997b60_Vec3 {
    float x;
    float y;
    float z;
};

struct _140997b60_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    _140997b60_Vec3 pos;
};

struct _140997b60_InnerB {
    uint32_t u00;
    uint8_t pad04[92];
    _140997b60_Vec3 pos;
};

struct _140997b60_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _140997b60_InnerA inner;
};

struct _140997b60_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    uint8_t pad04[12];
    _140997b60_InnerB inner;
};

struct _140997b60_Query {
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
    _140997b60_Vec3 pos;
};

extern "C" uint64_t FUN_1408eebc0(_140997b60_Query* q, const _140997b60_InnerB* bInner);
extern "C" uint64_t FUN_1408ed420(const _140997b60_ShapeA* a, const _140997b60_ShapeB* b);

inline bool IsPairFlagSet_140997b60(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_140997b60(const _140997b60_ShapeA* a, const _140997b60_ShapeB* b) {
    if (IsPairFlagSet_140997b60(a->flags) && IsPairFlagSet_140997b60(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _140997b60_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _140997b60_Query q;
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
        return FUN_1408eebc0(&q, &b->inner);
    }
    return FUN_1408ed420(a, b);
}
}   // namespace f4m_140997b60

// @f4 0x140997c30
namespace f4m_140997c30 {
extern "C" uint8_t DAT_145a5cfe4;

struct _140997c30_Vec3 {
    float x;
    float y;
    float z;
};

struct _140997c30_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    _140997c30_Vec3 pos;
};

struct _140997c30_InnerB {
    uint32_t u00;
    uint8_t pad04[32];
    _140997c30_Vec3 pos;
};

struct _140997c30_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _140997c30_InnerA inner;
};

struct _140997c30_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _140997c30_InnerB inner;
};

struct _140997c30_Query {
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
    _140997c30_Vec3 pos;
};

extern "C" uint64_t FUN_1408ef0c0(_140997c30_Query* q, const _140997c30_InnerB* bInner);
extern "C" uint64_t FUN_1408ed790(const _140997c30_ShapeA* a, const _140997c30_ShapeB* b);

inline bool IsPairFlagSet_140997c30(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_140997c30(const _140997c30_ShapeA* a, const _140997c30_ShapeB* b) {
    if (IsPairFlagSet_140997c30(a->flags) && IsPairFlagSet_140997c30(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _140997c30_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _140997c30_Query q;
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
        return FUN_1408ef0c0(&q, &b->inner);
    }
    return FUN_1408ed790(a, b);
}
}   // namespace f4m_140997c30

// @f4 0x140997d00
namespace f4m_140997d00 {
extern "C" uint8_t DAT_145a5cfe4;

struct _140997d00_Vec3 {
    float x;
    float y;
    float z;
};

struct _140997d00_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    _140997d00_Vec3 pos;
};

struct _140997d00_InnerB {
    uint32_t u00;
    uint8_t pad04[36];
    _140997d00_Vec3 pos;
};

struct _140997d00_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _140997d00_InnerA inner;
};

struct _140997d00_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _140997d00_InnerB inner;
};

struct _140997d00_Query {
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
    _140997d00_Vec3 pos;
};

extern "C" uint64_t FUN_1408ef6a0(_140997d00_Query* q, const _140997d00_InnerB* bInner);
extern "C" uint64_t FUN_1408edb00(const _140997d00_ShapeA* a, const _140997d00_ShapeB* b);

inline bool IsPairFlagSet_140997d00(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_140997d00(const _140997d00_ShapeA* a, const _140997d00_ShapeB* b) {
    if (IsPairFlagSet_140997d00(a->flags) && IsPairFlagSet_140997d00(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _140997d00_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _140997d00_Query q;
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
        return FUN_1408ef6a0(&q, &b->inner);
    }
    return FUN_1408edb00(a, b);
}
}   // namespace f4m_140997d00

// @f4 0x140997dd0
namespace f4m_140997dd0 {
extern "C" uint8_t DAT_145a5cfe4;

struct _140997dd0_Vec3 {
    float x;
    float y;
    float z;
};

struct _140997dd0_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    _140997dd0_Vec3 pos;
};

struct _140997dd0_InnerB {
    uint32_t u00;
    uint8_t pad04[28];
    _140997dd0_Vec3 pos;
};

struct _140997dd0_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _140997dd0_InnerA inner;
};

struct _140997dd0_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _140997dd0_InnerB inner;
};

struct _140997dd0_Query {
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
    _140997dd0_Vec3 pos;
};

extern "C" uint64_t FUN_1408efba0(_140997dd0_Query* q, const _140997dd0_InnerB* bInner);
extern "C" uint64_t FUN_1408ede70(const _140997dd0_ShapeA* a, const _140997dd0_ShapeB* b);

inline bool IsPairFlagSet_140997dd0(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_140997dd0(const _140997dd0_ShapeA* a, const _140997dd0_ShapeB* b) {
    if (IsPairFlagSet_140997dd0(a->flags) && IsPairFlagSet_140997dd0(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _140997dd0_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _140997dd0_Query q;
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
        return FUN_1408efba0(&q, &b->inner);
    }
    return FUN_1408ede70(a, b);
}
}   // namespace f4m_140997dd0

// @f4 0x140997ea0
namespace f4m_140997ea0 {
extern "C" uint8_t DAT_145a5cfe4;

struct _140997ea0_Vec3 {
    float x;
    float y;
    float z;
};

struct _140997ea0_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    _140997ea0_Vec3 pos;
};

struct _140997ea0_InnerB {
    uint32_t u00;
    uint8_t pad04[12];
    _140997ea0_Vec3 pos;
};

struct _140997ea0_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _140997ea0_InnerA inner;
};

struct _140997ea0_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _140997ea0_InnerB inner;
};

struct _140997ea0_Query {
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
    _140997ea0_Vec3 pos;
};

extern "C" uint64_t FUN_1408f00a0(_140997ea0_Query* q, const _140997ea0_InnerB* bInner);
extern "C" uint64_t FUN_1408ee1e0(const _140997ea0_ShapeA* a, const _140997ea0_ShapeB* b);

inline bool IsPairFlagSet_140997ea0(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_140997ea0(const _140997ea0_ShapeA* a, const _140997ea0_ShapeB* b) {
    if (IsPairFlagSet_140997ea0(a->flags) && IsPairFlagSet_140997ea0(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _140997ea0_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _140997ea0_Query q;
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
        return FUN_1408f00a0(&q, &b->inner);
    }
    return FUN_1408ee1e0(a, b);
}
}   // namespace f4m_140997ea0

// @f4 0x140997f70
namespace f4m_140997f70 {
extern "C" uint8_t DAT_145a5cfe4;

struct _140997f70_Vec3 {
    float x;
    float y;
    float z;
};

struct _140997f70_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    _140997f70_Vec3 pos;
};

struct _140997f70_InnerB {
    uint32_t u00;
    uint8_t pad04[16];
    _140997f70_Vec3 pos;
};

struct _140997f70_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _140997f70_InnerA inner;
};

struct _140997f70_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _140997f70_InnerB inner;
};

struct _140997f70_Query {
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
    _140997f70_Vec3 pos;
};

extern "C" uint64_t FUN_14098ab50(_140997f70_Query* q, const _140997f70_InnerB* bInner);
extern "C" uint64_t FUN_14098e130(const _140997f70_ShapeA* a, const _140997f70_ShapeB* b);

inline bool IsPairFlagSet_140997f70(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_140997f70(const _140997f70_ShapeA* a, const _140997f70_ShapeB* b) {
    if (IsPairFlagSet_140997f70(a->flags) && IsPairFlagSet_140997f70(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _140997f70_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _140997f70_Query q;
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
        return FUN_14098ab50(&q, &b->inner);
    }
    return FUN_14098e130(a, b);
}
}   // namespace f4m_140997f70
