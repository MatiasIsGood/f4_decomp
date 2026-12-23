// src/f4staging/f4blk_141bb0000_8_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x141bb8ae0
namespace f4m_141bb8ae0 {
struct NiPoint3 {
  float x, y, z;

  NiPoint3() {}
  NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  NiPoint3 operator-(const NiPoint3 &p) const {
    return NiPoint3(x - p.x, y - p.y, z - p.z);
  }
  NiPoint3 operator*(float f) const { return NiPoint3(x * f, y * f, z * f); }
  float squaredLength() const { return x * x + y * y + z * z; }
  float dot(const NiPoint3 &p) const {
    float sum = y * p.y;
    sum += x * p.x;
    return sum + z * p.z;
  }
  void normalize() {
    float length = sqrtf(squaredLength());
    if (length > 1e-6f) {
      float scale = 1.0f / length;
      x *= scale;
      y *= scale;
      z *= scale;
    } else
      *this = NiPoint3(0, 0, 0);
  }
  NiPoint3 FUN_1400ddc30(const NiPoint3 &) const;
};

struct NiMatrix3 {
  __declspec(align(16)) float entry[3][4];
  void FUN_14027f2b0(float angle, float x, float y, float z);
  NiPoint3 transform(const NiPoint3 &p) const {
    return NiPoint3(p.x * entry[0][0] + p.y * entry[1][0] + p.z * entry[2][0],
                    p.x * entry[0][1] + p.y * entry[1][1] + p.z * entry[2][1],
                    p.x * entry[0][2] + p.y * entry[1][2] + p.z * entry[2][2]);
  }
};

struct CameraPose {
  char sceneObject[0x70];
  struct Axis {
    NiPoint3 value;
    float alignment;
  } axes[3];
  NiPoint3 position;
  NiPoint3 getAxis(int i) const { return axes[i].value; }
};

struct NiBillboardNode {
  bool FUN_141bb8ae0(const CameraPose &camera, const NiPoint3 &position,
                     NiPoint3 &direction, NiPoint3 &up, NiPoint3 &right) const;
};

bool NiBillboardNode::FUN_141bb8ae0(const CameraPose &camera,
                                    const NiPoint3 &position,
                                    NiPoint3 &direction, NiPoint3 &up,
                                    NiPoint3 &right) const {
  NiPoint3 line = camera.position - position;
  if (line.squaredLength() < 0.001f)
    return false;
  line.normalize();
  const NiPoint3 facing = line;
  direction = camera.getAxis(0) * -1.0f;
  up = camera.getAxis(1);
  right = camera.getAxis(2);
  float cosine = line.dot(direction);
  if (cosine < 0.999999f) {
    float angle =
        cosine > -1.0f ? (cosine < 1.0f ? acosf(cosine) : 0.0f) : 3.14159265f;
    NiPoint3 axis = line.FUN_1400ddc30(direction);
    NiMatrix3 rotation;
    rotation.FUN_14027f2b0(angle, axis.x, axis.y, axis.z);
    direction = facing;
    up = rotation.transform(up);
    right = rotation.transform(right);
  }
  return true;
}
}   // namespace f4m_141bb8ae0
