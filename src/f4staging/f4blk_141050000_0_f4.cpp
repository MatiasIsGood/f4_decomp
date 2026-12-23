// src/f4staging/f4blk_141050000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include "NiRefObject.h"
#include <intrin.h>

// @f4 0x1410500a0
namespace f4m_1410500a0 {
class ActorValueInfo;
class MagicItem;
class BGSEquipSlot;

namespace MagicSystem {
enum CastingSource { kLeftHand, kRightHand, kOther, kInstant };
}

class BSHandleRefObject : public NiRefObject {
public:
  void Release() {
    if (!(_InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount)) & 0x3ff))
      DeleteThis();
  }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {};
class Actor : public TESObjectREFR {};
template <class T> class NiPointer {
public:
  NiPointer() throw() : m_pObject(0) {}
  ~NiPointer() throw() {
    if (m_pObject)
      m_pObject->Release();
  }
  NiPointer &operator=(T *apObject) throw() {
    if (m_pObject != apObject) {
      T *pOld = m_pObject;
      if (apObject)
        apObject->IncRefCount();
      m_pObject = apObject;
      if (pOld)
        pOld->Release();
    }
    return *this;
  }
  T *operator->() const throw() { return m_pObject; }
  operator T *() const throw() { return m_pObject; }
  T *m_pObject;
};

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned int iBits;
};
template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  explicit BSPointerHandle(unsigned bits) { this->iBits = bits; }
  BSPointerHandle() {}
  BSPointerHandle(const BSPointerHandle &src) { this->iBits = src.iBits; }
};
template <class Handle> class BSPointerHandleManager {
public:
  struct Entry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};
class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5>> {};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry DAT_1438cd030[];

// PDB: static member BSPointerHandleManagerInterface<Actor,HandleManager>::GetSmartPointer; written as a
// free function (rule 1: no class or template member as a second body), same parameters and body.
// @f4-second-body 0x140023870
bool FUN_140023870(const BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> &aHandle,
                   NiPointer<Actor> &spSmartPointerOut) throw() {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry &rEntry = DAT_1438cd030[iIndex];
    spSmartPointerOut = static_cast<Actor *>(rEntry.spPointer.m_pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;

extern const ActorHandle DAT_1438cce04;
struct ActorSource {
  Actor *direct;
  ActorHandle handle;
  ActorSource(Actor *actor, ActorHandle ref)
      : direct(actor), handle(actor ? DAT_1438cce04 : ref) {}
};
struct ActorRef {
  NiPointer<Actor> held;
  Actor *actor;
  ActorRef(const ActorSource &source) {
    if (source.handle.iBits) {
      FUN_140023870(source.handle, held);
      actor = held;
    } else
      actor = source.direct;
  }
};
class CombatController {
public:
    char controllerData[0x68];
    ActorHandle hAttacker, hTarget;
    char combatState[0x108];
    Actor* spCachedAttacker;
};
struct CombatInventoryItemResource {
    const ActorValueInfo* pActorValue;
    float fValue;
    CombatInventoryItemResource(const ActorValueInfo* av, float v) : pActorValue(av), fValue(v) {}
};

// The listing passes the +0x28 slot pointer (8-byte load into rdx), not a 4-byte BGSEquipIndex as the PDB prototype says.
extern MagicSystem::CastingSource FUN_140e11730(const Actor* apActor, const BGSEquipSlot* apSlot);
namespace MagicUtilities {
const ActorValueInfo* GetAssociatedResource(const MagicItem* apSpell, MagicSystem::CastingSource aeSource);
}

class CombatInventoryItem {
public:
    virtual ~CombatInventoryItem();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    char itemHeader[0x20];
    const BGSEquipSlot* pEquipSlot;
    char itemState[0x38 - 0x30];
};
class CombatInventoryItemMagic : public CombatInventoryItem {
public:
    // vtable slot 22 (call [rax + 0xb0]); the other slots are placeholders
    virtual const MagicItem* GetMagicItem() const;
    virtual bool GetResource(CombatController* apCombatController, CombatInventoryItemResource& arResource) const;
    void* pEffect;
    float fDuration, fMagnitude, fCost;
};

// src: PC_PDB_2019 0x1410500a0
bool CombatInventoryItemMagic::GetResource(CombatController* apCombatController, CombatInventoryItemResource& arResource) const {
    bool bResult = false;
    if (!(fCost <= 0.0f)) {
        ActorRef spattacker(ActorSource(apCombatController->spCachedAttacker, apCombatController->hAttacker));
        MagicSystem::CastingSource source = FUN_140e11730(spattacker.actor, pEquipSlot);
        arResource = CombatInventoryItemResource(MagicUtilities::GetAssociatedResource(GetMagicItem(), source), fCost);
        bResult = true;
    }
    return bResult;
}
}   // namespace f4m_1410500a0
