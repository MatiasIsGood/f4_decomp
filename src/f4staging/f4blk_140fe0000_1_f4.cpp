// src/f4staging/f4blk_140fe0000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"
#include <intrin.h>
#include <stddef.h>
#include "TESForm.h"
#include "BSTArray.h"
#include <new>
#include "BSSpinLock.h"
#include "MemoryManager.h"

// @f4 0x140fe10d0
#pragma push_macro("VPAD8")
namespace f4m_140fe10d0 {
#define VPAD8(n) virtual void n##0() throw(); virtual void n##1() throw(); virtual void n##2() throw(); virtual void n##3() throw(); virtual void n##4() throw(); virtual void n##5() throw(); virtual void n##6() throw(); virtual void n##7() throw();

class MemoryManager;
extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern void FUN_141b0f450(char*, unsigned*) throw();
extern void* FUN_141b0efd0(MemoryManager*, unsigned __int64, unsigned, bool) throw();

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject() throw();
    virtual void DeleteThis() throw();
    volatile long refCount;
    void IncRef() throw() { _InterlockedIncrement(&refCount); }
    void DecRef() throw() {
        if (((_InterlockedExchangeAdd(&refCount, -1) - 1) & 0x3ff) == 0)
            DeleteThis();
    }
};

template <class T>
class NiPointer {
public:
    T* ptr;
    NiPointer() throw() : ptr(0) {}
    NiPointer(T* p) throw() : ptr(p) {
        if (ptr)
            ptr->IncRef();
    }
    NiPointer(const NiPointer& o) throw() : ptr(o.ptr) {
        if (ptr)
            ptr->IncRef();
    }
    ~NiPointer() throw() {
        if (ptr)
            ptr->DecRef();
    }
    NiPointer& operator=(T* p) throw() {
        if (ptr != p) {
            T* old = ptr;
            if (p)
                p->IncRef();
            ptr = p;
            if (old)
                old->DecRef();
        }
        return *this;
    }
    operator T*() const throw() { return ptr; }
    T* operator->() const throw() { return ptr; }
};

template <unsigned IndexBits, unsigned AgeBits>
class BSUntypedPointerHandle {
public:
    unsigned value;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    explicit BSPointerHandle(T* p) throw() { value = p->FUN_140411410().value; }
    BSPointerHandle() throw() { value = 0; }
    BSPointerHandle(const BSPointerHandle& h) throw() { value = h.value; }
    operator bool() const throw() { return value != 0; }
};
class Actor;
class TESForm {
public:
    virtual ~TESForm() throw();
    VPAD8(form00)
    VPAD8(form01)
    VPAD8(form02)
    VPAD8(form03)
    VPAD8(form04)
    VPAD8(form05)
    VPAD8(form06)
    VPAD8(form07)
    VPAD8(form08)
    VPAD8(form09)
    VPAD8(form10)
    VPAD8(form11)
    VPAD8(form12)
    VPAD8(form13)
    VPAD8(form14)
    VPAD8(form15)
    VPAD8(form16)
    VPAD8(form17)
    VPAD8(form18)
    VPAD8(form19)
    VPAD8(form20)
    VPAD8(form21)
    VPAD8(form22)
    virtual void formx0() throw();
    virtual void formx1() throw();
    virtual void formx2() throw();
    virtual void formx3() throw();
    virtual void formx4() throw();
    virtual void formx5() throw();
    virtual void formx6() throw();
    virtual bool IsDeadImpl(bool abNotEssential) const throw();
    char formData[0x12];
    unsigned char formType;
    char formPad[5];
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    BSPointerHandle<TESObjectREFR> FUN_140411410() throw();
    Actor* AsActor() throw();
};
class TESObjectWEAP;
class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData() throw();
    volatile long refCount;
    void DeleteThis() throw() { delete this; }
};

