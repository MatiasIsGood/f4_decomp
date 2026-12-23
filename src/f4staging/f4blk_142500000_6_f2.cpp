// src/f4staging/f4blk_142500000_6_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <float.h>
#include "BSPathingLocation.h"
#include <math.h>
#include "BSTArray.h"
#include "NiPoint3.h"
#include "MemoryManager.h"
#include <intrin.h>

// @f4 0x1425060d0
namespace f4m_1425060d0 {
struct __declspec(align(16)) FollowVector {
  float x, y, z, w;
};
struct SamplePath {
  char pathHeader[0xa0];
  unsigned count;
  bool FUN_14249df60(float, float, bool, float *, FollowVector *, float);
  bool FUN_14249e0b0(float, FollowVector *);
  float FUN_14249f470(float, float, float, float, float, float);
};
struct MovementState;
struct MovementStateMethods {
  void *properties[5];
  float (*movementSpeed)(MovementState *);
  void *otherProperties[11];
  float (*pathingRadius)(MovementState *);
};
struct MovementState {
  MovementStateMethods *methods;
};
struct FollowBase {
  char baseHeader[0x10];
  MovementState *agent;
  char agentState[0x10];
};
struct FollowQuery {
  char queryHeader[0x168];
  float parameter;
  char followData[0x14];
  unsigned mode;
  void *request;
  SamplePath *path;
  bool canSample() const {
    return mode == 1 || mode == 2 || mode == 3 || mode == 4 || mode == 6 ||
           mode == 7 || mode == 8 || mode == 13 || mode == 15 || mode == 16 ||
           mode == 17;
  }
};
struct PathFollowerStandard : FollowBase, FollowQuery {};
void FUN_1424ebe50(float, float, float *, float *);
float FUN_141b8f780(const FollowVector *);
// src: MovementAgentPathFollowerStandard virtual table and IMovementState
// interface
bool FUN_1425060d0(FollowQuery *query, float requestedSpeed, float turn,
                   float turnSpeed, float acceleration, float limit,
                   float maxDistance, float *result) {
  bool success;
  if (query->canSample() && query->path && query->path->count) {
    PathFollowerStandard *follower = static_cast<PathFollowerStandard *>(query);
    float speed = follower->agent->methods->movementSpeed(follower->agent);
    if ((speed >= 5.f || requestedSpeed >= 5.f) && limit > 0.f &&
        acceleration > 0.f) {
      success = true;

      float time = 0, distance = 0;
      FUN_1424ebe50(speed, acceleration, &time, &distance);
      float minimum = follower->agent->methods->pathingRadius(follower->agent);
      minimum = minimum > 10.f ? minimum : 10.f;
      if (!(distance > minimum))
        distance = minimum;
      if (distance > maxDistance)
        distance = maxDistance;
      unsigned samples = static_cast<unsigned>(distance / minimum);
      samples = samples < 5 ? samples : 5u;
      *result = FLT_MAX;
      float step = distance / samples;
      float turnStep = step / speed * turnSpeed;
      float parameter = query->parameter;
      for (unsigned i = 0; i < samples && success; ++i) {
        float next = parameter;
        FollowVector position, direction;
        success = query->path->FUN_14249df60(parameter, step, true, &next,
                                             &position, 1.f) &&
                  query->path->FUN_14249e0b0(parameter, &direction) &&
                  (direction.x != 0.f || direction.y != 0.f);
        if (success) {
          SamplePath *path = query->path;
          float previous = *result;
          float value = path->FUN_14249f470(FUN_141b8f780(&direction), next,
                                            step, turn, turnSpeed, limit);
          *result = value < previous ? value : previous;
          parameter = next;
          if (turn >= 0.f) {
            turn -= turnStep;
            turn = turn > 0.f ? turn : 0.f;
          } else {
            turn += turnStep;
            turn = turn < 0.f ? turn : 0.f;
          }
        }
      }
    } else
      success = false;
  } else
    success = false;
  return success;
}
}   // namespace f4m_1425060d0

