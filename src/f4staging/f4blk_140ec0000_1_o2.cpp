// src/f4staging/f4blk_140ec0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include <intrin.h>
#include "Actor.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include <new>

// @f4 0x140ec1110
namespace f4m_140ec1110 {
class TBO_InstanceData {
public:
  virtual ~TBO_InstanceData() throw();
  long refCount;
};
class TESObjectWEAP {
public:
  class InstanceData : public TBO_InstanceData {
  public:
    char instanceData[0x110 - 0x10];
    unsigned uiFlags;
    char combatData[0x137 - 0x114];
    char eType;
    bool IsFlagSet(unsigned bit) const { return ((uiFlags >> bit) & 1) != 0; }
  };
  char formData[0x198];
  InstanceData WeaponData;
};
template <class T> class BGSObjectInstanceT {
public:
  T *pObject;
  TESObjectWEAP::InstanceData *pInstanceData;
  bool TestFlag(unsigned bit) const {
    return pInstanceData ? pInstanceData->IsFlagSet(bit)
                         : pObject->WeaponData.IsFlagSet(bit);
  }
  ~BGSObjectInstanceT() {
    TBO_InstanceData *p = pInstanceData;
    if (p && !_InterlockedDecrement(&p->refCount))
      delete p;
  }
};
class BGSEquipIndex {
public:
  unsigned uiIndex;
};
extern BGSEquipIndex DAT_1458e2998;
class HUDModeType;
namespace InterfaceStrings {
BSFixedString const &QVATSMenu() throw();
}
class UI {
public:
  bool IsVATSMenuOpen() { return GetMenuOpen(InterfaceStrings::QVATSMenu()); }
  bool GetMenuOpen(BSFixedString const &) throw();
};
class PlayerCamera;
class PlayerControls;
class TESObjectREFR {
public:
  virtual ~TESObjectREFR() throw();
  char referenceData[0x128 - 8];
};
class ActorState {
public:
  virtual bool SetInIronSightsImpl(bool abSighted) throw();
  unsigned movementState;
  unsigned : 14;
  unsigned nGunState : 4;
  bool IsInIronSights() const { return (nGunState == 6 || nGunState == 8); }
};
class Actor : public TESObjectREFR, public ActorState {
protected:
  virtual bool SetInIronSightsImpl(bool) throw();

public:
  void StopSprinting() throw();
  BGSObjectInstanceT<TESObjectWEAP> GetCurrentWeapon(BGSEquipIndex) const
      throw();
  bool PerformAction(unsigned, TESObjectREFR *) throw();
};
class PlayerCharacter : public Actor {
public:
  char actorAndPlayerData[0xcd8 - 16];
  unsigned char otherFlags : 3;
  unsigned char sprinting : 1;
  void ToggleSprint() { sprinting = ~sprinting; }

protected:
  virtual bool SetInIronSightsImpl(bool abSighted) throw();

public:
  void EnterIronSights() throw();
  void ExitIronSights() throw();
  void StopIronSightsImageSpace() throw();
};
class VATS {
public:
  char state[0x40];
  unsigned eMode;
};
extern VATS *DAT_1458e2a30;
extern UI *DAT_1458d0898;
extern PlayerCamera *DAT_1458ceb28;
extern PlayerControls *DAT_1459da218;
namespace InterfaceStrings {
BSFixedString const &QScopeMenu() throw();
}
class PlayerCamera {
  friend class PlayerCharacter;
  bool QCameraEquals(unsigned) const throw();
};
enum UI_MESSAGE_TYPE { kUpdate, kShow };
class BSUIMessageData {
public:
  static void SendUIMessage(BSFixedString const &, UI_MESSAGE_TYPE,
                            unsigned) throw();
};
extern bool FUN_140f43c70(PlayerControls const *) throw();
namespace ActorUtils {
int GetAttackAction(BGSObjectInstanceT<TESObjectWEAP> const &) throw();
}
class ScopeMenu {
public:
  enum ScopeReason { kEnter, kExit };
  static void PlayIronSightsSound(TESObjectWEAP const &, ScopeReason) throw();
};
namespace HUDMode {
HUDModeType const &QIronSights() throw();
}
extern void FUN_140ae1ff0(HUDModeType const &) throw();
extern void FUN_140ae2030(HUDModeType const &) throw();

// src: PC_PDB_2019 0x140ec1110
bool PlayerCharacter::SetInIronSightsImpl(bool abSighted) throw() {
  bool changed;
  if (abSighted != IsInIronSights()) {
    if (abSighted && sprinting) {
      StopSprinting();
      ToggleSprint();
    }
    changed = Actor::SetInIronSightsImpl(abSighted);
    if (changed) {
      BGSObjectInstanceT<TESObjectWEAP> weapon =
          GetCurrentWeapon(DAT_1458e2998);
      bool scoped = weapon.pObject && weapon.TestFlag(21) &&
                    !DAT_1458d0898->IsVATSMenuOpen() &&
                    !DAT_1458ceb28->QCameraEquals(12);
      ScopeMenu::ScopeReason reason =
          abSighted ? ScopeMenu::kEnter : ScopeMenu::kExit;
      if (abSighted && scoped)
        BSUIMessageData::SendUIMessage(InterfaceStrings::QScopeMenu(), kShow,
                                       reason);
      BSUIMessageData::SendUIMessage(InterfaceStrings::QScopeMenu(), kUpdate,
                                     reason);
      if (abSighted && FUN_140f43c70(DAT_1459da218) && weapon.pObject &&
          weapon.pObject->WeaponData.eType == 9 && weapon.TestFlag(15))
        PerformAction(ActorUtils::GetAttackAction(weapon), 0);
      if (weapon.pObject)
        ScopeMenu::PlayIronSightsSound(*weapon.pObject, reason);
      if (abSighted) {
        EnterIronSights();
        if (!DAT_1458e2a30->eMode && !DAT_1458ceb28->QCameraEquals(12))
          FUN_140ae1ff0(HUDMode::QIronSights());
      } else {
        ExitIronSights();
        StopIronSightsImageSpace();
        if (!DAT_1458e2a30->eMode && !DAT_1458ceb28->QCameraEquals(12))
          FUN_140ae2030(HUDMode::QIronSights());
      }
    }
  } else {
    changed = false;
  }
  return changed;
}
}   // namespace f4m_140ec1110