template <class T>
class BGSObjectInstanceT {
public:
    T* object;
    TBO_InstanceData* instanceData;
    ~BGSObjectInstanceT() throw() {
        TBO_InstanceData* data = instanceData;
        if (data && _InterlockedDecrement(&data->refCount) == 0)
            data->DeleteThis();
    }
};

struct BGSEquipIndex {
    unsigned index;
};
extern BGSEquipIndex DAT_1458e2998;

class MagicItem;
class bhkCharacterController {
public:
    char pad[0x300];
    unsigned flags;
    bool HasFlag(unsigned bit) const throw() { return ((flags >> bit) & 1) != 0; }
};

class Actor : public TESObjectREFR {
public:
    BGSObjectInstanceT<TESObjectWEAP> FUN_140dffd00(BGSEquipIndex aEquipIndex) const throw();
    bool IsDead(bool abNotEssential) const throw() { return IsDeadImpl(abNotEssential); }
};
inline Actor* TESObjectREFR::AsActor() throw()
{
    return formType == 0x41 ? static_cast<Actor*>(this) : 0;
}

class PlayerCharacter : public Actor {};
extern PlayerCharacter* DAT_145aa4388;

extern bool FUN_140024370(const Actor*) throw();
extern bhkCharacterController* FUN_140d73a00(const Actor*) throw();
extern void FUN_140efe5b0(const PlayerCharacter*, NiPointer<Actor>&) throw();
extern bool FUN_14000ab60(BSPointerHandle<TESObjectREFR>&, TESObjectREFR*&) throw();
extern void FUN_140efd420(PlayerCharacter*, float, bool) throw();
extern bool FUN_140e03ea0(Actor*) throw();
class BGSProjectile {
public:
    char pad[0xcc];
    float range;
};
class ViewCasterBase {
public:
    BSPointerHandle<TESObjectREFR> FUN_1409dddf0() const throw();
};
extern ViewCasterBase* DAT_1458e2b30;

class CombatManager;
extern CombatManager* DAT_1459d9dc8;
extern unsigned FUN_141084ef0(const CombatManager*, Actor*) throw();
class VATSCommand;
extern void FUN_1402bfcd0(VATSCommand*) throw();

class VATSCommand {
public:
    volatile long refCount;
    int eAction;
    BSPointerHandle<TESObjectREFR> hTarget;
    char actionData[0x114];
    bool bPlayback;
    unsigned char flags;
    char pad[0xe];
    VATSCommand() throw();
    static __forceinline void* operator new(size_t size) throw() {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b0efd0(reinterpret_cast<MemoryManager*>(DAT_1438cc980), size, 0, false);
    }
};

template <class T>
class BSTSmartPointer {
public:
    T* ptr;
    BSTSmartPointer(T* p) throw() : ptr(p) {
        if (ptr)
            _InterlockedIncrement(&ptr->refCount);
    }
    ~BSTSmartPointer() throw() { FUN_1402bfcd0(ptr); }
    T* operator->() const throw() { return ptr; }
    T& operator*() const throw() { return *ptr; }
};

extern Setting DAT_1437b30b8;
extern Setting DAT_1437b3100;
extern Setting DAT_1437b30e8;
extern Setting DAT_1437b3130;
extern Setting DAT_1437b3118;

template <class T>
inline T Clamp(T value, T low, T high) throw()
{
    return value > high ? high : (value >= low ? value : low);
}

class Projectile;
class VATS {
public:
    void ProcessAttack(bool abForceVATS, TESObjectREFR* apTarget);
    bool FUN_140fe6710(Actor*) throw();
    void FUN_140fe1d30(VATSCommand& arCommand, bool abForce) throw();
    bool FUN_140fe6840(Actor* apAttacker, Actor* apTarget, TESObjectWEAP* apWeapon) throw();
    TESObjectREFR* FUN_140fe6510(TESObjectREFR& arTarget, MagicItem* apSpell, int aeSource) throw();

    bool PredictHit(TESObjectREFR* target) throw() { return target == FUN_140fe6510(*target, 0, 1); }
    char sinks[0x40];
    int eMode;
    char pad0[0x64];
    Projectile* spPredictionProjectile;
};


