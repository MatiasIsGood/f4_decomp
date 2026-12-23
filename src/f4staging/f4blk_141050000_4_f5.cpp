// src/f4staging/f4blk_141050000_4_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include "BSHandleRefObject.h"
#include <intrin.h>

// @f4 0x141054cc0
namespace f4m_141054cc0 {
class HandleManager;

// The engine's intrusive smart pointer.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            if (apObject)
                apObject->IncRefCount();
            T* pOld = m_pObject;
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : iBits(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : iBits(arOther.iBits) {}

    unsigned int iBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arOther) : Handle(arOther) {}
};

// One slot of the handle manager's table: the handle's age and in-use bits, and the object it stands for.
struct HandleEntry
{
    bool IsInUse() const { return (uiBits >> 26) & 1; }
    unsigned int QAge() const { return uiBits & 0x3e00000; }

    unsigned int uiBits;
    BSHandleRefObject* pObject;
};

extern HandleEntry DAT_1438cd030[];

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Looks a handle up (the handle itself is left as it is). The game compiles this template member out of line in
    // every file that uses it, and the caller depends on its body being visible.
    static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer)
    {
        const unsigned int uiBits = arHandle.iBits;
        if (uiBits)
        {
            const unsigned int uiIndex = uiBits & 0x1fffff;
            const unsigned int uiAge = uiBits & 0x3e00000;
            const HandleEntry& rEntry = DAT_1438cd030[uiIndex];
            arSmartPointer = static_cast<T*>(rEntry.pObject);
            if (!rEntry.IsInUse() || rEntry.QAge() != uiAge || (static_cast<BSHandleRefObject*>(arSmartPointer.m_pObject)->m_uiRefCount >> 11) != uiIndex)
            {
                arSmartPointer = 0;
            }
        }
        else
        {
            arSmartPointer = 0;
        }
        return arSmartPointer != 0;
    }
};

class ActorValueInfo;
class BGSEquipSlot;
class MagicItem;

namespace MagicSystem
{
enum CastingSource
{
    CS_LEFT_HAND,
    CS_RIGHT_HAND,
    CS_VOICE,
    CS_INSTANT
};
}

namespace MagicUtilities
{
const ActorValueInfo* GetAssociatedResource(const MagicItem* apItem, MagicSystem::CastingSource aeSource);
}

// The actor-value interface every reference has.
class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& arInfo);
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    char cRefData[0x58 - 0x30];   // 0x30
    ActorValueOwner kActorValues;  // 0x58 (the ActorValueOwner base)
};

class Actor : public TESObjectREFR
{
public:
    MagicSystem::CastingSource FUN_140e11730(const BGSEquipSlot* apEquipSlot) const;   // GetMagicCastingSource
};

extern const BSPointerHandle<Actor> DAT_1438cce04;   // the null actor handle

// A handle with the object it was last resolved to; the pointer, if set, wins.
template <class T>
class CombatHandlePtrProxy
{
public:
    CombatHandlePtrProxy(const NiPointer<T>& arCached, const BSPointerHandle<T>& arHandle)
        : m_pObject(arCached)
        , m_hHandle(arCached ? DAT_1438cce04 : arHandle)
    {}

    T* m_pObject;
    BSPointerHandle<T> m_hHandle;
};

// The object a combat handle stands for, held for the scope.
template <class T>
class CombatHandlePtr
{
public:
    CombatHandlePtr(const CombatHandlePtrProxy<T>& arProxy)
    {
        if (arProxy.m_hHandle.iBits)
        {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arProxy.m_hHandle, m_spObject);
            m_pObject = m_spObject;
        }
        else
        {
            m_pObject = arProxy.m_pObject;
        }
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    NiPointer<T> m_spObject;
    T* m_pObject;
};

// src: PC_PDB_2019 (layout)
class CombatController
{
public:
    BSPointerHandle<Actor> GetAttackerHandle() const { return hAttacker; }
    CombatHandlePtrProxy<Actor> GetAttacker() const { return CombatHandlePtrProxy<Actor>(spCachedAttacker, GetAttackerHandle()); }

    char cEventSource[0x68];              // 0x000 CombatEventSource and the group/state/inventory pointers
    BSPointerHandle<Actor> hAttacker;     // 0x068
    char cControllerData[0x178 - 0x6C];   // 0x06C
    NiPointer<Actor> spCachedAttacker;    // 0x178
};

// The magic item a combat caster uses.  src: PC_PDB_2019 (name); fields reasoned
class CombatInventoryItemMagic
{
public:
    void IncRefCount();
    unsigned int DecRefCount();

    const BGSEquipSlot* QEquipSlot() const { return pEquipSlot; }
    float QCost() const { return fCost; }

    char cItemData[0x28];
    const BGSEquipSlot* pEquipSlot;   // 0x28
    char cPad30[0x48 - 0x30];
    float fCost;                // 0x48
};

// src: PC_PDB_2019 (layout)
class CombatMagicCaster
{
public:
    bool CheckCost(const CombatController* apCombatController) const;

    char cFormObject[0x10];                         // 0x00 CombatFormObject
    NiPointer<CombatInventoryItemMagic> spMagicItem; // 0x10
    MagicItem* pMagic;                              // 0x18
};

// src: PC_PDB_2019 0x141054cc0
// Whether the attacker has enough of the spell's resource (its actor value) to pay the cost.
bool CombatMagicCaster::CheckCost(const CombatController* apCombatController) const
{
    bool bCanPay = true;
    if (0.0f < spMagicItem->QCost())
    {
        CombatHandlePtr<Actor> spattacker(apCombatController->GetAttacker());
        const MagicSystem::CastingSource eSource = spattacker->FUN_140e11730(spMagicItem->QEquipSlot());
        const ActorValueInfo* pResource = MagicUtilities::GetAssociatedResource(pMagic, eSource);
        if (pResource)
            bCanPay = spMagicItem->QCost() < spattacker->kActorValues.GetActorValue(*pResource);
    }
    return bCanPay;
}
}   // namespace f4m_141054cc0