// @f4 0x140ec13a0
namespace f4m_140ec13a0 {
// src: modding community (BSIntrusiveRefCounted: the reference count at +8; the last release deletes it)
class PlayerQueryRefCounted {
public:
    virtual void DeletingDestructor(uint32_t flags);  // slot 0: the scalar deleting destructor (1 frees the memory)

    volatile long refCount;  // 08
};

// src: reasoned layout from this function: the item the query finds (a type byte at +0x2CF; 9 is the type this needs)
struct PlayerQueryItem {
    uint8_t unk000[0x2cf];
    uint8_t type;   // 2CF
};

// src: reasoned layout from this function: the query result, the item and a reference held on its owner
struct PlayerQueryResult {
    PlayerQueryItem* item;            // 00
    PlayerQueryRefCounted* owner;     // 08 (holds a reference)

    ~PlayerQueryResult() throw()
    {
        PlayerQueryRefCounted* released = owner;
        if (released && _InterlockedDecrement(&released->refCount) == 0) {
            released->DeletingDestructor(1);
        }
    }
};

class PlayerCharacterQueryView;
class PlayerTutorialManager;
extern uint32_t DAT_1458e2998;                     // the key the query uses
extern PlayerTutorialManager* DAT_1459da218;       // the manager notified
void FUN_140dffd00(PlayerCharacterQueryView* player, PlayerQueryResult* result, uint32_t key) throw();  // runs the query
bool FUN_140f43c90(PlayerTutorialManager* manager) throw();                                         // first state test
bool FUN_140f43c70(PlayerTutorialManager* manager) throw();                                         // second state test
uint32_t FUN_140ca5c10(PlayerQueryResult* result) throw();                                          // the result's message
void FUN_140f42fe0(PlayerTutorialManager* manager, uint32_t message, uint32_t kind) throw();        // posts a message

// src: RTTI (slot 38 of PlayerCharacter's vtable for its base at +0x128); the function's name is not known. Unless
// the flag is set, runs the query and, for a type-9 item, posts message 0x6E (first state) or the result's message
// (second state) to DAT_1459da218.
void FUN_140ec13a0(void* base, bool flag)
{
    PlayerQueryResult result;
    FUN_140dffd00(reinterpret_cast<PlayerCharacterQueryView*>(reinterpret_cast<char*>(base) - 0x128), &result, DAT_1458e2998);
    if (!flag && result.item && result.item->type == 9) {
        if (FUN_140f43c90(DAT_1459da218)) {
            FUN_140f42fe0(DAT_1459da218, 0x6e, 2);
        } else if (FUN_140f43c70(DAT_1459da218)) {
            PlayerTutorialManager* manager = DAT_1459da218;
            FUN_140f42fe0(manager, FUN_140ca5c10(&result), 2);
        }
    }
}
}   // namespace f4m_140ec13a0

