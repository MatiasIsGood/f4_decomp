// src/f4staging/f4blk_140eb0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "NiPoint3.h"

// @f4 0x140eb5440
namespace f4m_140eb5440 {
class BGSLocation;
class TESForm;
class AIProcess { public: void SetEndAlarm(bool b); };
class TESObjectREFR;
class TESForm { public: char unk00[0x60]; TESObjectREFR* unk60; };
class TESObjectREFR
{
public:
    virtual void v000(); virtual void v001(); virtual void v002(); virtual void v003(); virtual void v004(); virtual void v005(); virtual void v006(); virtual void v007();
    virtual void v008(); virtual void v009(); virtual void v00a(); virtual void v00b(); virtual void v00c(); virtual void v00d(); virtual void v00e(); virtual void v00f();
    virtual void v010(); virtual void v011(); virtual void v012(); virtual void v013(); virtual void v014(); virtual void v015(); virtual void v016(); virtual void v017();
    virtual void v018(); virtual void v019(); virtual void v01a(); virtual void v01b(); virtual void v01c(); virtual void v01d(); virtual void v01e(); virtual void v01f();
    virtual void v020(); virtual void v021(); virtual void v022(); virtual void v023(); virtual void v024(); virtual void v025(); virtual void v026(); virtual void v027();
    virtual void v028(); virtual void v029(); virtual void v02a(); virtual void v02b(); virtual void v02c(); virtual void v02d(); virtual void v02e(); virtual void v02f();
    virtual void v030(); virtual void v031(); virtual void v032(); virtual void v033(); virtual void v034(); virtual void v035(); virtual void v036(); virtual void v037();
    virtual void v038(); virtual void v039(); virtual void v03a(); virtual void v03b(); virtual void v03c(); virtual void v03d(); virtual void v03e(); virtual void v03f();
    virtual void v040(); virtual void v041(); virtual void v042(); virtual void v043(); virtual void v044(); virtual void v045(); virtual void v046(); virtual void v047();
    virtual void v048(); virtual void v049(); virtual void v04a(); virtual void v04b(); virtual void v04c(); virtual void v04d(); virtual void v04e(); virtual void v04f();
    virtual void v050(); virtual void v051(); virtual void v052(); virtual void v053(); virtual void v054(); virtual void v055(); virtual void v056(); virtual void v057();
    virtual void v058(); virtual void v059(); virtual void v05a(); virtual void v05b(); virtual void v05c(); virtual void v05d(); virtual void v05e(); virtual void v05f();
    virtual void v060(); virtual void v061(); virtual void v062(); virtual void v063(); virtual void v064(); virtual void v065(); virtual void v066(); virtual void v067();
    virtual void v068(); virtual void v069(); virtual void v06a(); virtual void v06b(); virtual void v06c(); virtual void v06d(); virtual void v06e(); virtual void v06f();
    virtual void v070(); virtual void v071(); virtual void v072(); virtual void v073(); virtual void v074(); virtual void v075(); virtual void v076(); virtual void v077();
    virtual void v078(); virtual void v079(); virtual void v07a(); virtual void v07b(); virtual void v07c(); virtual void v07d(); virtual void v07e(); virtual void v07f();
    virtual void v080(); virtual void v081(); virtual void v082(); virtual void v083(); virtual void v084(); virtual void v085(); virtual void v086(); virtual void v087();
    virtual void v088(); virtual void v089(); virtual void v08a(); virtual void v08b(); virtual void v08c(); virtual void v08d(); virtual void v08e(); virtual void v08f();
    virtual void v090(); virtual void v091(); virtual void v092(); virtual void v093(); virtual void v094(); virtual void v095(); virtual void v096(); virtual void v097();
    virtual void v098(); virtual void v099(); virtual void v09a(); virtual void v09b(); virtual void v09c(); virtual void v09d(); virtual void v09e(); virtual void v09f();
    virtual void v0a0(); virtual void v0a1(); virtual void v0a2(); virtual void v0a3(); virtual void v0a4(); virtual void v0a5(); virtual void v0a6(); virtual void v0a7();
    virtual void v0a8(); virtual void v0a9(); virtual void v0aa(); virtual void v0ab(); virtual void v0ac(); virtual void v0ad(); virtual void v0ae(); virtual void v0af();
    virtual void v0b0(); virtual void v0b1(); virtual void v0b2(); virtual void v0b3(); virtual void v0b4(); virtual void v0b5(); virtual void v0b6(); virtual void v0b7();
    virtual void v0b8(); virtual void v0b9(); virtual void v0ba(); virtual void v0bb(); virtual void v0bc(); virtual void v0bd(); virtual void v0be(); virtual void v0bf();
    virtual void v0c0(); virtual void v0c1(); virtual void v0c2(); virtual void v0c3(); virtual void v0c4(); virtual void v0c5(); virtual void v0c6(); virtual void v0c7();
    virtual void v0c8(); virtual void v0c9(); virtual void v0ca(); virtual void v0cb(); virtual void v0cc(); virtual void v0cd(); virtual void v0ce(); virtual void v0cf();
    virtual void v0d0(); virtual void v0d1(); virtual void v0d2(); virtual void v0d3(); virtual void v0d4(); virtual void v0d5(); virtual void v0d6(); virtual void v0d7();
    virtual void v0d8();
    virtual unsigned GetPrisonId(TESForm* a);
    BGSLocation* GetCurrentLocation() const;
};
class TES { public: void ShowLoadingMenu(BGSLocation* loc, bool a, bool b); };
class BGSServedTime { public: char unk00[0x20]; BGSServedTime(unsigned id, TESForm* f, BGSLocation* loc, unsigned days); };
class PlayerCharacter;
class BGSStoryEventManager { friend class PlayerCharacter; protected: unsigned AddEvent(unsigned type, const void* data); };
template <class T> class BSTSingletonImplicit { public: static T& QInstance(); };
struct DaysJailed { struct Event { unsigned days; }; };
template <class T> class BSTEventSource { public: void Notify(const T& e); };
class PlayerCharacter : public TESObjectREFR
{
public:
    char unk08[0x60 - 8];
    char unk68[0xa28 - 0x60];
    TESForm* pPrison;
    unsigned uiDaysJailed;
    void PassTime(int hours, bool b);
    void GoToOutsidePrisonMarker();
    void FUN_140eb5440();
};
BSTEventSource<DaysJailed::Event>* FUN_140ec2920();
extern PlayerCharacter* DAT_145aa4388;
extern TES* DAT_145aa4288;
extern unsigned DAT_14374ab34;
// src: PC_PDB_2019 0x140eb5440
void PlayerCharacter::FUN_140eb5440()
{
    if (pPrison)
    {
        BGSLocation* loc = 0;
        BGSLocation* show = 0;
        if (pPrison->unk60)
        {
            loc = pPrison->unk60->GetCurrentLocation();
            show = loc;
        }
        if (!show)
            show = DAT_145aa4388->GetCurrentLocation();
        DAT_145aa4288->ShowLoadingMenu(show, false, false);
        unsigned id = GetPrisonId(pPrison);
        BGSServedTime served(id, pPrison, loc, uiDaysJailed);
        BSTSingletonImplicit<BGSStoryEventManager>::QInstance().AddEvent(DAT_14374ab34, &served);
        DaysJailed::Event ev;
        ev.days = uiDaysJailed;
        FUN_140ec2920()->Notify(ev);
        PassTime(uiDaysJailed * 24, true);
        GoToOutsidePrisonMarker();
        ((AIProcess*)*(AIProcess**)((char*)DAT_145aa4388 + 0x300))->SetEndAlarm(false);
    }
}
}   // namespace f4m_140eb5440

