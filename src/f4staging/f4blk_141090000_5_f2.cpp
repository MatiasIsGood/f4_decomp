// src/f4staging/f4blk_141090000_5_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <math.h>
#include <type_traits>
#include <xmmintrin.h>
#include "BSTArray.h"

// @f4 0x141095da0
namespace f4m_141095da0 {
// src: PC_PDB_2019 NiPoint3; Cartesian components.
class NiPoint3
{
public:
    float GetZAngleFromVector() const;

    float Length() const
    {
        return sqrtf(x * x + y * y + z * z);
    }

    float x;
    float y;
    float z;
};

// src: reasoned from the aligned reference position and its SIMD subtraction.
class __declspec(align(16)) NiPoint3A : public NiPoint3
{
public:
    NiPoint3 operator-(const NiPoint3A& other) const
    {
        const __m128 difference = _mm_sub_ps(_mm_load_ps(&x), _mm_load_ps(&other.x));
        NiPoint3 result = {difference.m128_f32[0], difference.m128_f32[1], difference.m128_f32[2]};
        return result;
    }

private:
    float w;
};

// src: PC_PDB_2019 BSPointerHandle<Actor>; the handle is copied by value.
template <int IndexBits, int VersionBits>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& other) throw() : bits(other.bits) {}

private:
    unsigned int bits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle(const BSPointerHandle& other) throw() : Handle(other) {}
};

// src: PC_PDB_2019 TESObjectREFR base of Actor; form ID and aligned position.
class TESForm
{
public:
    std::aligned_storage<0x14, 4>::type formHeader;
    unsigned int formID;
    std::aligned_storage<0x8, 8>::type formMetadata;
};

class TESObjectREFR : public TESForm
{
public:
    std::aligned_storage<0xa0, 8>::type referenceState;
    NiPoint3A rotation;
    NiPoint3A position;
};

// src: PC_PDB_2019 Actor.
class Actor : public TESObjectREFR
{
public:
    BSPointerHandle<Actor> GetActorHandle();
    float GetAimHeading() const;
};

// src: reasoned from the intrusive reference count and virtual deletion.
class CombatTargetLocation
{
public:
    virtual ~CombatTargetLocation();
    virtual void DeleteThis() throw();

    void IncRefCount() throw() { _InterlockedIncrement(&refCount); }

    void DecRefCount() throw()
    {
        if (_InterlockedDecrement(&refCount) == 0)
            DeleteThis();
    }

private:
    long refCount;
};

// src: PC_PDB_2019 NiPointer<CombatTargetLocation>.
template <class T>
class NiPointer
{
public:
    NiPointer& operator=(T* object) throw()
    {
        T* previous = m_pObject;
        if (previous != object)
        {
            if (object)
                object->IncRefCount();
            m_pObject = object;
            if (previous)
                previous->DecRefCount();
        }
        return *this;
    }

    operator T*() const throw() { return m_pObject; }

private:
    T* m_pObject;
};

// src: PC_PDB_2019 pathing routines and location destructor.
class BSPathingLocation
{
public:
    ~BSPathingLocation() throw();
    bool HasNavMeshData() const throw();

private:
    std::aligned_storage<0x30, 8>::type locationState;
};

class Pathing
{
public:
    BSPathingLocation MakePathingLocation(const Actor* actor) throw();
};

class CombatUtilities
{
public:
    static bool CheckNavmeshLineOfSight(BSPathingLocation& location, const NiPoint3& point) throw();
};

extern const float DAT_145ad85c4;
extern const float DAT_145ad85d4;

// src: reasoned from wrapping headings to a full turn.
inline float NormalizeAngle(float angle)
{
    float wrapped = fmodf(angle, DAT_145ad85c4);
    if (wrapped < 0.0f)
        wrapped += DAT_145ad85c4;
    return wrapped;
}

// src: PC_PDB_2019 CombatTargetLocationAngle; center, width and wrapped bounds.
class CombatTargetLocationAngle
{
public:
    CombatTargetLocationAngle(float angle, float width)
    {
        angularWidth = width;
        center = angle;
        width *= 0.5f;
        minimum = NormalizeAngle(angle - width);
        maximum = NormalizeAngle(width + angle);
    }

private:
    float center;
    float angularWidth;
    float minimum;
    float maximum;
};