// @f4 0x142506b10
namespace f4m_142506b10 {
// One node of a pathing solution (size 0x48).  // src: PDB 1.10.155
struct BSPathingNode
{
    BSPathingLocation Location;     // +0x00
    void* spActionAtNode;           // +0x30
    NiPoint3 Tangent;               // +0x38
};

// The node block of a pathing solution: BSTArray<BSPathingNode, BSTAlignedHeapArrayAllocator<16>>.  // src: PDB 1.10.155
struct PathingNodeArray
{
    const BSPathingNode* pBuffer;    // +0x00
    unsigned int uiAllocationSize;   // +0x08
    unsigned int uiUnused;           // +0x0c
    unsigned int iSize;              // +0x10
};

// BSPathingSolution: the members and the call this function uses.  // src: PDB 1.10.155
struct BSPathingSolution
{
    float ComputeDistanceBetweenParameters(float fFromParameter, float fToParameter) const;   // FUN_14249d410

    int iRefCount;                              // +0x00
    char padVirtualPathingNodes[0x84];          // +0x04  VirtualPathingNodes
    int iFirstLoadedVirtualNodeIndex;           // +0x88
    int iLastLoadedVirtualNodeIndex;            // +0x8c
    PathingNodeArray CurrentPathingNodes;       // +0x90
    float fGoalRadius;                          // +0xa4
    bool bIncompletePath;                       // +0xa8
    bool bRequestGoalUnused;                    // +0xa9
};

// IMovementQueryPathFollowing: the visitor this function walks the nodes for.  // src: PDB 1.10.155
struct IMovementQueryPathFollowing
{
    struct INodeVisitor
    {
        virtual ~INodeVisitor();
        virtual int operator()(const BSPathingNode* pNode, float fParameter, float fDistance) = 0;
    };
};

struct BSPathingRequest;

// MovementAgentPathFollowerStandard: the members this function touches, at their offsets.  // src: PDB 1.10.155
class MovementAgentPathFollowerStandard
{
public:
    enum PATH_FOLLOWER_STATE
    {
        PLAYING_START_IDLE = 2,
        ROTATE_BEFORE_MOVING = 3,
        FOLLOWING_PATH_FIRST_HALF = 4,
        UNUSED_WAS_PICK_END_IDLE = 5,
        PLAYING_END_IDLE = 6,
        ROTATE_AFTER_MOVING = 7,
        WAITING_FOR_FULL_STOP = 8,
        PATH_INTERRUPTED = 9,
        LOADED_PATH_COMPLETE = 10,
        WAITING_FOR_PATH_UPDATE = 11,
        PATH_COMPLETE = 12,
        FOLLOWING_PATH_SECOND_HALF = 13,
        WAITING_TO_PLAY_PATH_START_IDLE = 14,
        DOING_SHORTCUT = 15,
        ROTATE_WHILE_MOVING_FIRST_HALF = 16,
        ROTATE_WHILE_MOVING_SECOND_HALF = 17,
    };

    // a virtual in the PDB (IMovementQueryPathFollowing's); declared plainly here, with the members at their offsets
    bool IterateOverNextNodes(IMovementQueryPathFollowing::INodeVisitor& arVisitor) const;

