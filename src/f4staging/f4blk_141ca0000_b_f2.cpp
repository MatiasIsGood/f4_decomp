// src/f4staging/f4blk_141ca0000_b_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <math.h>
#include <xmmintrin.h>

// @f4 0x141cabb20
namespace f4m_141cabb20 {
// src: reasoned. Component-wise equality of two points (the engine's NiPoint3 comparison, inlined).
inline bool SamePoint(const NiPoint3& a, const NiPoint3& b)
{
    return a.x == b.x && a.y == b.y && a.z == b.z;
}

// src: RTTI (.?AVBSMultiBoundAABB@@); compared fields from this function
class BSMultiBoundAABB {
public:
    virtual ~BSMultiBoundAABB();

    uint32_t unk8;
    uint32_t unkC;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1C;
    NiPoint3 center;  // 20
    uint32_t unk2C;
    NiPoint3 halfExtent;  // 30
};

bool FUN_141cc2c00(BSMultiBoundAABB* bound, BSMultiBoundAABB* other);  // the base IsEqual

// src: modding community (NiObject::IsEqual, slot 31, overridden by BSMultiBoundAABB) and RTTI. Equal when the base part is
// equal and the bound's geometry matches.
bool IsEqual(BSMultiBoundAABB* bound, BSMultiBoundAABB* other)
{
    bool equal = FUN_141cc2c00(bound, other);
    if (equal) {
        equal = SamePoint(bound->center, other->center);
        equal &= SamePoint(bound->halfExtent, other->halfExtent);
    }
    return equal;
}
}   // namespace f4m_141cabb20

// @f4 0x141cabe70
namespace f4m_141cabe70 {
struct Point3 {
  float x, y, z;
  Point3() {}
  Point3(float a, float b, float c) : x(a), y(b), z(c) {}
  Point3 operator-(const Point3 &v) const {
    return Point3(x - v.x, y - v.y, z - v.z);
  }
};
extern const Point3 DAT_145c08da0;
struct __declspec(align(16)) BoundVector {
  float x, y, z, w;
  __m128 packed() const { return _mm_load_ps(&x); }
};
struct NiBound {
  Point3 center;
  union {
    float radius;
    int radiusBits;
  };
  NiBound()
      : center(DAT_145c08da0.x, DAT_145c08da0.y, DAT_145c08da0.z),
        radiusBits(0) {}
};
struct BSMultiBoundShape;
struct ShapeMethods {
  void *objectMethods[40];
  unsigned (*type)(const BSMultiBoundShape *);
  void *geometryMethods[2];
  int (*classifySphere)(const BSMultiBoundShape *, const NiBound &);
  void *boundMethods[2];
  void (*getSphere)(const BSMultiBoundShape *, NiBound &);
};
struct BSMultiBoundShape {
  ShapeMethods *methods;
  char shapeState[0x18];
  BoundVector center;
  BoundVector extents;
  void FUN_141cacc90(Point3 *corners) const;
};
struct BSMultiBound {
  char boundState[0x18];
  BSMultiBoundShape *shape;
};
struct BSMultiBoundAABB : BSMultiBoundShape {
  bool containsPoint(const Point3 &point) const {
    Point3 delta = point - Point3(center.x, center.y, center.z);
    return !(fabsf(delta.x) - extents.x > 0.01f ||
             fabsf(delta.y) - extents.y > 0.01f ||
             fabsf(delta.z) - extents.z > 0.01f);
  }
  // src: RTTI, axis-aligned bound shape virtual method.
  int FUN_141cabe70(const BSMultiBound &bound) const;
};
int BSMultiBoundAABB::FUN_141cabe70(const BSMultiBound &bound) const {
  unsigned type = bound.shape->methods->type(bound.shape);
  if (type == 2) {
    const BSMultiBoundShape *other = bound.shape;
    Point3 middle(other->center.x, other->center.y, other->center.z);
    if (!containsPoint(middle))
      return 0;
    Point3 corners[8];
    other->FUN_141cacc90(corners);
    for (int i = 0; i < 8; ++i)
      if (!containsPoint(corners[i]))
        return 0;
    return 2;
  }
  if (type == 1) {
    const BSMultiBoundShape *other = bound.shape;
    __m128 delta = _mm_sub_ps(center.packed(), other->center.packed());
    float dx = fabsf(_mm_cvtss_f32(delta)) - extents.x;
    float dy =
        fabsf(_mm_cvtss_f32(_mm_shuffle_ps(delta, delta, 0x55))) - extents.y;
    float dz =
        fabsf(_mm_cvtss_f32(_mm_shuffle_ps(delta, delta, 0xaa))) - extents.z;
    if (dx > other->extents.x || dy > other->extents.y || dz > other->extents.z)
      return 0;
    if (dx > -other->extents.x || dy > -other->extents.y ||
        dz > -other->extents.z)
      return 1;
    return 2;
  }
  if (type == 3) {
    const BSMultiBoundShape *other = bound.shape;
    NiBound sphere;
    other->methods->getSphere(other, sphere);
    return methods->classifySphere(this, sphere);
  }
  return 0;
}
}   // namespace f4m_141cabe70
