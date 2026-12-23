// src/f4staging/f4blk_141050000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSFixedString.h"
#include "NiRefObject.h"
#include "BSSpinLock.h"
#include <float.h>
#include "TESForm.h"
#include "BSHandleRefObject.h"

// @f4 0x141055050
namespace f4m_141055050 {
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
};

namespace MagicSystem {
    enum CastingSource {
        CASTING_SOURCE_0,
        CASTING_SOURCE_1
    };
}

class Actor : public TESObjectREFR {
public:
    bool CanCast(MagicSystem::CastingSource aeSource) const;
    bool GetIsDualCasting() const;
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

    NiPointer<T> spPtr;
    T* pPtr;
};

class CombatController {
public:
    CombatHandlePtrProxy<Actor> GetAttacker() const { return CombatHandlePtrProxy<Actor>(spCachedAttacker, hAttacker); }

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

class CombatMagicCaster : public NiRefObject {
public:
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual float CalcMagicHoldTime(const CombatController* apCombatController) const;    // slot 9
    virtual CombatHandlePtrProxy<Actor> VirtualSlot10(const CombatController* apCombatController) const;    // slot 10: the cast target
};

class AITimer {
public:
    float fStartTime;
    float fDuration;
};

class CombatMagicCasterOffensive : public CombatMagicCaster {
public:
    virtual float CalcMagicHoldTime(const CombatController* apCombatController) const;

    void* pUnknown18;
    AITimer CastTimer;    // +0x20
    AITimer WaitTimer;    // +0x28
};

class CombatAIFormulas {
public:
    static float CalcCastOffensiveImmediateMagicHoldTime(Actor* apAttacker, Actor* apTarget);
};

// src: PC_PDB_2019 0x141055050
float CombatMagicCasterOffensive::CalcMagicHoldTime(const CombatController* apCombatController) const
{
    CombatHandlePtr<Actor> spattacker(apCombatController->GetAttacker());
    CombatHandlePtr<Actor> sptarget(VirtualSlot10(apCombatController));
    return CombatAIFormulas::CalcCastOffensiveImmediateMagicHoldTime(spattacker, sptarget);
}
}   // namespace f4m_141055050

// @f4 0x141055250
namespace f4m_141055250 {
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
class TESFile;
struct TESFileContainer { TESFile** pFiles; };

class TESForm
{
public:
    virtual ~TESForm();

    TESFileContainer SourceFiles;               // +08
    unsigned int iFormFlags;          // +10
    unsigned int iFormID;             // +14
    unsigned short usInGameFormFlags; // +18
    unsigned char cFormType;          // +1A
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

class MagicItem;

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
    float fStartTime;  // name inferred
    float fDuration;   // name inferred
};

class CombatEventSource
{
    BSTHashMap<unsigned, BSTSmallArray<CombatDelegateBase, 2>*> delegates; // name and value type inferred
    BSSpinLock Lock; // name inferred from Register
    uint64_t uiUnknown38; // meaning unknown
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
    BSTArray<class CombatAimController *> AimControllerArray;
    class CombatAimController* pActiveAimController;
    class CombatAimController* pCurrentAimController;
    BSTArray<class CombatViewController *> ViewControllerArray;
    class CombatViewController* pActiveViewController;
    BSTArray<NiPointer<class CombatArea>> CombatAreaArray;
    class CombatArea* pActiveCombatArea;
    BSTArray<class CombatTargetSelector *> TargetSelectorArray;
    NiPointer<class CombatTargetSelector> spDefaultTargetSelector;
    class CombatTargetSelector* pActiveTargetSelector;
    BSTArray<NiPointer<class CombatObject>> CombatObjectArray;
    BSTHashMap<BSFixedString,CombatBehaviorTree const *> BehaviorTreeMap;
    unsigned int uiCacheCount;
    NiPointer<Actor> spCachedAttacker;
};

class CombatObjectBase : public NiRefObject {};

class CombatMagicCaster : public CombatObjectBase
{
protected:
    NiPointer<class CombatInventoryItemMagic> spInventoryItem; // name inferred
    const MagicItem* pMagicItem; // name inferred
};

class CombatMagicCasterOffensive : public CombatMagicCaster
{
public:
    virtual void NotifyStopCast(const CombatController* apCombatController);
    AITimer CastTimer; // +20
    AITimer WaitTimer; // +28
};

class CombatAIFormulas
{
public:
    static float CalcCastOffensiveConcentrationMagicWaitTime(Actor*, const MagicItem*);
};

extern const float DAT_142c4b1f4;
extern float DAT_145ac7a08;

// src: PC_PDB_2019 0x141055250
void CombatMagicCasterOffensive::NotifyStopCast(const CombatController* apCombatController)
{
    if (CastTimer.fDuration <= DAT_142c4b1f4)
        return;

    CombatHandlePtr<Actor> spattacker(CombatHandlePtrProxy<Actor>(
        apCombatController->spCachedAttacker, apCombatController->hAttacker));
    if (spattacker)
    {
        float fWaitTime = CombatAIFormulas::CalcCastOffensiveConcentrationMagicWaitTime(spattacker, pMagicItem);
        WaitTimer.fStartTime = DAT_145ac7a08;
        WaitTimer.fDuration = fWaitTime;
    }
    CastTimer.fStartTime = -FLT_MAX;
    CastTimer.fDuration = -FLT_MAX;
}
}   // namespace f4m_141055250

