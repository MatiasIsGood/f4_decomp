// src/f4staging/f4blk_141040000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "NiRefObject.h"

// @f4 0x14104f360
namespace f4m_14104f360 {
// The base of every form.  src: RTTI (TESForm), PC_PDB_2019 (layout)
class TESForm {
public:
    virtual ~TESForm();

    // Form flag 0x20 marks a deleted form.
    bool IsDeleted() const { return (formFlags >> 5) & 1; }

    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

// An object that handles can point at; the low 10 bits of its count are references.  src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)) & 0x3ff) == 0) {
            DeleteThis();
        }
    }

    uint32_t uiRefCount;
};

// A placed reference.  src: PC_PDB_2019 (TESObjectREFR bases)
class TESObjectREFR : public TESForm, public BSHandleRefObject {
};

// src: PC_PDB_2019 Actor
class Actor : public TESObjectREFR {
};


// A smart pointer that holds a reference.  src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}
    NiPointer(const NiPointer& aRhs) : m_pObject(aRhs.m_pObject)
    {
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject) {
                apObject->IncRefCount();
            }
            m_pObject = apObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// A handle: 21 bits of entry index, then 5 bits of age.  src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int I, int J>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : iBits(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : iBits(aRhs.iBits) {}

    unsigned int iBits;
};

// A handle to an object.  src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle>
class BSPointerHandle : public Handle {
};

// The table of objects that handles point at.  src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >
template <class Handle>
class BSPointerHandleManager {
public:
    // src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::Entry
    struct Entry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

// src: PC_PDB_2019 HandleManager
class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> > {
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries.  src: PC_PDB_2019 (static member)
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry DAT_1438cd030[];

// Turns handles into objects.  src: PC_PDB_2019 BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

// Points the smart pointer at the handle's object; clears a stale handle and the pointer.
// src: PC_PDB_2019 0x14000ab60
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = DAT_1438cd030[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// Points the smart pointer at the handle's object, or at nothing when the handle is null or stale.
// src: PC_PDB_2019 0x14000ac90
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = DAT_1438cd030[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}


// The handle that points at nothing.
extern const BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > DAT_1438cce04;

// An object given either directly or by handle.  src: PC_PDB_2019 CombatHandlePtrProxy<Actor>
template <class T>
class CombatHandlePtrProxy {
public:
    CombatHandlePtrProxy(T* apObject, BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > ahObject)
        : pObject(apObject), hObject(apObject ? DAT_1438cce04 : ahObject) {}

    T* pObject;
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > hObject;
};

// An object held while it is used, looked up by handle when needed.  src: PC_PDB_2019 CombatHandlePtr<Actor>
template <class T>
class CombatHandlePtr {
public:
    CombatHandlePtr(const CombatHandlePtrProxy<T>& arProxy)
    {
        if (arProxy.hObject.iBits) {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arProxy.hObject, spObject);
            pObject = spObject;
        } else {
            pObject = arProxy.pObject;
        }
    }

    NiPointer<T> spObject;
    T* pObject;
};

// The combat state of one actor; the members up to the cached attacker are not used here.  src: PC_PDB_2019 CombatController (layout)
class CombatController {
public:
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hAttacker;
    uint32_t unk06c;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    NiPointer<Actor> spCachedAttacker;
};

// An intrusive reference count.  src: PC_PDB_2019 BSIntrusiveRefCounted
class BSIntrusiveRefCounted {
public:
    uint32_t uiRefCount;
};

// The per-instance data of an object.  src: PC_PDB_2019 TBO_InstanceData
class TBO_InstanceData : public BSIntrusiveRefCounted {
public:
    virtual ~TBO_InstanceData();
};

// An intrusive smart pointer.  src: PC_PDB_2019 BSTSmartPointer<TBO_InstanceData,BSTSmartPointerIntrusiveRefCount>
template <class T>
class BSTSmartPointer {
public:
    T* pObj;
};

class EnchantmentItem;
class BGSMaterialSwap;
class BGSBlockBashData;
class BGSKeywordForm;

// An armor; the bases before the instance data are not modelled.  src: PC_PDB_2019 TESObjectARMO (layout)
class TESObjectARMO : public TESForm {
public:
    // src: PC_PDB_2019 TESObjectARMO::InstanceData
    class InstanceData : public TBO_InstanceData {
    public:
        void* pEnchantments;
        void* pMaterialSwapA;
        BGSBlockBashData* pBlockBashData;
        BGSKeywordForm* pKeywords;
        void* pDamageTypesA;
        void* pActorValuesA;
        float fWeight;
        float fColorRemappingIndex;
        uint32_t uiValue;
        uint32_t uiHealth;
        int32_t eStaggerRating;
        uint16_t usRating;
        uint16_t usIndex;
    };

    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    InstanceData data;
};

// An object with its instance data.  src: PC_PDB_2019 BGSObjectInstance
class BGSObjectInstance {
public:
    TESForm* pObject;
    BSTSmartPointer<TBO_InstanceData> spInstanceData;
};

// src: PC_PDB_2019 BGSObjectInstanceT<TESObjectARMO>
template <class T>
class BGSObjectInstanceT : public BGSObjectInstance {
};

// src: PC_PDB_2019 CombatInventoryItemShield
class CombatInventoryItemShield {
public:
    static float CalculateScore(CombatController* apCombatController, const BGSObjectInstanceT<TESObjectARMO>& arShield);
};

// The shield's score is its armor rating.
// src: PC_PDB_2019 0x14104f360
float CombatInventoryItemShield::CalculateScore(CombatController* apCombatController, const BGSObjectInstanceT<TESObjectARMO>& arShield)
{
    CombatHandlePtr<Actor> spattacker(CombatHandlePtrProxy<Actor>(apCombatController->spCachedAttacker, apCombatController->hAttacker));
    return static_cast<float>(arShield.spInstanceData.pObj
        ? static_cast<const TESObjectARMO::InstanceData*>(arShield.spInstanceData.pObj)->usRating
        : static_cast<const TESObjectARMO*>(arShield.pObject)->data.usRating);
}
}   // namespace f4m_14104f360

// @f4 0x14104f800
namespace f4m_14104f800 {
class Actor;
class AIProcess;
class BGSEquipSlot;
class CombatAimController;
class CombatArea;
class CombatBehaviorController;
class CombatBlackboard;
class CombatController;
class CombatGroup;
class CombatInventory;
class CombatObject;
class CombatState;
class CombatTargetSelector;
class CombatViewController;
class HandleManager;
class TESCombatStyle;

template <int Bits1, int Bits2>
class BSUntypedPointerHandle
{
public:
    uint32_t m_uiHandle;

