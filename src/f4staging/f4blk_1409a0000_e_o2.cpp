// src/f4staging/f4blk_1409a0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1409ae0e0
namespace f4m_1409ae0e0 {
extern uint8_t DAT_145a5cfb8;
extern uint8_t DAT_145a5cfdc;

struct NiPoint3 {
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}

    NiPoint3 operator+(const NiPoint3& other) const {
        return NiPoint3(x + other.x, y + other.y, z + other.z);
    }

    NiPoint3 operator-(const NiPoint3& other) const {
        return NiPoint3(x - other.x, y - other.y, z - other.z);
    }

    NiPoint3 operator-() const {
        return NiPoint3(-x, -y, -z);
    }

    float SqrLength() const {
        return x * x + y * y + z * z;
    }
};

namespace CombatMathUtilities {

struct LineSegment {
    NiPoint3 Start;
    NiPoint3 Delta;
    float fLengthSquared;

    LineSegment() {}
    LineSegment(const NiPoint3& arStart, const NiPoint3& arEnd)
        : Start(arStart), Delta(arEnd - arStart), fLengthSquared(Delta.SqrLength()) {}
};

} // namespace CombatMathUtilities

float FUN_1408c5f50(const CombatMathUtilities::LineSegment& arSeg1, const CombatMathUtilities::LineSegment& arSeg2);

namespace CombatMathUtilities {

class Shape {
public:
    uint16_t usID;
    uint8_t ucType;
    int8_t Flags;

    Shape(uint8_t aucType) : usID(0), ucType(aucType), Flags(0) {}

    bool HasFlag(int aiFlag) const {
        return (static_cast<uint8_t>(static_cast<unsigned int>(static_cast<int>(Flags)) >> aiFlag) & 1) != 0;
    }
};

class Sphere : public Shape {
public:
    NiPoint3 Center;
    float fRadius;

    Sphere(const NiPoint3& arCenter, float afRadius)
        : Shape(0), Center(arCenter), fRadius(afRadius) {}
};

class Capsule : public Shape {
public:
    LineSegment Segment;
    float fRadius;

    Capsule(const NiPoint3& arStart, const NiPoint3& arEnd, float afRadius)
        : Shape(DAT_145a5cfb8), Segment(arStart, arEnd), fRadius(afRadius) {}
};

template <class T>
class SweptShape : public Shape {
public:
    T InnerShape;
    NiPoint3 Velocity;

    SweptShape(const T& arShape, const NiPoint3& arVelocity)
        : Shape(DAT_145a5cfdc), InnerShape(arShape), Velocity(arVelocity) {}
};

template <class T1, class T2>
struct CheckIntersectionDispatcher3 {
    static bool CheckIntersection(const T1& arShape1, const T2& arShape2);
};

template <class T1, class T2>
struct CheckIntersectionDispatcher {
    static bool CheckIntersection(const Shape& arShape1, const Shape& arShape2);
};

inline bool CheckCapCapRev(const Capsule& arCap2, const Capsule& arCap1) {
    float fRadiusSum = arCap1.fRadius + arCap2.fRadius;
    float fDistSq = FUN_1408c5f50(arCap1.Segment, arCap2.Segment);
    if (fDistSq <= fRadiusSum * fRadiusSum) {
        return true;
    }
    return false;
}

// src: PC_PDB_2019 0x1409ae0e0
template <>
bool CheckIntersectionDispatcher<SweptShape<Capsule>, SweptShape<Sphere> >::CheckIntersection(
    const Shape& arShape1,
    const Shape& arShape2) {
    const SweptShape<Capsule>& rSweptCapsule = static_cast<const SweptShape<Capsule>&>(arShape1);
    const SweptShape<Sphere>& rSweptSphere = static_cast<const SweptShape<Sphere>&>(arShape2);

    if (arShape1.HasFlag(1) && arShape2.HasFlag(1)) {
        NiPoint3 kRelVel = rSweptCapsule.Velocity - rSweptSphere.Velocity;
        return CheckCapCapRev(
            Capsule(rSweptSphere.InnerShape.Center, rSweptSphere.InnerShape.Center + (-kRelVel), rSweptSphere.InnerShape.fRadius),
            SweptShape<Capsule>(rSweptCapsule.InnerShape, kRelVel).InnerShape);
    }

    return CheckIntersectionDispatcher3<SweptShape<Capsule>, SweptShape<Sphere> >::CheckIntersection(
        rSweptCapsule,
        rSweptSphere);
}

} // namespace CombatMathUtilities
}   // namespace f4m_1409ae0e0

