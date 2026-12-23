// src/f4staging/f4blk_140f60000_2_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "TESForm.h"
#include "NiRefObject.h"
#include <intrin.h>
#include "TESObjectREFR.h"
#include "MagicTarget.h"
#include "NiPoint3.h"
#include <math.h>

// @f4 0x140f627f0
namespace f4m_140f627f0 {
extern const float DAT_142c4b1b8;
class ScrapHeap;
struct BSTObjectArenaScrapAllocBase {
  ScrapHeap *heap;
  BSTObjectArenaScrapAllocBase() throw();
};
struct BSTObjectArenaScrapAlloc : BSTObjectArenaScrapAllocBase {};
template <class T, class Alloc, unsigned N> class BSTObjectArena : public Alloc {
public:
  struct Page {
    T values[N];
    Page *next;
  };
  Page *head;
  Page **appendLink;
  Page *tail;
  Page *freePages;
  T *back;
  T *front;
  unsigned count;
  BSTObjectArena()
      : head(0), appendLink(&head), tail(0), freePages(0), back(0), front(0), count(0) {}
  ~BSTObjectArena() throw();
};

class IAnimationGraphManagerHolder {
public:
  virtual ~IAnimationGraphManagerHolder();
  virtual bool NotifyAnimationGraphImpl(const void *arEventName);
  virtual void ModifyInitialAnimationStateImpl(bool abFlag);
  virtual void unresolved_vfunc_3();
  virtual void unresolved_vfunc_4();
  virtual void unresolved_vfunc_5();
  virtual bool SetupAnimEventSinks(const void *aspGraph);
  virtual void unresolved_vfunc_7();
  virtual bool InitializeAnimationGraphVariables(const void *aspGraph) const;
  virtual bool CreateAnimationChannels(void *arChannels);
  virtual void DoFailedToLoadGraph() const;
  virtual void PostCreateAnimationGraphManager(void *aspManager);
  virtual bool ShouldUpdateAnimation() const;
  virtual void PostChangeAnimationManager(const void *aspOld, const void *aspNew);
  virtual unsigned int GetGraphVariableCacheSize() const;
  virtual void unresolved_vfunc_15();
  virtual void PostUpdateAnimationGraphManager(const void *aspManager) const;
  virtual bool GetGraphVariableImpl(unsigned int aGraphVarId, bool &arOut) const;
};

namespace AnimationSpeedInformationTypes {
struct RequestedSpeed { RequestedSpeed(float); float fSpeed; };
struct GraphSpeedInput { float fSpeed; };
struct AnimationStateAdjustment;
enum GraphSpeedInputResponse { NoResponse };
}
using namespace AnimationSpeedInformationTypes;
typedef BSTObjectArena<AnimationStateAdjustment, BSTObjectArenaScrapAlloc, 16> AdjustmentArena;
enum DEFAULT_OBJECT { MovementStart = 0x5e, MovementStop = 0x5f };
class AIProcess {
public:
    void GetLastQueuedAnimationGraphAdjustments(AdjustmentArena&);
    void QueueAnimationGraphAdjustments(const AdjustmentArena&);
    void QueueAnimationAction(const DEFAULT_OBJECT&);
};
class BSHandleRefObject : public NiRefObject {};
template<class Event> class BSTEventSink { public: virtual ~BSTEventSink(); };
class BSActiveGraphIfInactiveEvent;
class BSAnimationGraphEvent;
namespace BGSInventoryListEvent { struct Event; }
class TESObjectREFR : public TESForm, public BSHandleRefObject,
    public BSTEventSink<BSActiveGraphIfInactiveEvent>, public BSTEventSink<BSAnimationGraphEvent>,
    public BSTEventSink<BGSInventoryListEvent::Event>, public IAnimationGraphManagerHolder {};
class Actor : public TESObjectREFR {
public:
    char actorComponents[0x300-0x50];
    AIProcess* pCurrentProcess;
    void QueueAnimationAction(const DEFAULT_OBJECT& action) const { if (pCurrentProcess) pCurrentProcess->QueueAnimationAction(action); }
    bool GetFreezeGraphLocomotionChannel() const;
    bool GetFreezeGraphLocomotionEvents() const;
    float GetDesiredSpeed() const;
};
extern float FUN_140db8860(const Actor* actor);
class AnimationSpeedContour {
public:
    virtual ~AnimationSpeedContour();
    long refCount;
    GraphSpeedInputResponse GetGraphSpeedForRequestedSpeedAndDirection(const RequestedSpeed&, float, const AdjustmentArena&, GraphSpeedInput&, AdjustmentArena&) const;
};
struct BSTSmartPointerIntrusiveRefCount;
template<class T, class Policy = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
public:
    T* pObject;
    BSTSmartPointer() : pObject(0) {}
    ~BSTSmartPointer() {
        T* object = pObject;
        if (object && !_InterlockedDecrement(&object->refCount))
            delete object;
    }
    T* operator->() const { return pObject; }
};
namespace BGSAnimationSystemUtils { bool UseSpeedContoursForMovementCalculations(const Actor&); }
namespace AnimationSystemUtils { bool GetActiveContourFromHolder(const IAnimationGraphManagerHolder&, BSTSmartPointer<AnimationSpeedContour>&); }
extern void FUN_1416eb4f0(GraphSpeedInput*);
template<class T, class V> class ActorSpeedChannel {
    V LastSpeed;
    float fScale;
protected:
    void operator()(const BSFixedString&, bool, const T&, V&) throw();
};

