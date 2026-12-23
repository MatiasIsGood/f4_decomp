// src/f4staging/f4blk_140260000_c_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x14026c370
namespace f4m_14026c370 {
extern const float DAT_142c4b198;
extern "C" void flexSetFence();
extern "C" void flexWaitFence();
struct FlexExtSmoothTimeStepper {
  float times[128];
  int count;
  float maximum;
  float Pull() const;
  void Push(float dt) {
    int slot = count % 128;
    times[slot] = dt < maximum ? dt : maximum;
    ++count;
  }
};
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
  NiPoint3 operator+(const NiPoint3 &a) const {
    return NiPoint3(x + a.x, y + a.y, z + a.z);
  }
  NiPoint3 operator-(const NiPoint3 &a) const {
    return NiPoint3(x - a.x, y - a.y, z - a.z);
  }
  NiPoint3 operator*(float a) const { return NiPoint3(x * a, y * a, z * a); }
};
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  T &operator[](unsigned i) { return static_cast<T *>(this->data)[i]; }
  void clear() {
    if (this->data)
      size = 0;
  }
};
extern bool FUN_1402708c0(void *, unsigned);
extern bool FUN_1402709b0(void *, unsigned);
namespace NVFlex {
struct Quaternion {
  float x, y, z, w;
  Quaternion() {}
  Quaternion(float ax, float ay, float az, float aw)
      : x(ax), y(ay), z(az), w(aw) {}
  Quaternion operator+(const Quaternion &a) const {
    return Quaternion(x + a.x, y + a.y, z + a.z, w + a.w);
  }
  Quaternion operator-(const Quaternion &a) const {
    return Quaternion(x - a.x, y - a.y, z - a.z, w - a.w);
  }
  Quaternion operator*(float a) const {
    return Quaternion(x * a, y * a, z * a, w * a);
  }
};
typedef BSTArray<Quaternion, BSTArrayHeapAllocator> Rotations;
typedef BSTArray<NiPoint3, BSTArrayHeapAllocator> Translations;
class Simulation {
public:
  char parametersAndRigidConstraints[0x258];
  struct PinnedArrayAllocator {
    void *data;
    unsigned capacity;
  };
  BSTArray<Quaternion, PinnedArrayAllocator> rigidRotations;
  BSTArray<NiPoint3, PinnedArrayAllocator> rigidTranslations;
  Rotations rigidRotationsPrev;
  Translations rigidTranslationsPrev;
  Rotations rigidRotationsNext;
  Translations rigidTranslationsNext;
  float tickCount;
  char forcesAndParticles[0x378 - 0x2ec];
  FlexExtSmoothTimeStepper timeStepper;

private:
  void updateHostSideSolverData();
  void updateForceFields(float);

public:
  void updateCollisionGeometryCache(float);

private:
  void tick(float);

public:
  void step(float dt, bool smoothReset);
};
// src: PC_PDB_2019 0x14026c370
void Simulation::step(float dt, bool smoothReset) {
  if (smoothReset)
    timeStepper.count = 0;
  timeStepper.Push(dt);
  float elapsed = timeStepper.Pull();
  bool interpolate = true;
  if (elapsed >= 0.01f) {
    tickCount = 0.0f;
    interpolate = false;
  }
  updateHostSideSolverData();
  float minStep = DAT_142c4b198;
  if (interpolate && tickCount != 0.0f && tickCount + elapsed < minStep) {
    flexSetFence();
    flexWaitFence();
  } else {
    float stepTime = elapsed < minStep ? minStep : elapsed;
    updateForceFields(stepTime);
    updateCollisionGeometryCache(stepTime);
    unsigned count = rigidRotations.size;
    if (interpolate && count) {
      FUN_1402708c0(&rigidRotationsPrev, count);
      FUN_1402709b0(&rigidTranslationsPrev, count);
      memcpy(rigidRotationsPrev.data, rigidRotations.data,
             count * sizeof(Quaternion));
      memcpy(rigidTranslationsPrev.data, rigidTranslations.data,
             count * sizeof(NiPoint3));
    } else {
      rigidRotationsPrev.clear();
      rigidTranslationsPrev.clear();
    }
    tick(stepTime);
    if (interpolate && count) {
      FUN_1402708c0(&rigidRotationsNext, count);
      FUN_1402709b0(&rigidTranslationsNext, count);
      memcpy(rigidRotationsNext.data, rigidRotations.data,
             count * sizeof(Quaternion));
      memcpy(rigidTranslationsNext.data, rigidTranslations.data,
             count * sizeof(NiPoint3));
    } else {
      rigidRotationsNext.clear();
      rigidTranslationsNext.clear();
    }
  }
  if (interpolate) {
    const float interval = DAT_142c4b198;
    tickCount += elapsed;
    if (tickCount > interval)
      tickCount = tickCount - interval;
    float alpha = tickCount * 100.0f;
    for (unsigned i = 0; i < rigidTranslationsPrev.size; ++i) {
      rigidTranslations[i] =
          rigidTranslationsPrev[i] +
          (rigidTranslationsNext[i] - rigidTranslationsPrev[i]) * alpha;
      rigidRotations[i] =
          rigidRotationsPrev[i] +
          (rigidRotationsNext[i] - rigidRotationsPrev[i]) * alpha;
    }
  }
}
} // namespace NVFlex
}   // namespace f4m_14026c370
