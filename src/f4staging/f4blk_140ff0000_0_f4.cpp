// src/f4staging/f4blk_140ff0000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSHandleRefObject.h"
#include "Actor.h"
#include "TESForm.h"
#include <intrin.h>
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x140ff0400
namespace f4m_140ff0400 {
class NiPoint3
{
public:
    NiPoint3(const NiPoint3& arPoint) : x(arPoint.x), y(arPoint.y), z(arPoint.z) {}
    NiPoint3& operator=(const NiPoint3& arPoint)
    {
        x = arPoint.x;
        y = arPoint.y;
        z = arPoint.z;
        return *this;
    }

    float x, y, z;
};

class TESWorldSpace;

// The default location (origin).
extern const NiPoint3 DAT_145c08da0;

class BGSWorldLocation
{
public:
    BGSWorldLocation() : kLocation(DAT_145c08da0), pWorldSpace(0) {}

    NiPoint3 kLocation;
    TESWorldSpace* pWorldSpace;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    BGSWorldLocation GetWorldLocation() const;
};

template <class T>
class NiPointer
{
public:
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    T* m_pObject;
};

class CombatTargetPtrProxy
{
public:
    unsigned char data[0x20];
};

class CombatTargetPtr
{
public:
    CombatTargetPtr(const CombatTargetPtrProxy& arProxy);

    NiPointer<TESObjectREFR> spRef;
    TESObjectREFR* pRef;
    Actor* pActor;
};

class CombatGroup
{
public:
    bool GetTargetLastAttackLocation(Actor* apTarget, BGSWorldLocation& arLocation, float afMaxAge) const;
};

class CombatController
{
public:
    unsigned char pad00[0x40];
    CombatGroup* pCombatGroup;
};

// The maximum age of a remembered attack location.
extern float DAT_1437223a0;

class CombatAimController
{
public:
    CombatTargetPtrProxy GetTarget() const;
    bool GetTargetLastAttackLocation(NiPoint3& arLocation) const;

    unsigned char pad00[0x10];
    CombatController* pCombatController;
};

// src: PC_PDB_2019 0x140ff0400
bool CombatAimController::GetTargetLastAttackLocation(NiPoint3& arLocation) const
{
    bool bResult = false;
    BGSWorldLocation location;
    CombatTargetPtr ptarget(GetTarget());
    if (ptarget.pRef) {
        if (ptarget.pActor) {
            CombatGroup* pGroup = pCombatController->pCombatGroup;
            if (!pGroup->GetTargetLastAttackLocation(ptarget.pActor, location, DAT_1437223a0))
                return bResult;
        } else {
            location = ptarget.pRef->GetWorldLocation();
        }
        arLocation = location.kLocation;
        bResult = true;
    }
    return bResult;
}
}   // namespace f4m_140ff0400

// @f4 0x140ff0530
namespace f4m_140ff0530 {
template <class T>
class NiPointer
{
public:
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    T* m_pObject;  // 0x00
};

template <unsigned int INDEX_BITS, unsigned int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    unsigned int m_uiHandle;  // 0x00
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

class NiPoint3
{
public:
    NiPoint3& operator=(const NiPoint3& arPoint)
    {
        x = arPoint.x;
        y = arPoint.y;
        z = arPoint.z;
        return *this;
    }

    float x;  // 0x00
    float y;  // 0x04
    float z;  // 0x08
};

extern const NiPoint3 DAT_145c08da0;
extern const float DAT_1437223b8;

class BGSWorldLocation
{
public:
    BGSWorldLocation() : kLocation(DAT_145c08da0), pUnknown10(0) {}

    NiPoint3 kLocation;  // 0x00
    void* pUnknown10;    // 0x10 meaning unknown
};

class TESForm
{
public:
    virtual ~TESForm();

    uint64_t uiUnknown08;  // 0x08 meaning unknown
    uint64_t uiUnknown10;  // 0x10 meaning unknown
    uint64_t uiUnknown18;  // 0x18 meaning unknown
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    BGSWorldLocation GetWorldLocation() const;
};

// Built by CombatAimController::GetTarget; CombatTargetPtr's constructor reads it.
class CombatTargetPtrProxy
{
public:
    void* pUnknown00;      // 0x00 meaning unknown
    uint32_t uiHandle;     // 0x08 target handle (name is a guess)
    void* pUnknown10;      // 0x10 meaning unknown
    uint32_t uiUnknown18;  // 0x18 meaning unknown
};

// Field names are guesses: the constructor sets both raw pointers from the resolved target.
class CombatTargetPtr
{
public:
    CombatTargetPtr(const CombatTargetPtrProxy& arProxy);