// @f4 0x140ec1450
namespace f4m_140ec1450 {
class NiNode;
class NiAVObject;
template <class T> class NiPointer {
public:
  T *object;
  NiPointer() : object(0) {}
  static T *Acquire(T *ptr) {
    if (ptr)
      ptr->IncRefCount();
    return ptr;
  }
  NiPointer(T *const &ptr) : object(Acquire(ptr)) {}
  ~NiPointer() {
    if (object)
      object->DecRefCount();
  }
  T *get() const { return object; }
};

class NiAVObject : public NiRefObject {
public:
  virtual const class NiRTTI *GetRTTI() const;
  virtual NiNode *IsNode();
  virtual const NiNode *IsNode() const;
};

class BipedAnim;
struct BIPOBJECT {
  char head[0x30];
  NiAVObject *partClone;
  char tail[0x58 - 0x38];
};

class BipedAnim {
public:
  long refCount;
  char header[0x0c];
  BIPOBJECT object[1];
  void FUN_1401bdc10() throw();
  ~BipedAnim() { FUN_1401bdc10(); }
  static void operator delete(void *storage) {
    MemoryManager::Instance().Deallocate(storage, false);
  }
};

class BipedPtr {
public:
  BipedAnim *pPtr;
  BipedPtr(const BipedPtr &other) : pPtr(other.pPtr) {
    BipedAnim *p = other.pPtr;
    if (p)
      _InterlockedIncrement(&p->refCount);
  }
  BipedPtr &operator=(const BipedPtr &other) {
    BipedAnim *const &newPtr = other.pPtr;
    if (newPtr != pPtr) {
      BipedAnim *oldPtr = pPtr;
      pPtr = newPtr;
      if (pPtr)
        _InterlockedIncrement(&pPtr->refCount);
      if (oldPtr && _InterlockedDecrement(&oldPtr->refCount) == 0)
        delete oldPtr;
    }
    return *this;
  }
  BipedAnim *get() const { return pPtr; }
  ~BipedPtr() {
    BipedAnim *entry = pPtr;
    if (entry && _InterlockedDecrement(&entry->refCount) == 0)
      delete entry;
  }
};

struct NodeVisibility {
  const bool &recurse;
  const bool &show;
};
extern void FUN_140ecefb0(NiNode *, const NodeVisibility &);
extern int FUN_1403f5f30(TESObjectREFR *);
struct ActorMethods {
  void *beforeGetBiped[161];
  const BipedPtr *(*GetBiped)(Actor *, bool);
  static const ActorMethods &Get(Actor *actor) {
    return **reinterpret_cast<const ActorMethods *const *>(actor);
  }
};
class PlayerCharacter : public Actor {
protected:
  void ShowHidePipboyFX(bool abShow) throw();
};

static inline void ShowNode(NiAVObject *root, bool recurse, bool show) {
  if (NiNode *node = root->IsNode()) {
    NodeVisibility visit = {recurse, show};
    FUN_140ecefb0(node, visit);
  }
}
// src: PC_PDB_2019 0x140ec1450
void PlayerCharacter::ShowHidePipboyFX(bool abShow) throw() {
  int slot = FUN_1403f5f30(this);
  if (slot != -1) {
    BipedPtr spBiped = *ActorMethods::Get(this).GetBiped(this, false);
    NiAVObject *root =
        (spBiped.pPtr
             ? NiPointer<NiAVObject>(spBiped.pPtr->object[slot].partClone)
             : NiPointer<NiAVObject>(0))
            .get();
    if (root)
      ShowNode(root, true, abShow);
    spBiped = *ActorMethods::Get(this).GetBiped(this, true);
    root = (spBiped.pPtr
                ? NiPointer<NiAVObject>(spBiped.pPtr->object[slot].partClone)
                : NiPointer<NiAVObject>(0))
               .get();
    if (root)
      ShowNode(root, true, abShow);
  }
}
}   // namespace f4m_140ec1450

