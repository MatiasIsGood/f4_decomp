// src/f4staging/f4blk_140320000_4_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <float.h>

// @f4 0x140324630
namespace f4m_140324630 {
struct NiPoint3 {
  float x, y, z;
  NiPoint3() {}
  void setAll(float value) { x = y = z = value; }
  NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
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
  bool fitsShort() const {
    return x <= 32767.0f && x >= -32768.0f && y <= 32767.0f && y >= -32768.0f &&
           z <= 32767.0f && z >= -32768.0f;
  }
};
struct NiRTTI {
  const char *name;
  const NiRTTI *parent;
};
struct NiExtraData {
  virtual ~NiExtraData();
  virtual void *getObject();
  virtual const NiRTTI *getRTTI() const;
  bool isKindOf(const NiRTTI *expected) const {
    for (const NiRTTI *type = getRTTI(); type; type = type->parent)
      if (type == expected)
        return true;
    return false;
  }
  char dataState[0x10];
};
struct BSBound : NiExtraData {
  NiPoint3 center, extents;
};
struct ShortPoint {
  short x, y, z;
  bool operator==(const ShortPoint &p) const {
    return x == p.x && y == p.y && z == p.z;
  }
  void set(const NiPoint3 &p) {
    x = (short)p.x;
    y = (short)p.y;
    z = (short)p.z;
  }
};
struct TESBoundObject {
  char formState[0x20];
  ShortPoint low, high;
};
struct NiAVObject;
struct NiMatrix3;
struct BSFixedString;
extern BSFixedString DAT_14609a058;
extern NiRTTI DAT_14609a048;
extern NiPoint3 DAT_145c08da0;
extern NiMatrix3 DAT_143848810;
extern unsigned DAT_1458e3858;
extern ShortPoint DAT_1458e3850;
extern NiExtraData *FUN_141b97a10(NiAVObject *, const BSFixedString &);
extern bool FUN_140324960(TESBoundObject *, NiAVObject *, NiPoint3 &,
                          NiPoint3 &, const NiPoint3 &, const NiMatrix3 &,
                          const float &);
void FUN_140324630(TESBoundObject *object, NiAVObject *node) {
  if (!node)
    return;
  if (object->low.x != -32768) {
    if (!(object->low == object->high))
      return;
    if (!(DAT_1458e3858 & 1)) {
      DAT_1458e3858 |= 1;
      DAT_1458e3850.x = 0;
      DAT_1458e3850.y = 0;
      DAT_1458e3850.z = 0;
    }
    if (!(object->low == DAT_1458e3850))
      return;
  }
  NiPoint3 lo, hi;
  lo.setAll(FLT_MAX);
  hi.setAll(-FLT_MAX);
  NiExtraData *extra = FUN_141b97a10(node, DAT_14609a058);
  BSBound *bound =
      extra ? (extra->isKindOf(&DAT_14609a048) ? static_cast<BSBound *>(extra)
                                               : 0)
            : 0;
  if (bound) {
    lo = bound->center;
    lo -= bound->extents;
    hi = bound->center;
    hi += bound->extents;
  } else if (!FUN_140324960(object, node, lo, hi, DAT_145c08da0, DAT_143848810,
                            1.0f)) {
    lo = DAT_145c08da0;
    hi = DAT_145c08da0;
  }
  if (lo.fitsShort() && hi.fitsShort()) {
    object->low.set(lo);
    object->high.set(hi);
  }
}
}   // namespace f4m_140324630
