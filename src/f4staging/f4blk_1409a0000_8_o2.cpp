// src/f4staging/f4blk_1409a0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>

// @f4 0x1409a80c0
namespace f4m_1409a80c0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_140948e90();

void FUN_1409a80c0(void)
{
    FUN_140948e90();
    return;
}
}   // namespace f4m_1409a80c0

// @f4 0x1409a80d0
namespace f4m_1409a80d0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_140949120();

void FUN_1409a80d0(void)
{
    FUN_140949120();
    return;
}
}   // namespace f4m_1409a80d0

// @f4 0x1409a80e0
namespace f4m_1409a80e0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_1409493b0();

void FUN_1409a80e0(void)
{
    FUN_1409493b0();
    return;
}
}   // namespace f4m_1409a80e0

// @f4 0x1409a80f0
namespace f4m_1409a80f0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_140949640();

void FUN_1409a80f0(void)
{
    FUN_140949640();
    return;
}
}   // namespace f4m_1409a80f0

// @f4 0x1409a8100
namespace f4m_1409a8100 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_1409498d0();

void FUN_1409a8100(void)
{
    FUN_1409498d0();
    return;
}
}   // namespace f4m_1409a8100

// @f4 0x1409a8110
namespace f4m_1409a8110 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_140949b60();

void FUN_1409a8110(void)
{
    FUN_140949b60();
    return;
}
}   // namespace f4m_1409a8110

// @f4 0x1409a8120
namespace f4m_1409a8120 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_14099e580();

void FUN_1409a8120(void)
{
    FUN_14099e580();
    return;
}
}   // namespace f4m_1409a8120

// @f4 0x1409a8130
namespace f4m_1409a8130 {
extern "C" uint8_t DAT_145a5cff8;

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

    BoundHeader() : type(0), group(DAT_145a5cff8) {}
    bool IsActive() const { return flags.IsActive(); }
};

struct Offset3
{
    float x, y, z;
    Offset3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
};

struct BoundTarget : BoundHeader
{
    float body[14];
    float center[3];
};

struct ShapeBound : BoundHeader
{
    uint32_t id;
    uint32_t kind;
    float body[12];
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
        body[10] = src.body[10];
        body[11] = src.body[11];
        center[0] = d.x;
        center[1] = d.y;
        center[2] = d.z;
    }
};

bool FUN_14094a050(ShapeBound* a, BoundTarget* b);
bool FUN_1409a8c70(ShapeBound* a, float* b);

bool FUN_1409a8130(ShapeBound* self, BoundTarget* other)
{
    if (self->IsActive() && other->IsActive())
    {
        Offset3 d(self->center[0] - other->center[0], self->center[1] - other->center[1], self->center[2] - other->center[2]);
        ShapeBound local(*self, d);
        return FUN_1409a8c70(&local, other->body);
    }
    return FUN_14094a050(self, other);
}
}   // namespace f4m_1409a8130

// @f4 0x1409a8250
namespace f4m_1409a8250 {
extern "C" uint8_t DAT_145a5cff8;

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

    BoundHeader() : type(0), group(DAT_145a5cff8) {}
    bool IsActive() const { return flags.IsActive(); }
};

struct Offset3
{
    float x, y, z;
    Offset3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
};

struct BoundTarget : BoundHeader
{
    float body[11];
    float center[3];
};

struct ShapeBound : BoundHeader
{
    uint32_t id;
    uint32_t kind;
    float body[12];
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
        body[10] = src.body[10];
        body[11] = src.body[11];
        center[0] = d.x;
        center[1] = d.y;
        center[2] = d.z;
    }
};

bool FUN_14094a2e0(ShapeBound* a, BoundTarget* b);
bool FUN_1409a8910(ShapeBound* a, float* b);

bool FUN_1409a8250(ShapeBound* self, BoundTarget* other)
{
    if (self->IsActive() && other->IsActive())
    {
        Offset3 d(self->center[0] - other->center[0], self->center[1] - other->center[1], self->center[2] - other->center[2]);
        ShapeBound local(*self, d);
        return FUN_1409a8910(&local, other->body);
    }
    return FUN_14094a2e0(self, other);
}
}   // namespace f4m_1409a8250

// @f4 0x1409a8370
namespace f4m_1409a8370 {
extern "C" uint8_t DAT_145a5cff8;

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

