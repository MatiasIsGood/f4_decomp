// src/f4staging/f4blk_140d90000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "Setting.h"

// @f4 0x140d96030
namespace f4m_140d96030 {
struct Object;
struct Result0;

struct Object
{
	char pad00[0x300];
	unsigned __int64 u300;
};

struct Result0
{
	char pad00[0x24];
	unsigned char u24;
};

Result0* FUN_140e2a710(unsigned __int64);

unsigned char FUN_140d96030(Object* apThis)
{
	unsigned __int64 v0 = apThis->u300;
	if (v0)
	{
	Result0* r0 = FUN_140e2a710(v0);
	Result0* v1 = r0;
	if (v1)
	{
	if (v1->u24 == 0x17)
	{
	return 1;
	}
	}
	}
	return 0;
}
}   // namespace f4m_140d96030

// @f4 0x140d961b0
namespace f4m_140d961b0 {
class CFilter
{
public:
    explicit CFilter(uint32_t filter = 0) : uiFilter(filter) {}

private:
    uint32_t uiFilter;
};

class bhkNPCollisionObject
{
public:
    CFilter GetCollisionFilterInfo() const;
};

class bhkCharacterController : public bhkNPCollisionObject {};

class AIProcess
{
public:
    bhkCharacterController* GetCharController();
};

class Actor
{
public:
    CFilter GetCollisionFilter() const;

private:
    char precedingCurrentProcess[0x300];
    AIProcess* pCurrentProcess;
};

// src: PC_PDB_2019 0x140d961b0
CFilter Actor::GetCollisionFilter() const
{
    const bhkCharacterController* controller = pCurrentProcess ? pCurrentProcess->GetCharController() : 0;
    return controller ? controller->GetCollisionFilterInfo() : CFilter();
}
}   // namespace f4m_140d961b0

// @f4 0x140d96210
namespace f4m_140d96210 {
extern void *FUN_140405e50(void *source);
extern void *FUN_141d8ce70(void *handle);
extern uint32_t *FUN_141d80640(void *provider, uint32_t *temporary);
inline uint32_t *ResolveProviderWordOrZero(void *provider,
                                           uint32_t *temporary) {
  if (provider)
    return FUN_141d80640(provider, temporary);
  *temporary = 0;
  return temporary;
}
// src: reasoned — copies a provider's word to the output, using zero when
// absent.
uint32_t *ResolveServiceWord(void *source, uint32_t *output) {
  void *provider = FUN_141d8ce70(FUN_140405e50(source));
  uint32_t temporary;
  *output = *ResolveProviderWordOrZero(provider, &temporary);
  return output;
}
}   // namespace f4m_140d96210

// @f4 0x140d96270
namespace f4m_140d96270 {
unsigned char FUN_140e0f2c0(__int64, __int64);
__int64 FUN_140e72d50(__int64);
__int64 FUN_141d80640(__int64, __int64);

int FUN_140d96270(__int64 obj)
{
    struct Locals {
        __int64 first;
        __int64 second;
    } locals;
    __int64 value;
    __int64 value2;
    __int64 value3;
    __int64 ptr;
    int value4;
    __int64 value5;
    __int64 value6;
    int value7;
    __int64 ptr2;
    unsigned int result;
    __int64 ptr3;
    __int64 value8;
    value = (__int64)&locals.second;
    locals.second = 0;
    if (FUN_140e0f2c0(obj, value) != 0) {
        value2 = *(__int64*)((char*)(__int64)locals.second + 0x300);
        if (value2 != 0) {
            value3 = FUN_140e72d50(value2);
            if (value3 != 0) {
                ptr = FUN_141d80640(value3, (__int64)&value8);
                goto done;
            }
        }
        value4 = 0;
        ptr = (__int64)&value4;
        goto done;
    }
    value5 = *(__int64*)((char*)obj + 0x300);
    if (value5 != 0) {
        value6 = FUN_140e72d50(value5);
        if (value6 != 0) {
            ptr = FUN_141d80640(value6, (__int64)&locals);
            goto done;
        }
    }
    value7 = 0;
    ptr = (__int64)&value7;
    done:
    ptr2 = locals.second;
    result = *(unsigned short*)((char*)ptr + 2);
    if (ptr2 != 0) {
        ptr3 = ptr2 + 32;
        if (((unsigned int)(int)_InterlockedDecrement((long*)((char*)ptr3 + 8)) & 1023) == 0) {
            typedef void (*VFunc)(void*);
            void** vtbl = *(void***)ptr3;
            ((VFunc)vtbl[1])((void*)ptr3);
        }
    }
    return result;
}
}   // namespace f4m_140d96270

