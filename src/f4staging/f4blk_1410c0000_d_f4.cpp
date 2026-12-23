// src/f4staging/f4blk_1410c0000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include "Setting.h"
#include "NiPoint3.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "Actor.h"
#include "BSReadWriteLock.h"

// @f4 0x1410cd0b0
namespace f4m_1410cd0b0 {
class HandleManager;

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle(const BSPointerHandle& arHandle) : m_handle(arHandle.m_handle) {}

    Handle m_handle;
};

class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    uint32_t QHandleIndex() const { return (uint32_t)m_uiRefCount >> 11; }

    long m_uiRefCount;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

class Actor : public TESObjectREFR
{
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    NiPointer& operator=(T* apObject)
    {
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
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class BSPointerHandleManagerEntry
{
public:
    uint32_t m_handle;
    BSHandleRefObject* m_pObject;
};
extern BSPointerHandleManagerEntry DAT_1438cd030[];

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer);
};

// @f4-second-body 0x140023870
template <>
inline bool BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(
    const BSPointerHandle<Actor>& arHandle, NiPointer<Actor>& arSmartPointer)
{
    uint32_t uiHandle = arHandle.m_handle.m_handle;
    if (uiHandle) {
        uint32_t uiIndex = uiHandle & 0x1fffff;
        uint32_t uiAge = uiHandle & 0x3e00000;
        BSPointerHandleManagerEntry& entry = DAT_1438cd030[uiIndex];
        arSmartPointer = static_cast<Actor*>(static_cast<TESObjectREFR*>(entry.m_pObject));
        if (!(entry.m_handle & 0x4000000) || (entry.m_handle & 0x3e00000) != uiAge ||
            arSmartPointer->QHandleIndex() != uiIndex) {
            arSmartPointer = 0;
        }
    } else {
        arSmartPointer = 0;
    }
    return arSmartPointer != 0;
}

extern BSPointerHandle<Actor> DAT_1438cce04;

template <class T>
class BSScopedHandleRef
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : spObject(arPointer) {}
    ~BSScopedHandleRef()
    {
        if (spObject.m_pObject)
            spObject.m_pObject->DecRefCount();
    }

    operator T*() const { return spObject.m_pObject; }
    T* operator->() const { return spObject.m_pObject; }

    NiPointer<T> spObject;
};

inline NiPointer<TESObjectREFR> LookupRefByHandle(const BSPointerHandle<TESObjectREFR>& handle)
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, spref);
    return spref;
}

template <class T>
class CombatHandlePtr
{
public:
    CombatHandlePtr(T* apObject, BSPointerHandle<T> ahObject)
        : pObject(apObject), hObject(apObject ? DAT_1438cce04 : ahObject) {}

    T* pObject;
    BSPointerHandle<T> hObject;
};

template <class T>
class CombatHandlePtrProxy
{
public:
    CombatHandlePtrProxy(const CombatHandlePtr<T>& arPtr)
    {
        if (arPtr.hObject.m_handle.m_handle) {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arPtr.hObject, spObject);
            pObject = spObject;
        } else {
            pObject = arPtr.pObject;
        }
    }

    ~CombatHandlePtrProxy()
    {
        if (spObject.m_pObject)
            spObject.m_pObject->DecRefCount();
    }

    T* GetPointer() const { return pObject; }

    NiPointer<T> spObject;
    T* pObject;
};

class CombatController
{
public:
    CombatHandlePtrProxy<Actor> GetTarget() const
    {
        return CombatHandlePtr<Actor>(pTarget, hTarget);
    }

