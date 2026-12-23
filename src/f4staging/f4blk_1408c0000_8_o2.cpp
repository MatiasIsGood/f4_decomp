// src/f4staging/f4blk_1408c0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1408c84e0
namespace f4m_1408c84e0 {
// A point or direction in space.
struct Point1408c84e0 {
    Point1408c84e0() {}
    Point1408c84e0(float x, float y, float z) : x(x), y(y), z(z) {}

    Point1408c84e0 operator+(const Point1408c84e0& other) const { return Point1408c84e0(x + other.x, y + other.y, z + other.z); }
    Point1408c84e0 operator-(const Point1408c84e0& other) const { return Point1408c84e0(x - other.x, y - other.y, z - other.z); }
    Point1408c84e0 operator*(float scale) const { return Point1408c84e0(x * scale, y * scale, z * scale); }
    float Dot(const Point1408c84e0& other) const { return x * other.x + y * other.y + z * other.z; }

    float x;
    float y;
    float z;
};

// A line segment: its start, the vector to its end, and that vector's squared length.
struct Segment1408c84e0 {
    Point1408c84e0 start;
    Point1408c84e0 direction;
    float lengthSquared;

    void FUN_1408c84e0(const Point1408c84e0& point, Point1408c84e0& closest) const;
};

// Finds the point of the segment closest to the given point.
void Segment1408c84e0::FUN_1408c84e0(const Point1408c84e0& point, Point1408c84e0& closest) const
{
    float t = direction.Dot(point - start);
    if (!(t > 0.0f)) {
        closest.x = start.x;
        closest.y = start.y;
        closest.z = start.z;
    }
    else if (t >= lengthSquared)
        closest = start + direction;
    else
        closest = start + direction * (t / lengthSquared);
}
}   // namespace f4m_1408c84e0

// @f4 0x1408c8a00
namespace f4m_1408c8a00 {
struct Point2 {
    float x;
    float y;

    float Dot(const Point2& other) const { return x * other.x + y * other.y; }
    float SqrLength() const { return x * x + y * y; }
};

// A 2D segment: start point, then the direction to its end point.
struct Segment2 {
    Point2 start;
    float unk08;
    Point2 direction;
};

// Projects a point onto the segment and returns the clamped parameter in [0, 1].
float FUN_1408c8a00(const Segment2* segment, const Point2* point)
{
    Point2 offset;
    offset.x = point->x - segment->start.x;
    offset.y = point->y - segment->start.y;
    float dot = segment->direction.Dot(offset);
    float lengthSquared = segment->direction.SqrLength();
    if (dot > 0.0f) {
        if (dot >= lengthSquared)
            return 1.0f;
        return dot / lengthSquared;
    }
    return 0.0f;
}
}   // namespace f4m_1408c8a00

// @f4 0x1408c8ed0
namespace f4m_1408c8ed0 {
// src: PC_PDB_2019 0x1408c8ed0

extern "C" uint8_t DAT_145a5cfb8;
extern "C" uint8_t DAT_145a5cfdc;

class NiPoint3 {
public:
    float x, y, z;
    NiPoint3() {}
    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    NiPoint3& operator=(const NiPoint3& rhs) { x = rhs.x; y = rhs.y; z = rhs.z; return *this; }
};
extern const NiPoint3 DAT_145c08da0;
class Actor;

namespace CombatMathUtilities {

class LineSegment {
public:
    NiPoint3 Point;
    NiPoint3 Direction;
    float fLengthSquared;
    LineSegment() : Point(DAT_145c08da0), Direction(DAT_145c08da0), fLengthSquared(0.0f) {}
};

class Shape {
public:
    enum { FLAG_MOVED = 2 };
    uint16_t usUnk00;
    uint8_t ucType;
    uint8_t ucFlags;
    Shape() {}
    explicit Shape(uint8_t aType) : usUnk00(0), ucType(aType), ucFlags(0) {}
};

template <class T> struct ShapeTypeID;

template <class Derived>
class ShapeT : public Shape {
public:
    ShapeT() : Shape(ShapeTypeID<Derived>::Get()) {}
};

class Capsule : public ShapeT<Capsule> {
public:
    LineSegment Segment;
    float fRadius;
    Capsule() : fRadius(0.0f) {}
};

template <class T>
class SweptShape : public ShapeT<SweptShape<T> > {
public:
    T mShape;
    NiPoint3 Translation;
    SweptShape(const T& arShape, const NiPoint3& arTranslation) : mShape(arShape) {
        Translation = arTranslation;
        this->ucFlags |= Shape::FLAG_MOVED;
    }
};

template <> struct ShapeTypeID<Capsule> { static uint8_t Get() { return DAT_145a5cfb8; } };
template <> struct ShapeTypeID<SweptShape<Capsule> > { static uint8_t Get() { return DAT_145a5cfdc; } };

void CreateCapsule(Actor* apActor, Capsule& arCapsule, float afRadius);

void CreateMovingCapsule(Actor* apActor, const NiPoint3& arVector, SweptShape<Capsule>& arMovingCapsule)
{
    Capsule actorCapsule;
    CreateCapsule(apActor, actorCapsule, 0.0f);
    arMovingCapsule = SweptShape<Capsule>(actorCapsule, arVector);
}

}
}   // namespace f4m_1408c8ed0
