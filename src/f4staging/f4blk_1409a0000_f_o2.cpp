// src/f4staging/f4blk_1409a0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1409af030
namespace f4m_1409af030 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_140962990();

void FUN_1409af030(void)
{
    FUN_140962990();
    return;
}
}   // namespace f4m_1409af030

// @f4 0x1409af040
namespace f4m_1409af040 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_140962c20();

void FUN_1409af040(void)
{
    FUN_140962c20();
    return;
}
}   // namespace f4m_1409af040

// @f4 0x1409af050
namespace f4m_1409af050 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_140962eb0();

void FUN_1409af050(void)
{
    FUN_140962eb0();
    return;
}
}   // namespace f4m_1409af050

// @f4 0x1409af060
namespace f4m_1409af060 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_140963140();

void FUN_1409af060(void)
{
    FUN_140963140();
    return;
}
}   // namespace f4m_1409af060

// @f4 0x1409af070
namespace f4m_1409af070 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_1409633d0();

void FUN_1409af070(void)
{
    FUN_1409633d0();
    return;
}
}   // namespace f4m_1409af070

// @f4 0x1409af080
namespace f4m_1409af080 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_140963660();

void FUN_1409af080(void)
{
    FUN_140963660();
    return;
}
}   // namespace f4m_1409af080

// @f4 0x1409af090
namespace f4m_1409af090 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_14099f7b0();

void FUN_1409af090(void)
{
    FUN_14099f7b0();
    return;
}
}   // namespace f4m_1409af090

// @f4 0x1409af0a0
namespace f4m_1409af0a0 {
extern "C" uint8_t DAT_145a5cfe8;

struct _1409af0a0_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409af0a0_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    _1409af0a0_Vec3 pos;
};

struct _1409af0a0_InnerB {
    uint32_t u00;
    uint8_t pad04[28];
    _1409af0a0_Vec3 pos;
};

struct _1409af0a0_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409af0a0_InnerA inner;
};

struct _1409af0a0_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409af0a0_InnerB inner;
};

struct _1409af0a0_Query {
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
    float f20;
    _1409af0a0_Vec3 pos;
};

extern "C" uint64_t FUN_140966570(_1409af0a0_Query* q, const _1409af0a0_InnerB* bInner);
extern "C" uint64_t FUN_1409639e0(const _1409af0a0_ShapeA* a, const _1409af0a0_ShapeB* b);

inline bool IsPairFlagSet_1409af0a0(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_1409af0a0(const _1409af0a0_ShapeA* a, const _1409af0a0_ShapeB* b) {
    if (IsPairFlagSet_1409af0a0(a->flags) && IsPairFlagSet_1409af0a0(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _1409af0a0_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409af0a0_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = DAT_145a5cfe8;
        q.u04 = a->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = a->inner.f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return FUN_140966570(&q, &b->inner);
    }
    return FUN_1409639e0(a, b);
}
}   // namespace f4m_1409af0a0

// @f4 0x1409af180
namespace f4m_1409af180 {
extern "C" uint8_t DAT_145a5cfe8;

struct _1409af180_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409af180_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    _1409af180_Vec3 pos;
};

struct _1409af180_InnerB {
    uint32_t u00;
    uint8_t pad04[40];
    _1409af180_Vec3 pos;
};

struct _1409af180_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409af180_InnerA inner;
};

struct _1409af180_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409af180_InnerB inner;
};

struct _1409af180_Query {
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
    float f20;
    _1409af180_Vec3 pos;
};

extern "C" uint64_t FUN_1409af7a0(_1409af180_Query* q, const _1409af180_InnerB* bInner);
extern "C" uint64_t FUN_140963c70(const _1409af180_ShapeA* a, const _1409af180_ShapeB* b);

