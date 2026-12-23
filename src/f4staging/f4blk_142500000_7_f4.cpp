// src/f4staging/f4blk_142500000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x142507460
namespace f4m_142507460 {
class BSPathingRequest;
class BSPathingSolution {
public:
  bool IsValid() const throw();
};
class IMovementPlayIdleResult {
public:
  virtual ~IMovementPlayIdleResult() throw();
  virtual void OnIdleResult();
  virtual unsigned AddRef() = 0;
  virtual unsigned Release() = 0;
};
struct PlayIdlePtr {
  IMovementPlayIdleResult *ptr;
  PlayIdlePtr(IMovementPlayIdleResult *p) : ptr(p) {
    if (p)
      p->AddRef();
  }
  ~PlayIdlePtr() throw() {
    IMovementPlayIdleResult *p = ptr;
    if (p && !p->Release())
      delete p;
  }
};
class BSPathingStreamRead {
public:
  virtual ~BSPathingStreamRead();
  virtual void ReadFloat(float &) = 0;
  virtual void ReadDouble(double &) = 0;
  virtual void ReadInt(int &) = 0;
  virtual void ReadUnsigned(unsigned &) = 0;
  virtual void ReadShort(short &) = 0;
  virtual void ReadUShort(unsigned short &) = 0;
  virtual void ReadChar(char &) = 0;
  virtual void ReadByte(unsigned char &) = 0;
  virtual void ReadString(void *) = 0;
  virtual void ReadBool(bool &) = 0;
  virtual void ReadLocation(void *) = 0;
  virtual void ReadNode(void *) = 0;
  virtual void ReadRequest(BSPathingRequest *&) = 0;
  virtual void ReadSolution(BSPathingSolution *&) = 0;
  virtual void ReadIdleResult(PlayIdlePtr &) = 0;
  virtual void ReadAction(void *) = 0;
  virtual void ReadSpeed(void *) = 0;
  virtual void ReadParameter(void *) = 0;
  virtual unsigned GetVersion() const = 0;
  template <class T> void ReadEnum(T &e) {
    unsigned raw;
    ReadUnsigned(raw);
    e = static_cast<T>(raw);
  }
};
struct MovementPoint {
  float x, y, z;
  void Read(BSPathingStreamRead &s) {
    s.ReadFloat(x);
    s.ReadFloat(y);
    s.ReadFloat(z);
  }
};
struct MovementPointAligned : MovementPoint {
  float w;
};
class MemoryManager {
public:
  void *Allocate(size_t, unsigned, bool) throw();
};
extern MemoryManager DAT_1438cc980;
extern unsigned DAT_1438cce00;
extern void FUN_141b0f450(char *, unsigned *) throw();
class PathIdleData {
public:
  long refCount;
  char idleData[396];
  PathIdleData() throw();
  void Read(BSPathingStreamRead &) throw();
  static void *operator new(size_t size) throw() {
    if (DAT_1438cce00 != 2)
      FUN_141b0f450(reinterpret_cast<char *>(&DAT_1438cc980), &DAT_1438cce00);
    return DAT_1438cc980.Allocate(size, 0, false);
  }
};
extern void FUN_14250c270(PathIdleData *) throw();
struct StoredIdle {
  PathIdleData *ptr;
  void operator=(PathIdleData *p) {
    PathIdleData *old = ptr;
    if (p != old) {
      if (p)
        _InterlockedIncrement(&p->refCount);
      ptr = p;
      FUN_14250c270(old);
    }
  }
};
struct IdleController {
  struct Methods {
    void *methods[5];
    void (*ClearIdle)(IdleController *);
  } *methods;
};
struct IMovementControllerRegisterInterface {
  struct Methods {
    void *methods[3];
    IdleController *(*GetInterface)(IMovementControllerRegisterInterface *,
                                    const void *);
  } *methods;
};
extern const char DAT_146594690[];
class BSScrapArrayAllocator {
public:
  void *pScrapHeap, *pBuffer;
  unsigned uiAllocSize;
  void Deallocate() throw();
};
extern void FUN_141b10fc0(BSTArrayBase *) throw();
struct Mapper;
extern void FUN_142567940(Mapper *) throw();
extern const void *DAT_143030cb0[];
struct Mapper {
  const void **table;
  struct Mapping : BSScrapArrayAllocator, BSTArrayBase {
  } entries;
  Mapper(const void *, const void *, const void *) throw();
  ~Mapper() throw() {
    table = DAT_143030cb0;
    if (entries.pBuffer) {
      entries.Deallocate();
      entries.size = 0;
    }
    FUN_141b10fc0(&entries);
    FUN_142567940(this);
  }
};
struct IPathFollowerState {
  struct Methods {
    void *other[3];
    void (*LoadGame)(IPathFollowerState *, BSPathingStreamRead &, Mapper &);
  } *methods;
  void LoadGame(BSPathingStreamRead &stream, Mapper &mapper) {
    methods->LoadGame(this, stream, mapper);
  }
};
template <unsigned N> struct FollowerState : IPathFollowerState {
  char stateData[N - 8];
};
struct EndFunctor {
  struct Methods {
    void *other[3];
    void (*LoadGame)(EndFunctor *, BSPathingStreamRead &);
  } *methods;
  void LoadGame(BSPathingStreamRead &stream) {
    methods->LoadGame(this, stream);
  }
};
struct MovementAgent {
  virtual void LoadGame(BSPathingStreamRead &);
  char agentData[16];
};
struct IMovementPlannerAgent {
  virtual ~IMovementPlannerAgent();
};
struct IMovementPathManagerAgent {
  virtual ~IMovementPathManagerAgent();
  virtual void path1();
  virtual void path2();
  virtual void path3();
  virtual void path4();
  virtual void path5();
  virtual void InvalidatePath() = 0;
};
struct IMovementQueryPathFollowing {
  virtual ~IMovementQueryPathFollowing();
};
struct IMovementSetPathFollowing {
  virtual ~IMovementSetPathFollowing();
};
struct IMovementHandlerAgent {
  virtual ~IMovementHandlerAgent();
};
struct IMovementTweenerAgent {
  virtual ~IMovementTweenerAgent();
};
class MovementAgentPathFollowerStandard : public MovementAgent,
                                          public IMovementPlannerAgent,
                                          public IMovementPathManagerAgent,
                                          public IMovementQueryPathFollowing,
                                          public IMovementSetPathFollowing,
                                          public IMovementPlayIdleResult,
                                          public IMovementHandlerAgent,
                                          public IMovementTweenerAgent {
public:
  FollowerState<24> PlayIdleState;
  FollowerState<40> TurnToAngleState;
  FollowerState<64> FollowPathToParameterState;
  FollowerState<48> KeepLastDirectionState;
  FollowerState<40> ShortcutState;
  EndFunctor ParameterReachedFunctor;
  void *parameterData;
  EndFunctor GoalReachedFunctor;
  void *goalData;
  EndFunctor StoppedMovingFunctor;
  struct {
    MovementPoint movement, rotation;
    char status[8];
  } TweenerOutput;
  MovementPointAligned LastMovementEuler, LastPointOnPath;
  float fLastParameter;
  unsigned MyID;
  IMovementControllerRegisterInterface *pRegisterInterface;
  unsigned __int64 Lock;
  enum PATH_FOLLOWER_STATE : int {} eState;
  BSPathingRequest *spRequest;
  BSPathingSolution *spPath;
  StoredIdle spStoredIdle;
  void *spPathDebugGeometry, *spCurrentStateDebugGeometry;
  IPathFollowerState *pCurrentState;
  float fPointOnRadiusParameter, fNextActionParameter, fNextActionSpeed;
  unsigned uiNextNodeWithAction, uiPathWaitForUpdateFrameCount;
  enum CANNED_TURN_STATE : int {} eCannedTurnState;
  bool bNextActionNormalized;
  virtual void LoadGame(BSPathingStreamRead &);
};
// src: PC_PDB_2019 0x142507460
void MovementAgentPathFollowerStandard::LoadGame(
    BSPathingStreamRead &arStream) {
  arStream.ReadEnum(eState);
  arStream.ReadRequest(spRequest);
  arStream.ReadSolution(spPath);
  LastMovementEuler.Read(arStream);
  LastPointOnPath.Read(arStream);
  arStream.ReadFloat(fLastParameter);
  PlayIdlePtr spthisAsPlayIdleResult(this);
  arStream.ReadIdleResult(spthisAsPlayIdleResult);
  arStream.ReadFloat(fPointOnRadiusParameter);
  arStream.ReadFloat(fNextActionParameter);
  arStream.ReadFloat(fNextActionSpeed);
  if (arStream.GetVersion() >= 28)
    arStream.ReadBool(bNextActionNormalized);
  else
    bNextActionNormalized = false;
  arStream.ReadUnsigned(uiNextNodeWithAction);
  arStream.ReadEnum(eCannedTurnState);
  TweenerOutput.movement.Read(arStream);
  TweenerOutput.rotation.Read(arStream);
  bool bsavedStoredIdle = false;
  if (arStream.GetVersion() >= 22) {
    arStream.ReadBool(bsavedStoredIdle);
    if (bsavedStoredIdle) {
      spStoredIdle = new PathIdleData();
      spStoredIdle.ptr->Read(arStream);
    }
  } else {
    if (pRegisterInterface) {
      IdleController *controller = pRegisterInterface->methods->GetInterface(
          pRegisterInterface, DAT_146594690);
      if (controller)
        controller->methods->ClearIdle(controller);
    }
    spStoredIdle = 0;
  }
  ParameterReachedFunctor.LoadGame(arStream);
  GoalReachedFunctor.LoadGame(arStream);
  StoppedMovingFunctor.LoadGame(arStream);
  Mapper mapper(&ParameterReachedFunctor, &GoalReachedFunctor,
                &StoppedMovingFunctor);
  PlayIdleState.LoadGame(arStream, mapper);
  FollowPathToParameterState.LoadGame(arStream, mapper);
  TurnToAngleState.LoadGame(arStream, mapper);
  KeepLastDirectionState.LoadGame(arStream, mapper);
  ShortcutState.LoadGame(arStream, mapper);
  switch (static_cast<int>(eState)) {
  case 2:
  case 6:
    pCurrentState = &PlayIdleState;
    break;
  case 3:
  case 7:
  case 16:
  case 17:
    pCurrentState = &TurnToAngleState;
    break;
  case 4:
  case 13:
    pCurrentState = &FollowPathToParameterState;
    break;
  case 8:
  case 9:
  case 10:
  case 11:
    pCurrentState = &KeepLastDirectionState;
    break;
  case 15:
    pCurrentState = &ShortcutState;
    break;
  default:
    pCurrentState = 0;
  }
  uiPathWaitForUpdateFrameCount = 0;
  if (spPath && !spPath->IsValid())
    InvalidatePath();
}
}   // namespace f4m_142507460

