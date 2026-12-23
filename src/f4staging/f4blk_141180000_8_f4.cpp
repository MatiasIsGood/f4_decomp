// src/f4staging/f4blk_141180000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiRefObject.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSHandleRefObject.h"
#include "TESForm.h"
#include "TESObjectREFR.h"
#include "Actor.h"
#include "AITimer.h"
#include "AITimeStamp.h"
#include "BSPointerHandle.h"
#include "BSUntypedPointerHandle_21_5.h"

// @f4 0x141188770
namespace f4m_141188770 {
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
struct CombatFlagsT
{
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

class BGSEquipIndex
{
public:
    BGSEquipIndex(const BGSEquipIndex& aIndex) : uiIndex(aIndex.uiIndex) {}
    unsigned uiIndex;  // name inferred
};

class ActionInput
{
public:
    struct Data
    {
        Data(BGSEquipIndex aIndex) : uiEquipIndex(aIndex.uiIndex) {}
        unsigned uiEquipIndex;  // name inferred
    };
};

class CombatAnimation
{
public:
    enum ANIM { kDrawBow = 9 };  // name inferred
    static bool Execute(Actor*, ANIM, ActionInput::Data);
};

template <class T> class CombatBehaviorContext {};
class CombatBehaviorContextBow : public CombatBehaviorContext<CombatBehaviorContextBow>
{
public:
    NiPointer<class CombatProjectileAimController> spAimController;
    BGSEquipIndex EquipIndex;
    bool DrawBow();
};

// src: PC_PDB_2019 0x141188770
bool CombatBehaviorContextBow::DrawBow()
{
    CombatHandlePtr<Actor> spattacker(DAT_146a8c8f0->pController->pCombatController->GetAttacker());
    return CombatAnimation::Execute(spattacker.pPointer, CombatAnimation::kDrawBow, ActionInput::Data(EquipIndex));
}
}   // namespace f4m_141188770

// @f4 0x141188c90
namespace f4m_141188c90 {
class HandleManager;
class CombatBehaviorThread;
class CombatBehaviorController;
class CombatState;
class CombatProjectileAimController;

class BGSEquipIndex
{
public:
    unsigned int uiIndex;
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer() { Release(m_pObject); }

    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject)
        {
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
    T* getPtr() const { return m_pObject; }

protected:
    void Release(T* apObject)
    {
        if (apObject)
            apObject->DecRefCount();
    }

    T* m_pObject;
};

struct BSHandleEntry1188c90
{
    unsigned int uiFlags;
    BSHandleRefObject* pObject;
};

extern BSHandleEntry1188c90 DAT_1438cd030[];

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // @f4-second-body 0x140023870
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arSmartPointerOut)
    {
        unsigned int uiBits = arHandle.iBits;
        if (uiBits)
        {
            unsigned int uiIndex = uiBits & 0x1fffff;
            unsigned int uiAge = uiBits & 0x3e00000;
            BSHandleEntry1188c90& rEntry = DAT_1438cd030[uiIndex];
            arSmartPointerOut = static_cast<T*>(rEntry.pObject);
            unsigned int uiFlags = rEntry.uiFlags;
            if ((uiFlags & 0x04000000) == 0
                || (uiFlags & 0x3e00000) != uiAge
                || (arSmartPointerOut->m_uiRefCount >> 11) != uiIndex)
            {
                arSmartPointerOut = 0;
            }
        }
        else
        {
            arSmartPointerOut = 0;
        }
        return arSmartPointerOut.getPtr() != 0;
    }
};

extern const BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > DAT_1438cce04;

template <class T>
class CombatHandlePtrProxy
{
public:
    CombatHandlePtrProxy(const NiPointer<T>& apObject, BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > ahObject)
        : pObject(apObject)
    {
        hObject.iBits = (apObject ? DAT_1438cce04 : ahObject).iBits;
    }

    T* pObject;
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > hObject;
};