// @f4 0x140eb5550
namespace f4m_140eb5550 {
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

class TESForm;
class TESFaction;
class TESObjectREFR;
class Actor;
class AIProcess;
class HandleManager;
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RefHandle;

struct HandleEntry {
  unsigned iHandleEntryBits;
  BSHandleRefObject *pObject;
};
extern HandleEntry DAT_1438cd030[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  typedef T ObjectType;
  typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > HandleType;
  static bool GetSmartPointer(HandleType &aHandle,
                              NiPointer<T> &spSmartPointerOut) throw();
  static bool GetSmartPointer(const HandleType &aHandle,
                              NiPointer<T> &spSmartPointerOut) throw();
};

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    HandleType &aHandle, NiPointer<T> &spSmartPointerOut) throw() {
  const unsigned iBits = aHandle.iBits;
  if (iBits) {
    const unsigned iIndex = iBits & 0x1fffff;
    const unsigned iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = DAT_1438cd030[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        ((unsigned)spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
      aHandle.iBits = 0;
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}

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
class HandleManager;
typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorManager;
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> RefManager;

class TESForm {
public:
  virtual void Virtual000();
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
  virtual int GetCrimeGoldValue(const TESFaction *apFaction);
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
  virtual void Virtual285();
  virtual void Virtual286();
  virtual void Virtual287();
  virtual void Virtual288();
  virtual void Virtual289();
  virtual void Virtual290();
  virtual void Virtual291();
  virtual void Virtual292();
  virtual void Virtual293();
  virtual void Virtual294();
  virtual void Virtual295();
  virtual void Virtual296();
  virtual void Virtual297();
  virtual void Virtual298();
  virtual void Virtual299();
  virtual void Virtual300();
  virtual void Virtual301();
  virtual void Virtual302();
  virtual void Virtual303();
  virtual void Virtual304();
  virtual void Virtual305();
  virtual void Virtual306();
  virtual void Virtual307();
  virtual void Virtual308();
  virtual void Virtual309();
  virtual void SetPrisonFaction(TESFaction *apFaction);
  char pad08[0x18];
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char pad30[0xe0 - 0x30];
  void PayGoldToContainer(TESObjectREFR *apRef, int aiAmount) throw();
};

template <class Interface>
class BSPointerHandleSmartPointer
    : public NiPointer<typename Interface::ObjectType> {
public:
  BSPointerHandleSmartPointer(const typename Interface::HandleType aHandle) throw() {
    Interface::GetSmartPointer(aHandle, *this);
  }
};

class AIProcess {
public:
  void SetArrested(bool abFlag) throw();
};

enum INTERACTION_EXIT { INTERACTION_EXIT_2 = 2 };
class Actor : public TESObjectREFR {
public:
  char padE0[0x300 - 0xe0];
  AIProcess *currentProcess;
  void SetCommandState(bool abFlag, bool abWorkShopCommandMode) throw();
  void StopSneaking() throw();
  void StopInteractingQuick(bool abInstant, bool abMoveActor,
                            bool abUpdate3d) throw();
  bool IsOnMount() const throw();
  bool Dismount(INTERACTION_EXIT aeExitType) throw();
};

class BGSPayFine {
public:
  BGSPayFine(TESObjectREFR *apActor, TESObjectREFR *apTarget,
             TESForm *apFaction, unsigned auiAmount) throw();
  unsigned data[6];
};
class BGSStoryEventManager;
extern BGSStoryEventManager &FUN_14038ad70() throw();
extern unsigned FUN_1407ed840(BGSStoryEventManager *self, unsigned auiIndex,
                              void const *apEvent) throw();
extern unsigned DAT_14374ab2c;

namespace FinePaid {
struct Event {
  unsigned uiAmount;
};
}
template <class T> class BSTEventSource;
extern BSTEventSource<FinePaid::Event> &FUN_140ec2a60() throw();
extern void FUN_140ee64f0(BSTEventSource<FinePaid::Event> *self,
                          FinePaid::Event const &arEvent) throw();

class ProcessLists {
public:
  void StopCombatandAlarmonActor(Actor *apActor, bool bNotAlarm) throw();
};
extern ProcessLists *DAT_1458cee98;

struct PrisonGuardOwner {
  char pad00[0x14];
  RefHandle hRef;
};
extern PrisonGuardOwner *DAT_1458ceb30;

class PlayerCharacter : public Actor {
public:
  char pad308[0xa28 - 0x308];
  TESFaction *pCurrentPrisonFaction;
  char padA30[0xb1c - 0xa30];
  ActorHandle hActorDoingPlayerCommand;
  char padB20[0xcf8 - 0xb20];
  void *pArrestTarget;
  char padD00[0xdff - 0xd00];
  unsigned char ucFlagsDFF;
  unsigned char ucFlagsE00;
  void ClearPrison() throw();
  Actor *GetActorDoingPlayerCommand() {
    NiPointer<Actor> spactor;
    ActorManager::GetSmartPointer(hActorDoingPlayerCommand, spactor);
    return spactor;
  }
  virtual void PayFine(TESFaction *apFaction, bool abMovetoMarker,
                       bool abRemoveStolenItems);
};

// src: PC_PDB_2019 0x140eb5550
void PlayerCharacter::PayFine(TESFaction *apFaction, bool abMovetoMarker,
                              bool abRemoveStolenItems) {
  if (!apFaction)
    return;
  if (Actor *pactor = GetActorDoingPlayerCommand())
    pactor->SetCommandState(false, false);
  ucFlagsDFF &= ~4;
  pArrestTarget = 0;
  currentProcess->SetArrested(false);
  unsigned uiFine = GetCrimeGoldValue(apFaction);
  BGSPayFine payfineevent(this, BSPointerHandleSmartPointer<RefManager>(DAT_1458ceb30->hRef), (TESForm *)apFaction, uiFine);
  FUN_1407ed840(&FUN_14038ad70(), DAT_14374ab2c, &payfineevent);
  FinePaid::Event event = {uiFine};
  FUN_140ee64f0(&FUN_140ec2a60(), event);
  PayGoldToContainer(0, GetCrimeGoldValue(apFaction));
  pCurrentPrisonFaction = apFaction;
  StopSneaking();
  SetPrisonFaction(pCurrentPrisonFaction);
  if (abMovetoMarker) {
    StopInteractingQuick(true, true, true);
    if (IsOnMount())
      Dismount(INTERACTION_EXIT_2);
    ucFlagsE00 |= 2;
  } else {
    ClearPrison();
  }
  DAT_1458cee98->StopCombatandAlarmonActor(this, false);
}
}   // namespace f4m_140eb5550

// @f4 0x140eb5740
namespace f4m_140eb5740 {
typedef uint64_t vfunc_t(...);

class AIProcess;
class Actor;
class BGSStoryEventManager;
class PlayerCharacter;
class ProcessLists;
class TESFaction;
class TESObjectREFR;
int BSsprintf(char *, unsigned __int64, char const *, ...);
namespace SendHUDMessage { void ShowHUDMessage(char const *, char const *, bool, bool); }
class AIProcess {
public:
    void SetEndAlarm(bool);
};
class Actor {
public:
    Actor * IsInCombatWithGuard();
};
class BGSStoryEventManager {
    friend class PlayerCharacter;
protected:
    unsigned int AddEvent(unsigned int, void const *);
};
class PlayerCharacter {
public:
    void SetEscaping(bool abFlag, bool abEscaped);
};
class ProcessLists {
public:
    void MoveActorsToJailMarker(TESObjectREFR *, TESObjectREFR *, bool);
};
class TESFaction {
public:
    void SetPCAnEnemy(bool, bool);
    void SetUpResistArrestTimeStamp();
};

extern uint8_t * DAT_1437321e8;
extern uint32_t DAT_14374ab38;
extern uint8_t * DAT_1458cee98;
extern uint8_t * DAT_145aa4388;

uint8_t * FUN_14038ad70();

uint8_t FUN_1407e7b60(uint8_t *, uint8_t *, uint8_t *);

uint64_t FUN_140ec2f60();
void FUN_140ee7ff0(uint8_t *, uint8_t *);

// src: PC_PDB_2019 0x140eb5740
void PlayerCharacter::SetEscaping(bool abFlag, bool abEscaped)
{
    uint8_t *self = (uint8_t *)this;
    uint16_t v1;
    int64_t v2;
    uint8_t *v3;
    uint8_t *v4;
    uint64_t v5;
    uint8_t *this_00;
    uint8_t *v6;
    uint8_t *this_01;
    uint8_t home_8[8];
    uint8_t s138[16];
    char s128 [272];

    v2 = *(int64_t *)(self + 0xa28);
    if ((v2 != 0) && (*(uint16_t *)(v2 + 0xa0) > 0)) {
        if (abEscaped) {
            v3 = *(uint8_t **)(v2 + 0x60);
            ((AIProcess *)(*(uint8_t **)(DAT_145aa4388 + 0x300)))->SetEndAlarm(false);
            (**(vfunc_t **)(*(int64_t *)self + 0x6b8)) (self,*(int64_t *)(self + 0xa28),0, *(uint16_t *)(*(int64_t *)(self + 0xa28) + 0xa0));
            v4 = DAT_1437321e8;
            v2 = *(int64_t *)(self + 0xa28);
            v1 = *(uint16_t *)(v2 + 0xa0);
            v5 = (*(vfunc_t *)(*(vfunc_t **)(*(int64_t *)(v2 + 0x20) + 0x40)))(v2 + 0x20);
            BSsprintf(s128, 0x104, (char const *)("%u %s %s"), (uint64_t)v1, v4, v5);
            FUN_1407e7b60(s138,*(uint8_t **)(self + 0xcc8),*(uint8_t **)(self + 0xa28));
            this_00 = FUN_14038ad70();
            ((BGSStoryEventManager *)(this_00))->AddEvent(DAT_14374ab38, (void const *)(s138));
            v6 = ((uint8_t *)(((Actor *)(DAT_145aa4388))->IsInCombatWithGuard()));
            if ((v6 != (uint8_t *)0x0) && (*(uint8_t **)(self + 0xa28) != (uint8_t *)0x0)) {
                ((TESFaction *)(*(uint8_t **)(self + 0xa28)))->SetUpResistArrestTimeStamp();
                ((TESFaction *)(*(uint8_t **)(self + 0xa28)))->SetPCAnEnemy(true, true);
            }
            SendHUDMessage::ShowHUDMessage((char const *)(s128), (char const *)((char *)0x0), true, true);
            *(uint64_t *)(self + 0xa28) = 0;
            *(uint32_t *)(self + 0xa30) = 0;
            this_01 = (uint8_t *)FUN_140ec2f60();
            FUN_140ee7ff0(this_01,home_8);
            ((ProcessLists *)(DAT_1458cee98))->MoveActorsToJailMarker((TESObjectREFR *)((uint8_t *)0x0), (TESObjectREFR *)(v3), false);
        }
        self[0xdfc] = (uint8_t)((uint8_t)self[0xdfc] & 0x7f);
        self[0xdfc] = (uint8_t)((uint8_t)self[0xdfc] | abFlag << 7);
        return;
    }
    self[0xdfc] = (uint8_t)((uint8_t)self[0xdfc] & 0x7f);
    return;
}
}   // namespace f4m_140eb5740

// @f4 0x140eb5900
namespace f4m_140eb5900 {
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
class TESFaction;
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
  virtual void Virtual285();
  virtual void Virtual286();
  virtual void Virtual287();
  virtual void Virtual288();
  virtual void Virtual289();
  virtual void Virtual290();
  virtual void Virtual291();
  virtual void Virtual292();
  virtual void Virtual293();
  virtual void Virtual294();
  virtual void Virtual295();
  virtual void Virtual296();
  virtual void Virtual297();
  virtual void Virtual298();
  virtual void Virtual299();
  virtual void Virtual300();
  virtual void Virtual301();
  virtual void Virtual302();
  virtual void Virtual303();
  virtual void Virtual304();
  virtual void Virtual305();
  virtual void Virtual306();
  virtual void Virtual307();
  virtual void Virtual308();
  virtual void Virtual309();
  virtual void Virtual310(TESFaction *apFaction);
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
  void SetPCAnEnemy(bool abVal, bool abClearCrime) throw();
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
  void StopCombatandAlarmonActor(Actor *apActor, bool bNotAlarm) throw();
  void MoveActorsToJailMarker(TESObjectREFR *apDoor, TESObjectREFR *apMarkercheck, bool abSetWaiting) throw();
};
extern ProcessLists *DAT_1458cee98;
class TES {
public:
  bool IsCellLoaded(TESObjectCELL *apCell, bool abIgnorebuffered) throw();
};
extern Actor *DAT_145aa4388;
class AIProcess {
public:
  void SetEndAlarm(bool abFlag) throw();
};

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
  char padE0[0x300 - 0xe0];
  AIProcess *currentProcess;
  char pad308[0x8e8 - 0x308];
  PLAYER_TARGET_LOC kQueuedTargetLoc;
  char pad948[0xa28 - 0x948];
  TESFaction *pCurrentPrisonFaction;
  unsigned uiPrisonDays;
  char padA34[0xdfc - 0xa34];
  unsigned char ucFlagsDFC;
  char padDFD[3];
  unsigned char ucFlagsE00;
  void GoToOutsidePrisonMarker();
};

// src: PC_PDB_2019 0x140eb5900
void PlayerCharacter::GoToOutsidePrisonMarker() {
  TESFaction *pfaction = pCurrentPrisonFaction;
  if (pfaction) {
    TESObjectREFR *pjailMarker = pfaction->pInteriorJailMarker;
    if (pjailMarker) {
      DAT_1458cee98->StopCombatandAlarmonActor(DAT_145aa4388, false);
      DAT_1458cee98->MoveActorsToJailMarker(pjailMarker, pjailMarker, false);
      DoorTeleportData *pteleport = FUN_14047fc20(pjailMarker);
      BSPointerHandleSmartPointer<RefManager> spinsideprison(pteleport->linkedDoor);
      pteleport = FUN_14047fc20(spinsideprison);
      if (pteleport) {
        kQueuedTargetLoc.Reset();
        kQueuedTargetLoc.location = pteleport->GetTeleportPosition();
        kQueuedTargetLoc.angle.z = pteleport->GetTeleportRotation().z;
        kQueuedTargetLoc.angle.x = pteleport->GetTeleportRotation().x;
        kQueuedTargetLoc.resetWeather = true;
        kQueuedTargetLoc.world = pteleport->GetTeleportWorldSpace();
        TESObjectCELL *pcell = pteleport->GetTeleportCell();
        if (pcell && pcell->IsInterior())
          kQueuedTargetLoc.interior = pcell;
        kQueuedTargetLoc.isValid = true;
      }
    }
  }
  if (pCurrentPrisonFaction) {
    pCurrentPrisonFaction->SetPCAnEnemy(false, false);
    uiPrisonDays = 0;
    Virtual310(pCurrentPrisonFaction);
    pCurrentPrisonFaction = 0;
    currentProcess->SetEndAlarm(false);
  }
  ucFlagsE00 &= ~2;
}
}   // namespace f4m_140eb5900

