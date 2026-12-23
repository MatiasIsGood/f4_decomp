// src/f4staging/f4blk_1406d0000_5_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <math.h>

// @f4 0x1406d5930
namespace f4m_1406d5930 {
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
extern Reference *DAT_145a052a0, *DAT_145a052d0;
extern void *DAT_1458cf080, *DAT_1458cd038;
extern float DAT_143727470;
extern void FUN_1406d6460();
extern void FUN_1401125e0(void *, void *, const NiPoint3 &, float,
                          const NiPoint3 &, float, void (*)(), Reference *);
extern void FUN_140768c10(void *, void *, void *, const NiPoint3 &, float,
                          NiPoint3 &);
struct PositionSource {
  struct Methods {
    void *other[7];
    const NiPoint3 &(*getPosition)(PositionSource *);
  } *methods;
};
struct PositionQuery {
  void *methods;
  PositionSource *source;
  char queryState[0x10];
  NiPoint3 lastPosition;
  char handleState[0x58 - 0x2c];
  unsigned handle;
  char options[5];
  bool dynamic;
  NiPoint3 &FUN_1406d5930(NiPoint3 &, Reference *, Reference *, bool);
};
NiPoint3 &PositionQuery::FUN_1406d5930(NiPoint3 &result, Reference *origin,
                                       Reference *other, bool search) {
  if (dynamic) {
    DAT_145a052a0 = other;
    if (search && origin->FUN_1403f4da0())
      FUN_1401125e0(DAT_1458cf080, origin->cell, origin->position, 4000.0f,
                    origin->position, 4000.0f, FUN_1406d6460, origin);
    DAT_145a052a0 = 0;
    if (DAT_145a052d0) {
      unsigned id;
      if (!(DAT_145a052d0->handle.references & 0x3ff))
        id = DAT_1438cce04;
      else
        FUN_14000a8a0(&id, DAT_145a052d0);
      handle = id;
      result = DAT_145a052d0->FUN_14047fc40();
      Reference *ref = DAT_145a052d0;
      if (ref) {
        DAT_145a052d0 = 0;
        ref->handle.release();
      }
    } else if (other) {
      float weight = DAT_143727470;
      NiPoint3 direction = origin->position - other->position;
      direction.unitize();
      result = direction * weight + origin->position;
      NiPoint3 probe = result;
      void *cell = origin->cell;
      void *manager = DAT_1458cd038;
      void *world = origin->FUN_14040f290();
      FUN_140768c10(manager, world, cell, probe, 200.0f, result);
      if (probe == result) {
        float weight = DAT_143727470;
        NiPoint3 reverse = other->position - origin->position;
        reverse.unitize();
        void *cell = origin->cell;
        result = reverse * weight + origin->position;
        void *manager = DAT_1458cd038;
        probe = result;
        void *world = origin->FUN_14040f290();
        FUN_140768c10(manager, world, cell, probe, 200.0f, result);
      }
    }
  } else {
    result = source->methods->getPosition(source);
  }
  lastPosition = result;
  return result;
}
}   // namespace f4m_1406d5930
