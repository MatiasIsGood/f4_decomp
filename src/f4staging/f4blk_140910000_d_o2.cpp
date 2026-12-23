// src/f4staging/f4blk_140910000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <float.h>
#include "NiPoint3.h"
#include <cstdint>

// @f4 0x14091d000
#pragma push_macro("DISPATCH_TABLE_145A5CF48")
namespace f4m_14091d000 {
#ifndef DISPATCH_TABLE_145A5CF48
#define DISPATCH_TABLE_145A5CF48
struct DispatchKey { unsigned short id; unsigned char kind; };
typedef void (*DispatchHandler)(void*, const DispatchKey*, void*, void*);
struct DispatchEntry { DispatchHandler handlers[8]; };
extern DispatchEntry* DAT_145a5cf48;
#endif

void FUN_14091d000(void* context, const DispatchKey* key, void* input, void* output)
{
    DAT_145a5cf48[key->kind].handlers[3](context, key, input, output);
}
}   // namespace f4m_14091d000
#pragma pop_macro("DISPATCH_TABLE_145A5CF48")

// @f4 0x14091d020
#pragma push_macro("DISPATCH_TABLE_145A5CF48")
namespace f4m_14091d020 {
#ifndef DISPATCH_TABLE_145A5CF48
#define DISPATCH_TABLE_145A5CF48
struct DispatchKey { unsigned short id; unsigned char kind; };
typedef void (*DispatchHandler)(void*, const DispatchKey*, void*, void*);
struct DispatchEntry { DispatchHandler handlers[8]; };
extern DispatchEntry* DAT_145a5cf48;
#endif

void FUN_14091d020(void* context, const DispatchKey* key, void* input, void* output)
{
    DAT_145a5cf48[key->kind].handlers[3](context, key, input, output);
}
}   // namespace f4m_14091d020
#pragma pop_macro("DISPATCH_TABLE_145A5CF48")

// @f4 0x14091d040
namespace f4m_14091d040 {
namespace CombatMathUtilities {
class Shape;
class AABB;
class Line;
}

// Clips the range of a line, given as fractions of its direction, to a box; false when nothing is left.
bool FUN_1408cb6d0(const CombatMathUtilities::Line& line, const CombatMathUtilities::AABB& box, float& entry, float& exit);

namespace CombatMathUtilities {

// A combat collision shape: a small header followed by the data of the concrete shape.
class Shape
{
public:
    uint16_t identifier;
    uint8_t type;    // index into the table of shape functions
    int8_t flags;
};

class AABB : public Shape
{
public:
    NiPoint3 minimum;
    NiPoint3 maximum;
};

template <class ShapeT>
bool CalculateIntersection(const Line& line, const Shape& shape, float& entry, float& exit);

// src: reasoned name (the shape table's line entry of AABB; for HalfSpace the table holds CalculateIntersection)
template <>
bool CalculateIntersection<AABB>(const Line& line, const Shape& shape, float& entry, float& exit)
{
    entry = -FLT_MAX;
    exit = FLT_MAX;
    return FUN_1408cb6d0(line, static_cast<const AABB&>(shape), entry, exit);
}

}
}   // namespace f4m_14091d040

// @f4 0x14091d060
namespace f4m_14091d060 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_1408c7920();

void FUN_14091d060(void)
{
    FUN_1408c7920();
    return;
}
}   // namespace f4m_14091d060

// @f4 0x14091d070
#pragma push_macro("DISPATCH_TABLE_145A5CF48")
namespace f4m_14091d070 {
#ifndef DISPATCH_TABLE_145A5CF48
#define DISPATCH_TABLE_145A5CF48
struct DispatchKey { unsigned short id; unsigned char kind; };
typedef void (*DispatchHandler)(void*, const DispatchKey*, void*, void*);
struct DispatchEntry { DispatchHandler handlers[8]; };
extern DispatchEntry* DAT_145a5cf48;
#endif

void FUN_14091d070(void* context, const DispatchKey* key, void* input, void* output)
{
    DAT_145a5cf48[key->kind].handlers[3](context, key, input, output);
}
}   // namespace f4m_14091d070
#pragma pop_macro("DISPATCH_TABLE_145A5CF48")

// @f4 0x14091d090
#pragma push_macro("DISPATCH_TABLE_145A5CF48")
namespace f4m_14091d090 {
#ifndef DISPATCH_TABLE_145A5CF48
#define DISPATCH_TABLE_145A5CF48
struct DispatchKey { unsigned short id; unsigned char kind; };
typedef void (*DispatchHandler)(void*, const DispatchKey*, void*, void*);
struct DispatchEntry { DispatchHandler handlers[8]; };
extern DispatchEntry* DAT_145a5cf48;
#endif

void FUN_14091d090(void* context, const DispatchKey* key, void* input, void* output)
{
    DAT_145a5cf48[key->kind].handlers[3](context, key, input, output);
}
}   // namespace f4m_14091d090
#pragma pop_macro("DISPATCH_TABLE_145A5CF48")