class TESObjectWEAP {
public:
    char weaponData[0x2cf];
    signed char type;
};
class TESAmmo;
class PlayerControls;
extern PlayerControls* DAT_1459da218;
extern BSPointerHandle<TESObjectREFR> DAT_1438cce04;
extern TESAmmo* FUN_140db4ea0(const Actor*, BGSEquipIndex) throw();
extern BGSProjectile* FUN_14034c870(const TESObjectWEAP*, const TESAmmo*, TBO_InstanceData*) throw();
extern bool FUN_140663530(const TESObjectWEAP*, TBO_InstanceData*) throw();
extern float FUN_14065fa90(const Actor*, const BGSObjectInstanceT<TESObjectWEAP>&, BGSEquipIndex) throw();
extern float FUN_140f43c10(PlayerControls*) throw();
extern float FUN_140660720(float, float) throw();
inline float GetAttackPower(const BGSObjectInstanceT<TESObjectWEAP>& weapon) throw() {
    PlayerControls* controls = DAT_1459da218;
    float speed = FUN_14065fa90(DAT_145aa4388, weapon, DAT_1458e2998);
    return FUN_140660720(FUN_140f43c10(controls), speed);
}
extern Actor* FUN_140e014e0(Actor*, const BGSObjectInstanceT<TESObjectWEAP>&) throw();
extern void FUN_140fdfef0(VATSCommand&, BSPointerHandle<TESObjectREFR>, int) throw();

// src: PC_PDB_2019 0x140fe10d0
void VATS::ProcessAttack(bool abForceVATS, TESObjectREFR* apTarget)
{
    if (eMode || DAT_1437b30b8.uValue.b || FUN_140024370(DAT_145aa4388))
        return;
    bhkCharacterController* controller = FUN_140d73a00(DAT_145aa4388);
    if (!controller || !controller->HasFlag(8) || spPredictionProjectile)
        return;
    BGSObjectInstanceT<TESObjectWEAP> weapon = DAT_145aa4388->FUN_140dffd00(DAT_1458e2998);
    if ((!weapon.object || static_cast<unsigned int>(weapon.object->type + 1) <= 7) && !abForceVATS)
        return;

    Actor* target = 0;
    if (!abForceVATS) {
        NiPointer<Actor> sppickRef;
        if (FUN_141084ef0(DAT_1459d9dc8, DAT_145aa4388) <= 1 || DAT_1437b30e8.uValue.b) {
            if (weapon.object && weapon.object->type >= 7 && weapon.object->type <= 9) {
                bool viewPick = false;
                FUN_140efe5b0(DAT_145aa4388, sppickRef);
                if (!sppickRef) {
                    BSPointerHandle<TESObjectREFR> hviewPickRef = DAT_1458e2b30->FUN_1409dddf0();
                    if (hviewPickRef) {
                        TESObjectREFR* spviewPickRef = 0;
                        FUN_14000ab60(hviewPickRef, spviewPickRef);
                        sppickRef = spviewPickRef->AsActor();
                        viewPick = sppickRef != 0;
                        // The successful lookup owns a reference until the picked actor is retained.
                        spviewPickRef->DecRef();
                    }
                    if (!sppickRef) {
                        TESAmmo* ammo = FUN_140db4ea0(DAT_145aa4388, DAT_1458e2998);
                        BGSProjectile* projectile = FUN_14034c870(weapon.object, ammo, weapon.instanceData);
                        float distance = projectile ? Clamp(projectile->range, 0.0f, 10000.0f) : 0.0f;
                        FUN_140efd420(DAT_145aa4388, distance, true);
                        FUN_140efe5b0(DAT_145aa4388, sppickRef);
                        FUN_140efd420(DAT_145aa4388, 0.0f, false);
                    }
                }
                if (sppickRef && !sppickRef->IsDead(false) &&
                    (!FUN_140663530(weapon.object, weapon.instanceData) ||
                     GetAttackPower(weapon) >= 0.8f) &&
                    ((!FUN_140e03ea0(sppickRef) && FUN_140fe6710(sppickRef->AsActor())) || DAT_1437b3100.uValue.b) &&
                    (FUN_140fe6840(DAT_145aa4388, sppickRef, weapon.object) || !DAT_1437b3130.uValue.b) &&
                    (viewPick || PredictHit(sppickRef.ptr) || DAT_1437b3118.uValue.b))
                    target = sppickRef->AsActor();
            } else {
                Actor* meleeTarget = FUN_140e014e0(DAT_145aa4388, weapon);
                if (meleeTarget && FUN_140fe6710(meleeTarget))
                    target = meleeTarget;
            }
        }
    }

    BSPointerHandle<TESObjectREFR> hTarget = target ? BSPointerHandle<TESObjectREFR>(target) :
        (apTarget ? BSPointerHandle<TESObjectREFR>(apTarget) : DAT_1438cce04);
    if (hTarget) {
        BSTSmartPointer<VATSCommand> command(new VATSCommand);
        FUN_140fdfef0(*command, hTarget, 12);
        FUN_140fe1d30(*command, false);
    }
}
}   // namespace f4m_140fe10d0
#pragma pop_macro("VPAD8")