// @f4 0x140d96440
namespace f4m_140d96440 {
void FUN_140df7560();
void FUN_140e34b00(char*);
void FUN_141b0f450(char*, uint32_t*);
void FUN_141b0f2e0(char*, char*, uint32_t);
extern char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140d96440(char* arg0)
{
    FUN_140df7560();
    char* value2 = *reinterpret_cast<char**>((arg0 + 0x300));
    if (value2 != 0) {
        FUN_140e34b00(value2);
        uint32_t value4 = DAT_1438cce00;
        if (value4 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, value2, 0);
    }
    *reinterpret_cast<char**>((arg0 + 0x300)) = 0;
}
}   // namespace f4m_140d96440

// @f4 0x140d964b0
namespace f4m_140d964b0 {
extern void* DAT_1458cee98;

void FUN_1403f3cf0(void*);
void FUN_140f097d0(void*, void*);

void FUN_140d964b0(void* object, uint8_t value)
{
    FUN_1403f3cf0(object);
    if (value != 0) {
        FUN_140f097d0(DAT_1458cee98, object);
    }
}
}   // namespace f4m_140d964b0

// @f4 0x140d964f0
namespace f4m_140d964f0 {
struct Part;
int FUN_140e486e0(Part* part);

// An object with an optional part at +0x300.  src: reasoned name
struct Owner {
    char unknown000[0x300];
    Part* part;

    int FUN_140d964f0();
};

// Hands the part on when there is one.
int Owner::FUN_140d964f0()
{
    if (part)
        return FUN_140e486e0(part);
    return 0;
}
}   // namespace f4m_140d964f0

// @f4 0x140d96510
namespace f4m_140d96510 {
class Actor;
class Crime;
class TESFaction;
class TESObjectREFR;
class PlayerCharacter;

extern SettingT<GameSettingCollection> iAttackOnSightViolent;
extern SettingT<GameSettingCollection> iAttackOnSightNonViolent;
extern SettingT<GameSettingCollection> iCrimeValueAttackValue;
extern unsigned DAT_1438cce04;

template <int I, int J> class BSUntypedPointerHandle {
public:
  unsigned iBits;
};
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
  BSPointerHandle() { this->iBits = DAT_1438cce04; }
  BSPointerHandle(const BSPointerHandle &aRhs) { this->iBits = aRhs.iBits; }
};
typedef BSPointerHandle<Actor> ActorHandle;

class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static BSPointerHandle<T> CreateHandle(T *apPtr) throw();
};

class TESFaction {
public:
  bool GetPCAnEnemy() throw();
};

class Crime {
public:
  bool DoesActorKnowaboutCrime(ActorHandle ahActor) const throw();
  unsigned int CalculateValueofStolenItem() const throw();
};

class ExtraDataList {
public:
  BSSimpleList<Crime *> *GetPlayerCrimeList() throw();
};

class TESPackage {
public:
  void *vtable;
  char form[0x18];
  unsigned uiPackFlags;
  unsigned char cPackType;
};

class AIProcess {
public:
  char data[0x20];
  TESPackage *pCurrentPackage;
};

struct ActorOps {
  void (*methods[0x134])();
  unsigned (*GetViolentCrimeGold)(PlayerCharacter *, TESFaction *);
  unsigned (*GetNonViolentCrimeGold)(PlayerCharacter *, TESFaction *);
};

class Actor {
public:
  ActorOps *ops;
  char formData[0x18];
  void *handleVtable;
  long uiRefCount;
  char referenceData[0x100 - 0x2c];
  ExtraDataList *pExtraList;
  char actorData[0x2d0 - 0x108];
  unsigned m_uFlags;
  char editorLoc[0x300 - 0x2d4];
  AIProcess *pCurrentProcess;
  char more[0x43c - 0x308];
  unsigned uiFlags;

  bool GetFlag(unsigned bit) const { return (m_uFlags >> bit) & 1; }
  bool GetFlag2(unsigned bit) const { return (uiFlags >> bit) & 1; }
  TESFaction *GetCrimeTrackingFaction() const throw();
  ActorHandle GetHandle() {
    if (!(uiRefCount & 0x3ff))
      return ActorHandle();
    return BSPointerHandleManagerInterface<Actor, HandleManager>::CreateHandle(
        this);
  }
  bool IsAngryWithPlayer();
};

