// src/f4staging/f4blk_1408a0000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include "BSPointerHandle.h"
#include "BSUntypedPointerHandle_21_5.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "NiPoint3.h"
#include <intrin.h>

// @f4 0x1408a1210
namespace f4m_1408a1210 {
 

// src: PC_PDB_2019 0x1408a1210 (function name, parameters and the local)
// src: PDB 1.10.155 (class, struct, member, method and template argument names, bases and layouts of the stand-in types; bytes no member names are gaps named by their offset)

class HandleManager;
class TESObjectWEAP;
class CombatState;
class CombatInventory;
class CombatAimController;
class Projectile;
class Actor;

// src: PDB 1.10.155 (the handle declares a copy constructor and copy assignment, so a handle passed by value goes by address)
template<> class BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > : public BSUntypedPointerHandle<21, 5>
{
public:
    BSPointerHandle(const BSPointerHandle& arHandle) { iBits = arHandle.iBits; }
    const BSPointerHandle& operator=(const BSPointerHandle& arHandle)
    {
        iBits = arHandle.iBits;
        return *this;
    }
};


// src: PDB 1.10.155 (the smart pointer: its constructors, the destructor and the conversions)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(const NiPointer& arPtr) : m_pObject(arPtr.m_pObject) { m_pObject = Acquire(arPtr.m_pObject); }
    ~NiPointer() { Release(m_pObject); }
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOldObject = m_pObject;
            m_pObject = Acquire(apObject);
            Release(pOldObject);
        }
        return *this;
    }
    NiPointer& operator=(const NiPointer& arOther)
    {
        if (m_pObject != arOther.m_pObject)
        {
            T* pOldObject = m_pObject;
            m_pObject = Acquire(arOther.m_pObject);
            Release(pOldObject);
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
protected:
    T* Acquire(T* apObject) { if (apObject) apObject->IncRefCount(); return apObject; }
    void Release(T* apObject) { if (apObject) apObject->DecRefCount(); }
    T* m_pObject;
};

// src: PDB 1.10.155 (the handle object base: the reference count and QHandleEntryIndex)
class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3FF) == 0)
            DeleteThis();
    }
    unsigned int QHandleEntryIndex() const { return m_uiRefCount >> 11; }
};

// src: PDB 1.10.155 (the handle manager, with its nested Entry: IsValid, QAge, IsInUse, the entry bits and the pointer)
template <class TUntyped>
class BSPointerHandleManager
{
public:
    class Entry
    {
    public:
        bool IsValid(unsigned int aiAge) const { return IsInUse() && QAge() == aiAge; }
        unsigned int QAge() const { return iHandleEntryBits & 0x3e00000; }
        unsigned int IsInUse() const { return iHandleEntryBits & 0x4000000; }

        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

// BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::HandleEntries (src: PDB 1.10.155), read through its placeholder.
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry DAT_1438cd030[];

// src: PDB 1.10.155 (the manager interface: GetSmartPointer)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arSmartPointerOut)
    {
        const unsigned int uiBits = arHandle.iBits;
        if (uiBits)
        {
            const unsigned int uiIndex = uiBits & 0x1fffff;
            const unsigned int uiAge = uiBits & 0x3e00000;
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = DAT_1438cd030[uiIndex];
            arSmartPointerOut = static_cast<T*>(static_cast<BSHandleRefObject*>(rEntry.spPointer));
            if (!rEntry.IsValid(uiAge) || arSmartPointerOut->QHandleEntryIndex() != uiIndex)
                arSmartPointerOut = 0;
        }
        else
        {
            arSmartPointerOut = 0;
        }
        return arSmartPointerOut != 0;
    }
};

// the null handle the smart-pointer resolution falls back on when a proxy already carries its object (src: PDB 1.10.155, BSUntypedPointerHandle<21,5>::hNull): a .data global with no name in the shared map
extern const BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > DAT_1438cce04;

// src: PDB 1.10.155 (the proxy: its object pointer and handle)
template <class T>
class CombatHandlePtrProxy
{
public:
    CombatHandlePtrProxy(T* apObject, BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > ahObject) : pObject(apObject), hObject(apObject ? DAT_1438cce04 : ahObject) {}
    T* pObject;
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > hObject;
};

// src: PDB 1.10.155 (the combat handle pointer: its smart pointer and raw pointer members)
template <class T>
class CombatHandlePtr
{
public:
    CombatHandlePtr(const CombatHandlePtrProxy<T>& arProxy)
    {
        if (arProxy.hObject.iBits) 
        {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arProxy.hObject, spObject);
            pObject = spObject;
        }
        else
        {
            pObject = arProxy.pObject;
        }
    }
    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }
    NiPointer<T> spObject;
    T* pObject;
};