// @f4 0x142507c50
namespace f4m_142507c50 {
class BSIntrusiveRefCounted {
public:
    virtual ~BSIntrusiveRefCounted();

    long DecRef() { return _InterlockedDecrement(&refCount); }

private:
    long refCount;
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : ptr(nullptr) {}
    ~BSTSmartPointer() {
        T* object = ptr;
        if (object && object->DecRef() == 0)
            delete object;
    }
    T* operator->() const { return ptr; }

private:
    T* ptr;
};

struct PathFollowerStateUpdateData;

struct IPathFollowerAction {
    virtual ~IPathFollowerAction();
    virtual bool Init(const PathFollowerStateUpdateData& data, float nodeParameter, float& approachParameter) = 0;
};

class MovementMessage : public BSIntrusiveRefCounted {
public:
    virtual unsigned int GetMessageType() const;
    virtual void GetDescription() const;
    virtual void GetDebugString() const;
    virtual void Write() const;
    virtual void Read();
    virtual IPathFollowerAction* GetPathFollowerAction();
};

class BSPathingNode {
public:
    bool GetActionAtNode(BSTSmartPointer<MovementMessage>& action) const;

private:
    unsigned char nodeData[0x48];
};

class BSPathingSolution {
public:
    bool IsValidNodeIndex(unsigned int index) const { return index < nodeCount.size; }
    const BSPathingNode& GetNode(unsigned int index) const {
        return static_cast<const BSPathingNode*>(nodeStorage.data)[index];
    }

private:
    unsigned char solutionData[0x90];
    BSTArrayHeapAllocator nodeStorage;
    BSTArrayBase nodeCount;
};

class IMovementQueryPathProgress {
public:
    virtual ~IMovementQueryPathProgress();
    virtual float GetPathParameter() const = 0;
};

struct PathFollowerMovementData {
    unsigned char controllerData[0x100];
    const IMovementQueryPathProgress* pathProgress;
};

struct PathFollowerStateUpdateData {
    unsigned char updateData[0x20];
    const PathFollowerMovementData* movementData;
};

struct ICheckEndReachedFunctor {
    virtual ~ICheckEndReachedFunctor();
};

class PathFollowerState {
public:
    virtual ~PathFollowerState();
};

class PathFollowerStateFollowPathToParameter : public PathFollowerState {
public:
    void Init(const PathFollowerStateUpdateData& data, float startParameter, bool stopAtParameter,
        float endParameter, const ICheckEndReachedFunctor& endCheck, bool allowPassingEnd);

private:
    unsigned char stateData[0x68];
};

class PathFollowerStateShortcut {
public:
    void Init(const PathFollowerStateUpdateData& data);

private:
    unsigned char stateData[0x28];
};

class MovementAgentPathFollowerStandard {
    enum State { MovingTowardsHalfwayPoint = 4 };