    BoundHeader() : type(0), group(DAT_145a5cff8) {}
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
    float body[12];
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
        body[10] = src.body[10];
        body[11] = src.body[11];
        center[0] = d.x;
        center[1] = d.y;
        center[2] = d.z;
    }
};

bool FUN_14094a570(ShapeBound* a, BoundTarget* b);
bool FUN_1409a8a30(ShapeBound* a, float* b);

bool FUN_1409a8370(ShapeBound* self, BoundTarget* other)
{
    if (self->IsActive() && other->IsActive())
    {
        Offset3 d(self->center[0] - other->center[0], self->center[1] - other->center[1], self->center[2] - other->center[2]);
        ShapeBound local(*self, d);
        return FUN_1409a8a30(&local, other->body);
    }
    return FUN_14094a570(self, other);
}
}   // namespace f4m_1409a8370

// @f4 0x1409a8490
namespace f4m_1409a8490 {
struct ShapeHeader
{
    uint16_t tag;
    uint8_t format;
    int8_t flags;

    bool HasLocalOrigin() const
    {
        return (static_cast<uint8_t>(static_cast<uint32_t>(flags) >> 1) & 1) ? true : false;
    }
};

struct Point3
{
    float x;
    float y;
    float z;

    Point3 operator-(const Point3& other) const
    {
        Point3 difference = { x - other.x, y - other.y, z - other.z };
        return difference;
    }
};

struct ShapePayload
{
    uint32_t group;
    uint32_t material;
    Point3 lower;
    Point3 upper;
    Point3 orientation;
    Point3 extent;
    Point3 origin;
};

struct PlacedShape
{
    ShapeHeader header;
    ShapePayload payload;
};

struct TargetPayload
{
    uint32_t geometryTag;
    Point3 lower;
    Point3 upper;
    Point3 orientation;
    Point3 extent;
    Point3 origin;
};

struct TargetShape
{
    ShapeHeader header;
    TargetPayload payload;
};

extern uint8_t DAT_145a5cff8;
bool FUN_14094a800(const PlacedShape* first, const TargetShape* second);
bool FUN_1409a8b50(const PlacedShape* first, const TargetPayload* second);

bool FUN_1409a8490(const PlacedShape* first, const TargetShape* second)
{
    if (first->header.HasLocalOrigin() && second->header.HasLocalOrigin())
    {
        const TargetPayload& relativeTo = second->payload;
        const ShapePayload& source = first->payload;
        const Point3 relativeOrigin = source.origin - relativeTo.origin;
        PlacedShape local =
        {
            { 0, DAT_145a5cff8, 0 },
            {
                source.group, source.material,
                { source.lower.x, source.lower.y, source.lower.z },
                { source.upper.x, source.upper.y, source.upper.z },
                { source.orientation.x, source.orientation.y, source.orientation.z },
                { source.extent.x, source.extent.y, source.extent.z },
                { relativeOrigin.x, relativeOrigin.y, relativeOrigin.z }
            }
        };
        return FUN_1409a8b50(&local, &relativeTo);
    }

    return FUN_14094a800(first, second);
}
}   // namespace f4m_1409a8490

// @f4 0x1409a85b0
namespace f4m_1409a85b0 {
extern "C" uint8_t DAT_145a5cff8;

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

    BoundHeader() : type(0), group(DAT_145a5cff8) {}
    bool IsActive() const { return flags.IsActive(); }
};

struct Offset3
{
    float x, y, z;
    Offset3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
};

struct BoundTarget : BoundHeader
{
    float body[12];
    float center[3];
};

struct ShapeBound : BoundHeader
{
    uint32_t id;
    uint32_t kind;
    float body[12];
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
        body[10] = src.body[10];
        body[11] = src.body[11];
        center[0] = d.x;
        center[1] = d.y;
        center[2] = d.z;
    }
};

bool FUN_14094aa90(ShapeBound* a, BoundTarget* b);
bool FUN_1409a8d90(ShapeBound* a, float* b);

bool FUN_1409a85b0(ShapeBound* self, BoundTarget* other)
{
    if (self->IsActive() && other->IsActive())
    {
        Offset3 d(self->center[0] - other->center[0], self->center[1] - other->center[1], self->center[2] - other->center[2]);
        ShapeBound local(*self, d);
        return FUN_1409a8d90(&local, other->body);
    }
    return FUN_14094aa90(self, other);
}
}   // namespace f4m_1409a85b0