// @f4 0x14091d0b0
namespace f4m_14091d0b0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_1408c7f00();

void FUN_14091d0b0(void)
{
    FUN_1408c7f00();
    return;
}
}   // namespace f4m_14091d0b0

// @f4 0x14091d0c0
#pragma push_macro("DISPATCH_TABLE_145A5CF48")
namespace f4m_14091d0c0 {
#ifndef DISPATCH_TABLE_145A5CF48
#define DISPATCH_TABLE_145A5CF48
struct DispatchKey { unsigned short id; unsigned char kind; };
typedef void (*DispatchHandler)(void*, const DispatchKey*, void*, void*);
struct DispatchEntry { DispatchHandler handlers[8]; };
extern DispatchEntry* DAT_145a5cf48;
#endif

void FUN_14091d0c0(void* context, const DispatchKey* key, void* input, void* output)
{
    DAT_145a5cf48[key->kind].handlers[3](context, key, input, output);
}
}   // namespace f4m_14091d0c0
#pragma pop_macro("DISPATCH_TABLE_145A5CF48")

// @f4 0x14091d0e0
namespace f4m_14091d0e0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_1408c76b0();

void FUN_14091d0e0(void)
{
    FUN_1408c76b0();
    return;
}
}   // namespace f4m_14091d0e0

// @f4 0x14091d0f0
#pragma push_macro("DISPATCH_TABLE_145A5CF48")
namespace f4m_14091d0f0 {
#ifndef DISPATCH_TABLE_145A5CF48
#define DISPATCH_TABLE_145A5CF48
struct DispatchKey { unsigned short id; unsigned char kind; };
typedef void (*DispatchHandler)(void*, const DispatchKey*, void*, void*);
struct DispatchEntry { DispatchHandler handlers[8]; };
extern DispatchEntry* DAT_145a5cf48;
#endif

void FUN_14091d0f0(void* context, const DispatchKey* key, void* input, void* output)
{
    DAT_145a5cf48[key->kind].handlers[4](context, key, input, output);
}
}   // namespace f4m_14091d0f0
#pragma pop_macro("DISPATCH_TABLE_145A5CF48")

// @f4 0x14091d110
#pragma push_macro("DISPATCH_TABLE_145A5CF48")
namespace f4m_14091d110 {
#ifndef DISPATCH_TABLE_145A5CF48
#define DISPATCH_TABLE_145A5CF48
struct DispatchKey { unsigned short id; unsigned char kind; };
typedef void (*DispatchHandler)(void*, const DispatchKey*, void*, void*);
struct DispatchEntry { DispatchHandler handlers[8]; };
extern DispatchEntry* DAT_145a5cf48;
#endif

void FUN_14091d110(void* context, const DispatchKey* key, void* input, void* output)
{
    DAT_145a5cf48[key->kind].handlers[4](context, key, input, output);
}
}   // namespace f4m_14091d110
#pragma pop_macro("DISPATCH_TABLE_145A5CF48")

// @f4 0x14091d130
#pragma push_macro("DISPATCH_TABLE_145A5CF48")
namespace f4m_14091d130 {
#ifndef DISPATCH_TABLE_145A5CF48
#define DISPATCH_TABLE_145A5CF48
struct DispatchKey { unsigned short id; unsigned char kind; };
typedef void (*DispatchHandler)(void*, const DispatchKey*, void*, void*);
struct DispatchEntry { DispatchHandler handlers[8]; };
extern DispatchEntry* DAT_145a5cf48;
#endif

void FUN_14091d130(void* context, const DispatchKey* key, void* input, void* output)
{
    DAT_145a5cf48[key->kind].handlers[4](context, key, input, output);
}
}   // namespace f4m_14091d130
#pragma pop_macro("DISPATCH_TABLE_145A5CF48")

// @f4 0x14091d150
#pragma push_macro("DISPATCH_TABLE_145A5CF48")
namespace f4m_14091d150 {
#ifndef DISPATCH_TABLE_145A5CF48
#define DISPATCH_TABLE_145A5CF48
struct DispatchKey { unsigned short id; unsigned char kind; };
typedef void (*DispatchHandler)(void*, const DispatchKey*, void*, void*);
struct DispatchEntry { DispatchHandler handlers[8]; };
extern DispatchEntry* DAT_145a5cf48;
#endif

void FUN_14091d150(void* context, const DispatchKey* key, void* input, void* output)
{
    DAT_145a5cf48[key->kind].handlers[4](context, key, input, output);
}
}   // namespace f4m_14091d150
#pragma pop_macro("DISPATCH_TABLE_145A5CF48")

