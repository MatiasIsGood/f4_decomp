// src/f4staging/f4blk_140880000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiRefObject.h"
#include <intrin.h>
#include "BSTArray.h"
#include "Setting.h"
#include "NiPoint3.h"

// @f4 0x14088f6e0
namespace f4m_14088f6e0 {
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

// Only the members this function needs.
class TESForm
{
public:
    virtual ~TESForm();

    void* pSourceFiles;               // +08
    unsigned int iFormFlags;          // +10
    unsigned int iFormID;             // +14
    unsigned short usInGameFormFlags; // +18
    unsigned char cFormType;          // +1A
};

struct BGSEquipIndex
{
    unsigned int uiIndex;  // guess
};

class Actor : public TESForm, public BSHandleRefObject
{
public:
    unsigned int GetCurrentAmmoCount(BGSEquipIndex);
};

template <class T>
class NiPointer
{
public:
    T* m_pObject;

    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        T* pObject = m_pObject;
        if (pObject)
            pObject->DecRefCount();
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

    unsigned int iHandle;  // guess

    BSUntypedPointerHandle() : iHandle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : iHandle(arHandle.iHandle) {}

    operator bool() const { return iHandle != 0; }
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

extern BSPointerHandle<Actor> DAT_1438cce04;  // an empty handle (guess)

// src: PC_PDB_2019 (CombatHandlePtrProxy<Actor>, 16 bytes; member names are guesses)
// An actor known either by a cached pointer or, when there is none, by its handle.
template <class T>
class CombatHandlePtrProxy
{
public:
    T* pObject;                 // +00
    BSPointerHandle<T> hObject; // +08

    CombatHandlePtrProxy(T* apObject, BSPointerHandle<T> ahObject)
        : pObject(apObject), hObject(apObject ? DAT_1438cce04 : ahObject)
    {
    }
};

// src: PC_PDB_2019 (CombatHandlePtr<Actor>, 16 bytes; member names are guesses)
// The object of a CombatHandlePtrProxy; a reference is held only when it was looked up through the handle.
template <class T>
class CombatHandlePtr
{
public:
    NiPointer<T> spObject;  // +00
    T* pObject;             // +08