// src: PDB 1.10.155 (the reference: its bases)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    uint8_t unknown030[0xe0];
};

// src: PDB 1.10.155 (the actor: its base, GetRadius)
class Actor : public TESObjectREFR
{
public:
    float GetRadius() const;

    uint8_t unknown110[0x380];
};

// src: PDB 1.10.155 (members, the size 0x1f8)
class CombatInventory
{
public:
    uint8_t unknown000[0x1b0];
    float fMaxRange;
    uint8_t unknown1b4[0x44];
};

// src: PDB 1.10.155 (members, the constructors, the size 0x3)
class ActorStance
{
public:
    ActorStance(unsigned int auiStanceKey) : ucStance(static_cast<unsigned char>(auiStanceKey)), ucStanceModifier(static_cast<unsigned char>(auiStanceKey >> 8)), bMirrored(false) {}
    unsigned char ucStance;
    unsigned char ucStanceModifier;
    bool bMirrored;
};

// src: PDB 1.10.155 (the position map: CheckLOF and CheckAllyLOF)
class CombatPositionMap
{
public:
    bool CheckLOF(Actor* apActor, const NiPoint3& arLocation) const;
    bool CheckAllyLOF(Actor* apActor, const NiPoint3& arLocation) const;
};

// src: PDB 1.10.155 (the threat map: CheckLocationForThreats)
class CombatThreatMap
{
public:
    bool CheckLocationForThreats(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor, const NiPoint3& arLocation, float afRadius,
                                 float afStartTime) const;
};

// the singleton instance pointers of the position and threat maps (src: PDB 1.10.155, the pinstanceS of their singleton bases): .data globals with no name in the shared map, read at their uses
extern CombatPositionMap* DAT_145a5cd58;
extern CombatThreatMap* DAT_1458d3478;

// src: PDB 1.10.155 (the flags: Check and Set over flag masks)
template <class T>
class CombatFlagsT
{
public:
    CombatFlagsT() : Flags(0) {}
    CombatFlagsT(T aFlags) : Flags(aFlags) {}
    bool Check(T aFlags) const { return (Flags & aFlags) != 0; }
    void Set(T aFlags, bool abValue)
    {
        if (abValue)
            Flags |= aFlags;
        else
            Flags &= ~aFlags;
    }
    T Flags;
};

// src: PDB 1.10.155 (the aim controller: its members at their offsets, QFlag and SetFlag)
class CombatAimController
{
public:
    bool QFlag(int aFlags) const { return Flags.Check(aFlags); }
    void SetFlag(int aFlags, bool abValue) { Flags.Set(aFlags, abValue); }

    uint8_t unknown000[0x18];
    NiPoint3 AimLocation;
    uint8_t unknown024[0xc];
    unsigned int uiOwnerID;
    CombatFlagsT<int> Flags;
    uint8_t unknown038[0x8];
};

// src: PDB 1.10.155 (class BSTArray over the kit's allocator and base: QSize and operator[])
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    unsigned int QSize() const { return size; }
    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }
    T* begin() { return static_cast<T*>(this->QBuffer()); }
    T* end() { return static_cast<T*>(this->QBuffer()) + size; }
};

// src: PDB 1.10.155 (the event source: its lock and counters)
class CombatEventSource
{
public:
    uint8_t unknown000[0x30];
    BSSpinLock Lock;
    unsigned int uiRegisteredEvents;
    unsigned int uiModifiedCount;

protected:
    template <class TEvent> bool NotifyInternal(const TEvent& arEvent);
};

// src: PDB 1.10.155 (members, the constructor, the static event id)
class CombatEvent
{
};

// src: PDB 1.10.155 (the typed event: its static event id)
template <class T>
class CombatEventT : public CombatEvent
{
public:
    static unsigned int uiEventID;
};

// src: PDB 1.10.155 (the projectile fired event: its members)
class CombatProjectileFiredEvent : public CombatEventT<CombatProjectileFiredEvent>
{
public:
    CombatProjectileFiredEvent(Actor* apAttacker, Projectile* apProjectile) : pAttacker(apAttacker), pProjectile(apProjectile) {}
    Actor* pAttacker;
    Projectile* pProjectile;
};