// @f4 0x140fe1d30
namespace f4m_140fe1d30 {
class HandleManager;
class BGSCameraPath;
class WeaponFiredEvent;
class ProjectileBeginUpdateEvent;
class TESHitEvent;
class TESDeathEvent;
class BSTSingletonSDMOpStaticBuffer;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};

// src: RTTI (BSHandleRefObject; its NiRefObject base, which owns the virtual functions and the count, is folded in)
// src: modding-community layout (DeleteThis in virtual slot 1, the count at 08)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    // src: reasoned name (drops one reference; the low 10 bits of the count hold the references)
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;          // 08
};

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

// src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
// Holds the pointer only: the reference it stands for is dropped by BSScopedHandleRef below.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    T* m_pObject;
};

// src: reasoned name (owns the reference a handle lookup returned and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : spPointer(arPointer) {}
    ~BSScopedHandleRef()
    {
        if (spPointer.m_pObject)
            spPointer.m_pObject->DecRefCount();
    }

    operator T*() const { return spPointer.m_pObject; }

    NiPointer<T> spPointer;

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x14000ab60
    static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer);
};

// src: reasoned name (looks a reference up by its handle)
inline NiPointer<TESObjectREFR> LookupRefByHandle(BSPointerHandle<TESObjectREFR>& arHandle)
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(arHandle, spref);
    return spref;
}

// src: PC_PDB_2019 (BSIntrusiveRefCounted: the count at 00)
class BSIntrusiveRefCounted
{
public:
    volatile long uiRefCount;   // 00
};

// src: PC_PDB_2019 (VATSCommand: BSIntrusiveRefCounted at 00, the handle of the targeted reference at 08)
class VATSCommand : public BSIntrusiveRefCounted
{
public:
    uint32_t eAction;                         // 04
    BSPointerHandle<TESObjectREFR> hTarget;   // 08
};

// src: PC_PDB_2019 (BSTSmartPointerIntrusiveRefCount)
struct BSTSmartPointerIntrusiveRefCount;

// src: PC_PDB_2019 (BSTSmartPointer<VATSCommand,BSTSmartPointerIntrusiveRefCount>: the pointer at 00)
template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer(T* apPtr) : pPtr(apPtr)
    {
        if (pPtr)
            _InterlockedIncrement(&pPtr->uiRefCount);
    }

    T* pPtr;   // 00
};

// src: PC_PDB_2019 (BSTArray<T,BSTArrayHeapAllocator>: the allocator at 00, the count at 10)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // Appends an element built from the argument at the end of the array.
    template <class Arg>
    void push_back(Arg aArg)
    {
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        uint32_t uiIndex = AddUninitialized(functor, this->capacity, sizeof(T));
        if (uiIndex != (uint32_t)-1) {
            T* pItem = static_cast<T*>(this->data) + uiIndex;
            new (pItem) T(aArg);
        }
    }
};