    CombatHandlePtr(const CombatHandlePtrProxy<T>& arProxy)
    {
        if (arProxy.hObject)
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
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {};
template <class Key, class Value>
struct BSTScatterTableDefaultKVStorage
{
    Key key;
    Value value;
};

template <class Key, class Value>
struct BSTScatterTableEntry : BSTScatterTableDefaultKVStorage<Key, Value>
{
    BSTScatterTableEntry* pNext;
};

template <class Key, class Value> struct BSTScatterTableTraits {};
template <class Key> struct BSTScatterTableDefaultHashPolicy {};
template <class Entry> struct BSTScatterTableHeapAllocator {};

// Scatter table field names are guesses from their use here; offsets are the real ones.
template <class Key, class Value>
struct BSTScatterTableKernel : BSTScatterTableTraits<Key, Value>, BSTScatterTableDefaultHashPolicy<Key>
{
    typedef BSTScatterTableEntry<Key, Value> Entry;
    unsigned uiSize;
    unsigned uiFree;
    unsigned uiLastFree;
    Entry* pTerminator;
};

template <class Key, class Value>
struct BSTScatterTableBase : BSTScatterTableKernel<Key, Value>
{
    BSTScatterTableHeapAllocator<Entry> allocator;
    Entry* pTable;
};

template <class Key, class Value> struct BSTHashMapTraits {};

template <class Key, class Value>
class BSTHashMap : public BSTHashMapTraits<Key, Value>, public BSTScatterTableBase<Key, Value>
{
};

class BSFixedString;
class CombatDelegateBase;
template <class T, int N> class BSTSmallArray;
class CombatBehaviorTree;
struct CombatBehaviorThread;
struct CombatBehaviorController;
class CombatBehaviorTreeNode;

// Member names in the combat state and behavior layouts are inferred.
struct CombatController
{
    BSTHashMap<unsigned, BSTSmallArray<CombatDelegateBase, 2>*> delegates;
    uint32_t uiUnknown30; // meaning unknown
    uint32_t uiUnknown34; // meaning unknown
    uint64_t uiUnknown38; // meaning unknown
    class CombatGroup* group;
    class CombatState* state;
    class CombatInventory* inventory;
    class CombatBlackboard* blackboard;
    CombatBehaviorController* behavior;
    BSPointerHandle<Actor> hAttacker;
    BSPointerHandle<Actor> hTarget;
    uint32_t uiUnknown70; // meaning unknown
    uint32_t uiUnknown74; // meaning unknown
    uint32_t uiUnknown78; // meaning unknown
    uint64_t uiUnknown80; // meaning unknown
    float uiUnknown88; // meaning unknown
    float uiUnknown8C; // meaning unknown
    uint32_t uiUnknown90; // meaning unknown
    BSTArray<class CombatAimController*> aimControllers;
    class CombatAimController* aimController;
    uint64_t uiUnknownB8; // meaning unknown
    BSTArray<class CombatViewController*> viewControllers;
    class CombatViewController* viewController;
    BSTArray<class CombatArea*> areas;
    class CombatArea* area;
    BSTArray<class CombatTargetSelector*> selectors;
    NiPointer<class CombatTargetSelector> targetSelector;
    uint64_t uiUnknown120; // meaning unknown
    BSTArray<class CombatObject*> objects;
    BSTHashMap<BSFixedString, const CombatBehaviorTree*> behaviorTrees;
    uint32_t uiUnknown170; // meaning unknown
    Actor* pCachedAttacker;
};

struct CombatBehaviorController
{
    BSTHashMap<BSFixedString, class CombatBehaviorResource*> resources;
    BSTArray<CombatBehaviorThread*> threads;
    BSTArray<CombatBehaviorThread*> queuedThreads;
    uint64_t uiUnknown60; // meaning unknown
    CombatController* pCombatController;
};

struct CombatContextEntry
{
    const CombatBehaviorTreeNode* node;
    unsigned int contextOffset;
};

struct CombatBehaviorContextStack
{
    char* buffer;
    uint64_t uiUnknown08; // meaning unknown
    uint32_t entryCapacity;
    union {
        CombatContextEntry* heapEntries;
        // The small-array allocator holds 256 bytes of node/offset pairs locally.
        CombatContextEntry localEntries[16];
    };
    uint32_t entryCount;
};

struct CombatBehaviorThread
{
    CombatBehaviorContextStack stack;
    uint32_t uiUnknown120; // meaning unknown
    CombatBehaviorContextStack* contextStack;
    uint32_t contextIndex;
    const CombatBehaviorTreeNode* currentNode;
    const CombatBehaviorTreeNode* previousNode;
    uint32_t uiUnknown148; // meaning unknown
    uint32_t uiUnknown14C; // meaning unknown
    uint32_t uiUnknown150; // meaning unknown
    uint32_t threadID;
    CombatBehaviorController* pController;
};

extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

class BaseFormComponent { public: virtual ~BaseFormComponent(); };
class BSFixedString { public: const char* pData; };
class IKeywordFormBase { public: virtual ~IKeywordFormBase(); };

class TESObject : public TESForm
{
};

class BGSTransform;
class BGSMaterialSwap;
class DestructibleObjectData;
class BGSKeyword;

namespace BGSMod
{
    namespace Template
    {
        class Template;

        class Items : public BaseFormComponent
        {
        public:
            BSTArray<Template*> Templates;  // +08 guess
        };
    }
}

class BGSPreviewTransform : public BaseFormComponent
{
public:
    BGSTransform* pTransform;  // +08 guess
};

class BGSSoundTagComponent : public BaseFormComponent
{
};

class TESBoundObject : public TESObject
{
public:
    struct BOUND_DATA
    {
        short sMinX;  // guess
        short sMinY;  // guess
        short sMinZ;  // guess
        short sMaxX;  // guess
        short sMaxY;  // guess
        short sMaxZ;  // guess
    };

    BOUND_DATA BoundData;                       // +20
    BGSMod::Template::Items ObjectTemplate;     // +30
    BGSPreviewTransform PreviewTransform;       // +50
    BGSSoundTagComponent SoundTagComponent;     // +60
};

class TESFullName : public BaseFormComponent
{
public:
    BSFixedString strFullName;  // +08 guess
};

class TESModel : public BaseFormComponent
{
public:
    BSFixedString strModel;           // +08 guess
    unsigned int* pTextures;          // +10 guess
    unsigned int* pMaterials;         // +18 guess
    unsigned int* pAddons;            // +20 guess
    unsigned char ucNumTextures;      // +28 guess
    unsigned char ucNumMaterials;     // +29 guess
    unsigned char ucNumAddons;        // +2A guess
};

class BGSModelMaterialSwap : public TESModel
{
public:
    BGSMaterialSwap* pSwapForm;       // +30 guess
    float fColorRemappingIndex;       // +38 guess
};

class BGSDestructibleObjectForm : public BaseFormComponent
{
public:
    DestructibleObjectData* pData;  // +08 guess
};

class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase
{
public:
    BGSKeyword** pKeywords;      // +10 guess
    unsigned int uiNumKeywords;  // +18 guess
};

// Component names follow the weapon's vtables. Member names below are inferred.
class TESIcon : public BaseFormComponent { BSFixedString textureName; };
class TESEnchantableForm : public BaseFormComponent
{
    class EnchantmentItem* enchantment;
    unsigned short castingType, amount;
};
class BGSEquipType : public BaseFormComponent { class BGSEquipSlot* equipSlot; };
class BGSPreloadable : public BaseFormComponent {};
class BGSMessageIcon : public BaseFormComponent { TESIcon icon; };
class BGSPickupPutdownSounds : public BaseFormComponent
{
    class BGSSoundDescriptorForm* pickup;
    class BGSSoundDescriptorForm* putdown;
};
class BGSBlockBashData : public BaseFormComponent
{
    class BGSImpactDataSet* impactDataSet;
    class BGSMaterialType* material;
};
class BGSLocalizedStringDL { uint32_t stringID; };
class TESDescription : public BaseFormComponent
{
    uint32_t uiUnknown08; // meaning unknown
    uint32_t uiUnknown0C; // meaning unknown
    BGSLocalizedStringDL description;
};
class BGSInstanceNamingRulesForm : public BaseFormComponent { class BGSInstanceNamingRules* rules; };
class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();
    volatile long uiRefCount;
};

class TESAmmo;
class TESObjectWEAP : public TESBoundObject, public TESFullName, public BGSModelMaterialSwap,
                      public TESIcon, public TESEnchantableForm, public BGSDestructibleObjectForm,
                      public BGSEquipType, public BGSPreloadable, public BGSMessageIcon,
                      public BGSPickupPutdownSounds, public BGSBlockBashData, public BGSKeywordForm,
                      public TESDescription, public BGSInstanceNamingRulesForm
{
public:
    struct InstanceData : public TBO_InstanceData
    {
        // Each member is individually initialized by the InstanceData constructor.
        uint64_t uiUnknown10; // meaning unknown
        uint64_t uiUnknown18; // meaning unknown
        uint64_t uiUnknown20; // meaning unknown
        uint64_t uiUnknown28; // meaning unknown
        uint64_t uiUnknown30; // meaning unknown
        uint64_t uiUnknown38; // meaning unknown
        uint64_t uiUnknown40; // meaning unknown
        uint64_t uiUnknown48; // meaning unknown
        uint64_t uiUnknown50; // meaning unknown
        uint64_t uiUnknown58; // meaning unknown
        uint64_t uiUnknown60; // meaning unknown
        TESAmmo* pAmmo; // name inferred
    };
    InstanceData Data; // name inferred
};
template <class T>
class BGSObjectInstanceT
{
public:
    T* pObject;
    typename T::InstanceData* pInstanceData;
};

class AITimer
{
public:
    float fStartTime, fDuration; // names inferred
};

class CombatProjectileAimController;
template <class T> class CombatBehaviorContext {};

class CombatBehaviorContextGun : public CombatBehaviorContext<CombatBehaviorContextGun>
{
public:
    AITimer TargetUpdateTimer;
    AITimer GunStateUpdateTimer;
    NiPointer<CombatProjectileAimController> spAimController;
    NiPointer<CombatProjectileAimController> spSuppressionAimController;
    CombatProjectileAimController* pCurrentAimController;
    BGSObjectInstanceT<TESObjectWEAP> Weapon;
    BGSEquipIndex EquipIndex;