// src: PDB 1.10.155 (the combat state: its members)
class CombatState
{
public:
    // CombatState::FiredProjectile (src: PDB 1.10.155): the shared map has no name at this address.
    void FUN_14108cda0(Projectile* apProjectile);
    uint8_t unknown008[0xb8];
};

// src: PDB 1.10.155 (the controller: GetAttacker, CheckAim, CheckLocation and its members at their offsets)
class CombatController : public CombatEventSource
{
public:
    CombatHandlePtrProxy<Actor> GetAttacker() const { return CombatHandlePtrProxy<Actor>(spCachedAttacker, hAttacker); }
    bool CheckAim(const ActorStance& arStance, const NiPoint3& arLocation) const;
    bool CheckLocation(const NiPoint3& arLocation, float afTime, CombatFlagsT<int> aFlags) const;

    uint8_t unknown040[0x8];
    CombatState* pCombatState;
    CombatInventory* pCombatInventory;
    uint8_t unknown058[0x10];
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hAttacker;
    uint8_t unknown06c[0x2c];
    BSTArray<CombatAimController*, BSTArrayHeapAllocator> AimControllerArray;
    CombatAimController* pActiveAimController;
    uint8_t unknown0b8[0xc0];
    NiPointer<Actor> spCachedAttacker;
    uint8_t unknown180[0x10];
};

// src: PDB 1.10.155 (the object instance: its object pointer)
class BGSObjectInstance
{
public:
    TESForm* pObject;
    uint8_t unknown008[0x8];
};

// src: PDB 1.10.155 (the typed object instance: its base)
template <class TObject>
class BGSObjectInstanceT : public BGSObjectInstance
{
};

// src: PDB 1.10.155 (the magic item: its base)
class MagicItem : public TESForm
{
};

// src: PDB 1.10.155 (the equip index: its index)
class BGSEquipIndex
{
public:
    unsigned int uiIndex;
};

namespace MagicSystem
{
    enum CastingSource
    {
    };
}

// src: PDB 1.10.155 (the projectile: its base and members at their offsets)
class Projectile : public TESObjectREFR
{
public:
    uint8_t unknown110[0xb8];
    MagicItem* pSpell;
    MagicSystem::CastingSource eCastingSource;
    uint8_t unknown1d4[0x64];
    BGSObjectInstanceT<TESObjectWEAP> WeaponSource;
    uint8_t unknown248[0x8];
    BGSEquipIndex EquipIndex;
    uint8_t unknown254[0x1c];
};

// src: PC_PDB_2019 0x1408a1210
bool CombatController::CheckLocation(const NiPoint3& arLocation, float afTime, CombatFlagsT<int> aFlags) const
{
    bool bResult = true;
    CombatHandlePtr<Actor> spattacker = GetAttacker();

    if (aFlags.Check(0x10) && pActiveAimController)
    {
        float fMaxRange = pCombatInventory->fMaxRange;
        NiPoint3 aimLocation = pActiveAimController->AimLocation;  // the aim point the location is tested against
        float fDeltaX = arLocation.x - aimLocation.x;
        float fDeltaY = arLocation.y - aimLocation.y;
        float fDeltaZ = arLocation.z - aimLocation.z;
        if (fDeltaX * fDeltaX + fDeltaY * fDeltaY + fDeltaZ * fDeltaZ > fMaxRange * fMaxRange)
            bResult = false;
    }

    if (bResult && aFlags.Check(0x2) && !DAT_145a5cd58->CheckLOF(spattacker, arLocation))
        bResult = false;

    if (bResult && aFlags.Check(0x4) && !DAT_145a5cd58->CheckAllyLOF(spattacker, arLocation))
        bResult = false;

    if (bResult && aFlags.Check(0x1))
    {
        CombatThreatMap* pThreatMap = DAT_1458d3478;  // Q14: the threat-map singleton pointer for the threat call, kept for the bytes (the PDB lists no such local); 567 B with it (exact), 514 B without it with 491 bytes differing
        if (pThreatMap->CheckLocationForThreats(hAttacker, arLocation, spattacker->GetRadius(), afTime))
            bResult = false;
    }

    if (bResult && aFlags.Check(0x8) && !CheckAim(ActorStance(0), arLocation))
        bResult = false;

    return bResult;
}
}   // namespace f4m_1408a1210

// @f4 0x1408a1a30
namespace f4m_1408a1a30 {
// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>, BSPointerHandle)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : uiBits(arHandle.uiBits) {}

    unsigned int uiBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    operator bool() const { return kHandle.uiBits != 0; }

    Handle kHandle;
};

