// src/f4staging/f4blk_141be0000_b_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <float.h>
#include <math.h>

// @f4 0x141bebd30
namespace f4m_141bebd30 {
struct NiPoint3 {
  float x, y, z;
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
  bool operator==(const NiPoint3 &p) const {
    return x == p.x && y == p.y && z == p.z;
  }
  float Dot(const NiPoint3 &p) const { return z * p.z + (y * p.y + x * p.x); }
  NiPoint3 &operator+=(const NiPoint3 &p) {
    x += p.x;
    y += p.y;
    z += p.z;
    return *this;
  }
  NiPoint3 &operator-=(const NiPoint3 &p) {
    x -= p.x;
    y -= p.y;
    z -= p.z;
    return *this;
  }
};
extern const NiPoint3 DAT_145c08da0;
extern float FUN_1400269b0(NiPoint3 *);
struct OrientedBox {
  void *dispatch;
  NiPoint3 center, axis[3];
  NiPoint3 FUN_141bebd30(int xSide, int ySide, int zSide,
                         const NiPoint3 &direction) const;
};
NiPoint3 OrientedBox::FUN_141bebd30(int xSide, int ySide, int zSide,
                                    const NiPoint3 &direction) const {
  NiPoint3 result(DAT_145c08da0);
  unsigned count = 0;
  bool all = (direction == DAT_145c08da0) != 0;
  if (all || fabsf(axis[0].Dot(direction)) > FLT_EPSILON) {
    if (xSide == 1) {
      result += axis[0];
      ++count;
    } else if (xSide == -1) {
      result -= axis[0];
      ++count;
    }
  }
  if (all || fabsf(axis[1].Dot(direction)) > FLT_EPSILON) {
    if (ySide == 1) {
      result += axis[1];
      ++count;
    } else if (ySide == -1) {
      result -= axis[1];
      ++count;
    }
  }
  if (all || fabsf(axis[2].Dot(direction)) > FLT_EPSILON) {
    if (zSide == 1) {
      result += axis[2];
      ++count;
    } else if (zSide == -1) {
      result -= axis[2];
      ++count;
    }
  }
  if (count != 1)
    FUN_1400269b0(&result);
  return result;
}
}   // namespace f4m_141bebd30