// @f4 0x141055d30
namespace f4m_141055d30 {
class HandleManager;

// The low 10 bits of the count are references, the rest are handle data.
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

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](unsigned int auiIndex) const { return static_cast<T*>(this->data)[auiIndex]; }
};

class TESFile;
struct TESFileContainer { TESFile** pFiles; };

class TESForm
{
public:
    virtual ~TESForm();
    // Placeholders for virtual slots this function does not use (keep the slot offsets).
    virtual void Unused008(), Unused010(), Unused018(), Unused020(), Unused028();
    virtual void Unused030(), Unused038(), Unused040(), Unused048(), Unused050(), Unused058();
    virtual void Unused060(), Unused068(), Unused070(), Unused078(), Unused080(), Unused088();
    virtual void Unused090(), Unused098(), Unused0A0(), Unused0A8(), Unused0B0(), Unused0B8();
    virtual void Unused0C0(), Unused0C8(), Unused0D0(), Unused0D8(), Unused0E0(), Unused0E8();
    virtual void Unused0F0(), Unused0F8(), Unused100(), Unused108(), Unused110(), Unused118();
    virtual void Unused120(), Unused128(), Unused130(), Unused138(), Unused140(), Unused148();
    virtual void Unused150(), Unused158(), Unused160(), Unused168(), Unused170(), Unused178();
    virtual void Unused180(), Unused188(), Unused190(), Unused198(), Unused1A0(), Unused1A8();
    virtual void Unused1B0(), Unused1B8(), Unused1C0(), Unused1C8(), Unused1D0(), Unused1D8();
    virtual void Unused1E0(), Unused1E8(), Unused1F0(), Unused1F8(), Unused200(), Unused208();
    virtual void Unused210(), Unused218(), Unused220(), Unused228(), Unused230(), Unused238();
    virtual void Unused240(), Unused248(), Unused250(), Unused258(), Unused260(), Unused268();
    virtual void Unused270(), Unused278(), Unused280(), Unused288(), Unused290(), Unused298();
    virtual void Unused2A0(), Unused2A8(), Unused2B0(), Unused2B8(), Unused2C0(), Unused2C8();
    virtual void Unused2D0(), Unused2D8(), Unused2E0(), Unused2E8(), Unused2F0(), Unused2F8();
    virtual void Unused300(), Unused308(), Unused310(), Unused318(), Unused320(), Unused328();
    virtual void Unused330(), Unused338(), Unused340(), Unused348(), Unused350(), Unused358();
    virtual void Unused360(), Unused368(), Unused370(), Unused378(), Unused380(), Unused388();
    virtual void Unused390(), Unused398(), Unused3A0(), Unused3A8(), Unused3B0(), Unused3B8();
    virtual void Unused3C0(), Unused3C8(), Unused3D0(), Unused3D8(), Unused3E0(), Unused3E8();
    virtual void Unused3F0(), Unused3F8(), Unused400(), Unused408(), Unused410(), Unused418();
    virtual void Unused420(), Unused428(), Unused430(), Unused438(), Unused440(), Unused448();
    virtual void Unused450(), Unused458(), Unused460(), Unused468(), Unused470(), Unused478();
    virtual void Unused480(), Unused488(), Unused490(), Unused498(), Unused4A0(), Unused4A8();
    virtual void Unused4B0(), Unused4B8(), Unused4C0(), Unused4C8(), Unused4D0(), Unused4D8();
    virtual void Unused4E0(), Unused4E8(), Unused4F0(), Unused4F8(), Unused500(), Unused508();
    virtual void Unused510(), Unused518(), Unused520(), Unused528(), Unused530(), Unused538();
    virtual void Unused540(), Unused548(), Unused550(), Unused558(), Unused560(), Unused568();
    virtual void Unused570(), Unused578(), Unused580(), Unused588(), Unused590(), Unused598();
    virtual void Unused5A0(), Unused5A8();
    virtual void* Unknown5B0() const;   // meaning unknown (non-null for a threat that counts as incoming)