    bool CheckAmmo() const;
};

// src: PC_PDB_2019 0x14088f6e0
bool CombatBehaviorContextGun::CheckAmmo() const
{
    CombatController* controller = DAT_146a8c8f0->pController->pCombatController;
    CombatHandlePtr<Actor> spattacker(CombatHandlePtrProxy<Actor>(
        controller->pCachedAttacker, controller->hAttacker));
    TESAmmo* ammo = Weapon.pInstanceData ? Weapon.pInstanceData->pAmmo : Weapon.pObject->Data.pAmmo;
    return !ammo || spattacker.pObject->GetCurrentAmmoCount(EquipIndex) != 0;
}
}   // namespace f4m_14088f6e0

// @f4 0x14088f9d0
namespace f4m_14088f9d0 {
template <int INDEX_BITS, int AGE_SHIFT>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : m_uiHandle(arHandle.m_uiHandle) {}

    uint32_t m_uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
};

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount() {
        long lCount = _InterlockedDecrement(&m_uiRefCount);
        if (lCount == 0) {
            DeleteThis();
        }
    }

    long m_uiRefCount;
};

class BSHandleRefObject : public NiRefObject {
public:
    void DecRefCount() {
        long lCount = _InterlockedDecrement(&m_uiRefCount);
        if ((lCount & 0x3FF) == 0) {
            DeleteThis();
        }
    }
};

template <class T>
class NiPointer {
public:
    NiPointer(T* pObject = nullptr) : m_pObject(pObject) {}
    ~NiPointer() {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class TESForm {
public:
    virtual ~TESForm();

    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    void* pUnknown030;
    void* pUnknown038;
    void* pUnknown040;
    void* pUnknown048;
    void* pUnknown050;
    void* pUnknown058;
    void* pUnknown060;
    void* pUnknown068;
    void* pUnknown070;
    void* pUnknown078;
    void* pUnknown080;
    void* pUnknown088;
    void* pUnknown090;
    void* pUnknown098;
    void* pUnknown0A0;
    void* pUnknown0A8;
    void* pUnknown0B0;
    void* pUnknown0B8;
    void* pUnknown0C0;
    void* pUnknown0C8;
    void* pUnknown0D0;
    void* pUnknown0D8;
    void* pUnknown0E0;
    void* pUnknown0E8;
    void* pUnknown0F0;
    void* pUnknown0F8;
    void* pUnknown100;
    void* pUnknown108;
};

class MagicTarget {
public:
    virtual ~MagicTarget();

    void* pUnknown08;
    void* pUnknown10;
};

class IMovementState {
public:
    virtual ~IMovementState();
};

class ActorState : public IMovementState {
public:
    // Bits 25-27 of the first flags word.
    unsigned int GetFlags1Bits25() const { return (uiFlags1 >> 25) & 7; }

    // Bits 11-13 of the second flags word.
    unsigned int GetFlags2Bits11() const { return (uiFlags2 >> 11) & 7; }
    // Bits 14-17 of the second flags word (written by SetGunState).
    unsigned int GetGunState() const { return (uiFlags2 >> 14) & 0xF; }

    unsigned int uiFlags1;    // +0x08
    unsigned int uiFlags2;    // +0x0c
};

class Actor : public TESObjectREFR, public MagicTarget, public ActorState {
public:
};

class HandleManager;

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    // Declared noalias: the game's callers treat this call as keeping no pointer to its arguments (the CombatHandlePtr
    // fields stay in registers across later direct calls); noalias makes callers here assume the same.
    __declspec(noalias) static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& arsmartPointerOut);
};

// The handle a proxy stores when it already holds the pointer (bss).
extern const BSPointerHandle<Actor> DAT_1438cce04;

// A reference to an actor that is either a cached pointer or a handle to look up.
template <class T>
class CombatHandlePtrProxy {
public:
    CombatHandlePtrProxy(T* apPtr, BSPointerHandle<T> ahHandle) : pPtr(apPtr), hHandle(apPtr ? DAT_1438cce04 : ahHandle) {}

