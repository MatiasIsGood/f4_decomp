// src/f4staging/f4blk_140260000_8_f4_mbsfixedstring-nipoint3copy-nipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray_inst.h"
#include "NiPoint3.h"
#include <new>
#include <type_traits>

// @f4 0x140268d50
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_140268d50 {
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

class TESObjectCELL;
class hknpBSWorld;

namespace NVFlex {
struct DebrisTemplate {
  const char *path;
  void *asset;
  float scale, frequency, normalVelocity, randomVelocity, lifetime;
};
struct SpawnDebrisEvent {
  TESObjectCELL *cell;
  float force, decalSize;
  const char *nifName;
  BSFixedString matName;
  const char *collideeName;
  NiPoint3 hitLoc, n;
};
extern __declspec(thread) bool DAT_146a8d539;

extern const hknpBSWorld *getHavokWorld();
// The lock and unlock calls have distinct targets and pass the world as the receiver.
extern void FUN_141d6d8d0(const hknpBSWorld *);
extern void FUN_141d6d8f0(const hknpBSWorld *);
extern void FUN_141d6d8b0(const hknpBSWorld *);
struct WorldLock {
  const hknpBSWorld *world;
  enum Mode { Read, Write, None } mode;
  WorldLock(const hknpBSWorld *w) : world(w), mode(Read) {
    if (!DAT_146a8d539)
      FUN_141d6d8d0(w);
    else {
      world = 0;
      mode = None;
    }
  }
  ~WorldLock() {
    if (world) {
      if (mode == Read)
        FUN_141d6d8f0(world);
      else
        FUN_141d6d8b0(world);
    }
  }
};

class Simulation {
public:
  void beginAddDebris(TESObjectCELL *cell);
  bool addRigid(TESObjectCELL *cell, const NiPoint3 &pos, const NiPoint3 &vel,
                const NiPoint3 &n, DebrisTemplate *debris);
  void endAddDebris(TESObjectCELL *cell);
};
extern Simulation **DAT_1458e1238;
extern DebrisTemplate *GetDebris(const char *nifName, const BSFixedString &matName,
                                  const char *collideeName, float decalSize);
extern NiPoint3 NiPoint3Neg10To10(const NiPoint3 &offset);
extern void ValidateSpawnLocation(const hknpBSWorld *apWorld, NiPoint3 origin,
                                  NiPoint3 &pos, NiPoint3 &n);
extern NiPoint3 NiPoint3Neg1To1(const NiPoint3 &base, float offset);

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

typedef BSTArray<SpawnDebrisEvent, BSTArrayHeapAllocator> SpawnDebrisEvents;
extern SpawnDebrisEvents DAT_1458e1250;

static inline BSTArrayIterator<SpawnDebrisEvent> begin(SpawnDebrisEvents &events) {
  return events.size == 0 ? 0 : static_cast<SpawnDebrisEvent *>(events.data);
}
static inline BSTArrayIterator<SpawnDebrisEvent> end(SpawnDebrisEvents &events) {
  return events.size == 0 ? 0 : static_cast<SpawnDebrisEvent *>(events.data) + events.size;
}

extern const char DAT_142c67ad8[];
namespace timer {
class CPU;
}
template <class Clock> class Timer {
public:
  Timer(const char *);
  ~Timer();
  const char *name;
  double enterTime;
  bool myTimerOff;
};

// src: PC_PDB_2019 0x140268d50
void ProcessDebrisEvents() {
  Timer<timer::CPU> t(DAT_142c67ad8);
  bool validate = false;
  const hknpBSWorld *world = getHavokWorld();
  if (world) {
    WorldLock lock(world);
    validate = true;
  }
  // Reuse one slot for the event copy and release its material name after each batch.
  std::aligned_storage<sizeof(SpawnDebrisEvent),
                       std::alignment_of<SpawnDebrisEvent>::value>::type storage;
  for (const auto &source : DAT_1458e1250) {
    SpawnDebrisEvent &event = *new (&storage) SpawnDebrisEvent(source);
    const NiPoint3 offset = event.n * 20.0f;
    float z = offset.z;
    z += event.hitLoc.z;
    NiPoint3 loc(event.hitLoc.x + offset.x, event.hitLoc.y + offset.y, z);
    int count = int(event.force) > 1 ? int(event.force) : 1;
    (*DAT_1458e1238)->beginAddDebris(event.cell);
    for (int i = 0; i < count; ++i) {
      DebrisTemplate *debris = GetDebris(
          event.nifName, event.matName, event.collideeName, event.decalSize);
      if (debris) {
        NiPoint3 pos = NiPoint3Neg10To10(loc);
        NiPoint3 n = event.n;
        if (validate)
          ValidateSpawnLocation(world, event.hitLoc, pos, n);
        NiPoint3 vel = NiPoint3Neg1To1(n * debris->normalVelocity, debris->randomVelocity);
        if (!(*DAT_1458e1238)->addRigid(event.cell, pos, vel, n, debris))
          break;
      }
    }
    (*DAT_1458e1238)->endAddDebris(event.cell);
    event.~SpawnDebrisEvent();
  }
  SpawnDebrisEvent *events = static_cast<SpawnDebrisEvent *>(DAT_1458e1250.data);
  if (events) {
    unsigned count = DAT_1458e1250.size;
    for (unsigned i = 0; i < count; ++i)
      events[i].~SpawnDebrisEvent();
    DAT_1458e1250.size = 0;
  }
}
} // namespace NVFlex
}   // namespace f4m_140268d50
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
