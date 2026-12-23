// src/f4staging/f4blk_141040000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "TESForm.h"
#include "BSSpinLock.h"
#include "Setting.h"

// @f4 0x14104e660
namespace f4m_14104e660 {
extern float DAT_143722b38;
extern float DAT_143722b50;
extern float DAT_143722b68;
extern float DAT_143722af0;

class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();
    unsigned int DecRef() { return _InterlockedDecrement(&uiRefCount); }

    volatile long uiRefCount;
};

struct BSTSmartPointerIntrusiveRefCount
{
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer()
    {
        T* pTemp = pPtr;
        if (pTemp)
        {
            if (pTemp->DecRef() == 0)
                delete pTemp;
        }
    }

    T* pPtr;
};

class TESForm
{
public:
    virtual ~TESForm();
    char pad08[0x18];
};

class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);

    TESForm* pObject;
    BSTSmartPointer<TBO_InstanceData> spInstanceData;
};

class TESObjectWEAP : public TESForm
{
public:
    class InstanceData : public TBO_InstanceData
    {
    public:
        char pad10[0xc0];
        float fMinRange;   // d0
        float fMaxRange;   // d4
        char padd8[8];
        float fUnkE0;  // e0
        char pade4[0x2c];
        struct Flags
        {
            unsigned int uiLow : 21;
            unsigned int bFlag21 : 1;
            unsigned int uiHigh : 10;
        };
        Flags kFlags;  // 110
    };

    char pad020[0x178];
    InstanceData weaponData;  // 198
};

template <class T>
class BGSObjectInstanceT : public BGSObjectInstance
{
public:
    BGSObjectInstanceT(TESForm* apObject, TBO_InstanceData* apInstanceData) : BGSObjectInstance(apObject, apInstanceData) {}

    typename T::InstanceData* GetInstanceData() const { return static_cast<typename T::InstanceData*>(spInstanceData.pPtr); }
    T* GetObject() const { return static_cast<T*>(pObject); }

    float GetMinRange() const { return GetInstanceData() ? GetInstanceData()->fMinRange : GetObject()->weaponData.fMinRange; }
    float GetMaxRange() const { return GetInstanceData() ? GetInstanceData()->fMaxRange : GetObject()->weaponData.fMaxRange; }
    float GetUnkE0() const { return GetInstanceData() ? GetInstanceData()->fUnkE0 : GetObject()->weaponData.fUnkE0; }
    bool GetFlag21() const { return GetInstanceData() ? (bool)GetInstanceData()->kFlags.bFlag21 : (bool)GetObject()->weaponData.kFlags.bFlag21; }
};

class CombatRange
{
public:
    float fMinRange;
    float fMaxRange;
};

class CombatInventoryItemComposite
{
public:
    CombatInventoryItemComposite(const BGSObjectInstance& arItem, TESForm* apAmmo, float afScore);
    virtual ~CombatInventoryItemComposite();
    char pad08[0x38];
};

class CombatInventoryItemRanged : public CombatInventoryItemComposite
{
public:
    CombatInventoryItemRanged(const BGSObjectInstance& arItem, TESForm* apAmmo, float afScore, const CombatRange& arRange);
    virtual ~CombatInventoryItemRanged();

    CombatRange Range;     // 40
    float fOptimalRange;   // 48
};

// src: PC_PDB_2019 0x14104e660
CombatInventoryItemRanged::CombatInventoryItemRanged(const BGSObjectInstance& arItem, TESForm* apAmmo, float afScore, const CombatRange& arRange)
    : CombatInventoryItemComposite(arItem, apAmmo, afScore), Range(arRange)
{
    BGSObjectInstanceT<TESObjectWEAP> weapon(arItem.pObject, arItem.spInstanceData.pPtr);
    float fMinRange = weapon.GetMinRange();
    float fMaxRange = weapon.GetMaxRange();
    float fAccuracy = weapon.GetUnkE0();
    float fRange = fMaxRange;
    if (!(fAccuracy >= 1.0f))
    {
        float fT = (DAT_143722b38 - fAccuracy) / (1.0f - fAccuracy);
        fT = fT > 0.0f ? fT : 0.0f;
        fRange = (fMaxRange - fMinRange) * (1.0f - fT) + fMinRange;
    }
    float fCap = weapon.GetFlag21() ? DAT_143722b68 : DAT_143722b50;
    if (fRange >= fCap)
    {
        fRange = fCap;
    }
    float fOptimal = (Range.fMaxRange - Range.fMinRange) * DAT_143722af0 + Range.fMinRange;
    if (fOptimal >= fRange)
    {
        fOptimal = fRange;
    }
    fOptimalRange = fOptimal;
}
}   // namespace f4m_14104e660