// @f4 0x1409a86d0
namespace f4m_1409a86d0 {
extern "C" uint8_t DAT_145a5cff8;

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

    BoundHeader() : type(0), group(DAT_145a5cff8) {}
    bool IsActive() const { return flags.IsActive(); }
};

struct Offset3
{
    float x, y, z;
    Offset3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
};

struct BoundTarget : BoundHeader
{
    float body[8];
    float center[3];
};

struct ShapeBound : BoundHeader
{
    uint32_t id;
    uint32_t kind;
    float body[12];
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
        body[10] = src.body[10];
        body[11] = src.body[11];
        center[0] = d.x;
        center[1] = d.y;
        center[2] = d.z;
    }
};

bool FUN_14094ad20(ShapeBound* a, BoundTarget* b);
bool FUN_1409a8eb0(ShapeBound* a, float* b);

bool FUN_1409a86d0(ShapeBound* self, BoundTarget* other)
{
    if (self->IsActive() && other->IsActive())
    {
        Offset3 d(self->center[0] - other->center[0], self->center[1] - other->center[1], self->center[2] - other->center[2]);
        ShapeBound local(*self, d);
        return FUN_1409a8eb0(&local, other->body);
    }
    return FUN_14094ad20(self, other);
}
}   // namespace f4m_1409a86d0

// @f4 0x1409a87f0
namespace f4m_1409a87f0 {
extern "C" uint8_t DAT_145a5cff8;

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

    BoundHeader() : type(0), group(DAT_145a5cff8) {}
    bool IsActive() const { return flags.IsActive(); }
};

struct Offset3
{
    float x, y, z;
    Offset3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
};

struct BoundTarget : BoundHeader
{
    float body[9];
    float center[3];
};

struct ShapeBound : BoundHeader
{
    uint32_t id;
    uint32_t kind;
    float body[12];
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
        body[10] = src.body[10];
        body[11] = src.body[11];
        center[0] = d.x;
        center[1] = d.y;
        center[2] = d.z;
    }
};

bool FUN_14094afb0(ShapeBound* a, BoundTarget* b);
bool FUN_1409a8fd0(ShapeBound* a, float* b);

bool FUN_1409a87f0(ShapeBound* self, BoundTarget* other)
{
    if (self->IsActive() && other->IsActive())
    {
        Offset3 d(self->center[0] - other->center[0], self->center[1] - other->center[1], self->center[2] - other->center[2]);
        ShapeBound local(*self, d);
        return FUN_1409a8fd0(&local, other->body);
    }
    return FUN_14094afb0(self, other);
}
}   // namespace f4m_1409a87f0

// @f4 0x1409a8910
namespace f4m_1409a8910 {
extern "C" uint8_t DAT_145a5cff8;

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

    BoundHeader() : type(0), group(DAT_145a5cff8) {}
    bool IsActive() const { return flags.IsActive(); }
};

struct Offset3
{
    float x, y, z;
    Offset3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
};

struct BoundTarget : BoundHeader
{
    float body[7];
    float center[3];
};

struct ShapeBound : BoundHeader
{
    uint32_t id;
    uint32_t kind;
    float body[12];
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
        body[10] = src.body[10];
        body[11] = src.body[11];
        center[0] = d.x;
        center[1] = d.y;
        center[2] = d.z;
    }
};

bool FUN_14094b240(ShapeBound* a, BoundTarget* b);
bool FUN_14094c1a0(ShapeBound* a, float* b);

bool FUN_1409a8910(ShapeBound* self, BoundTarget* other)
{
    if (self->IsActive() && other->IsActive())
    {
        Offset3 d(self->center[0] - other->center[0], self->center[1] - other->center[1], self->center[2] - other->center[2]);
        ShapeBound local(*self, d);
        return FUN_14094c1a0(&local, other->body);
    }
    return FUN_14094b240(self, other);
}
}   // namespace f4m_1409a8910

