// src/f4staging/f4blk_140ff0000_2_f4_mnipoint3ops-nipoint3-nirefobject.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIREFOBJECT_SPECIAL_MEMBERS
#include "f4_common.h"
#include <float.h>
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "BSPointerHandle.h"
#include "BSUntypedPointerHandle_21_5.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "BSSpinLock.h"
#include "BSFixedString.h"
#include "AITimer.h"
#include "TESObjectREFR.h"

// @f4 0x140ff24e0
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
#pragma push_macro("NIREFOBJECT_SPECIAL_MEMBERS")
namespace f4m_140ff24e0 {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIREFOBJECT_SPECIAL_MEMBERS
// CombatProjectileAimController::CheckAim(const NiPoint3&, const NiPoint3&)
// Source: disassembly of 0x140ff24e0 and of GetAttacker 0x140ff8fd0; PDB function facts (params arLocation,
// arTargetLocation, local spattacker, unit CombatAimController.obj); PDB class layouts of CombatProjectileAimController,
// CombatAimController, CombatAimControllerBase, CombatObject, CombatController, CombatEventSource, CombatHandlePtrProxy<Actor>,
// ActorStance, BSTHashMap and its scatter table; exe vftable of CombatProjectileAimController (slot 11 = CheckExactAim).

class HandleManager;
class BGSSaveGameBuffer;
class BGSLoadGameBuffer;
class CombatObjectSaveLoadManager;
class CombatGroup;
class CombatState;
class CombatInventory;
class CombatBlackboard;
class CombatBehaviorController;
class TESCombatStyle;
class CombatViewController;
class CombatArea;
class CombatTargetSelector;
class CombatBehaviorTree;
class CombatDelegateBase;
class BGSProjectile;
class NiAVObject;
class NiPoint2 { public: float x; float y; };   // src: PC_PDB_2019 NiPoint2 (x, y)
template<class T0, int V1> class BSTSmallArray;

// src: PC_PDB_2019 NiPointer<Actor>
template<class T> class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer() { T* pTemp = m_pObject; if (pTemp) pTemp->DecRefCount(); }
    T* operator->() const { return m_pObject; }   // src: reasoned (the held pointer)
    NiPointer& operator=(T* apObject)   // src: reasoned (count the new object, release the old)
    {
        if (m_pObject != apObject) {
            if (apObject) apObject->IncRefCount();
            T* pOld = m_pObject;
            m_pObject = apObject;
            if (pOld) pOld->DecRefCount();
        }
        return *this;
    }
    T* m_pObject;   // 0x0
};

// src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::Entry (16 bytes)
struct HandleEntry
{
    unsigned int iHandleEntryBits;          // 0x0
    NiPointer<BSHandleRefObject> spPointer; // 0x8
};
extern HandleEntry DAT_1438cd030[];   // src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries (no map name)

// src: PC_PDB_2019 (map) BSPointerHandleManagerInterface<Actor,HandleManager>::GetSmartPointer
template<class T, class M> class BSPointerHandleManagerInterface
{
public:
    // @f4-second-body 0x140023870
    static bool GetSmartPointer(const BSPointerHandle<T,BSUntypedPointerHandle<21,5> >& aHandle, NiPointer<T>& spSmartPointerOut)   // src: PC_PDB_2019 0x140023870 (params)
    {
        unsigned int uiBits = aHandle.iBits;   // src: reasoned
        if (uiBits) {
            unsigned int uiIndex = uiBits & 0x1fffff;   // src: reasoned (21 index bits)
            HandleEntry& rEntry = DAT_1438cd030[uiIndex];   // src: reasoned
            spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
            if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != (uiBits & 0x3e00000)
                || (static_cast<BSHandleRefObject*>(spSmartPointerOut.m_pObject)->GetRefCount() >> 11) != uiIndex)
                spSmartPointerOut = 0;
        } else {
            spSmartPointerOut = 0;
        }
        return spSmartPointerOut.m_pObject != 0;
    }
};

// src: PC_PDB_2019 ActorStance (3 bytes)
class ActorStance
{
public:
    unsigned char ucStance;          // 0x0
    unsigned char ucStanceModifier;  // 0x1
    bool bMirrored;                  // 0x2
};

// Private Actor (Q5 debt: Actor.h has no member functions; only the one this unit calls is declared)
// src: PC_PDB_2019 Actor
class Actor : public TESObjectREFR
{
public:
    ActorStance GetFullStance() const;   // exe call target ?GetFullStance@Actor@@QEBA?AVActorStance@@XZ
};

typedef BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> > ActorHandle;   // src: reasoned (short name)

extern const ActorHandle DAT_1438cce04;   // src: reasoned (handle used when the cached pointer is set)