    BSUntypedPointerHandle() {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther)
        : m_uiHandle(arOther.m_uiHandle)
    {
    }
};

template <typename T, typename HandleType = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public HandleType
{
};

extern const BSPointerHandle<Actor> DAT_1438cce04;

class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    long m_uiRefCount;

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

template <typename T>
class NiPointer
{
public:
    T* m_pObject;

    NiPointer() : m_pObject(0) {}
    NiPointer(T* apObject) : m_pObject(apObject) {}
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
                _InterlockedIncrement(&apObject->handleRef.m_uiRefCount);
            T* pPrevious = m_pObject;
            m_pObject = apObject;
            if (pPrevious)
                pPrevious->DecRefCount();
        }
        return *this;
    }

    T* get() const { return m_pObject; }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
};

template <typename T, typename Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPtr);
};

// One slot of the global handle table: age and in-use bits plus the object's handle-reference base.
struct HandleEntry
{
    uint32_t uiBits;
    BSHandleRefObject* pObject;
};

extern HandleEntry DAT_1438cd030[];

template <typename T, typename Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPtr)
{
    const uint32_t uiValue = arHandle.m_uiHandle;
    if (uiValue == 0)
    {
        arSmartPtr = 0;
        return false;
    }

    const uint32_t uiIndex = uiValue & 0x1fffff;
    const HandleEntry& rEntry = DAT_1438cd030[uiIndex];
    arSmartPtr = rEntry.pObject ? T::FromHandleRef(rEntry.pObject) : 0;
    if ((rEntry.uiBits & 0x4000000) != 0 && (rEntry.uiBits & 0x3e00000) == (uiValue & 0x3e00000) &&
        (static_cast<uint32_t>(arSmartPtr.m_pObject->handleRef.m_uiRefCount) >> 11) == uiIndex)
    {
        return true;
    }
    arSmartPtr = 0;
    return false;
}

struct ActorFormHeader
{
    void* vftable;
    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formId;
    uint32_t inGameFormFlags;
    uint8_t formType;
    uint8_t formPad0;
    uint16_t formPad1;
};

