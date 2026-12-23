// src/f4staging/f4blk_140fe0000_f_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiRefObject.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <math.h>

// @f4 0x140fef2d0
namespace f4m_140fef2d0 {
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

class TESObjectCELL;

class NiPoint3
{
public:
    NiPoint3() {}
    NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
    NiPoint3 operator-(const NiPoint3& arPoint) const { return NiPoint3(x - arPoint.x, y - arPoint.y, z - arPoint.z); }
    NiPoint3& operator=(const NiPoint3& arPoint) { x = arPoint.x; y = arPoint.y; z = arPoint.z; return *this; }
    float GetUnclampedZAngleFromVector() const;

    float x, y, z;
};

class __declspec(align(16)) NiPoint3A : public NiPoint3
{
};

struct OBJ_REFR
{
    NiPoint3A Angle;     // +00 name guessed
    NiPoint3A Location;  // +10 name guessed
};

// Only the members this function needs; the other bases of TESObjectREFR are not used here.
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    uint64_t uiUnknown30;  // other bases, not used here
    uint64_t uiUnknown38;  // not used here
    uint64_t uiUnknown40;  // not used here
    uint64_t uiUnknown48;  // not used here
    uint64_t uiUnknown50;  // not used here
    uint64_t uiUnknown58;  // not used here
    uint64_t uiUnknown60;  // not used here
    uint64_t uiUnknown68;  // not used here
    uint64_t uiUnknown70;  // not used here
    uint64_t uiUnknown78;  // not used here
    uint64_t uiUnknown80;  // not used here
    uint64_t uiUnknown88;  // not used here
    uint64_t uiUnknown90;  // not used here
    uint64_t uiUnknown98;  // not used here
    uint64_t uiUnknownA0;  // not used here
    uint64_t uiUnknownA8;  // not used here
    uint64_t uiUnknownB0;  // not used here
    TESObjectCELL* pParentCell;  // +B8
    OBJ_REFR data;               // +C0
};

class Actor : public TESObjectREFR
{
public:
    float GetAimHeading() const;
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

class CombatAimControllerBase
{
public:
    virtual ~CombatAimControllerBase();
    virtual void UnknownVirtual08();  // placeholder, not used here
    virtual void UnknownVirtual10();  // placeholder, not used here
    virtual void UnknownVirtual18();  // placeholder (SaveGame), not used here
    virtual void UnknownVirtual20();  // placeholder, not used here
    virtual void UnknownVirtual28();  // placeholder, not used here
    virtual void UnknownVirtual30();  // placeholder, not used here
    virtual void UnknownVirtual38();  // placeholder, not used here
    virtual void UnknownVirtual40();  // placeholder, not used here
    virtual void UnknownVirtual48();  // placeholder, not used here
    virtual bool CheckAim(float afMaxAngle);
    virtual void UnknownVirtual58();  // placeholder (CheckExactAim), not used here
    virtual void UnknownVirtual60();  // placeholder, not used here
    virtual void Update();  // slot 0x68, name from the subclass overrides

    uint32_t uiUnknown08;  // meaning unknown
};

class CombatAimController : public CombatAimControllerBase
{
public:
    enum PRIORITY : int {};

    virtual bool CheckAim(float afMaxAngle);

    CombatHandlePtrProxy<Actor> GetAttacker() const
    {
        return pCombatController
            ? CombatHandlePtrProxy<Actor>(pCombatController->spCachedAttacker, pCombatController->hAttacker)
            : CombatHandlePtrProxy<Actor>();
    }

    CombatController* pCombatController;     // +0x10
    NiPoint3 AimLocation;                    // +0x18
    BSPointerHandle<TESObjectREFR> hTarget;  // +0x24
    PRIORITY ePriority;                      // +0x28
    PRIORITY eCurrentPriority;               // +0x2C
    unsigned int uiOwnerID;                  // +0x30
    CombatFlagsT<int> Flags;                 // +0x34
    AITimer UpdateTimer;                     // +0x38
};

extern float DAT_145ac7a08;  // current AI time (guess)
extern const float DAT_145ad71f8;  // DEG_1

float GetAngleDelta(float afAngle1, float afAngle2);

// src: PC_PDB_2019 0x140fef2d0
bool CombatAimController::CheckAim(float afMaxAngle)
{
    if (DAT_145ac7a08 > UpdateTimer.fStartTime)
        Update();

    CombatHandlePtr<Actor> spattacker(GetAttacker());
    float fHeading = spattacker.pPointer->GetAimHeading();
    NiPoint3 vec;
    vec = AimLocation - spattacker.pPointer->data.Location;
    float fDelta = GetAngleDelta(vec.GetUnclampedZAngleFromVector(), fHeading);
    return fabsf(fDelta) < afMaxAngle * 0.5f * DAT_145ad71f8;
}
}   // namespace f4m_140fef2d0