    T* pPtr;
    BSPointerHandle<T> hHandle;
};

// A resolved proxy: keeps the looked-up actor alive while it is used.
template <class T>
class CombatHandlePtr {
public:
    CombatHandlePtr(const CombatHandlePtrProxy<T>& arProxy) {
        if (arProxy.hHandle.m_uiHandle) {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arProxy.hHandle, spPtr);
            pPtr = spPtr;
        } else {
            pPtr = arProxy.pPtr;
        }
    }

    operator T*() const { return pPtr; }
    T* operator->() const { return pPtr; }
    T& operator*() const { return *pPtr; }

    NiPointer<T> spPtr;
    T* pPtr;
};

class CombatState;

class CombatController {
public:
    CombatHandlePtrProxy<Actor> GetAttacker() const { return CombatHandlePtrProxy<Actor>(spCachedAttacker, hAttacker); }
    CombatState* GetCombatState() const { return pCombatState; }

    void* pUnknown000;
    void* pUnknown008;
    void* pUnknown010;
    void* pUnknown018;
    void* pUnknown020;
    void* pUnknown028;
    void* pUnknown030;
    void* pUnknown038;
    void* pUnknown040;
    CombatState* pCombatState;                // +0x048
    void* pUnknown050;
    void* pUnknown058;
    void* pUnknown060;
    BSPointerHandle<Actor> hAttacker;         // +0x068
    BSPointerHandle<Actor> hTarget;           // +0x06c
    void* pUnknown070;
    void* pUnknown078;
    void* pUnknown080;
    void* pUnknown088;
    void* pUnknown090;
    void* pUnknown098;
    void* pUnknown0A0;
    void* pUnknown0A8;
    void* pUnknown0B0;
    void* pUnknown0B8;
    void* pUnknown0C0;
    void* pUnknown0C8;
    void* pUnknown0D0;
    void* pUnknown0D8;
    void* pUnknown0E0;
    void* pUnknown0E8;
    void* pUnknown0F0;
    void* pUnknown0F8;
    void* pUnknown100;
    void* pUnknown108;
    void* pUnknown110;
    void* pUnknown118;
    void* pUnknown120;
    void* pUnknown128;
    void* pUnknown130;
    void* pUnknown138;
    void* pUnknown140;
    void* pUnknown148;
    void* pUnknown150;
    void* pUnknown158;
    void* pUnknown160;
    void* pUnknown168;
    uint32_t uiCachedHandleCount;             // +0x170
    NiPointer<Actor> spCachedAttacker;        // +0x178
    NiPointer<Actor> spCachedTarget;          // +0x180
};