// @f4 0x140eb5ac0
namespace f4m_140eb5ac0 {
extern "C" uint32_t DAT_14372af08;
extern "C" uint32_t DAT_14372af20;

struct VTable_140eb5ac0 {
    uint64_t unk_field_1[217];
    uint32_t (*func_6c8)(void*);
};

struct Object_140eb5ac0 {
    VTable_140eb5ac0* vtable;
};

extern "C" uint32_t FUN_140eb5ac0(Object_140eb5ac0* self)
{
    uint32_t divisor = DAT_14372af08;
    uint32_t result = self->vtable->func_6c8(self);
    uint32_t limit = DAT_14372af20;
    uint32_t quotient = result / divisor;
    if ((int32_t)quotient > (int32_t)limit) {
        return limit;
    }
    if ((int32_t)quotient < 1) {
        quotient = 1;
    }
    return quotient;
}
}   // namespace f4m_140eb5ac0

// @f4 0x140eb5b10
namespace f4m_140eb5b10 {
class Actor;
class TESObjectREFR;
class TESObjectWEAP;

class BGSEquipIndex
{
public:
    unsigned int uiIndex;
};

struct BSIntrusiveRefCounted
{
    virtual void DeleteThis(int flags);
    long refCount;
};

template <class T>
class BGSObjectInstanceT
{
public:
    T* object;
    BSIntrusiveRefCounted* extra;