class PlayerCharacter : public Actor {};
extern PlayerCharacter *DAT_145aa4388;

// src: PC_PDB_2019 0x140d96510
bool Actor::IsAngryWithPlayer() {
  bool bAngry = false;
  if (GetFlag2(11)) {
    bAngry = true;
  } else if (!GetFlag(30)) {
    TESFaction *pfaction = GetCrimeTrackingFaction();
    if (pfaction && pfaction->GetPCAnEnemy()) {
      bAngry = true;
    } else if (pCurrentProcess) {
      TESPackage *ppackage = pCurrentProcess->pCurrentPackage;
      if (!ppackage ||
          (ppackage->cPackType != 0x22 && ppackage->cPackType != 0x23)) {
        BSSimpleList<Crime *> *plist = pExtraList->GetPlayerCrimeList();
        int iValue = 0;
        ActorHandle hactor;
        hactor = GetHandle();
        for (; plist && plist->m_item; plist = plist->m_pkNext) {
          Crime *pcrime = plist->m_item;
          if (pcrime->DoesActorKnowaboutCrime(hactor)) {
            iValue += pcrime->CalculateValueofStolenItem();
            if (iValue >= iCrimeValueAttackValue.uValue.i) {
              bAngry = true;
              DAT_145aa4388->m_uFlags |= 0x8000;
              break;
            }
          }
        }
      }
    }
  } else {
    TESFaction *pfaction = GetCrimeTrackingFaction();
    if (pfaction) {
      unsigned uiViolent =
          DAT_145aa4388->ops->GetViolentCrimeGold(DAT_145aa4388, pfaction);
      unsigned uiNonViolent =
          DAT_145aa4388->ops->GetNonViolentCrimeGold(DAT_145aa4388, pfaction);
      if (iAttackOnSightViolent.uValue.i > 0 &&
          uiViolent > (unsigned)iAttackOnSightViolent.uValue.i)
        bAngry = true;
      else if (iAttackOnSightNonViolent.uValue.i > 0 &&
               (unsigned)iAttackOnSightNonViolent.uValue.i < uiNonViolent)
        bAngry = true;
    }
  }
  return bAngry;
}
}   // namespace f4m_140d96510

// @f4 0x140d96930
namespace f4m_140d96930 {
// src: PC_PDB_2019 0x140d96930

extern "C" __declspec(thread) unsigned int DAT_146a8c9c0;

struct TESObjectREFR;
struct TESPackage;
struct AIProcess;
struct PackageLocation;
struct PackageTarget;

enum PTYPE : int;
enum PACK_TARG_TYPE : int;

extern "C" {
    TESPackage* FUN_140717660(PTYPE type);
    void FUN_140718190(TESPackage* package, PTYPE type);
    void FUN_1407186e0(TESPackage* package, const PackageLocation* loc);
    void FUN_140718a60(TESPackage* package, PackageTarget* target);
    void FUN_1407264f0(PackageLocation* loc);
    void FUN_1407265f0(PackageLocation* loc);
    void FUN_140726850(PackageLocation* loc, TESObjectREFR* ref);
    void FUN_140729200(PackageTarget* target);
    void FUN_1407293e0(PackageTarget* target);
    void FUN_140729620(PackageTarget* target, PACK_TARG_TYPE type);
    void FUN_140729730(PackageTarget* target, int alias);
    void FUN_140729780(PackageTarget* target, int value);
    void FUN_140e29120(AIProcess* process);
    void FUN_140e37e80(AIProcess* process);
}

struct PackageLocation { unsigned char data[0x28]; };
struct PackageTarget { unsigned char data[0x18]; };

struct Actor {
    char pad00[0x300];
    AIProcess* pCurrentProcess;
    void InitiateFindWeaponorArrow(bool baArrow, int aiNumber) throw();
};

struct AutoAllocContext {
    unsigned int prev;
    AutoAllocContext() { prev = DAT_146a8c9c0; DAT_146a8c9c0 = 0x6d; }
    ~AutoAllocContext() throw() { DAT_146a8c9c0 = prev; }
};

void Actor::InitiateFindWeaponorArrow(bool baArrow, int aiNumber) throw()
{
    AutoAllocContext ctx;

    TESPackage* package = FUN_140717660((PTYPE)0);
    FUN_140718190(package, (PTYPE)0);
    *(unsigned int*)((char*)package + 0x20) &= 0xfffffff9;

    PackageLocation loc;
    FUN_1407264f0(&loc);
    FUN_140726850(&loc, (TESObjectREFR*)this);
    FUN_1407186e0(package, &loc);

    PackageTarget target;
    FUN_140729200(&target);
    FUN_140718a60(package, &target);

    *(unsigned int*)((char*)package + 0xc0) = 3;
    FUN_140729620(*(PackageTarget**)((char*)package + 0x40), (PACK_TARG_TYPE)2);
    FUN_140729780(*(PackageTarget**)((char*)package + 0x40), aiNumber);
    if (!baArrow)
        FUN_140729730(*(PackageTarget**)((char*)package + 0x40), 0xb);
    else
        FUN_140729730(*(PackageTarget**)((char*)package + 0x40), 0xc);

    FUN_140e29120(pCurrentProcess);

    void** vtable = *(void***)this;
    ((void (__fastcall *)(Actor*, TESPackage*, unsigned char, unsigned char, unsigned char))vtable[0x7d0 / 8])(
        this, package, 1, 1, 0);

    FUN_140e37e80(pCurrentProcess);

    FUN_1407293e0(&target);
    FUN_1407265f0(&loc);
}
}   // namespace f4m_140d96930

