// src/f4staging/f4blk_141050000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSHandleRefObject.h"
#include "NiRefObject.h"
#include "TESObjectREFR.h"
#include "TESForm.h"
#include <intrin.h>

// @f4 0x141059650
namespace f4m_141059650 {
class Actor : public TESObjectREFR {};
class HandleManager;

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : iBits(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : iBits(arHandle.iBits) {}

    operator bool() const { return iBits != 0; }

    uint32_t iBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {};

// Smart pointer that holds a reference on its object.
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}
    ~NiPointer() {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    __declspec(noalias) static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& arsmartPointer);
};

// The handle that refers to no object.
extern BSPointerHandle<Actor> DAT_1438cce04;
// The current AI time.
extern float DAT_145ac7a08;
// The extra range the paralyze check allows.
extern const float DAT_143722268;

// A combat actor: the cached pointer while it is set, otherwise the handle.
class CombatTargetRef {
public:
    CombatTargetRef(Actor* apActor, BSPointerHandle<Actor> ahActor) : pActor(apActor), hActor(apActor ? DAT_1438cce04 : ahActor) {}

    Actor* pActor;
    BSPointerHandle<Actor> hActor;
};

// Resolves a combat actor, holding a reference when it came from the handle.
class CombatTargetPtr {
public:
    CombatTargetPtr(CombatTargetRef arRef) {
        if (arRef.hActor) {
            BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(arRef.hActor, spActor);
            pActor = spActor;
        } else {
            pActor = arRef.pActor;
        }
    }

    NiPointer<Actor> spActor;
    Actor* pActor;
};

// A timer on the AI clock.
class AITimer {
public:
    bool IsExpired() const { return DAT_145ac7a08 - fStartTime >= fDuration; }

    float fStartTime;
    float fDuration;
};

template <class T>
class CombatBlackboardKey;

class CombatBlackboard {
public:
    template <class T>
    T GetValue(const CombatBlackboardKey<T>& arKey) const;
};

extern const CombatBlackboardKey<AITimer> DAT_145ad7b40;

class CombatInventory {
public:
    uint8_t pad000[0x1C4];
    float fMaximumRange;
    uint8_t pad1C8[0x4];
    float fOptimalRange;
};

class CombatController {
public:
    bool IsFleeing() const;
    CombatTargetRef GetAttacker() const { return CombatTargetRef(pCachedAttacker, hAttacker); }
    CombatTargetRef GetTarget() const { return CombatTargetRef(pCachedTarget, hTarget); }

    uint8_t pad00[0x50];
    CombatInventory* pInventory;
    CombatBlackboard* pBlackboard;
    uint8_t pad60[0x8];
    BSPointerHandle<Actor> hAttacker;
    BSPointerHandle<Actor> hTarget;
    uint8_t pad70[0x108];
    Actor* pCachedAttacker;
    Actor* pCachedTarget;
};

