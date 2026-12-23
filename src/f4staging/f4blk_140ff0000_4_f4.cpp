// src/f4staging/f4blk_140ff0000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include <intrin.h>

// @f4 0x140ff4d90
namespace f4m_140ff4d90 {
class HandleManager;

class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement((long*)&m_uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement((long*)&m_uiRefCount) & 0x3FF) == 0)
            DeleteThis();
    }
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {};
class Actor : public TESObjectREFR
{
public:
    uint64_t uiUnknown30;  // not used here
    uint64_t uiUnknown38;  // not used here
    uint64_t uiUnknown40;  // not used here
    uint64_t uiUnknown48;  // not used here
    uint64_t uiUnknown50;  // not used here
    uint64_t uiUnknown58;  // not used here
    uint64_t uiUnknown60;  // not used here
    uint64_t uiUnknown68;  // not used here
    uint64_t uiUnknown70;  // not used here
    uint64_t uiUnknown78;  // not used here
    uint64_t uiUnknown80;  // not used here
    uint64_t uiUnknown88;  // not used here
    uint64_t uiUnknown90;  // not used here
    uint64_t uiUnknown98;  // not used here
    uint64_t uiUnknownA0;  // not used here
    uint64_t uiUnknownA8;  // not used here
    uint64_t uiUnknownB0;  // not used here
    uint64_t uiUnknownB8;  // not used here
    uint64_t uiUnknownC0;  // not used here
    uint64_t uiUnknownC8;  // not used here
    uint64_t uiUnknownD0;  // not used here
    uint64_t uiUnknownD8;  // not used here
    uint64_t uiUnknownE0;  // not used here
    uint64_t uiUnknownE8;  // not used here
    uint64_t uiUnknownF0;  // not used here
    uint64_t uiUnknownF8;  // not used here
    uint64_t uiUnknown100;  // not used here
    uint64_t uiUnknown108;  // not used here
    uint64_t uiUnknown110;  // not used here
    uint64_t uiUnknown118;  // not used here
    uint64_t uiUnknown120;  // not used here
    uint64_t uiUnknown128;  // not used here
    uint64_t uiUnknown130;  // not used here
    uint64_t uiUnknown138;  // not used here
    uint64_t uiUnknown140;  // not used here
    uint64_t uiUnknown148;  // not used here
    uint64_t uiUnknown150;  // not used here
    uint64_t uiUnknown158;  // not used here
    uint64_t uiUnknown160;  // not used here
    uint64_t uiUnknown168;  // not used here
    uint64_t uiUnknown170;  // not used here
    uint64_t uiUnknown178;  // not used here
    uint64_t uiUnknown180;  // not used here
    uint64_t uiUnknown188;  // not used here
    uint64_t uiUnknown190;  // not used here
    uint64_t uiUnknown198;  // not used here
    uint64_t uiUnknown1A0;  // not used here
    uint64_t uiUnknown1A8;  // not used here
    uint64_t uiUnknown1B0;  // not used here
    uint64_t uiUnknown1B8;  // not used here
    uint64_t uiUnknown1C0;  // not used here
    uint64_t uiUnknown1C8;  // not used here
    uint64_t uiUnknown1D0;  // not used here
    uint64_t uiUnknown1D8;  // not used here
    uint64_t uiUnknown1E0;  // not used here
    uint64_t uiUnknown1E8;  // not used here
    uint64_t uiUnknown1F0;  // not used here
    uint64_t uiUnknown1F8;  // not used here
    uint64_t uiUnknown200;  // not used here
    uint64_t uiUnknown208;  // not used here
    uint64_t uiUnknown210;  // not used here
    uint64_t uiUnknown218;  // not used here
    uint64_t uiUnknown220;  // not used here
    uint64_t uiUnknown228;  // not used here
    uint64_t uiUnknown230;  // not used here
    uint64_t uiUnknown238;  // not used here
    uint64_t uiUnknown240;  // not used here
    uint64_t uiUnknown248;  // not used here
    uint64_t uiUnknown250;  // not used here
    uint64_t uiUnknown258;  // not used here
    uint64_t uiUnknown260;  // not used here
    uint64_t uiUnknown268;  // not used here
    uint64_t uiUnknown270;  // not used here
    uint64_t uiUnknown278;  // not used here
    uint64_t uiUnknown280;  // not used here
    uint64_t uiUnknown288;  // not used here
    uint64_t uiUnknown290;  // not used here
    uint64_t uiUnknown298;  // not used here
    uint64_t uiUnknown2A0;  // not used here
    uint64_t uiUnknown2A8;  // not used here
    uint64_t uiUnknown2B0;  // not used here
    uint64_t uiUnknown2B8;  // not used here
    uint64_t uiUnknown2C0;  // not used here
    uint64_t uiUnknown2C8;  // not used here
    uint64_t uiUnknown2D0;  // not used here
    uint64_t uiUnknown2D8;  // not used here
    uint64_t uiUnknown2E0;  // not used here
    uint64_t uiUnknown2E8;  // not used here
    uint64_t uiUnknown2F0;  // not used here
    uint64_t uiUnknown2F8;  // not used here
    uint64_t uiUnknown300;  // not used here
    uint64_t uiUnknown308;  // not used here
    uint64_t uiUnknown310;  // not used here
    uint64_t uiUnknown318;  // not used here
    uint64_t uiUnknown320;  // not used here
    uint64_t uiUnknown328;  // not used here
    uint64_t uiUnknown330;  // not used here
    uint64_t uiUnknown338;  // not used here
    uint64_t uiUnknown340;  // not used here
    uint64_t uiUnknown348;  // not used here
    uint64_t uiUnknown350;  // not used here
    uint64_t uiUnknown358;  // not used here
    uint64_t uiUnknown360;  // not used here
    uint64_t uiUnknown368;  // not used here
    uint64_t uiUnknown370;  // not used here
    uint64_t uiUnknown378;  // not used here
    uint64_t uiUnknown380;  // not used here
    uint64_t uiUnknown388;  // not used here
    uint64_t uiUnknown390;  // not used here
    uint64_t uiUnknown398;  // not used here
    uint64_t uiUnknown3A0;  // not used here
    uint64_t uiUnknown3A8;  // not used here
    uint64_t uiUnknown3B0;  // not used here
    uint64_t uiUnknown3B8;  // not used here
    uint64_t uiUnknown3C0;  // not used here
    uint64_t uiUnknown3C8;  // not used here
    uint64_t uiUnknown3D0;  // not used here
    uint64_t uiUnknown3D8;  // not used here
    uint64_t uiUnknown3E0;  // not used here
    uint64_t uiUnknown3E8;  // not used here
    uint64_t uiUnknown3F0;  // not used here
    uint64_t uiUnknown3F8;  // not used here
    uint64_t uiUnknown400;  // not used here
    uint64_t uiUnknown408;  // not used here
    uint64_t uiUnknown410;  // not used here
    uint64_t uiUnknown418;  // not used here
    uint64_t uiUnknown420;  // not used here
    uint64_t uiUnknown428;  // not used here
    uint64_t uiUnknown430;  // not used here
    uint32_t uiUnknown438;  // not used here
    unsigned int uiFlags;  // +0x43C in the full Actor layout
};