// @f4 0x1409a8a30
namespace f4m_1409a8a30 {
extern "C" uint32_t DAT_145a5cfb8;
extern "C" uint32_t DAT_145a5cfbc;
extern "C" uint32_t DAT_145a5cfc4;
extern "C" uint32_t DAT_145a5cfd4;
extern "C" uint32_t DAT_145a5cfd8;
extern "C" uint32_t DAT_145a5cfdc;
extern "C" uint32_t DAT_145a5cfe0;
extern "C" uint32_t DAT_145a5cff8;

class __declspec(align(16)) NiMatrix3 {
public:
    __m128 row[3];
};

class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(const NiPoint3& r) : x(r.x), y(r.y), z(r.z) {}
    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
    NiPoint3 operator+(const NiPoint3& rhs) const { return NiPoint3(x + rhs.x, y + rhs.y, z + rhs.z); }
    NiPoint3 operator-(const NiPoint3& rhs) const { return NiPoint3(x - rhs.x, y - rhs.y, z - rhs.z); }
    float SqrLength() const { return x * x + y * y + z * z; }
};

namespace CombatMathUtilities {

class LineSegment {
public:
    NiPoint3 Point;
    NiPoint3 Direction;
    float fLengthSquared;

    LineSegment() {}
    LineSegment(const LineSegment& r) : Point(r.Point), Direction(r.Direction), fLengthSquared(r.fLengthSquared) {}
    LineSegment(const NiPoint3& arP1, const NiPoint3& arP2)
        : Point(arP1), Direction(arP2 - arP1) {
        fLengthSquared = Direction.SqrLength();
    }
};

class Shape {
public:
    uint16_t usUnk00;
    uint8_t ucType;
    union {
        char cFlags;
        struct {
            bool bFlag0 : 1;
            bool bMoved : 1;
        };
    };

    Shape() {}
    explicit Shape(uint32_t a_type) : usUnk00(0), ucType(static_cast<uint8_t>(a_type)), cFlags(0) {}
    bool IsMoved() const { return ((static_cast<uint32_t>(cFlags) >> 1) & 1) != 0; }
};

template <class Derived>
class ShapeT : public Shape {
public:
    ShapeT() {}
    explicit ShapeT(uint32_t a_type) : Shape(a_type) {}
};

class Point : public ShapeT<Point> {
public:
    NiPoint3 Position;
};

class Sphere : public ShapeT<Sphere> {
public:
    NiPoint3 Center;
    float fRadius;
};

class AABB : public ShapeT<AABB> {
public:
    NiPoint3 Min;
    NiPoint3 Max;
};

class Capsule : public ShapeT<Capsule> {
public:
    LineSegment Segment;
    float fRadius;

    Capsule(const NiPoint3& arP1, const NiPoint3& arP2, float afRadius)
        : ShapeT<Capsule>(DAT_145a5cfb8), Segment(arP1, arP2), fRadius(afRadius) {}
};

class Cone : public ShapeT<Cone> {
public:
    NiPoint3 Apex;
    NiPoint3 Axis;
    float fAngleCos;
    float fAngleSin;
    float fLength;
};

class HalfSpace : public ShapeT<HalfSpace> {
public:
    NiPoint3 Normal;
    float fConstant;
    NiPoint3 PointOnPlane;
};

class __declspec(align(16)) Box : public ShapeT<Box> {
public:
    NiMatrix3 Orientation;
    NiPoint3 Center;
    NiPoint3 HalfExtents;
};

template <class T> class SweptShape;

namespace {
template <class T> struct SweptTypeID;
template <> struct SweptTypeID<Sphere> { static __forceinline uint32_t Get() { return DAT_145a5cfbc; } };
template <> struct SweptTypeID<Cone> { static __forceinline uint32_t Get() { return DAT_145a5cfc4; } };
template <> struct SweptTypeID<Box> { static __forceinline uint32_t Get() { return DAT_145a5cfd8; } };
template <> struct SweptTypeID<Capsule> { static __forceinline uint32_t Get() { return DAT_145a5cfdc; } };
template <> struct SweptTypeID<Point> { static __forceinline uint32_t Get() { return DAT_145a5cfe0; } };
template <> struct SweptTypeID<SweptShape<Cone> >;
template <> struct SweptTypeID<SweptShape<Box> >;
}  // namespace

template <class T>
class SweptShape : public ShapeT<SweptShape<T> > {
public:
    T mShape;
    NiPoint3 Translation;