    ~BGSObjectInstanceT()
    {
        BSIntrusiveRefCounted* p = extra;
        if (p && _InterlockedDecrement(&p->refCount) == 0)
        {
            p->DeleteThis(1);
        }
    }
};

enum PLAYER_ACTION
{
    kPlayerAction_Swing = 1
};

namespace WeaponAttack
{
    struct Event
    {
        TESObjectWEAP* weapon;
    };
}

template <class T>
class BSTEventSource
{
public:
    void Notify(const T& aEvent);
};

class CombatDialogueManager
{
public:
    bool StartDialogue(Actor* aSpeaker, TESObjectREFR* aTarget, int aArg3, int aArg4, bool aArg5, float aArg6) const;
};

extern CombatDialogueManager* DAT_145a5c978;
extern const float DAT_142c4b1f0;

BSTEventSource<WeaponAttack::Event>* FUN_140ec3a00();

template <int N>
struct VSlotTag_140eb5b10 {};

template <int N>
struct ActorVTablePad_140eb5b10 : ActorVTablePad_140eb5b10<N - 1>
{
    virtual void pad_vfunc(VSlotTag_140eb5b10<N>) = 0;
};

template <>
struct ActorVTablePad_140eb5b10<0>
{
    virtual void pad_vfunc(VSlotTag_140eb5b10<0>) = 0;
};

class Actor : public ActorVTablePad_140eb5b10<253>
{
public:
    virtual bool unk7f0();
    virtual void pad_255();
    virtual void pad_256();
    virtual void pad_257();
    virtual void pad_258();
    virtual void WeaponSwingCallBack(BGSEquipIndex aEquipIndex);

