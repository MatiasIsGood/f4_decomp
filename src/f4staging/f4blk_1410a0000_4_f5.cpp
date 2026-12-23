// src/f4staging/f4blk_1410a0000_4_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include <intrin.h>

// @f4 0x1410a41b0
namespace f4m_1410a41b0 {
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

// The other bases of TESObjectREFR are not used here.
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

    BSUntypedPointerHandle() : uiHandle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& ahHandle) : uiHandle(ahHandle.uiHandle) {}

    unsigned int uiHandle;  // guess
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
    // Inline in the engine header; the game keeps out-of-line copies of both forms.
    static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& arspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        unsigned int uiHandle = ahHandle.uiHandle;
        if (uiHandle)
        {
            unsigned int uiIndex = uiHandle & Handle::INDEX_MASK;
            unsigned int uiAge = uiHandle & Handle::AGE_MASK;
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

    // This form also clears the handle when the object is gone.
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& arspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        unsigned int uiHandle = ahHandle.uiHandle;
        if (uiHandle)
        {
            unsigned int uiIndex = uiHandle & Handle::INDEX_MASK;
            unsigned int uiAge = uiHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = DAT_1438cd030[uiIndex];
            arspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.iBits & Handle::IN_USE_BIT) || (rEntry.iBits & Handle::AGE_MASK) != uiAge
                || (arspObject->uiRefCount >> 11) != uiIndex)
            {
                ahHandle.uiHandle = 0;
                arspObject = 0;
            }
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

// Holds the object of a CombatHandlePtrProxy alive while it is used (the member names are guesses).
template <class T>
class CombatHandlePtr
{
public:
    CombatHandlePtr(const CombatHandlePtrProxy<T>& arProxy)
    {
        if (arProxy.hHandle.uiHandle)
        {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arProxy.hHandle, spPointer);
            pPointer = spPointer;
        }
        else
        {
            pPointer = arProxy.pPointer;
        }
    }

    explicit CombatHandlePtr(BSPointerHandle<T> ahHandle)
    {
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(ahHandle, spPointer);
        pPointer = spPointer;
    }

    NiPointer<T> spPointer;  // +00
    T* pPointer;             // +08
};

// Only the members this function needs.
class CombatController
{
public:
    uint64_t uiUnknown00;  // CombatEventSource base, not used here
    uint64_t uiUnknown08;  // not used here
    uint64_t uiUnknown10;  // not used here
    uint64_t uiUnknown18;  // not used here
    uint64_t uiUnknown20;  // not used here
    uint64_t uiUnknown28;  // not used here
    uint64_t uiUnknown30;  // not used here
    uint64_t uiUnknown38;  // not used here
    uint64_t uiUnknown40;  // pCombatGroup, not used here
    uint64_t uiUnknown48;  // pCombatState, not used here
    uint64_t uiUnknown50;  // pCombatInventory, not used here
    uint64_t uiUnknown58;  // pCombatBlackboard, not used here
    uint64_t uiUnknown60;  // pBehaviorController, not used here
    BSPointerHandle<Actor> hAttacker;  // +0x68
    BSPointerHandle<Actor> hTarget;    // +0x6C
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
    unsigned int uiCacheCount;           // +0x170
    NiPointer<Actor> spCachedAttacker;   // +0x178
    NiPointer<Actor> spCachedTarget;     // +0x180
};

extern float DAT_145ac7a08;  // current AI time

// AI timer: start time and duration (field names inferred).
class AITimer
{
public:
    float fStartTime;  // name inferred
    float fDuration;   // name inferred

    bool IsExpired() const { return DAT_145ac7a08 - fStartTime >= fDuration; }

    void Start(float afDuration)
    {
        fStartTime = DAT_145ac7a08;
        fDuration = afDuration;
    }
};

namespace BSRandom
{
    float Float0To1();
}

// Only the members this function needs.
class CombatTargetSelector : public NiRefObject
{
public:
    static bool IsValidTarget(Actor* apAttacker, Actor* apTarget);  // parameter names are guesses

    CombatController* pCombatController;  // +0x10
    BSPointerHandle<Actor> hTarget;       // +0x18 the selected target (name is a guess)
    unsigned int uiUnknown1C;             // +0x1C meaning unknown
    unsigned int uiUnknown20;             // meaning unknown
};

class CombatTargetSelectorRandom : public CombatTargetSelector
{
public:
    virtual BSPointerHandle<Actor> SelectTarget();

private:
    BSPointerHandle<Actor> PickRandomTarget() const;

public:
    AITimer UpdateTimer;  // +0x28
    float Chance;         // +0x30
    float Interval;       // +0x34
};

// src: PC_PDB_2019 0x1410a41b0
BSPointerHandle<Actor> CombatTargetSelectorRandom::SelectTarget()
{
    if (!hTarget.uiHandle || UpdateTimer.IsExpired())
    {
        CombatHandlePtr<Actor> spattacker(
            CombatHandlePtrProxy<Actor>(pCombatController->spCachedAttacker, pCombatController->hAttacker));
        CombatHandlePtr<Actor> sptarget(hTarget);
        if (!IsValidTarget(spattacker.pPointer, sptarget.pPointer) || BSRandom::Float0To1() < Chance)
            hTarget = PickRandomTarget();
        UpdateTimer.Start(Interval);
    }
    return hTarget;
}
}   // namespace f4m_1410a41b0