    SweptShape(const T& arShape, const NiPoint3& arTrans)
        : ShapeT<SweptShape<T> >(SweptTypeID<T>::Get()), mShape(arShape), Translation(arTrans) {
        this->bMoved = false;
    }
};

namespace {
template <> struct SweptTypeID<SweptShape<Cone> > { static __forceinline uint32_t Get() { return DAT_145a5cff8; } };
template <> struct SweptTypeID<SweptShape<Box> > { static __forceinline uint32_t Get() { return DAT_145a5cfd4; } };
}  // namespace

class Parallelogram {
public:
    LineSegment Segment;
    NiPoint3 Translation;

    Parallelogram(const LineSegment& arSeg, const NiPoint3& arTrans)
        : Segment(arSeg), Translation(arTrans) {}
};

float CalculateDistanceSquared(const LineSegment& arSeg1, const LineSegment& arSeg2);
float CalculateDistanceSquared(const LineSegment& arSeg, const NiPoint3& arPt);
float CalculateDistanceSquared(const Parallelogram& arPara, const LineSegment& arSeg);

template <class S1, class S2>
float CalculateDistance(const S1& arShape1, const S2& arShape2);

template <class S1, class S2>
struct CalculateDistanceDispatcher {
    static float CalculateDistance(const Shape& arShape1, const Shape& arShape2);
};

template <class S1, class S2>
bool CheckIntersection(const S1& arShape1, const S2& arShape2);

template <>
__forceinline bool CheckIntersection<Capsule, Capsule>(const Capsule& arC1, const Capsule& arC2) {
    float r = arC1.fRadius + arC2.fRadius;
    return r * r >= CalculateDistanceSquared(arC1.Segment, arC2.Segment);
}

template <>
__forceinline bool CheckIntersection<Capsule, Point>(const Capsule& arC1, const Point& arP2) {
    return arC1.fRadius * arC1.fRadius >= CalculateDistanceSquared(arC1.Segment, arP2.Position);
}

template <>
__forceinline bool CheckIntersection<Point, Capsule>(const Point& arP1, const Capsule& arC2) {
    return arC2.fRadius * arC2.fRadius >= CalculateDistanceSquared(arC2.Segment, arP1.Position);
}

template <>
__forceinline bool CheckIntersection<Sphere, Capsule>(const Sphere& arS1, const Capsule& arC2) {
    float r = arS1.fRadius + arC2.fRadius;
    return r * r >= CalculateDistanceSquared(arC2.Segment, arS1.Center);
}

template <class S1, class S2>
struct CheckIntersectionDispatcher3 {
    static bool CheckIntersection(const S1& arShape1, const S2& arShape2);
};

template <class S1, class S2>
struct CheckIntersectionDispatcher {
    static bool CheckIntersection(const Shape& arShape1, const Shape& arShape2);
};

// src: PC_PDB_2019 0x1409a8a30
template <>
bool CheckIntersectionDispatcher<SweptShape<SweptShape<Cone> >, SweptShape<Box> >::CheckIntersection(const Shape& arShape1, const Shape& arShape2) {
    const SweptShape<SweptShape<Cone> >& s1 = static_cast<const SweptShape<SweptShape<Cone> >&>(arShape1);
    const SweptShape<Box>& s2 = static_cast<const SweptShape<Box>&>(arShape2);
    if (arShape1.IsMoved() && arShape2.IsMoved()) {
        SweptShape<SweptShape<Cone> > rel(s1.mShape, s1.Translation - s2.Translation);
        return CombatMathUtilities::CheckIntersection<SweptShape<SweptShape<Cone> >, Box>(rel, s2.mShape);
    }
    return CombatMathUtilities::CheckIntersection<SweptShape<SweptShape<Cone> >, SweptShape<Box> >(s1, s2);
}

}  // namespace CombatMathUtilities
}   // namespace f4m_1409a8a30

// @f4 0x1409a8b50
namespace f4m_1409a8b50 {
extern "C" uint8_t DAT_145a5cff8;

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

    BoundHeader() : type(0), group(DAT_145a5cff8) {}
    bool IsActive() const { return flags.IsActive(); }
};

struct Offset3
{
    float x, y, z;
    Offset3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
};

struct BoundTarget : BoundHeader
{
    float body[9];
    float center[3];
};

struct ShapeBound : BoundHeader
{
    uint32_t id;
    uint32_t kind;
    float body[12];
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
        body[10] = src.body[10];
        body[11] = src.body[11];
        center[0] = d.x;
        center[1] = d.y;
        center[2] = d.z;
    }
};