    BGSObjectInstanceT<TESObjectWEAP> GetCurrentWeapon(BGSEquipIndex aEquipIndex) const;
    bool IsPowerAttacking() const;
};

class PlayerCharacter : public Actor
{
public:
    virtual void WeaponSwingCallBack(BGSEquipIndex aEquipIndex);
    void AddPlayerAction(PLAYER_ACTION aAction, TESObjectREFR* aRef);
};

// src: PC_PDB_2019 0x140eb5b10
void PlayerCharacter::WeaponSwingCallBack(BGSEquipIndex aEquipIndex)
{
    Actor::WeaponSwingCallBack(aEquipIndex);
    TESObjectWEAP* weap = GetCurrentWeapon(aEquipIndex).object;
    if (weap)
    {
        if (!unk7f0())
        {
            AddPlayerAction(kPlayerAction_Swing, 0);
        }
        CombatDialogueManager* mgr = DAT_145a5c978;
        int arg4 = IsPowerAttacking() ? 26 : 25;
        mgr->StartDialogue(this, 0, 3, arg4, false, DAT_142c4b1f0);
        WeaponAttack::Event ev;
        ev.weapon = weap;
        FUN_140ec3a00()->Notify(ev);
    }
}
}   // namespace f4m_140eb5b10

// @f4 0x140eb5c00
namespace f4m_140eb5c00 {
bool FUN_140e22e40();
void FUN_140ae2110();

bool FUN_140eb5c00()
{
    bool result = FUN_140e22e40();
    FUN_140ae2110();
    return result;
}
}   // namespace f4m_140eb5c00