// src: PC_PDB_2019 (BGSCameraPathManager)
class BGSCameraPathManager
{
public:
    // src: PC_PDB_2019 0x1404a21f0
    BGSCameraPath* GetCameraPathToPlay(TESObjectREFR* apSource, TESObjectREFR* apTarget, float& arfMaxTime);
};

// src: reasoned name (the camera path manager)
extern BGSCameraPathManager* DAT_1459d9850;
// src: reasoned name (the player's reference, the source of the camera path)
extern TESObjectREFR* DAT_145aa4388;

// src: PC_PDB_2019 (BSTEventSink<WeaponFiredEvent> and the other event sinks of VATS)
template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

// src: PC_PDB_2019 (BSTSingletonSDM<VATS,BSTSingletonSDMOpStaticBuffer>, at 20)
template <class T, class Buffer>
class BSTSingletonSDM
{
public:
    bool bInitialized;   // 00  src: reasoned name (the one byte of the singleton base)
};

// src: PC_PDB_2019 (VATS: four event sinks at 00 to 18, the singleton base at 20, CommandsA at 28)
class VATS : public BSTEventSink<WeaponFiredEvent>, public BSTEventSink<ProjectileBeginUpdateEvent>,
    public BSTEventSink<TESHitEvent>, public BSTEventSink<TESDeathEvent>,
    public BSTSingletonSDM<VATS, BSTSingletonSDMOpStaticBuffer>
{
public:
    // src: PC_PDB_2019 (VATS::VATS_MODE_ENUM)
    // src: reasoned name (mode 1 plays the queued commands back)
    enum VATS_MODE_ENUM
    {
        VATS_MODE_PLAYBACK = 1
    };

    // src: PC_PDB_2019 0x140fe0780
    void SetMode(VATS_MODE_ENUM aeMode);
    void DoVATSPlayback(VATSCommand& arCommand, bool abForce);

protected:
    // src: PC_PDB_2019 0x140fe6690
    void KillPredictionProjectile();

public:
    BSTArray<BSTSmartPointer<VATSCommand> > CommandsA;     // 28
};

// src: PC_PDB_2019 0x140fe1d30
void VATS::DoVATSPlayback(VATSCommand& arCommand, bool abForce)
{
    KillPredictionProjectile();

    // Find the reference the command targets and ask for a camera path that shows the shot.
    float fmaxtime = 0.0f;
    // Q14: the looked-up pointer is copied into a holder that keeps it as a member and owns the release; a holder
    // derived from the pointer, or one owning pointer handed straight to the lookup, compiles to different code.
    BSScopedHandleRef<TESObjectREFR> sptarget(LookupRefByHandle(arCommand.hTarget));
    if (abForce || DAT_1459d9850->GetCameraPathToPlay(DAT_145aa4388, sptarget, fmaxtime)) {
        // Queue the command and start playback.
        CommandsA.push_back(&arCommand);
        SetMode(VATS_MODE_PLAYBACK);
    }
}
}   // namespace f4m_140fe1d30