    TESFileContainer SourceFiles;     // +08
    unsigned int iFormFlags;          // +10
    unsigned int iFormID;             // +14
    unsigned short usInGameFormFlags; // +18
    unsigned char cFormType;          // +1A
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

class CombatObject : public NiRefObject
{
public:
    unsigned int uiUnknown10;           // meaning unknown
    BSPointerHandle<TESObjectREFR> hReference;   // +0x14 (name is a guess)
};

class CombatState
{
public:
    uint64_t uiUnknown00;   // meaning unknown
    uint64_t uiUnknown08;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
    uint64_t uiUnknown20;   // meaning unknown
    uint64_t uiUnknown28;   // meaning unknown
    uint64_t uiUnknown30;   // meaning unknown
    uint64_t uiUnknown38;   // meaning unknown
    uint64_t uiUnknown40;   // meaning unknown
    uint64_t uiUnknown48;   // meaning unknown
    uint64_t uiUnknown50;   // meaning unknown
    uint64_t uiUnknown58;   // meaning unknown
    uint64_t uiUnknown60;   // meaning unknown
    uint64_t uiUnknown68;   // meaning unknown
    uint64_t uiUnknown70;   // meaning unknown
    uint64_t uiUnknown78;   // meaning unknown
    BSTArray<CombatObject*> ThreatArray;   // +0x80 (name is a guess)
};

class CombatController
{
public:
    uint64_t uiUnknown00;   // meaning unknown
    uint64_t uiUnknown08;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
    uint64_t uiUnknown20;   // meaning unknown
    uint64_t uiUnknown28;   // meaning unknown
    uint64_t uiUnknown30;   // meaning unknown
    uint64_t uiUnknown38;   // meaning unknown
    class CombatGroup* pCombatGroup;
    CombatState* pCombatState;
};

class MagicItem;
class CombatInventoryItemMagic;

class CombatObjectBase : public NiRefObject {};

class CombatMagicCaster : public CombatObjectBase
{
protected:
    NiPointer<CombatInventoryItemMagic> spInventoryItem;   // name inferred
    const MagicItem* pMagicItem;                           // name inferred
};

class AITimer
{
public:
    float fStartTime;  // name inferred
    float fDuration;   // name inferred
};

class CombatMagicCasterWard : public CombatMagicCaster
{
protected:
    bool CheckForIncomingProjectile(const CombatController* apCombatController) const;

    AITimer CooldownTimer;   // +0x20
};

// src: PC_PDB_2019 0x141055d30
bool CombatMagicCasterWard::CheckForIncomingProjectile(const CombatController* apCombatController) const
{
    bool bFound = false;
    const BSTArray<CombatObject*>* pThreats = &apCombatController->pCombatState->ThreatArray;
    if (pThreats)
    {
        for (unsigned int i = 0; i < pThreats->size; ++i)
        {
            NiPointer<TESObjectREFR> spthreat;
            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(
                BSPointerHandle<TESObjectREFR>((*pThreats)[i]->hReference), spthreat);
            if (spthreat && spthreat->Unknown5B0())
                bFound = true;
        }
    }
    return bFound;
}
}   // namespace f4m_141055d30

// @f4 0x141055ed0
namespace f4m_141055ed0 {
class HandleManager;
class ActorValueInfo;

// The AI clock (seconds).
extern float DAT_145ac7a08;

// src: PC_PDB_2019 (AITimer; IsDone as in the verified 0x1411ba4e0)
class AITimer
{
public:
    bool IsDone() const { return DAT_145ac7a08 - fStartTime >= fTargetTime; }