struct ActorRefBody
{
    uint64_t animationGraphHolder0;
    uint64_t animationGraphHolder1;
    uint64_t animationGraphHolder2;
    uint64_t animationGraphHolder3;
    uint64_t animationGraphHolder4;
    uint64_t animationGraphHolder5;
    uint64_t animationGraphHolder6;
    uint64_t animationGraphHolder7;
    uint64_t animationGraphHolder8;
    uint64_t animationGraphHolder9;
    uint64_t animationGraphHolder10;
    uint64_t animationGraphHolder11;
    uint64_t animationGraphHolder12;
    uint64_t animationGraphHolder13;
    uint64_t animationGraphHolder14;
    uint64_t animationGraphHolder15;
    uint64_t animationGraphHolder16;
    uint64_t animationGraphHolder17;
    uint64_t animationGraphHolder18;
    uint64_t animationGraphHolder19;
    uint64_t animationGraphHolder20;
    uint64_t animationGraphHolder21;
    uint64_t animationGraphHolder22;
    uint64_t animationGraphHolder23;
    uint64_t refState0;
    uint64_t refState1;
    uint64_t refState2;
    uint64_t refState3;
    uint64_t refState4;
    uint64_t refState5;
    uint64_t refState6;
    uint64_t refState7;
    uint64_t refState8;
    uint64_t refState9;
    uint64_t refState10;
    uint64_t refState11;
    uint64_t refState12;
    uint64_t refState13;
    uint64_t refState14;
    uint64_t refState15;
    uint64_t actorValues0;
    uint64_t actorValues1;
    uint64_t actorValues2;
    uint64_t actorValues3;
    uint64_t actorValues4;
    uint64_t actorValues5;
    uint64_t actorValues6;
    uint64_t actorValues7;
    uint64_t actorValues8;
    uint64_t actorValues9;
    uint64_t actorValues10;
    uint64_t actorValues11;
    uint64_t actorValues12;
    uint64_t actorValues13;
    uint64_t actorValues14;
    uint64_t actorValues15;
    uint64_t actorValues16;
    uint64_t actorValues17;
    uint64_t actorValues18;
    uint64_t actorValues19;
    uint64_t actorData0;
    uint64_t actorData1;
    uint64_t actorData2;
    uint64_t actorData3;
    uint64_t actorData4;
    uint64_t actorData5;
    uint64_t actorData6;
    uint64_t actorData7;
    uint64_t actorData8;
    uint64_t actorData9;
    uint64_t actorData10;
    uint64_t actorData11;
    uint64_t actorData12;
    uint64_t actorData13;
    uint64_t actorData14;
    uint64_t actorData15;
    uint64_t actorData16;
    uint64_t actorData17;
    uint64_t actorData18;
    uint64_t actorData19;
    uint64_t actorData20;
    uint64_t actorData21;
    uint64_t actorData22;
    uint64_t actorData23;
    uint64_t actorData24;
    uint64_t actorData25;
    uint64_t actorData26;
    uint64_t actorData27;
    uint64_t actorData28;
    uint64_t actorData29;
};

class BGSEquipSlot;

class BGSEquipIndex
{
public:
    uint32_t uiIndex;
};

extern const BGSEquipIndex DAT_1458e2998;

class TESObjectREFR
{
public:
    const BGSEquipSlot* GetEquipSlot(BGSEquipIndex aIndex) const;
};

class Actor : public TESObjectREFR
{
public:
    ActorFormHeader formHeader;
    BSHandleRefObject handleRef;
    ActorRefBody body;
    AIProcess* pCurrentProcess;

    void DecRefCount() { handleRef.DecRefCount(); }

    static Actor* FromHandleRef(BSHandleRefObject* apObject)
    {
        return reinterpret_cast<Actor*>(reinterpret_cast<uint8_t*>(apObject) - 0x20);
    }
};

class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();
    long m_uiRefCount;

    long DecRefCount()
    {
        return _InterlockedDecrement(&m_uiRefCount);
    }
};

class TESForm
{
public:
    virtual ~TESForm();
};

class TESObjectWEAP : public TESForm
{
public:
    uint8_t weaponBody[0x2c7];
    uint8_t ucWeaponType;

    // Hand-to-hand (0) and dagger (2) weapons do not block.
    bool CanBlock() const { return ucWeaponType != 0 && ucWeaponType != 2; }
};

class BGSObjectInstance
{
public:
    TESForm* pObject;
    TBO_InstanceData* pInstanceData;

    BGSObjectInstance(const BGSObjectInstance& arOther);
    ~BGSObjectInstance()
    {
        TBO_InstanceData* p = pInstanceData;
        if (p && p->DecRefCount() == 0)
            delete p;
    }

