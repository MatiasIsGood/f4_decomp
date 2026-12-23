// src/f4staging/f4blk_140c80000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include "BSTArray.h"
#include <intrin.h>
#include "Setting.h"

// @f4 0x140c8a270
namespace f4m_140c8a270 {
extern __declspec(thread) unsigned DAT_146a8c9c0;struct Tag{unsigned old;Tag(unsigned v):old(DAT_146a8c9c0){DAT_146a8c9c0=v;}~Tag(){DAT_146a8c9c0=old;}};extern int DAT_1438cce00;struct Heap{void FUN_141b0f450(int*);void* FUN_141b0efd0(size_t,unsigned,bool);};extern Heap DAT_1438cc980;
// src: PC_PDB_2019 0x140c8a270
class Actor;class MagicItem;class EffectItem;class ActiveEffect{public:virtual ~ActiveEffect();void*f8;void*f10;void*f18;void*f20;void*f28;void*f30;void*f38;void*f40;void*f48;void*f50;void*f58;void*f60;void*f68;void*f70;void*f78;void*f80;void*f88;void*f90;ActiveEffect(Actor*,MagicItem*,EffectItem*);};class TelekinesisEffect:public ActiveEffect{public:float fMoveVelocity,fThrowVelocity;unsigned hTargetRef;int eState;bool bThrow,bFirstUpdate;TelekinesisEffect(Actor*c,MagicItem*s,EffectItem*e):ActiveEffect(c,s,e),fMoveVelocity(0),fThrowVelocity(0),hTargetRef(0),eState(0),bThrow(false),bFirstUpdate(false){}virtual ~TelekinesisEffect();static ActiveEffect*Instantiate(Actor*,MagicItem*,EffectItem*);};
ActiveEffect* TelekinesisEffect::Instantiate(Actor*apCaster,MagicItem*apSpell,EffectItem*apEffect){Tag tag(0x5c);if(DAT_1438cce00!=2)DAT_1438cc980.FUN_141b0f450(&DAT_1438cce00);void*memory=DAT_1438cc980.FUN_141b0efd0(sizeof(TelekinesisEffect),0,false);return memory?new(memory)TelekinesisEffect(apCaster,apSpell,apEffect):0;}
}   // namespace f4m_140c8a270

// @f4 0x140c8a470
namespace f4m_140c8a470 {
class TESObjectCELL;
class bhkWorld;
extern unsigned DAT_1438cce04;
template <int Bits, int Age> class BSUntypedPointerHandle {
public:
  unsigned uiHandle;
  BSUntypedPointerHandle() : uiHandle(DAT_1438cce04) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &other)
      : uiHandle(other.uiHandle) {}
};
template <class T, class H = BSUntypedPointerHandle<21, 5>>
class BSPointerHandle : public H {};

class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long uiRefCount;
  void IncRefCount() throw() { _InterlockedIncrement(&uiRefCount); }
  void DecRefCount() throw() {
    if (!(_InterlockedDecrement(&uiRefCount) & 0x3ff))
      DeleteThis();
  }
};
template <class T> class NiPointer {
public:
  T *pObject;
  NiPointer() : pObject(0) {}
  ~NiPointer() throw() {
    if (pObject)
      pObject->DecRefCount();
  }
  NiPointer &operator=(T *apObject) throw() {
    T *pold = pObject;
    if (pold != apObject) {
      if (apObject)
        apObject->IncRefCount();
      pObject = apObject;
      if (pold)
        pold->DecRefCount();
    }
    return *this;
  }
  operator T *() const { return pObject; }
  T *operator->() const { return pObject; }
};

template <class Handle> class BSPointerHandleManager {
public:
  struct Entry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};
