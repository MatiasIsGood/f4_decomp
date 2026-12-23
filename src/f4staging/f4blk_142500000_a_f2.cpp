// src/f4staging/f4blk_142500000_a_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include <math.h>
#include <xmmintrin.h>

// @f4 0x14250a360
namespace f4m_14250a360 {
struct __declspec(align(16)) NiPoint3A : NiPoint3 {
    __m128 vector() const { return _mm_load_ps(&x); }
};
extern const __m128 DAT_142c4a520;

static inline __m128 Length3(__m128 v) {
    __m128 sq = _mm_mul_ps(v, v);
    __m128 rest = _mm_shuffle_ps(sq, sq, 0x66);
    sq = _mm_add_ss(sq, rest);
    rest = _mm_shuffle_ps(rest, rest, 0x55);
    sq = _mm_add_ss(sq, rest);
    sq = _mm_shuffle_ps(sq, sq, 0);
    __m128 len = _mm_sqrt_ps(sq);
    return _mm_and_ps(_mm_cmpneq_ps(len, DAT_142c4a520), len);
}

struct BSPathingNode {
    NiPoint3 Location;
    char pad0c[0x48 - 0xc];
};
struct BSVirtualPathingNodeArray {
    char storage[0x78];
    unsigned size;
    unsigned pad7c;
};
struct BSPathingNodeArray : BSTArrayHeapAllocator, BSTArrayBase {
    const BSPathingNode &operator[](unsigned i) const { return static_cast<const BSPathingNode *>(data)[i]; }
};

class BSPathingSolution {
public:
    float ComputeDistanceBetweenParameters(float afStartParameter, float afGoalParameter) const;
    unsigned GetNumNodes() const { return CurrentPathingNodes.size; }
    const BSPathingNode *GetLastNode() const {
        return CurrentPathingNodes.size == 0 ? 0 : &CurrentPathingNodes[CurrentPathingNodes.size - 1];
    }

    char pad00[8];
    BSVirtualPathingNodeArray VirtualPathingNodes;
    int iFirstLoadedVirtualNodeIndex;
    int iLastLoadedVirtualNodeIndex;
    BSPathingNodeArray CurrentPathingNodes;
    float fGoalRadius;
    bool bIncompletePath;
    bool bRequestGoalUnused;
};

class BSPathingRequest {
public:
    char pad00[0x58];
    NiPoint3 StartLocation;
    char pad64[0x82 - 0x64];
    unsigned char ucFlags82;
    unsigned char ucFlags83;
    char pad84[4];
    float fGoalHalfHeight;
};

template <class T> class BSTSmartPointer {
public:
    T *pPtr;
    operator T *() const { return pPtr; }
    T *operator->() const { return pPtr; }
};

class MovementAgent {
public:
    virtual ~MovementAgent();
    char pad08[0x20];
};
class IMovementQueryPathFollowing {
public:
    virtual ~IMovementQueryPathFollowing();
};

class MovementAgentPathFollowerStandard : public MovementAgent, public IMovementQueryPathFollowing {
public:
    char pad30[0x1b0 - 0x30];
    BSTSmartPointer<BSPathingRequest> spRequest;
    BSTSmartPointer<BSPathingSolution> spPath;
    char pad1c0[0x1e4 - 0x1c0];
    float fNextActionParameter;
    char pad1e8[4];
    unsigned uiNextNodeWithAction;

private:
    float ComputeDistanceToCurrentGoal(float afParameter) const;
};

// src: PC_PDB_2019 0x14250a360
float MovementAgentPathFollowerStandard::ComputeDistanceToCurrentGoal(float afParameter) const {
    float fEndParameter = (float)(spPath->GetNumNodes() - 1);
    if (!spPath || uiNextNodeWithAction >= spPath->GetNumNodes() - 1) {
        if (spRequest && (spRequest->ucFlags83 & 3) != 1)
            fEndParameter = fNextActionParameter;
    }
    float fDistance;
    if (fEndParameter > afParameter)
        fDistance = spPath->ComputeDistanceBetweenParameters(afParameter, fEndParameter);
    else
        fDistance = 0.0f;
    if (!spPath->bIncompletePath && !spPath->bRequestGoalUnused && !((spRequest->ucFlags82 & 2) > 0) &&
        spPath->iLastLoadedVirtualNodeIndex == spPath->VirtualPathingNodes.size - 1) {
        const BSPathingNode *pLast = spPath->GetLastNode();
        NiPoint3A delta;
        delta.x = pLast->Location.x - spRequest->StartLocation.x;
        delta.y = pLast->Location.y - spRequest->StartLocation.y;
        delta.z = pLast->Location.z - spRequest->StartLocation.z;
        if (fabsf(delta.z) < spRequest->fGoalHalfHeight)
            fDistance += sqrtf(delta.y * delta.y + delta.x * delta.x);
        else
            fDistance += _mm_cvtss_f32(Length3(delta.vector()));
    }
    return fDistance;
}
}   // namespace f4m_14250a360

// @f4 0x14250a4e0
namespace f4m_14250a4e0 {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3() {}
  NiPoint3(const NiPoint3 &arPt) : x(arPt.x), y(arPt.y), z(arPt.z) {}
};
extern const NiPoint3 DAT_145c08da0;  // NiPoint3::ZERO

struct BSPathingNode {
  NiPoint3 Location;
  char pad0c[0x2b - 0xc];
  unsigned char ucFlags;
  char pad2c[0x48 - 0x2c];
};

