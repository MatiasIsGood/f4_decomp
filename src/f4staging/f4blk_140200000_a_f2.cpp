// src/f4staging/f4blk_140200000_a_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x14020a0a0
namespace f4m_14020a0a0 {
struct NiPoint3 {
  float x, y, z;

  NiPoint3() {}
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3 FUN_1400ddc30(const NiPoint3 &other) const;
  NiPoint3 operator+(const NiPoint3 &other) const {
    return NiPoint3(x + other.x, y + other.y, z + other.z);
  }
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  float Dot(const NiPoint3 &other) const {
    return x * other.x + y * other.y + z * other.z;
  }
  NiPoint3 Cross(const NiPoint3 &v) const {
    return NiPoint3(y * v.z - z * v.y, z * v.x - x * v.z, x * v.y - y * v.x);
  }

  NiPoint3 operator*(float scale) const {
    return NiPoint3(x * scale, y * scale, z * scale);
  }
  NiPoint3 UnitCross(const NiPoint3 &other) const {
    NiPoint3 normal = Cross(other);
    float length = sqrtf(normal.Dot(normal));
    if (length > 1.0e-6f) {
      float inverseLength = 1.0f / length;
      return normal * inverseLength;
    }
    return NiPoint3(0.0f, 0.0f, 0.0f);
  }
};

extern const NiPoint3 DAT_1438487c0;
extern bool DAT_1458df5e6;
extern NiPoint3 DAT_1458dfe40;
struct PlacementAxis {
  NiPoint3 origin;
  NiPoint3 direction;
};

struct PlacementTarget;
extern PlacementTarget *FUN_140d3c6b0();
extern bool FUN_1401cf680(const NiPoint3 &, PlacementTarget *, float);
extern const float DAT_1436dbe40;

bool FUN_14020a0a0(const PlacementAxis &axis) {
  NiPoint3 right;
  {
    NiPoint3 result = DAT_1438487c0.FUN_1400ddc30(axis.direction);
    right = result;
  }
  NiPoint3 up =
      !DAT_1458df5e6 ? right.UnitCross(axis.direction) : DAT_1438487c0;
  NiPoint3 forward = !DAT_1458df5e6 ? axis.direction : right.UnitCross(up);
  return FUN_1401cf680(axis.origin + forward * DAT_1458dfe40.y +
                           right * DAT_1458dfe40.x + up * DAT_1458dfe40.z,
                       FUN_140d3c6b0(), DAT_1436dbe40);
}
}   // namespace f4m_14020a0a0

// @f4 0x14020a7d0
namespace f4m_14020a7d0 {
struct NiPoint3 {
    float x, y, z;

    NiPoint3(const NiPoint3& p) : x(p.x), y(p.y), z(p.z) {}
    NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
    NiPoint3 FUN_1400ddc30(const NiPoint3& other) const;
    NiPoint3 operator-(const NiPoint3& other) const {
        return NiPoint3(x - other.x, y - other.y, z - other.z);
    }
    float Dot(const NiPoint3& other) const {
        return x * other.x + y * other.y + z * other.z;
    }
    NiPoint3 Cross(const NiPoint3 &v) const {
        return NiPoint3(y * v.z - z * v.y, z * v.x - x * v.z, x * v.y - y * v.x);
    }

    NiPoint3 operator*(float scale) const {
        return NiPoint3(x * scale, y * scale, z * scale);
    }
    NiPoint3 UnitCross(const NiPoint3& other) const {
        NiPoint3 normal = Cross(other);
        float length = sqrtf(normal.Dot(normal));
        if (length > 1.0e-6f) {
            float inverseLength = 1.0f / length;
            return normal * inverseLength;
        }
        return NiPoint3(0.0f, 0.0f, 0.0f);
    }
};

extern const NiPoint3 DAT_1438487c0;
extern bool DAT_1458df5e6;
extern NiPoint3 DAT_1458dfe40;
struct PlacementAxis {
    NiPoint3 origin;
    NiPoint3 direction;
};

void FUN_14020a7d0(const NiPoint3& position, const PlacementAxis& axis) {
    NiPoint3 offset = position - axis.origin;
    NiPoint3 right = DAT_1438487c0.FUN_1400ddc30(axis.direction);
    NiPoint3 up = !DAT_1458df5e6 ? right.UnitCross(axis.direction) : DAT_1438487c0;
    NiPoint3 forward = !DAT_1458df5e6 ? axis.direction : right.UnitCross(up);
    DAT_1458dfe40.x = right.Dot(offset);
    DAT_1458dfe40.y = forward.Dot(offset);
    DAT_1458dfe40.z = up.Dot(offset);
}
}   // namespace f4m_14020a7d0