// @f4 0x14091d170
#pragma push_macro("DISPATCH_TABLE_145A5CF48")
namespace f4m_14091d170 {
#ifndef DISPATCH_TABLE_145A5CF48
#define DISPATCH_TABLE_145A5CF48
struct DispatchKey { unsigned short id; unsigned char kind; };
typedef void (*DispatchHandler)(void*, const DispatchKey*, void*, void*);
struct DispatchEntry { DispatchHandler handlers[8]; };
extern DispatchEntry* DAT_145a5cf48;
#endif

void FUN_14091d170(void* context, const DispatchKey* key, void* input, void* output)
{
    DAT_145a5cf48[key->kind].handlers[4](context, key, input, output);
}
}   // namespace f4m_14091d170
#pragma pop_macro("DISPATCH_TABLE_145A5CF48")

// @f4 0x14091d190
#pragma push_macro("DISPATCH_TABLE_145A5CF48")
namespace f4m_14091d190 {
#ifndef DISPATCH_TABLE_145A5CF48
#define DISPATCH_TABLE_145A5CF48
struct DispatchKey { unsigned short id; unsigned char kind; };
typedef void (*DispatchHandler)(void*, const DispatchKey*, void*, void*);
struct DispatchEntry { DispatchHandler handlers[8]; };
extern DispatchEntry* DAT_145a5cf48;
#endif

void FUN_14091d190(void* context, const DispatchKey* key, void* input, void* output)
{
    DAT_145a5cf48[key->kind].handlers[4](context, key, input, output);
}
}   // namespace f4m_14091d190
#pragma pop_macro("DISPATCH_TABLE_145A5CF48")

// @f4 0x14091d1b0
#pragma push_macro("DISPATCH_TABLE_145A5CF48")
namespace f4m_14091d1b0 {
#ifndef DISPATCH_TABLE_145A5CF48
#define DISPATCH_TABLE_145A5CF48
struct DispatchKey { unsigned short id; unsigned char kind; };
typedef void (*DispatchHandler)(void*, const DispatchKey*, void*, void*);
struct DispatchEntry { DispatchHandler handlers[8]; };
extern DispatchEntry* DAT_145a5cf48;
#endif

void FUN_14091d1b0(void* context, const DispatchKey* key, void* input, void* output)
{
    DAT_145a5cf48[key->kind].handlers[4](context, key, input, output);
}
}   // namespace f4m_14091d1b0
#pragma pop_macro("DISPATCH_TABLE_145A5CF48")

// @f4 0x14091d1d0
#pragma push_macro("DISPATCH_TABLE_145A5CF48")
namespace f4m_14091d1d0 {
#ifndef DISPATCH_TABLE_145A5CF48
#define DISPATCH_TABLE_145A5CF48
struct DispatchKey { unsigned short id; unsigned char kind; };
typedef void (*DispatchHandler)(void*, const DispatchKey*, void*, void*);
struct DispatchEntry { DispatchHandler handlers[8]; };
extern DispatchEntry* DAT_145a5cf48;
#endif

void FUN_14091d1d0(void* context, const DispatchKey* key, void* input, void* output)
{
    DAT_145a5cf48[key->kind].handlers[4](context, key, input, output);
}
}   // namespace f4m_14091d1d0
#pragma pop_macro("DISPATCH_TABLE_145A5CF48")

// @f4 0x14091d1f0
#pragma push_macro("DISPATCH_TABLE_145A5CF48")
namespace f4m_14091d1f0 {
#ifndef DISPATCH_TABLE_145A5CF48
#define DISPATCH_TABLE_145A5CF48
struct DispatchKey { unsigned short id; unsigned char kind; };
typedef void (*DispatchHandler)(void*, const DispatchKey*, void*, void*);
struct DispatchEntry { DispatchHandler handlers[8]; };
extern DispatchEntry* DAT_145a5cf48;
#endif

void FUN_14091d1f0(void* context, const DispatchKey* key, void* input, void* output)
{
    DAT_145a5cf48[key->kind].handlers[4](context, key, input, output);
}
}   // namespace f4m_14091d1f0
#pragma pop_macro("DISPATCH_TABLE_145A5CF48")