class HandleManager
    : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5>> {};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry
    DAT_1438cd030[];
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(const BSPointerHandle<T> &aHandle,
                              NiPointer<T> &spSmartPointerOut) throw();
};
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    const BSPointerHandle<T> &aHandle,
    NiPointer<T> &spSmartPointerOut) throw() {
  const unsigned int iBits = aHandle.uiHandle;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry &rEntry =
        DAT_1438cd030[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (static_cast<unsigned int>(spSmartPointerOut.pObject->uiRefCount) >>
         11) != iIndex) {
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.pObject != 0;
}

template <class T> class BSPointerHandleSmartPointer : public NiPointer<T> {
public:
  BSPointerHandleSmartPointer(BSPointerHandle<T> aHandle) throw() {
    BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(aHandle,
                                                                       *this);
  }
};

class TESForm {
public:
  virtual ~TESForm();
  char formData[24];
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char referenceState[0xb8 - 0x30];
  TESObjectCELL *parentCell;
};

struct GrabSpring {
  char springState[24];
  unsigned bodyId;
  bool IsActive() const { return bodyId != 0x7fffffff; }
};
template <class T> struct GrabArray : BSTArrayHeapAllocator, BSTArrayBase {
  bool empty() const { return size == 0; }
  T *begin() const { return empty() ? 0 : static_cast<T *>(data); }
  T *end() const { return empty() ? 0 : static_cast<T *>(data) + size; }
};
class PlayerCharacter : public TESObjectREFR {
public:
  char playerState[0xb38 - 0xc0];
  GrabArray<GrabSpring *> GrabSpringA;
  float GrabUserRotation[3];
  BSPointerHandle<TESObjectREFR> hGrabbedObject;
  float fGrabObjectWeight, fGrabDistance;
  char cameraState[0xcd4 - 0xb68];
  float fTelekinesisDistance;
  char grabState[0xce8 - 0xcd8];
  unsigned eGrabType;
  void UpdateMouseSprings();
  bool HasGrabSpring() const {
    bool active = false;
    for (GrabSpring *spring : GrabSpringA) {
      active = spring->IsActive();
      if (active)
        break;
    }
    return active;
  }
};
extern PlayerCharacter *DAT_145aa4388;
extern float DAT_14372d8b0, DAT_14372d9b8;
extern bool FUN_14000ab60(BSPointerHandle<TESObjectREFR> &,
                          NiPointer<TESObjectREFR> &);
extern bhkWorld *FUN_1403b49a0(const TESObjectCELL *);
class ActiveEffect {
public:
  virtual ~ActiveEffect();
  char effectState[144];
  void Dispel(bool);

protected:
  void DoStandardCustomSkillUsage(float);
};
class TelekinesisEffect : public ActiveEffect {
  float fMoveVelocity, fThrowVelocity;
  BSPointerHandle<TESObjectREFR> hTargetRef;
  unsigned eState;
  bool bThrow, bFirstUpdate;

protected:
  virtual void Update(float);
  void AdjustMoveVelocity(float);
};
// src: PC_PDB_2019 0x140c8a470
void TelekinesisEffect::Update(float afSecondsElapsed) {
  bool valid = false;
  if (DAT_145aa4388->HasGrabSpring()) {
    BSPointerHandleSmartPointer<TESObjectREFR> spgrab(
        DAT_145aa4388->hGrabbedObject);
    NiPointer<TESObjectREFR> spref;
    FUN_14000ab60(hTargetRef, spref);
    TESObjectCELL *cell = spgrab.pObject ? spgrab.pObject->parentCell : 0;
    TESObjectCELL *playerCell = DAT_145aa4388->parentCell;
    bhkWorld *world = cell ? FUN_1403b49a0(cell) : 0;
    bhkWorld *playerWorld = playerCell ? FUN_1403b49a0(playerCell) : 0;
    valid = spref.pObject == spgrab.pObject && DAT_145aa4388->eGrabType == 2 &&
            playerWorld && playerWorld == world;
  }
  if (!valid) {
    Dispel(false);
    return;
  }
  AdjustMoveVelocity(afSecondsElapsed);
  float distance =
      DAT_145aa4388->fGrabDistance - afSecondsElapsed * fMoveVelocity;
  if (!(distance >= DAT_14372d8b0)) {
    distance = DAT_14372d8b0;
    if (!eState) {
      eState = 1;
      fThrowVelocity = 0;
    }
  }
  float maxDistance = DAT_14372d9b8 * DAT_145aa4388->fTelekinesisDistance;
  if (distance > maxDistance)
    distance = maxDistance;
  DAT_145aa4388->fGrabDistance = distance;
  if (!bFirstUpdate)
    DAT_145aa4388->UpdateMouseSprings();
  bFirstUpdate = false;
  DoStandardCustomSkillUsage(afSecondsElapsed);
}
}   // namespace f4m_140c8a470

// @f4 0x140c8a960
namespace f4m_140c8a960 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;

class MemoryManager
{
public:
    __forceinline static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState((char*)&DAT_1438cc980, &DAT_1438cce00);
        return DAT_1438cc980;
    }
    void* Allocate(size_t auiSize, unsigned int auiAlignment, bool abAligned);

protected:
    static void UpdateInitState(char* apManager, unsigned int* apState);
};

struct MemoryContextGuard
{
    MemoryContextGuard(uint32_t ctx) : uiOld(DAT_146a8c9c0) { DAT_146a8c9c0 = ctx; }
    ~MemoryContextGuard() { DAT_146a8c9c0 = uiOld; }
    uint32_t uiOld;
};

class Actor;
class MagicItem;
class ActorValueInfo;

class EffectSetting
{
public:
    bool GetFlag10() const { return ((uiFlags >> 10) & 1) != 0; }
    char pad00[0x70];
    unsigned int uiFlags;
    char pad74[0xd8 - 0x74];
    ActorValueInfo* pPrimaryAV;
};

class EffectItem
{
public:
    char data[0x10];
    EffectSetting* pEffectSetting;
};

class ActiveEffect
{
public:
    ActiveEffect(Actor* apCaster, MagicItem* apSpell, EffectItem* apEffect);
    virtual ~ActiveEffect();

    __forceinline static void* operator new(size_t auiSize) { return MemoryManager::GetSingleton().Allocate(auiSize, 0, false); }
    static void operator delete(void*) {}

    char pad08[0x80 - 0x08];
    float fMagnitude;
    char pad84[0x98 - 0x84];
};

class ValueModifierEffect : public ActiveEffect
{
public:
    ValueModifierEffect(Actor* apCaster, MagicItem* apSpell, EffectItem* apEffect)
        : ActiveEffect(apCaster, apSpell, apEffect), fLastAVDelta(0)
    {
        pWhichActorValue = apEffect->pEffectSetting->pPrimaryAV;
        if (apEffect->pEffectSetting->GetFlag10())
            fMagnitude = 1.0f;
    }
    virtual ~ValueModifierEffect();

    static ActiveEffect* Instantiate(Actor* apCaster, MagicItem* apSpell, EffectItem* apEffect);

    const ActorValueInfo* pWhichActorValue;
    float fLastAVDelta;
};

// src: PC_PDB_2019 0x140c8a960
ActiveEffect* ValueModifierEffect::Instantiate(Actor* apCaster, MagicItem* apSpell, EffectItem* apEffect)
{
    MemoryContextGuard guard(0x5c);
    return new ValueModifierEffect(apCaster, apSpell, apEffect);
}
}   // namespace f4m_140c8a960