// src: PC_PDB_2019 0x140f627f0
template<> void ActorSpeedChannel<Actor,float>::operator()(const BSFixedString&, bool abAllowEventQueuesC, const Actor& arActorC, float& arfVal) throw()
{
    bool bfreezeSpeed = false;
    arActorC.GetGraphVariableImpl(4, bfreezeSpeed);
    if (arActorC.GetFreezeGraphLocomotionChannel() || bfreezeSpeed) {
        arfVal = LastSpeed;
        return;
    }
    arfVal = arActorC.GetDesiredSpeed() / fScale;
    BSTSmartPointer<AnimationSpeedContour> spcontour;
    if (BGSAnimationSystemUtils::UseSpeedContoursForMovementCalculations(arActorC) && arfVal >= DAT_142c4b1b8 &&
        AnimationSystemUtils::GetActiveContourFromHolder(arActorC, spcontour)) {
        AdjustmentArena lastAdjustmentA;
        if (arActorC.pCurrentProcess) arActorC.pCurrentProcess->GetLastQueuedAnimationGraphAdjustments(lastAdjustmentA);
        GraphSpeedInput graphInput;
        FUN_1416eb4f0(&graphInput);
        AdjustmentArena adjustmentA;
        if (spcontour->GetGraphSpeedForRequestedSpeedAndDirection(RequestedSpeed(arfVal), FUN_140db8860(&arActorC), lastAdjustmentA, graphInput, adjustmentA) != NoResponse) {
            if (abAllowEventQueuesC && arActorC.pCurrentProcess) arActorC.pCurrentProcess->QueueAnimationGraphAdjustments(adjustmentA);
            arfVal = graphInput.fSpeed;
        }
    }
    if (abAllowEventQueuesC) {
        if (LastSpeed < DAT_142c4b1b8 && arfVal >= DAT_142c4b1b8) {
            arActorC.QueueAnimationAction(MovementStart);
        } else if (LastSpeed >= DAT_142c4b1b8 && arfVal < DAT_142c4b1b8 && !arActorC.GetFreezeGraphLocomotionEvents()) {
            arActorC.QueueAnimationAction(MovementStop);
        }
    }
    LastSpeed = arfVal;
}
}   // namespace f4m_140f627f0