class BSPathingSolution {
public:
  bool FindPointOnPathOnCylinder(const NiPoint3 &arCylinderCenter, float afCylinderRadius,
                                 float afCylinderHalfHeight, float afCurrentParameter,
                                 bool abForward, float &arfNewSplineT, NiPoint3 &arNewPoint,
                                 float afTolerance);
  unsigned GetNumNodes() const { return uiNodeCount; }
  const BSPathingNode *GetFirstNode() const { return uiNodeCount ? pNodes : 0; }
  const BSPathingNode *GetLastNode() const { return uiNodeCount == 0 ? 0 : &pNodes[uiNodeCount - 1]; }

  char pad00[0x90];
  BSPathingNode *pNodes;
  unsigned uiCapacity;
  unsigned pad9c;
  unsigned uiNodeCount;
};

class BSPathingRequest {
public:
  char pad00[0x88];
  float fGoalHalfHeight;
};

class BSNavmeshMath {
public:
  static float SqrLengthFromVerticalSegment(const NiPoint3 &arPoint, const NiPoint3 &arSegmentMidPoint,
                                            float afSegmentHalfHeight);
};

template <class T> class BSTSmartPointer {
public:
  T *pPtr;
  operator T *() const { return pPtr; }
  T *operator->() const { return pPtr; }
};

class MovementAgent {
public:
  virtual ~MovementAgent();
  char pad08[0x20];
};
class IMovementQueryPathFollowing {
public:
  virtual ~IMovementQueryPathFollowing();
  virtual void Query01() const;
  virtual void Query02() const;
  virtual void Query03() const;
  virtual void Query04() const;
  virtual void Query05() const;
  virtual void Query06() const;
  virtual void Query07() const;
  virtual bool GetGoalLocation(NiPoint3 &arGoalLocation, float &arfGoalRadius) const = 0;
};

class MovementAgentPathFollowerStandard : public MovementAgent, public IMovementQueryPathFollowing {
public:
  char pad30[0x1b0 - 0x30];
  BSTSmartPointer<BSPathingRequest> spRequest;
  BSTSmartPointer<BSPathingSolution> spPath;

private:
  float ComputePointOnGoalRadiusParameter() const;
};

// src: PC_PDB_2019 0x14250a4e0
float MovementAgentPathFollowerStandard::ComputePointOnGoalRadiusParameter() const {
  float fpointOnRadiusParameter = 0.0f;
  if (spPath && spRequest) {
    float flastParameter = (float)(spPath->GetNumNodes() - 1);
    float fdistFromLastNodeToPointOnRadius = 10.0f;
    NiPoint3 goalLocation;
    if (GetGoalLocation(goalLocation, fdistFromLastNodeToPointOnRadius) &&
        fdistFromLastNodeToPointOnRadius > 0.0f) {
      NiPoint3 ignorePoint3(DAT_145c08da0);
      fdistFromLastNodeToPointOnRadius -= 1.0f;
      float fhalfHeight = 0.0f;
      if (!(spPath->GetLastNode()->ucFlags & 0x10))
        fhalfHeight = spRequest->fGoalHalfHeight;
      if (!spPath->FindPointOnPathOnCylinder(goalLocation, fdistFromLastNodeToPointOnRadius, fhalfHeight,
                                             flastParameter, false, fpointOnRadiusParameter,
                                             ignorePoint3, 1.0f)) {
        if (BSNavmeshMath::SqrLengthFromVerticalSegment(spPath->GetFirstNode()->Location, goalLocation,
                                                        fhalfHeight) <
            fdistFromLastNodeToPointOnRadius * fdistFromLastNodeToPointOnRadius)
          fpointOnRadiusParameter = 0.0f;
        else
          fpointOnRadiusParameter = flastParameter;
      }
    }
  }
  return fpointOnRadiusParameter;
}
}   // namespace f4m_14250a4e0

// @f4 0x14250aeb0
namespace f4m_14250aeb0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
    uint8_t pad18[0x160];
    float m178; // +0x178
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void* vf4(void*);
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void* vf9(void*, float);
};

struct StackObj30
{
    float m0; // +0x0
    float m4; // +0x4
    float m8; // +0x8
};

struct StackObj20
{
    float m0; // +0x0
    float m4; // +0x4
    float m8; // +0x8
};

extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
unsigned char FUN_1424cbac0(void*);
float FUN_142936d50(float, float);

void FUN_14250aeb0(Object* apArg1)
{
    StackObj20 tmp;
    StackObj30 tmp2;
    Object2* value = apArg1->m10;
    tmp.m0 = DAT_145c08da0;
    tmp.m4 = DAT_145c08da4;
    tmp.m8 = DAT_145c08da8;
    tmp2.m0 = DAT_145c08da0;
    tmp2.m4 = DAT_145c08da4;
    tmp2.m8 = DAT_145c08da8;
    value->vf9(&tmp, DAT_145c08da0);
    apArg1->m10->vf4(&tmp2);
    unsigned char result3 = FUN_1424cbac0(apArg1->m10);
    float value5;
    if (result3 != 0)
    {
        value5 = tmp.m8;
    }
    else
    {
        value5 = 0.0f;
    }
    apArg1->m178 = value5 + tmp2.m8;
    if ((value5 + tmp2.m8) > 3.1415927f)
    {
        float result4 = FUN_142936d50((value5 + tmp2.m8) - -3.1415927f, 6.2831855f);
        apArg1->m178 = result4 - 3.1415927f;
        return;
    }
    if ((value5 + tmp2.m8) < -3.1415927f)
    {
        float result5 = FUN_142936d50((value5 + tmp2.m8) - -3.1415927f, 6.2831855f);
        apArg1->m178 = result5 + 3.1415927f;
    }
}
}   // namespace f4m_14250aeb0