// src: PC_PDB_2019 combat reservation routines.
class CombatTargetMap
{
public:
    bool CanReserveTarget(unsigned int targetID, BSPointerHandle<Actor> actor,
                          const CombatTargetLocationAngle& angle) const;
    CombatTargetLocation* ReserveTarget(unsigned int targetID, BSPointerHandle<Actor> actor,
                                        const CombatTargetLocationAngle& angle, const NiPoint3& displacement) throw();
};

class CombatTargetLocationSearch
{
public:
    static float CalculateActorWidth(Actor* actor, float distance);
};

extern Pathing* DAT_1458cd038;
extern CombatTargetMap* DAT_145ad8390;

class CombatTargetMapUtilities
{
public:
    static bool ReserveCurrentLocation(Actor* apActor, Actor* apTarget,
                                       NiPointer<CombatTargetLocation>& arspTargetLocation);
};

// src: PC_PDB_2019 0x141095da0
bool CombatTargetMapUtilities::ReserveCurrentLocation(Actor* apActor, Actor* apTarget,
                                                      NiPointer<CombatTargetLocation>& arspTargetLocation)
{
    bool reserved = false;
    NiPoint3 vec = apActor->position - apTarget->position;
    float width = CombatTargetLocationSearch::CalculateActorWidth(apActor, vec.Length());
    BSPointerHandle<Actor> hactor = apActor->GetActorHandle();

    float heading;
    if (vec.x == 0.0f && vec.y == 0.0f)
        heading = NormalizeAngle(apActor->GetAimHeading() - DAT_145ad85d4);
    else
        heading = vec.GetZAngleFromVector();

    CombatTargetLocationAngle angle(heading, width);
    if (DAT_145ad8390->CanReserveTarget(apTarget->formID, hactor, angle))
    {
        BSPathingLocation targetPathingLocation = DAT_1458cd038->MakePathingLocation(apTarget);
        if (CombatUtilities::CheckNavmeshLineOfSight(targetPathingLocation, apActor->position))
        {
            arspTargetLocation = DAT_145ad8390->ReserveTarget(apTarget->formID, hactor, angle, vec);
            reserved = arspTargetLocation != 0;
        }
        else if (!targetPathingLocation.HasNavMeshData())
        {
            reserved = true;
        }
    }
    return reserved;
}
}   // namespace f4m_141095da0

// @f4 0x141095ff0
namespace f4m_141095ff0 {
class NiPoint3 {
public:
  float x, y, z;
  void operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
  }
  float distanceSquared(const NiPoint3 &p) const {
    float dx = x - p.x, dy = y - p.y, dz = z - p.z;
    return dx * dx + dy * dy + dz * dz;
  }
};
class BSPathingAvoidNode {
public:
  enum AVOID_NODE_TYPE { kAvoidTargetArc = 3 };
  NiPoint3 Point1, Point2;
  float fRadius, fCost;
  AVOID_NODE_TYPE eType;
};
class BSPathingLocation {
public:
  NiPoint3 Location;
  void *pNavMesh;
  void *pNavMeshes;
  void *spCell;
  unsigned short usTriangle;
  unsigned char uiFlags, uiClientData;
};
class BSPathingGoal {
public:
  void SetPointToFace(const NiPoint3 &, float);
  void switchFlags(unsigned char clear, unsigned char set) {
    Location.uiClientData &= ~clear;
    Location.uiClientData |= set;
  }
  NiPoint3 TargetPoint;
  float fTargetAngleTolerance;
  BSPathingLocation Location;
  float fZDelta, fGoalRadius, fNormalizedSpeedAtGoal;
};
class BSPathingRequest {
public:
  void RemoveAvoidNodes(BSPathingAvoidNode::AVOID_NODE_TYPE);
  char header[16];
  BSPathingLocation Start;
  char startParameters[8];
  BSPathingGoal Goal;
  char restrictionsAndParameters[40];
  float actorRadius;
};
class CombatPathingRequest : public BSPathingRequest {
public:
  void AddAvoidNode(const BSPathingAvoidNode &);
  BSPathingLocation &start() { return Start; }
  BSPathingLocation &goal() { return Goal.Location; }
};