// @f4 0x140f62b40
namespace f4m_140f62b40 {
// src: PDB 1.10.155 (class BSFixedString)
class BSFixedString;

// src: PDB 1.10.155 (enumeration DEFAULT_OBJECT: the enumerators this function passes)
enum DEFAULT_OBJECT
{
    DO_ACTION_TURN_RIGHT = 0x60,
    DO_ACTION_TURN_LEFT = 0x61,
    DO_ACTION_TURN_STOP = 0x62
};

// src: PC_PDB_2019 0x140e39300 (QueueAnimationAction); src: PDB 1.10.155 (class, member and its parameter)
class AIProcess
{
public:
    void QueueAnimationAction(const DEFAULT_OBJECT& arAction);
};

class BSPathingLocation;

// src: PDB 1.10.155 (struct IMovementState: the virtual functions up to DoGetRotationSpeed in the PDB's order; the size, 0x8)
struct IMovementState
{
    virtual ~IMovementState();
    virtual unsigned int DoGetNumericID() const;
    virtual void DoGetPathingLocation(BSPathingLocation&) const;
    virtual void DoGetLocation(NiPoint3&) const;
    virtual void DoGetEulerAngles(NiPoint3&) const;
    virtual float DoGetMovementSpeed() const;
    virtual float DoGetAnimationSpeed() const;
    virtual float DoGetCurrentSpeed() const;
    virtual void DoGetRotationSpeed(NiPoint3& arOutRotationSpeed) const;
};

// src: PDB 1.10.155 (class ActorState: base, bit-field members; the size, 0x10)
class ActorState : public IMovementState
{
public:
    uint8_t unknown008[0x8];
};

// src: PDB 1.10.155 (class; the size, 0x490)
class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
public:
    virtual bool GetGraphVariableImpl(unsigned int aGraphVarId, bool& arOut) const;
    virtual bool GetGraphVariableImpl(unsigned int aGraphVarId, int& arOut) const;

    bool GetFreezeGraphLocomotionChannel() const;
    // inline forwarder: the action is bound to a temporary before the process check (PDB: no named local for it)
    void QueueAnimationAction(const DEFAULT_OBJECT& aeAction) const
    {
        if (pCurrentProcess)
            pCurrentProcess->QueueAnimationAction(aeAction);
    }  // src: PC_PDB_2019 0x140db79c0
    float GetDirection();                          // src: PC_PDB_2019 0x140db8860
    float GetDesiredSpeed() const;                 // src: PC_PDB_2019 0x140db8820

    uint8_t unknown138[0x1c8];
    AIProcess* pCurrentProcess;  // 300
    uint8_t unknown308[0x188];
};

// a .data global with no name in the shared map (src: PDB 1.10.155)
extern const float DAT_145ad4988;                      // Movement::Constants::DEG_1
static const float DAT_145ad4990 = DAT_145ad4988;     // Movement::Constants::fSmallAngleSpeedS
extern const float DAT_14379b56c;   // RAD_TO_DEG
extern const float DAT_14379b570;   // DEG_TO_RAD

// src: PDB 1.10.155 (class template and its member); the store of the result is the member LastTurnDelta
template <class TActor, class TValue>
class ActorTurnDeltaChannel
{
public:
    TValue LastTurnDelta;  // 00

protected:
    void operator()(const BSFixedString& __formal, const bool abAllowEventQueuesC, const TActor& arActorC,
                    TValue& arfVal);
};

// src: PC_PDB_2019 0x140f62b40
template <>
void ActorTurnDeltaChannel<Actor, float>::operator()(const BSFixedString& __formal, const bool abAllowEventQueuesC,
                                                     const Actor& arActorC, float& arfVal)
{
    bool bfreezeRotation = false;
    arActorC.GetGraphVariableImpl(3, bfreezeRotation);
    if (arActorC.GetFreezeGraphLocomotionChannel() || bfreezeRotation)
    {
        arfVal = LastTurnDelta;
    }
    else
    {
        NiPoint3 currentRotationSpeed;
        arActorC.DoGetRotationSpeed(currentRotationSpeed);
        arfVal = -(DAT_14379b56c * currentRotationSpeed.z);
        if (fabsf(arfVal) < DAT_145ad4990)
            arfVal = 0.0f;

        float fLastTurnDelta = fabsf(LastTurnDelta) * DAT_14379b570;
        float fTurnDelta = fabsf(arfVal) * DAT_14379b570;
        if (abAllowEventQueuesC)
        {
            if (fLastTurnDelta >= DAT_145ad4990 && fTurnDelta < DAT_145ad4990)
            {
                arActorC.QueueAnimationAction(DO_ACTION_TURN_STOP);
            }
            else if ((fLastTurnDelta < DAT_145ad4990 && fTurnDelta >= DAT_145ad4990)
                     || (fLastTurnDelta >= DAT_145ad4990 && fTurnDelta >= DAT_145ad4990 && LastTurnDelta * arfVal < 0.0f))
            {
                arActorC.QueueAnimationAction(arfVal > 0.0f ? DO_ACTION_TURN_LEFT : DO_ACTION_TURN_RIGHT);
            }
        }
        LastTurnDelta = arfVal;
    }
}
}   // namespace f4m_140f62b40