    NiPointer<TESObjectREFR> spTargetRef;  // 0x00
    TESObjectREFR* pTargetRef;             // 0x08
    Actor* pTargetActor;                   // 0x10
};

class CombatGroup
{
public:
    bool GetTargetLastKnownLocation(Actor* apTarget, BGSWorldLocation& arLocation, float afMaxAge) const;
};

class CombatState
{
public:
    bool GetTargetLastKnownLocation(NiPoint3& arLocation) const;
};

class CombatController
{
public:
    CombatGroup* GetCombatGroup() const { return pCombatGroup; }
    CombatState* GetCombatState() const { return pCombatState; }

    uint64_t uiUnknown00;                           // 0x00 meaning unknown
    uint64_t uiUnknown08;                           // 0x08 meaning unknown
    uint64_t uiUnknown10;                           // 0x10 meaning unknown
    uint64_t uiUnknown18;                           // 0x18 meaning unknown
    uint64_t uiUnknown20;                           // 0x20 meaning unknown
    uint64_t uiUnknown28;                           // 0x28 meaning unknown
    uint64_t uiUnknown30;                           // 0x30 meaning unknown
    uint64_t uiUnknown38;                           // 0x38 meaning unknown
    CombatGroup* pCombatGroup;                      // 0x40
    CombatState* pCombatState;                      // 0x48
    uint64_t uiUnknown50;                           // 0x50 meaning unknown
    uint64_t uiUnknown58;                           // 0x58 meaning unknown
    uint64_t uiUnknown60;                           // 0x60 meaning unknown
    uint32_t uiUnknown68;                           // 0x68 meaning unknown
    BSPointerHandle<TESObjectREFR> hTarget;         // 0x6C (name is a guess)
};

class CombatAimControllerBase
{
public:
    virtual ~CombatAimControllerBase();

    uint32_t uiUnknown08;                           // 0x08 meaning unknown
};

class CombatAimController : public CombatAimControllerBase
{
public:
    CombatTargetPtrProxy GetTarget() const;
    bool GetTargetLastKnownLocation(NiPoint3& arLocation) const;

    CombatController* pCombatController;            // 0x10
    NiPoint3 AimLocation;                           // 0x18
    BSPointerHandle<TESObjectREFR> hTarget;         // 0x24
};

// src: PC_PDB_2019 0x140ff0530
bool CombatAimController::GetTargetLastKnownLocation(NiPoint3& arLocation) const
{
    bool bFound = false;
    if (hTarget.m_uiHandle && !(pCombatController && pCombatController->hTarget.m_uiHandle == hTarget.m_uiHandle))
    {
        BGSWorldLocation lastKnownLocation;
        CombatTargetPtr sptarget(GetTarget());
        if (sptarget.pTargetRef)
        {
            if (sptarget.pTargetActor)
            {
                if (pCombatController->GetCombatGroup()->GetTargetLastKnownLocation(sptarget.pTargetActor,
                                                                                         lastKnownLocation,
                                                                                         DAT_1437223b8))
                    bFound = true;
            }
            else
            {
                lastKnownLocation = sptarget.pTargetRef->GetWorldLocation();
                bFound = true;
            }

            if (bFound)
                arLocation = lastKnownLocation.kLocation;
        }
    }
    else
    {
        bFound = pCombatController->GetCombatState()->GetTargetLastKnownLocation(arLocation);
    }
    return bFound;
}
}   // namespace f4m_140ff0530

// @f4 0x140ff0690
namespace f4m_140ff0690 {
template <class T>
class NiPointer
{
public:
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    T* m_pObject;  // 0x00
};

template <unsigned int INDEX_BITS, unsigned int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    unsigned int m_uiHandle;  // 0x00
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

class NiPoint3
{
public:
    NiPoint3& operator=(const NiPoint3& arPoint)
    {
        x = arPoint.x;
        y = arPoint.y;
        z = arPoint.z;
        return *this;
    }

