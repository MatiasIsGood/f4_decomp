// src/f4staging/f4blk_140840000_7_f4_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSScrapArray.h"

// @f4 0x140847ef0
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_140847ef0 {
#define BSTARRAY_SPECIAL_MEMBERS

class HandleManager;

class BSFixedString
{
public:
    ~BSFixedString();

    const char* pData;  // name guessed
};

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteSelf();  // name guessed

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

// Only the members this function needs.
class TESForm
{
public:
    virtual ~TESForm();

    void* SourceFiles;                // +08
    unsigned int iFormFlags;          // +10
    unsigned int iFormID;             // +14
    unsigned short sInGameFormFlags;  // +18
    unsigned char cFormType;          // +1A
};

class Actor : public TESForm, public BSHandleRefObject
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

    unsigned int iHandle;  // name guessed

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

extern BSPointerHandle<Actor> DAT_1438cce04;  // the empty handle

// src: PC_PDB_2019 (CombatHandlePtrProxy<Actor>, 16 bytes; member names are guesses)
// An actor known either by a cached pointer or, when there is none, by its handle.
template <class T>
class CombatHandlePtrProxy
{
public:
    T* pObject;                  // +00
    BSPointerHandle<T> hObject;  // +08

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
};

// A named blackboard flag: one bit of the blackboard's flags.  src: its constructor (0x1410013b0)
class CombatBlackboardFlag
{
public:
    BSFixedString strName;  // +00 name guessed
    unsigned int uiMask;    // +08 name guessed: 1 << the bit index given to the constructor
};

// The flag this function tests; its name is not known.
extern CombatBlackboardFlag DAT_145a59418;

// Field names are guesses; only the flags are used here.
class CombatBlackboard
{
public:
    uint64_t uiUnknown00;  // meaning unknown
    uint64_t uiUnknown08;  // meaning unknown
    uint64_t uiUnknown10;  // meaning unknown
    uint64_t uiUnknown18;  // meaning unknown
    uint64_t uiUnknown20;  // meaning unknown
    uint64_t uiUnknown28;  // meaning unknown
    uint64_t uiUnknown30;  // meaning unknown
    uint64_t uiUnknown38;  // meaning unknown
    uint64_t uiUnknown40;  // meaning unknown
    unsigned int uiFlags;  // +48 name guessed

    // Name guessed (the behavior tree binds a const member of this shape).
    bool GetFlag(const CombatBlackboardFlag* apFlag) const { return (uiFlags & apFlag->uiMask) > 0; }
};

class CombatEventSource
{
public:
    uint64_t uiUnknown00;  // meaning unknown
    uint64_t uiUnknown08;  // meaning unknown
    uint64_t uiUnknown10;  // meaning unknown
    uint64_t uiUnknown18;  // meaning unknown
    uint64_t uiUnknown20;  // meaning unknown
    uint64_t uiUnknown28;  // meaning unknown
    uint64_t uiUnknown30;  // meaning unknown
    uint64_t uiUnknown38;  // meaning unknown
};

class CombatGroup;
class CombatState;
class CombatInventory;
class CombatBehaviorController;

// Only the members this function needs; names and offsets from the pdb layout.
class CombatController : public CombatEventSource
{
public:
    CombatGroup* pCombatGroup;                      // +40
    CombatState* pCombatState;                      // +48
    CombatInventory* pCombatInventory;              // +50
    CombatBlackboard* pCombatBlackboard;            // +58
    CombatBehaviorController* pBehaviorController;  // +60
    BSPointerHandle<Actor> hAttacker;               // +68
    BSPointerHandle<Actor> hTarget;                 // +6C
    BSPointerHandle<Actor> hLastTarget;             // +70
    unsigned int eCurrentStance;                    // +74
    unsigned int eDesiredStance;                    // +78
    uint64_t uiUnknown80;                           // pCurrentCombatStyle, unused here
    uint64_t uiUnknown88;                           // UpdateTimer, unused here
    uint64_t uiUnknown90;                           // fLowMovementDelta, unused here
    uint64_t uiUnknown98;                           // AimControllerArray, unused here
    uint64_t uiUnknownA0;                           // unused here
    uint64_t uiUnknownA8;                           // unused here
    uint64_t uiUnknownB0;                           // pActiveAimController, unused here
    uint64_t uiUnknownB8;                           // pCurrentAimController, unused here
    uint64_t uiUnknownC0;                           // ViewControllerArray, unused here
    uint64_t uiUnknownC8;                           // unused here
    uint64_t uiUnknownD0;                           // unused here
    uint64_t uiUnknownD8;                           // pActiveViewController, unused here
    uint64_t uiUnknownE0;                           // CombatAreaArray, unused here
    uint64_t uiUnknownE8;                           // unused here
    uint64_t uiUnknownF0;                           // unused here
    uint64_t uiUnknownF8;                           // pActiveCombatArea, unused here
    uint64_t uiUnknown100;                          // TargetSelectorArray, unused here
    uint64_t uiUnknown108;                          // unused here
    uint64_t uiUnknown110;                          // unused here
    uint64_t uiUnknown118;                          // spDefaultTargetSelector, unused here
    uint64_t uiUnknown120;                          // pActiveTargetSelector, unused here
    uint64_t uiUnknown128;                          // CombatObjectArray, unused here
    uint64_t uiUnknown130;                          // unused here
    uint64_t uiUnknown138;                          // unused here
    uint64_t uiUnknown140;                          // BehaviorTreeMap, unused here
    uint64_t uiUnknown148;                          // unused here
    uint64_t uiUnknown150;                          // unused here
    uint64_t uiUnknown158;                          // unused here
    uint64_t uiUnknown160;                          // unused here
    uint64_t uiUnknown168;                          // unused here
    unsigned int uiCacheCount;                      // +170
    NiPointer<Actor> spCachedAttacker;              // +178
};

class CombatBehaviorThread;

// Only the members this function needs; names and offsets from the pdb layout.
class CombatBehaviorController
{
public:
    uint64_t uiUnknown00;                  // ResourceMap, unused here
    uint64_t uiUnknown08;                  // unused here
    uint64_t uiUnknown10;                  // unused here
    uint64_t uiUnknown18;                  // unused here
    uint64_t uiUnknown20;                  // unused here
    uint64_t uiUnknown28;                  // unused here
    uint64_t uiUnknown30;                  // ThreadArray, unused here
    uint64_t uiUnknown38;                  // unused here
    uint64_t uiUnknown40;                  // unused here
    uint64_t uiUnknown48;                  // CurrentThreadStack, unused here
    uint64_t uiUnknown50;                  // unused here
    uint64_t uiUnknown58;                  // unused here
    CombatBehaviorThread* pDefaultThread;  // +60
    CombatController* pCombatController;   // +68
};

// Only the members this function needs; names and offsets from the pdb layout.
class CombatBehaviorThread
{
public:
    uint64_t uiUnknown00;   // Stack, unused here
    uint64_t uiUnknown08;   // unused here
    uint64_t uiUnknown10;   // StackFrameArray (a small array of 16 entries), unused here
    uint64_t uiUnknown18;   // unused here
    uint64_t uiUnknown20;   // unused here
    uint64_t uiUnknown28;   // unused here
    uint64_t uiUnknown30;   // unused here
    uint64_t uiUnknown38;   // unused here
    uint64_t uiUnknown40;   // unused here
    uint64_t uiUnknown48;   // unused here
    uint64_t uiUnknown50;   // unused here
    uint64_t uiUnknown58;   // unused here
    uint64_t uiUnknown60;   // unused here
    uint64_t uiUnknown68;   // unused here
    uint64_t uiUnknown70;   // unused here
    uint64_t uiUnknown78;   // unused here
    uint64_t uiUnknown80;   // unused here
    uint64_t uiUnknown88;   // unused here
    uint64_t uiUnknown90;   // unused here
    uint64_t uiUnknown98;   // unused here
    uint64_t uiUnknownA0;   // unused here
    uint64_t uiUnknownA8;   // unused here
    uint64_t uiUnknownB0;   // unused here
    uint64_t uiUnknownB8;   // unused here
    uint64_t uiUnknownC0;   // unused here
    uint64_t uiUnknownC8;   // unused here
    uint64_t uiUnknownD0;   // unused here
    uint64_t uiUnknownD8;   // unused here
    uint64_t uiUnknownE0;   // unused here
    uint64_t uiUnknownE8;   // unused here
    uint64_t uiUnknownF0;   // unused here
    uint64_t uiUnknownF8;   // unused here
    uint64_t uiUnknown100;  // unused here
    uint64_t uiUnknown108;  // unused here
    uint64_t uiUnknown110;  // unused here
    uint64_t uiUnknown118;  // unused here
    unsigned int uiStackPosition;  // +120
    uint64_t uiUnknown128;  // ContextPtr, unused here
    uint64_t uiUnknown130;  // unused here
    uint64_t uiUnknown138;  // pCurrentNode, unused here
    uint64_t uiUnknown140;  // pPreviousNode, unused here
    unsigned int eStatus;   // +148
    unsigned int eState;    // +14C
    unsigned int Flags;     // +150
    unsigned int uiThreadID;                // +154
    CombatBehaviorController* pController;  // +158
};

// The behavior thread that is updating on this thread (name is a guess).
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

// src: PC_PDB_2019 BGSEquipIndex
class BGSEquipIndex
{
public:
    explicit BGSEquipIndex(unsigned int auiIndex) : uiIndex(auiIndex) {}

    unsigned int uiIndex;
};

class ActionInput
{
public:
    struct Data
    {
        Data(const BGSEquipIndex& aEquipIndex) : EquipIndex(aEquipIndex) {}
        BGSEquipIndex EquipIndex;
    };

    virtual ~ActionInput();

    uint64_t uiUnknown08;  // meaning unknown
    uint64_t uiUnknown10;  // meaning unknown
    uint64_t uiUnknown18;  // meaning unknown
    uint64_t uiUnknown20;  // meaning unknown
};

class BGSActionData : public ActionInput
{
public:
    virtual ~BGSActionData() {}

    BSFixedString strAnimEvent;   // +28 name guessed
    BSFixedString strTargetEvent; // +30 name guessed
    uint64_t uiUnknown38;  // meaning unknown
    uint64_t uiUnknown40;  // meaning unknown
    uint64_t uiUnknown48;  // meaning unknown
    uint64_t uiUnknown50;  // meaning unknown
    uint64_t uiUnknown58;  // meaning unknown
};

class TESActionData : public BGSActionData
{
};

namespace AnimationSystemUtils
{
    struct UtilsClipData
    {
        ~UtilsClipData();

        const class ClipGeneratorData* pClipData;
        const class BoundAnimationData* pAnimData;
        float fPlaybackSpeed;
        float fMotionWeight;
        float fCurrentTime;
    };
}


template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        if (this->data)
        {
            T* pItems = static_cast<T*>(this->data);
            uint32_t uiCount = size;
            for (uint32_t i = 0; i < uiCount; ++i)
                pItems[i].~T();
            this->Deallocate();
            size = 0;
        }
    }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