// @f4 0x1409ae290
namespace f4m_1409ae290 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_14095f700();

void FUN_1409ae290(void)
{
    FUN_14095f700();
    return;
}
}   // namespace f4m_1409ae290

// @f4 0x1409ae2a0
namespace f4m_1409ae2a0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_14095f990();

void FUN_1409ae2a0(void)
{
    FUN_14095f990();
    return;
}
}   // namespace f4m_1409ae2a0

// @f4 0x1409ae2b0
namespace f4m_1409ae2b0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_1408c53e0();

void FUN_1409ae2b0(void)
{
    FUN_1408c53e0();
    return;
}
}   // namespace f4m_1409ae2b0

// @f4 0x1409ae2c0
namespace f4m_1409ae2c0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_14095feb0();

void FUN_1409ae2c0(void)
{
    FUN_14095feb0();
    return;
}
}   // namespace f4m_1409ae2c0

// @f4 0x1409ae2d0
namespace f4m_1409ae2d0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_140960140();

void FUN_1409ae2d0(void)
{
    FUN_140960140();
    return;
}
}   // namespace f4m_1409ae2d0

// @f4 0x1409ae2e0
namespace f4m_1409ae2e0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_1409603d0();

void FUN_1409ae2e0(void)
{
    FUN_1409603d0();
    return;
}
}   // namespace f4m_1409ae2e0

// @f4 0x1409ae2f0
namespace f4m_1409ae2f0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_14099f580();

void FUN_1409ae2f0(void)
{
    FUN_14099f580();
    return;
}
}   // namespace f4m_1409ae2f0

// @f4 0x1409ae300
namespace f4m_1409ae300 {
extern "C" uint8_t DAT_145a5cfc4;

struct _1409ae300_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409ae300_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    _1409ae300_Vec3 pos;
};

struct _1409ae300_InnerB {
    uint32_t u00;
    uint8_t pad04[36];
    _1409ae300_Vec3 pos;
};

struct _1409ae300_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409ae300_InnerA inner;
};

struct _1409ae300_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409ae300_InnerB inner;
};

struct _1409ae300_Query {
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
    float f24;
    float f28;
    _1409ae300_Vec3 pos;
};

extern "C" uint64_t FUN_140963140(_1409ae300_Query* q, const _1409ae300_InnerB* bInner);
extern "C" uint64_t FUN_140960840(const _1409ae300_ShapeA* a, const _1409ae300_ShapeB* b);

inline bool IsPairFlagSet_1409ae300(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_1409ae300(const _1409ae300_ShapeA* a, const _1409ae300_ShapeB* b) {
    if (IsPairFlagSet_1409ae300(a->flags) && IsPairFlagSet_1409ae300(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _1409ae300_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409ae300_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = DAT_145a5cfc4;
        q.u04 = a->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = a->inner.f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.f24 = a->inner.f24;
        q.f28 = a->inner.f28;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return FUN_140963140(&q, &b->inner);
    }
    return FUN_140960840(a, b);
}
}   // namespace f4m_1409ae300

// @f4 0x1409ae3f0
namespace f4m_1409ae3f0 {
extern "C" uint8_t DAT_145a5cfc4;

struct _1409ae3f0_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409ae3f0_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    _1409ae3f0_Vec3 pos;
};

struct _1409ae3f0_InnerB {
    uint32_t u00;
    uint8_t pad04[40];
    _1409ae3f0_Vec3 pos;
};

struct _1409ae3f0_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409ae3f0_InnerA inner;
};