class BSPathingSolution {
public:
  char pathData[0xad];
  bool bRequestGoalUnused;
};
class CombatPathBuilder {
public:
  void *dispatch;
  CombatPathingRequest *spRequest;
  BSPathingSolution *spSolution;
};
class CombatNavmeshSearch {
public:
  char searchData[0x168];
  CombatPathBuilder *pBuilder;
  CombatPathingRequest *spRequest;
  char nodeAndLinkData[0x50];
  int eState;
};
struct GoalArray : BSTArrayHeapAllocator, BSTArrayBase {
  void clear() {
    if (data)
      size = 0;
  }
};
class CombatTargetLocationSearch {
public:
  bool CalculateGoalLocations(const CombatNavmeshSearch *);
  virtual ~CombatTargetLocationSearch();
  virtual void DeleteThis();
  long refCount;
  void DecRefCount() {
    unsigned newCount = _InterlockedDecrement(&refCount);
    if (!newCount)
      DeleteThis();
  }
  void *pTargetLocationSearchResult;
  GoalArray GoalTriangleKeyArray, GoalLocationArray;
  unsigned hActor, hTarget, uiTargetID;
  NiPoint3 TargetLocation;
  float fDistance, fActorSize;
  int eState;
};
class Pathing {
public:
  bool CheckLocationsConnected(BSPathingLocation &, BSPathingLocation &) const;
};
extern Pathing *DAT_1458cd038;
class CombatTargetMap;
extern CombatTargetMap *DAT_145ad8390;
extern float DAT_143720108, DAT_14371c2f0, DAT_145ad85b0, DAT_143720138;
class CombatPathingGoalPolicyStandard {
public:
  void Setup(CombatNavmeshSearch *);

protected:
  CombatNavmeshSearch *pSearch;
  char goal[32];
};
class CombatPathingGoalPolicyFindTargetLocation
    : public CombatPathingGoalPolicyStandard {
public:
  CombatTargetLocationSearch *spTargetLocationSearch;
  void Setup(CombatNavmeshSearch *apSearch);
};
class CombatTargetArc;
struct VisitTarget {
  CombatPathingRequest *&request;
  CombatPathingGoalPolicyFindTargetLocation *policy;
  VisitTarget(CombatPathingRequest *&request,
              CombatPathingGoalPolicyFindTargetLocation *policy)
      : request(request), policy(policy) {}
  int operator()(const CombatTargetArc &) const;
};
class CombatTargetMap {
public:
  void FUN_141098070(unsigned, const VisitTarget &) const;
};

// src: PC_PDB_2019 0x141095ff0
void CombatPathingGoalPolicyFindTargetLocation::Setup(
    CombatNavmeshSearch *apSearch) {
  CombatPathingGoalPolicyStandard::Setup(apSearch);
  CombatPathingRequest *prequest = pSearch->spRequest;
  BSPathingLocation &start = prequest->Start;
  BSPathingLocation &goal = prequest->Goal.Location;
  goal.uiClientData &= ~12;
  prequest->Goal.switchFlags(1, 2);
  CombatTargetLocationSearch *search = spTargetLocationSearch;
  search->GoalTriangleKeyArray.clear();
  search->GoalLocationArray.clear();
  search->eState = 0;
  if (start.Location.distanceSquared(goal.Location) <
          DAT_143720108 * DAT_143720108 &&
      DAT_1458cd038->CheckLocationsConnected(prequest->start(),
                                             prequest->goal())) {
    if (spTargetLocationSearch->CalculateGoalLocations(apSearch)) {
      prequest->Goal.switchFlags(2, 1);
      prequest->Goal.SetPointToFace(goal.Location,
                                    DAT_145ad85b0 * DAT_14371c2f0);
      pSearch->pBuilder->spSolution->bRequestGoalUnused = true;
      search = spTargetLocationSearch;
      float reach = search->fDistance;
      if (start.Location.distanceSquared(search->TargetLocation) >
          reach * reach) {
        prequest->RemoveAvoidNodes(BSPathingAvoidNode::kAvoidTargetArc);
        search = spTargetLocationSearch;
        float radius =
            search->fDistance - prequest->actorRadius + DAT_143720138;
        radius = radius > 10.0f ? radius : 10.0f;
        BSPathingAvoidNode node;
        node.Point1 = search->TargetLocation;
        node.fRadius = radius;
        node.fCost = 1.0f;
        node.eType = BSPathingAvoidNode::kAvoidTargetArc;
        prequest->AddAvoidNode(node);
        unsigned targetID = spTargetLocationSearch->uiTargetID;
        DAT_145ad8390->FUN_141098070(targetID, VisitTarget(prequest, this));
      }
      return;
    }
    if (spTargetLocationSearch->eState == 2)
      pSearch->eState = 2;
  }
  search = spTargetLocationSearch;
  if (search) {
    spTargetLocationSearch = 0;
    search->DecRefCount();
  }
}
}   // namespace f4m_141095ff0