    float x;  // 0x00
    float y;  // 0x04
    float z;  // 0x08
};

extern const NiPoint3 DAT_145c08da0;
extern const float DAT_1437223b8;

class BGSWorldLocation
{
public:
    BGSWorldLocation() : kLocation(DAT_145c08da0), pUnknown10(0) {}

    NiPoint3 kLocation;  // 0x00
    void* pUnknown10;    // 0x10 meaning unknown
};

class TESForm
{
public:
    virtual ~TESForm();

    uint64_t uiUnknown08;  // 0x08 meaning unknown
    uint64_t uiUnknown10;  // 0x10 meaning unknown
    uint64_t uiUnknown18;  // 0x18 meaning unknown
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    BGSWorldLocation GetWorldLocation() const;
};

// Built by CombatAimController::GetTarget; CombatTargetPtr's constructor reads it.
class CombatTargetPtrProxy
{
public:
    void* pUnknown00;      // 0x00 meaning unknown
    uint32_t uiHandle;     // 0x08 target handle (name is a guess)
    void* pUnknown10;      // 0x10 meaning unknown
    uint32_t uiUnknown18;  // 0x18 meaning unknown
};

// Field names are guesses: the constructor sets both raw pointers from the resolved target.
class CombatTargetPtr
{
public:
    CombatTargetPtr(const CombatTargetPtrProxy& arProxy);

    NiPointer<TESObjectREFR> spTargetRef;  // 0x00
    TESObjectREFR* pTargetRef;             // 0x08
    Actor* pTargetActor;                   // 0x10
};

class CombatGroup
{
public:
    bool GetTargetLastSuspectedLocation(Actor* apTarget, BGSWorldLocation& arLocation, float afMaxAge) const;
};

class CombatState
{
public:
    bool GetTargetLastSuspectedLocation(NiPoint3& arLocation) const;
};

class CombatController
{
public:
    CombatGroup* GetCombatGroup() const { return pCombatGroup; }
    CombatState* GetCombatState() const { return pCombatState; }

    uint64_t uiUnknown00;                           // 0x00 meaning unknown
    uint64_t uiUnknown08;                           // 0x08 meaning unknown
    uint64_t uiUnknown10;                           // 0x10 meaning unknown
    uint64_t uiUnknown18;                           // 0x18 meaning unknown
    uint64_t uiUnknown20;                           // 0x20 meaning unknown
    uint64_t uiUnknown28;                           // 0x28 meaning unknown
    uint64_t uiUnknown30;                           // 0x30 meaning unknown
    uint64_t uiUnknown38;                           // 0x38 meaning unknown
    CombatGroup* pCombatGroup;                      // 0x40
    CombatState* pCombatState;                      // 0x48
    uint64_t uiUnknown50;                           // 0x50 meaning unknown
    uint64_t uiUnknown58;                           // 0x58 meaning unknown
    uint64_t uiUnknown60;                           // 0x60 meaning unknown
    uint32_t uiUnknown68;                           // 0x68 meaning unknown
    BSPointerHandle<TESObjectREFR> hTarget;         // 0x6C (name is a guess)
};

class CombatAimControllerBase
{
public:
    virtual ~CombatAimControllerBase();

    uint32_t uiUnknown08;                           // 0x08 meaning unknown
};

class CombatAimController : public CombatAimControllerBase
{
public:
    CombatTargetPtrProxy GetTarget() const;
    bool GetTargetLastSuspectedLocation(NiPoint3& arLocation) const;

    CombatController* pCombatController;            // 0x10
    NiPoint3 AimLocation;                           // 0x18
    BSPointerHandle<TESObjectREFR> hTarget;         // 0x24
};

// src: PC_PDB_2019 0x140ff0690
bool CombatAimController::GetTargetLastSuspectedLocation(NiPoint3& arLocation) const
{
    bool bFound = false;
    if (hTarget.m_uiHandle && !(pCombatController && pCombatController->hTarget.m_uiHandle == hTarget.m_uiHandle))
    {
        BGSWorldLocation lastSuspectedLocation;
        CombatTargetPtr sptarget(GetTarget());
        if (sptarget.pTargetRef)
        {
            if (sptarget.pTargetActor)
            {
                if (pCombatController->GetCombatGroup()->GetTargetLastSuspectedLocation(sptarget.pTargetActor,
                                                                                         lastSuspectedLocation,
                                                                                         DAT_1437223b8))
                    bFound = true;
            }
            else
            {
                lastSuspectedLocation = sptarget.pTargetRef->GetWorldLocation();
                bFound = true;
            }

            if (bFound)
                arLocation = lastSuspectedLocation.kLocation;
        }
    }
    else
    {
        bFound = pCombatController->GetCombatState()->GetTargetLastSuspectedLocation(arLocation);
    }
    return bFound;
}
}   // namespace f4m_140ff0690