struct _1409ae3f0_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409ae3f0_InnerB inner;
};

struct _1409ae3f0_Query {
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
    float f24;
    float f28;
    _1409ae3f0_Vec3 pos;
};

extern "C" uint64_t FUN_1409aea90(_1409ae3f0_Query* q, const _1409ae3f0_InnerB* bInner);
extern "C" uint64_t FUN_140960ad0(const _1409ae3f0_ShapeA* a, const _1409ae3f0_ShapeB* b);

inline bool IsPairFlagSet_1409ae3f0(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_1409ae3f0(const _1409ae3f0_ShapeA* a, const _1409ae3f0_ShapeB* b) {
    if (IsPairFlagSet_1409ae3f0(a->flags) && IsPairFlagSet_1409ae3f0(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _1409ae3f0_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409ae3f0_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = DAT_145a5cfc4;
        q.u04 = a->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = a->inner.f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.f24 = a->inner.f24;
        q.f28 = a->inner.f28;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return FUN_1409aea90(&q, &b->inner);
    }
    return FUN_140960ad0(a, b);
}
}   // namespace f4m_1409ae3f0

// @f4 0x1409ae4e0
namespace f4m_1409ae4e0 {
extern "C" uint8_t DAT_145a5cfc4;

struct _1409ae4e0_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409ae4e0_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    _1409ae4e0_Vec3 pos;
};

struct _1409ae4e0_InnerB {
    uint32_t u00;
    uint8_t pad04[124];
    _1409ae4e0_Vec3 pos;
};

struct _1409ae4e0_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409ae4e0_InnerA inner;
};

struct _1409ae4e0_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    uint8_t pad04[12];
    _1409ae4e0_InnerB inner;
};

struct _1409ae4e0_Query {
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
    float f24;
    float f28;
    _1409ae4e0_Vec3 pos;
};

extern "C" uint64_t FUN_1409aeb80(_1409ae4e0_Query* q, const _1409ae4e0_InnerB* bInner);
extern "C" uint64_t FUN_140960d60(const _1409ae4e0_ShapeA* a, const _1409ae4e0_ShapeB* b);

inline bool IsPairFlagSet_1409ae4e0(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_1409ae4e0(const _1409ae4e0_ShapeA* a, const _1409ae4e0_ShapeB* b) {
    if (IsPairFlagSet_1409ae4e0(a->flags) && IsPairFlagSet_1409ae4e0(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _1409ae4e0_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409ae4e0_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = DAT_145a5cfc4;
        q.u04 = a->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = a->inner.f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.f24 = a->inner.f24;
        q.f28 = a->inner.f28;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return FUN_1409aeb80(&q, &b->inner);
    }
    return FUN_140960d60(a, b);
}
}   // namespace f4m_1409ae4e0

// @f4 0x1409ae5e0
namespace f4m_1409ae5e0 {
extern "C" uint8_t DAT_145a5cfc4;

struct _1409ae5e0_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409ae5e0_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    _1409ae5e0_Vec3 pos;
};

struct _1409ae5e0_InnerB {
    uint32_t u00;
    uint8_t pad04[48];
    _1409ae5e0_Vec3 pos;
};

struct _1409ae5e0_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409ae5e0_InnerA inner;
};

struct _1409ae5e0_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409ae5e0_InnerB inner;
};

struct _1409ae5e0_Query {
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
    float f24;
    float f28;
    _1409ae5e0_Vec3 pos;
};

extern "C" uint64_t FUN_1409aec70(_1409ae5e0_Query* q, const _1409ae5e0_InnerB* bInner);
extern "C" uint64_t FUN_140960ff0(const _1409ae5e0_ShapeA* a, const _1409ae5e0_ShapeB* b);