class CombatBehaviorThread;

// The behavior thread running on this thread (TLS).
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

class CombatBehaviorController {
public:
    static CombatController* GetCurrentCombatController();

    void* pUnknown00;
    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
    void* pUnknown40;
    void* pUnknown48;
    void* pUnknown50;
    void* pUnknown58;
    void* pUnknown60;
    CombatController* pCombatController;      // +0x68
};

class CombatBehaviorThread {
public:
    void Ascend();

    void* pUnknown000;
    void* pUnknown008;
    void* pUnknown010;
    void* pUnknown018;
    void* pUnknown020;
    void* pUnknown028;
    void* pUnknown030;
    void* pUnknown038;
    void* pUnknown040;
    void* pUnknown048;
    void* pUnknown050;
    void* pUnknown058;
    void* pUnknown060;
    void* pUnknown068;
    void* pUnknown070;
    void* pUnknown078;
    void* pUnknown080;
    void* pUnknown088;
    void* pUnknown090;
    void* pUnknown098;
    void* pUnknown0A0;
    void* pUnknown0A8;
    void* pUnknown0B0;
    void* pUnknown0B8;
    void* pUnknown0C0;
    void* pUnknown0C8;
    void* pUnknown0D0;
    void* pUnknown0D8;
    void* pUnknown0E0;
    void* pUnknown0E8;
    void* pUnknown0F0;
    void* pUnknown0F8;
    void* pUnknown100;
    void* pUnknown108;
    void* pUnknown110;
    void* pUnknown118;
    void* pUnknown120;
    void* pUnknown128;
    void* pUnknown130;
    void* pUnknown138;
    void* pUnknown140;
    void* pUnknown148;
    void* pUnknown150;
    CombatBehaviorController* pController;    // +0x158
    CombatBehaviorThread* pParent;            // +0x160
};