inline bool IsPairFlagSet_1409af180(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_1409af180(const _1409af180_ShapeA* a, const _1409af180_ShapeB* b) {
    if (IsPairFlagSet_1409af180(a->flags) && IsPairFlagSet_1409af180(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _1409af180_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409af180_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = DAT_145a5cfe8;
        q.u04 = a->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = a->inner.f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return FUN_1409af7a0(&q, &b->inner);
    }
    return FUN_140963c70(a, b);
}
}   // namespace f4m_1409af180

// @f4 0x1409af260
namespace f4m_1409af260 {
extern "C" uint8_t DAT_145a5cfe8;

struct _1409af260_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409af260_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    _1409af260_Vec3 pos;
};

struct _1409af260_InnerB {
    uint32_t u00;
    uint8_t pad04[124];
    _1409af260_Vec3 pos;
};

struct _1409af260_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409af260_InnerA inner;
};

struct _1409af260_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    uint8_t pad04[12];
    _1409af260_InnerB inner;
};

struct _1409af260_Query {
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
    float f20;
    _1409af260_Vec3 pos;
};

extern "C" uint64_t FUN_1409af880(_1409af260_Query* q, const _1409af260_InnerB* bInner);
extern "C" uint64_t FUN_140963f00(const _1409af260_ShapeA* a, const _1409af260_ShapeB* b);

inline bool IsPairFlagSet_1409af260(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_1409af260(const _1409af260_ShapeA* a, const _1409af260_ShapeB* b) {
    if (IsPairFlagSet_1409af260(a->flags) && IsPairFlagSet_1409af260(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _1409af260_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409af260_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = DAT_145a5cfe8;
        q.u04 = a->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = a->inner.f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return FUN_1409af880(&q, &b->inner);
    }
    return FUN_140963f00(a, b);
}
}   // namespace f4m_1409af260

// @f4 0x1409af340
namespace f4m_1409af340 {
extern "C" uint8_t DAT_145a5cfe8;

struct _1409af340_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409af340_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    _1409af340_Vec3 pos;
};

struct _1409af340_InnerB {
    uint32_t u00;
    uint8_t pad04[48];
    _1409af340_Vec3 pos;
};

struct _1409af340_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409af340_InnerA inner;
};

struct _1409af340_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409af340_InnerB inner;
};

struct _1409af340_Query {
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
    float f20;
    _1409af340_Vec3 pos;
};

extern "C" uint64_t FUN_1409af960(_1409af340_Query* q, const _1409af340_InnerB* bInner);
extern "C" uint64_t FUN_140964190(const _1409af340_ShapeA* a, const _1409af340_ShapeB* b);

inline bool IsPairFlagSet_1409af340(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_1409af340(const _1409af340_ShapeA* a, const _1409af340_ShapeB* b) {
    if (IsPairFlagSet_1409af340(a->flags) && IsPairFlagSet_1409af340(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _1409af340_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409af340_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = DAT_145a5cfe8;
        q.u04 = a->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = a->inner.f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return FUN_1409af960(&q, &b->inner);
    }
    return FUN_140964190(a, b);
}
}   // namespace f4m_1409af340

// @f4 0x1409af420
namespace f4m_1409af420 {
extern "C" uint8_t DAT_145a5cfe8;

struct _1409af420_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409af420_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    _1409af420_Vec3 pos;
};

struct _1409af420_InnerB {
    uint32_t u00;
    uint8_t pad04[52];
    _1409af420_Vec3 pos;
};

struct _1409af420_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409af420_InnerA inner;
};

struct _1409af420_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409af420_InnerB inner;
};

struct _1409af420_Query {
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
    float f20;
    _1409af420_Vec3 pos;
};

extern "C" uint64_t FUN_1409afa40(_1409af420_Query* q, const _1409af420_InnerB* bInner);
extern "C" uint64_t FUN_140964420(const _1409af420_ShapeA* a, const _1409af420_ShapeB* b);

inline bool IsPairFlagSet_1409af420(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_1409af420(const _1409af420_ShapeA* a, const _1409af420_ShapeB* b) {
    if (IsPairFlagSet_1409af420(a->flags) && IsPairFlagSet_1409af420(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _1409af420_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409af420_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = DAT_145a5cfe8;
        q.u04 = a->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = a->inner.f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return FUN_1409afa40(&q, &b->inner);
    }
    return FUN_140964420(a, b);
}
}   // namespace f4m_1409af420

// @f4 0x1409af500
namespace f4m_1409af500 {
extern "C" uint8_t DAT_145a5cfe8;

struct _1409af500_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409af500_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    _1409af500_Vec3 pos;
};

struct _1409af500_InnerB {
    uint32_t u00;
    uint8_t pad04[44];
    _1409af500_Vec3 pos;
};

struct _1409af500_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409af500_InnerA inner;
};

