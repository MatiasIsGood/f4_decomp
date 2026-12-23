// src/f4staging/f4blk_140260000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x1402692f0
namespace f4m_1402692f0 {
class NiPoint3;
class TESObjectCELL;
extern struct CreatureTemplate *FUN_14025edb0(char const *creatureName);
extern int FUN_141b12de0(int aMin, int aMax);
extern void FUN_14026baf0(void *self, class TESObjectCELL *cell);
extern struct DebrisTemplate *FUN_14025eb80(int type);
extern class NiPoint3 FUN_14027bb30(class NiPoint3 const &offset);
extern float FUN_141b12e50(float aMin, float aMax);
extern class NiPoint3 FUN_14027bac0(class NiPoint3 const &base, float offset);
extern bool FUN_14026bb10(void *self, class TESObjectCELL *cell,
                          class NiPoint3 const &pos, class NiPoint3 const &vel,
                          class NiPoint3 const &__formal, void *debris);
extern void FUN_14026c040(void *self, class TESObjectCELL *cell);
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3(const NiPoint3 &v) : x(v.x), y(v.y), z(v.z) {}
  NiPoint3 operator*(float s) const { return NiPoint3(x * s, y * s, z * s); }
};
struct CreatureTemplate {
  float minSpeed, maxSpeed, spreadMin, spreadMax;
  int minCount, maxCount, type;
};
struct DebrisTemplate {
  char properties[28];
  float spread;
};
struct CreatureEvent {
  TESObjectCELL *cell;
  const char *name;
  NiPoint3 pos, vel;
};
template <class T> struct BSTArrayIterator {
  BSTArrayIterator(T *p) : m_ptr(p) {}
  BSTArrayIterator &operator++() {
    ++m_ptr;
    return *this;
  }
  bool operator!=(const BSTArrayIterator &other) const {
    return m_ptr != other.m_ptr;
  }
  T &operator*() const { return *m_ptr; }

  T *m_ptr;
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  typedef BSTArrayIterator<T> iterator;
  iterator begin() { return iterator(size == 0 ? 0 : static_cast<T *>(data)); }
  iterator end() {
    return iterator(size == 0 ? 0 : static_cast<T *>(data) + size);
  }
};
extern BSTArray<CreatureEvent> DAT_1458e1280;
extern void **DAT_1458e1238;
namespace NVFlex {
namespace timer {
class CPU;
}
template <class Clock> class Timer {
public:
  Timer(const char *) throw();
  ~Timer() throw();
  char state[24];
};
// src: PC_PDB_2019 0x1402692f0
void ProcessCreatureEvents() {
  Timer<timer::CPU> t("NVFlex::ProcessCreatureEvents");
  for (auto event : DAT_1458e1280) {
    CreatureTemplate *creature = FUN_14025edb0(event.name);
    if (!creature)
      return;
    NiPoint3 origin = event.pos;
    int count = FUN_141b12de0(creature->minCount, creature->maxCount);
    FUN_14026baf0(*DAT_1458e1238, event.cell);
    for (int i = 0; i < count; ++i) {
      DebrisTemplate *debris = FUN_14025eb80(creature->type);
      if (debris) {
        NiPoint3 pos = FUN_14027bb30(origin);
        NiPoint3 vel = FUN_14027bac0(
            event.vel * FUN_141b12e50(creature->minSpeed, creature->maxSpeed),
            debris->spread);
        if (!FUN_14026bb10(*DAT_1458e1238, event.cell, pos, vel, vel, debris))
          break;
      }
    }
    FUN_14026c040(*DAT_1458e1238, event.cell);
  }
  if (DAT_1458e1280.data)
    DAT_1458e1280.size = 0;
}
} // namespace NVFlex
}   // namespace f4m_1402692f0