// @f4 0x140ff07f0
namespace f4m_140ff07f0 {
template <int INDEX_BITS, int AGE_SHIFT>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : m_uiHandle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : m_uiHandle(arHandle.m_uiHandle) {}

    bool operator!=(const BSUntypedPointerHandle& arHandle) const { return m_uiHandle != arHandle.m_uiHandle; }

    uint32_t m_uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
};

class TESObjectREFR;
typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;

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

class NiPoint3 {
public:
    NiPoint3(const NiPoint3& arPt) : x(arPt.x), y(arPt.y), z(arPt.z) {}
    NiPoint3& operator=(const NiPoint3& arPt) {
        x = arPt.x;
        y = arPt.y;
        z = arPt.z;
        return *this;
    }

    float x;
    float y;
    float z;
};

// NiPoint3::ZERO (bss).
extern const NiPoint3 DAT_145c08da0;

class TESWorldSpace;

class BGSWorldLocation {
public:
    BGSWorldLocation() : kLocation(DAT_145c08da0), pWorldSpace(nullptr) {}

    NiPoint3 kLocation;
    TESWorldSpace* pWorldSpace;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    BGSWorldLocation GetWorldLocation() const;
};

class CombatGroup {
public:
    bool GetTargetLastDetectedEventLocation(Actor& arTarget, BGSWorldLocation& arLocation, float afMaxAge) const;
};

class CombatController {
public:
    void* pUnknown00;
    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
    CombatGroup* GetCombatGroup() const { return pCombatGroup; }

    CombatGroup* pCombatGroup;        // +0x40
};

class CombatTargetPtrProxy {
public:
    TESObjectREFR* pRef;
    Actor* pActor;
    ObjectRefHandle hHandle;
    void* pUnknown18;
};

class CombatTargetPtr {
public:
    CombatTargetPtr(const CombatTargetPtrProxy& arProxy);

    NiPointer<TESObjectREFR> spRef;
    TESObjectREFR* pRef;
    Actor* pActor;
};

class CombatAimControllerBase {
public:
    virtual ~CombatAimControllerBase();

    void* pUnknown08;
};

class CombatAimController : public CombatAimControllerBase {
public:
    CombatTargetPtrProxy GetTarget() const;
    bool GetTargetLastDetectedEventLocation(NiPoint3& arLocation) const;

    CombatController* pCombatController;   // +0x10
};

// src: PC_PDB_2019 0x140ff07f0
bool CombatAimController::GetTargetLastDetectedEventLocation(NiPoint3& arLocation) const
{
    bool bResult = false;
    BGSWorldLocation lastDetectedEventLocation;
    CombatTargetPtr sptarget(GetTarget());
    if (sptarget.pRef) {
        bool bFound;
        if (sptarget.pActor) {
            bFound = pCombatController->GetCombatGroup()->GetTargetLastDetectedEventLocation(*sptarget.pActor, lastDetectedEventLocation, 10.0f);
        } else {
            lastDetectedEventLocation = sptarget.pRef->GetWorldLocation();
            bFound = true;
        }
        if (bFound) {
            arLocation = lastDetectedEventLocation.kLocation;
            bResult = true;
        }
    }
    return bResult;
}
}   // namespace f4m_140ff07f0

// @f4 0x140ff0920
namespace f4m_140ff0920 {
class HandleManager;

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    unsigned int uiRefCount;  // +08
};

class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement((long*)&uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement((long*)&uiRefCount) & 0x3FF) == 0)
            DeleteThis();
    }
};

// Only the members this function needs. No virtual function of TESForm is called here.
class TESForm
{
public:
    virtual ~TESForm();

    void* SourceFiles;               // +08
    unsigned int iFormFlags;          // +10
    unsigned int iFormID;             // +14
    unsigned short sInGameFormFlags; // +18
    unsigned char cFormType;          // +1A
};