// @f4 0x140eb5c30
namespace f4m_140eb5c30 {
// PlayerCharacter, virtual function slot 123 (src: RTTI). Only the part this
// function reads is modelled here.
struct Float3
{
    float x;
    float y;
    float z;
};

class PlayerCharacter
{
public:
    virtual void engineSlot0() = 0;
    virtual void engineSlot1() = 0;
    virtual void engineSlot2() = 0;
    virtual void engineSlot3() = 0;
    virtual void engineSlot4() = 0;
    virtual void engineSlot5() = 0;
    virtual void engineSlot6() = 0;
    virtual void engineSlot7() = 0;
    virtual void engineSlot8() = 0;
    virtual void engineSlot9() = 0;
    virtual void engineSlot10() = 0;
    virtual void engineSlot11() = 0;
    virtual void engineSlot12() = 0;
    virtual void engineSlot13() = 0;
    virtual void engineSlot14() = 0;
    virtual void engineSlot15() = 0;
    virtual void engineSlot16() = 0;
    virtual void engineSlot17() = 0;
    virtual void engineSlot18() = 0;
    virtual void engineSlot19() = 0;
    virtual void engineSlot20() = 0;
    virtual void engineSlot21() = 0;
    virtual void engineSlot22() = 0;
    virtual void engineSlot23() = 0;
    virtual void engineSlot24() = 0;
    virtual void engineSlot25() = 0;
    virtual void engineSlot26() = 0;
    virtual void engineSlot27() = 0;
    virtual void engineSlot28() = 0;
    virtual void engineSlot29() = 0;
    virtual void engineSlot30() = 0;
    virtual void engineSlot31() = 0;
    virtual void engineSlot32() = 0;
    virtual void engineSlot33() = 0;
    virtual void engineSlot34() = 0;
    virtual void engineSlot35() = 0;
    virtual void engineSlot36() = 0;
    virtual void engineSlot37() = 0;
    virtual void engineSlot38() = 0;
    virtual void engineSlot39() = 0;
    virtual void engineSlot40() = 0;
    virtual void engineSlot41() = 0;
    virtual void engineSlot42() = 0;
    virtual void engineSlot43() = 0;
    virtual void engineSlot44() = 0;
    virtual void engineSlot45() = 0;
    virtual void engineSlot46() = 0;
    virtual void engineSlot47() = 0;
    virtual void engineSlot48() = 0;
    virtual void engineSlot49() = 0;
    virtual void engineSlot50() = 0;
    virtual void engineSlot51() = 0;
    virtual void engineSlot52() = 0;
    virtual void engineSlot53() = 0;
    virtual void engineSlot54() = 0;
    virtual void engineSlot55() = 0;
    virtual void engineSlot56() = 0;
    virtual void engineSlot57() = 0;
    virtual void engineSlot58() = 0;
    virtual void engineSlot59() = 0;
    virtual void engineSlot60() = 0;
    virtual void engineSlot61() = 0;
    virtual void engineSlot62() = 0;
    virtual void engineSlot63() = 0;
    virtual void engineSlot64() = 0;
    virtual void engineSlot65() = 0;
    virtual void engineSlot66() = 0;
    virtual void engineSlot67() = 0;
    virtual void engineSlot68() = 0;
    virtual void engineSlot69() = 0;
    virtual void engineSlot70() = 0;
    virtual void engineSlot71() = 0;
    virtual void engineSlot72() = 0;
    virtual void engineSlot73() = 0;
    virtual void engineSlot74() = 0;
    virtual void engineSlot75() = 0;
    virtual void engineSlot76() = 0;
    virtual void engineSlot77() = 0;
    virtual void engineSlot78() = 0;
    virtual void engineSlot79() = 0;
    virtual void engineSlot80() = 0;
    virtual void engineSlot81() = 0;
    virtual void engineSlot82() = 0;
    virtual void engineSlot83() = 0;
    virtual void engineSlot84() = 0;
    virtual void engineSlot85() = 0;
    virtual void engineSlot86() = 0;
    virtual void engineSlot87() = 0;
    virtual void engineSlot88() = 0;
    virtual void engineSlot89() = 0;
    virtual void engineSlot90() = 0;
    virtual void engineSlot91() = 0;
    virtual void engineSlot92() = 0;
    virtual void engineSlot93() = 0;
    virtual void engineSlot94() = 0;
    virtual void engineSlot95() = 0;
    virtual void engineSlot96() = 0;
    virtual void engineSlot97() = 0;
    virtual void engineSlot98() = 0;
    virtual void engineSlot99() = 0;
    virtual void engineSlot100() = 0;
    virtual void engineSlot101() = 0;
    virtual void engineSlot102() = 0;
    virtual void engineSlot103() = 0;
    virtual void engineSlot104() = 0;
    virtual void engineSlot105() = 0;
    virtual void engineSlot106() = 0;
    virtual void engineSlot107() = 0;
    virtual void engineSlot108() = 0;
    virtual void engineSlot109() = 0;
    virtual void engineSlot110() = 0;
    virtual void engineSlot111() = 0;
    virtual void engineSlot112() = 0;
    virtual void engineSlot113() = 0;
    virtual void engineSlot114() = 0;
    virtual void engineSlot115() = 0;
    virtual void engineSlot116() = 0;
    virtual void engineSlot117() = 0;
    virtual void engineSlot118() = 0;
    virtual void engineSlot119() = 0;
    virtual void engineSlot120() = 0;
    virtual void engineSlot121() = 0;
    virtual void engineSlot122() = 0;
    virtual void engineSlot123() = 0;
    virtual void engineSlot124() = 0;
    virtual void engineSlot125() = 0;
    virtual void engineSlot126() = 0;
    virtual void engineSlot127() = 0;
    virtual void engineSlot128() = 0;
    virtual void engineSlot129() = 0;
    virtual void engineSlot130() = 0;
    virtual void engineSlot131() = 0;
    virtual void engineSlot132() = 0;
    virtual void engineSlot133() = 0;
    virtual void engineSlot134() = 0;
    virtual void engineSlot135() = 0;
    virtual void engineSlot136() = 0;
    virtual void engineSlot137() = 0;
    virtual void engineSlot138() = 0;
    virtual void engineSlot139() = 0;
    virtual void engineSlot140() = 0;
    virtual void engineSlot141() = 0;
    // Query that decides whether the fallback offset is used.
    virtual bool useFallbackOffset() = 0;