template <class T>
class NiPointer
{
public:
    T* m_pObject;

    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* const& apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }
};

template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle
{
public:
    enum
    {
        INDEX_MASK = (1u << IndexBits) - 1,
        AGE_MASK = ((1u << AgeBits) - 1) << IndexBits,
        IN_USE_BIT = 1u << (IndexBits + AgeBits)
    };

    BSUntypedPointerHandle() : iHandle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& ahHandle) : iHandle(ahHandle.iHandle) {}

    unsigned int iHandle;  // guess
};

// One slot of the global reference handle table (names are guesses).
struct HandleEntry
{
    unsigned int iBits;          // +00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +08
};

extern HandleEntry DAT_1438cd030[];  // the handle table of HandleManager

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps one out-of-line copy of it.
    static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& arspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        unsigned int iHandle = ahHandle.iHandle;
        if (iHandle)
        {
            unsigned int uiIndex = iHandle & Handle::INDEX_MASK;
            unsigned int uiAge = iHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = DAT_1438cd030[uiIndex];
            arspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.iBits & Handle::IN_USE_BIT) || (rEntry.iBits & Handle::AGE_MASK) != uiAge
                || (arspObject->m_uiRefCount >> 11) != uiIndex)
                arspObject = 0;
        }
        else
        {
            arspObject = 0;
        }
        return arspObject != 0;
    }
};

extern const BSPointerHandle<Actor> DAT_1438cce04;  // a null actor handle

// A cached pointer, or the handle to look it up by when there is no cached pointer.
// The class names are from the symbols; the member names are guesses.
template <class T>
class CombatHandlePtrProxy
{
public:
    CombatHandlePtrProxy() : pPointer(0) {}
    CombatHandlePtrProxy(T* apPointer, BSPointerHandle<T> ahHandle) : pPointer(apPointer), hHandle(apPointer ? DAT_1438cce04 : ahHandle) {}

    T* pPointer;                 // +00
    BSPointerHandle<T> hHandle;  // +08
};

// Holds the object of a CombatHandlePtrProxy alive while it is used (layout from Add<CombatHandlePtr> at
// 0x1410332f0; the member names are guesses).
template <class T>
class CombatHandlePtr
{
public:
    CombatHandlePtr(const CombatHandlePtrProxy<T>& arProxy)
    {
        if (arProxy.hHandle.iHandle)
        {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arProxy.hHandle, spPointer);
            pPointer = spPointer;
        }
        else
        {
            pPointer = arProxy.pPointer;
        }
    }

    NiPointer<T> spPointer;  // +00
    T* pPointer;             // +08
};

