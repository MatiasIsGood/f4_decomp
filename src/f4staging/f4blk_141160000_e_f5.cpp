// src/f4staging/f4blk_141160000_e_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <intrin.h>
#include <math.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x14116e810
namespace f4m_14116e810 {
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

    unsigned int uiRefCount;  // +08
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

// Only the members this function needs. No virtual function of TESForm is called here.
struct TESFileContainer
{
    class TESFileArray* pFiles; // inferred from TESForm source-file access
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
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {};
class Actor : public TESObjectREFR {};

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
    CombatHandlePtrProxy(T* apPointer, BSPointerHandle<T> ahHandle) : pPointer(apPointer), hHandle(apPointer ? DAT_1438cce04 : ahHandle) {}

    operator T*() const;  // game copy: 0x14088bb10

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
inline CombatHandlePtrProxy<T>::operator T*() const
{
    return CombatHandlePtr<T>(*this).pPointer;
}

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {};

// The heap block of a BSTArray that keeps up to N bytes of elements inside the array object.
// Layout: capacity at +0, its top bit set while the elements use the local buffer at +8.
template <unsigned int N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t uiCapacity;
    union Data {
        void* pHeapBuffer;
        char cLocalBuffer[N];
    } kData;
};

template <class T, int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> > {};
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
    BSTHashMap<unsigned, BSTSmallArray<CombatDelegateBase, 2>*> delegates; // name inferred
    BSSpinLock lock;
    uint64_t uiUnknown38; // meaning unknown
};

enum COMBAT_STANCE : int;
struct AITimer
{
    float fStartTime, fDuration; // names inferred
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
        CombatBehaviorThread* pThread;  // name inferred
        size_t uiStackPosition;         // name inferred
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
};

extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

class BGSSaveGameBuffer;
class BGSLoadGameBuffer;

// Pathing request types (layouts from the PC_PDB_2019 types in other packs; only the members up to the goal).
class BSNavmeshInfo;
class BSPathingCell;
class BSPathingLocation
{
public:
    NiPoint3 Location;
    const BSNavmeshInfo* pNavMesh;
    const BSTArray<const BSNavmeshInfo*>* pNavMeshes;
    BSPathingCell* spCell;  // BSTSmartPointer<BSPathingCell>
    unsigned short usTriangle;
    unsigned char uiFlags;
    unsigned char uiClientData;
};

class BSPathingStart
{
public:
    BSPathingLocation Location;
    uint64_t uiUnknown30;  // meaning unknown
};

class BSPathingGoal
{
public:
    NiPoint3 PointToFace;
    float fAngle;
    BSPathingLocation Location;
    uint64_t uiUnknown40;  // meaning unknown
    uint64_t uiUnknown48;  // meaning unknown
};

class BSIntrusiveRefCounted
{
public:
    uint32_t uiRefCount;
};

// Only the members up to the goal are declared; nothing after it is used here.
class BSPathingRequest : public BSIntrusiveRefCounted
{
public:
    virtual ~BSPathingRequest();

    BSPathingStart Start;  // +0x10
    BSPathingGoal Goal;    // +0x48
};

class CombatPathingRequest : public BSPathingRequest
{
};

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
    virtual bool GetPathDestination(BSPathingLocation& arLocation) const;
    virtual bool GetPathDistance(float& afDistance) const;
    virtual bool CheckFinalPathSegment() const;
    virtual bool CalculatePathLocation(float afDistance, NiPoint3& arLocation) const;
    virtual void UnknownVirtual68();  // placeholder: not used here
    virtual void UnknownVirtual70();  // placeholder: not used here
    virtual void SetAccelerationDecelerationMult(float afAcceleration, float afDeceleration);
    virtual void UnknownVirtual80();  // placeholder: not used here
    // Returns the pathing request of the path (name is a guess; the derived paths return their request's pointer).
    virtual CombatPathingRequest* GetPathingRequest() = 0;
};

class CombatPathUtilities
{
public:
    static CombatPath* CreatePath(Actor* apActor, const NiPoint3& arLocation, float afRadius, CombatFlagsT<__int64> aParameters);
};

class CombatBehaviorFollowPath
{
public:
    CombatBehaviorFollowPath() {}
    CombatBehaviorFollowPath(const NiPointer<CombatPath>& aspPath);

    NiPointer<CombatPath> spPath;  // name is a guess
};

class CombatBehaviorMoveToLocation : public CombatBehaviorFollowPath
{
public:
    CombatBehaviorMoveToLocation(const NiPoint3& arLocation, float afRadius);
};

// src: PC_PDB_2019 0x14116e810
CombatBehaviorMoveToLocation::CombatBehaviorMoveToLocation(const NiPoint3& arLocation, float afRadius)
{
    spPath = CombatPathUtilities::CreatePath(DAT_146a8c8f0->pController->pCombatController->GetAttacker(), arLocation,
                                             fabs(afRadius), 5);
    CombatPathingRequest* pRequest = spPath->GetPathingRequest();
    pRequest->Goal.Location.uiClientData &= ~3;
    pRequest->Goal.Location.uiClientData |= afRadius >= 0.0f ? 1 : 2;
}
}   // namespace f4m_14116e810