// @f4 0x14091d210
#pragma push_macro("DISPATCH_TABLE_145A5CF48")
namespace f4m_14091d210 {
#ifndef DISPATCH_TABLE_145A5CF48
#define DISPATCH_TABLE_145A5CF48
struct DispatchKey { unsigned short id; unsigned char kind; };
typedef void (*DispatchHandler)(void*, const DispatchKey*, void*, void*);
struct DispatchEntry { DispatchHandler handlers[8]; };
extern DispatchEntry* DAT_145a5cf48;
#endif

void FUN_14091d210(void* context, const DispatchKey* key, void* input, void* output)
{
    DAT_145a5cf48[key->kind].handlers[4](context, key, input, output);
}
}   // namespace f4m_14091d210
#pragma pop_macro("DISPATCH_TABLE_145A5CF48")

// @f4 0x14091d230
#pragma push_macro("DISPATCH_TABLE_145A5CF48")
namespace f4m_14091d230 {
#ifndef DISPATCH_TABLE_145A5CF48
#define DISPATCH_TABLE_145A5CF48
struct DispatchKey { unsigned short id; unsigned char kind; };
typedef void (*DispatchHandler)(void*, const DispatchKey*, void*, void*);
struct DispatchEntry { DispatchHandler handlers[8]; };
extern DispatchEntry* DAT_145a5cf48;
#endif

void FUN_14091d230(void* context, const DispatchKey* key, void* input, void* output)
{
    DAT_145a5cf48[key->kind].handlers[4](context, key, input, output);
}
}   // namespace f4m_14091d230
#pragma pop_macro("DISPATCH_TABLE_145A5CF48")

// @f4 0x14091d250
#pragma push_macro("DISPATCH_TABLE_145A5CF48")
namespace f4m_14091d250 {
#ifndef DISPATCH_TABLE_145A5CF48
#define DISPATCH_TABLE_145A5CF48
struct DispatchKey { unsigned short id; unsigned char kind; };
typedef void (*DispatchHandler)(void*, const DispatchKey*, void*, void*);
struct DispatchEntry { DispatchHandler handlers[8]; };
extern DispatchEntry* DAT_145a5cf48;
#endif

void FUN_14091d250(void* context, const DispatchKey* key, void* input, void* output)
{
    DAT_145a5cf48[key->kind].handlers[4](context, key, input, output);
}
}   // namespace f4m_14091d250
#pragma pop_macro("DISPATCH_TABLE_145A5CF48")

// @f4 0x14091d270
#pragma push_macro("DISPATCH_TABLE_145A5CF48")
namespace f4m_14091d270 {
#ifndef DISPATCH_TABLE_145A5CF48
#define DISPATCH_TABLE_145A5CF48
struct DispatchKey { unsigned short id; unsigned char kind; };
typedef void (*DispatchHandler)(void*, const DispatchKey*, void*, void*);
struct DispatchEntry { DispatchHandler handlers[8]; };
extern DispatchEntry* DAT_145a5cf48;
#endif

void FUN_14091d270(void* context, const DispatchKey* key, void* input, void* output)
{
    DAT_145a5cf48[key->kind].handlers[4](context, key, input, output);
}
}   // namespace f4m_14091d270
#pragma pop_macro("DISPATCH_TABLE_145A5CF48")

// @f4 0x14091d290
#pragma push_macro("DISPATCH_TABLE_145A5CF48")
namespace f4m_14091d290 {
#ifndef DISPATCH_TABLE_145A5CF48
#define DISPATCH_TABLE_145A5CF48
struct DispatchKey { unsigned short id; unsigned char kind; };
typedef void (*DispatchHandler)(void*, const DispatchKey*, void*, void*);
struct DispatchEntry { DispatchHandler handlers[8]; };
extern DispatchEntry* DAT_145a5cf48;
#endif

void FUN_14091d290(void* context, const DispatchKey* key, void* input, void* output)
{
    DAT_145a5cf48[key->kind].handlers[4](context, key, input, output);
}
}   // namespace f4m_14091d290
#pragma pop_macro("DISPATCH_TABLE_145A5CF48")

