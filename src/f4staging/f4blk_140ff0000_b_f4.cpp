// src/f4staging/f4blk_140ff0000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "TESForm.h"
#include "NiPoint3.h"
#include <intrin.h>
#include "NiRefObject.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <float.h>

// @f4 0x140ffb880
namespace f4m_140ffb880 {
class HandleManager;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    // Q14: the copy constructor is written out; with the implicit one the saved registers are stored through rsp
    // instead of r11 and the function comes out 2 bytes longer.
    BSPointerHandle(const BSPointerHandle& arHandle) : m_handle(arHandle.m_handle) {}

    Handle m_handle;
};

// src: PC_PDB_2019 (Actor: its TESObjectREFR base is at 0)
class Actor : public TESObjectREFR
{
public:
    // src: PC_PDB_2019 0x140d864d0
    float GetRadius() const;
};

// src: PC_PDB_2019 (NiPointer<Actor>)
// Q14: this stand-in has no destructor; the reference it holds is dropped by BSScopedHandleRef below.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// src: reasoned name (owns one reference to an object looked up by handle and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    // Takes over the reference the pointer already holds.
    explicit BSScopedHandleRef(T* apObject) { this->m_pObject = apObject; }
    ~BSScopedHandleRef()
    {
        if (this->m_pObject)
            this->m_pObject->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x140023870
    static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer);
};

// src: reasoned name (the null actor handle)
extern BSPointerHandle<Actor> DAT_1438cce04;

// src: PC_PDB_2019 (CombatHandlePtr<Actor>: a cached pointer and a handle; the handle is only used when no pointer
// is cached)
template <class T>
class CombatHandlePtr
{
public:
    CombatHandlePtr(T* apObject, BSPointerHandle<T> ahObject)
        : pObject(apObject), hObject(apObject ? DAT_1438cce04 : ahObject) {}

    T* pObject;                         // 00
    BSPointerHandle<T> hObject;         // 08
};

// src: PC_PDB_2019 (CombatHandlePtrProxy<Actor>: holds the looked-up object, or the cached pointer when there was
// no handle to look up)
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

    // src: reasoned name (the object the proxy stands for)
    T* GetPointer() const { return pObject; }

    NiPointer<T> spObject;              // 00
    T* pObject;                         // 08
};

// src: PC_PDB_2019 (CombatController)
// src: reasoned layout (the attacker's handle at 68 and its cached pointer at 178)
class CombatController
{
public:
    // src: reasoned name (the actor this controller fights for)
    CombatHandlePtrProxy<Actor> GetAttacker() const
    {
        return CombatHandlePtr<Actor>(pAttacker, hAttacker);
    }

    uint64_t unk0;                      // 0
    uint64_t unk8;                      // 8
    uint64_t unk10;                     // 10
    uint64_t unk18;                     // 18
    uint64_t unk20;                     // 20
    uint64_t unk28;                     // 28
    uint64_t unk30;                     // 30
    uint64_t unk38;                     // 38
    uint64_t unk40;                     // 40
    uint64_t unk48;                     // 48
    uint64_t unk50;                     // 50
    uint64_t unk58;                     // 58
    uint64_t unk60;                     // 60
    BSPointerHandle<Actor> hAttacker;   // 68
    uint32_t unk6c;                     // 6c
    uint64_t unk70;                     // 70
    uint64_t unk78;                     // 78
    uint64_t unk80;                     // 80
    uint64_t unk88;                     // 88
    uint64_t unk90;                     // 90
    uint64_t unk98;                     // 98
    uint64_t unka0;                     // a0
    uint64_t unka8;                     // a8
    uint64_t unkb0;                     // b0
    uint64_t unkb8;                     // b8
    uint64_t unkc0;                     // c0
    uint64_t unkc8;                     // c8
    uint64_t unkd0;                     // d0
    uint64_t unkd8;                     // d8
    uint64_t unke0;                     // e0
    uint64_t unke8;                     // e8
    uint64_t unkf0;                     // f0
    uint64_t unkf8;                     // f8
    uint64_t unk100;                    // 100
    uint64_t unk108;                    // 108
    uint64_t unk110;                    // 110
    uint64_t unk118;                    // 118
    uint64_t unk120;                    // 120
    uint64_t unk128;                    // 128
    uint64_t unk130;                    // 130
    uint64_t unk138;                    // 138
    uint64_t unk140;                    // 140
    uint64_t unk148;                    // 148
    uint64_t unk150;                    // 150
    uint64_t unk158;                    // 158
    uint64_t unk160;                    // 160
    uint64_t unk168;                    // 168
    uint64_t unk170;                    // 170
    Actor* pAttacker;                   // 178
};