class MagicItem {
public:
    virtual void Slot000();
    virtual void Slot001();
    virtual void Slot002();
    virtual void Slot003();
    virtual void Slot004();
    virtual void Slot005();
    virtual void Slot006();
    virtual void Slot007();
    virtual void Slot008();
    virtual void Slot009();
    virtual void Slot010();
    virtual void Slot011();
    virtual void Slot012();
    virtual void Slot013();
    virtual void Slot014();
    virtual void Slot015();
    virtual void Slot016();
    virtual void Slot017();
    virtual void Slot018();
    virtual void Slot019();
    virtual void Slot020();
    virtual void Slot021();
    virtual void Slot022();
    virtual void Slot023();
    virtual void Slot024();
    virtual void Slot025();
    virtual void Slot026();
    virtual void Slot027();
    virtual void Slot028();
    virtual void Slot029();
    virtual void Slot030();
    virtual void Slot031();
    virtual void Slot032();
    virtual void Slot033();
    virtual void Slot034();
    virtual void Slot035();
    virtual void Slot036();
    virtual void Slot037();
    virtual void Slot038();
    virtual void Slot039();
    virtual void Slot040();
    virtual void Slot041();
    virtual void Slot042();
    virtual void Slot043();
    virtual void Slot044();
    virtual void Slot045();
    virtual void Slot046();
    virtual void Slot047();
    virtual void Slot048();
    virtual void Slot049();
    virtual void Slot050();
    virtual void Slot051();
    virtual void Slot052();
    virtual void Slot053();
    virtual void Slot054();
    virtual void Slot055();
    virtual void Slot056();
    virtual void Slot057();
    virtual void Slot058();
    virtual void Slot059();
    virtual void Slot060();
    virtual void Slot061();
    virtual void Slot062();
    virtual void Slot063();
    virtual void Slot064();
    virtual void Slot065();
    virtual void Slot066();
    virtual void Slot067();
    virtual void Slot068();
    virtual void Slot069();
    virtual void Slot070();
    virtual void Slot071();
    virtual void Slot072();
    virtual void Slot073();
    virtual void Slot074();
    virtual void Slot075();
    virtual void Slot076();
    virtual void Slot077();
    virtual void Slot078();
    virtual void Slot079();
    virtual void Slot080();
    virtual void Slot081();
    virtual void Slot082();
    virtual void Slot083();
    virtual void Slot084();
    virtual void Slot085();
    virtual void Slot086();
    virtual void Slot087();
    virtual void Slot088();
    virtual void Slot089();
    virtual void Slot090();
    virtual void Slot091();
    virtual void Slot092();
    virtual void Slot093();
    virtual void Slot094();
    virtual void Slot095();
    virtual void Slot096();
    virtual void Slot097();
    virtual void Slot098();
    virtual void Slot099();
    virtual void Slot100();
    virtual void Slot101();
    virtual void Slot102();
    virtual void Slot103();
    virtual void Slot104();
    virtual void Slot105();
    virtual void Slot106();
    virtual int GetDelivery() const;
};

class CombatInventoryItemMagic {
public:
    virtual void Slot000();
    virtual void Slot001();
    virtual void Slot002();
    virtual void Slot003();
    virtual void Slot004();
    virtual void Slot005();
    virtual void Slot006();
    virtual void Slot007();
    virtual void Slot008();
    virtual void Slot009();
    virtual void Slot010();
    virtual void Slot011();
    virtual void Slot012();
    virtual void Slot013();
    virtual void Slot014();
    virtual void Slot015();
    virtual void Slot016();
    virtual void Slot017();
    virtual void Slot018();
    virtual void Slot019();
    virtual void Slot020();
    virtual void Slot021();
    virtual MagicItem* GetMagicItem() const;
};

float FUN_1410b82a0(Actor* apActor, Actor* apTarget);

class CombatMagicCaster {
protected:
    static bool CheckCost(const CombatController* apController, const CombatInventoryItemMagic* apItem);
    static bool CheckAlreadyCast(Actor* apTarget, const MagicItem* apMagicItem);
    static bool CheckTargetValid(const CombatController* apController, Actor* apTarget, const CombatInventoryItemMagic* apItem);
};

class CombatMagicCasterParalyze : public CombatMagicCaster {
public:
    static bool CheckShouldEquip(const CombatController* apController, const CombatInventoryItemMagic* apItem);
};

// src: PC_PDB_2019 0x141059650
// Equips paralyze when the timer has run out and the target is valid and out of the optimal range.
bool CombatMagicCasterParalyze::CheckShouldEquip(const CombatController* apController, const CombatInventoryItemMagic* apItem) {
    bool bShouldEquip = false;
    if (!apController->IsFleeing() && apController->pBlackboard->GetValue(DAT_145ad7b40).IsExpired()) {
        CombatTargetPtr spTarget(apItem->GetMagicItem()->GetDelivery() == 0 ? apController->GetAttacker() : apController->GetTarget());
        if (CheckCost(apController, apItem) && !CheckAlreadyCast(spTarget.pActor, apItem->GetMagicItem()) &&
            CheckTargetValid(apController, spTarget.pActor, apItem)) {
            CombatTargetPtr spAttacker(apController->GetAttacker());
            float fDistance = FUN_1410b82a0(spTarget.pActor, spAttacker.pActor);
            float fRange = fDistance > apController->pInventory->fOptimalRange ? fDistance : apController->pInventory->fOptimalRange;
            if (DAT_143722268 + fRange > apController->pInventory->fMaximumRange) {
                bShouldEquip = true;
            }
        }
    }
    return bShouldEquip;
}
}   // namespace f4m_141059650