// @f4 0x140ec1a70
namespace f4m_140ec1a70 {
// The character-state enum and the Havok character context.  src: RTTI (PDB types)
namespace hknpCharacterState {
    enum hknpCharacterStateType { kInvalid = 0 };
}

class hknpCharacterContext {
public:
    hknpCharacterState::hknpCharacterStateType getState() const;
};

// The character controller; its context sits at +0x2a0.  src: reasoned name
class bhkCharacterController {
public:
    uint8_t m_pad000[0x2a0];
    hknpCharacterContext m_context;
};

// The actor.  src: PC_PDB_2019 0x140ec1a70
class Actor {
public:
    virtual void a0();  virtual void a1();  virtual void a2();  virtual void a3();
    virtual void a4();  virtual void a5();  virtual void a6();  virtual void a7();
    virtual void a8();  virtual void a9();  virtual void a10(); virtual void a11();
    virtual void a12(); virtual void a13(); virtual void a14(); virtual void a15();
    virtual void a16(); virtual void a17(); virtual void a18(); virtual void a19();
    virtual void a20(); virtual void a21(); virtual void a22(); virtual void a23();
    virtual void a24(); virtual void a25(); virtual void a26(); virtual void a27();
    virtual void a28(); virtual void a29(); virtual void a30(); virtual void a31();
    virtual void a32(); virtual void a33(); virtual void a34(); virtual void a35();
    virtual void a36(); virtual void a37(); virtual void a38(); virtual void a39();
    virtual void a40(); virtual void a41(); virtual void a42(); virtual void a43();
    virtual void a44(); virtual void a45(); virtual void a46(); virtual void a47();
    virtual void a48(); virtual void a49(); virtual void a50(); virtual void a51();
    virtual void a52(); virtual void a53(); virtual void a54(); virtual void a55();
    virtual void a56(); virtual void a57(); virtual void a58(); virtual void a59();
    virtual void a60(); virtual void a61(); virtual void a62(); virtual void a63();
    virtual void a64(); virtual void a65(); virtual void a66(); virtual void a67();
    virtual void a68(); virtual void a69(); virtual void a70(); virtual void a71();
    virtual void a72(); virtual void a73(); virtual void a74(); virtual void a75();
    virtual void a76(); virtual void a77(); virtual void a78(); virtual void a79();
    virtual void a80(); virtual void a81(); virtual void a82(); virtual void a83();
    virtual void a84(); virtual void a85(); virtual void a86(); virtual void a87();
    virtual void a88(); virtual void a89(); virtual void a90(); virtual void a91();
    virtual void a92(); virtual void a93(); virtual void a94(); virtual void a95();
    virtual void a96(); virtual void a97(); virtual void a98(); virtual void a99();
    virtual void a100(); virtual void a101(); virtual void a102(); virtual void a103();
    virtual void a104(); virtual void a105(); virtual void a106(); virtual void a107();
    virtual void a108(); virtual void a109(); virtual void a110(); virtual void a111();
    virtual void a112(); virtual void a113(); virtual void a114(); virtual void a115();
    virtual void a116(); virtual void a117(); virtual void a118(); virtual void a119();
    virtual void a120(); virtual void a121(); virtual void a122(); virtual void a123();
    virtual void a124(); virtual void a125(); virtual void a126(); virtual void a127();
    virtual void a128(); virtual void a129(); virtual void a130(); virtual void a131();
    virtual void a132(); virtual void a133(); virtual void a134(); virtual void a135();
    virtual void a136(); virtual void a137(); virtual void a138(); virtual void a139();
    virtual void a140(); virtual void a141();

    virtual bool Target() const;   // slot 0x8e

    bhkCharacterController* GetCharController() const;
};

// The player character; the movement filter's v-table sub-object is at +0x4c0.
class PlayerCharacter : public Actor {
public:
    virtual bool ShouldPlayLargeDeltas() const;
};

// Large movement deltas are played while the controller is idle.
bool PlayerCharacter::ShouldPlayLargeDeltas() const
{
    const Actor* pActor = (const Actor*)((const char*)this - 0x4c0);
    if (pActor->Target() && pActor->GetCharController() &&
        pActor->GetCharController()->m_context.getState() == 0)
        return true;
    return false;
}
}   // namespace f4m_140ec1a70