inline CombatController* CombatBehaviorController::GetCurrentCombatController()
{
    return DAT_146a8c8f0->pController->pCombatController;
}

extern SettingT<GameSettingCollection> fCombatRangedGunBlindFireFiringArc;
extern SettingT<GameSettingCollection> fCombatRangedGunSuppressionFiringArc;
extern SettingT<GameSettingCollection> fCombatRangedGunProjectileFiringArc;

class AITimer {
public:
    float fStartTime;
    float fDuration;
};

class CombatProjectileAimController : public NiRefObject {
public:
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual bool CheckAim(float afArc);    // slot 10
};

class TESObjectWEAP;

template <class T>
class BGSObjectInstanceT {
public:
    T* pObject;
    void* pInstanceData;
};

class BGSEquipIndex {
public:
    uint32_t uiIndex;
};

template <class T>
class CombatBehaviorContext {
};

class CombatBehaviorContextGun : public CombatBehaviorContext<CombatBehaviorContextGun> {
public:
    bool CheckAim() const;

    AITimer TargetUpdateTimer;                                             // +0x00
    AITimer GunStateUpdateTimer;                                           // +0x08
    NiPointer<CombatProjectileAimController> spAimController;              // +0x10
    NiPointer<CombatProjectileAimController> spSuppressionAimController;   // +0x18
    CombatProjectileAimController* pCurrentAimController;                  // +0x20
    BGSObjectInstanceT<TESObjectWEAP> Weapon;                              // +0x28
    BGSEquipIndex EquipIndex;                                              // +0x38
};

// src: PC_PDB_2019 0x14088f9d0
bool CombatBehaviorContextGun::CheckAim() const
{
    CombatHandlePtr<Actor> spattacker(CombatBehaviorController::GetCurrentCombatController()->GetAttacker());
    float fArc;
    if (spattacker->GetFlags2Bits11() >= 2 && spattacker->GetFlags2Bits11() <= 5 &&
        !(spattacker->GetGunState() == 6 || spattacker->GetGunState() == 8)) {
        fArc = fCombatRangedGunBlindFireFiringArc.uValue.f;
    } else if (pCurrentAimController != spAimController) {
        fArc = fCombatRangedGunSuppressionFiringArc.uValue.f;
    } else {
        fArc = fCombatRangedGunProjectileFiringArc.uValue.f;
    }
    return pCurrentAimController ? pCurrentAimController->CheckAim(fArc) : true;
}
}   // namespace f4m_14088f9d0