class CombatPathingRequest;

// src: PC_PDB_2019 (CombatMathUtilities::GenericShape)
namespace CombatMathUtilities
{
class GenericShape
{
public:
    uint64_t unk0;                      // 0
};
}

// src: PC_PDB_2019 (BSPathingRequest)
// src: reasoned layout (the point the path starts from at 10)
class BSPathingRequest
{
public:
    virtual ~BSPathingRequest();

    uint64_t unk8;                      // 8
    NiPoint3 kStart;                    // 10
};

// src: PC_PDB_2019 (CombatPathingRequest: its BSPathingRequest base is at 0)
class CombatPathingRequest : public BSPathingRequest
{
public:
    // src: PC_PDB_2019 0x1411edee0
    void AddSearchArea(const CombatMathUtilities::GenericShape& arShape, unsigned short ausID, bool abFlag);
};

// src: PC_PDB_2019 (CombatArea)
// src: reasoned layout (virtual slots 1 to 6, 8 and 9 are not used here; its combat controller at 10)
class CombatArea
{
public:
    virtual ~CombatArea();                                                      // 00
    virtual void Unk08();                                                       // 08
    virtual void Unk10();                                                       // 10
    virtual void Unk18();                                                       // 18
    virtual void Unk20();                                                       // 20
    virtual void Unk28();                                                       // 28
    virtual void Unk30();                                                       // 30
    // src: PC_PDB_2019 0x140ffb550 (CombatAreaShape::CheckLocation)
    virtual bool CheckLocation(const NiPoint3& arLocation, float afRadius) const;   // 38
    virtual void Unk40();                                                       // 40
    virtual void Unk48();                                                       // 48
    virtual void SetupPathingRequest(CombatPathingRequest* apRequest) const;    // 50

    uint64_t unk8;                      // 08
    CombatController* pCombatController;    // 10
    uint64_t unk18;                     // 18
    uint64_t unk20;                     // 20
    uint64_t unk28;                     // 28
};

// src: PC_PDB_2019 (CombatAreaShape: its CombatArea base is at 0)
class CombatAreaShape : public CombatArea
{
public:
    virtual void SetupPathingRequest(CombatPathingRequest* apRequest) const;

    CombatMathUtilities::GenericShape Shape;    // 30
};

// src: PC_PDB_2019 (usCombatAreaShapeIDConst: the shape id of combat areas)
extern const unsigned short DAT_145ad7324;

// src: PC_PDB_2019 0x140ffb880
void CombatAreaShape::SetupPathingRequest(CombatPathingRequest* apRequest) const
{
    // Look up the attacker of the combat controller this area belongs to.
    CombatHandlePtrProxy<Actor> attacker(pCombatController->GetAttacker());
    // Q14: the holder takes over the looked-up pointer as a plain pointer; built from attacker.spObject as a whole
    // the zeroing of the pointer slot is addressed through rsp instead of r11 and the function is 1 byte longer.
    BSScopedHandleRef<Actor> spattacker(attacker.spObject.m_pObject);
    // Q14: the radius is kept in a local; passed straight into the call the area's virtual table is read before
    // GetRadius and kept in a saved register (10 bytes longer).
    float fRadius = attacker.GetPointer()->GetRadius();
    // Let the path search this area when the start point fits in it with the attacker's radius.
    if (CheckLocation(apRequest->kStart, fRadius))
        apRequest->AddSearchArea(Shape, DAT_145ad7324, true);
}
}   // namespace f4m_140ffb880