    void StartMovingTowardsHalfwayPoint(const PathFollowerStateUpdateData& data);

    unsigned char baseData[0x90];
    PathFollowerStateFollowPathToParameter followPath;
    PathFollowerStateShortcut shortcut;
    ICheckEndReachedFunctor halfwayEndCheck;
    float endParameter;
    unsigned char otherStates[0x5c];
    float currentParameter;
    unsigned char pathSettings[0x14];
    State state;
    unsigned char pathRequestData[0xc];
    BSPathingSolution* solution;
    unsigned char pathData[0x18];
    PathFollowerState* activeState;
    unsigned char idleData[4];
    float actionParameter;
    float actionStartSpeed;
    unsigned int actionNodeIndex;
};

// src: PC_PDB_2019 0x142507c50
void MovementAgentPathFollowerStandard::StartMovingTowardsHalfwayPoint(const PathFollowerStateUpdateData& data) {
    float halfwayParameter = (actionParameter + currentParameter) * 0.2f;
    if (solution->IsValidNodeIndex(actionNodeIndex)) {
        const BSPathingNode& node = solution->GetNode(actionNodeIndex);
        BSTSmartPointer<MovementMessage> message;
        if (node.GetActionAtNode(message)) {
            if (IPathFollowerAction* action = message->GetPathFollowerAction())
                action->Init(data, static_cast<float>(actionNodeIndex), halfwayParameter);
        }
    }

    endParameter = halfwayParameter;
    followPath.Init(data, data.movementData ? data.movementData->pathProgress->GetPathParameter() : 0.0f,
        true, halfwayParameter, halfwayEndCheck, false);
    shortcut.Init(data);
    activeState = &followPath;
    state = MovingTowardsHalfwayPoint;
}
}   // namespace f4m_142507c50