bool FUN_14094b760(ShapeBound* a, BoundTarget* b);
bool FUN_14094c6c0(ShapeBound* a, float* b);

bool FUN_1409a8b50(ShapeBound* self, BoundTarget* other)
{
    if (self->IsActive() && other->IsActive())
    {
        Offset3 d(self->center[0] - other->center[0], self->center[1] - other->center[1], self->center[2] - other->center[2]);
        ShapeBound local(*self, d);
        return FUN_14094c6c0(&local, other->body);
    }
    return FUN_14094b760(self, other);
}
}   // namespace f4m_1409a8b50

// @f4 0x1409a8c70
namespace f4m_1409a8c70 {
extern "C" uint32_t DAT_145a5cfb8;
extern "C" uint32_t DAT_145a5cfbc;
extern "C" uint32_t DAT_145a5cfc4;
extern "C" uint32_t DAT_145a5cfd4;
extern "C" uint32_t DAT_145a5cfd8;
extern "C" uint32_t DAT_145a5cfdc;
extern "C" uint32_t DAT_145a5cfe0;
extern "C" uint32_t DAT_145a5cff8;

class __declspec(align(16)) NiMatrix3 {
public:
    __m128 row[3];
};

class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(const NiPoint3& r) : x(r.x), y(r.y), z(r.z) {}
    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
    NiPoint3 operator+(const NiPoint3& rhs) const { return NiPoint3(x + rhs.x, y + rhs.y, z + rhs.z); }
    NiPoint3 operator-(const NiPoint3& rhs) const { return NiPoint3(x - rhs.x, y - rhs.y, z - rhs.z); }
    float SqrLength() const { return x * x + y * y + z * z; }
};

namespace CombatMathUtilities {

class LineSegment {
public:
    NiPoint3 Point;
    NiPoint3 Direction;
    float fLengthSquared;

    LineSegment() {}
    LineSegment(const LineSegment& r) : Point(r.Point), Direction(r.Direction), fLengthSquared(r.fLengthSquared) {}
    LineSegment(const NiPoint3& arP1, const NiPoint3& arP2)
        : Point(arP1), Direction(arP2 - arP1) {
        fLengthSquared = Direction.SqrLength();
    }
};

class Shape {
public:
    uint16_t usUnk00;
    uint8_t ucType;
    union {
        char cFlags;
        struct {
            bool bFlag0 : 1;
            bool bMoved : 1;
        };
    };

    Shape() {}
    explicit Shape(uint32_t a_type) : usUnk00(0), ucType(static_cast<uint8_t>(a_type)), cFlags(0) {}
    bool IsMoved() const { return ((static_cast<uint32_t>(cFlags) >> 1) & 1) != 0; }
};

template <class Derived>
class ShapeT : public Shape {
public:
    ShapeT() {}
    explicit ShapeT(uint32_t a_type) : Shape(a_type) {}
};

class Point : public ShapeT<Point> {
public:
    NiPoint3 Position;
};

class Sphere : public ShapeT<Sphere> {
public:
    NiPoint3 Center;
    float fRadius;
};

class AABB : public ShapeT<AABB> {
public:
    NiPoint3 Min;
    NiPoint3 Max;
};

class Capsule : public ShapeT<Capsule> {
public:
    LineSegment Segment;
    float fRadius;

    Capsule(const NiPoint3& arP1, const NiPoint3& arP2, float afRadius)
        : ShapeT<Capsule>(DAT_145a5cfb8), Segment(arP1, arP2), fRadius(afRadius) {}
};

class Cone : public ShapeT<Cone> {
public:
    NiPoint3 Apex;
    NiPoint3 Axis;
    float fAngleCos;
    float fAngleSin;
    float fLength;
};

class HalfSpace : public ShapeT<HalfSpace> {
public:
    NiPoint3 Normal;
    float fConstant;
    NiPoint3 PointOnPlane;
};

class __declspec(align(16)) Box : public ShapeT<Box> {
public:
    NiMatrix3 Orientation;
    NiPoint3 Center;
    NiPoint3 HalfExtents;
};

template <class T> class SweptShape;

namespace {
template <class T> struct SweptTypeID;
template <> struct SweptTypeID<Sphere> { static __forceinline uint32_t Get() { return DAT_145a5cfbc; } };
template <> struct SweptTypeID<Cone> { static __forceinline uint32_t Get() { return DAT_145a5cfc4; } };
template <> struct SweptTypeID<Box> { static __forceinline uint32_t Get() { return DAT_145a5cfd8; } };
template <> struct SweptTypeID<Capsule> { static __forceinline uint32_t Get() { return DAT_145a5cfdc; } };
template <> struct SweptTypeID<Point> { static __forceinline uint32_t Get() { return DAT_145a5cfe0; } };
template <> struct SweptTypeID<SweptShape<Cone> >;
template <> struct SweptTypeID<SweptShape<Box> >;
}  // namespace

template <class T>
class SweptShape : public ShapeT<SweptShape<T> > {
public:
    T mShape;
    NiPoint3 Translation;