    uint64_t field00; uint64_t field08; uint64_t field10; uint64_t field18;
    uint64_t field20; uint64_t field28; uint64_t field30; uint64_t field38;
    uint64_t field40; uint64_t field48; uint64_t field50; uint64_t field58;
    uint64_t field60;
    BSPointerHandle<Actor> hAttacker;
    BSPointerHandle<Actor> hTarget;
    uint64_t field70; uint64_t field78; uint64_t field80; uint64_t field88;
    uint64_t field90; uint64_t field98; uint64_t fielda0; uint64_t fielda8;
    uint64_t fieldb0; uint64_t fieldb8; uint64_t fieldc0; uint64_t fieldc8;
    uint64_t fieldd0; uint64_t fieldd8; uint64_t fielde0; uint64_t fielde8;
    uint64_t fieldf0; uint64_t fieldf8; uint64_t field100; uint64_t field108;
    uint64_t field110; uint64_t field118; uint64_t field120; uint64_t field128;
    uint64_t field130; uint64_t field138; uint64_t field140; uint64_t field148;
    uint64_t field150; uint64_t field158; uint64_t field160; uint64_t field168;
    uint64_t field170;
    Actor* pAttacker;
    Actor* pTarget;
};

class CombatBehaviorController
{
public:
    uint64_t field00; uint64_t field08; uint64_t field10; uint64_t field18;
    uint64_t field20; uint64_t field28; uint64_t field30; uint64_t field38;
    uint64_t field40; uint64_t field48; uint64_t field50; uint64_t field58;
    uint64_t field60;
    CombatController* pCombatController;
};

class CombatBehaviorThread
{
public:
    uint64_t field00; uint64_t field08; uint64_t field10; uint64_t field18;
    uint64_t field20; uint64_t field28; uint64_t field30; uint64_t field38;
    uint64_t field40; uint64_t field48; uint64_t field50; uint64_t field58;
    uint64_t field60; uint64_t field68; uint64_t field70; uint64_t field78;
    uint64_t field80; uint64_t field88; uint64_t field90; uint64_t field98;
    uint64_t fielda0; uint64_t fielda8; uint64_t fieldb0; uint64_t fieldb8;
    uint64_t fieldc0; uint64_t fieldc8; uint64_t fieldd0; uint64_t fieldd8;
    uint64_t fielde0; uint64_t fielde8; uint64_t fieldf0; uint64_t fieldf8;
    uint64_t field100; uint64_t field108; uint64_t field110; uint64_t field118;
    uint64_t field120; uint64_t field128; uint64_t field130; uint64_t field138;
    uint64_t field140; uint64_t field148; uint64_t field150;
    CombatBehaviorController* pController;
};

extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

extern SettingT<GameSettingCollection> fCombatAcquireObjectTargetDistanceCheck;

class CombatUtilities
{
public:
    static float CalculateDistanceSquared(const TESObjectREFR* apRef1, const TESObjectREFR* apRef2);
};

class BGSObjectInstance
{
public:
    void* pObject;
    void* spExtra;
};

class CombatAcquireObject
{
public:
    bool IsValid() const;
    BSPointerHandle<TESObjectREFR> GetRef() const { return hRef; }

    BSPointerHandle<TESObjectREFR> hRef;
    BGSObjectInstance Object;
    float fRadius;
    NiPoint3 Location;
    float fAngle;
};

class CombatPath;

template <class T>
class CombatBehaviorContext
{
};

class CombatBehaviorContextAcquireObject : public CombatBehaviorContext<CombatBehaviorContextAcquireObject>
{
protected:
    bool CheckObject(const CombatAcquireObject& arObject) const;

    CombatAcquireObject Object;
    CombatAcquireObject SecondaryObject;
    NiPointer<CombatPath> spPath;
};

// src: PC_PDB_2019 0x1410cd0b0
bool CombatBehaviorContextAcquireObject::CheckObject(const CombatAcquireObject& arObject) const
{
    BSScopedHandleRef<TESObjectREFR> spref(LookupRefByHandle(arObject.GetRef()));
    if (arObject.fRadius < 0.0f)
        return true;
    if (arObject.IsValid()) {
        float fDistance = fCombatAcquireObjectTargetDistanceCheck.uValue.f;
        Actor* pTarget = DAT_146a8c8f0->pController->pCombatController->GetTarget().GetPointer();
        if (CombatUtilities::CalculateDistanceSquared(spref, pTarget) > fDistance * fDistance)
            return true;
        return false;
    }
    return false;
}
}   // namespace f4m_1410cd0b0

// @f4 0x1410cd780
namespace f4m_1410cd780 {
class HandleManager;

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteSelf();  // name is a guess

