// src/f4staging/f4blk_140f50000_4_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <math.h>

// @f4 0x140f541f0
namespace f4m_140f541f0 {
struct NiPoint3 {
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
  NiPoint3(const NiPoint3 &v) : x(v.x), y(v.y), z(v.z) {}
  NiPoint3 &operator=(const NiPoint3 &v) {
    x = v.x;
    y = v.y;
    z = v.z;
    return *this;
  }
  NiPoint3 operator-(const NiPoint3 &v) const {
    return NiPoint3(x - v.x, y - v.y, z - v.z);
  }
  NiPoint3 operator+(NiPoint3 v) const {
    return NiPoint3(x + v.x, y + v.y, z + v.z);
  }
  NiPoint3 operator*(float s) const { return NiPoint3(x * s, y * s, z * s); }
  bool operator==(const NiPoint3 &v) const {
    return x == v.x && y == v.y && z == v.z;
  }
  float unitize() {
    float length = sqrtf(x * x + y * y + z * z);
    if (length > 1.0e-6f) {
      float inv = 1.0f / length;
      x *= inv;
      y *= inv;
      z *= inv;
    } else {
      x = 0;
      y = 0;
      z = 0;
    }
    return length;
  }
};

struct RefObject {
  struct Methods {
    void *destroy;
    void (*deleteThis)(RefObject *);
  } *methods;
  long references;
  void release() {
    if ((_InterlockedDecrement(&references) & 0x3ff) == 0)
      methods->deleteThis(this);
  }
};
struct Reference {
  char form[0x20];
  RefObject handle;
  char referenceData[0xb8 - 0x30];
  void *cell;
  char transform[0x10];
  NiPoint3 position;
  bool FUN_1403f4da0();
  const NiPoint3 &FUN_14047fc40();
  void *FUN_14040f290();
};
extern void FUN_14000a8a0(unsigned *, Reference *);
extern unsigned DAT_1438cce04;
extern Reference *DAT_145ad46d8, *DAT_145ad4708;
extern void *DAT_1458cf080, *DAT_1458cd038;
extern float DAT_143727470;
extern void FUN_140f54f10();
extern void FUN_1401125e0(void *, void *, const NiPoint3 &, float,
                          const NiPoint3 &, float, void (*)(), Reference *);
extern void FUN_140768c10(void *, void *, void *, const NiPoint3 &, float,
                          NiPoint3 &);
struct PositionQuery {
  char packageState[0xe0];
  NiPoint3 lastPosition;
  unsigned context;
  unsigned handle;
  unsigned state;
  unsigned char mode;
  NiPoint3 FUN_14071a5e0();
  NiPoint3 FUN_140f541f0(Reference *, Reference *, bool);
};
NiPoint3 PositionQuery::FUN_140f541f0(Reference *origin, Reference *other,
                                      bool search) {
  NiPoint3 result;
  if (mode == 1) {
    DAT_145ad46d8 = other;
    if (search && origin->FUN_1403f4da0())
      FUN_1401125e0(DAT_1458cf080, origin->cell, origin->position, 4000.0f,
                    origin->position, 4000.0f, FUN_140f54f10, origin);
    DAT_145ad46d8 = 0;
    if (DAT_145ad4708) {
      unsigned id;
      if (!(DAT_145ad4708->handle.references & 0x3ff))
        id = DAT_1438cce04;
      else
        FUN_14000a8a0(&id, DAT_145ad4708);
      handle = id;
      result = DAT_145ad4708->FUN_14047fc40();
      Reference *ref = DAT_145ad4708;
      if (ref) {
        DAT_145ad4708 = 0;
        ref->handle.release();
      }
    } else if (other) {
      NiPoint3 originPosition = origin->position;
      NiPoint3 otherPosition = other->position;
      float weight = DAT_143727470;
      NiPoint3 direction = originPosition - otherPosition;
      direction.unitize();
      result = direction * weight + originPosition;
      NiPoint3 probe = result;
      void *cell = origin->cell;
      void *manager = DAT_1458cd038;
      void *world = origin->FUN_14040f290();
      FUN_140768c10(manager, world, cell, probe, 200.0f, result);
      if (probe == result) {
        float weight = DAT_143727470;
        NiPoint3 reverse = otherPosition - originPosition;
        reverse.unitize();
        result = reverse * weight + originPosition;
        void *manager = DAT_1458cd038;
        probe = result;
        void *world = origin->FUN_14040f290();
        FUN_140768c10(manager, world, cell, probe, 200.0f, result);
      }
    }
  } else {
    result = FUN_14071a5e0();
  }
  lastPosition = result;
  return result;
}
}   // namespace f4m_140f541f0