    char padStates[0x168];              // +0x000  bases, the follower states, the tweener output
    float fLastParameter;               // +0x168
    char padReference[0xc];             // +0x16c  MyID, pRegisterInterface
    char padLock[0x8];                  // +0x178  Lock
    PATH_FOLLOWER_STATE eState;         // +0x180
    unsigned int uiUnused;              // +0x184
    BSPathingRequest* spRequest;        // +0x188
    BSPathingSolution* spPath;          // +0x190
};

// src: PC_PDB_2019 0x142506b10
bool MovementAgentPathFollowerStandard::IterateOverNextNodes(IMovementQueryPathFollowing::INodeVisitor& arVisitor) const
{
    // Q14: one result flag computed from the whole condition and returned once (early returns give another epilogue
    // and the visitor's vtable in rax instead of r8)
    bool bResult = (eState == 1 || eState == PLAYING_START_IDLE || eState == ROTATE_BEFORE_MOVING ||
                    eState == FOLLOWING_PATH_FIRST_HALF || eState == PLAYING_END_IDLE || eState == ROTATE_AFTER_MOVING ||
                    eState == WAITING_FOR_FULL_STOP || eState == FOLLOWING_PATH_SECOND_HALF || eState == DOING_SHORTCUT ||
                    eState == ROTATE_WHILE_MOVING_FIRST_HALF || eState == ROTATE_WHILE_MOVING_SECOND_HALF) &&
                   spPath && spPath->CurrentPathingNodes.iSize != 0;
    if (bResult)
    {
        float fParameter = fLastParameter;
        unsigned int uiNode = (unsigned int)ceil(fParameter);
        float fDistance = 0.0f;
        bool bContinue = true;
        while (bContinue && uiNode < spPath->CurrentPathingNodes.iSize)
        {
            const BSPathingNode* pNode = &spPath->CurrentPathingNodes.pBuffer[uiNode];
            float fNodeParameter = (float)uiNode;
            fDistance += spPath->ComputeDistanceBetweenParameters(fParameter, fNodeParameter);
            fParameter = fNodeParameter;
            ++uiNode;
            bContinue = arVisitor(pNode, fNodeParameter, fDistance) != 0;
        }
    }
    return bResult;
}
}   // namespace f4m_142506b10

// @f4 0x142506d40
namespace f4m_142506d40 {
class BSPathingNode {
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28;
    class MovementMessage* spActionAtNode;
    NiPoint3 Tangent;
};

class BSPathingSolution {
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88;
    BSTArrayHeapAllocator nodes;
    BSTArrayBase nodeCount;
    BSPathingNode const* GetNode(unsigned int index) const {
        return index < nodeCount.size ? static_cast<BSPathingNode const*>(nodes.data) + index : 0;
    }
};

class MovementAgent {
public:
    virtual ~MovementAgent();
    uint64_t unk08, unk10;
};
class IMovementPlannerAgent { public: virtual ~IMovementPlannerAgent(); };
class IMovementPathManagerAgent { public: virtual ~IMovementPathManagerAgent(); };
class IMovementQueryPathFollowing {
public:
    virtual BSPathingNode const* GetNextNode() const;
};
class MovementAgentPathFollowerStandard : public MovementAgent, public IMovementPlannerAgent,
    public IMovementPathManagerAgent, public IMovementQueryPathFollowing {
public:
    virtual BSPathingNode const* GetNextNode() const;
    uint64_t unk30, unk38, unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0, unkB8;
    uint64_t unkC0, unkC8, unkD0, unkD8, unkE0, unkE8, unkF0, unkF8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168;
    NiPoint3 LastMovementEuler;
    float unk17C;
    NiPoint3 LastPointOnPath;
    float unk18C;
    float fLastParameter;
    unsigned int MyID;
    class IMovementControllerRegisterInterface* pRegisterInterface;
    uint64_t Lock;
    unsigned int eState;
    class BSPathingRequest* spRequest;
    BSPathingSolution* spPath;
    bool IsUsingDetailedPath() const {
        return (eState == 1 || eState == 2 || eState == 3 || eState == 4 ||
                eState == 6 || eState == 7 || eState == 8 || eState == 13 ||
                eState == 15 || eState == 16 || eState == 17) && spPath && spPath->nodeCount.size;
    }
};

// src: PC_PDB_2019 0x142506d40
BSPathingNode const* MovementAgentPathFollowerStandard::GetNextNode() const
{
    if (IsUsingDetailedPath()) {
        unsigned int index = static_cast<unsigned int>(ceilf(fLastParameter + 0.0001f));
        return spPath->GetNode(index);
    }
    return 0;
}
}   // namespace f4m_142506d40

