// src/f4staging/f4blk_140260000_b_o2_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "Setting.h"
#include <float.h>
#include <string.h>

// @f4 0x14026b220
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_14026b220 {
#define BSTARRAY_SPECIAL_MEMBERS

struct FlexSolver;
struct FlexExtContainer;
struct FlexExtForceField;
struct NiPoint4;
enum FlexRelaxationMode { GlobalRelaxation };
struct FlexParams {
  int mNumIterations;
  float mGravity[3];
  float mRadius;
  float mSolidRestDistance;
  float mFluidRestDistance;
  float mDynamicFriction;
  float mStaticFriction;
  float mParticleFriction;
  float mRestitution;
  float mAdhesion;
  float mSleepThreshold;
  float mMaxSpeed;
  float mShockPropagation;
  float mDissipation;
  float mDamping;
  float mInertiaBias;
  float mWind[3];
  float mDrag;
  float mLift;
  bool mFluid;
  float mCohesion;
  float mSurfaceTension;
  float mViscosity;
  float mVorticityConfinement;
  float mAnisotropyScale;
  float mAnisotropyMin;
  float mAnisotropyMax;
  float mSmoothing;
  float mSolidPressure;
  float mFreeSurfaceDrag;
  float mBuoyancy;
  float mDiffuseThreshold;
  float mDiffuseBuoyancy;
  float mDiffuseDrag;
  int mDiffuseBallistic;
  float mDiffuseSortAxis[3];
  float mPlasticThreshold;
  float mPlasticCreep;
  float mCollisionDistance;
  float mParticleCollisionMargin;
  float mShapeCollisionMargin;
  float mPlanes[8][4];
  int mNumPlanes;
  FlexRelaxationMode mRelaxationMode;
  float mRelaxationFactor;
};
extern "C" {
void *flexAlloc(int);
FlexSolver *flexCreateSolver(int, int, unsigned char);
FlexExtContainer *flexExtCreateContainer(FlexSolver *, int);
void flexExtGetParticleData(FlexExtContainer *, NiPoint4 **, NiPoint3 **, int **, void *, int **);
void flexSetParams(FlexSolver *, const FlexParams *);
}
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {};
struct FlexExtSmoothTimeStepper {
  float mData[128];
  int mCount;
  float mMaxDt;
  FlexExtSmoothTimeStepper() : mCount(0), mMaxDt(1.0f / 30.0f) {}
};
namespace NVFlex {
namespace timer {
class CPU;
}
template <class T> struct Timer {
  const char *name;
  double enterTime;
  bool myTimerOff;
  Timer(const char *);
  ~Timer();
};
class Simulation;
class Quaternion;
class CollisionGeometryCache {
  char cachedGeometry[440];

public:
  CollisionGeometryCache();
};
class PinnedArrayAllocator {
  void *pBuffer;
  unsigned uiAllocSize;

public:
  PinnedArrayAllocator() : pBuffer(0), uiAllocSize(0) {}
};
class DebrisRenderer : public NiRefObject {
  char m_debrisNodes[48];
  Simulation &m_sim;

public:
  DebrisRenderer(Simulation &);
  static void *operator new(size_t size) {
    return MemoryManager::Instance().Allocate(size, 0, false);
  }
  static void operator delete(void *ptr) { MemoryManager::Instance().Deallocate(ptr, false); }
};
class Simulation {
  struct Explosion;
  struct Instance;
  FlexSolver *solver;
  FlexExtContainer *container;
  FlexParams parameters;
  char predictBoundsCallback[48], predictBoundsCallbackParameters[12];
  float maxTimeStep;
  BSTArray<NiPoint4, BSTArrayHeapAllocator> newParticles;
  BSTArray<NiPoint3, BSTArrayHeapAllocator> newVelocities;
  BSTArray<int, BSTArrayHeapAllocator> newPhases;
  BSTArray<int, PinnedArrayAllocator> rigidOffsets;
  BSTArray<int, PinnedArrayAllocator> rigidIndices;
  BSTArray<float, PinnedArrayAllocator> rigidCoefficients;
  BSTArray<NiPoint3, PinnedArrayAllocator> rigidLocalPositions;
  BSTArray<int, PinnedArrayAllocator> rigidDebrisIds;
  BSTArray<Quaternion, PinnedArrayAllocator> rigidRotations;
  BSTArray<NiPoint3, PinnedArrayAllocator> rigidTranslations;
  BSTArray<Quaternion, BSTArrayHeapAllocator> rigidRotationsPrev;
  BSTArray<NiPoint3, BSTArrayHeapAllocator> rigidTranslationsPrev;
  BSTArray<Quaternion, BSTArrayHeapAllocator> rigidRotationsNext;
  BSTArray<NiPoint3, BSTArrayHeapAllocator> rigidTranslationsNext;
  float tickCount;
  BSTArray<Explosion, BSTArrayHeapAllocator> explosions;
  BSTArray<FlexExtForceField, PinnedArrayAllocator> forceFields;
  BSTArray<Instance, BSTArrayHeapAllocator> instances;
  int groupCounter;
  NiPoint4 *positions;
  int *phases;
  NiPoint3 *velocities;
  int *activeIndices;
  int numActive;
  float killRadius;
  int maxNeighbors, maxParticles;
  DebrisRenderer *renderer;
  FlexExtSmoothTimeStepper timeStepper;
  CollisionGeometryCache collisionGeometry;
  NiPoint3 *simLower, *simUpper;

public:
  Simulation() throw();
};
} // namespace NVFlex
using namespace NVFlex;
extern Setting DAT_1436de3e0;
extern Setting DAT_1436de3f8;
extern Setting DAT_1436de440;
extern Setting DAT_1436de488;
extern Setting DAT_1436de410;
extern Setting DAT_1436de458;
extern Setting DAT_1436de4a0;
extern Setting DAT_1436de428;
extern Setting DAT_1436de470;
extern Setting DAT_1436de4b8;
extern float DAT_1458e1340;
extern float DAT_1458e1234;
extern float DAT_1458e1220;
extern float DAT_1436de30c;
extern float DAT_1458e12e8;
extern float DAT_1436de310;
extern float DAT_1436de314;
extern float DAT_1436de318;
extern float DAT_1458e1224;
extern float DAT_1458e1228;
extern float DAT_1436de31c;
extern float DAT_1458e122c;
extern float DAT_1458e1230;

// src: PC_PDB_2019 0x14026b220
Simulation::Simulation() throw()
    : maxTimeStep(1.0f / 24.0f), tickCount(0), groupCounter(0), numActive(0), renderer(0) {
  Timer<timer::CPU> t("NVFlex::Simulation::Simulation");
  if (DAT_1436de3e0.uValue.i < 1) {
    killRadius = DAT_1436de3f8.uValue.f;
    maxParticles = DAT_1436de440.uValue.i;
    maxNeighbors = DAT_1436de488.uValue.i;
  } else if (DAT_1436de3e0.uValue.i == 1) {
    killRadius = DAT_1436de410.uValue.f;
    maxParticles = DAT_1436de458.uValue.i;
    maxNeighbors = DAT_1436de4a0.uValue.i;
  } else {
    killRadius = DAT_1436de428.uValue.f;
    maxParticles = DAT_1436de470.uValue.i;
    maxNeighbors = DAT_1436de4b8.uValue.i;
  }
  memset(&parameters, 0, sizeof(parameters));
  parameters.mAnisotropyScale = 1;
  float gravity = DAT_1458e1340;
  parameters.mAnisotropyMin = 0.1f;
  parameters.mAnisotropyMax = 2;
  parameters.mSmoothing = 1;
  parameters.mNumIterations = 3;
  parameters.mGravity[0] = 0;
  parameters.mGravity[1] = 0;
  parameters.mGravity[2] = gravity;
  parameters.mShockPropagation = 0;
  parameters.mInertiaBias = 0.005f;
  parameters.mRelaxationMode = GlobalRelaxation;
  parameters.mRelaxationFactor = 0.4f;
  parameters.mAdhesion = DAT_1458e1234;
  parameters.mCollisionDistance = DAT_1458e1220;
  parameters.mDamping = DAT_1436de30c;
  parameters.mDissipation = DAT_1458e12e8;
  parameters.mDynamicFriction = DAT_1436de310;
  parameters.mStaticFriction = DAT_1436de314;
  parameters.mParticleFriction = DAT_1436de318;
  parameters.mMaxSpeed = DAT_1458e1224;
  parameters.mNumPlanes = 0;
  parameters.mPlanes[0][0] = 0;
  parameters.mPlanes[0][1] = 0;
  parameters.mPlanes[0][2] = 1;
  parameters.mPlanes[0][3] = 0;
  parameters.mRadius = DAT_1458e1228;
  parameters.mRestitution = DAT_1436de31c;
  parameters.mSleepThreshold = DAT_1458e122c;
  parameters.mSolidRestDistance = DAT_1458e1230;
  parameters.mShapeCollisionMargin = DAT_1458e1228 * 0.125f;
  parameters.mParticleCollisionMargin = DAT_1458e1228 * 0.25f;
  parameters.mFluidRestDistance = DAT_1458e1228 * 0.5f;
  simLower = static_cast<NiPoint3 *>(flexAlloc(sizeof(NiPoint3)));
  simUpper = static_cast<NiPoint3 *>(flexAlloc(sizeof(NiPoint3)));
  NiPoint3 *lower = simLower;
  lower->x = FLT_MAX;
  lower->y = FLT_MAX;
  lower->z = FLT_MAX;
  NiPoint3 high = {-simLower->x, -simLower->y, -simLower->z};
  NiPoint3 *dest = simUpper;
  dest->x = high.x;
  dest->y = high.y;
  dest->z = high.z;
  solver = flexCreateSolver(maxParticles, 0, static_cast<unsigned char>(maxNeighbors));
  container = flexExtCreateContainer(solver, maxParticles);
  flexExtGetParticleData(container, &positions, &velocities, &phases, 0, &activeIndices);
  flexSetParams(solver, &parameters);
  DebrisRenderer *debris = new DebrisRenderer(*this);
  DebrisRenderer *old = renderer;
  if (old != debris) {
    if (debris)
      debris->IncRefCount();
    renderer = debris;
    if (old)
      old->DecRefCount();
  }
}
}   // namespace f4m_14026b220
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