template <class T>
class CombatHandlePtr
{
public:
    CombatHandlePtr(const CombatHandlePtrProxy<T>& arProxy) : spObject()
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

class CombatState
{
public:
    bool CheckTargetEngaged() const;
};

class CombatProjectileAimController : public NiRefObject
{
public:
    bool CheckRange();
};

class CombatController
{
public:
    CombatHandlePtrProxy<Actor> GetAttacker() const { return CombatHandlePtrProxy<Actor>(spCachedAttacker, hAttacker); }
    CombatHandlePtrProxy<Actor> GetTarget() const { return CombatHandlePtrProxy<Actor>(spCachedTarget, hTarget); }
    CombatState* GetState() const { return pCombatState; }

    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    void* pCombatGroup;
    CombatState* pCombatState;
    void* pCombatInventory;
    void* pCombatBlackboard;
    CombatBehaviorController* pBehaviorController;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hAttacker;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hTarget;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hLastTarget;
    unsigned int eCurrentStance;
    unsigned int eDesiredStance;
    unsigned int unk07c;
    void* pCurrentCombatStyle;
    AITimer UpdateTimer;
    float fLowMovementDelta;
    unsigned int unk094;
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
    unsigned int uiCacheCount;
    unsigned int unk174;
    NiPointer<Actor> spCachedAttacker;
    NiPointer<Actor> spCachedTarget;
};

class CombatBehaviorController
{
public:
    CombatController* GetCombatController() const { return pCombatController; }

    uint64_t unk00;
    uint64_t unk08;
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
    CombatController* pCombatController;
};

class CombatBehaviorThread
{
public:
    struct StackFrame
    {
        void* pNode;
        uint32_t uiContextOffset;
        uint32_t unk0C;
    };

    StackFrame* QStackFrames()
    {
        if (bLocalFrames)
            return aLocalFrames;
        return pHeapFrames;
    }

    void* pBuffer;
    uint32_t uiCapacity;
    uint32_t uiTop;
    uint32_t uiFrameCapacity : 31;
    uint32_t bLocalFrames : 1;
    uint32_t unk014;
    union
    {
        StackFrame aLocalFrames[16];
        StackFrame* pHeapFrames;
    };
    uint32_t uiDepth;
    uint32_t unk11C;
    uint32_t uiSavedIndex;
    uint32_t unk124;
    CombatBehaviorThread* pContextThread;
    uint32_t uiContextIndex;
    uint32_t unk134;
    void* pCurrentNode;
    void* pPreviousNode;
    uint32_t eStatus;
    uint32_t eState;
    uint32_t uiFlags;
    uint32_t uiThreadID;
    CombatBehaviorController* pController;

    void Ascend();
    void SetFailed(bool abFailed);
    void Fail()
    {
        SetFailed(true);
        Ascend();
    }
};

extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

extern "C" bool FUN_140e00f60(const Actor* apActor, BGSEquipIndex aEquipIndex);

class CombatBehaviorContextBow
{
public:
    NiPointer<CombatProjectileAimController> spAimController;
    BGSEquipIndex EquipIndex;

    bool DrawBow();
};

template <class T>
class CombatBehaviorContextAction
{
public:
    T* GetContext() const
    {
        CombatBehaviorThread* pCurThread = DAT_146a8c8f0;
        CombatBehaviorThread* pCtxThread = pCurThread->pContextThread;
        uint32_t uiOffset = pCtxThread->QStackFrames()[pCurThread->uiContextIndex].uiContextOffset;
        return reinterpret_cast<T*>(static_cast<char*>(pCtxThread->pBuffer) + uiOffset);
    }
};

class CombatBehaviorBowAttack : public CombatBehaviorContextAction<CombatBehaviorContextBow>
{
public:
    AITimer HoldBowTimer;
    AITimeStamp BowDrawnTimeStamp;

    void Enter();
};

// src: PC_PDB_2019 0x141188c90
void CombatBehaviorBowAttack::Enter()
{
    CombatHandlePtr<Actor> spattacker = DAT_146a8c8f0->pController->GetCombatController()->GetAttacker();
    CombatHandlePtr<Actor> sptarget = DAT_146a8c8f0->pController->GetCombatController()->GetTarget();
    CombatBehaviorContextBow* pContext = GetContext();

    // Q14: split the CanRangedAttack call across identical arms so the register allocator
    // ranks spattacker above pContext before post-RA tail-merging collapses the branch away
    BGSEquipIndex equipIndex = pContext->EquipIndex;
    bool bCanRanged;
    if (equipIndex.uiIndex != 0)
        bCanRanged = FUN_140e00f60(spattacker, equipIndex);
    else
        bCanRanged = FUN_140e00f60(spattacker, equipIndex);

    if (!bCanRanged
        || !DAT_146a8c8f0->pController->GetCombatController()->GetState()->CheckTargetEngaged()
        || (pContext->spAimController && !pContext->spAimController->CheckRange())
        || !pContext->DrawBow())
    {
        DAT_146a8c8f0->Fail();
    }
}
}   // namespace f4m_141188c90