// @f4 0x14091d2b0
namespace f4m_14091d2b0 {
namespace CombatMathUtilities {
class Shape;
class AABB;

class Line
{
public:
    NiPoint3 origin;
    NiPoint3 direction;
};

class LineSegment : public Line
{
public:
    float lengthSquared;
};
}

// Clips the range of a line, given as fractions of its direction, to a box; false when nothing is left.
bool FUN_1408cb6d0(const CombatMathUtilities::Line& line, const CombatMathUtilities::AABB& box, float& entry, float& exit);

namespace CombatMathUtilities {

// A combat collision shape: a small header followed by the data of the concrete shape.
class Shape
{
public:
    uint16_t identifier;
    uint8_t type;    // index into the table of shape functions
    int8_t flags;
};

class AABB : public Shape
{
public:
    NiPoint3 minimum;
    NiPoint3 maximum;
};

template <class ShapeT>
bool CalculateIntersection(const LineSegment& segment, const Shape& shape, float& entry, float& exit);

// src: reasoned name (the shape table's line segment entry of AABB; for HalfSpace the table holds CalculateIntersection)
template <>
bool CalculateIntersection<AABB>(const LineSegment& segment, const Shape& shape, float& entry, float& exit)
{
    entry = 0.0f;
    exit = 1.0f;
    return FUN_1408cb6d0(segment, static_cast<const AABB&>(shape), entry, exit);
}

}
}   // namespace f4m_14091d2b0

// @f4 0x14091d2d0
namespace f4m_14091d2d0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_1408c7c10();

void FUN_14091d2d0(void)
{
    FUN_1408c7c10();
    return;
}
}   // namespace f4m_14091d2d0

// @f4 0x14091d2e0
#pragma push_macro("DISPATCH_TABLE_145A5CF48")
namespace f4m_14091d2e0 {
#ifndef DISPATCH_TABLE_145A5CF48
#define DISPATCH_TABLE_145A5CF48
struct DispatchKey { unsigned short id; unsigned char kind; };
typedef void (*DispatchHandler)(void*, const DispatchKey*, void*, void*);
struct DispatchEntry { DispatchHandler handlers[8]; };
extern DispatchEntry* DAT_145a5cf48;
#endif

void FUN_14091d2e0(void* context, const DispatchKey* key, void* input, void* output)
{
    DAT_145a5cf48[key->kind].handlers[4](context, key, input, output);
}
}   // namespace f4m_14091d2e0
#pragma pop_macro("DISPATCH_TABLE_145A5CF48")

// @f4 0x14091d300
#pragma push_macro("DISPATCH_TABLE_145A5CF48")
namespace f4m_14091d300 {
#ifndef DISPATCH_TABLE_145A5CF48
#define DISPATCH_TABLE_145A5CF48
struct DispatchKey { unsigned short id; unsigned char kind; };
typedef void (*DispatchHandler)(void*, const DispatchKey*, void*, void*);
struct DispatchEntry { DispatchHandler handlers[8]; };
extern DispatchEntry* DAT_145a5cf48;
#endif

void FUN_14091d300(void* context, const DispatchKey* key, void* input, void* output)
{
    DAT_145a5cf48[key->kind].handlers[4](context, key, input, output);
}
}   // namespace f4m_14091d300
#pragma pop_macro("DISPATCH_TABLE_145A5CF48")

// @f4 0x14091d320
namespace f4m_14091d320 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_1408c7fb0();

void FUN_14091d320(void)
{
    FUN_1408c7fb0();
    return;
}
}   // namespace f4m_14091d320

// @f4 0x14091d330
#pragma push_macro("DISPATCH_TABLE_145A5CF48")
namespace f4m_14091d330 {
#ifndef DISPATCH_TABLE_145A5CF48
#define DISPATCH_TABLE_145A5CF48
struct DispatchKey { unsigned short id; unsigned char kind; };
typedef void (*DispatchHandler)(void*, const DispatchKey*, void*, void*);
struct DispatchEntry { DispatchHandler handlers[8]; };
extern DispatchEntry* DAT_145a5cf48;
#endif

void FUN_14091d330(void* context, const DispatchKey* key, void* input, void* output)
{
    DAT_145a5cf48[key->kind].handlers[4](context, key, input, output);
}
}   // namespace f4m_14091d330
#pragma pop_macro("DISPATCH_TABLE_145A5CF48")

// @f4 0x14091d350
namespace f4m_14091d350 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_1408c7790();

void FUN_14091d350(void)
{
    FUN_1408c7790();
    return;
}
}   // namespace f4m_14091d350

// @f4 0x14091d360
namespace f4m_14091d360 {
struct SupportVector {
  float x, y, z;

