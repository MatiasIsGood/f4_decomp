// src/f4staging/f4blk_140f40000_2_o2_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include <new>

// @f4 0x140f42370
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_140f42370 {
#define BSTARRAY_SPECIAL_MEMBERS

class PlayerControls;
class MenuOpenCloseEvent;
class MenuModeChangeEvent;
struct TESFurnitureEvent;
class UserEventEnabledEvent;
class QuickContainerStateEvent;
class InputEvent;
class BSInputEventReceiver {
public:
  virtual void PerformInputProcessing(const InputEvent *) = 0;
  unsigned uiCurrInputTimeCount;
  BSInputEventReceiver() : uiCurrInputTimeCount(~0u) {}
};
enum BSEventNotifyControl { kContinue, kStop };
template <class E> class BSTEventSource;
template <class E> class BSTEventSink {
public:
  virtual ~BSTEventSink() {}
  virtual BSEventNotifyControl ProcessEvent(const E &, BSTEventSource<E> *) = 0;
};
template <class E> class BSTEventSource {
public:
  char sinkStorage[0x58];
  void RegisterSink(BSTEventSink<E> *);
};
struct IMovementPlayerControls {
  virtual ~IMovementPlayerControls() {}
};
extern PlayerControls *DAT_1459da218;
template <class T> struct BSTSingletonSDM {
  char cPadding;
  BSTSingletonSDM() { DAT_1459da218 = static_cast<T *>(this); }
};
struct NiPoint2 {
  float x, y;
};
namespace BSSpring {
template <class T> struct SpringState {
  T value, velocity;
  float time;
};
} // namespace BSSpring
class PlayerControlsData {
public:
  PlayerControlsData();
  NiPoint2 MoveInputVec, LookInputVec, LookInputVecNormalized, PrevMoveVec,
      PrevLookVec;
  BSSpring::SpringState<NiPoint3> RotationSpeedSpring;
  bool bAutoMove, bRunning, bTogglePOV, bVanityModeEnabled, bCheckHeldStates,
      bSetupHeldStatesForRelease;
};
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {};
class UI {
public:
  char singleton[0x18];
  BSTEventSource<MenuOpenCloseEvent> openClose;
  BSTEventSource<MenuModeChangeEvent> menuMode;
};
extern UI *DAT_1458d0898;
extern void FUN_140435e50(BSTEventSink<TESFurnitureEvent> *);
class BSInputEnableManager {
public:
  void RegisterForUserEventEnabled(BSTEventSink<UserEventEnabledEvent> *);
};
extern BSInputEnableManager *DAT_1458d0780;
class BSTGlobalEvent {
public:
  char state[0x10];
  struct KillSDMEventSource {
  } killSource;
  template <class E> class EventSource {
  public:
    EventSource(void *);
    char singletonState[0x10];
    BSTEventSource<E> source;
  };
};
typedef BSTGlobalEvent::EventSource<QuickContainerStateEvent> QuickEventSource;
extern BSTGlobalEvent *DAT_1458cec18;
extern QuickEventSource *DAT_145a65868;
extern
    __declspec(align(8)) unsigned char DAT_145a658f0[sizeof(QuickEventSource)];
extern bool DAT_14379a690;
class Actor;
template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class H> class BSPointerHandle : public H {};
class PlayerInputHandler;
class HeldStateHandler;
class PlayerControls : public BSInputEventReceiver,
                       public BSTEventSink<MenuOpenCloseEvent>,
                       public BSTEventSink<MenuModeChangeEvent>,
                       public BSTSingletonSDM<PlayerControls>,
                       public BSTEventSink<TESFurnitureEvent>,
                       public BSTEventSink<UserEventEnabledEvent>,
                       public IMovementPlayerControls,
                       public BSTEventSink<QuickContainerStateEvent> {
public:
  PlayerControls() throw();
  virtual ~PlayerControls();
  virtual void PerformInputProcessing(const InputEvent *);
  virtual BSEventNotifyControl
  ProcessEvent(const MenuOpenCloseEvent &,
               BSTEventSource<MenuOpenCloseEvent> *);
  virtual BSEventNotifyControl
  ProcessEvent(const MenuModeChangeEvent &,
               BSTEventSource<MenuModeChangeEvent> *);
  virtual BSEventNotifyControl
  ProcessEvent(const TESFurnitureEvent &, BSTEventSource<TESFurnitureEvent> *);
  virtual BSEventNotifyControl
  ProcessEvent(const UserEventEnabledEvent &,
               BSTEventSource<UserEventEnabledEvent> *);
  virtual BSEventNotifyControl
  ProcessEvent(const QuickContainerStateEvent &,
               BSTEventSource<QuickContainerStateEvent> *);
  void LoadControlGraph(int);

private:
  void RegisterHandlers();
  PlayerControlsData Data;
  BSTArray<PlayerInputHandler *> HandlersA;
  BSTArray<HeldStateHandler *> HeldStateHandlersA;
  unsigned uiTopGraphPoint[3];
  float pfGraphPointsA[3][10][2];
  BSTArray<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>
      ActionInterestedActorA;
  struct ActorLock : BSSpinLock {
    ActorLock() {
      owningThread = 0;
      lockCount = 0;
    }
  } ActorArraySpinLock;
  class MovementHandler *pMovementHandler;
  class LookHandler *pLookHandler;
  class SprintHandler *pSprintHandler;
  class ReadyWeaponHandler *pReadyWeaponHandler;
  class AutoMoveHandler *pAutoMoveHandler;
  class ToggleRunHandler *pToggleRunHandler;
  class ActivateHandler *pActivateHandler;
  class JumpHandler *pJumpHandler;
  class AttackBlockHandler *pAttackHandler;
  class RunHandler *pRunHandler;
  class SneakHandler *pSneakHandler;
  class TogglePOVHandler *pTogglePOVHandler;
  class MeleeThrowHandler *pMeleeThrowHandler;
  class GrabRotationHandler *pGrabRotationHandler;
  bool bNotifyingHandlers;
  bool bBlockPlayerInput;
  float CameraAutoRotationX;
  float CameraAutoRotationY;
};

// src: PC_PDB_2019 0x140f42370
PlayerControls::PlayerControls() throw()
    : pMovementHandler(0), pLookHandler(0), pSprintHandler(0),
      pReadyWeaponHandler(0), pAutoMoveHandler(0), pToggleRunHandler(0),
      pActivateHandler(0), pJumpHandler(0), pAttackHandler(0), pRunHandler(0),
      pSneakHandler(0), pTogglePOVHandler(0), pMeleeThrowHandler(0),
      pGrabRotationHandler(0), bNotifyingHandlers(0), bBlockPlayerInput(0),
      CameraAutoRotationX(0), CameraAutoRotationY(0) {

  DAT_1458d0898->openClose.RegisterSink(this);
  DAT_1458d0898->menuMode.RegisterSink(this);
  FUN_140435e50(this);
  DAT_1458d0780->RegisterForUserEventEnabled(this);
  if (!DAT_145a65868)
    DAT_145a65868 =
        new (DAT_145a658f0) QuickEventSource(&DAT_1458cec18->killSource);
  DAT_145a65868->source.RegisterSink(this);
  RegisterHandlers();
  LoadControlGraph(2);
  LoadControlGraph(1);
  LoadControlGraph(0);
  Data.bRunning = DAT_14379a690;
}
}   // namespace f4m_140f42370
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