    bool operator==(const BGSObjectInstance& arOther) const
    {
        return pObject == arOther.pObject && pInstanceData == arOther.pInstanceData;
    }
};


struct CachedActorHandle
{
    Actor* pCached;
    BSPointerHandle<Actor> hHandle;

    CachedActorHandle(Actor* apCached, BSPointerHandle<Actor> ahHandle)
        : pCached(apCached)
        , hHandle(apCached ? DAT_1438cce04 : ahHandle)
    {
    }
};

struct CachedActorPtr
{
    NiPointer<Actor> spSmartPtr;
    Actor* pActor;

    CachedActorPtr(const CachedActorHandle& arSource)
    {
        if (arSource.hHandle.m_uiHandle != 0)
        {
            BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(arSource.hHandle, spSmartPtr);
            pActor = spSmartPtr.get();
        }
        else
        {
            pActor = arSource.pCached;
        }
    }

    Actor* operator->() const { return pActor; }
    operator Actor*() const { return pActor; }
};

struct CombatEventSource
{
    void* vftable;
    uint64_t eventSinks0;
    uint64_t eventSinks1;
    uint64_t eventSinks2;
    uint64_t eventLock0;
    uint64_t eventLock1;
    uint64_t eventState0;
    uint64_t eventState1;
};

struct CombatBehaviorTreeMapStorage
{
    uint64_t tableSize;
    uint64_t tableFreeCount;
    uint64_t tableFreeOffset;
    uint64_t tableSentinel;
    uint64_t tableAllocator;
    uint64_t tableEntries;
};

struct CombatArrayStorage
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

class CombatController : public CombatEventSource
{
public:
    CombatGroup* pCombatGroup;
    CombatState* pCombatState;
    CombatInventory* pCombatInventory;
    CombatBlackboard* pCombatBlackboard;
    CombatBehaviorController* pBehaviorController;
    BSPointerHandle<Actor> hAttacker;
    BSPointerHandle<Actor> hTarget;
    BSPointerHandle<Actor> hLastTarget;
    uint32_t eCurrentStance;
    uint32_t eDesiredStance;
    uint32_t stancePad;
    TESCombatStyle* pCurrentCombatStyle;
    float updateTimerEnd;
    float updateTimerLength;
    float fLowMovementDelta;
    uint32_t moveDeltaPad;
    CombatArrayStorage AimControllerArray;
    CombatAimController* pActiveAimController;
    CombatAimController* pCurrentAimController;
    CombatArrayStorage ViewControllerArray;
    CombatViewController* pActiveViewController;
    CombatArrayStorage CombatAreaArray;
    CombatArea* pActiveCombatArea;
    CombatArrayStorage TargetSelectorArray;
    NiPointer<CombatTargetSelector> spDefaultTargetSelector;
    CombatTargetSelector* pActiveTargetSelector;
    CombatArrayStorage CombatObjectArray;
    CombatBehaviorTreeMapStorage BehaviorTreeMap;
    uint32_t uiCacheCount;
    uint32_t cacheCountPad;
    Actor* spCachedAttacker;

    bool IsFleeing() const;
    CombatInventory* GetCombatInventory() const { return pCombatInventory; }

    CachedActorHandle GetAttackerHandle() const
    {
        return CachedActorHandle(spCachedAttacker, hAttacker);
    }
};

class CombatInventoryItem
{
public:
    virtual ~CombatInventoryItem();
    uint64_t refCount;
    BGSObjectInstance kItem;
    uint32_t uiScore;
    uint32_t uiReserved : 4;
    uint32_t eItemType : 4;
    uint32_t uiUnusedBits : 24;

    BGSObjectInstance GetObjectInstance() const { return kItem; }
};

class CombatEquipment
{
public:
    CombatInventoryItem* GetItem(uint16_t ausSlot) const;
};

namespace CombatInventoryItemSlot
{
    struct Slots
    {
        uint16_t usPrimary;
        uint16_t usSecondary;

        Slots() {}
    };
}

class CombatInventory
{
public:
    uint8_t inventoryBody[0x160];
    CombatEquipment kEquipment;

    CombatInventoryItemSlot::Slots GetSlots(const BGSEquipSlot* apSlot) const;
};

class CombatInventoryItemShield : public CombatInventoryItem
{
};

class CombatInventoryItemOneHandedBlock : public CombatInventoryItemShield
{
public:
    virtual bool CheckShouldEquip(CombatController* apCombatController) const;
};