inline bool IsPairFlagSet_1409ae5e0(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_1409ae5e0(const _1409ae5e0_ShapeA* a, const _1409ae5e0_ShapeB* b) {
    if (IsPairFlagSet_1409ae5e0(a->flags) && IsPairFlagSet_1409ae5e0(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _1409ae5e0_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409ae5e0_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = DAT_145a5cfc4;
        q.u04 = a->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = a->inner.f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.f24 = a->inner.f24;
        q.f28 = a->inner.f28;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return FUN_1409aec70(&q, &b->inner);
    }
    return FUN_140960ff0(a, b);
}
}   // namespace f4m_1409ae5e0

// @f4 0x1409ae6d0
namespace f4m_1409ae6d0 {
extern "C" uint8_t DAT_145a5cfc4;

struct _1409ae6d0_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409ae6d0_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    _1409ae6d0_Vec3 pos;
};

struct _1409ae6d0_InnerB {
    uint32_t u00;
    uint8_t pad04[52];
    _1409ae6d0_Vec3 pos;
};

struct _1409ae6d0_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409ae6d0_InnerA inner;
};

struct _1409ae6d0_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409ae6d0_InnerB inner;
};

struct _1409ae6d0_Query {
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
    float f24;
    float f28;
    _1409ae6d0_Vec3 pos;
};

extern "C" uint64_t FUN_1409ae300(_1409ae6d0_Query* q, const _1409ae6d0_InnerB* bInner);
extern "C" uint64_t FUN_140961280(const _1409ae6d0_ShapeA* a, const _1409ae6d0_ShapeB* b);

inline bool IsPairFlagSet_1409ae6d0(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_1409ae6d0(const _1409ae6d0_ShapeA* a, const _1409ae6d0_ShapeB* b) {
    if (IsPairFlagSet_1409ae6d0(a->flags) && IsPairFlagSet_1409ae6d0(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _1409ae6d0_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409ae6d0_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = DAT_145a5cfc4;
        q.u04 = a->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = a->inner.f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.f24 = a->inner.f24;
        q.f28 = a->inner.f28;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return FUN_1409ae300(&q, &b->inner);
    }
    return FUN_140961280(a, b);
}
}   // namespace f4m_1409ae6d0

// @f4 0x1409ae7c0
namespace f4m_1409ae7c0 {
extern "C" uint8_t DAT_145a5cfc4;

struct _1409ae7c0_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409ae7c0_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    _1409ae7c0_Vec3 pos;
};

struct _1409ae7c0_InnerB {
    uint32_t u00;
    uint8_t pad04[44];
    _1409ae7c0_Vec3 pos;
};

struct _1409ae7c0_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409ae7c0_InnerA inner;
};

struct _1409ae7c0_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409ae7c0_InnerB inner;
};

struct _1409ae7c0_Query {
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
    float f24;
    float f28;
    _1409ae7c0_Vec3 pos;
};

extern "C" uint64_t FUN_1409aed60(_1409ae7c0_Query* q, const _1409ae7c0_InnerB* bInner);
extern "C" uint64_t FUN_140961510(const _1409ae7c0_ShapeA* a, const _1409ae7c0_ShapeB* b);