// Only the members this function needs.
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

class CombatController;
class CombatArea;

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {};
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

// Scatter table types cut down to the two template arguments this layout needs (the real traits take more).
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
struct BSTScatterTableBase : BSTScatterTableKernel<Key, Value>,
                             BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value> >
{
    BSTScatterTableEntry<Key, Value>* pTable;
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

class AITimer
{
public:
    float fStartTime, fDuration;  // names inferred
};

class CombatEventSource
{
    BSTHashMap<unsigned, BSTSmallArray<CombatDelegateBase, 2>*> delegates;  // name and value type inferred
    BSSpinLock Lock;            // name inferred
    unsigned int uiUnknown38;  // meaning unknown
    unsigned int uiUnknown3C;  // meaning unknown
};

enum COMBAT_STANCE : unsigned int;

class CombatController : public CombatEventSource
{
public:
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
    CombatAimController* pActiveAimController;
    CombatAimController* pCurrentAimController;
    BSTArray<class CombatViewController*> ViewControllerArray;
    CombatViewController* pActiveViewController;
    BSTArray<NiPointer<CombatArea> > CombatAreaArray;
    CombatArea* pActiveCombatArea;
    BSTArray<class CombatTargetSelector*> TargetSelectorArray;
    NiPointer<CombatTargetSelector> spDefaultTargetSelector;
    CombatTargetSelector* pActiveTargetSelector;
    BSTArray<NiPointer<class CombatObject> > CombatObjectArray;
    BSTHashMap<BSFixedString, const CombatBehaviorTree*> BehaviorTreeMap;
    unsigned int uiCacheCount;
    NiPointer<Actor> spCachedAttacker;
};

template <class T>
class CombatFlagsT
{
public:
    T Flags;
};

// Built by CombatAimController::GetTarget; CombatTargetPtr's constructor reads it.
class CombatTargetPtrProxy
{
public:
    void* pUnknown00;      // 0x00 meaning unknown
    uint32_t uiHandle;     // 0x08 target handle (name is a guess)
    void* pUnknown10;      // 0x10 meaning unknown
    uint32_t uiUnknown18;  // 0x18 meaning unknown
};

// Field names are guesses: the constructor sets both raw pointers from the resolved target.
class CombatTargetPtr
{
public:
    CombatTargetPtr(const CombatTargetPtrProxy& arProxy);

    NiPointer<TESObjectREFR> spTargetRef;  // 0x00
    TESObjectREFR* pTargetRef;             // 0x08
    Actor* pTargetActor;                   // 0x10
};

class CombatUtilities
{
public:
    static float CalculateDistanceSquared(const TESObjectREFR* apRef1, const TESObjectREFR* apRef2);
};

class CombatAimControllerBase
{
public:
    virtual ~CombatAimControllerBase();

    uint32_t uiUnknown08;  // meaning unknown
};

class CombatAimController : public CombatAimControllerBase
{
public:
    enum PRIORITY : int {};

    CombatHandlePtrProxy<Actor> GetAttacker() const
    {
        return pCombatController
            ? CombatHandlePtrProxy<Actor>(pCombatController->spCachedAttacker, pCombatController->hAttacker)
            : CombatHandlePtrProxy<Actor>();
    }
    CombatTargetPtrProxy GetTarget() const;
    float GetTargetDistanceSquared() const;

    CombatController* pCombatController;     // +0x10
    NiPoint3 AimLocation;                    // +0x18
    BSPointerHandle<TESObjectREFR> hTarget;  // +0x24
    PRIORITY ePriority;                      // +0x28
    PRIORITY eCurrentPriority;               // +0x2C
    unsigned int uiOwnerID;                  // +0x30
    CombatFlagsT<int> Flags;                 // +0x34
    AITimer UpdateTimer;                     // +0x38
};

// src: PC_PDB_2019 0x140ff0920
float CombatAimController::GetTargetDistanceSquared() const
{
    CombatHandlePtr<Actor> spattacker(GetAttacker());
    CombatTargetPtr sptarget(GetTarget());
    if (spattacker.pPointer && sptarget.pTargetRef)
        return CombatUtilities::CalculateDistanceSquared(spattacker.pPointer, sptarget.pTargetRef);
    return 0.0f;
}
}   // namespace f4m_140ff0920