// @f4 0x14104e890
namespace f4m_14104e890 {
class HandleManager;

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
public:
    uint32_t m_handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle {
public:
    BSPointerHandle(const BSPointerHandle& arHandle) : m_handle(arHandle.m_handle) {}

    Handle m_handle;
};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRefCount() {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }

    uint32_t QHandleIndex() const { return static_cast<uint32_t>(m_uiRefCount) >> 11; }

    long m_uiRefCount;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
};

class Actor : public TESObjectREFR {};

template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer() {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    NiPointer& operator=(T* apObject) {
        if (m_pObject != apObject) {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class BSPointerHandleManagerEntry {
public:
    uint32_t m_handle;
    BSHandleRefObject* m_pObject;
};

extern BSPointerHandleManagerEntry DAT_1438cd030[];

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer) {
        uint32_t uiHandle = arHandle.m_handle.m_handle;
        if (uiHandle) {
            uint32_t uiIndex = uiHandle & 0x1fffff;
            uint32_t uiAge = uiHandle & 0x3e00000;
            BSPointerHandleManagerEntry& entry = DAT_1438cd030[uiIndex];
            arSmartPointer = static_cast<T*>(static_cast<TESObjectREFR*>(entry.m_pObject));
            if (!(entry.m_handle & 0x4000000) || (entry.m_handle & 0x3e00000) != uiAge ||
                arSmartPointer.m_pObject->QHandleIndex() != uiIndex) {
                arSmartPointer = 0;
            }
        } else {
            arSmartPointer = 0;
        }
        return arSmartPointer != 0;
    }
};

extern BSPointerHandle<Actor> DAT_1438cce04;

template <class T>
class CombatHandlePtr {
public:
    CombatHandlePtr(T* apObject, BSPointerHandle<T> ahObject)
        : pObject(apObject), hObject(apObject ? DAT_1438cce04 : ahObject) {}

    T* pObject;
    BSPointerHandle<T> hObject;
};

template <class T>
class CombatHandlePtrProxy {
public:
    CombatHandlePtrProxy(const CombatHandlePtr<T>& arPtr) {
        if (arPtr.hObject.m_handle.m_handle) {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arPtr.hObject, spObject);
            pObject = spObject;
        } else {
            pObject = arPtr.pObject;
        }
    }

    T* GetPointer() const { return pObject; }

    NiPointer<T> spObject;
    T* pObject;
};

class CombatController {
public:
    CombatHandlePtrProxy<Actor> GetAttacker() const {
        return CombatHandlePtr<Actor>(pAttacker, hAttacker);
    }

    uint64_t unk0;
    uint64_t unk8;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    BSPointerHandle<Actor> hAttacker;
    uint32_t unk6c;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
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
    Actor* pAttacker;
};

class BGSObjectInstance {
public:
    TESForm* pObject;
    void* spInstanceData;
};

class TESObjectWEAP;

template <class T>
class BGSObjectInstanceT : public BGSObjectInstance {};

class TESAmmo : public TESForm {};

class CombatUtilities {
public:
    static float CalculateItemMaxRange(Actor* apActor, const BGSObjectInstance& arInstance, TESForm* apForm);
};

class CombatInventoryItemRanged {
public:
    static float CalculateScore(CombatController* apCombatController, const BGSObjectInstanceT<TESObjectWEAP>& arWeapon,
        TESAmmo* apAmmo);
    static float CalculateScore(CombatController* apCombatController, const BGSObjectInstanceT<TESObjectWEAP>& arWeapon,
        TESAmmo* apAmmo, float afMaxRange);
};