class CombatGroup;
class CombatState;
class CombatInventory;
class CombatBlackboard;
class CombatBehaviorController;
class TESCombatStyle;

class CombatController
{
public:
    enum COMBAT_STANCE : int {};

    uint64_t uiUnknown00;  // CombatEventSource base, meaning unknown
    uint64_t uiUnknown08;  // CombatEventSource base, meaning unknown
    uint64_t uiUnknown10;  // CombatEventSource base, meaning unknown
    uint64_t uiUnknown18;  // CombatEventSource base, meaning unknown
    uint64_t uiUnknown20;  // CombatEventSource base, meaning unknown
    uint64_t uiUnknown28;  // CombatEventSource base, meaning unknown
    uint64_t uiUnknown30;  // CombatEventSource base, meaning unknown
    uint64_t uiUnknown38;  // CombatEventSource base, meaning unknown
    CombatGroup* pCombatGroup;                     // +0x40
    CombatState* pCombatState;                     // +0x48
    CombatInventory* pCombatInventory;             // +0x50
    CombatBlackboard* pCombatBlackboard;           // +0x58
    CombatBehaviorController* pBehaviorController; // +0x60
    BSPointerHandle<Actor> hAttacker;              // +0x68
    BSPointerHandle<Actor> hTarget;                // +0x6C
    BSPointerHandle<Actor> hLastTarget;            // +0x70
    COMBAT_STANCE eCurrentStance;                  // +0x74
    COMBAT_STANCE eDesiredStance;                  // +0x78
    TESCombatStyle* pCurrentCombatStyle;           // +0x80
    uint64_t uiUnknown88;  // not used here
    uint64_t uiUnknown90;  // not used here
    uint64_t uiUnknown98;  // not used here
    uint64_t uiUnknownA0;  // not used here
    uint64_t uiUnknownA8;  // not used here
    uint64_t uiUnknownB0;  // not used here
    uint64_t uiUnknownB8;  // not used here
    uint64_t uiUnknownC0;  // not used here
    uint64_t uiUnknownC8;  // not used here
    uint64_t uiUnknownD0;  // not used here
    uint64_t uiUnknownD8;  // not used here
    uint64_t uiUnknownE0;  // not used here
    uint64_t uiUnknownE8;  // not used here
    uint64_t uiUnknownF0;  // not used here
    uint64_t uiUnknownF8;  // not used here
    uint64_t uiUnknown100;  // not used here
    uint64_t uiUnknown108;  // not used here
    uint64_t uiUnknown110;  // not used here
    uint64_t uiUnknown118;  // not used here
    uint64_t uiUnknown120;  // not used here
    uint64_t uiUnknown128;  // not used here
    uint64_t uiUnknown130;  // not used here
    uint64_t uiUnknown138;  // not used here
    uint64_t uiUnknown140;  // not used here
    uint64_t uiUnknown148;  // not used here
    uint64_t uiUnknown150;  // not used here
    uint64_t uiUnknown158;  // not used here
    uint64_t uiUnknown160;  // not used here
    uint64_t uiUnknown168;  // not used here
    uint64_t uiUnknown170;  // not used here
    NiPointer<Actor> spCachedAttacker;  // +0x178
};

template <class T>
class CombatFlagsT
{
public:
    T Flags;
};

class CombatAimControllerBase
{
public:
    virtual ~CombatAimControllerBase();
    uint32_t uiUnknown08;  // meaning unknown
};

class CombatAimController : public CombatAimControllerBase
{
public:
    CombatHandlePtrProxy<Actor> GetAttacker() const
    {
        return pCombatController
            ? CombatHandlePtrProxy<Actor>(pCombatController->spCachedAttacker, pCombatController->hAttacker)
            : CombatHandlePtrProxy<Actor>();
    }

    CombatController* pCombatController; // +0x10
    NiPoint3 AimLocation;
    BSPointerHandle<TESObjectREFR> hTarget;
    enum PRIORITY : int {};
    PRIORITY ePriority;
    PRIORITY eCurrentPriority;
    unsigned int uiOwnerID;
    CombatFlagsT<int> Flags;             // +0x34
};

class CombatDisableAimController : public CombatAimController
{
public:
    void SetAttackingDisabled(bool abValue);
};

// src: PC_PDB_2019 0x140ff4d90
void CombatDisableAimController::SetAttackingDisabled(bool abValue)
{
    if (abValue)
        Flags.Flags |= 0x80000000u;
    else
        Flags.Flags &= ~0x80000000u;

    CombatHandlePtr<Actor> spattacker(GetAttacker());
    if (spattacker.pPointer)
    {
        if (abValue)
            spattacker.pPointer->uiFlags |= 0x100000;
        else
            spattacker.pPointer->uiFlags &= ~0x100000;
    }
}
}   // namespace f4m_140ff4d90