// @f4 0x142506de0
namespace f4m_142506de0 {
class BSPathingNode {
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28;
    class MovementMessage* spActionAtNode;
    NiPoint3 Tangent;
};

class BSPathingSolution {
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88;
    BSTArrayHeapAllocator nodes;
    BSTArrayBase nodeCount;
    BSPathingNode const* GetNode(unsigned int index) const {
        return index < nodeCount.size ? static_cast<BSPathingNode const*>(nodes.data) + index : 0;
    }
};

class MovementAgent {
public:
    virtual ~MovementAgent();
    uint64_t unk08, unk10;
};
class IMovementPlannerAgent { public: virtual ~IMovementPlannerAgent(); };
class IMovementPathManagerAgent { public: virtual ~IMovementPathManagerAgent(); };
class IMovementQueryPathFollowing {
public:
    virtual BSPathingNode const* GetLastNode() const;
};
class MovementAgentPathFollowerStandard : public MovementAgent, public IMovementPlannerAgent,
    public IMovementPathManagerAgent, public IMovementQueryPathFollowing {
public:
    virtual BSPathingNode const* GetLastNode() const;
    uint64_t unk30, unk38, unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0, unkB8;
    uint64_t unkC0, unkC8, unkD0, unkD8, unkE0, unkE8, unkF0, unkF8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168;
    NiPoint3 LastMovementEuler;
    float unk17C;
    NiPoint3 LastPointOnPath;
    float unk18C;
    float fLastParameter;
    unsigned int MyID;
    class IMovementControllerRegisterInterface* pRegisterInterface;
    uint64_t Lock;
    unsigned int eState;
    class BSPathingRequest* spRequest;
    BSPathingSolution* spPath;
    bool IsUsingDetailedPath() const {
        return (eState == 1 || eState == 2 || eState == 3 || eState == 4 ||
                eState == 6 || eState == 7 || eState == 8 || eState == 13 ||
                eState == 15 || eState == 16 || eState == 17) && spPath && spPath->nodeCount.size;
    }
};

// src: PC_PDB_2019 0x142506de0
BSPathingNode const* MovementAgentPathFollowerStandard::GetLastNode() const
{
    if (IsUsingDetailedPath()) {
        unsigned int index = static_cast<unsigned int>(floorf(fLastParameter + 0.0001f));
        return spPath->GetNode(index);
    }
    return 0;
}
}   // namespace f4m_142506de0

