// src/f4staging/f4blk_1400f0000_7_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <float.h>
#include <math.h>

// @f4 0x1400f75a0
namespace f4m_1400f75a0 {
struct tagRECT {
  long left, top, right, bottom;
};
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  NiPoint3() {}
  NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
  NiPoint3 operator-(const NiPoint3 &p) const {
    return NiPoint3(x - p.x, y - p.y, z - p.z);
  }
  NiPoint3 operator+(const NiPoint3 &p) const {
    return NiPoint3(x + p.x, y + p.y, z + p.z);
  }
  float Length() const { return sqrtf(x * x + y * y + z * z); }
  void Unitize();
};
class TES {
public:
  static bool LineVsRect(const tagRECT &, const NiPoint3 &, const NiPoint3 &,
                         NiPoint3 &);
};
// src: PC_PDB_2019 0x1400f75a0
bool TES::LineVsRect(const tagRECT &aTestRect, const NiPoint3 &aStartPt,
                     const NiPoint3 &aEndPt, NiPoint3 &aOutputIntersectPt) {
  bool intersects = false;
  if (aTestRect.left >= aTestRect.right)
    return false;
  if (aTestRect.bottom >= aTestRect.top)
    return false;
  if (aStartPt.x < static_cast<float>(aTestRect.left) &&
      aEndPt.x < static_cast<float>(aTestRect.left))
    return false;
  if (aStartPt.y < static_cast<float>(aTestRect.bottom) &&
      aEndPt.y < static_cast<float>(aTestRect.bottom))
    return false;
  if (aStartPt.x > static_cast<float>(aTestRect.right) &&
      aEndPt.x > static_cast<float>(aTestRect.right))
    return false;
  if (aStartPt.y > static_cast<float>(aTestRect.top) &&
      aEndPt.y > static_cast<float>(aTestRect.top))
    return false;
  if (aStartPt.x > static_cast<float>(aTestRect.left) &&
      aStartPt.x < static_cast<float>(aTestRect.right) &&
      aStartPt.y > static_cast<float>(aTestRect.bottom) &&
      aStartPt.y < static_cast<float>(aTestRect.top) &&
      aEndPt.x > static_cast<float>(aTestRect.left) &&
      aEndPt.x < static_cast<float>(aTestRect.right) &&
      aEndPt.y > static_cast<float>(aTestRect.bottom) &&
      aEndPt.y < static_cast<float>(aTestRect.top))
    return false;
  if (aEndPt.x != aStartPt.x && aEndPt.y != aStartPt.y) {
    NiPoint3 first(FLT_MAX, FLT_MAX, FLT_MAX),
        second(FLT_MAX, FLT_MAX, FLT_MAX);
    int count = 0;
    float dx = aEndPt.x - aStartPt.x, dy = aEndPt.y - aStartPt.y;
    float slope = dy / dx, intercept = aEndPt.y - aEndPt.x * slope;
    float y = static_cast<float>(aTestRect.left) * slope + intercept;
    if (y <= static_cast<float>(aTestRect.top) &&
        y >= static_cast<float>(aTestRect.bottom)) {
      first = NiPoint3(static_cast<float>(aTestRect.left), y, 0);
      ++count;
    }
    float inverseSlope = 1.0f / slope;
    float x = (static_cast<float>(aTestRect.top) - intercept) * inverseSlope;
    if (x <= static_cast<float>(aTestRect.right) &&
        x >= static_cast<float>(aTestRect.left)) {
      if (count == 0)
        first = NiPoint3(x, static_cast<float>(aTestRect.top), 0);
      else
        second = NiPoint3(x, static_cast<float>(aTestRect.top), 0);
      ++count;
    }
    if (count < 2) {
      y = static_cast<float>(aTestRect.right) * slope + intercept;
      if (y <= static_cast<float>(aTestRect.top) &&
          y >= static_cast<float>(aTestRect.bottom)) {
        if (count == 0)
          first = NiPoint3(static_cast<float>(aTestRect.right), y, 0);
        else
          second = NiPoint3(static_cast<float>(aTestRect.right), y, 0);
        ++count;
      }
    }
    if (count < 2) {
      x = (static_cast<float>(aTestRect.bottom) - intercept) * inverseSlope;
      if (x <= static_cast<float>(aTestRect.right) &&
          x >= static_cast<float>(aTestRect.left)) {
        if (count == 0)
          first = NiPoint3(x, static_cast<float>(aTestRect.bottom), 0);
        else
          second = NiPoint3(x, static_cast<float>(aTestRect.bottom), 0);
        ++count;
      }
    }
    if (count) {
      intersects = true;
      if (count == 2) {
        if (aStartPt.x > static_cast<float>(aTestRect.left) &&
            aStartPt.x < static_cast<float>(aTestRect.right) &&
            aStartPt.y > static_cast<float>(aTestRect.bottom) &&
            aStartPt.y < static_cast<float>(aTestRect.top)) {
          NiPoint3 linevect(aEndPt.x - aStartPt.x, aEndPt.y - aStartPt.y, 0);
          NiPoint3 intersect1vect(first.x - aStartPt.x, first.y - aStartPt.y,
                                  0);
          linevect.Unitize();
          intersect1vect.Unitize();
          if ((linevect + intersect1vect).Length() > 1.0f)
            aOutputIntersectPt = first;
          else
            aOutputIntersectPt = second;
        } else if ((first - aStartPt).Length() < (second - aStartPt).Length())
          aOutputIntersectPt = first;
        else
          aOutputIntersectPt = second;
      } else
        aOutputIntersectPt = first;
    }
  } else if (aEndPt.x == aStartPt.x && aStartPt.y == aEndPt.y) {
    if (aStartPt.x <= static_cast<float>(aTestRect.right) &&
        aStartPt.x >= static_cast<float>(aTestRect.left) &&
        aStartPt.y <= static_cast<float>(aTestRect.top) &&
        aStartPt.y >= static_cast<float>(aTestRect.bottom)) {
      intersects = true;
      aOutputIntersectPt = aStartPt;
    }
  } else if (aEndPt.x == aStartPt.x) {
    if (aStartPt.x <= static_cast<float>(aTestRect.right) &&
        aStartPt.x >= static_cast<float>(aTestRect.left)) {
      const float boundTop = float(aTestRect.top),
                  boundBottom = float(aTestRect.bottom);
      intersects = true;
      if (aStartPt.y > aEndPt.y) {
        aOutputIntersectPt.x = aStartPt.x;
        aOutputIntersectPt.y = boundTop;
        aOutputIntersectPt.z = 0;
      } else {
        aOutputIntersectPt.x = aStartPt.x;
        aOutputIntersectPt.y = boundBottom;
        aOutputIntersectPt.z = 0;
      }
    }
  } else if (aStartPt.y == aEndPt.y) {
    if (aStartPt.y <= static_cast<float>(aTestRect.top) &&
        aStartPt.y >= static_cast<float>(aTestRect.bottom)) {
      const float boundLeft = float(aTestRect.left),
                  boundRight = float(aTestRect.right);
      intersects = true;
      if (aStartPt.x > aEndPt.x) {
        aOutputIntersectPt.y = aStartPt.y;
        aOutputIntersectPt.x = boundRight;
        aOutputIntersectPt.z = 0;
      } else {
        aOutputIntersectPt.y = aStartPt.y;
        aOutputIntersectPt.x = boundLeft;
        aOutputIntersectPt.z = 0;
      }
    }
  }
  return intersects;
}
}   // namespace f4m_1400f75a0
