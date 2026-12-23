// src/f4staging/f4blk_142480000_e_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x14248e1a0
namespace f4m_14248e1a0 {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3 operator-(const NiPoint3 &p) const {
    return NiPoint3(x - p.x, y - p.y, z - p.z);
  }
  NiPoint3 operator+(const NiPoint3 &p) const {
    return NiPoint3(x + p.x, y + p.y, z + p.z);
  }
  NiPoint3 operator*(float s) const { return NiPoint3(x * s, y * s, z * s); }
  NiPoint3 &operator+=(const NiPoint3 &p) {
    x += p.x;
    y += p.y;
    z += p.z;
    return *this;
  }
  NiPoint3 Cross(const NiPoint3 &p) const {
    return NiPoint3(y * p.z - z * p.y, z * p.x - x * p.z, x * p.y - y * p.x);
  }
  void Unitize() {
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
  }
};
extern const NiPoint3 DAT_1438487c0, DAT_145c08da0;
extern float DAT_1438a3330;
extern __declspec(thread) unsigned DAT_146a8c9c0;
class MemoryContext {
  unsigned previous;

public:
  MemoryContext() : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = 0x47; }
  ~MemoryContext() { DAT_146a8c9c0 = previous; }
};
class BSPathingLocation {
public:
  NiPoint3 Location;
  void *pNavmesh, *pNavmeshes, *pCell;
  unsigned short usTriangle;
  unsigned char flags, clientData;
  BSPathingLocation(const NiPoint3 &, const BSPathingLocation &) throw();
  ~BSPathingLocation() throw();
};
class BSPathing;
extern BSPathing *DAT_1458ceb18;
class BSPathing {
public:
  struct CheckLineOfSightFilter;
  bool CheckLineOfSight(BSPathingLocation &, const NiPoint3 &,
                        BSPathingLocation *, CheckLineOfSightFilter *) throw();
  static bool Check(BSPathingLocation &start, BSPathingLocation &goal,
                    BSPathingLocation *out, CheckLineOfSightFilter *filter) {
    MemoryContext scope;
    return DAT_1458ceb18->CheckLineOfSight(start, goal.Location, out, filter);
  }
  bool CheckLineOfSightRadius(BSPathingLocation &, BSPathingLocation &, float,
                              BSPathingLocation &, CheckLineOfSightFilter *,
                              CheckLineOfSightFilter *, bool);
};
// src: PC_PDB_2019 0x14248e1a0
bool BSPathing::CheckLineOfSightRadius(BSPathingLocation &arStartLocation,
                                       BSPathingLocation &arGoalLocation,
                                       float afRadius,
                                       BSPathingLocation &arOutLocation,
                                       CheckLineOfSightFilter *apCenterFilter,
                                       CheckLineOfSightFilter *apSideFilter,
                                       bool abAllowExtraRaycasts) {
  MemoryContext scope;
  bool clear = false;
  if (Check(arStartLocation, arGoalLocation, &arOutLocation, apCenterFilter)) {
    unsigned count = 1;
    if (abAllowExtraRaycasts) {
      float rays = ceilf(afRadius / DAT_1438a3330);
      count = (unsigned)rays;
      afRadius /= rays;
    }

    NiPoint3 step = (arGoalLocation.Location - arStartLocation.Location)
                        .Cross(DAT_1438487c0);
    step.Unitize();
    step = step * afRadius;
    NiPoint3 offset = DAT_145c08da0;

    clear = true;
    for (unsigned i = 0; i < count && clear; ++i) {
      offset += step;
      BSPathingLocation startLeft(arStartLocation.Location - offset,
                                  arStartLocation);
      BSPathingLocation goalLeft(arGoalLocation.Location - offset,
                                 arGoalLocation);
      clear = Check(startLeft, goalLeft, 0, apSideFilter);
      if (clear) {
        BSPathingLocation startRight(arStartLocation.Location + offset,
                                     arStartLocation);
        BSPathingLocation goalRight(arGoalLocation.Location + offset,
                                    arGoalLocation);
        clear = Check(startRight, goalRight, 0, apSideFilter);
      }
    }
  }
  return clear;
}
}   // namespace f4m_14248e1a0