inline bool IsPairFlagSet_1409ae7c0(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_1409ae7c0(const _1409ae7c0_ShapeA* a, const _1409ae7c0_ShapeB* b) {
    if (IsPairFlagSet_1409ae7c0(a->flags) && IsPairFlagSet_1409ae7c0(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _1409ae7c0_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409ae7c0_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = DAT_145a5cfc4;
        q.u04 = a->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = a->inner.f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.f24 = a->inner.f24;
        q.f28 = a->inner.f28;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return FUN_1409aed60(&q, &b->inner);
    }
    return FUN_140961510(a, b);
}
}   // namespace f4m_1409ae7c0

// @f4 0x1409ae8b0
namespace f4m_1409ae8b0 {
struct Point3
{
    float x, y, z;

    Point3 RelativeTo(const Point3& origin) const
    {
        const Point3 result = { x - origin.x, y - origin.y, z - origin.z };
        return result;
    }
};

struct ShapeHeader
{
    uint16_t category;
    uint8_t mode;
    int8_t flags;

    bool HasLocalOrigin() const { return (flags & 2) ? true : false; }
};

struct Basis
{
    float xx, xy, xz;
    float yx, yy, yz;
    float zx, zy, zz;

    void CopyFrom(const Basis& other)
    {
        xx = other.xx;
        xy = other.xy;
        xz = other.xz;
        yx = other.yx;
        yy = other.yy;
        yz = other.yz;
        zx = other.zx;
        zy = other.zy;
        zz = other.zz;
    }
};

struct Query
{
    ShapeHeader header;
    uint32_t filter;
    Basis basis;
    Point3 position;
};

struct TargetGeometry
{
    uint32_t filter;
    Point3 lower;
    Point3 upper;
    float radius;
    Point3 position;
};

struct Target
{
    ShapeHeader header;
    TargetGeometry geometry;
};

extern uint8_t DAT_145a5cfc4;
bool FUN_1409617a0(const Query* query, const Target* target);
bool FUN_1409aee50(const Query* query, const TargetGeometry* target);

bool FUN_1409ae8b0(const Query* query, const Target* target)
{
    if (query->header.HasLocalOrigin() && target->header.HasLocalOrigin())
    {
        const TargetGeometry& targetGeometry = target->geometry;
        const Point3 relativePosition = query->position.RelativeTo(targetGeometry.position);
        Query localQuery;
        localQuery.header.category = 0;
        localQuery.header.mode = DAT_145a5cfc4;
        localQuery.header.flags = 0;
        localQuery.filter = query->filter;
        localQuery.basis.CopyFrom(query->basis);
        localQuery.position = relativePosition;
        return FUN_1409aee50(&localQuery, &targetGeometry);
    }
    return FUN_1409617a0(query, target);
}
}   // namespace f4m_1409ae8b0

// @f4 0x1409ae9a0
namespace f4m_1409ae9a0 {
extern "C" uint8_t DAT_145a5cfc4;

struct _1409ae9a0_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409ae9a0_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    _1409ae9a0_Vec3 pos;
};

struct _1409ae9a0_InnerB {
    uint32_t u00;
    uint8_t pad04[32];
    _1409ae9a0_Vec3 pos;
};

struct _1409ae9a0_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409ae9a0_InnerA inner;
};

struct _1409ae9a0_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409ae9a0_InnerB inner;
};

struct _1409ae9a0_Query {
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
    float f24;
    float f28;
    _1409ae9a0_Vec3 pos;
};

extern "C" uint64_t FUN_1409aef40(_1409ae9a0_Query* q, const _1409ae9a0_InnerB* bInner);
extern "C" uint64_t FUN_140961a30(const _1409ae9a0_ShapeA* a, const _1409ae9a0_ShapeB* b);

inline bool IsPairFlagSet_1409ae9a0(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_1409ae9a0(const _1409ae9a0_ShapeA* a, const _1409ae9a0_ShapeB* b) {
    if (IsPairFlagSet_1409ae9a0(a->flags) && IsPairFlagSet_1409ae9a0(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _1409ae9a0_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409ae9a0_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = DAT_145a5cfc4;
        q.u04 = a->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = a->inner.f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.f24 = a->inner.f24;
        q.f28 = a->inner.f28;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return FUN_1409aef40(&q, &b->inner);
    }
    return FUN_140961a30(a, b);
}
}   // namespace f4m_1409ae9a0

// @f4 0x1409aea90
namespace f4m_1409aea90 {
extern "C" uint8_t DAT_145a5cfc4;

struct _1409aea90_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409aea90_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    _1409aea90_Vec3 pos;
};

struct _1409aea90_InnerB {
    uint32_t u00;
    uint8_t pad04[24];
    _1409aea90_Vec3 pos;
};

struct _1409aea90_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409aea90_InnerA inner;
};

struct _1409aea90_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409aea90_InnerB inner;
};

struct _1409aea90_Query {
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
    float f24;
    float f28;
    _1409aea90_Vec3 pos;
};

extern "C" uint64_t FUN_140962990(_1409aea90_Query* q, const _1409aea90_InnerB* bInner);
extern "C" uint64_t FUN_140961cc0(const _1409aea90_ShapeA* a, const _1409aea90_ShapeB* b);