// src: PC_PDB_2019 0x14104f800
bool CombatInventoryItemOneHandedBlock::CheckShouldEquip(CombatController* apCombatController) const
{
    bool bShouldEquip = false;
    if (!apCombatController->IsFleeing())
    {
        CachedActorPtr spattacker(apCombatController->GetAttackerHandle());
        CombatInventoryItemSlot::Slots primarySlots =
            apCombatController->GetCombatInventory()->GetSlots(spattacker->GetEquipSlot(DAT_1458e2998));
        CombatInventoryItem* pItem = apCombatController->GetCombatInventory()->kEquipment.GetItem(primarySlots.usPrimary);
        if (pItem && pItem->eItemType == 1)
        {
            TESObjectWEAP* pWeapon = static_cast<TESObjectWEAP*>(pItem->GetObjectInstance().pObject);
            if (pWeapon->CanBlock())
                bShouldEquip = true;
        }
    }
    return bShouldEquip;
}
}   // namespace f4m_14104f800

// @f4 0x14104fb20
namespace f4m_14104fb20 {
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

class TESFileArray;
struct TESFileContainer { const TESFileArray* pSourceFiles; };  // member name inferred

class TESForm
{
public:
    virtual ~TESForm();
    TESFileContainer SourceFiles;     // +08
    unsigned int iFormFlags;          // +10
    unsigned int iFormID;             // +14
    unsigned short sInGameFormFlags;  // +18
    unsigned char cFormType;          // +1A
};

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
};

class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
};

class ActorValueInfo;

class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& arInfo) const;  // parameter name is a guess
};

class BSActiveGraphIfInactiveEvent;
class BSAnimationGraphEvent;
namespace BGSInventoryListEvent { class Event; }

class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner
{
};

class Actor : public TESObjectREFR
{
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

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

class ActorValue : public BSTSingletonImplicit<ActorValue>
{
public:
    // Partial layout: one ActorValueInfo* per named actor value; only pBLOCK is used here.
    ActorValueInfo* pABSORB_CHANCE;       // +0x00
    ActorValueInfo* pACTION_POINTS;       // +0x08
    ActorValueInfo* pAGGRESSION;          // +0x10
    ActorValueInfo* pAGILITY;             // +0x18
    ActorValueInfo* pAIM_STABILITY;       // +0x20
    ActorValueInfo* pALCHEMY;             // +0x28
    ActorValueInfo* pANIMATION_MULT;      // +0x30
    ActorValueInfo* pARMOR_PERKS;         // +0x38
    ActorValueInfo* pASSISTANCE;          // +0x40
    ActorValueInfo* pATTACK_DAMAGE_MULT;  // +0x48
    ActorValueInfo* pBLINDNESS;           // +0x50
    ActorValueInfo* pBLOCK;               // +0x58
};

extern const float DAT_142c4b198;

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

class TESObjectLIGH;

class CombatInventoryItemTorch
{
public:
    static float CalculateScore(CombatController* apCombatController, TESObjectLIGH*);
};

// src: PC_PDB_2019 0x14104fb20
float CombatInventoryItemTorch::CalculateScore(CombatController* apCombatController, TESObjectLIGH*)
{
    CombatHandlePtr<Actor> spattacker(CombatHandlePtrProxy<Actor>(apCombatController->spCachedAttacker, apCombatController->hAttacker));
    ActorValue& rActorValues = ActorValue::QInstance();
    return spattacker.pPointer->GetActorValue(*rActorValues.pBLOCK) * DAT_142c4b198;
}
}   // namespace f4m_14104fb20

// @f4 0x14104fd20
namespace f4m_14104fd20 {
class Actor;
class AIProcess;
class BGSEquipSlot;
class CombatAimController;
class CombatArea;
class CombatBehaviorController;
class CombatBlackboard;
class CombatController;
class CombatGroup;
class CombatInventory;
class CombatObject;
class CombatState;
class CombatTargetSelector;
class CombatViewController;
class HandleManager;
class TESCombatStyle;
class TESForm;

template <int Bits1, int Bits2>
class BSUntypedPointerHandle
{
public:
    uint32_t m_uiHandle;

    BSUntypedPointerHandle() {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther)
        : m_uiHandle(arOther.m_uiHandle)
    {
    }
};

template <typename T, typename HandleType = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public HandleType
{
};

extern const BSPointerHandle<Actor> DAT_1438cce04;

class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    long m_uiRefCount;

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

template <typename T>
class NiPointer
{
public:
    T* m_pObject;