// A reference-counted object that can be reached through a handle (the low 10 bits of the count are references).
// src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject : public NiRefObject
{
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
};

// src: Gamebryo (NiPointer)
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
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class HandleManager;
class Actor;

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    __declspec(noalias) static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer) throw();
};

// src: PC_PDB_2019 (BGSWorldLocation: a position in a worldspace or cell)
class BGSWorldLocation
{
public:
    void* pSpace;       // 0x00: the worldspace or cell
    float fX;           // 0x08
    float fY;           // 0x0c
    float fZ;           // 0x10
};

// src: PC_PDB_2019 (TESObjectREFR: its BSHandleRefObject at 0x20)
class TESObjectREFR
{
public:
    BGSWorldLocation GetWorldLocation() const throw();
    void DecRefCount() { kHandleRefObject.DecRefCount(); }

    char cFormData[0x20];
    BSHandleRefObject kHandleRefObject;   // 0x20
};

// src: PC_PDB_2019 (Actor)
class Actor : public TESObjectREFR
{
};


extern const BSPointerHandle<Actor> DAT_1438cce04;   // the invalid actor handle

// A target given either directly or by its handle.
struct CombatTargetRef
{
    CombatTargetRef(Actor* apActor, BSPointerHandle<Actor> ahActor) : pActor(apActor), hActor(apActor ? DAT_1438cce04 : ahActor) {}

    Actor* pActor;                      // 0x00
    BSPointerHandle<Actor> hActor;      // 0x08
};

// The actor a target reference names, held while in use.
class CombatActorPtr
{
public:
    explicit CombatActorPtr(const CombatTargetRef& arTarget)
    {
        if (arTarget.hActor)
        {
            BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(arTarget.hActor, spActor);
            pActor = spActor;
        }
        else
        {
            pActor = arTarget.pActor;
        }
    }
    operator Actor*() const { return pActor; }
    Actor* operator->() const { return pActor; }

    NiPointer<Actor> spActor;           // 0x00
    Actor* pActor;                      // 0x08
};

// src: PC_PDB_2019 (CombatState::GetUnreachableTargetDistance)
class CombatState
{
public:
    float GetUnreachableTargetDistance(Actor* apTarget) const throw();
};

// The area a combat is fought in (slot 6 checks whether a location is within reach; its name assumed).
class CombatArea
{
public:
    virtual ~CombatArea();
    virtual void Unknown08();
    virtual void Unknown10();
    virtual void Unknown18();
    virtual void Unknown20();
    virtual void Unknown28();
    virtual bool CanReachLocation(const BGSWorldLocation& arLocation, float afRadius);   // slot 6
};

// src: PC_PDB_2019 (CombatController, 400 bytes: pCombatState at 0x48, hAttacker 0x68, hTarget 0x6c, pActiveCombatArea 0xf8,
// spCachedAttacker 0x178, spCachedTarget 0x180)
class CombatController
{
public:
    bool IsTargetReachable(float afRadius) const;

    // The target: the cached one when there is one, else the target handle.
    CombatTargetRef GetTargetRef() const { return CombatTargetRef(spCachedTarget, hTarget); }

    // Whether the location can be reached within the radius (true without an active combat area).
    bool CanReachLocation(const BGSWorldLocation& arLocation, float afRadius) const
    {
        if (pActiveCombatArea)
            return pActiveCombatArea->CanReachLocation(arLocation, afRadius);
        return true;
    }

    char cData00[0x48];
    CombatState* pCombatState;                  // 0x48
    char cData50[0x68 - 0x50];
    BSPointerHandle<Actor> hAttacker;           // 0x68
    BSPointerHandle<Actor> hTarget;             // 0x6c
    char cData70[0xf8 - 0x70];
    CombatArea* pActiveCombatArea;              // 0xf8
    char cData100[0x178 - 0x100];
    NiPointer<Actor> spCachedAttacker;          // 0x178
    NiPointer<Actor> spCachedTarget;            // 0x180
};

// Whether the target can be reached within the distance.
// src: PC_PDB_2019 0x1408a1a30
bool CombatController::IsTargetReachable(float afRadius) const
{
    bool bReachable = true;
    if (pCombatState->GetUnreachableTargetDistance(0) > afRadius)
    {
        bReachable = false;
    }
    else
    {
        CombatActorPtr spTarget(GetTargetRef());
        if (!CanReachLocation(spTarget->GetWorldLocation(), afRadius))
            bReachable = false;
    }
    return bReachable;
}
}   // namespace f4m_1408a1a30