// src: PC_PDB_2019 0x14104e890
float CombatInventoryItemRanged::CalculateScore(CombatController* apCombatController,
    const BGSObjectInstanceT<TESObjectWEAP>& arWeapon, TESAmmo* apAmmo) {
    CombatHandlePtrProxy<Actor> spattacker(apCombatController->GetAttacker());
    return CalculateScore(apCombatController, arWeapon, apAmmo,
        CombatUtilities::CalculateItemMaxRange(spattacker.GetPointer(), arWeapon, apAmmo));
}
}   // namespace f4m_14104e890

// @f4 0x14104e970
namespace f4m_14104e970 {
class HandleManager;

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteSelf();  // name is a guess

    unsigned int uiRefCount;  // +08 (name is a guess)
};

class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement((long*)&uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement((long*)&uiRefCount) & 0x3FF) == 0)
            DeleteSelf();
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


class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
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
                || (arspObject->uiRefCount >> 11) != uiIndex)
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

// Partial layout: the event map at +0x00 is not modelled.
class CombatEventSource
{
public:
    uint64_t uiUnknown00;  // Map (BSTHashMap), not used here
    uint64_t uiUnknown08;
    uint64_t uiUnknown10;
    uint64_t uiUnknown18;
    uint64_t uiUnknown20;
    uint64_t uiUnknown28;
    BSSpinLock Lock;                  // +0x30
    unsigned int uiRegisteredEvents;  // +0x38
    unsigned int uiModifiedCount;     // +0x3C
};

class CombatAimController;
class CombatViewController;
class CombatArea;
class CombatTargetSelector;

class CombatController : public CombatEventSource
{
public:
    enum COMBAT_STANCE : int {};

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
    uint64_t uiUnknown88;                          // UpdateTimer (AITimer), not modelled
    float fLowMovementDelta;                       // +0x90
    uint64_t uiUnknown98;                          // AimControllerArray (BSTArray), not modelled
    uint64_t uiUnknownA0;
    uint64_t uiUnknownA8;
    CombatAimController* pActiveAimController;     // +0xB0
    CombatAimController* pCurrentAimController;    // +0xB8
    uint64_t uiUnknownC0;                          // ViewControllerArray (BSTArray), not modelled
    uint64_t uiUnknownC8;
    uint64_t uiUnknownD0;
    CombatViewController* pActiveViewController;   // +0xD8
    uint64_t uiUnknownE0;                          // CombatAreaArray (BSTArray), not modelled
    uint64_t uiUnknownE8;
    uint64_t uiUnknownF0;
    CombatArea* pActiveCombatArea;                 // +0xF8
    uint64_t uiUnknown100;                         // TargetSelectorArray (BSTArray), not modelled
    uint64_t uiUnknown108;
    uint64_t uiUnknown110;
    NiPointer<CombatTargetSelector> spDefaultTargetSelector;  // +0x118
    CombatTargetSelector* pActiveTargetSelector;   // +0x120
    uint64_t uiUnknown128;                         // CombatObjectArray (BSTArray), not modelled
    uint64_t uiUnknown130;
    uint64_t uiUnknown138;
    uint64_t uiUnknown140;                         // BehaviorTreeMap (BSTHashMap), not modelled
    uint64_t uiUnknown148;
    uint64_t uiUnknown150;
    uint64_t uiUnknown158;
    uint64_t uiUnknown160;
    uint64_t uiUnknown168;
    unsigned int uiCacheCount;                     // +0x170
    NiPointer<Actor> spCachedAttacker;             // +0x178
    NiPointer<Actor> spCachedTarget;               // +0x180
    bool bFirstUpdate;                             // +0x188
    bool bStopCombat;                              // +0x189
    bool bStoppingCombat;                          // +0x18A
    bool bPaused;                                  // +0x18B
    bool bInactive;                                // +0x18C
};


template <class T>
class BGSObjectInstanceT;

class TESObjectWEAP;
class TESAmmo;