    NiPointer() : m_pObject(0) {}
    NiPointer(T* apObject) : m_pObject(apObject) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    T* get() const { return m_pObject; }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
};

template <typename T, typename Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPtr);
};

struct ActorFormHeader
{
    void* vftable;
    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formId;
    uint32_t inGameFormFlags;
    uint8_t formType;
    uint8_t formPad0;
    uint16_t formPad1;
};

struct ActorRefBody
{
    uint64_t animationGraphHolder0;
    uint64_t animationGraphHolder1;
    uint64_t animationGraphHolder2;
    uint64_t animationGraphHolder3;
    uint64_t animationGraphHolder4;
    uint64_t animationGraphHolder5;
    uint64_t animationGraphHolder6;
    uint64_t animationGraphHolder7;
    uint64_t animationGraphHolder8;
    uint64_t animationGraphHolder9;
    uint64_t animationGraphHolder10;
    uint64_t animationGraphHolder11;
    uint64_t animationGraphHolder12;
    uint64_t animationGraphHolder13;
    uint64_t animationGraphHolder14;
    uint64_t animationGraphHolder15;
    uint64_t animationGraphHolder16;
    uint64_t animationGraphHolder17;
    uint64_t animationGraphHolder18;
    uint64_t animationGraphHolder19;
    uint64_t animationGraphHolder20;
    uint64_t animationGraphHolder21;
    uint64_t animationGraphHolder22;
    uint64_t animationGraphHolder23;
    uint64_t refState0;
    uint64_t refState1;
    uint64_t refState2;
    uint64_t refState3;
    uint64_t refState4;
    uint64_t refState5;
    uint64_t refState6;
    uint64_t refState7;
    uint64_t refState8;
    uint64_t refState9;
    uint64_t refState10;
    uint64_t refState11;
    uint64_t refState12;
    uint64_t refState13;
    uint64_t refState14;
    uint64_t refState15;
    uint64_t actorValues0;
    uint64_t actorValues1;
    uint64_t actorValues2;
    uint64_t actorValues3;
    uint64_t actorValues4;
    uint64_t actorValues5;
    uint64_t actorValues6;
    uint64_t actorValues7;
    uint64_t actorValues8;
    uint64_t actorValues9;
    uint64_t actorValues10;
    uint64_t actorValues11;
    uint64_t actorValues12;
    uint64_t actorValues13;
    uint64_t actorValues14;
    uint64_t actorValues15;
    uint64_t actorValues16;
    uint64_t actorValues17;
    uint64_t actorValues18;
    uint64_t actorValues19;
    uint64_t actorData0;
    uint64_t actorData1;
    uint64_t actorData2;
    uint64_t actorData3;
    uint64_t actorData4;
    uint64_t actorData5;
    uint64_t actorData6;
    uint64_t actorData7;
    uint64_t actorData8;
    uint64_t actorData9;
    uint64_t actorData10;
    uint64_t actorData11;
    uint64_t actorData12;
    uint64_t actorData13;
    uint64_t actorData14;
    uint64_t actorData15;
    uint64_t actorData16;
    uint64_t actorData17;
    uint64_t actorData18;
    uint64_t actorData19;
    uint64_t actorData20;
    uint64_t actorData21;
    uint64_t actorData22;
    uint64_t actorData23;
    uint64_t actorData24;
    uint64_t actorData25;
    uint64_t actorData26;
    uint64_t actorData27;
    uint64_t actorData28;
    uint64_t actorData29;
};

class Actor
{
public:
    ActorFormHeader formHeader;
    BSHandleRefObject handleRef;
    ActorRefBody body;
    AIProcess* pCurrentProcess;

    void DecRefCount() { handleRef.DecRefCount(); }
    bool CalculateDarkEnoughForTorch();
};

class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();
    long m_uiRefCount;

    long DecRefCount()
    {
        return _InterlockedDecrement(&m_uiRefCount);
    }
};

class BGSObjectInstance
{
public:
    TESForm* pObject;
    TBO_InstanceData* pInstanceData;

    BGSObjectInstance(const BGSObjectInstance& arOther);
    ~BGSObjectInstance()
    {
        TBO_InstanceData* p = pInstanceData;
        if (p && p->DecRefCount() == 0)
            delete p;
    }

    bool operator==(const BGSObjectInstance& arOther) const
    {
        return pObject == arOther.pObject && pInstanceData == arOther.pInstanceData;
    }
};