    Float3* ComputeAttachmentOffset(Float3* aResult);
};

extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
extern float DAT_1437960a0;
extern void* DAT_1458ceb28;

extern bool FUN_141249d70(void* aManager, Float3* aOut, bool aFlag);
extern Float3* FUN_140d97fe0(void* aSelf, Float3* aBuf);

// src: reasoned - PlayerCharacter virtual slot 123; fills a 3-float offset with
// defaults, then resolves it through the character or a manager.
Float3* PlayerCharacter::ComputeAttachmentOffset(Float3* aResult)
{
    aResult->x = DAT_145c08da0;
    aResult->y = DAT_145c08da4;
    aResult->z = DAT_145c08da8;

    if (!useFallbackOffset())
    {
        if (FUN_141249d70(DAT_1458ceb28, aResult, true))
        {
            aResult->z += DAT_1437960a0;
            return aResult;
        }
    }

    Float3 buffered;
    Float3* source = FUN_140d97fe0(this, &buffered);
    *aResult = *source;
    return aResult;
}
}   // namespace f4m_140eb5c30

// @f4 0x140eb5ce0
namespace f4m_140eb5ce0 {
extern "C" void FUN_140023740(void* self, void** out);

struct RefCounted_140eb5ce0 {
    void** vtable;
    volatile long refCount;
    uint32_t unk0c;
};

extern "C" void* FUN_140eb5ce0(uint8_t* self)
{
    void* result = nullptr;
    FUN_140023740(self + 0xb1c, &result);
    if (result != nullptr) {
        RefCounted_140eb5ce0* obj = reinterpret_cast<RefCounted_140eb5ce0*>(
            reinterpret_cast<uint8_t*>(result) + 0x20);
        long prev = _InterlockedExchangeAdd(&obj->refCount, -1);
        if ((prev - 1) & 0x3ff) {
        } else {
            void (*dtor)(void*) = reinterpret_cast<void (*)(void*)>(obj->vtable[1]);
            dtor(obj);
        }
    }
    return result;
}
}   // namespace f4m_140eb5ce0

// @f4 0x140eb5d40
namespace f4m_140eb5d40 {
extern "C" void FUN_140023870(void* self, void** out);

struct RefCounted_140eb5ce0 {
    void** vtable;
    volatile long refCount;
    uint32_t unk0c;
};

extern "C" void* FUN_140eb5d40(uint8_t* self)
{
    void* result = nullptr;
    FUN_140023870(self + 0xb1c, &result);
    if (result != nullptr) {
        RefCounted_140eb5ce0* obj = reinterpret_cast<RefCounted_140eb5ce0*>(
            reinterpret_cast<uint8_t*>(result) + 0x20);
        long prev = _InterlockedExchangeAdd(&obj->refCount, -1);
        if ((prev - 1) & 0x3ff) {
        } else {
            void (*dtor)(void*) = reinterpret_cast<void (*)(void*)>(obj->vtable[1]);
            dtor(obj);
        }
    }
    return result;
}
}   // namespace f4m_140eb5d40

// @f4 0x140eb5da0
namespace f4m_140eb5da0 {
// Replaces the reference the player is focused on: the previous one (looked up through its handle) is
// told it lost focus, the new one is told it gained focus and its handle stored, and listeners are
// notified of the change.

struct HandleRefObject
{
    virtual ~HandleRefObject();
    virtual void DeleteThis();

    long packedRefCount;

