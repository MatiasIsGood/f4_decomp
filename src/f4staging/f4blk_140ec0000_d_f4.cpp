// src/f4staging/f4blk_140ec0000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSPointerHandle.h"
#include "BSHandleRefObject.h"

// @f4 0x140ecdaa0
namespace f4m_140ecdaa0 {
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
    Handle m_handle;
};

// src: RTTI (BSHandleRefObject; its NiRefObject base, which owns the virtual functions and the count, is folded in)
// src: modding-community layout (DeleteThis in virtual slot 1, the count at 08)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    // src: reasoned name (drops one reference, as DecRefCount does on the engine's other counted classes;
    // the low 10 bits of the count hold the references)
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;          // 08
};

// src: RTTI (TESBoundObject: TESForm at 0; 0x68 bytes)
// src: modding-community layout (the members)
class TESBoundObject : public TESForm
{
public:
    int16_t boundMin[3];        // 20  object bounds
    int16_t boundMax[3];        // 26
    uint32_t unk2C;             // 2c
    void* unk30;                // 30
    float unk38;                // 38
    uint32_t unk3C;             // 3c
    void* unk40;                // 40
    void* unk48;                // 48
    void* unk50;                // 50
    void* unk58;                // 58
    void* unk60;                // 60
};

// src: RTTI (TESActorBaseData, the actor base data component of TESNPC)
// src: modding-community layout (the actor base flags at 08)
class TESActorBaseData
{
public:
    virtual ~TESActorBaseData();        // 00

    uint32_t actorBaseFlags;            // 08  bit 7: the level is a multiple of the player's level
};

// src: RTTI (TESNPC: TESBoundObject at 0, TESActorBaseData at 68; its other members are not used here)
class TESNPC : public TESBoundObject, public TESActorBaseData
{
};

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20; its own members are not used here)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

// src: RTTI (Actor: its TESObjectREFR base is at 0)
class Actor : public TESObjectREFR
{
public:
    // src: PC_PDB_2019 0x140da4320
    TESNPC* GetNPC() const;
    // src: PC_PDB_2019 0x140df76a0
    void HandleUpdatePlayerLevel();
};

// src: PC_PDB_2019 (NiPointer<Actor>)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x140023870
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

// src: reasoned name (takes over the reference a handle lookup added and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : NiPointer<T>(arPointer) {}
    ~BSScopedHandleRef()
    {
        if (this->m_pObject)
            this->m_pObject->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: reasoned name (looks an actor up by its handle; the pointer comes back holding one reference)
inline NiPointer<Actor> LookupActorByHandle(const BSPointerHandle<Actor>& handle)
{
    NiPointer<Actor> spref;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(handle, spref);
    return spref;
}

// src: PC_PDB_2019 (BSContainer::ForEachResult, the answer of a for-each callback)
// src: modding-community layout (the two values)
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

// src: PC_PDB_2019 (CheckGetMatchesPCLevelVisitor; 1 byte, no members)
class CheckGetMatchesPCLevelVisitor
{
public:
    // src: reasoned body (lets every actor whose level follows the player's update it, then goes on to the next)
    BSContainer::ForEachResult operator()(const BSPointerHandle<Actor>& ahActor) const
    {
        // Q14: the lookup goes through an inline helper whose result is copied into the owning holder; a pointer
        // handed straight to GetSmartPointer and then to the holder gives two bytes more code.
        BSScopedHandleRef<Actor> spref(LookupActorByHandle(ahActor));
        if (spref) {
            TESNPC* pNPC = spref->GetNPC();
            // Q14: the flag is shifted down and tested as a byte; testing (actorBaseFlags & 0x80) tests the bit in
            // place and gives shorter code.
            if (pNPC && ((uint8_t)(pNPC->actorBaseFlags >> 7) & 1))
                spref->HandleUpdatePlayerLevel();
        }
        return BSContainer::kContinue;
    }
};

// src: PC_PDB_2019 (BSTArray<T,BSTArrayHeapAllocator>: the heap block at 00, then the count at 10)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    // src: reasoned name (walks the elements in order)
    struct const_iterator
    {
        const_iterator(const T* apElement) : pElement(apElement) {}
        bool operator!=(const const_iterator& arOther) const { return pElement != arOther.pElement; }
        const_iterator& operator++() { ++pElement; return *this; }
        const T& operator*() const { return *pElement; }

        const T* pElement;
    };

    // src: reasoned name (the first element, or null when the array is empty)
    // Q14: written as a null pointer that is set when the array has elements; the conditional expression
    // (size ? data : 0) builds the begin pointer in another order.
    const T* GetData() const
    {
        const T* pData = 0;
        if (size)
            pData = static_cast<const T*>(data);
        return pData;
    }

    const_iterator cbegin() const { return const_iterator(GetData()); }
    // Q14: the empty case comes first; with (size ? data + size : 0) the test is inverted and the blocks change places.
    const_iterator cend() const { return const_iterator(!size ? 0 : static_cast<const T*>(data) + size); }

    // src: reasoned body (calls the functor for every element until it asks to stop; the last answer is returned)
    template <class F>
    BSContainer::ForEachResult ForEach(const F& functor) const
    {
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        const_iterator it = cbegin();
        const_iterator itEnd = cend();
        for (; it != itEnd; ++it) {
            // Q14: the element is read through a const reference to the iterator; dereferencing the iterator
            // directly keeps it in a register, where the game keeps it on the stack and reloads it after the release.
            const const_iterator& itCurrent = it;
            eResult = functor(*itCurrent);
            if (eResult != BSContainer::kContinue)
                break;
        }
        return eResult;
    }
};