inline bool IsPairFlagSet_1409aea90(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_1409aea90(const _1409aea90_ShapeA* a, const _1409aea90_ShapeB* b) {
    if (IsPairFlagSet_1409aea90(a->flags) && IsPairFlagSet_1409aea90(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _1409aea90_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409aea90_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = DAT_145a5cfc4;
        q.u04 = a->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = a->inner.f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.f24 = a->inner.f24;
        q.f28 = a->inner.f28;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return FUN_140962990(&q, &b->inner);
    }
    return FUN_140961cc0(a, b);
}
}   // namespace f4m_1409aea90

// @f4 0x1409aeb80
namespace f4m_1409aeb80 {
extern "C" uint8_t DAT_145a5cfc4;

struct _1409aeb80_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409aeb80_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    _1409aeb80_Vec3 pos;
};

struct _1409aeb80_InnerB {
    uint32_t u00;
    uint8_t pad04[92];
    _1409aeb80_Vec3 pos;
};

struct _1409aeb80_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409aeb80_InnerA inner;
};

struct _1409aeb80_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    uint8_t pad04[12];
    _1409aeb80_InnerB inner;
};

struct _1409aeb80_Query {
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
    float f24;
    float f28;
    _1409aeb80_Vec3 pos;
};

extern "C" uint64_t FUN_140962c20(_1409aeb80_Query* q, const _1409aeb80_InnerB* bInner);
extern "C" uint64_t FUN_140961f50(const _1409aeb80_ShapeA* a, const _1409aeb80_ShapeB* b);

inline bool IsPairFlagSet_1409aeb80(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_1409aeb80(const _1409aeb80_ShapeA* a, const _1409aeb80_ShapeB* b) {
    if (IsPairFlagSet_1409aeb80(a->flags) && IsPairFlagSet_1409aeb80(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _1409aeb80_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409aeb80_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = DAT_145a5cfc4;
        q.u04 = a->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = a->inner.f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.f24 = a->inner.f24;
        q.f28 = a->inner.f28;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return FUN_140962c20(&q, &b->inner);
    }
    return FUN_140961f50(a, b);
}
}   // namespace f4m_1409aeb80

// @f4 0x1409aec70
namespace f4m_1409aec70 {
extern "C" uint8_t DAT_145a5cfc4;

struct _1409aec70_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409aec70_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    _1409aec70_Vec3 pos;
};

struct _1409aec70_InnerB {
    uint32_t u00;
    uint8_t pad04[32];
    _1409aec70_Vec3 pos;
};

struct _1409aec70_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409aec70_InnerA inner;
};

struct _1409aec70_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409aec70_InnerB inner;
};

struct _1409aec70_Query {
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
    float f24;
    float f28;
    _1409aec70_Vec3 pos;
};

extern "C" uint64_t FUN_140962eb0(_1409aec70_Query* q, const _1409aec70_InnerB* bInner);
extern "C" uint64_t FUN_1409621e0(const _1409aec70_ShapeA* a, const _1409aec70_ShapeB* b);

inline bool IsPairFlagSet_1409aec70(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_1409aec70(const _1409aec70_ShapeA* a, const _1409aec70_ShapeB* b) {
    if (IsPairFlagSet_1409aec70(a->flags) && IsPairFlagSet_1409aec70(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _1409aec70_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409aec70_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = DAT_145a5cfc4;
        q.u04 = a->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = a->inner.f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.f24 = a->inner.f24;
        q.f28 = a->inner.f28;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return FUN_140962eb0(&q, &b->inner);
    }
    return FUN_1409621e0(a, b);
}
}   // namespace f4m_1409aec70

// @f4 0x1409aed60
namespace f4m_1409aed60 {
extern "C" uint8_t DAT_145a5cfc4;

struct _1409aed60_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409aed60_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    _1409aed60_Vec3 pos;
};

struct _1409aed60_InnerB {
    uint32_t u00;
    uint8_t pad04[28];
    _1409aed60_Vec3 pos;
};

struct _1409aed60_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409aed60_InnerA inner;
};