// src: PC_PDB_2019 CombatHandlePtrProxy<Actor> (16 bytes)
template<class T> class CombatHandlePtrProxy
{
public:
    CombatHandlePtrProxy() : pObject(0) { hObject.iBits = 0; }   // src: reasoned
    CombatHandlePtrProxy(T* apObject, BSPointerHandle<T,BSUntypedPointerHandle<21,5> > ahObject)   // src: reasoned
        : pObject(apObject), hObject(apObject ? DAT_1438cce04 : ahObject) {}
    CombatHandlePtrProxy(const CombatHandlePtrProxy& arOther) : pObject(arOther.pObject), hObject(arOther.hObject) {}   // src: reasoned (member-wise copy)
    T* pObject;   // 0x0
    BSPointerHandle<T,BSUntypedPointerHandle<21,5> > hObject;   // 0x8
};

// src: PC_PDB_2019 CombatHandlePtr<Actor> (16 bytes)
template<class T> class CombatHandlePtr
{
public:
    CombatHandlePtr(const CombatHandlePtrProxy<T>& arProxy)   // src: reasoned (the proxy's pointer, or its handle resolved)
    {
        if (arProxy.hObject.iBits) {
            BSPointerHandleManagerInterface<T,HandleManager>::GetSmartPointer(arProxy.hObject, spObject);
            pObject = spObject.m_pObject;
        } else {
            pObject = arProxy.pObject;
        }
    }
    ~CombatHandlePtr() {}   // src: reasoned
    T* operator->() const { return pObject; }   // src: reasoned
    NiPointer<T> spObject;   // 0x0
    T* pObject;              // 0x8
};

// --- scatter table (src: PC_PDB_2019 BSTHashMap / BSTHashMapBase / BSTScatterTable / BSTScatterTableBase / kernel) ---
template<class K, class V> struct BSTScatterTableEntry { K Key; V Value; BSTScatterTableEntry* pNext; };   // src: PC_PDB_2019
template<class K> struct BSTScatterTableDefaultHashPolicy {};
template<class E> struct BSTScatterTableHeapAllocator {};
template<class K, class V> struct BSTScatterTableTraits {};
template<class K, class V> struct BSTHashMapTraits {};
template<class K, class V> class BSTScatterTableKernel : public BSTScatterTableTraits<K, V>, public BSTScatterTableDefaultHashPolicy<K>
{
public:
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    BSTScatterTableEntry<K, V>* pTerminator;
};
template<class K, class V> class BSTScatterTableBase : public BSTScatterTableKernel<K, V>, public BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V> >
{
public:
    BSTScatterTableEntry<K, V>* pTable;
};
template<class K, class V> struct BSTDefaultScatterTable : public BSTScatterTableBase<K, V> {};
template<class K, class V, template<class, class> class S> class BSTHashMap : public BSTHashMapTraits<K, V>, public S<K, V>
{
};

// src: PC_PDB_2019 CombatEventSource (64 bytes)
class CombatEventSource
{
public:
    BSTHashMap<unsigned int, BSTSmallArray<CombatDelegateBase,2>*, BSTDefaultScatterTable> Map;   // 0x0
    BSSpinLock Lock;                    // 0x30
    unsigned int uiRegisteredEvents;    // 0x38
    unsigned int uiModifiedCount;       // 0x3c
};

class CombatAimController;
class CombatObject;
enum COMBAT_STANCE { };   // src: PC_PDB_2019 (enum type)

// src: PC_PDB_2019 CombatController (members up to spCachedAttacker)
class CombatController : public CombatEventSource
{
public:
    CombatGroup* pCombatGroup;                     // 0x40
    CombatState* pCombatState;                     // 0x48
    CombatInventory* pCombatInventory;             // 0x50
    CombatBlackboard* pCombatBlackboard;           // 0x58
    CombatBehaviorController* pBehaviorController; // 0x60
    ActorHandle hAttacker;                         // 0x68
    ActorHandle hTarget;                           // 0x6c
    ActorHandle hLastTarget;                       // 0x70
    COMBAT_STANCE eCurrentStance;                  // 0x74
    COMBAT_STANCE eDesiredStance;                  // 0x78
    TESCombatStyle* pCurrentCombatStyle;           // 0x80
    AITimer UpdateTimer;                           // 0x88
    float fLowMovementDelta;                       // 0x90
    BSTArray<CombatAimController*, BSTArrayHeapAllocator> AimControllerArray;         // 0x98
    CombatAimController* pActiveAimController;     // 0xb0
    CombatAimController* pCurrentAimController;    // 0xb8
    BSTArray<CombatViewController*, BSTArrayHeapAllocator> ViewControllerArray;       // 0xc0
    CombatViewController* pActiveViewController;   // 0xd8
    BSTArray<NiPointer<CombatArea>, BSTArrayHeapAllocator> CombatAreaArray;           // 0xe0
    CombatArea* pActiveCombatArea;                 // 0xf8
    BSTArray<CombatTargetSelector*, BSTArrayHeapAllocator> TargetSelectorArray;       // 0x100
    NiPointer<CombatTargetSelector> spDefaultTargetSelector;                          // 0x118
    CombatTargetSelector* pActiveTargetSelector;   // 0x120
    BSTArray<NiPointer<CombatObject>, BSTArrayHeapAllocator> CombatObjectArray;       // 0x128
    BSTHashMap<BSFixedString, const CombatBehaviorTree*, BSTDefaultScatterTable> BehaviorTreeMap;             // 0x140
    unsigned int uiCacheCount;                     // 0x170
    NiPointer<Actor> spCachedAttacker;             // 0x178