struct _1409af500_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409af500_InnerB inner;
};

struct _1409af500_Query {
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
    float f20;
    _1409af500_Vec3 pos;
};

extern "C" uint64_t FUN_1409af0a0(_1409af500_Query* q, const _1409af500_InnerB* bInner);
extern "C" uint64_t FUN_1409646b0(const _1409af500_ShapeA* a, const _1409af500_ShapeB* b);

inline bool IsPairFlagSet_1409af500(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_1409af500(const _1409af500_ShapeA* a, const _1409af500_ShapeB* b) {
    if (IsPairFlagSet_1409af500(a->flags) && IsPairFlagSet_1409af500(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _1409af500_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409af500_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = DAT_145a5cfe8;
        q.u04 = a->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = a->inner.f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return FUN_1409af0a0(&q, &b->inner);
    }
    return FUN_1409646b0(a, b);
}
}   // namespace f4m_1409af500

// @f4 0x1409af5e0
namespace f4m_1409af5e0 {
extern "C" uint8_t DAT_145a5cfe8;

struct _1409af5e0_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409af5e0_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    _1409af5e0_Vec3 pos;
};

struct _1409af5e0_InnerB {
    uint32_t u00;
    uint8_t pad04[28];
    _1409af5e0_Vec3 pos;
};

struct _1409af5e0_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409af5e0_InnerA inner;
};

struct _1409af5e0_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409af5e0_InnerB inner;
};

struct _1409af5e0_Query {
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
    float f20;
    _1409af5e0_Vec3 pos;
};

extern "C" uint64_t FUN_1409afb20(_1409af5e0_Query* q, const _1409af5e0_InnerB* bInner);
extern "C" uint64_t FUN_140964940(const _1409af5e0_ShapeA* a, const _1409af5e0_ShapeB* b);

inline bool IsPairFlagSet_1409af5e0(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_1409af5e0(const _1409af5e0_ShapeA* a, const _1409af5e0_ShapeB* b) {
    if (IsPairFlagSet_1409af5e0(a->flags) && IsPairFlagSet_1409af5e0(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _1409af5e0_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409af5e0_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = DAT_145a5cfe8;
        q.u04 = a->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = a->inner.f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return FUN_1409afb20(&q, &b->inner);
    }
    return FUN_140964940(a, b);
}
}   // namespace f4m_1409af5e0

// @f4 0x1409af6c0
namespace f4m_1409af6c0 {
extern "C" uint8_t DAT_145a5cfe8;

struct _1409af6c0_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409af6c0_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    _1409af6c0_Vec3 pos;
};

struct _1409af6c0_InnerB {
    uint32_t u00;
    uint8_t pad04[32];
    _1409af6c0_Vec3 pos;
};

struct _1409af6c0_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409af6c0_InnerA inner;
};

struct _1409af6c0_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409af6c0_InnerB inner;
};

struct _1409af6c0_Query {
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
    float f20;
    _1409af6c0_Vec3 pos;
};

extern "C" uint64_t FUN_1409afc00(_1409af6c0_Query* q, const _1409af6c0_InnerB* bInner);
extern "C" uint64_t FUN_140964bd0(const _1409af6c0_ShapeA* a, const _1409af6c0_ShapeB* b);