    void Release()
    {
        if ((_InterlockedDecrement(&packedRefCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

struct ObjectReference;
struct ActorProcess;
struct LinkedHandle
{
    uint32_t value;
    LinkedHandle();
};

struct ObjectReferenceVtbl
{
    void* slots000[0xfe];
    bool (*IsFocusable)(ObjectReference* self);     // 7f0
    void* slot7f8;
    void (*OnFocusGained)(ObjectReference* self);   // 800
};

struct ObjectReference
{
    ObjectReferenceVtbl* vtbl;
    uint8_t unk08[0x18];
    HandleRefObject handleRef;   // 20
    uint8_t unk30[0x2d0];
    ActorProcess* process;       // 300

    LinkedHandle FUN_140411410();
};

struct ActorProcess
{
    uint8_t unk00[0x20];
    void* processData;           // 20

    void FUN_140e2b950(ObjectReference* reference, void* data);
};

struct LinkedObject;
bool FUN_14000ac90(const LinkedHandle& handle, LinkedObject** object);

struct LinkedObject
{
    uint8_t unk00[0x20];
    HandleRefObject handleRef;   // 20
};

// Owning pointer to the object a reference is linked to, looked up from the link handle.
struct LinkedPointer
{
    LinkedObject* object;

    explicit LinkedPointer(const LinkedHandle& handle) : object(0) { FUN_14000ac90(handle, &object); }
    void Release()
    {
        if (object)
            object->handleRef.Release();
    }
};

struct FocusEvent
{
    bool focusChanged;
    bool notify;
};

struct EventSourceHolder
{
    uint8_t unk00[0x10];
    uint8_t source[0x10];        // 10
};

struct EventManager
{
    uint8_t unk00[0x10];
    uint8_t registry[0x10];      // 10
};

extern uint32_t DAT_1438cce04;          // the invalid reference handle
extern EventSourceHolder* DAT_1458d42c0;
extern uint8_t DAT_1458d42d0;
extern EventManager* DAT_1458cec18;

bool FUN_140023740(const uint32_t* handle, ObjectReference** reference);
void FUN_1400229c0(uint32_t* handle, ObjectReference* reference);
void FUN_140435340(LinkedObject** object);
void FUN_140435280(LinkedObject** object);
void FUN_140d7f980(ObjectReference* reference, bool update, int32_t mode);
void FUN_140d8a6d0(ObjectReference* reference);
EventSourceHolder* FUN_1401636d0(uint8_t* storage, uint8_t* registry);
void FUN_140164320(uint8_t* source, FocusEvent* event);

struct PlayerFocus
{
    uint8_t unk000[0xb1c];
    uint32_t focusHandle;              // b1c
    uint8_t unkb20[0x208];
    ObjectReference* focusReference;   // d28

    void FUN_140de9e40();
    void FUN_140eb5da0(ObjectReference* reference);
};

void PlayerFocus::FUN_140eb5da0(ObjectReference* reference)
{
    ObjectReference* lookedUp = 0;
    FUN_140023740(&focusHandle, &lookedUp);
    if (lookedUp)
        lookedUp->handleRef.Release();
    ObjectReference* previous = lookedUp;

    if (reference != previous)
    {
        if (previous)
        {
            LinkedPointer linked(previous->FUN_140411410());
            FUN_140435340(&linked.object);
            if (previous->process && previous->vtbl->IsFocusable(previous))
            {
                FUN_140d7f980(previous, true, 0);
                previous->process->FUN_140e2b950(previous, previous->process->processData);
            }
            linked.Release();
        }
        if (reference)
        {
            reference->vtbl->OnFocusGained(reference);
            FUN_140d8a6d0(reference);
            reference->process->FUN_140e2b950(reference, reference->process->processData);
            uint32_t handle;
            if (!(reference->handleRef.packedRefCount & 0x3ff))
                handle = DAT_1438cce04;
            else
                FUN_1400229c0(&handle, reference);
            focusHandle = handle;
            LinkedPointer linked(reference->FUN_140411410());
            FUN_140435280(&linked.object);
            linked.Release();
        }
        else
        {
            focusReference = 0;
            focusHandle = DAT_1438cce04;
            FUN_140de9e40();
        }
    }

    FocusEvent event = { true, true };
    if (!DAT_1458d42c0)
        DAT_1458d42c0 = FUN_1401636d0(&DAT_1458d42d0, DAT_1458cec18->registry);
    FUN_140164320(DAT_1458d42c0->source, &event);
}
}   // namespace f4m_140eb5da0

// @f4 0x140eb5fc0
namespace f4m_140eb5fc0 {
extern "C" void FUN_140023740(void* self, void** out);
extern "C" uint32_t FUN_140eb6490(void* self, void* a, void* b);

struct Cls_140eb5fc0 {
    uint8_t unk00[0xb1c];
    uint8_t unk_b1c[0x20c];
    void* unk_d28;
    uint8_t unk_d30[8];
    uint32_t unk_d38;
};

struct RefCounted_140eb5fc0 {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" void FUN_140eb5fc0(Cls_140eb5fc0* self, void* arg)
{
    self->unk_d28 = arg;
    if (arg != nullptr) {
        void* result = nullptr;
        FUN_140023740(&self->unk_b1c, &result);
        void* ptr = result;
        if (ptr != nullptr) {
            RefCounted_140eb5fc0* rc = reinterpret_cast<RefCounted_140eb5fc0*>(reinterpret_cast<uint8_t*>(ptr) + 0x20);
            long old = _InterlockedExchangeAdd(&rc->refCount, -1);
            long val = old - 1;
            if ((val & 0x3ff) == 0) {
                void** vtbl = *reinterpret_cast<void***>(rc);
                reinterpret_cast<void(*)(void*)>(vtbl[1])(rc);
            }
            ptr = result;
        }
        self->unk_d38 = FUN_140eb6490(self, ptr, arg);
    }
}
}   // namespace f4m_140eb5fc0