// @f4 0x140d96c70
namespace f4m_140d96c70 {
class TESObjectREFR;
class BGSKeyword;
class AIProcess;
class Actor;
class ActorMover;

struct SitSleepMethods {
  void *before[36];
  int (*getSitSleepState)(void *);
};
struct ActorMethods {
  void *before[249];
  void (*slot249)(Actor *);
  void *mid[4];
  bool (*slot254)(Actor *);
};

class TESPackage {
public:
  char pad00[0x24];
  unsigned char type;
  char pad25[0xc0 - 0x25];
  int procedureType;
  void CalculateProcedureType(TESObjectREFR *apLinkedRef);
  void SetIsCreated(bool abVal);
};

class MovementControllerNPC {
public:
  virtual ~MovementControllerNPC();
  volatile long refCount;
  MovementControllerNPC *IncRef() { _InterlockedIncrement(&refCount); return this; }
  void SetSprinting(bool abSprinting);
};

class TESRace {
public:
  char pad[0x1a0];
  unsigned int flags;
};

class TESObjectREFR {
public:
  TESObjectREFR *GetLinkedRef(BGSKeyword *apKeyword);
};

class ActorMover {
public:
  void ClearLookAtTarget();
};

class AIProcess {
public:
  float GetAwarePlayerTimer() const;
  void ModAwarePlayerTimer(float afTimer);
  void ClearRunOncePackage(Actor &arActor);
  void SetActionHeadTrackTarget(Actor *apForActor, TESObjectREFR *apRef);
  void SetCurrentPackage(TESPackage *apNewPackage, Actor *apMob);
  void SetRunOncePackage(TESPackage *apPack, Actor *apActor);
  void SetProcedureIndexRunning(int ainumb);
  void ClearTarget();
  void SetupNewPackage();
};

extern TESObjectREFR *DAT_145aa4388;
extern const float DAT_142c4b1f0;

class Actor {
public:
  ActorMethods *methods;
  char pad08[0x128 - 8];
  SitSleepMethods *sitSleep;
  char pad130[4];
  unsigned int stateFlags;
  char pad138[0x300 - 0x138];
  AIProcess *pCurrentProcess;
  char pad308[0x318 - 0x308];
  MovementControllerNPC *spMovementController;
  char pad320[0x418 - 0x320];
  TESRace *pRace;
  char pad420[0x43c - 0x420];
  unsigned int uiFlags;
  TESObjectREFR *GetLinkedRef(BGSKeyword *k) { return ((TESObjectREFR *)this)->GetLinkedRef(k); }
  static bool TestBit(unsigned f, unsigned b) { return (f >> b) & 1; }
  bool IsInSittingSleepingState(bool abIncludeMount);
  void StopInteractingQuick(bool abInstant, bool abMoveActor, bool abUpdate3d);
  ActorMover *GetCurrentActorMover() const;
  void AlertAccompanyToPackageChange();
  void PutCreatedPackage(TESPackage *apPack, bool abTempPack, bool abIsaCreatedPackage, bool abAllowFromFurniture);
};

// src: PC_PDB_2019 0x140d96c70
void Actor::PutCreatedPackage(TESPackage *apPack, bool abTempPack, bool abIsaCreatedPackage, bool abAllowFromFurniture) {
  if (pCurrentProcess && !TestBit(uiFlags, 3)) {
    if (apPack->procedureType == -1)
      apPack->CalculateProcedureType(GetLinkedRef(0));
    if (!abAllowFromFurniture && !abTempPack && (unsigned char)(apPack->type - 0x1a) > 2) {
      int state = sitSleep->getSitSleepState(&sitSleep);
      if (state && !((apPack->type == 0x15 || apPack->type == 0x1c) && state == 3)) {
        if (IsInSittingSleepingState(false))
          methods->slot249(this);
        else if (!(((stateFlags >> 0x12) & 3) - 1 & 0xfffffffd))
          StopInteractingQuick(true, true, true);
      }
    }
    MovementControllerNPC *sp = spMovementController ? spMovementController->IncRef() : 0;
    if (sp)
      sp->SetSprinting(false);
    if (abIsaCreatedPackage)
      apPack->SetIsCreated(true);
    if (!abTempPack) {
      if (pCurrentProcess->GetAwarePlayerTimer() > 0.0f) {
        pCurrentProcess->ModAwarePlayerTimer(pCurrentProcess->GetAwarePlayerTimer() * DAT_142c4b1f0);
        pCurrentProcess->ClearRunOncePackage(*this);
        pCurrentProcess->SetActionHeadTrackTarget(this, DAT_145aa4388);
      }
      pCurrentProcess->SetCurrentPackage(apPack, this);
    } else {
      pCurrentProcess->SetRunOncePackage(apPack, this);
      pCurrentProcess->SetProcedureIndexRunning(0);
    }
    pCurrentProcess->ClearTarget();
    pCurrentProcess->SetupNewPackage();
    if (!methods->slot254(this)) {
      if (!(pRace ? TestBit(pRace->flags, 9) : false))
        GetCurrentActorMover()->ClearLookAtTarget();
    }
    AlertAccompanyToPackageChange();
    if (sp) {
      if (!_InterlockedDecrement(&sp->refCount))
        delete sp;
    }
  }
}
}   // namespace f4m_140d96c70