inline bool IsPairFlagSet_1409af6c0(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_1409af6c0(const _1409af6c0_ShapeA* a, const _1409af6c0_ShapeB* b) {
    if (IsPairFlagSet_1409af6c0(a->flags) && IsPairFlagSet_1409af6c0(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _1409af6c0_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409af6c0_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = DAT_145a5cfe8;
        q.u04 = a->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = a->inner.f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return FUN_1409afc00(&q, &b->inner);
    }
    return FUN_140964bd0(a, b);
}
}   // namespace f4m_1409af6c0

// @f4 0x1409af7a0
namespace f4m_1409af7a0 {
extern "C" uint8_t DAT_145a5cfe8;

struct _1409af7a0_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409af7a0_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    _1409af7a0_Vec3 pos;
};

struct _1409af7a0_InnerB {
    uint32_t u00;
    uint8_t pad04[24];
    _1409af7a0_Vec3 pos;
};

struct _1409af7a0_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409af7a0_InnerA inner;
};

struct _1409af7a0_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409af7a0_InnerB inner;
};

struct _1409af7a0_Query {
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
    float f20;
    _1409af7a0_Vec3 pos;
};

extern "C" uint64_t FUN_140965b30(_1409af7a0_Query* q, const _1409af7a0_InnerB* bInner);
extern "C" uint64_t FUN_140964e60(const _1409af7a0_ShapeA* a, const _1409af7a0_ShapeB* b);

inline bool IsPairFlagSet_1409af7a0(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_1409af7a0(const _1409af7a0_ShapeA* a, const _1409af7a0_ShapeB* b) {
    if (IsPairFlagSet_1409af7a0(a->flags) && IsPairFlagSet_1409af7a0(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _1409af7a0_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409af7a0_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = DAT_145a5cfe8;
        q.u04 = a->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = a->inner.f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return FUN_140965b30(&q, &b->inner);
    }
    return FUN_140964e60(a, b);
}
}   // namespace f4m_1409af7a0

// @f4 0x1409af880
namespace f4m_1409af880 {
extern "C" uint8_t DAT_145a5cfe8;

struct _1409af880_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409af880_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    _1409af880_Vec3 pos;
};

struct _1409af880_InnerB {
    uint32_t u00;
    uint8_t pad04[92];
    _1409af880_Vec3 pos;
};

struct _1409af880_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409af880_InnerA inner;
};

struct _1409af880_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    uint8_t pad04[12];
    _1409af880_InnerB inner;
};

struct _1409af880_Query {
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
    float f20;
    _1409af880_Vec3 pos;
};

extern "C" uint64_t FUN_140965dc0(_1409af880_Query* q, const _1409af880_InnerB* bInner);
extern "C" uint64_t FUN_1409650f0(const _1409af880_ShapeA* a, const _1409af880_ShapeB* b);

inline bool IsPairFlagSet_1409af880(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_1409af880(const _1409af880_ShapeA* a, const _1409af880_ShapeB* b) {
    if (IsPairFlagSet_1409af880(a->flags) && IsPairFlagSet_1409af880(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _1409af880_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409af880_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = DAT_145a5cfe8;
        q.u04 = a->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = a->inner.f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return FUN_140965dc0(&q, &b->inner);
    }
    return FUN_1409650f0(a, b);
}
}   // namespace f4m_1409af880

// @f4 0x1409af960
namespace f4m_1409af960 {
extern "C" uint8_t DAT_145a5cfe8;

struct _1409af960_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409af960_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    _1409af960_Vec3 pos;
};

struct _1409af960_InnerB {
    uint32_t u00;
    uint8_t pad04[32];
    _1409af960_Vec3 pos;
};

struct _1409af960_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409af960_InnerA inner;
};

struct _1409af960_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409af960_InnerB inner;
};

struct _1409af960_Query {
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
    float f20;
    _1409af960_Vec3 pos;
};

extern "C" uint64_t FUN_140966050(_1409af960_Query* q, const _1409af960_InnerB* bInner);
extern "C" uint64_t FUN_140965380(const _1409af960_ShapeA* a, const _1409af960_ShapeB* b);

inline bool IsPairFlagSet_1409af960(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_1409af960(const _1409af960_ShapeA* a, const _1409af960_ShapeB* b) {
    if (IsPairFlagSet_1409af960(a->flags) && IsPairFlagSet_1409af960(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _1409af960_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409af960_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = DAT_145a5cfe8;
        q.u04 = a->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = a->inner.f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return FUN_140966050(&q, &b->inner);
    }
    return FUN_140965380(a, b);
}
}   // namespace f4m_1409af960

// @f4 0x1409afa40
namespace f4m_1409afa40 {
extern "C" uint8_t DAT_145a5cfe8;

struct _1409afa40_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409afa40_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    _1409afa40_Vec3 pos;
};

struct _1409afa40_InnerB {
    uint32_t u00;
    uint8_t pad04[36];
    _1409afa40_Vec3 pos;
};

struct _1409afa40_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409afa40_InnerA inner;
};

