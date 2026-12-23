// src/f4staging/f4blk_140eb0000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <intrin.h>

// @f4 0x140eb5240
namespace f4m_140eb5240 {
struct BSHandleRefObject {
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
  void DecRefCount() {
    if (((unsigned)_InterlockedDecrement(&uiRefCount) & 0x3ff) == 0)
      DeleteThis();
  }
  volatile long uiRefCount;
};

template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(0) {}
  ~NiPointer() throw() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(T *apObject) {
    T *pOld = m_pObject;
    if (pOld != apObject) {
      if (apObject)
        apObject->IncRefCount();
      m_pObject = apObject;
      if (pOld)
        pOld->DecRefCount();
    }
    return *this;
  }
  operator T *() const { return m_pObject; }
  T *operator->() const { return m_pObject; }
  T *m_pObject;
};

template <int I, int J> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle() : iBits(0) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs)
      : iBits(aRhs.iBits) {}
  unsigned iBits;
};

template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  BSPointerHandle() {}
};

struct HandleEntry {
  unsigned iHandleEntryBits;
  BSHandleRefObject *pObject;
};
extern HandleEntry DAT_1438cd030[];

class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  typedef T ObjectType;
  typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > HandleType;
  static bool GetSmartPointer(const HandleType &aHandle,
                              NiPointer<T> &spSmartPointerOut) throw();
};

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    const HandleType &aHandle, NiPointer<T> &spSmartPointerOut) throw() {
  const unsigned iBits = aHandle.iBits;
  if (iBits) {
    const unsigned iIndex = iBits & 0x1fffff;
    const unsigned iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = DAT_1438cd030[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        ((unsigned)spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex)
      spSmartPointerOut = 0;
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}

template <class Interface>
class BSPointerHandleSmartPointer
    : public NiPointer<typename Interface::ObjectType> {
public:
  BSPointerHandleSmartPointer(typename Interface::HandleType aHandle) throw() {
    Interface::GetSmartPointer(aHandle, *this);
  }
};

class TESObjectCELL;
class Actor;
class TESWorldSpace;
class ProcessLists;
class TES;
class TESForm {
public:
  virtual ~TESForm();
  virtual void Virtual001();
  virtual void Virtual002();
  virtual void Virtual003();
  virtual void Virtual004();
  virtual void Virtual005();
  virtual void Virtual006();
  virtual void Virtual007();
  virtual void Virtual008();
  virtual void Virtual009();
  virtual void Virtual010();
  virtual void Virtual011();
  virtual void Virtual012();
  virtual void Virtual013();
  virtual void Virtual014();
  virtual void Virtual015();
  virtual void Virtual016();
  virtual void Virtual017();
  virtual void Virtual018();
  virtual void Virtual019();
  virtual void Virtual020();
  virtual void Virtual021();
  virtual void Virtual022();
  virtual void Virtual023();
  virtual void Virtual024();
  virtual void Virtual025();
  virtual void Virtual026();
  virtual void Virtual027();
  virtual void Virtual028();
  virtual void Virtual029();
  virtual void Virtual030();
  virtual void Virtual031();
  virtual void Virtual032();
  virtual void Virtual033();
  virtual void Virtual034();
  virtual void Virtual035();
  virtual void Virtual036();
  virtual void Virtual037();
  virtual void Virtual038();
  virtual void Virtual039();
  virtual void Virtual040();
  virtual void Virtual041();
  virtual void Virtual042();
  virtual void Virtual043();
  virtual void Virtual044();
  virtual void Virtual045();
  virtual void Virtual046();
  virtual void Virtual047();
  virtual void Virtual048();
  virtual void Virtual049();
  virtual void Virtual050();
  virtual void Virtual051();
  virtual void Virtual052();
  virtual void Virtual053();
  virtual void Virtual054();
  virtual void Virtual055();
  virtual void Virtual056();
  virtual void Virtual057();
  virtual void Virtual058();
  virtual void Virtual059();
  virtual void Virtual060();
  virtual void Virtual061();
  virtual void Virtual062();
  virtual void Virtual063();
  virtual void Virtual064();
  virtual void Virtual065();
  virtual void Virtual066();
  virtual void Virtual067();
  virtual void Virtual068();
  virtual void Virtual069();
  virtual void Virtual070();
  virtual void Virtual071();
  virtual void Virtual072();
  virtual void Virtual073();
  virtual void Virtual074();
  virtual void Virtual075();
  virtual void Virtual076();
  virtual void Virtual077();
  virtual void Virtual078();
  virtual void Virtual079();
  virtual void Virtual080();
  virtual void Virtual081();
  virtual void Virtual082();
  virtual void Virtual083();
  virtual void Virtual084();
  virtual void Virtual085();
  virtual void Virtual086();
  virtual void Virtual087();
  virtual void Virtual088();
  virtual void Virtual089();
  virtual void Virtual090();
  virtual void Virtual091();
  virtual void Virtual092();
  virtual void Virtual093();
  virtual void Virtual094();
  virtual void Virtual095();
  virtual void Virtual096();
  virtual void Virtual097();
  virtual void Virtual098();
  virtual void Virtual099();
  virtual void Virtual100();
  virtual void Virtual101();
  virtual void Virtual102();
  virtual void Virtual103();
  virtual void Virtual104();
  virtual void Virtual105();
  virtual void Virtual106();
  virtual void Virtual107();
  virtual void Virtual108();
  virtual void Virtual109();
  virtual void Virtual110();
  virtual void Virtual111();
  virtual void Virtual112();
  virtual void Virtual113();
  virtual void Virtual114();
  virtual void Virtual115();
  virtual void Virtual116();
  virtual void Virtual117();
  virtual void Virtual118();
  virtual void Virtual119();
  virtual void Virtual120();
  virtual void Virtual121();
  virtual void Virtual122();
  virtual void Virtual123();
  virtual void Virtual124();
  virtual void Virtual125();
  virtual void Virtual126();
  virtual void Virtual127();
  virtual void Virtual128();
  virtual void Virtual129();
  virtual void Virtual130();
  virtual void Virtual131();
  virtual void Virtual132();
  virtual void Virtual133();
  virtual void Virtual134();
  virtual void Virtual135();
  virtual void Virtual136();
  virtual void Virtual137();
  virtual void Virtual138();
  virtual void Virtual139();
  virtual void Virtual140();
  virtual void Virtual141();
  virtual void Virtual142();
  virtual void Virtual143();
  virtual void Virtual144();
  virtual void Virtual145();
  virtual void Virtual146();
  virtual void Virtual147();
  virtual void Virtual148();
  virtual void Virtual149();
  virtual void Virtual150();
  virtual void Virtual151();
  virtual void Virtual152();
  virtual void Virtual153();
  virtual void Virtual154();
  virtual void Virtual155();
  virtual void Virtual156();
  virtual void Virtual157();
  virtual void Virtual158();
  virtual void Virtual159();
  virtual void Virtual160();
  virtual void Virtual161();
  virtual void Virtual162();
  virtual void Virtual163();
  virtual void Virtual164();
  virtual void Virtual165();
  virtual void Virtual166();
  virtual void Virtual167();
  virtual void Virtual168();
  virtual void Virtual169();
  virtual void Virtual170();
  virtual void Virtual171();
  virtual void Virtual172();
  virtual void Virtual173();
  virtual void Virtual174();
  virtual void Virtual175();
  virtual void Virtual176();
  virtual void Virtual177();
  virtual void Virtual178();
  virtual void Virtual179();
  virtual void Virtual180();
  virtual void Virtual181();
  virtual void Virtual182();
  virtual void Virtual183();
  virtual void Virtual184();
  virtual void Virtual185();
  virtual void Virtual186();
  virtual void Virtual187();
  virtual void Virtual188();
  virtual void Virtual189();
  virtual void Virtual190();
  virtual void Virtual191();
  virtual void Virtual192();
  virtual void Virtual193();
  virtual void Virtual194();
  virtual void Virtual195();
  virtual void Virtual196();
  virtual void Virtual197();
  virtual void Virtual198();
  virtual void Virtual199();
  virtual void Virtual200();
  virtual void Virtual201();
  virtual void Virtual202();
  virtual void Virtual203();
  virtual void Virtual204();
  virtual void Virtual205();
  virtual void Virtual206();
  virtual void Virtual207();
  virtual void Virtual208();
  virtual void Virtual209();
  virtual void Virtual210();
  virtual void Virtual211();
  virtual void Virtual212();
  virtual void Virtual213();
  virtual void Virtual214();
  virtual void Virtual215();
  virtual void Virtual216();
  virtual void Virtual217();
  virtual void Virtual218();
  virtual void Virtual219();
  virtual void Virtual220();
  virtual void Virtual221();
  virtual void Virtual222();
  virtual void Virtual223();
  virtual void Virtual224();
  virtual void Virtual225();
  virtual void Virtual226();
  virtual void Virtual227();
  virtual void Virtual228();
  virtual void Virtual229();
  virtual void Virtual230();
  virtual void Virtual231();
  virtual void Virtual232();
  virtual void Virtual233();
  virtual void Virtual234();
  virtual void Virtual235();
  virtual void Virtual236();
  virtual void Virtual237();
  virtual void Virtual238();
  virtual void Virtual239();
  virtual void Virtual240();
  virtual void Virtual241();
  virtual void Virtual242();
  virtual void Virtual243();
  virtual void Virtual244();
  virtual void Virtual245();
  virtual void Virtual246();
  virtual void Virtual247();
  virtual void Virtual248();
  virtual void Virtual249();
  virtual void Virtual250();
  virtual void Virtual251();
  virtual void Virtual252();
  virtual void Virtual253();
  virtual void Virtual254();
  virtual void Virtual255();
  virtual void Virtual256();
  virtual void Virtual257();
  virtual void Virtual258();
  virtual void Virtual259();
  virtual void Virtual260();
  virtual void Virtual261();
  virtual void Virtual262();
  virtual void Virtual263();
  virtual void Virtual264();
  virtual void Virtual265();
  virtual void Virtual266();
  virtual void Virtual267();
  virtual void Virtual268();
  virtual void Virtual269();
  virtual void Virtual270();
  virtual void Virtual271();
  virtual void Virtual272();
  virtual void Virtual273();
  virtual void Virtual274();
  virtual void Virtual275();
  virtual void Virtual276();
  virtual void Virtual277();
  virtual void Virtual278();
  virtual void Virtual279();
  virtual void Virtual280();
  virtual void Virtual281();
  virtual void Virtual282();
  virtual void Virtual283();
  virtual void Virtual284();
  virtual BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > GetMountHandle();
  char pad08[0x18];
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char pad30[0xe0 - 0x30];
};
class DoorTeleportData {
public:
  const NiPoint3 &GetTeleportPosition() throw();
  const NiPoint3 &GetTeleportRotation() throw();
  TESWorldSpace *GetTeleportWorldSpace() throw();
  TESObjectCELL *GetTeleportCell() throw();
  char pad00[8];
  BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > linkedDoor;
};
extern DoorTeleportData *FUN_14047fc20(const TESObjectREFR *self) throw();  // TESObjectREFR::GetTeleport

class TESFaction {
public:
  char pad00[0x60];
  TESObjectREFR *pInteriorJailMarker;
};

class TESObjectCELL {
public:
  char pad00[0x40];
  unsigned short usCellFlags;
  char pad42[2];
  char cCellState;
  bool IsInterior() const { return (usCellFlags & 1) != 0; }
  void SetDetachTime(unsigned aiTime, bool abForce) throw();
  void HandleExpiredReferences() throw();
};
extern unsigned FUN_1403b32c0(TESObjectCELL *self) throw();  // TESObjectCELL::GetDetachTime

class ProcessLists {
public:
  void MoveActorsToJailMarker(TESObjectREFR *apDoor, TESObjectREFR *apMarkercheck, bool abSetWaiting) throw();
};
extern ProcessLists *DAT_1458cee98;
class TES {
public:
  bool IsCellLoaded(TESObjectCELL *apCell, bool abIgnorebuffered) throw();
};
extern TES *DAT_145aa4288;

enum INTERACTION_EXIT { INTERACTION_EXIT_2 = 2 };
class Actor : public TESObjectREFR {
public:
  bool IsOnMount() const throw();
  bool Dismount(INTERACTION_EXIT aeExitType) throw();
  bool PlaceMountAtClosestMountMarker(Actor *apMount) throw();
};

class PLAYER_TARGET_LOC {
public:
  TESWorldSpace *world;
  TESObjectCELL *interior;
  DoorTeleportData *transitionTel;
  NiPoint3 location;
  NiPoint3 angle;
  char pad30[0x54 - 0x30];
  bool resetWeather;
  bool allowAutoSave;
  bool preventLoadMenu;
  bool skyTransition;
  bool isValid;
private:
  friend class PlayerCharacter;
  void Reset() throw();
};

typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorManager;
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> RefManager;

class PlayerCharacter : public Actor {
public:
  char padE0[0x8e8 - 0xe0];
  PLAYER_TARGET_LOC kQueuedTargetLoc;
  char pad948[0xa28 - 0x948];
  TESFaction *pCurrentPrisonFaction;
  char padA30[0xdfc - 0xa30];
  unsigned char ucFlagsDFC;
  char padDFD[3];
  unsigned char ucFlagsE00;
  void GoToInteriorPrison();
};

// src: PC_PDB_2019 0x140eb5240
void PlayerCharacter::GoToInteriorPrison() {
  ucFlagsDFC |= 8;
  TESFaction *pfaction = pCurrentPrisonFaction;
  if (pfaction) {
    TESObjectREFR *pjailMarker = pfaction->pInteriorJailMarker;
    if (pjailMarker) {
      DoorTeleportData *pteleport = FUN_14047fc20(pjailMarker);
      BSPointerHandleSmartPointer<RefManager> spinsideprison(pteleport->linkedDoor);
      DAT_1458cee98->MoveActorsToJailMarker(pjailMarker, 0, true);
      if (IsOnMount())
        Dismount(INTERACTION_EXIT_2);
      NiPointer<Actor> spmount;
      ActorManager::GetSmartPointer(GetMountHandle(), spmount);
      if (spmount)
        PlaceMountAtClosestMountMarker(spmount);
      kQueuedTargetLoc.Reset();
      kQueuedTargetLoc.location = pteleport->GetTeleportPosition();
      kQueuedTargetLoc.angle.z = pteleport->GetTeleportRotation().z;
      kQueuedTargetLoc.angle.x = pteleport->GetTeleportRotation().x;
      kQueuedTargetLoc.resetWeather = true;
      kQueuedTargetLoc.world = pteleport->GetTeleportWorldSpace();
      TESObjectCELL *pcell = pteleport->GetTeleportCell();
      if (pcell && pcell->IsInterior()) {
        if (FUN_1403b32c0(pcell) || pcell->cCellState == 8) {
          pcell->SetDetachTime(0xffffffff, false);
          if (DAT_145aa4288->IsCellLoaded(pcell, false))
            pcell->HandleExpiredReferences();
        }
        kQueuedTargetLoc.interior = pcell;
      }
      kQueuedTargetLoc.isValid = true;
    }
  }
  ucFlagsDFC &= ~8;
  ucFlagsE00 &= ~2;
}
}   // namespace f4m_140eb5240