    float fStartTime;    // 0x0
    float fTargetTime;   // 0x4
};

// src: PC_PDB_2019 CombatBlackboardKey<T>
template <class T>
class CombatBlackboardKey
{
public:
    uint64_t unk00;
};

// src: PC_PDB_2019 CombatBlackboard
class CombatBlackboard
{
public:
    template <class T>
    T GetValue(const CombatBlackboardKey<T>& arKey) const;
};

// The magic restore restriction timer's blackboard key (no name in the symbol map).
extern CombatBlackboardKey<AITimer> DAT_145ad7af0;

// The engine's intrusive smart pointer (as in the verified CombatMagicCaster::CheckCost 0x141054cc0).
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    // Takes a reference on the new object before the old one is let go (the old pointer is read first).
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

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : iBits(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : iBits(arOther.iBits) {}

    unsigned int iBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arOther) : Handle(arOther) {}
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

class Actor : public TESObjectREFR
{
};

// src: reasoned name (one entry of the handle table of BSPointerHandleManager<BSUntypedPointerHandle<21,5> >)
class BSPointerHandleManagerEntry
{
public:
    unsigned int m_handle;          // 00
    BSHandleRefObject* m_pObject;   // 08
};

// The handle table: one entry per handle index.
extern BSPointerHandleManagerEntry DAT_1438cd030[];

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<T,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x140023870 (the Actor instance): looks the object up by handle; the pointer comes back
    // holding one reference (the body of the verified kept copy, as in the verified 0x140f0bd00)
    // @f4-second-body 0x140023870
    static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer)
    {
        unsigned int uiHandle = arHandle.iBits;
        if (uiHandle)
        {
            unsigned int uiIndex = uiHandle & 0x1fffff;
            unsigned int uiAge = uiHandle & 0x3e00000;
            BSPointerHandleManagerEntry& entry = DAT_1438cd030[uiIndex];
            arSmartPointer = static_cast<T*>(entry.m_pObject);
            // The entry must be in use, of the same age, and its object must still carry this index.
            if (!(entry.m_handle & 0x4000000) || (entry.m_handle & 0x3e00000) != uiAge ||
                (arSmartPointer->BSHandleRefObject::GetRefCount() >> 11) != uiIndex)
            {
                arSmartPointer = 0;
            }
        }
        else
        {
            arSmartPointer = 0;
        }
        return arSmartPointer != 0;
    }
};

extern const BSPointerHandle<Actor> DAT_1438cce04;   // the null actor handle

// A handle with the object it was last resolved to; the pointer, if set, wins (verified 0x141054cc0).
template <class T>
class CombatHandlePtrProxy
{
public:
    CombatHandlePtrProxy(const NiPointer<T>& arCached, const BSPointerHandle<T>& arHandle)
        : m_pObject(arCached)
        , m_hHandle(arCached ? DAT_1438cce04 : arHandle)
    {}

    T* m_pObject;
    BSPointerHandle<T> m_hHandle;
};

// The object a combat handle stands for, held for the scope (verified 0x141054cc0).
template <class T>
class CombatHandlePtr
{
public:
    // Q14: the proxy is taken by value: the game copies the proxy a conditional selects into the parameter before
    // the lookup; the verified CheckCost 0x141054cc0 compiles to the same bytes with this signature.
    CombatHandlePtr(CombatHandlePtrProxy<T> arProxy)
    {
        if (arProxy.m_hHandle.iBits)
        {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arProxy.m_hHandle, m_spObject);
            m_pObject = m_spObject;
        }
        else
        {
            m_pObject = arProxy.m_pObject;
        }
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    NiPointer<T> m_spObject;
    T* m_pObject;
};

// src: PC_PDB_2019 (layout)
class CombatController
{
public:
    BSPointerHandle<Actor> GetAttackerHandle() const { return hAttacker; }
    BSPointerHandle<Actor> GetTargetHandle() const { return hTarget; }
    CombatHandlePtrProxy<Actor> GetAttacker() const { return CombatHandlePtrProxy<Actor>(spCachedAttacker, GetAttackerHandle()); }
    CombatHandlePtrProxy<Actor> GetTarget() const { return CombatHandlePtrProxy<Actor>(spCachedTarget, GetTargetHandle()); }

    char cEventSource[0x58];              // 0x000 CombatEventSource and the group/state pointers
    CombatBlackboard* pBlackboard;        // 0x058
    char cInventory[0x68 - 0x60];         // 0x060
    BSPointerHandle<Actor> hAttacker;     // 0x068
    BSPointerHandle<Actor> hTarget;       // 0x06c
    char cControllerData[0x178 - 0x70];   // 0x070
    NiPointer<Actor> spCachedAttacker;    // 0x178
    NiPointer<Actor> spCachedTarget;      // 0x180
};

namespace MagicSystem
{
// src: PC_PDB_2019 (MagicSystem::Delivery)
enum Delivery
{
    DELIVERY_SELF,
    DELIVERY_TOUCH,
    DELIVERY_AIMED,
    DELIVERY_TARGET_ACTOR,
    DELIVERY_TARGET_LOCATION
};
}