    void IncRefCount() { _InterlockedIncrement((long*)&uiRefCount); }
    long DecRefCount()
    {
        long lCount = _InterlockedDecrement((long*)&uiRefCount);
        if (lCount == 0)
            DeleteSelf();
        return lCount;
    }

    unsigned int uiRefCount;  // +08 (name is a guess)
};

class BSHandleRefObject : public NiRefObject
{
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement((long*)&uiRefCount) & 0x3FF) == 0)
            DeleteSelf();
    }
};

// Only the members this function needs. No virtual function of TESForm is called here.
struct TESFileContainer
{
    class TESFileArray* pFiles; // inferred from TESForm source-file access
};

// Value names reasoned: the furniture and terminal form types.
enum ENUM_FORM_ID
{
    FORM_TYPE_FURNITURE = 0x2A,
    FORM_TYPE_TERMINAL = 0x37
};

class TESForm
{
public:
    virtual ~TESForm();

    TESFileContainer SourceFiles;               // +08
    unsigned int iFormFlags;          // +10
    unsigned int iFormID;             // +14
    unsigned short sInGameFormFlags; // +18
    unsigned char cFormType;          // +1A

    ENUM_FORM_ID GetFormType() const { return (ENUM_FORM_ID)cFormType; }
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {};
class Actor : public TESObjectREFR
{
public:
    bool ReserveFurniture(TESObjectREFR* apFurniture);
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
    NiPointer& operator=(const NiPointer& arPointer)
    {
        if (m_pObject != arPointer.m_pObject)
        {
            T* pOld = m_pObject;
            T* pNew = arPointer.m_pObject;
            if (pNew)
                pNew->IncRefCount();
            m_pObject = pNew;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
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

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
};

// The heap block of a BSTArray that keeps up to N bytes of elements inside the array object.
// Layout: capacity at +0, its top bit set while the elements use the local buffer at +8.
template <unsigned int N>
class BSTSmallArrayHeapAllocator {
public:
    void* QBuffer() { return (uiCapacity & 0x80000000) ? kData.cLocalBuffer : kData.pHeapBuffer; }

    uint32_t uiCapacity;
    union Data {
        void* pHeapBuffer;
        char cLocalBuffer[N];  // the real local element buffer of BSTSmallArray
    } kData;
};

template <class T, int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> > {
public:
    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }
};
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
class CombatBehaviorTree;
class CombatEventSource
{
    BSTHashMap<unsigned, BSTSmallArray<CombatDelegateBase, 2>*> Map;  // +00
    BSSpinLock Lock;                                                   // +30
    unsigned int uiRegisteredEvents;                                   // +38
    unsigned int uiModifiedCount;                                      // +3C
};

enum COMBAT_STANCE : int;
// A countdown measured on the AI clock (member names are guesses).
class AITimer
{
public:
    float fStartTime;  // +00
    float fDuration;   // +04
};

class CombatController : public CombatEventSource
{
public:
    CombatHandlePtrProxy<Actor> GetAttacker() const
    {
        return CombatHandlePtrProxy<Actor>(spCachedAttacker, hAttacker);
    }