struct _1409afa40_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409afa40_InnerB inner;
};

struct _1409afa40_Query {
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
    float f20;
    _1409afa40_Vec3 pos;
};

extern "C" uint64_t FUN_1409662e0(_1409afa40_Query* q, const _1409afa40_InnerB* bInner);
extern "C" uint64_t FUN_140965610(const _1409afa40_ShapeA* a, const _1409afa40_ShapeB* b);

inline bool IsPairFlagSet_1409afa40(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_1409afa40(const _1409afa40_ShapeA* a, const _1409afa40_ShapeB* b) {
    if (IsPairFlagSet_1409afa40(a->flags) && IsPairFlagSet_1409afa40(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _1409afa40_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409afa40_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = DAT_145a5cfe8;
        q.u04 = a->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = a->inner.f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return FUN_1409662e0(&q, &b->inner);
    }
    return FUN_140965610(a, b);
}
}   // namespace f4m_1409afa40

// @f4 0x1409afb20
namespace f4m_1409afb20 {
extern "C" uint8_t DAT_145a5cfe8;

struct _1409afb20_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409afb20_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    _1409afb20_Vec3 pos;
};

struct _1409afb20_InnerB {
    uint32_t u00;
    uint8_t pad04[12];
    _1409afb20_Vec3 pos;
};

struct _1409afb20_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409afb20_InnerA inner;
};

struct _1409afb20_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409afb20_InnerB inner;
};

struct _1409afb20_Query {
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
    float f20;
    _1409afb20_Vec3 pos;
};

extern "C" uint64_t FUN_140966800(_1409afb20_Query* q, const _1409afb20_InnerB* bInner);
extern "C" uint64_t FUN_1409658a0(const _1409afb20_ShapeA* a, const _1409afb20_ShapeB* b);

inline bool IsPairFlagSet_1409afb20(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_1409afb20(const _1409afb20_ShapeA* a, const _1409afb20_ShapeB* b) {
    if (IsPairFlagSet_1409afb20(a->flags) && IsPairFlagSet_1409afb20(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _1409afb20_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409afb20_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = DAT_145a5cfe8;
        q.u04 = a->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = a->inner.f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return FUN_140966800(&q, &b->inner);
    }
    return FUN_1409658a0(a, b);
}
}   // namespace f4m_1409afb20

// @f4 0x1409afc00
namespace f4m_1409afc00 {
extern "C" uint8_t DAT_145a5cfe8;

struct _1409afc00_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409afc00_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    _1409afc00_Vec3 pos;
};

struct _1409afc00_InnerB {
    uint32_t u00;
    uint8_t pad04[16];
    _1409afc00_Vec3 pos;
};

struct _1409afc00_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409afc00_InnerA inner;
};

struct _1409afc00_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409afc00_InnerB inner;
};

struct _1409afc00_Query {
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
    float f20;
    _1409afc00_Vec3 pos;
};

extern "C" uint64_t FUN_14099f9d0(_1409afc00_Query* q, const _1409afc00_InnerB* bInner);
extern "C" uint64_t FUN_1409a2e80(const _1409afc00_ShapeA* a, const _1409afc00_ShapeB* b);

inline bool IsPairFlagSet_1409afc00(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_1409afc00(const _1409afc00_ShapeA* a, const _1409afc00_ShapeB* b) {
    if (IsPairFlagSet_1409afc00(a->flags) && IsPairFlagSet_1409afc00(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _1409afc00_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409afc00_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = DAT_145a5cfe8;
        q.u04 = a->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = a->inner.f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return FUN_14099f9d0(&q, &b->inner);
    }
    return FUN_1409a2e80(a, b);
}
}   // namespace f4m_1409afc00

// @f4 0x1409afce0
namespace f4m_1409afce0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_140965b30();

void FUN_1409afce0(void)
{
    FUN_140965b30();
    return;
}
}   // namespace f4m_1409afce0