// src: PC_PDB_2019 (ProcessLists; 0x218 bytes, only the members up to the ones used here)
class ProcessLists
{
public:
    template <class Visitor>
    BSContainer::ForEachResult ForAllActors(const Visitor& aVisitor) const;

    void* pEventSinkVtbl;                                           // 00  BSTEventSink<PositionPlayerEvent>
    uint64_t uiSingletonPad;                                        // 08  BSTSingletonSDM base
    void* MovementSyncSema;                                         // 10
    float fCrimeUpdateTimer;                                        // 18
    float fRemoveExcessDeadTimer;                                   // 1c
    int iNumberHighActors;                                          // 20
    int iNumberFullyEnabledHighActors;                              // 24
    int iCrimeNumber;                                               // 28
    BSPointerHandle<Actor> hStatdetect;                             // 2c
    bool bRunDetection;                                             // 30
    bool bShowDetectionStats;                                       // 31
    bool bProcessHigh;                                              // 32
    bool bProcessLow;                                               // 33
    bool bProcessMHigh;                                             // 34
    bool bProcessMLow;                                              // 35
    bool bProcessSche;                                              // 36
    bool bShowSubtitle;                                             // 37
    bool bUpdatingLowList;                                          // 38
    float fSecondsPassedNoProcess;                                  // 3c
    BSTArray<BSPointerHandle<Actor> > HighActorHandleArray;         // 40
    BSTArray<BSPointerHandle<Actor> > LowActorHandleArray;          // 58
    BSTArray<BSPointerHandle<Actor> > MiddleHighActorHandleArray;   // 70
    BSTArray<BSPointerHandle<Actor> > MiddleLowActorHandleArray;    // 88
    BSTArray<BSPointerHandle<Actor> >* AllProcessArrays[4];         // a0  the four arrays above
};

// src: PC_PDB_2019 0x140ecdaa0
// Hands every actor of the four process lists to the visitor, until the visitor asks to stop.
template <>
BSContainer::ForEachResult ProcessLists::ForAllActors<CheckGetMatchesPCLevelVisitor>(
    const CheckGetMatchesPCLevelVisitor& aVisitor) const
{
    // Q14: the count is tested before the visitor's answer; with the answer tested first, or with a plain loop over
    // the four lists that returns early, the loop is laid out differently.
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (uint32_t i = 0; i < 4 && eResult == BSContainer::kContinue; ++i)
        eResult = AllProcessArrays[i]->ForEach(aVisitor);
    return eResult;
}
}   // namespace f4m_140ecdaa0

// @f4 0x140ecddd0
namespace f4m_140ecddd0 {
class HandleManager;

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 0x20)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

// src: RTTI (MovementControllerNPC: intrusive ref count at +8)
class MovementControllerNPC
{
public:
    virtual ~MovementControllerNPC();
    // src: PC_PDB_2019 0x140f28da0
    bool GetControlsDriven() const;