// @f4 0x140ec1ad0
namespace f4m_140ec1ad0 {
// The interface this routine is a slot of. The character implements it past its own data, so the
// pointer the call hands over is not a pointer to the character.  // src: RTTI
struct IMovementPlayerControlsFilter;

// Stands in for the character: only the flag this routine reads.
struct PlayerCharacter {
    unsigned char pad_000[0x134];  // +0x000
    unsigned int flags;            // +0x134
};

// Whether the three bits of the character's own flag that sit one bit in have reached the third of
// them. The routine is reached through the character's controls-filter interface, which sits 0x4c0
// into the character, so the character itself lies that far below the pointer the call hands over.
bool FUN_140ec1ad0(const IMovementPlayerControlsFilter* controlsFilter)
{
    const PlayerCharacter* character = reinterpret_cast<const PlayerCharacter*>(
        reinterpret_cast<const unsigned char*>(controlsFilter) - 0x4c0);

    int state = (character->flags >> 1) & 7;

    return state >= 3;
}
}   // namespace f4m_140ec1ad0

// @f4 0x140ec1af0
namespace f4m_140ec1af0 {
// src: PC_PDB_2019 0x140ec1af0

class Actor;

struct ActorVTable
{
    char padFirst[0x470];
    bool (__fastcall *const fnFirst)(const Actor* self);
    char padSecond[0x8a8 - 0x470 - 8];
    bool (__fastcall *const fnSecond)(const Actor* self);
};

class Actor
{
public:
    bool UseScreenSpaceMovement() const;
};

class PlayerCharacter
{
protected:
    virtual bool DampenRotationInput() const;
};

bool PlayerCharacter::DampenRotationInput() const
{
    const Actor* actor = reinterpret_cast<const Actor*>(reinterpret_cast<const char*>(this) - 0x4c0);
    if ((*reinterpret_cast<const ActorVTable* const*>(actor))->fnFirst(actor) &&
        actor->UseScreenSpaceMovement() &&
        !(*reinterpret_cast<const ActorVTable* const*>(actor))->fnSecond(actor))
        return true;
    return false;
}
}   // namespace f4m_140ec1af0

// @f4 0x140ec1d30
namespace f4m_140ec1d30 {
// The record that holds this part at 0x4c0 (virtual 0x470).
class FUN_140ec1d30_Outer
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();
    virtual void Unk00A();
    virtual void Unk00B();
    virtual void Unk00C();
    virtual void Unk00D();
    virtual void Unk00E();
    virtual void Unk00F();
    virtual void Unk010();
    virtual void Unk011();
    virtual void Unk012();
    virtual void Unk013();
    virtual void Unk014();
    virtual void Unk015();
    virtual void Unk016();
    virtual void Unk017();
    virtual void Unk018();
    virtual void Unk019();
    virtual void Unk01A();
    virtual void Unk01B();
    virtual void Unk01C();
    virtual void Unk01D();
    virtual void Unk01E();
    virtual void Unk01F();
    virtual void Unk020();
    virtual void Unk021();
    virtual void Unk022();
    virtual void Unk023();
    virtual void Unk024();
    virtual void Unk025();
    virtual void Unk026();
    virtual void Unk027();
    virtual void Unk028();
    virtual void Unk029();
    virtual void Unk02A();
    virtual void Unk02B();
    virtual void Unk02C();
    virtual void Unk02D();
    virtual void Unk02E();
    virtual void Unk02F();
    virtual void Unk030();
    virtual void Unk031();
    virtual void Unk032();
    virtual void Unk033();
    virtual void Unk034();
    virtual void Unk035();
    virtual void Unk036();
    virtual void Unk037();
    virtual void Unk038();
    virtual void Unk039();
    virtual void Unk03A();
    virtual void Unk03B();
    virtual void Unk03C();
    virtual void Unk03D();
    virtual void Unk03E();
    virtual void Unk03F();
    virtual void Unk040();
    virtual void Unk041();
    virtual void Unk042();
    virtual void Unk043();
    virtual void Unk044();
    virtual void Unk045();
    virtual void Unk046();
    virtual void Unk047();
    virtual void Unk048();
    virtual void Unk049();
    virtual void Unk04A();
    virtual void Unk04B();
    virtual void Unk04C();
    virtual void Unk04D();
    virtual void Unk04E();
    virtual void Unk04F();
    virtual void Unk050();
    virtual void Unk051();
    virtual void Unk052();
    virtual void Unk053();
    virtual void Unk054();
    virtual void Unk055();
    virtual void Unk056();
    virtual void Unk057();
    virtual void Unk058();
    virtual void Unk059();
    virtual void Unk05A();
    virtual void Unk05B();
    virtual void Unk05C();
    virtual void Unk05D();
    virtual void Unk05E();
    virtual void Unk05F();
    virtual void Unk060();
    virtual void Unk061();
    virtual void Unk062();
    virtual void Unk063();
    virtual void Unk064();
    virtual void Unk065();
    virtual void Unk066();
    virtual void Unk067();
    virtual void Unk068();
    virtual void Unk069();
    virtual void Unk06A();
    virtual void Unk06B();
    virtual void Unk06C();
    virtual void Unk06D();
    virtual void Unk06E();
    virtual void Unk06F();
    virtual void Unk070();
    virtual void Unk071();
    virtual void Unk072();
    virtual void Unk073();
    virtual void Unk074();
    virtual void Unk075();
    virtual void Unk076();
    virtual void Unk077();
    virtual void Unk078();
    virtual void Unk079();
    virtual void Unk07A();
    virtual void Unk07B();
    virtual void Unk07C();
    virtual void Unk07D();
    virtual void Unk07E();
    virtual void Unk07F();
    virtual void Unk080();
    virtual void Unk081();
    virtual void Unk082();
    virtual void Unk083();
    virtual void Unk084();
    virtual void Unk085();
    virtual void Unk086();
    virtual void Unk087();
    virtual void Unk088();
    virtual void Unk089();
    virtual void Unk08A();
    virtual void Unk08B();
    virtual void Unk08C();
    virtual void Unk08D();    virtual void Run();
};