// @f4 0x1409afcf0
namespace f4m_1409afcf0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_140965dc0();

void FUN_1409afcf0(void)
{
    FUN_140965dc0();
    return;
}
}   // namespace f4m_1409afcf0

// @f4 0x1409afd00
namespace f4m_1409afd00 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_140966050();

void FUN_1409afd00(void)
{
    FUN_140966050();
    return;
}
}   // namespace f4m_1409afd00

// @f4 0x1409afd10
namespace f4m_1409afd10 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_1409662e0();

void FUN_1409afd10(void)
{
    FUN_1409662e0();
    return;
}
}   // namespace f4m_1409afd10

// @f4 0x1409afd20
namespace f4m_1409afd20 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_140966570();

void FUN_1409afd20(void)
{
    FUN_140966570();
    return;
}
}   // namespace f4m_1409afd20

// @f4 0x1409afd30
namespace f4m_1409afd30 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_140966800();

void FUN_1409afd30(void)
{
    FUN_140966800();
    return;
}
}   // namespace f4m_1409afd30

// @f4 0x1409afd40
namespace f4m_1409afd40 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_14099f9d0();

void FUN_1409afd40(void)
{
    FUN_14099f9d0();
    return;
}
}   // namespace f4m_1409afd40

// @f4 0x1409afd50
namespace f4m_1409afd50 {
extern "C" uint8_t DAT_145a5cfe0;

struct _1409afd50_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409afd50_InnerA {
    uint32_t u04;
    _1409afd50_Vec3 v08;
    _1409afd50_Vec3 pos;
};

struct _1409afd50_InnerB;

struct _1409afd50_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409afd50_InnerA inner;
};

struct _1409afd50_InnerB {
    uint32_t u00;
    uint8_t pad04[12];
    _1409afd50_Vec3 pos;
};

struct _1409afd50_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409afd50_InnerB inner;
};

struct _1409afd50_Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    _1409afd50_Vec3 v08;
    _1409afd50_Vec3 pos;
};

extern "C" uint64_t FUN_14096a0b0(_1409afd50_Query* q, const _1409afd50_InnerB* bInner);
extern "C" uint64_t FUN_140966b80(const _1409afd50_ShapeA* a, const _1409afd50_ShapeB* b);

inline bool IsPairFlagSet_1409afd50(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_1409afd50(const _1409afd50_ShapeA* a, const _1409afd50_ShapeB* b) {
    if (IsPairFlagSet_1409afd50(a->flags) && IsPairFlagSet_1409afd50(b->flags)) {
        _1409afd50_Vec3 v08 = a->inner.v08;
        _1409afd50_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409afd50_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = DAT_145a5cfe0;
        q.u04 = a->inner.u04;
        q.v08 = v08;
        q.pos = diff;
        return FUN_14096a0b0(&q, &b->inner);
    }
    return FUN_140966b80(a, b);
}
}   // namespace f4m_1409afd50

// @f4 0x1409afe00
namespace f4m_1409afe00 {
extern "C" uint8_t DAT_145a5cfe0;

struct _1409afe00_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409afe00_InnerA {
    uint32_t u04;
    _1409afe00_Vec3 v08;
    _1409afe00_Vec3 pos;
};

struct _1409afe00_InnerB;

struct _1409afe00_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409afe00_InnerA inner;
};

struct _1409afe00_InnerB {
    uint32_t u00;
    uint8_t pad04[40];
    _1409afe00_Vec3 pos;
};

struct _1409afe00_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409afe00_InnerB inner;
};

struct _1409afe00_Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    _1409afe00_Vec3 v08;
    _1409afe00_Vec3 pos;
};

extern "C" uint64_t FUN_1409b02e0(_1409afe00_Query* q, const _1409afe00_InnerB* bInner);
extern "C" uint64_t FUN_140966e10(const _1409afe00_ShapeA* a, const _1409afe00_ShapeB* b);