class CombatAnimation
{
public:
    enum ANIM
    {
        kStompRoar = 25  // name guessed
    };
    enum STATE
    {
    };

    CombatAnimation(Actor* apActor, ANIM aeAnim, ActionInput::Data aData);
    bool CanExecute() const;

    TESActionData ActionData;                                     // +00
    BSScrapArray<AnimationSystemUtils::UtilsClipData> ClipData;   // +60
    STATE eState;                                                 // +80
};

template <class Sink, class Event>
class CombatBehaviorEventSink
{
};

class CombatActorHitEvent;
class CombatMeleeAttackEvent;
class CombatBehaviorContextCloseMovement
{
public:
    uint64_t uiUnknown00;  // meaning unknown
    uint64_t uiUnknown08;  // meaning unknown
};

class CombatBehaviorContextChargingMovement
    : public CombatBehaviorContextCloseMovement,
      public CombatBehaviorEventSink<CombatBehaviorContextChargingMovement, const CombatActorHitEvent>,
      public CombatBehaviorEventSink<CombatBehaviorContextChargingMovement, const CombatMeleeAttackEvent>
{
public:
    float CalcInitialStompRoarChance() const;
};

// src: PC_PDB_2019 0x140847ef0
float CombatBehaviorContextChargingMovement::CalcInitialStompRoarChance() const
{
    float fChance = 0.0f;
    CombatController* pController = DAT_146a8c8f0->pController->pCombatController;
    if (!pController->pCombatBlackboard->GetFlag(&DAT_145a59418))
    {
        CombatHandlePtr<Actor> spattacker(CombatHandlePtrProxy<Actor>(pController->spCachedAttacker, pController->hAttacker));
        CombatAnimation anim(spattacker.pObject, CombatAnimation::kStompRoar, BGSEquipIndex(1));
        if (anim.CanExecute())
            fChance = 1.0f;
    }
    return fChance;
}
}   // namespace f4m_140847ef0
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