struct _1409aed60_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409aed60_InnerB inner;
};

struct _1409aed60_Query {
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
    float f24;
    float f28;
    _1409aed60_Vec3 pos;
};

extern "C" uint64_t FUN_1409633d0(_1409aed60_Query* q, const _1409aed60_InnerB* bInner);
extern "C" uint64_t FUN_140962470(const _1409aed60_ShapeA* a, const _1409aed60_ShapeB* b);

inline bool IsPairFlagSet_1409aed60(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_1409aed60(const _1409aed60_ShapeA* a, const _1409aed60_ShapeB* b) {
    if (IsPairFlagSet_1409aed60(a->flags) && IsPairFlagSet_1409aed60(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _1409aed60_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409aed60_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = DAT_145a5cfc4;
        q.u04 = a->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = a->inner.f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.f24 = a->inner.f24;
        q.f28 = a->inner.f28;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return FUN_1409633d0(&q, &b->inner);
    }
    return FUN_140962470(a, b);
}
}   // namespace f4m_1409aed60

// @f4 0x1409aee50
namespace f4m_1409aee50 {
extern "C" uint8_t DAT_145a5cfc4;

struct _1409aee50_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409aee50_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    _1409aee50_Vec3 pos;
};

struct _1409aee50_InnerB {
    uint32_t u00;
    uint8_t pad04[12];
    _1409aee50_Vec3 pos;
};

struct _1409aee50_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409aee50_InnerA inner;
};

struct _1409aee50_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409aee50_InnerB inner;
};

struct _1409aee50_Query {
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
    float f24;
    float f28;
    _1409aee50_Vec3 pos;
};

extern "C" uint64_t FUN_140963660(_1409aee50_Query* q, const _1409aee50_InnerB* bInner);
extern "C" uint64_t FUN_140962700(const _1409aee50_ShapeA* a, const _1409aee50_ShapeB* b);

inline bool IsPairFlagSet_1409aee50(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_1409aee50(const _1409aee50_ShapeA* a, const _1409aee50_ShapeB* b) {
    if (IsPairFlagSet_1409aee50(a->flags) && IsPairFlagSet_1409aee50(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _1409aee50_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409aee50_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = DAT_145a5cfc4;
        q.u04 = a->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = a->inner.f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.f24 = a->inner.f24;
        q.f28 = a->inner.f28;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return FUN_140963660(&q, &b->inner);
    }
    return FUN_140962700(a, b);
}
}   // namespace f4m_1409aee50

// @f4 0x1409aef40
namespace f4m_1409aef40 {
extern "C" uint8_t DAT_145a5cfc4;

struct _1409aef40_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409aef40_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    _1409aef40_Vec3 pos;
};

struct _1409aef40_InnerB {
    uint32_t u00;
    uint8_t pad04[16];
    _1409aef40_Vec3 pos;
};

struct _1409aef40_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409aef40_InnerA inner;
};

struct _1409aef40_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409aef40_InnerB inner;
};

struct _1409aef40_Query {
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
    float f24;
    float f28;
    _1409aef40_Vec3 pos;
};

extern "C" uint64_t FUN_14099f7b0(_1409aef40_Query* q, const _1409aef40_InnerB* bInner);
extern "C" uint64_t FUN_1409a2ca0(const _1409aef40_ShapeA* a, const _1409aef40_ShapeB* b);

inline bool IsPairFlagSet_1409aef40(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery_1409aef40(const _1409aef40_ShapeA* a, const _1409aef40_ShapeB* b) {
    if (IsPairFlagSet_1409aef40(a->flags) && IsPairFlagSet_1409aef40(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _1409aef40_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409aef40_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = DAT_145a5cfc4;
        q.u04 = a->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = a->inner.f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.f24 = a->inner.f24;
        q.f28 = a->inner.f28;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return FUN_14099f7b0(&q, &b->inner);
    }
    return FUN_1409a2ca0(a, b);
}
}   // namespace f4m_1409aef40