    CombatHandlePtrProxy<Actor> GetAttacker() const { return CombatHandlePtrProxy<Actor>(spCachedAttacker.m_pObject, hAttacker); }   // src: reasoned
};

// src: PC_PDB_2019 CombatObjectT / CombatObject (16 bytes, NiRefObject vftable slots 0-1)
template<class T, class M, class S, class L> class CombatObjectT : public NiRefObject
{
public:
    virtual unsigned int GetObjectType() const;   // slot 2
    virtual void SaveGame(S* apBuffer) const;     // slot 3
    virtual void LoadGame(L* apBuffer);           // slot 4
};
class CombatObject : public CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer> {};

// src: PC_PDB_2019 CombatAimControllerBase (16 bytes)
class CombatAimControllerBase : public CombatObject {};

// src: PC_PDB_2019 CombatAimController (64 bytes); virtuals from the exe vftable, slots 5-15
class CombatAimController : public CombatAimControllerBase
{
public:
    enum PRIORITY { };   // src: PC_PDB_2019 (enum type)
    // MSVC lists overloads together in reverse order: slots 10, 9, 8, 7, 6, 5
    virtual bool CheckAim(float afTime);
    virtual bool CheckAim(const NiPoint3& arLocation);
    virtual bool CheckAim(const NiPoint3& arLocation, const NiPoint3& arTargetLocation);
    virtual bool CheckAim(const ActorStance& arStance, const NiPoint3& arLocation);
    virtual bool CheckAim(const ActorStance& arStance, const NiPoint3& arLocation, const NiPoint3& arTargetLocation);
    virtual bool CheckAim(const ActorStance& arStance, const NiPoint3& arLocation, TESObjectREFR& arTarget);
    virtual bool CheckExactAim(const ActorStance& arStance, const NiPoint3& arLocation, const NiPoint3& arAimOffset, const NiPoint3& arTargetLocation);   // slot 11; src: reasoned (param names)
    virtual const NiPoint3& GetTargetLocation() const;   // slot 12
    virtual void Update();                               // slot 13
    virtual void ClearCombatController();                // slot 14
    virtual CombatAimController* Clone() const;          // slot 15

    CombatHandlePtrProxy<Actor> GetAttacker() const   // 0x140ff8fd0 (inlined here)
    {
        return pCombatController ? pCombatController->GetAttacker() : CombatHandlePtrProxy<Actor>();
    }

    CombatController* pCombatController;   // 0x10
    NiPoint3 AimLocation;                  // 0x18
    BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> > hTarget;   // 0x24
    PRIORITY ePriority;                    // 0x28
    PRIORITY eCurrentPriority;             // 0x2c
    unsigned int uiOwnerID;                // 0x30
    int Flags;                             // 0x34 src: PC_PDB_2019 CombatFlagsT<int>::Flags
    AITimer UpdateTimer;                   // 0x38
};

// src: PC_PDB_2019 CombatProjectileAimController (208 bytes)
class CombatProjectileAimController : public CombatAimController
{
public:
    virtual bool CheckAim(float afTime);
    virtual bool CheckAim(const NiPoint3& arLocation);
    virtual bool CheckAim(const NiPoint3& arLocation, const NiPoint3& arTargetLocation);
    virtual bool CheckAim(const ActorStance& arStance, const NiPoint3& arLocation);
    virtual bool CheckAim(const ActorStance& arStance, const NiPoint3& arLocation, const NiPoint3& arTargetLocation);
    virtual bool CheckAim(const ActorStance& arStance, const NiPoint3& arLocation, TESObjectREFR& arTarget);
    virtual bool CheckExactAim(const ActorStance& arStance, const NiPoint3& arLocation, const NiPoint3& arAimOffset, const NiPoint3& arTargetLocation);

    BGSProjectile* pProjectile;          // 0x40
    float fProjectileSpeed;              // 0x48
    float fProjectileRadius;             // 0x4c
    float fProjectileDelay;              // 0x50
    NiPoint3 AnticipatedLocation;        // 0x54
    NiPoint3 AnticipatedRotation;        // 0x60
    NiPoint2 AnticipatedAimAngles;       // 0x6c
    NiPoint3 AnticipatedFireLocation;    // 0x74
    NiPoint3 TargetLocation;             // 0x80
    NiPoint3 TargetLocationOffset;       // 0x8c
};

// src: PC_PDB_2019 0x140ff24e0
bool CombatProjectileAimController::CheckAim(const NiPoint3& arLocation, const NiPoint3& arTargetLocation)
{
    bool bResult = false;
    CombatHandlePtr<Actor> spattacker(GetAttacker());
    const NiPoint3& rTarget = arTargetLocation;
    const NiPoint3& rOffset = TargetLocationOffset;
    bResult = CheckExactAim(spattacker->GetFullStance(), arLocation, NiPoint3(0.0f, 0.0f, FLT_MAX), rTarget + rOffset);
    return bResult;
}
}   // namespace f4m_140ff24e0
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
#pragma pop_macro("NIREFOBJECT_SPECIAL_MEMBERS")