// @f4 0x14116e970
namespace f4m_14116e970 {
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

    unsigned int uiRefCount;  // +08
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

// Only the members this function needs. No virtual function of TESForm is called here.
struct TESFileContainer
{
    class TESFileArray* pFiles; // inferred from TESForm source-file access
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
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {};
class Actor : public TESObjectREFR {};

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
    CombatHandlePtrProxy(T* apPointer, BSPointerHandle<T> ahHandle) : pPointer(apPointer), hHandle(apPointer ? DAT_1438cce04 : ahHandle) {}

    operator T*() const;  // game copy: 0x14088bb10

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
inline CombatHandlePtrProxy<T>::operator T*() const
{
    return CombatHandlePtr<T>(*this).pPointer;
}

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {};

// The heap block of a BSTArray that keeps up to N bytes of elements inside the array object.
// Layout: capacity at +0, its top bit set while the elements use the local buffer at +8.
template <unsigned int N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t uiCapacity;
    union Data {
        void* pHeapBuffer;
        char cLocalBuffer[N];
    } kData;
};

template <class T, int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> > {};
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
    BSTHashMap<unsigned, BSTSmallArray<CombatDelegateBase, 2>*> delegates; // name inferred
    BSSpinLock lock;
    uint64_t uiUnknown38; // meaning unknown
};

enum COMBAT_STANCE : int;
struct AITimer
{
    float fStartTime, fDuration; // names inferred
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
        CombatBehaviorThread* pThread;  // name inferred
        size_t uiStackPosition;         // name inferred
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
};

extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

class BGSSaveGameBuffer;
class BGSLoadGameBuffer;

// Pathing request types (layouts from the PC_PDB_2019 types in other packs; only the members up to the goal).
class BSNavmeshInfo;
class BSPathingCell;
class BSPathingLocation
{
public:
    NiPoint3 Location;
    const BSNavmeshInfo* pNavMesh;
    const BSTArray<const BSNavmeshInfo*>* pNavMeshes;
    BSPathingCell* spCell;  // BSTSmartPointer<BSPathingCell>
    unsigned short usTriangle;
    unsigned char uiFlags;
    unsigned char uiClientData;
};

class BSPathingStart
{
public:
    BSPathingLocation Location;
    uint64_t uiUnknown30;  // meaning unknown
};

class BSPathingGoal
{
public:
    NiPoint3 PointToFace;
    float fAngle;
    BSPathingLocation Location;
    uint64_t uiUnknown40;  // meaning unknown
    uint64_t uiUnknown48;  // meaning unknown
};

class BSIntrusiveRefCounted
{
public:
    uint32_t uiRefCount;
};

// Only the members up to the goal are declared; nothing after it is used here.
class BSPathingRequest : public BSIntrusiveRefCounted
{
public:
    virtual ~BSPathingRequest();

    BSPathingStart Start;  // +0x10
    BSPathingGoal Goal;    // +0x48
};

class CombatPathingRequest : public BSPathingRequest
{
};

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
    virtual bool GetPathDestination(BSPathingLocation& arLocation) const;
    virtual bool GetPathDistance(float& afDistance) const;
    virtual bool CheckFinalPathSegment() const;
    virtual bool CalculatePathLocation(float afDistance, NiPoint3& arLocation) const;
    virtual void UnknownVirtual68();  // placeholder: not used here
    virtual void UnknownVirtual70();  // placeholder: not used here
    virtual void SetAccelerationDecelerationMult(float afAcceleration, float afDeceleration);
    virtual void UnknownVirtual80();  // placeholder: not used here
    // Returns the pathing request of the path (name is a guess; the derived paths return their request's pointer).
    virtual CombatPathingRequest* GetPathingRequest() = 0;
};

class CombatPathUtilities
{
public:
    static CombatPath* CreatePath(Actor* apActor, TESObjectREFR* apRef, float afRadius, CombatFlagsT<__int64> aParameters);
};

class CombatBehaviorFollowPath
{
public:
    CombatBehaviorFollowPath() {}
    CombatBehaviorFollowPath(const NiPointer<CombatPath>& aspPath);

    NiPointer<CombatPath> spPath;  // name is a guess
};

class CombatBehaviorMoveToReference : public CombatBehaviorFollowPath
{
public:
    CombatBehaviorMoveToReference(TESObjectREFR* apRef, float afRadius);
};

// src: PC_PDB_2019 0x14116e970
CombatBehaviorMoveToReference::CombatBehaviorMoveToReference(TESObjectREFR* apRef, float afRadius)
{
    spPath = CombatPathUtilities::CreatePath(DAT_146a8c8f0->pController->pCombatController->GetAttacker(), apRef,
                                             fabs(afRadius), 5);
    CombatPathingRequest* pRequest = spPath->GetPathingRequest();
    pRequest->Goal.Location.uiClientData &= ~3;
    pRequest->Goal.Location.uiClientData |= afRadius >= 0.0f ? 1 : 2;
}
}   // namespace f4m_14116e970