class AIProcess
{
public:
    BGSObjectInstance GetEquippedItem(const BGSEquipSlot* apSlot) const;
};

struct CachedActorHandle
{
    Actor* pCached;
    BSPointerHandle<Actor> hHandle;

    CachedActorHandle(Actor* apCached, BSPointerHandle<Actor> ahHandle)
        : pCached(apCached)
        , hHandle(apCached ? DAT_1438cce04 : ahHandle)
    {
    }
};

struct CachedActorPtr
{
    NiPointer<Actor> spSmartPtr;
    Actor* pActor;

    CachedActorPtr(const CachedActorHandle& arSource)
    {
        if (arSource.hHandle.m_uiHandle != 0)
        {
            BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(arSource.hHandle, spSmartPtr);
            pActor = spSmartPtr.get();
        }
        else
        {
            pActor = arSource.pCached;
        }
    }

    Actor* operator->() const { return pActor; }
    operator Actor*() const { return pActor; }
};

struct CombatEventSource
{
    void* vftable;
    uint64_t eventSinks0;
    uint64_t eventSinks1;
    uint64_t eventSinks2;
    uint64_t eventLock0;
    uint64_t eventLock1;
    uint64_t eventState0;
    uint64_t eventState1;
};

struct CombatBehaviorTreeMapStorage
{
    uint64_t tableSize;
    uint64_t tableFreeCount;
    uint64_t tableFreeOffset;
    uint64_t tableSentinel;
    uint64_t tableAllocator;
    uint64_t tableEntries;
};

struct CombatArrayStorage
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

class CombatController : public CombatEventSource
{
public:
    CombatGroup* pCombatGroup;
    CombatState* pCombatState;
    CombatInventory* pCombatInventory;
    CombatBlackboard* pCombatBlackboard;
    CombatBehaviorController* pBehaviorController;
    BSPointerHandle<Actor> hAttacker;
    BSPointerHandle<Actor> hTarget;
    BSPointerHandle<Actor> hLastTarget;
    uint32_t eCurrentStance;
    uint32_t eDesiredStance;
    uint32_t stancePad;
    TESCombatStyle* pCurrentCombatStyle;
    float updateTimerEnd;
    float updateTimerLength;
    float fLowMovementDelta;
    uint32_t moveDeltaPad;
    CombatArrayStorage AimControllerArray;
    CombatAimController* pActiveAimController;
    CombatAimController* pCurrentAimController;
    CombatArrayStorage ViewControllerArray;
    CombatViewController* pActiveViewController;
    CombatArrayStorage CombatAreaArray;
    CombatArea* pActiveCombatArea;
    CombatArrayStorage TargetSelectorArray;
    NiPointer<CombatTargetSelector> spDefaultTargetSelector;
    CombatTargetSelector* pActiveTargetSelector;
    CombatArrayStorage CombatObjectArray;
    CombatBehaviorTreeMapStorage BehaviorTreeMap;
    uint32_t uiCacheCount;
    uint32_t cacheCountPad;
    Actor* spCachedAttacker;

    bool IsFleeing() const;

    CachedActorHandle GetAttackerHandle() const
    {
        return CachedActorHandle(spCachedAttacker, hAttacker);
    }
};

class CombatInventoryItem
{
public:
    virtual ~CombatInventoryItem();
    uint64_t refCount;
    BGSObjectInstance kItem;
    uint64_t itemPadding;
    BGSEquipSlot* pEquipSlot;
    uint64_t scoreData;

    BGSObjectInstance GetObjectInstance() const { return kItem; }
};

class CombatInventoryItemTorch : public CombatInventoryItem
{
public:
    float fMaxRange;

    virtual bool CheckShouldEquip(CombatController* apCombatController) const;
};

// src: PC_PDB_2019 0x14104fd20
bool CombatInventoryItemTorch::CheckShouldEquip(CombatController* apCombatController) const
{
    if (!apCombatController->IsFleeing())
    {
        CachedActorPtr spattacker(apCombatController->GetAttackerHandle());
        bool bEquipped;
        {
            BGSObjectInstance item = GetObjectInstance();
            AIProcess* pProcess = spattacker->pCurrentProcess;
            bEquipped = (item == pProcess->GetEquippedItem(pEquipSlot));
        }
        if (bEquipped)
            return true;
        return spattacker->CalculateDarkEnoughForTorch();
    }
    return false;
}
}   // namespace f4m_14104fd20