    class CombatGroup* pCombatGroup;
    class CombatState* pCombatState;
    class CombatInventory* pCombatInventory;
    class CombatBlackboard* pCombatBlackboard;
    class CombatBehaviorController* pBehaviorController;
    BSPointerHandle<Actor> hAttacker;
    BSPointerHandle<Actor> hTarget;
    BSPointerHandle<Actor> hLastTarget;
    COMBAT_STANCE eCurrentStance;
    COMBAT_STANCE eDesiredStance;
    class TESCombatStyle* pCurrentCombatStyle;
    AITimer UpdateTimer;
    float fLowMovementDelta;
    BSTArray<class CombatAimController*> AimControllerArray;
    class CombatAimController* pActiveAimController;
    class CombatAimController* pCurrentAimController;
    BSTArray<class CombatViewController*> ViewControllerArray;
    class CombatViewController* pActiveViewController;
    BSTArray<NiPointer<class CombatArea>> CombatAreaArray;
    class CombatArea* pActiveCombatArea;
    BSTArray<class CombatTargetSelector*> TargetSelectorArray;
    NiPointer<class CombatTargetSelector> spDefaultTargetSelector;
    class CombatTargetSelector* pActiveTargetSelector;
    BSTArray<NiPointer<class CombatObject>> CombatObjectArray;
    BSTHashMap<BSFixedString, const CombatBehaviorTree*> BehaviorTreeMap;
    unsigned int uiCacheCount;
    NiPointer<Actor> spCachedAttacker;
};

class CombatBehaviorThread;
class CombatBehaviorController
{
public:
    BSTHashMap<BSFixedString, class CombatBehaviorResource*> ResourceMap;
    BSTArray<CombatBehaviorThread*> ThreadArray;
    BSTArray<CombatBehaviorThread*> CurrentThreadStack;
    CombatBehaviorThread* pDefaultThread;
    CombatController* pCombatController;
};

class CombatBehaviorStack
{
public:
    char* pBuffer;  // name inferred
    unsigned uiCapacity;  // name inferred from buffer growth
    unsigned uiUsed;  // name inferred from stack allocation
};

template <class T, class U>
struct BSTTuple
{
    T first;
    U second;
};

template <class T>
class CombatFlagsT
{
public:
    CombatFlagsT(T aFlags) : Flags(aFlags) {}

    T Flags;  // src: PC_PDB_2019 (CombatFlagsT<__int64>)
};

class CombatBehaviorThread
{
public:
    struct ObjectPtr
    {
        template <class T>
        T* QObject() const
        {
            return reinterpret_cast<T*>(pThread->Stack.pBuffer + pThread->StackFrameArray[uiStackPosition].second);
        }

        CombatBehaviorThread* pThread;  // name inferred
        unsigned int uiStackPosition;   // name inferred
    };
    enum STATUS : int;
    enum STATE : int;
    CombatBehaviorStack Stack;
    BSTSmallArray<BSTTuple<const class CombatBehaviorTreeNode*, unsigned>, 16> StackFrameArray;
    unsigned uiStackPosition;
    ObjectPtr ContextPtr;
    const CombatBehaviorTreeNode* pCurrentNode;
    const CombatBehaviorTreeNode* pPreviousNode;
    STATUS eStatus;
    STATE eState;
    CombatFlagsT<int> Flags;
    unsigned uiThreadID;
    CombatBehaviorController* pController;

    void SetFailed(bool abFailed);
    void Ascend();
};

extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;


class BGSSaveGameBuffer;
class BGSLoadGameBuffer;
class NiPoint3;

class CombatObjectBase : public NiRefObject
{
public:
    virtual unsigned int UnknownVirtual10() const = 0;  // placeholder: not used here
};

class CombatObject : public CombatObjectBase
{
public:
    virtual void SaveGame(BGSSaveGameBuffer* apBuffer) const = 0;
    virtual void LoadGame(BGSLoadGameBuffer* apBuffer) = 0;
};

class CombatPath : public CombatObject
{
public:
    virtual void SaveGame(BGSSaveGameBuffer* apBuffer) const;
    virtual void LoadGame(BGSLoadGameBuffer* apBuffer);
    virtual void Update();
    virtual void Queue();
    virtual void Start();
    virtual void UnknownVirtual40();  // placeholder: not used here
    virtual void UnknownVirtual48();  // placeholder: not used here
    virtual bool GetPathDistance(float& afDistance) const;
    virtual bool CheckFinalPathSegment() const;
    virtual bool CalculatePathLocation(float afDistance, NiPoint3& arLocation) const;
    virtual void UnknownVirtual68();  // placeholder: not used here
    virtual void UnknownVirtual70();  // placeholder: not used here
    virtual void SetAccelerationDecelerationMult(float afAcceleration, float afDeceleration);
    virtual void UnknownVirtual80();  // placeholder: not used here