// @f4 0x140ffbac0
namespace f4m_140ffbac0 {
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

class CombatArea;
class CombatController;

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
protected:
    template <class Event>
    bool NotifyInternal(Event& arEvent);
public:
    template <class Event>
    void Notify(const Event& arEvent) { NotifyInternal(arEvent); }  // name inferred (public wrapper)
};

class CombatAreaChangedEvent
{
public:
    CombatAreaChangedEvent(Actor* apAttacker) : pAttacker(apAttacker) {}
    Actor* pAttacker;  // name inferred from the event construction
};

enum COMBAT_STANCE : unsigned int;

class CombatController : public CombatEventSource
{
public:
    // name inferred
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

class CombatArea : public NiRefObject
{
public:
    CombatController* pCombatController;  // name inferred
    TESForm* pForm;                       // name inferred
    AITimer Timer;                        // name inferred
    unsigned uiUnknown28;       // meaning unknown
    unsigned char uiUnknown2C;  // meaning unknown
    unsigned char uiUnknown2D;  // meaning unknown
};

namespace CombatMathUtilities
{
    class GenericShape
    {
    public:
        unsigned char pBuffer[160];  // real pdb field: raw shape storage, read through the per-type shape functions
    };
}

class CombatAreaShape : public CombatArea
{
protected:
    CombatMathUtilities::GenericShape Shape;
    void SetShape(const CombatMathUtilities::GenericShape& arShape);
};

// src: PC_PDB_2019 0x140ffbac0
void CombatAreaShape::SetShape(const CombatMathUtilities::GenericShape& arShape)
{
    Shape = arShape;

    if (pCombatController && pCombatController->pActiveCombatArea == this)
    {
        pCombatController->Notify(CombatAreaChangedEvent(CombatHandlePtr<Actor>(
            pCombatController->GetAttacker())));
    }
}
}   // namespace f4m_140ffbac0

// @f4 0x140ffbc10
namespace f4m_140ffbc10 {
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

class NiPoint3;
class CombatArea;
class CombatController;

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
protected:
    template <class Event>
    bool NotifyInternal(Event& arEvent);
public:
    template <class Event>
    void Notify(const Event& arEvent) { NotifyInternal(arEvent); }  // name inferred (public wrapper)
};

class CombatAreaChangedEvent
{
public:
    CombatAreaChangedEvent(Actor* apAttacker) : pAttacker(apAttacker) {}
    Actor* pAttacker;  // name inferred from the event construction
};

enum COMBAT_STANCE : unsigned int;

class CombatController : public CombatEventSource
{
public:
    // name inferred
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

class CombatArea : public NiRefObject
{
public:
    CombatController* pCombatController;  // name inferred
    TESForm* pForm;                       // name inferred
    AITimer Timer;                        // name inferred
    unsigned uiUnknown28;       // meaning unknown
    unsigned char uiUnknown2C;  // meaning unknown
    unsigned char uiUnknown2D;  // meaning unknown
};

namespace CombatMathUtilities
{
    class GenericShape
    {
    public:
        void SetLocation(const NiPoint3& arLocation);  // name inferred
        unsigned short uiShapeID;    // name inferred
        unsigned char uiShapeType;   // name inferred
    };
}

// Per shape type, a row of eight operation functions; entry 2 sets the location (guess from this use).
typedef void (*ShapeSetLocationFunc)(CombatMathUtilities::GenericShape&, const NiPoint3&);
extern ShapeSetLocationFunc (*DAT_145a5cf48)[8];

inline void CombatMathUtilities::GenericShape::SetLocation(const NiPoint3& arLocation)
{
    if (uiShapeType < 0xff)
        DAT_145a5cf48[uiShapeType][2](*this, arLocation);
}

class CombatAreaShape : public CombatArea
{
protected:
    CombatMathUtilities::GenericShape Shape;
    void SetShapeLocation(const NiPoint3& arShapeLocation);
};

// src: PC_PDB_2019 0x140ffbc10
void CombatAreaShape::SetShapeLocation(const NiPoint3& arShapeLocation)
{
    Shape.SetLocation(arShapeLocation);

    if (pCombatController && pCombatController->pActiveCombatArea == this)
    {
        pCombatController->Notify(CombatAreaChangedEvent(CombatHandlePtr<Actor>(
            pCombatController->GetAttacker())));
    }
}
}   // namespace f4m_140ffbc10