class CombatFormulas
{
public:
    static float CalcCombatWeaponDPS(TESForm* apAttacker, TESForm* apTarget, const BGSObjectInstanceT<TESObjectWEAP>& arWeapon,
        const TESAmmo* apAmmo, TESCombatStyle* apCombatStyle);  // parameter names are guesses
};

class CombatInventoryItemRanged
{
public:
    static float CalculateScore(CombatController* apCombatController, const BGSObjectInstanceT<TESObjectWEAP>& arWeapon,
        TESAmmo* apAmmo, float afMaxRange);
};

extern SettingT<GameSettingCollection> fCombatRangedDistance;
extern SettingT<GameSettingCollection> fCombatInventoryRangedScoreMult;

// src: PC_PDB_2019 0x14104e970
float CombatInventoryItemRanged::CalculateScore(CombatController* apCombatController,
    const BGSObjectInstanceT<TESObjectWEAP>& arWeapon, TESAmmo* apAmmo, float afMaxRange)
{
    CombatHandlePtr<Actor> spattacker(CombatHandlePtrProxy<Actor>(apCombatController->spCachedAttacker, apCombatController->hAttacker));
    CombatHandlePtr<Actor> sptarget(CombatHandlePtrProxy<Actor>(apCombatController->spCachedTarget, apCombatController->hTarget));
    float fScore = CombatFormulas::CalcCombatWeaponDPS(spattacker.pPointer, sptarget.pPointer, arWeapon, apAmmo,
        apCombatController->pCurrentCombatStyle);
    if (afMaxRange > fCombatRangedDistance.uValue.f)
        fScore *= fCombatInventoryRangedScoreMult.uValue.f;
    return fScore;
}
}   // namespace f4m_14104e970

// @f4 0x14104ef00
namespace f4m_14104ef00 {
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

class BGSEquipSlot;

// An index into the equip slots.  src: PC_PDB_2019 BGSEquipIndex
class BGSEquipIndex {
public:
    unsigned int uiIndex;
};

// A placed reference.  src: PC_PDB_2019 (TESObjectREFR bases)
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    // src: f4decomp_symbols.json (TESObjectREFR::GetEquipIndex)
    BGSEquipIndex GetEquipIndex(const BGSEquipSlot* apSlot) const;
};

// src: PC_PDB_2019 Actor
class Actor : public TESObjectREFR {
public:
    // src: f4decomp_symbols.json (Actor::IsMidAttack)
    bool IsMidAttack(BGSEquipIndex aEquipIndex) const;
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

    T* operator->() const { return pObject; }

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

// An object with its instance data.  src: PC_PDB_2019 BGSObjectInstance
class BGSObjectInstance {
public:
    TESForm* pObject;
    void* spInstanceData;
};

// The equip slot an item is used from.  src: PC_PDB_2019 CombatInventoryItemSlot
class CombatInventoryItemSlot {
public:
    const BGSEquipSlot* pEquipSlot;
    int32_t Slot;
};

// An item in a combat inventory; the bases are not modelled.  src: PC_PDB_2019 CombatInventoryItem (layout)
class CombatInventoryItem {
public:
    virtual ~CombatInventoryItem();

    uint32_t uiRefCount;
    BGSObjectInstance Item;
    float fScore;
    int32_t Flags;
    CombatInventoryItemSlot Slot;
};

// src: PC_PDB_2019 CombatInventoryItemThrown
class CombatInventoryItemThrown : public CombatInventoryItem {
public:
    virtual bool CheckBusy(CombatController* apCombatController) const;
};

// Busy while the attacker is in the middle of an attack with the item's slot.
// src: PC_PDB_2019 0x14104ef00
bool CombatInventoryItemThrown::CheckBusy(CombatController* apCombatController) const
{
    CombatHandlePtr<Actor> spattacker(CombatHandlePtrProxy<Actor>(apCombatController->spCachedAttacker, apCombatController->hAttacker));
    return spattacker->IsMidAttack(spattacker->GetEquipIndex(Slot.pEquipSlot));
}
}   // namespace f4m_14104ef00