  SupportVector(float x, float y, float z) : x(x), y(y), z(z) {}
  float dot(const SupportVector &v) const {
    const float projectedX = x * v.x;
    return projectedX + y * v.y + z * v.z;
  }
  SupportVector operator-() const { return SupportVector(-x, -y, -z); }
  SupportVector &operator+=(const SupportVector &v) {
    x += v.x;
    y += v.y;
    z += v.z;
    return *this;
  }
  SupportVector operator-(const SupportVector &v) const {
    return SupportVector(x - v.x, y - v.y, z - v.z);
  }
};

struct SweptBox {
  unsigned shapeData[2];
  SupportVector minimum, maximum, sweep;
};
struct SweptBoundsPair {
  unsigned shapeType;
  SweptBox box;
  SupportVector sweep;
};
extern SupportVector FUN_1409382c0(const SweptBox &, const SupportVector &);

struct SweptBounds {
  SupportVector normal, minimum, maximum, edge[2];
};

SupportVector FUN_14091d360(const SweptBoundsPair &swept,
                            const SweptBounds &bounds,
                            const SupportVector &direction) {
  SupportVector left = FUN_1409382c0(swept.box, direction);
  if (swept.sweep.dot(direction) > 0.0f)
    left += swept.sweep;

  const SupportVector opposite = -direction;
  SupportVector right(opposite.x > 0.0f ? bounds.maximum.x : bounds.minimum.x,
                      opposite.y > 0.0f ? bounds.maximum.y : bounds.minimum.y,
                      opposite.z > 0.0f ? bounds.maximum.z : bounds.minimum.z);

  for (unsigned i = 0; i < 2; ++i) {
    const SupportVector &edge = bounds.edge[i];
    const float projectedY = opposite.y * edge.y;
    if (opposite.x * edge.x + projectedY + opposite.z * edge.z > 0.0f)
      right += edge;
  }

  return left - right;
}
}   // namespace f4m_14091d360

// @f4 0x14091d5a0
namespace f4m_14091d5a0 {
struct Point {
  float x, y, z;
  Point() {}
  Point(float a, float b, float c) : x(a), y(b), z(c) {}
  Point(const Point &v) : x(v.x), y(v.y), z(v.z) {}
  float dot(const Point &rhs) const {
    return x * rhs.x + y * rhs.y + z * rhs.z;
  }
  Point operator-(const Point &rhs) const {
    return Point(x - rhs.x, y - rhs.y, z - rhs.z);
  }
  Point &operator+=(const Point &rhs) {
    x += rhs.x;
    y += rhs.y;
    z += rhs.z;
    return *this;
  }
};

struct SweptBox {
  unsigned shapeData[2];
  Point minimum, maximum, sweep;
};
struct SweptBoundsPair {
  unsigned shapeType;
  SweptBox box;
  Point sweep;
};
extern Point FUN_1409382c0(const SweptBox &, const Point &);

struct BoxAxis {
  float x, y, z;
  float w;
  operator Point() const { return Point(x, y, z); }
};
struct __declspec(align(16)) OrientedBox {
  BoxAxis origin;
  BoxAxis axes[3];
  Point center;
  float extents[3];
};

struct SweptOrientedBox {
  BoxAxis bounds[2];
  OrientedBox box;
  struct __declspec(align(16)) Edge {
    Point value;
  };
  Edge edges[2];
};

extern Point FUN_1408cbc50(const OrientedBox &box, const Point &direction);

// src: support routines for the two component shapes and their directed edges
Point FUN_14091d5a0(const SweptBoundsPair &swept,
                                       const SweptOrientedBox &other,
                                       const Point &direction) {
  Point first;
  {
    Point supportPoint = FUN_1409382c0(swept.box, direction);
    if (swept.sweep.dot(direction) > 0.0f)
      supportPoint += swept.sweep;
    first = supportPoint;
  }
  Point opposite(-direction.x, -direction.y, -direction.z);
  Point second;
  {
    Point supportPoint = FUN_1408cbc50(other.box, Point(opposite));
    for (unsigned i = 0; i < 2; ++i) {
      const Point &edge = other.edges[i].value;
      if (edge.dot(opposite) > 0.0f)
        supportPoint += edge;
    }
    second = supportPoint;
  }
  return first - second;
}
}   // namespace f4m_14091d5a0