// @f4 0x14088feb0
namespace f4m_14088feb0 {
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
	uint32_t QHandleEntryIndex() const { return m_uiRefCount >> 11; }
};

class TESForm
{
public:
	virtual ~TESForm();
	uint8_t pad08[0x18];
};

class TESObjectREFR : public TESForm
{
};

class Actor : public TESObjectREFR, public BSHandleRefObject
{
public:
	uint8_t pad30[0xd0 - 0x30];
	struct { NiPoint3 location; } data;
};

template <class T>
class NiPointer
{
public:
	NiPointer(T* apObject = 0) : m_pObject(apObject) { if (m_pObject) m_pObject->IncRefCount(); }
	~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
	NiPointer& operator=(T* apObject)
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
	operator T*() const { return m_pObject; }
	T* operator->() const { return m_pObject; }

	T* m_pObject;
};

template <unsigned int INDEX_BITS, unsigned int AGE_BITS>
class BSUntypedPointerHandle
{
public:
	enum
	{
		INDEX_MASK = (1 << INDEX_BITS) - 1,
		AGE_MASK = ((1 << AGE_BITS) - 1) << INDEX_BITS,
		IN_USE_BIT = 1 << (INDEX_BITS + AGE_BITS)
	};

	bool IsInUse() const { return (iBits & IN_USE_BIT) != 0; }
	uint32_t QAge() const { return iBits & AGE_MASK; }

	uint32_t iBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
	BSPointerHandle(const BSPointerHandle& a) : hUntyped(a.hUntyped) {}
	BSPointerHandle(const Handle& a) : hUntyped(a) {}
	operator bool() const { return hUntyped.iBits != 0; }
	Handle hUntyped;
};

typedef BSUntypedPointerHandle<21, 5> BSUntypedPointerHandle21_5;

// The handle manager's table entry, 0x10 bytes: the entry's handle bits, then the object.
struct BSHandleEntry
{
	BSUntypedPointerHandle21_5 hBits;
	BSHandleRefObject* pPointer;
};

extern BSHandleEntry DAT_1438cd030[];

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
	// Inline in the engine header; the game keeps one out-of-line copy of it (0x140023870).
	static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointerOut)
	{
		const uint32_t uiBits = arHandle.hUntyped.iBits;
		if (uiBits)
		{
			const uint32_t uiIndex = uiBits & BSUntypedPointerHandle21_5::INDEX_MASK;
			const uint32_t uiAge = uiBits & BSUntypedPointerHandle21_5::AGE_MASK;
			BSHandleEntry& rEntry = DAT_1438cd030[uiIndex];
			arSmartPointerOut = static_cast<T*>(rEntry.pPointer);
			if (!rEntry.hBits.IsInUse() || rEntry.hBits.QAge() != uiAge || arSmartPointerOut->QHandleEntryIndex() != uiIndex)
				arSmartPointerOut = 0;
		}
		else
		{
			arSmartPointerOut = 0;
		}
		return arSmartPointerOut != 0;
	}
};

extern BSPointerHandle<Actor> DAT_1438cce04;   // the invalid handle

// src: PC_PDB_2019 (CombatHandlePtrProxy<Actor>: a cached pointer and a handle; the handle is only used when no pointer
// is cached)
template <class T>
class CombatHandlePtrProxy
{
public:
	CombatHandlePtrProxy(T* apObject, BSPointerHandle<T> ahObject)
		: pObject(apObject), hObject(apObject ? DAT_1438cce04 : ahObject) {}

	T* pObject;                 // 00
	BSPointerHandle<T> hObject; // 08
};

// src: PC_PDB_2019 (CombatHandlePtr<Actor>: holds the looked-up object, or the cached pointer when there was
// no handle to look up)
template <class T>
class CombatHandlePtr
{
public:
	CombatHandlePtr(const CombatHandlePtrProxy<T>& arProxy)
	{
		if (arProxy.hObject)
		{
			BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arProxy.hObject, spObject);
			pObject = spObject;
		}
		else
			pObject = arProxy.pObject;
	}

	NiPointer<T> spObject;      // 00
	T* pObject;                 // 08
};