// @f4 0x140d96f20
namespace f4m_140d96f20 {
extern "C" void FUN_140d7ef90(void* self);

struct Sub_140d96f20 {
    uint8_t unk00[0xB1];
    uint8_t unkB1;
    uint8_t unkB2[0x16];
    void* unkC8;
};

struct Obj_140d96f20 {
    uint8_t unk00[0x330];
    Sub_140d96f20* unk330;
};

extern "C" bool FUN_140d96f20(Obj_140d96f20* self)
{
    FUN_140d7ef90(self);
    Sub_140d96f20* p = self->unk330;
    bool result = false;
    if (p != nullptr) {
        if (p->unkC8 != nullptr || p->unkB1 != 0) {
            result = true;
        }
    }
    return result;
}
}   // namespace f4m_140d96f20

// @f4 0x140d96f70
namespace f4m_140d96f70 {
// Vendor block of a faction: the buy/sell form list and the "not buy/sell" flag.
struct VendorFaction
{
    char unk000[0xb1];
    bool notBuySell;
    char unk0B2[0x16];
    void* sellBuyList;

    bool HasItemsForSale() const { return sellBuyList != 0 || notBuySell; }
};

struct VendorActor
{
    char unk000[0x330];
    VendorFaction* vendorFaction;

    void FUN_140d7ef90();
    bool FUN_140d96f70();
};

// Refreshes the vendor faction, then reports whether it has anything to trade.
bool VendorActor::FUN_140d96f70()
{
    FUN_140d7ef90();
    bool result = false;
    if (vendorFaction && vendorFaction->HasItemsForSale())
        result = true;
    return result;
}
}   // namespace f4m_140d96f70

// @f4 0x140d96fc0
namespace f4m_140d96fc0 {
void FUN_140e44b20(char*, char*, uint32_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140d96fc0(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x300));
    if (value1 != 0) {
        FUN_140e44b20(value1, arg0, 0);
    }
}
}   // namespace f4m_140d96fc0

// @f4 0x140d96ff0
namespace f4m_140d96ff0 {
void FUN_140e44b80(char*, char*, uint32_t, uint32_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140d96ff0(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x300));
    if (value1 != 0) {
        FUN_140e44b80(value1, arg0, 0, 0);
    }
}
}   // namespace f4m_140d96ff0