struct FUN_140ec1d30_Inner
{
    void FUN_140ec1d30();
};

void FUN_140ec1d30_Inner::FUN_140ec1d30()
{
    reinterpret_cast<FUN_140ec1d30_Outer*>(reinterpret_cast<char*>(this) - 0x4c0)->Run();
}
}   // namespace f4m_140ec1d30

// @f4 0x140ec1d50
namespace f4m_140ec1d50 {
// src: PC_PDB_2019 0x140ec1d50
class __declspec(align(16)) NiPoint3A : public NiPoint3
{
};

// src: PC_PDB_2019 0x140ec1d50
struct MovementData
{
    NiPoint3A MovementRotation;
    NiPoint3A RotationSpeed;
    float fMovementSpeed;
};

// src: PC_PDB_2019 0x140ec1d50
class PlayerCharacter
{
protected:
    virtual void FilterDampenedOutput(const MovementData&, MovementData& arInOutData) const;
};

// src: PC_PDB_2019 for the class name; reasoned names for the dialogue movement guards.
class MenuTopicManager
{
    // The leading state is outside the movement filter.
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint32_t : 32;

public:
    bool dialogueActive;
    uint8_t : 8;
    uint8_t : 8;
    uint8_t : 8;
    bool dampenMovement;
};

extern const float DAT_143792ac0;
extern const float DAT_143792aa8;
extern const float DAT_143795a0c;
extern const float DAT_142c4b194;
extern const float DAT_14372c0a8;
extern MenuTopicManager* DAT_1458ceb30;

// src: PC_PDB_2019 0x140ec1d50
void PlayerCharacter::FilterDampenedOutput(const MovementData&, MovementData& arInOutData) const
{
    const float lowestPitchDegrees = DAT_143792ac0;
    const float radiansPerDegree = 0.01745329252f;
    const float pitch = arInOutData.MovementRotation.x;
    const float lowerPitch = lowestPitchDegrees * radiansPerDegree;
    const float angleTolerance = DAT_142c4b194;
    const bool atLowerLimit = pitch > lowerPitch
        ? !(pitch - lowerPitch >= angleTolerance)
        : !(lowerPitch - pitch >= angleTolerance);

    if (atLowerLimit && arInOutData.RotationSpeed.x < 0.0f) {
        arInOutData.RotationSpeed.x = 0.0f;
    } else {
        const float upperPitch = DAT_143792aa8 * radiansPerDegree;
        const bool atUpperLimit = pitch > upperPitch
            ? !(pitch - upperPitch >= angleTolerance)
            : !(upperPitch - pitch >= angleTolerance);
        if (atUpperLimit && !(0.0f >= arInOutData.RotationSpeed.x)) {
            arInOutData.RotationSpeed.x = 0.0f;
        }
    }

    const MenuTopicManager* topicManager = DAT_1458ceb30;
    if (topicManager->dialogueActive && topicManager->dampenMovement
        && arInOutData.fMovementSpeed > 0.0f) {
        arInOutData.fMovementSpeed *= DAT_14372c0a8;
    }
}
}   // namespace f4m_140ec1d50