class CombatController
{
public:
	uint8_t pad00[0x68];
	BSPointerHandle<Actor> hAttacker;   // 68
	BSPointerHandle<Actor> hTarget;     // 6C
	uint8_t pad70[0x178 - 0x70];
	Actor* pCachedAttacker;             // 178
	Actor* pCachedTarget;               // 180

	CombatHandlePtrProxy<Actor> GetAttacker() const
	{
		return CombatHandlePtrProxy<Actor>(pCachedAttacker, hAttacker);
	}

	CombatHandlePtrProxy<Actor> GetTarget() const
	{
		return CombatHandlePtrProxy<Actor>(pCachedTarget, hTarget);
	}
};

class CombatBehaviorController
{
public:
	uint8_t pad00[0x68];
	CombatController* pCombatController;  // 68
};

class CombatBehaviorThread
{
public:
	uint8_t pad00[0x158];
	CombatBehaviorController* pController;  // 158
};

extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

class TESObjectWEAP;
class CombatProjectileAimController;

template <class T>
class BGSObjectInstanceT
{
public:
	T* pObject;             // 00
	void* pInstanceData;    // 08
};

class CombatAIFormulas
{
public:
	static float CalcRangedGunBurstFireTime(Actor* apAttacker, Actor* apTarget, const BGSObjectInstanceT<TESObjectWEAP>& arWeapon);
	static float CalcRangedGunSuppressionBurstFireTime(Actor* apAttacker, Actor* apTarget, const BGSObjectInstanceT<TESObjectWEAP>& arWeapon);
};

namespace BSRandom
{
	float Float(float afMin, float afMax);
}

// The shortest burst the suppression path keeps firing for.
extern const float DAT_14371e008;

class AITimer
{
public:
	float fStartTime;   // 00
	float fTargetTime;  // 04
};

class CombatBehaviorContextGun
{
public:
	float CalcSuppressiveFireTime() const;
	float CalcBurstFireTime() const;

	AITimer TargetUpdateTimer;                                              // 00
	AITimer GunStateUpdateTimer;                                            // 08
	NiPointer<CombatProjectileAimController> spAimController;               // 10
	NiPointer<CombatProjectileAimController> spSuppressionAimController;    // 18
	CombatProjectileAimController* pCurrentAimController;                   // 20
	BGSObjectInstanceT<TESObjectWEAP> Weapon;                               // 28
	uint32_t EquipIndex;                                                    // 38
};

// src: PC_PDB_2019 0x14088feb0
float CombatBehaviorContextGun::CalcBurstFireTime() const
{
	CombatHandlePtr<Actor> spattacker(DAT_146a8c8f0->pController->pCombatController->GetAttacker());
	CombatHandlePtr<Actor> sptarget(DAT_146a8c8f0->pController->pCombatController->GetTarget());
	float fBurstTime;
	if (pCurrentAimController != spAimController)
	{
		float fMinimumTime = DAT_14371e008;
		float fRandom = BSRandom::Float(0.0f, 0.5f);
		float fSuppressionTime = CalcSuppressiveFireTime() + fRandom;
		fSuppressionTime = fSuppressionTime > fMinimumTime ? fSuppressionTime : fMinimumTime;
		fBurstTime = CombatAIFormulas::CalcRangedGunSuppressionBurstFireTime(spattacker.pObject, sptarget.pObject, Weapon);
		if (fBurstTime >= fSuppressionTime)
			fBurstTime = fSuppressionTime;
	}
	else
	{
		fBurstTime = CombatAIFormulas::CalcRangedGunBurstFireTime(spattacker.pObject, sptarget.pObject, Weapon);
	}
	return fBurstTime;
}
}   // namespace f4m_14088feb0