    unsigned int uiUnknown10;  // not used here
    unsigned int eResult;      // +0x14 name is a guess
    unsigned int eState;       // +0x18 name is a guess
};

class CombatPathUtilities
{
public:
    static unsigned int GetGoalIndex(const CombatPath* apPath);
};


class TBO_InstanceData;

class BGSObjectInstance
{
public:
    BGSObjectInstance& operator=(const BGSObjectInstance& arOther);

    TESForm* pObject;            // +0x00
    TBO_InstanceData* spInstanceData;  // +0x08 BSTSmartPointer<TBO_InstanceData>
};

// Only the layout is known; the member names are guesses.
class CombatAcquireObject
{
public:
    BSPointerHandle<TESObjectREFR> hObject;  // +0x00 the reference to pick up
    BGSObjectInstance Object;                // +0x08
    float fUnknown18;                        // +0x18 added to the path radius, meaning unknown
    float fUnknown1C;                        // meaning unknown
    float fUnknown20;                        // meaning unknown
    float fUnknown24;                        // meaning unknown
    float fUnknown28;                        // meaning unknown
};

class CombatBehaviorAction
{
};

template <class Context, class Action>
class CombatBehaviorContextChild
{
};

template <class Context>
class CombatBehaviorContextAction : public CombatBehaviorContextChild<Context, CombatBehaviorAction>
{
};

class CombatBehaviorContextAcquireObject
{
public:
    CombatAcquireObject Object;           // +0x00 names are guesses
    CombatAcquireObject SecondaryObject;  // +0x30
    NiPointer<CombatPath> spPath;         // +0x60
};


class CombatBehaviorFindObject : public CombatBehaviorContextAction<CombatBehaviorContextAcquireObject>
{
public:
    class ObjectData
    {
    public:
        CombatAcquireObject Object;           // names are guesses
        CombatAcquireObject SecondaryObject;
        float fScore;
    };

    void Update();