    SweptShape(const T& arShape, const NiPoint3& arTrans)
        : ShapeT<SweptShape<T> >(SweptTypeID<T>::Get()), mShape(arShape), Translation(arTrans) {
        this->bMoved = false;
    }
};

namespace {
template <> struct SweptTypeID<SweptShape<Cone> > { static __forceinline uint32_t Get() { return DAT_145a5cff8; } };
template <> struct SweptTypeID<SweptShape<Box> > { static __forceinline uint32_t Get() { return DAT_145a5cfd4; } };
}  // namespace

class Parallelogram {
public:
    LineSegment Segment;
    NiPoint3 Translation;

    Parallelogram(const LineSegment& arSeg, const NiPoint3& arTrans)
        : Segment(arSeg), Translation(arTrans) {}
};

float CalculateDistanceSquared(const LineSegment& arSeg1, const LineSegment& arSeg2);
float CalculateDistanceSquared(const LineSegment& arSeg, const NiPoint3& arPt);
float CalculateDistanceSquared(const Parallelogram& arPara, const LineSegment& arSeg);

template <class S1, class S2>
float CalculateDistance(const S1& arShape1, const S2& arShape2);

template <class S1, class S2>
struct CalculateDistanceDispatcher {
    static float CalculateDistance(const Shape& arShape1, const Shape& arShape2);
};

template <class S1, class S2>
bool CheckIntersection(const S1& arShape1, const S2& arShape2);

template <>
__forceinline bool CheckIntersection<Capsule, Capsule>(const Capsule& arC1, const Capsule& arC2) {
    float r = arC1.fRadius + arC2.fRadius;
    return r * r >= CalculateDistanceSquared(arC1.Segment, arC2.Segment);
}

template <>
__forceinline bool CheckIntersection<Capsule, Point>(const Capsule& arC1, const Point& arP2) {
    return arC1.fRadius * arC1.fRadius >= CalculateDistanceSquared(arC1.Segment, arP2.Position);
}

template <>
__forceinline bool CheckIntersection<Point, Capsule>(const Point& arP1, const Capsule& arC2) {
    return arC2.fRadius * arC2.fRadius >= CalculateDistanceSquared(arC2.Segment, arP1.Position);
}

template <>
__forceinline bool CheckIntersection<Sphere, Capsule>(const Sphere& arS1, const Capsule& arC2) {
    float r = arS1.fRadius + arC2.fRadius;
    return r * r >= CalculateDistanceSquared(arC2.Segment, arS1.Center);
}

template <class S1, class S2>
struct CheckIntersectionDispatcher3 {
    static bool CheckIntersection(const S1& arShape1, const S2& arShape2);
};

template <class S1, class S2>
struct CheckIntersectionDispatcher {
    static bool CheckIntersection(const Shape& arShape1, const Shape& arShape2);
};

// src: PC_PDB_2019 0x1409a8c70
template <>
bool CheckIntersectionDispatcher<SweptShape<SweptShape<Cone> >, SweptShape<Cone> >::CheckIntersection(const Shape& arShape1, const Shape& arShape2) {
    const SweptShape<SweptShape<Cone> >& s1 = static_cast<const SweptShape<SweptShape<Cone> >&>(arShape1);
    const SweptShape<Cone>& s2 = static_cast<const SweptShape<Cone>&>(arShape2);
    if (arShape1.IsMoved() && arShape2.IsMoved()) {
        SweptShape<SweptShape<Cone> > rel(s1.mShape, s1.Translation - s2.Translation);
        return CombatMathUtilities::CheckIntersection<SweptShape<SweptShape<Cone> >, Cone>(rel, s2.mShape);
    }
    return CombatMathUtilities::CheckIntersection<SweptShape<SweptShape<Cone> >, SweptShape<Cone> >(s1, s2);
}

}  // namespace CombatMathUtilities
}   // namespace f4m_1409a8c70