// @f4 0x14104ffe0
#pragma push_macro("BGSObjectInstance_14104ffe0")
#pragma push_macro("CombatInventoryItemMagic_14104ffe0")
#pragma push_macro("CombatInventoryItem_14104ffe0")
#pragma push_macro("CombatRange_14104ffe0")
#pragma push_macro("NiRefObject_14104ffe0")
#pragma push_macro("TBO_InstanceData_14104ffe0")
namespace f4m_14104ffe0 {
#define NiRefObject_14104ffe0 NiRefObject
#define TBO_InstanceData_14104ffe0 TBO_InstanceData
#define BGSObjectInstance_14104ffe0 BGSObjectInstance
#define CombatInventoryItem_14104ffe0 CombatInventoryItem
#define CombatInventoryItemMagic_14104ffe0 CombatInventoryItemMagic
#define CombatRange_14104ffe0 CombatRange

extern volatile long DAT_145c08e70;   // live NiRefObject_14104ffe0 count

class TESForm;

// src: RTTI (vtable ??_7NiRefObject@@6B@)
class NiRefObject_14104ffe0
{
public:
    NiRefObject_14104ffe0() : refCount(0) { _InterlockedIncrement(&DAT_145c08e70); }
    virtual ~NiRefObject_14104ffe0() throw();

    volatile long refCount;   // 0x08
};

class TBO_InstanceData_14104ffe0 : public NiRefObject_14104ffe0
{
};

inline long AtomicDecrement_14104ffe0(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

class BGSObjectInstance_14104ffe0
{
public:
    BGSObjectInstance_14104ffe0(TESForm* apObject, TBO_InstanceData_14104ffe0* apInstanceData) throw();
    BGSObjectInstance_14104ffe0(const BGSObjectInstance_14104ffe0& arOther) throw();
    ~BGSObjectInstance_14104ffe0() throw()
    {
        TBO_InstanceData_14104ffe0* p = pInstanceData;
        if (p && AtomicDecrement_14104ffe0(&p->refCount) == 0)
            delete p;
    }

    TESForm* pObject;
    TBO_InstanceData_14104ffe0* pInstanceData;
};

// src: RTTI (vtable ??_7CombatInventoryItem@@6B@)
class CombatInventoryItem_14104ffe0 : public NiRefObject_14104ffe0
{
public:
    CombatInventoryItem_14104ffe0(const BGSObjectInstance_14104ffe0& aItem, float afScore) throw()
        : item(aItem), fScore(afScore), v24(0), v28(0), v30(0) {}
    virtual ~CombatInventoryItem_14104ffe0() throw();

    BGSObjectInstance_14104ffe0 item;    // 0x10
    float fScore;              // 0x20
    uint32_t v24;
    void* v28;
    uint32_t v30;
};

struct CombatRange_14104ffe0
{
    CombatRange_14104ffe0() throw() : a(0), b(0) {}
    float a;
    float b;
    float c;
};

// src: RTTI (vtable ??_7CombatInventoryItemMagic@@6B@)
class CombatInventoryItemMagic_14104ffe0 : public CombatInventoryItem_14104ffe0
{
public:
    CombatInventoryItemMagic_14104ffe0(TESForm* apItem, float afScore) throw();
    virtual ~CombatInventoryItemMagic_14104ffe0() throw();
    static BGSObjectInstance_14104ffe0 MakeInst_14104ffe0(TESForm* p) { BGSObjectInstance_14104ffe0 r(p, 0); return r; }

    void* pEffect;
    float fDuration;
    float fMagnitude;
    float fCost;
    CombatRange_14104ffe0 Range;
};

// addr: 0x14104ffe0
// src: PC_PDB_2019 0x14104ffe0

CombatInventoryItemMagic_14104ffe0::CombatInventoryItemMagic_14104ffe0(TESForm* apItem, float afScore) throw()
    : CombatInventoryItem_14104ffe0(MakeInst_14104ffe0(apItem), afScore), pEffect(0), fDuration(0), fMagnitude(0), fCost(0)
{
}
}   // namespace f4m_14104ffe0
#pragma pop_macro("BGSObjectInstance_14104ffe0")
#pragma pop_macro("CombatInventoryItemMagic_14104ffe0")
#pragma pop_macro("CombatInventoryItem_14104ffe0")
#pragma pop_macro("CombatRange_14104ffe0")
#pragma pop_macro("NiRefObject_14104ffe0")
#pragma pop_macro("TBO_InstanceData_14104ffe0")