// @f4 0x140fe1e30
namespace f4m_140fe1e30 {
class VATS;
class BGSCameraShot;
class VATSCommand;
extern void FUN_1402bfcd0(class VATSCommand *apPtr);

class VATSCommand {
public:
  long refCount;
  int eAction;
  unsigned hTarget;
  char actionData[0x108];
  float fFakeShotFrequency;
  char playbackData[8];
  unsigned char ucFireShots;
  unsigned char bStranger : 1;
  char shotState[14];
  VATSCommand();
  static void *operator new(size_t size) throw() {
    return MemoryManager::Instance().Allocate(size, 0, false);
  }
};
struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class Policy> class BSTSmartPointer {
public:
  T *ptr;
  BSTSmartPointer() : ptr(0) {}
  BSTSmartPointer(T *value) : ptr(value) { if (ptr) _InterlockedIncrement(&ptr->refCount); }
  BSTSmartPointer(const BSTSmartPointer &rhs) : ptr(rhs.ptr) { if (ptr) _InterlockedIncrement(&ptr->refCount); }
  ~BSTSmartPointer() { FUN_1402bfcd0(ptr); }
};
typedef BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount>
    CommandPtr;
struct VATSCameraContext {
  void *pForceCameraPath, *pCameraPath, *pCameraList;
  BGSCameraShot *pCamera;
};
class VATS {
public:
  char eventSinks[0x28];
  struct CommandArray : BSTArrayHeapAllocator, BSTArrayBase {
    CommandPtr &operator[](unsigned index) const { return static_cast<CommandPtr *>(data)[index]; }
    void Append(const CommandPtr &command) {
      BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
      unsigned index = AddUninitialized(functor, capacity, sizeof(CommandPtr));
      if (index != UINT32_MAX) new (&(*this)[index]) CommandPtr(command);
    }
  } CommandsA;
  int eMode;
  VATSCameraContext &rCameraContext;
  char playbackState[0x80];
  mutable BSSpinLock kSpinLock;
  void InitPlayerDeath();
};
class PlayerCharacter {
public:
  char actorData[0x134];
  unsigned actorState;
  bool HasState(unsigned bit) const { return ((actorState >> bit) & 1) != 0; }
};
extern PlayerCharacter *DAT_145aa4388;
class BSTimer;
extern BSTimer DAT_145b5b6c0;
extern bool FUN_140fe2290(const VATS *, void *);
extern void FUN_140fe3de0(VATS *);
extern void FUN_141b139a0(BSTimer *, float, bool);
extern void FUN_140fed470(void *, unsigned, unsigned);

extern unsigned DAT_145aa4390;
class PlayerCamera { public: void StartPlayerDeathCamera(); };
extern PlayerCamera *DAT_1458ceb28;
extern void FUN_140fe0780(VATS *, int);

// src: PC_PDB_2019 0x140fe1e30
void VATS::InitPlayerDeath() {
  {
    bool canQuit = true;
    BSAutoLock<BSSpinLock> guard(kSpinLock);
    if (!eMode) canQuit = false;
    if (CommandsA.size && CommandsA[0].ptr->eAction == 9) canQuit = false;
    if (canQuit) {
      CommandPtr spcurrCommand;
      if (DAT_145aa4388->HasState(21) ||
          (FUN_140fe2290(this, &spcurrCommand) && spcurrCommand.ptr->bStranger)) {
        CommandPtr command;
        bool haveAction;
        {
          BSAutoLock<BSSpinLock> innerLock(kSpinLock);
          if (CommandsA.size) {
            VATSCommand *current = CommandsA[0].ptr;
            if (current != command.ptr) {
              VATSCommand *old = command.ptr;
              command.ptr = current;
              if (current) _InterlockedIncrement(&current->refCount);
              FUN_1402bfcd0(old);
            }
          }
          haveAction = command.ptr != 0;
        }
        if (haveAction && command.ptr->ucFireShots > 1)
          command.ptr->fFakeShotFrequency = 0.0f;
        if (CommandsA.size > 1)
          FUN_140fed470(&CommandsA, 1, CommandsA.size - 1);
      } else {
        FUN_140fe3de0(this);
        FUN_141b139a0(&DAT_145b5b6c0, 1.0f, false);
      }
    }
  }
  CommandPtr deathCommand(new VATSCommand);
  deathCommand.ptr->eAction = 9;
  deathCommand.ptr->hTarget = DAT_145aa4390;
  CommandsA.Append(deathCommand);
  FUN_140fe0780(this, 1);
  DAT_1458ceb28->StartPlayerDeathCamera();
}
}   // namespace f4m_140fe1e30