// @f4 0x140ec1e10
namespace f4m_140ec1e10 {
extern "C" bool FUN_140db0240(void* self);

struct Cls_140ec1e10 {
    void* vtable;
    uint8_t unk08[0x468];
};

struct Vtbl_140ec1e10 {
    void* unk00[0x8e];
    bool (__fastcall* fn470)(void* self);
};

extern "C" bool FUN_140ec1e10(Cls_140ec1e10* self)
{
    Cls_140ec1e10* obj = reinterpret_cast<Cls_140ec1e10*>(reinterpret_cast<uint8_t*>(self) - 0x4c0);
    if (FUN_140db0240(obj)) {
        Vtbl_140ec1e10* vt = *reinterpret_cast<Vtbl_140ec1e10**>(obj);
        if (vt->fn470(obj)) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_140ec1e10

// @f4 0x140ec1e50
namespace f4m_140ec1e50 {
class Actor {
public:
    virtual ~Actor();
    char pad[0x4b8];
    float GetNormalizedAngleAcceleration() const;
};

class IMovementPlayerControlsFilter {
public:
    virtual ~IMovementPlayerControlsFilter();
protected:
    virtual float GetNormalizedAngleAccelerationMultiplier() const;
};

class PlayerCharacter : public Actor, public IMovementPlayerControlsFilter {
protected:
    virtual float GetNormalizedAngleAccelerationMultiplier() const;
};

// src: PC_PDB_2019 0x140ec1e50
float PlayerCharacter::GetNormalizedAngleAccelerationMultiplier() const {
    return GetNormalizedAngleAcceleration();
}
}   // namespace f4m_140ec1e50

// @f4 0x140ec1e70
namespace f4m_140ec1e70 {
extern uint32_t DAT_1438cce04;
extern float DAT_143795f20;

struct BSPathingSolution;
struct TESObjectREFR;

struct BSHandleRefObject {
    virtual void VFunc00();
    virtual void DeleteThis();
    volatile long refCount;

    void DecRefCount() {
        if ((_InterlockedDecrement(&refCount) & 0x3FF) == 0) {
            DeleteThis();
        }
    }
};

struct TESObjectREFR {
    uint8_t baseData[0x20];
    BSHandleRefObject handleRef;
};

struct ObjectRefHandle;
extern bool FUN_14000ac90(const ObjectRefHandle* handle, TESObjectREFR*& outRef);
extern bool FUN_140315340(TESObjectREFR* furniture);
extern float FUN_14249d0b0(const BSPathingSolution* solution);
extern void FUN_140daeec0(void* actor);

struct ObjectRefHandle {
    uint32_t value;
    ObjectRefHandle() : value(DAT_1438cce04) {}
    ObjectRefHandle(const ObjectRefHandle& rhs) : value(rhs.value) {}

    TESObjectREFR* Get() const {
        TESObjectREFR* ref = 0;
        FUN_14000ac90(this, ref);
        return ref;
    }
};

struct AIProcess {
    ObjectRefHandle FUN_140e75370();
};

struct MovementMessageNewPath {
    uint8_t header[0x18];
    BSPathingSolution* pathingSolution;
};

class PlayerCharacter {
public:
    uint8_t actorData[0x2F8];
    AIProcess* currentProcess;

    ObjectRefHandle GetOccupiedFurniture() const {
        if (currentProcess) {
            return currentProcess->FUN_140e75370();
        }
        return ObjectRefHandle();
    }

    virtual void ValidateNewPath(const MovementMessageNewPath& arNewPathMessage);
};

// src: PC_PDB_2019 0x140ec1e70
void PlayerCharacter::ValidateNewPath(const MovementMessageNewPath& arNewPathMessage)
{
    ObjectRefHandle handle = currentProcess ? ObjectRefHandle(currentProcess->FUN_140e75370()) : ObjectRefHandle();
    TESObjectREFR* furniture = handle.Get();
    if (furniture) {
        if (FUN_140315340(furniture)) {
            BSPathingSolution* solution = arNewPathMessage.pathingSolution;
            if (solution) {
                float maxDist = DAT_143795f20;
                if (FUN_14249d0b0(solution) > maxDist) {
                    FUN_140daeec0(this);
                }
            }
        }
        furniture->handleRef.DecRefCount();
    }
}
}   // namespace f4m_140ec1e70

// @f4 0x140ec1f40
namespace f4m_140ec1f40 {
class ActorValueInfo;

class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo &arInfo) const;
    float GetValue(const ActorValueInfo &arInfo) const throw() { return GetActorValue(arInfo); }
};

class ActorValue {
public:
    char pad000[0xd0];
    ActorValueInfo *pExperience;
};
extern ActorValue &FUN_14006b1f0() throw();

struct XPChangeData {
    XPChangeData(unsigned int auiLevel, float afOriginal, float afDelta, bool abSyncing) throw();
    unsigned int uiLevel;
    float fOriginal;
    float fDelta;
    unsigned int uiExtra;
};

template <class T>
struct BSTOptional {
    T value;
    bool bEngaged;
    BSTOptional(const T &arValue) : value(arValue), bEngaged(true) {}
    BSTOptional &operator=(const T &arValue) {
        if (bEngaged) {
            value = arValue;
        } else {
            new (&value) T(arValue);
            bEngaged = true;
        }
        return *this;
    }
};

class HUDExperienceUpdateEvent {
public:
    HUDExperienceUpdateEvent(const XPChangeData &arData) : XPChange(arData) {}
    BSTOptional<XPChangeData> XPChange;
};

struct PerkPointIncreaseEvent {
    unsigned char ucPerkCount;
};

template <class T>
class BSTEventSource {
public:
    void Notify(const T &arEvent) throw();
};

extern char *DAT_1458cec18;
extern char *DAT_145a64be8;
extern char DAT_145a64c50[];
extern char *DAT_145a69a68;
extern char DAT_145a69a70[];

namespace BSTGlobalEvent {
    template <class T>
    class EventSource {
    public:
        EventSource(void *apSource) throw();
    };
}

namespace GamePlayFormulas {
    float GetRequiredExperiencePoints(unsigned int auiLevel) throw();
}

class TESObjectREFR {
public:
    virtual ~TESObjectREFR();
    char pad008[0x50];
};

class Actor : public TESObjectREFR, public ActorValueOwner {
public:
    unsigned short GetLevel() const throw();
};

class PlayerCharacter : public Actor {
public:
    char pad060[0xcf1 - 0x60];
    unsigned char ucPerkCount;
    char padCF2[0xde0 - 0xcf2];
    BSTOptional<XPChangeData> LastXPChange;
    char padDF4[0xdfc - 0xdf4];
    unsigned char ucFlagsDFC;

    bool UpdateLevel() throw();
    void OnExperienceModified(float aOriginalValue, float aDelta);
};

extern PlayerCharacter *DAT_145aa4388;
extern unsigned int DAT_145adbe00;
extern float DAT_145adbe04;
extern float DAT_145adbe08;

template <class T>
static inline BSTEventSource<T> *GetEventSource(char *&arpSource, char *apStorage) {
    if (!arpSource)
        arpSource = reinterpret_cast<char *>(new (apStorage) BSTGlobalEvent::EventSource<T>(DAT_1458cec18 + 16));
    return reinterpret_cast<BSTEventSource<T> *>(arpSource + 16);
}

// src: PC_PDB_2019 0x140ec1f40
void PlayerCharacter::OnExperienceModified(float aOriginalValue, float aDelta) {
    unsigned int uiOldLevel = GetLevel();
    XPChangeData xpChange(uiOldLevel, aOriginalValue, aDelta, ((ucFlagsDFC >> 1) & 1) != 0);
    if (ucFlagsDFC & 2)
        LastXPChange = xpChange;
    GetEventSource<HUDExperienceUpdateEvent>(DAT_145a64be8, DAT_145a64c50)->Notify(HUDExperienceUpdateEvent(xpChange));
    if (UpdateLevel()) {
        unsigned char ucPerks = ucPerkCount;
        unsigned char ucNewCount = static_cast<unsigned char>(ucPerks - uiOldLevel + GetLevel());
        ucPerkCount = ucNewCount;
        PerkPointIncreaseEvent event = { ucNewCount };
        GetEventSource<PerkPointIncreaseEvent>(DAT_145a69a68, DAT_145a69a70)->Notify(event);
    }
    unsigned int uiLevel = DAT_145aa4388->GetLevel();
    float fRequired = GamePlayFormulas::GetRequiredExperiencePoints(uiLevel + 1) - GamePlayFormulas::GetRequiredExperiencePoints(uiLevel);
    PlayerCharacter *pPlayer = DAT_145aa4388;
    float fCurrent = pPlayer->GetValue(*FUN_14006b1f0().pExperience) - GamePlayFormulas::GetRequiredExperiencePoints(pPlayer->GetLevel());
    DAT_145adbe00 = DAT_145aa4388->GetLevel();
    DAT_145adbe04 = fCurrent;
    DAT_145adbe08 = fRequired;
}
}   // namespace f4m_140ec1f40