// @f4 0x142506f30
namespace f4m_142506f30 {
class __declspec(align(16)) NiPoint3A : public NiPoint3 {
public:
  float w;
  NiPoint3A &operator=(const NiPoint3A &rhs) {
    _mm_store_ps(&x, _mm_load_ps(&rhs.x));
    return *this;
  }
  NiPoint3A operator-(const NiPoint3A &rhs) const {
    NiPoint3A result;
    _mm_store_ps(&result.x, _mm_sub_ps(_mm_load_ps(&x), _mm_load_ps(&rhs.x)));
    return result;
  }
};
class IMovementState {
public:
  virtual ~IMovementState();
  virtual unsigned DoGetNumericID() const;
  virtual void DoGetPathingLocation(class BSPathingLocation &) const;
  virtual void DoGetLocation(NiPoint3 &) const throw();
};
class MovementAgent {
public:
  virtual ~MovementAgent();
  void *controller;
  IMovementState *pMovementState;
};
class IMovementPlannerAgent {
public:
  virtual ~IMovementPlannerAgent();
};
class IMovementPathManagerAgent {
public:
  virtual ~IMovementPathManagerAgent();
};
class IMovementQueryPathFollowing {
public:
  virtual ~IMovementQueryPathFollowing();
  virtual void unresolved_vfunc_1();
  virtual void unresolved_vfunc_2();
  virtual void unresolved_vfunc_3();
  virtual void unresolved_vfunc_4();
  virtual void unresolved_vfunc_5();
  virtual void unresolved_vfunc_6();
  virtual void unresolved_vfunc_7();
  virtual bool GetCurrentGoalAndRadius(NiPoint3 &, float &) const throw();
};
class IMovementSetPathFollowing {
public:
  enum STOP_MOVING_PREFERENCE { Immediate, AtGoal };
  enum STOP_MOVING_RESULT { NoChange, Completed, Interrupted };
  virtual ~IMovementSetPathFollowing();
  virtual STOP_MOVING_RESULT StopMoving(STOP_MOVING_PREFERENCE) throw();
};
class BSReadWriteLock {
public:
  unsigned owner, state;
  void LockForWrite() throw();
  void UnlockWrite() throw();
};
struct WriteGuard {
  BSReadWriteLock *lock;
  WriteGuard(BSReadWriteLock &l) : lock(&l) { l.LockForWrite(); }
  ~WriteGuard() throw() {
    if (lock)
      lock->UnlockWrite();
  }
};
class BSPathingRequest {
public:
  virtual ~BSPathingRequest() throw();
  long refCount;
  char requestData[0x7c];
  float fZDelta;
};
class BSPathingSolution;
extern void FUN_14249c4f0(BSPathingSolution *) throw();
class BSPathingSolution {
public:
  ~BSPathingSolution() throw() { FUN_14249c4f0(this); }
  static void operator delete(void *ptr) throw() {
    MemoryManager::Instance().Deallocate(ptr, false);
  }
  long refCount;
  char pathData[0x8c];
  BSTArrayHeapAllocator nodesAllocator;
  BSTArrayBase CurrentPathingNodes;
  char nodeState[8];
  bool bIncompletePath;
};
class PathIdleData;
extern void FUN_14250c270(PathIdleData *) throw();
class MovementAgentPathFollowerStandard : public MovementAgent,
                                          public IMovementPlannerAgent,
                                          public IMovementPathManagerAgent,
                                          public IMovementQueryPathFollowing,
                                          public IMovementSetPathFollowing {
public:
  char pathFollowerStates[0x158];
  float fLastParameter;
  unsigned MyID;
  void *pRegisterInterface;
  BSReadWriteLock Lock;
  unsigned eState;
  BSPathingRequest *spRequest;
  BSPathingSolution *spPath;
  PathIdleData *spStoredIdle;

private:
  bool IsFollowingPath() const {
    return eState == 1 || eState == 2 || eState == 3 || eState == 4 ||
           eState == 6 || eState == 7 || eState == 8 || eState == 13 ||
           eState == 15 || eState == 16 || eState == 17;
  }
  bool ShouldRotateAtGoal() const throw();
  void StartRotatingTowardsGoal() throw();
  void StartLoadedPathCompleteState() throw();
  void StartPathInterruptedState() throw();
  void FlushStoredIdle() throw();

public:
  virtual STOP_MOVING_RESULT StopMoving(STOP_MOVING_PREFERENCE) throw();
};
// src: PC_PDB_2019 0x142506f30
IMovementSetPathFollowing::STOP_MOVING_RESULT
MovementAgentPathFollowerStandard::StopMoving(
    STOP_MOVING_PREFERENCE aePreference) throw() {
  WriteGuard guard(Lock);
  STOP_MOVING_RESULT result = NoChange;
  if (IsFollowingPath()) {
    if (spPath && spPath->CurrentPathingNodes.size) {
      NiPoint3A location, goalPoint;
      pMovementState->DoGetLocation(location);
      float fgoalRadius = 0.0f;
      if (!GetCurrentGoalAndRadius(goalPoint, fgoalRadius))
        goalPoint = location;
      NiPoint3A deltaToGoal = goalPoint - location;
      if (sqrtf(deltaToGoal.y * deltaToGoal.y + deltaToGoal.x * deltaToGoal.x) <
              fgoalRadius &&
          fabsf(deltaToGoal.z) < spRequest->fZDelta) {
        if (eState != 6) {
          if (ShouldRotateAtGoal() && !spPath->bIncompletePath)
            StartRotatingTowardsGoal();
          else
            StartLoadedPathCompleteState();
          if (PathIdleData *idle = spStoredIdle) {
            spStoredIdle = 0;
            FUN_14250c270(idle);
          }
        }
        result = Completed;
      } else if (aePreference == Immediate) {
        if (BSPathingRequest *request = spRequest) {
          spRequest = 0;
          if (!_InterlockedDecrement(&request->refCount))
            delete request;
        }
        if (BSPathingSolution *path = spPath) {
          spPath = 0;
          if (!_InterlockedDecrement(&path->refCount)) {
            delete path;
          }
        }
        fLastParameter = 0.0f;
        StartPathInterruptedState();
        FlushStoredIdle();
        result = Interrupted;
      }
    }
  }
  return result;
}
}   // namespace f4m_142506f30