    void IncRef() { _InterlockedIncrement(&uiRefCount); }
    void DecRef()
    {
        if (_InterlockedDecrement(&uiRefCount) == 0)
            delete this;
    }

    long uiRefCount;
};

// src: PC_PDB_2019 (BSTSmartPointerIntrusiveRefCount)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Acquire(T* apObj)
    {
        if (apObj)
            apObj->IncRef();
    }
    static void Release(T* apObj)
    {
        if (apObj)
            apObj->DecRef();
    }
};

// src: PC_PDB_2019 (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>)
template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer(const BSTSmartPointer& arOther) : pObject(arOther.pObject)
    {
        RefManager<T>::Acquire(arOther.pObject);
    }
    ~BSTSmartPointer()
    {
        RefManager<T>::Release(pObject);
    }

    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }

    T* pObject;
};

// src: PC_PDB_2019 (Actor)
class Actor : public TESObjectREFR
{
public:
    // src: PC_PDB_2019 0x140dadbf0
    const BSTSmartPointer<MovementControllerNPC>& QMovementControllerNPC() const;
    // src: PC_PDB_2019 0x140d99110
    bool MoveToSafePoint(bool abForce);
};

// src: PC_PDB_2019 (NiPointer<T>)
template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            if (apObject)
                apObject->IncRefCount();
            T* pOld = m_pObject;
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

struct HandleEntry
{
    uint32_t uiFlags;
    uint32_t uiPad;
    BSHandleRefObject* pObject;
};

extern HandleEntry DAT_1438cd030[];

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arSmartPointer);
};

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle,
    NiPointer<T>& arSmartPointer)
{
    uint32_t uiHandle = arHandle.iBits;
    if (uiHandle != 0)
    {
        uint32_t uiIndex = uiHandle & 0x1FFFFF;
        uint32_t uiAge = uiHandle & 0x3E00000;
        HandleEntry& rEntry = DAT_1438cd030[uiIndex];
        BSHandleRefObject* pObj = rEntry.pObject;
        arSmartPointer = pObj ? static_cast<T*>(pObj) : 0;
        uint32_t uiEntryFlags = rEntry.uiFlags;
        if ((uiEntryFlags & 0x04000000) && (uiEntryFlags & 0x3E00000) == uiAge)
        {
            if ((static_cast<uint32_t>(arSmartPointer.m_pObject->m_uiRefCount) >> 11) == uiIndex)
            {
                return arSmartPointer != 0;
            }
        }
        arHandle.iBits = 0;
        arSmartPointer = 0;
        return arSmartPointer != 0;
    }
    arSmartPointer = 0;
    return arSmartPointer != 0;
}

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

struct lambda_5f30213e88f720f5c33feba8a09438bf
{
};

template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* apCurrent) : pCurrent(apCurrent) {}

    T& operator*() const { return *pCurrent; }
    BSTArrayIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& arOther) const { return pCurrent != arOther.pCurrent; }

    T* pCurrent;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<const T> const_iterator;

    const_iterator begin() const
    {
        const T* p = 0;
        if (size != 0)
            p = static_cast<const T*>(this->data);
        return const_iterator(p);
    }

    const_iterator end() const
    {
        return const_iterator(size == 0 ? 0 : static_cast<const T*>(this->data) + size);
    }

    template <class F>
    BSContainer::ForEachResult ForEach(const F& functor) const;
};

// src: PC_PDB_2019 0x140ecddd0
template <>
template <>
BSContainer::ForEachResult
BSTArray<ActorHandle, BSTArrayHeapAllocator>::ForEach<lambda_5f30213e88f720f5c33feba8a09438bf>(
    const lambda_5f30213e88f720f5c33feba8a09438bf& functor) const
{
    (void)functor;
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    const_iterator it = begin();
    const_iterator itEnd = end();
    for (; it != itEnd; ++it)
    {
        ActorHandle hActor = *it;
        NiPointer<Actor> spActor;
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hActor, spActor);
        if (spActor)
        {
            BSTSmartPointer<MovementControllerNPC> spController = spActor->QMovementControllerNPC();
            if (!spController || !spController->GetControlsDriven())
                spActor->MoveToSafePoint(false);
        }
    }
    return eResult;
}
}   // namespace f4m_140ecddd0