// @f4 0x14091d7b0
namespace f4m_14091d7b0 {
struct _14091d7b0_Vec3 {
    float x, y, z;
};

struct _14091d7b0_A {
    uint8_t pad00[0x4];
    uint8_t inner[0x2c];
    _14091d7b0_Vec3 v1;
};

struct _14091d7b0_B {
    uint8_t pad00[0x8];
    uint8_t inner[0x24];
    _14091d7b0_Vec3 v1;
    _14091d7b0_Vec3 v2;
};

extern "C" {
void FUN_1409382c0(_14091d7b0_Vec3* out, void* obj, const _14091d7b0_Vec3* dir);
void FUN_1408cb860(_14091d7b0_Vec3* out, void* obj, const _14091d7b0_Vec3* dir);
}

static inline _14091d7b0_Vec3 _14091d7b0_SupA(void* inner, const _14091d7b0_Vec3& v, const _14091d7b0_Vec3& dir) {
    _14091d7b0_Vec3 s;
    FUN_1409382c0(&s, inner, &dir);
    if (v.x * dir.x + v.y * dir.y + v.z * dir.z > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

static __forceinline _14091d7b0_Vec3 _14091d7b0_SupB(void* inner, const _14091d7b0_Vec3& v1, const _14091d7b0_Vec3& v2, float dx, float dy, float dz) {
    _14091d7b0_Vec3 d = { dx, dy, dz };
    _14091d7b0_Vec3 s;
    FUN_1408cb860(&s, inner, &d);
    float d1 = v1.y * dy;
    d1 += v1.x * dx;
    d1 += v1.z * dz;
    if (d1 > 0.0f) {
        s.x += v1.x;
        s.y += v1.y;
        s.z += v1.z;
    }
    float d2 = v2.y * dy;
    d2 += v2.x * dx;
    d2 += v2.z * dz;
    if (d2 > 0.0f) {
        s.x += v2.x;
        s.y += v2.y;
        s.z += v2.z;
    }
    return s;
}

// Returns support vertex difference between nested translated bounding volumes.
// src: reasoned name
_14091d7b0_Vec3* GetNestedSupportDiff_14091d7b0(_14091d7b0_Vec3* out, _14091d7b0_A* a, _14091d7b0_B* b, const _14091d7b0_Vec3* dir) {
    _14091d7b0_Vec3 sA = _14091d7b0_SupA(a->inner, a->v1, *dir);
    float nx = -dir->x;
    float ny = -dir->y;
    float nz = -dir->z;
    _14091d7b0_Vec3 sB = _14091d7b0_SupB(b->inner, b->v1, b->v2, nx, ny, nz);
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace f4m_14091d7b0

// @f4 0x14091d9a0
namespace f4m_14091d9a0 {
struct _14091d9a0_Vec3 {
    float x, y, z;
};

struct _14091d9a0_A {
    uint8_t pad00[0x4];
    uint8_t inner[0x2c];
    _14091d9a0_Vec3 v1;
};

struct _14091d9a0_B {
    uint8_t pad00[0x8];
    uint8_t inner[0x28];
    _14091d9a0_Vec3 v1;
    _14091d9a0_Vec3 v2;
};

extern "C" {
void FUN_1409382c0(_14091d9a0_Vec3* out, void* obj, const _14091d9a0_Vec3* dir);
void FUN_1408cb980(_14091d9a0_Vec3* out, void* obj, const _14091d9a0_Vec3* dir);
}

static inline _14091d9a0_Vec3 _14091d9a0_SupA(void* inner, const _14091d9a0_Vec3& v, const _14091d9a0_Vec3& dir) {
    _14091d9a0_Vec3 s;
    FUN_1409382c0(&s, inner, &dir);
    if (v.x * dir.x + v.y * dir.y + v.z * dir.z > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

static __forceinline _14091d9a0_Vec3 _14091d9a0_SupB(void* inner, const _14091d9a0_Vec3& v1, const _14091d9a0_Vec3& v2, float dx, float dy, float dz) {
    _14091d9a0_Vec3 d = { dx, dy, dz };
    _14091d9a0_Vec3 s;
    FUN_1408cb980(&s, inner, &d);
    float d1 = v1.y * dy;
    d1 += v1.x * dx;
    d1 += v1.z * dz;
    if (d1 > 0.0f) {
        s.x += v1.x;
        s.y += v1.y;
        s.z += v1.z;
    }
    float d2 = v2.y * dy;
    d2 += v2.x * dx;
    d2 += v2.z * dz;
    if (d2 > 0.0f) {
        s.x += v2.x;
        s.y += v2.y;
        s.z += v2.z;
    }
    return s;
}

// Returns support vertex difference between nested translated bounding volumes.
// src: reasoned name
_14091d9a0_Vec3* GetNestedSupportDiff_14091d9a0(_14091d9a0_Vec3* out, _14091d9a0_A* a, _14091d9a0_B* b, const _14091d9a0_Vec3* dir) {
    _14091d9a0_Vec3 sA = _14091d9a0_SupA(a->inner, a->v1, *dir);
    float nx = -dir->x;
    float ny = -dir->y;
    float nz = -dir->z;
    _14091d9a0_Vec3 sB = _14091d9a0_SupB(b->inner, b->v1, b->v2, nx, ny, nz);
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace f4m_14091d9a0

// @f4 0x14091db90
namespace f4m_14091db90 {
struct _14091db90_Vec3 {
    float x, y, z;
};

struct _14091db90_A {
    uint8_t pad00[0x4];
    uint8_t inner[0x2c];
    _14091db90_Vec3 v1;
};

struct _14091db90_B {
    uint8_t pad00[0x8];
    uint8_t inner[0x20];
    _14091db90_Vec3 v1;
    _14091db90_Vec3 v2;
};

extern "C" {
void FUN_1409382c0(_14091db90_Vec3* out, void* obj, const _14091db90_Vec3* dir);
void FUN_1408cbe90(_14091db90_Vec3* out, void* obj, const _14091db90_Vec3* dir);
}

static inline _14091db90_Vec3 _14091db90_SupA(void* inner, const _14091db90_Vec3& v, const _14091db90_Vec3& dir) {
    _14091db90_Vec3 s;
    FUN_1409382c0(&s, inner, &dir);
    if (v.x * dir.x + v.y * dir.y + v.z * dir.z > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

static __forceinline _14091db90_Vec3 _14091db90_SupB(void* inner, const _14091db90_Vec3& v1, const _14091db90_Vec3& v2, float dx, float dy, float dz) {
    _14091db90_Vec3 d = { dx, dy, dz };
    _14091db90_Vec3 s;
    FUN_1408cbe90(&s, inner, &d);
    float d1 = v1.y * dy;
    d1 += v1.x * dx;
    d1 += v1.z * dz;
    if (d1 > 0.0f) {
        s.x += v1.x;
        s.y += v1.y;
        s.z += v1.z;
    }
    float d2 = v2.y * dy;
    d2 += v2.x * dx;
    d2 += v2.z * dz;
    if (d2 > 0.0f) {
        s.x += v2.x;
        s.y += v2.y;
        s.z += v2.z;
    }
    return s;
}

// Returns support vertex difference between nested translated bounding volumes.
// src: reasoned name
_14091db90_Vec3* GetNestedSupportDiff_14091db90(_14091db90_Vec3* out, _14091db90_A* a, _14091db90_B* b, const _14091db90_Vec3* dir) {
    _14091db90_Vec3 sA = _14091db90_SupA(a->inner, a->v1, *dir);
    float nx = -dir->x;
    float ny = -dir->y;
    float nz = -dir->z;
    _14091db90_Vec3 sB = _14091db90_SupB(b->inner, b->v1, b->v2, nx, ny, nz);
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace f4m_14091db90

// @f4 0x14091dd80
namespace f4m_14091dd80 {
struct _14091dd80_Vec3 {
    float x, y, z;
};

struct _14091dd80_A {
    uint8_t pad00[0x4];
    uint8_t inner[0x2c];
    _14091dd80_Vec3 v1;
};

struct _14091dd80_B {
    uint8_t pad00[0xc];
    _14091dd80_Vec3 c0c;
    _14091dd80_Vec3 v1;
    _14091dd80_Vec3 v2;
};

extern "C" void FUN_1409382c0(_14091dd80_Vec3* out, void* obj, const _14091dd80_Vec3* dir);

static inline _14091dd80_Vec3 _14091dd80_SupA(void* inner, const _14091dd80_Vec3& v, const _14091dd80_Vec3& dir) {
    _14091dd80_Vec3 s;
    FUN_1409382c0(&s, inner, &dir);
    float d = v.x * dir.x;
    d += v.y * dir.y;
    d += v.z * dir.z;
    if (d > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

static __forceinline _14091dd80_Vec3 _14091dd80_SupB(const _14091dd80_B* b, float dx, float dy, float dz) {
    _14091dd80_Vec3 s = b->c0c;
    float d1 = b->v1.y * dy;
    d1 += b->v1.x * dx;
    d1 += b->v1.z * dz;
    if (d1 > 0.0f) {
        s.x += b->v1.x;
        s.y += b->v1.y;
        s.z += b->v1.z;
    }
    float d2 = b->v2.y * dy;
    d2 += b->v2.x * dx;
    d2 += b->v2.z * dz;
    if (d2 > 0.0f) {
        s.x += b->v2.x;
        s.y += b->v2.y;
        s.z += b->v2.z;
    }
    return s;
}

// Returns support vertex difference between translated shape A and two-extent box B.
// src: reasoned name
_14091dd80_Vec3* SupportDiff_14091dd80(_14091dd80_Vec3* out, _14091dd80_A* a, const _14091dd80_B* b, const _14091dd80_Vec3* dir) {
    _14091dd80_Vec3 sA = _14091dd80_SupA(a->inner, a->v1, *dir);
    float nx = -dir->x;
    float ny = -dir->y;
    float nz = -dir->z;
    _14091dd80_Vec3 sB = _14091dd80_SupB(b, nx, ny, nz);
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace f4m_14091dd80