inline bool IsPairFlagSet_1409afe00(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_1409afe00(const _1409afe00_ShapeA* a, const _1409afe00_ShapeB* b) {
    if (IsPairFlagSet_1409afe00(a->flags) && IsPairFlagSet_1409afe00(b->flags)) {
        _1409afe00_Vec3 v08 = a->inner.v08;
        _1409afe00_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409afe00_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = DAT_145a5cfe0;
        q.u04 = a->inner.u04;
        q.v08 = v08;
        q.pos = diff;
        return FUN_1409b02e0(&q, &b->inner);
    }
    return FUN_140966e10(a, b);
}
}   // namespace f4m_1409afe00

// @f4 0x1409afeb0
namespace f4m_1409afeb0 {
extern "C" uint8_t DAT_145a5cfe0;

struct _1409afeb0_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409afeb0_InnerA {
    uint32_t u04;
    _1409afeb0_Vec3 v08;
    _1409afeb0_Vec3 pos;
};

struct _1409afeb0_InnerB;

struct _1409afeb0_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409afeb0_InnerA inner;
};

struct _1409afeb0_InnerB {
    uint32_t u00;
    uint8_t pad04[124];
    _1409afeb0_Vec3 pos;
};

struct _1409afeb0_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    uint8_t pad04[12];
    _1409afeb0_InnerB inner;
};

struct _1409afeb0_Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    _1409afeb0_Vec3 v08;
    _1409afeb0_Vec3 pos;
};

extern "C" uint64_t FUN_1409b0390(_1409afeb0_Query* q, const _1409afeb0_InnerB* bInner);
extern "C" uint64_t FUN_1409670a0(const _1409afeb0_ShapeA* a, const _1409afeb0_ShapeB* b);

inline bool IsPairFlagSet_1409afeb0(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_1409afeb0(const _1409afeb0_ShapeA* a, const _1409afeb0_ShapeB* b) {
    if (IsPairFlagSet_1409afeb0(a->flags) && IsPairFlagSet_1409afeb0(b->flags)) {
        _1409afeb0_Vec3 v08 = a->inner.v08;
        _1409afeb0_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409afeb0_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = DAT_145a5cfe0;
        q.u04 = a->inner.u04;
        q.v08 = v08;
        q.pos = diff;
        return FUN_1409b0390(&q, &b->inner);
    }
    return FUN_1409670a0(a, b);
}
}   // namespace f4m_1409afeb0

// @f4 0x1409aff70
namespace f4m_1409aff70 {
extern "C" uint8_t DAT_145a5cfe0;

struct _1409aff70_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409aff70_InnerA {
    uint32_t u04;
    _1409aff70_Vec3 v08;
    _1409aff70_Vec3 pos;
};

struct _1409aff70_InnerB;

struct _1409aff70_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409aff70_InnerA inner;
};

struct _1409aff70_InnerB {
    uint32_t u00;
    uint8_t pad04[48];
    _1409aff70_Vec3 pos;
};

struct _1409aff70_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409aff70_InnerB inner;
};

struct _1409aff70_Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    _1409aff70_Vec3 v08;
    _1409aff70_Vec3 pos;
};

extern "C" uint64_t FUN_1409b0440(_1409aff70_Query* q, const _1409aff70_InnerB* bInner);
extern "C" uint64_t FUN_140967330(const _1409aff70_ShapeA* a, const _1409aff70_ShapeB* b);

inline bool IsPairFlagSet_1409aff70(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_1409aff70(const _1409aff70_ShapeA* a, const _1409aff70_ShapeB* b) {
    if (IsPairFlagSet_1409aff70(a->flags) && IsPairFlagSet_1409aff70(b->flags)) {
        _1409aff70_Vec3 v08 = a->inner.v08;
        _1409aff70_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409aff70_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = DAT_145a5cfe0;
        q.u04 = a->inner.u04;
        q.v08 = v08;
        q.pos = diff;
        return FUN_1409b0440(&q, &b->inner);
    }
    return FUN_140967330(a, b);
}
}   // namespace f4m_1409aff70