// src: PC_PDB_2019 (MagicItem: the TESBoundObject slots after TESForm's are placeholders, IsAutoCalc at 76 and the pure
// GetDelivery at 107 from the vftable)
class MagicItem : public TESForm
{
public:
    virtual void Unk_4A();
    virtual void Unk_4B();
    virtual bool IsAutoCalc() const;   // slot 76 (+0x260)
    virtual void Unk_4D();
    virtual void Unk_4E();
    virtual void Unk_4F();
    virtual void Unk_50();
    virtual void Unk_51();
    virtual void Unk_52();
    virtual void Unk_53();
    virtual void Unk_54();
    virtual void Unk_55();
    virtual void Unk_56();
    virtual void Unk_57();
    virtual void Unk_58();
    virtual void Unk_59();
    virtual void Unk_5A();
    virtual void Unk_5B();
    virtual void Unk_5C();
    virtual void Unk_5D();
    virtual void Unk_5E();
    virtual void Unk_5F();
    virtual void Unk_60();
    virtual void Unk_61();
    virtual void Unk_62();
    virtual void Unk_63();
    virtual void Unk_64();
    virtual void Unk_65();
    virtual void Unk_66();
    virtual void Unk_67();
    virtual void Unk_68();
    virtual void Unk_69();
    virtual void Unk_6A();
    virtual MagicSystem::Delivery GetDelivery() const = 0;   // slot 107 (+0x358)
};

// src: PC_PDB_2019 (EffectSetting: its primary actor value at 0xd8)
class EffectSetting
{
public:
    char cPad000[0xd8];
    ActorValueInfo* pPrimaryAV;   // 0xd8
};

// src: reasoned name (the magic item's first effect: its setting at 0x10)
struct Effect
{
    char cPad00[0x10];
    EffectSetting* pEffectSetting;   // 0x10
};

// The magic item a combat caster uses.  src: PC_PDB_2019 (name); the item getter is slot 22 (no map name), fields reasoned
class CombatInventoryItemMagic
{
public:
    virtual ~CombatInventoryItemMagic();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0A();
    virtual void Unk_0B();
    virtual void Unk_0C();
    virtual void Unk_0D();
    virtual void Unk_0E();
    virtual void Unk_0F();
    virtual void Unk_10();
    virtual void Unk_11();
    virtual void Unk_12();
    virtual void Unk_13();
    virtual void Unk_14();
    virtual void Unk_15();
    virtual MagicItem* GetMagicItem() const;   // slot 22 (+0xb0)

    char cItemData[0x38 - 0x8];
    Effect* pEffect;   // 0x38
};

// src: PC_PDB_2019 (CombatMagicCaster: the protected static checks bound in the map)
class CombatMagicCaster
{
protected:
    static bool CheckCost(const CombatController* apCombatController, const CombatInventoryItemMagic* apMagicItem);
    static bool CheckTargetValid(const CombatController* apCombatController, Actor* apTarget, const CombatInventoryItemMagic* apMagicItem);
    static bool CheckAlreadyCast(Actor* apTarget, const MagicItem* apMagicItem);
};

class CombatMagicCasterRestore : public CombatMagicCaster
{
public:
    static bool CheckRestoreTarget(const CombatController* apCombatController, Actor* apTarget, const EffectSetting& arEffectSetting,
                                   const ActorValueInfo* apActorValue, bool abCheckOnly);
    static bool CheckShouldEquip(const CombatController* apCombatController, const CombatInventoryItemMagic* apMagicItem);
};

// src: PC_PDB_2019 0x141055ed0
bool CombatMagicCasterRestore::CheckShouldEquip(const CombatController* apCombatController, const CombatInventoryItemMagic* apMagicItem)
{
    bool bShouldEquip = false;
    if (apCombatController->pBlackboard->GetValue<AITimer>(DAT_145ad7af0).IsDone() && CheckCost(apCombatController, apMagicItem))
    {
        const MagicItem* pMagicItem = apMagicItem->GetMagicItem();
        CombatHandlePtr<Actor> sptarget(pMagicItem->GetDelivery() == MagicSystem::DELIVERY_SELF ? apCombatController->GetAttacker()
                                                                                              : apCombatController->GetTarget());
        if (sptarget && !CheckAlreadyCast(sptarget, pMagicItem) && CheckTargetValid(apCombatController, sptarget, apMagicItem))
        {
            const EffectSetting* pEffectSetting = apMagicItem->pEffect->pEffectSetting;
            bShouldEquip = CheckRestoreTarget(apCombatController, sptarget, *pEffectSetting, pEffectSetting->pPrimaryAV, false);
        }
    }
    return bShouldEquip;
}
}   // namespace f4m_141055ed0