// @f4 0x1409a8d90
namespace f4m_1409a8d90 {
extern "C" uint8_t DAT_145a5cff8;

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

    BoundHeader() : type(0), group(DAT_145a5cff8) {}
    bool IsActive() const { return flags.IsActive(); }
};

struct Offset3
{
    float x, y, z;
    Offset3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
};

struct BoundTarget : BoundHeader
{
    float body[8];
    float center[3];
};

struct ShapeBound : BoundHeader
{
    uint32_t id;
    uint32_t kind;
    float body[12];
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
        body[10] = src.body[10];
        body[11] = src.body[11];
        center[0] = d.x;
        center[1] = d.y;
        center[2] = d.z;
    }
};

bool FUN_14094bc80(ShapeBound* a, BoundTarget* b);
bool FUN_14094cbe0(ShapeBound* a, float* b);

bool FUN_1409a8d90(ShapeBound* self, BoundTarget* other)
{
    if (self->IsActive() && other->IsActive())
    {
        Offset3 d(self->center[0] - other->center[0], self->center[1] - other->center[1], self->center[2] - other->center[2]);
        ShapeBound local(*self, d);
        return FUN_14094cbe0(&local, other->body);
    }
    return FUN_14094bc80(self, other);
}
}   // namespace f4m_1409a8d90

// @f4 0x1409a8eb0
namespace f4m_1409a8eb0 {
extern "C" uint8_t DAT_145a5cff8;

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

    BoundHeader() : type(0), group(DAT_145a5cff8) {}
    bool IsActive() const { return flags.IsActive(); }
};

struct Offset3
{
    float x, y, z;
    Offset3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
};

struct BoundTarget : BoundHeader
{
    float body[4];
    float center[3];
};

struct ShapeBound : BoundHeader
{
    uint32_t id;
    uint32_t kind;
    float body[12];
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
        body[10] = src.body[10];
        body[11] = src.body[11];
        center[0] = d.x;
        center[1] = d.y;
        center[2] = d.z;
    }
};

bool FUN_14094bf10(ShapeBound* a, BoundTarget* b);
bool FUN_14094ce70(ShapeBound* a, float* b);

bool FUN_1409a8eb0(ShapeBound* self, BoundTarget* other)
{
    if (self->IsActive() && other->IsActive())
    {
        Offset3 d(self->center[0] - other->center[0], self->center[1] - other->center[1], self->center[2] - other->center[2]);
        ShapeBound local(*self, d);
        return FUN_14094ce70(&local, other->body);
    }
    return FUN_14094bf10(self, other);
}
}   // namespace f4m_1409a8eb0

// @f4 0x1409a8fd0
namespace f4m_1409a8fd0 {
extern "C" uint8_t DAT_145a5cff8;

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

    BoundHeader() : type(0), group(DAT_145a5cff8) {}
    bool IsActive() const { return flags.IsActive(); }
};

struct Offset3
{
    float x, y, z;
    Offset3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
};

struct BoundTarget : BoundHeader
{
    float body[5];
    float center[3];
};

struct ShapeBound : BoundHeader
{
    uint32_t id;
    uint32_t kind;
    float body[12];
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
        body[10] = src.body[10];
        body[11] = src.body[11];
        center[0] = d.x;
        center[1] = d.y;
        center[2] = d.z;
    }
};

bool FUN_1409a1ef0(ShapeBound* a, BoundTarget* b);
bool FUN_14099e820(ShapeBound* a, float* b);

bool FUN_1409a8fd0(ShapeBound* self, BoundTarget* other)
{
    if (self->IsActive() && other->IsActive())
    {
        Offset3 d(self->center[0] - other->center[0], self->center[1] - other->center[1], self->center[2] - other->center[2]);
        ShapeBound local(*self, d);
        return FUN_14099e820(&local, other->body);
    }
    return FUN_1409a1ef0(self, other);
}
}   // namespace f4m_1409a8fd0