    BSTArray<ObjectData, BSTArrayHeapAllocator> ObjectArray;  // +0x00
    NiPointer<CombatPath> spPath;                             // +0x18
};

// src: PC_PDB_2019 0x1410cd780
void CombatBehaviorFindObject::Update()
{
    spPath->Update();
    if (spPath->eState != 1 && spPath->eState != 7)
        return;

    unsigned int eResult = spPath->eResult;
    bool bKeepWaiting = eResult == 1 || eResult == 3 || eResult == 7 || eResult == 9;
    if (bKeepWaiting)
        return;

    if (eResult == 6)
    {
        CombatBehaviorThread* pThread = DAT_146a8c8f0;
        pThread->SetFailed(true);
        pThread->Ascend();
        return;
    }

    const ObjectData& Data = static_cast<ObjectData*>(ObjectArray.data)[CombatPathUtilities::GetGoalIndex(spPath)];
    CombatBehaviorContextAcquireObject* pContext = DAT_146a8c8f0->ContextPtr.QObject<CombatBehaviorContextAcquireObject>();
    pContext->Object = Data.Object;
    pContext->SecondaryObject = Data.SecondaryObject;

    TESForm* pForm = pContext->Object.Object.pObject;
    if (pForm)
    {
        switch (pForm->GetFormType())
        {
        case FORM_TYPE_FURNITURE:
        case FORM_TYPE_TERMINAL:
        {
            CombatHandlePtr<Actor> spattacker(DAT_146a8c8f0->pController->pCombatController->GetAttacker());
            NiPointer<TESObjectREFR> spfurniture;
            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(BSPointerHandle<TESObjectREFR>(Data.Object.hObject), spfurniture);
            if (spfurniture && spattacker.pPointer->ReserveFurniture(spfurniture))
            {
                DAT_146a8c8f0->Ascend();
            }
            else
            {
                CombatBehaviorThread* pThread = DAT_146a8c8f0;
                pThread->SetFailed(true);
                pThread->Ascend();
            }
            return;
        }
        }
    }

    pContext->spPath = spPath;
    DAT_146a8c8f0->Ascend();
}
}   // namespace f4m_1410cd780

// @f4 0x1410cde50
namespace f4m_1410cde50 {
class BGSKeyword;
class TBO_InstanceData;
class TESRace;

class CombatBehaviorFindObject {
public:
    class SearchData {
    public:
        class CombatController* pCombatController;
        Actor* pAttacker;
    };
    void FindFurniture(const SearchData& arSearchData);
};

struct CombatTargetObservation { unsigned char beforeLastSeen[0x48]; AITimeStamp lastSeen; };
struct CombatObservationState { unsigned char beforeObservation[0x48]; CombatTargetObservation* observation; };
struct CombatThreadController { unsigned char beforeState[0x68]; CombatObservationState* state; };
struct CombatThreadContext { unsigned char beforeController[0x158]; CombatThreadController* controller; };

struct FurnitureHandleTable { unsigned char fields[0x28]; };
struct FurnitureSearchCollection {
    BSReadWriteLock lock;
    unsigned char beforeTable[8];
    FurnitureHandleTable table;
};
struct FurnitureRegistry {
    unsigned char beforeCollection[0x188];
    FurnitureSearchCollection collection;
};

struct FurnitureSearch {
    const CombatBehaviorFindObject::SearchData& searchData;
    const bool& findPowerArmor;
    CombatBehaviorFindObject* behavior;
    const bool& targetSeenRecently;
};
struct VisitReferenceHandle_1410d4980 {
    const FurnitureSearch& search;
};
struct KeywordMethods {
    void* preceding[1];
    bool (*HasKeyword)(const IKeywordFormBase*,const BGSKeyword*,const TBO_InstanceData*);
};
struct FurnitureReadGuard {
    BSReadWriteLock* lock;
    explicit FurnitureReadGuard(BSReadWriteLock& value);
    ~FurnitureReadGuard();
};

extern __declspec(thread) CombatThreadContext* DAT_146a8c8f0;
extern const float DAT_143724b78;
extern float DAT_145ac7a08;
extern BGSKeyword* DAT_1459dc220;
extern FurnitureRegistry* DAT_1459d64c8;
TESRace* FUN_140099c60(const ExtraDataList*);
TBO_InstanceData* FUN_14008a430(const ExtraDataList*);
void FUN_141b10930(BSReadWriteLock*);
void FUN_141b10bf0(BSReadWriteLock*);
void FUN_1410d4980(const FurnitureHandleTable&, const VisitReferenceHandle_1410d4980&);

inline FurnitureReadGuard::FurnitureReadGuard(BSReadWriteLock& value) : lock(&value)
{
    FUN_141b10930(lock);
}
inline FurnitureReadGuard::~FurnitureReadGuard()
{
    if (lock) FUN_141b10bf0(lock);
}

static inline float TimeSince(AITimeStamp time) { return DAT_145ac7a08-time.fTimeStamp; }

static inline const ExtraDataList& GetExtraList(const Actor& actor) { return *actor.spExtraList.pPtr; }

// src: PC_PDB_2019 0x1410cde50
void CombatBehaviorFindObject::FindFurniture(const SearchData& arSearchData)
{
    if (!FUN_140099c60(&GetExtraList(*arSearchData.pAttacker))) {
        const AITimeStamp lastSeen = DAT_146a8c8f0->controller->state->observation->lastSeen;
        const bool btargetSeenRecently = DAT_143724b78 > TimeSince(lastSeen);
        const TBO_InstanceData* instanceData = FUN_14008a430(&GetExtraList(*arSearchData.pAttacker));
        const IKeywordFormBase& keywords = *reinterpret_cast<const IKeywordFormBase*>(
            reinterpret_cast<const char*>(arSearchData.pAttacker) + 0x50);
        const bool bfindPowerArmor = !(*reinterpret_cast<const KeywordMethods* const*>(&keywords))->HasKeyword(
            &keywords,DAT_1459dc220,instanceData);
        const FurnitureSearch search = {arSearchData, bfindPowerArmor, this, btargetSeenRecently};
        FurnitureSearchCollection& collection = DAT_1459d64c8->collection;
        FurnitureReadGuard guard(collection.lock);
        const VisitReferenceHandle_1410d4980 visit = {search};
        FUN_1410d4980(collection.table, visit);
    }
}
}   // namespace f4m_1410cde50