// @f4 0x140ffbcf0
namespace f4m_140ffbcf0 {
class TESObjectREFR;
class TESForm {
public:
    void** vtable;
    TESObjectREFR* AsReference() {
        typedef TESObjectREFR* (*GetReference)(TESForm*);
        return reinterpret_cast<GetReference>(vtable[0x198/8])(this);
    }
};
class TESObjectREFR {
public:
    TESForm* GetSpace() const;
    unsigned char formState[0x28];
    unsigned int handleFlags;
};
class CombatController;
extern unsigned int DAT_1438cce04;
extern float DAT_145ac7a08;
template<int IndexBits,int AgeBits> class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : value(0) {}
    BSUntypedPointerHandle(unsigned int v) : value(v) {}
    unsigned int value;
};
template<class T,class Base=BSUntypedPointerHandle<21,5> > class BSPointerHandle;
class HandleManager;
template<class T,class Manager> class BSPointerHandleManagerInterface {
public:
    static BSPointerHandle<T> CreateHandle(T*);
};
template<class T,class Base> class BSPointerHandle : public Base {
public:
    BSPointerHandle() {}
    BSPointerHandle(unsigned int value) : Base(value) {}
    BSPointerHandle(const BSPointerHandle& other) : Base(other.value) {}
    static unsigned int ResolveValue(T* ref) {
        if (!ref || (ref->handleFlags & 0x3ff)) {
            BSPointerHandle handle = BSPointerHandleManagerInterface<T,HandleManager>::CreateHandle(ref);
            return handle.value;
        }
        return DAT_1438cce04;
    }
    BSPointerHandle(T* ref) : Base(ResolveValue(ref)) {}
    BSPointerHandle& operator=(const BSPointerHandle& other) { value=other.value; return *this; }
};
struct AITimer {
    AITimer() : fStartTime(-FLT_MAX),fTargetTime(-FLT_MAX) {}
    void Start(float duration) { fStartTime=DAT_145ac7a08; fTargetTime=duration; }
    float fStartTime,fTargetTime;
};
namespace CombatMathUtilities { class GenericShape { public: unsigned char pBuffer[160]; }; }
class CombatAreaShape {
public:
    CombatAreaShape(CombatController*,TESForm*,const CombatMathUtilities::GenericShape&);
    virtual ~CombatAreaShape();
    uint64_t referenceState;
    CombatController* controller;
    TESForm* owner;
    AITimer UpdateTimer;
    int priority;
    bool enabled,active;
    CombatMathUtilities::GenericShape Shape;
    TESForm* space;
};
class CombatAreaReference : public CombatAreaShape {
public:
    CombatAreaReference(CombatController*,TESForm*,const CombatMathUtilities::GenericShape&);
    virtual ~CombatAreaReference();
    BSPointerHandle<TESObjectREFR> hRef;
    AITimer UpdateRefTimer;
};
inline TESForm* ReferenceSpace(TESForm* form) {
    return form && form->AsReference() ? reinterpret_cast<TESObjectREFR*>(form)->GetSpace() : form;
}
// src: PC_PDB_2019 0x140ffbcf0
CombatAreaReference::CombatAreaReference(CombatController* controller,TESForm* form,const CombatMathUtilities::GenericShape& shape)
    : CombatAreaShape(controller,ReferenceSpace(form),shape)
{
    hRef = form ? BSPointerHandle<TESObjectREFR>(form->AsReference()) : BSPointerHandle<TESObjectREFR>(DAT_1438cce04);
    UpdateTimer.Start(0.25f);
}
}   // namespace f4m_140ffbcf0
