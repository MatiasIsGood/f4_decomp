// src/f4staging/f4blk_141cd0000_f_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <math.h>
#include <string.h>

// @f4 0x141cdf350
namespace f4m_141cdf350 {
struct NiPoint3 {
  float x, y, z;

  NiPoint3() {}
  NiPoint3(float px, float py, float pz) : x(px), y(py), z(pz) {}
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  NiPoint3 operator+(const NiPoint3 &p) const {
    return NiPoint3(x + p.x, y + p.y, z + p.z);
  }
  NiPoint3 operator-(const NiPoint3 &p) const {
    return NiPoint3(x - p.x, y - p.y, z - p.z);
  }
  NiPoint3 operator*(float f) const { return NiPoint3(x * f, y * f, z * f); }
  NiPoint3 cross(const NiPoint3 &p) const {
    return NiPoint3(y * p.z - z * p.y, z * p.x - x * p.z, x * p.y - y * p.x);
  }
  void normalize() {
    float length = sqrtf(x * x + y * y + z * z);
    if (length > 1.0e-6f)
      *this = *this * (1.0f / length);
    else
      *this = NiPoint3(0, 0, 0);
  }
};

struct NiPoint2 {
  float u, v;
  NiPoint2() {}
  NiPoint2(float x, float y) : u(x), v(y) {}
};

struct NiColorA {
  float r, g, b, a;
  NiColorA() : r(0), g(0), b(0), a(0) {}
};

extern const unsigned short DAT_142e327d0[36];

struct BSTriShape;
struct NiProperty;
struct NiPropertyMethods {
  void *destructor;
  void (*deleteThis)(NiProperty *);
  void *inherited[40];
  void (*attach)(NiProperty *, BSTriShape *);
};
struct NiProperty {
  const NiPropertyMethods *methods;
  long refCount;
};
struct BSEffectShaderProperty : NiProperty {};

struct NiPropertyPtr {
  NiProperty *value;

  NiPropertyPtr &operator=(NiProperty *next) {
    NiProperty *old = value;
    if (old != next) {
      if (next)
        _InterlockedIncrement(&next->refCount);
      value = next;
      if (old && _InterlockedDecrement(&old->refCount) == 0)
        old->methods->deleteThis(old);
    }
    return *this;
  }
};
struct BSTriShape {
  char geometryData[0x130];
  NiPropertyPtr properties[2];
};

struct BSShaderResourceManager;
struct BSShaderResourceManagerMethods {
  void *destructor;
  void *createMesh;
  BSTriShape *(*createShape)(BSShaderResourceManager *, unsigned, unsigned,
                             const NiPoint3 *, const NiPoint2 *,
                             const NiColorA *, unsigned short *);
  void *inherited[39];
  BSEffectShaderProperty *(*createEffectProperty)(BSShaderResourceManager *,
                                                  bool, bool);
};
struct BSShaderResourceManager {
  const BSShaderResourceManagerMethods *methods;
};
extern BSShaderResourceManager *DAT_145c08f08;

struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager *, int *);
extern void *FUN_141b0efd0(MemoryManager *, size_t, size_t, bool);

BSTriShape *FUN_141cdf350(const NiPoint3 &end, const NiPoint3 &start,
                          float left, float right, float top, float bottom,
                          const NiColorA *endColor,
                          const NiColorA *startColor) {
  const NiPoint3 up(0, 0, 1);
  NiPoint3 side = (end - start).cross(up);
  side.z = 0;
  side.normalize();
  NiPoint3 leftOffset = side * left;
  NiPoint3 rightOffset = side * -right;
  const float lowerHeight = -bottom;
  NiPoint3 vertices[8];
  const NiPoint3 upperStartRightBase = start + rightOffset;
  vertices[0] = NiPoint3(upperStartRightBase.x, upperStartRightBase.y,
                         upperStartRightBase.z + top);
  const NiPoint3 upperStartLeftBase = start + leftOffset;
  vertices[1] = NiPoint3(upperStartLeftBase.x, upperStartLeftBase.y,
                         upperStartLeftBase.z + top);
  const NiPoint3 lowerStartRightBase = start + rightOffset;
  vertices[2] = NiPoint3(lowerStartRightBase.x, lowerStartRightBase.y,
                         lowerStartRightBase.z + lowerHeight);
  const NiPoint3 lowerStartLeftBase = start + leftOffset;
  vertices[3] = NiPoint3(lowerStartLeftBase.x, lowerStartLeftBase.y,
                         lowerStartLeftBase.z + lowerHeight);
  const NiPoint3 upperEndRightBase = end + rightOffset;
  vertices[4] = NiPoint3(upperEndRightBase.x, upperEndRightBase.y,
                         upperEndRightBase.z + top);
  const NiPoint3 upperEndLeftBase = end + leftOffset;
  vertices[5] = NiPoint3(upperEndLeftBase.x, upperEndLeftBase.y,
                         upperEndLeftBase.z + top);
  const NiPoint3 lowerEndRightBase = end + rightOffset;
  vertices[6] = NiPoint3(lowerEndRightBase.x, lowerEndRightBase.y,
                         lowerEndRightBase.z + lowerHeight);
  const NiPoint3 lowerEndLeftBase = end + leftOffset;
  vertices[7] = NiPoint3(lowerEndLeftBase.x, lowerEndLeftBase.y,
                         lowerEndLeftBase.z + lowerHeight);
  NiPoint2 uv[8];
  uv[0] = NiPoint2(0, 0);
  uv[1] = NiPoint2(0, 1);
  uv[2] = NiPoint2(1, 1);
  uv[3] = NiPoint2(1, 0);
  uv[4] = NiPoint2(1, 0);
  uv[5] = NiPoint2(1, 1);
  uv[6] = NiPoint2(0, 1);
  uv[7] = NiPoint2(0, 0);
  NiColorA colors[8];
  if (endColor || startColor) {
    if (endColor && !startColor)
      startColor = endColor;
    else if (!endColor && startColor)
      endColor = startColor;
    for (int i = 0; i < 4; ++i)
      colors[i] = *startColor;
    for (int i = 4; i < 8; ++i)
      colors[i] = *endColor;
  }

  if (DAT_1438cce00 != 2)
    FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
  unsigned short *indices = static_cast<unsigned short *>(
      FUN_141b0efd0(&DAT_1438cc980, sizeof(DAT_142e327d0), 0, false));
  memcpy(indices, DAT_142e327d0, sizeof(DAT_142e327d0));
  BSTriShape *mesh = DAT_145c08f08->methods->createShape(
      DAT_145c08f08, 12, 8, vertices, uv, endColor || startColor ? colors : 0,
      indices);
  BSEffectShaderProperty *property =
      DAT_145c08f08->methods->createEffectProperty(DAT_145c08f08, false, false);
  if (property)
    property->methods->attach(property, mesh);
  mesh->properties[1] = property;
  return mesh;
}
}   // namespace f4m_141cdf350
