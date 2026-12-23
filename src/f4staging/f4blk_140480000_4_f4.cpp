// src/f4staging/f4blk_140480000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include <intrin.h>
#include "NiPoint3.h"

// @f4 0x140484af0
namespace f4m_140484af0 {
// src: PC_PDB_2019 0x140484af0 (TESFurniture::ForEachEnabledMarkerIndex<lambda>, TESObjectREFR_ExtraData.cpp)
// Calls the functor for every enabled furniture marker until it asks to stop. The functor used here looks for a
// marker that is used or reserved by an actor other than the given one.

// src: modding community (NiRefObject)
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    volatile long m_uiRefCount;   // 08
};

// src: PC_PDB_2019 (BSHandleRefObject: the low 10 bits of the count are references)
class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

// src: modding community (NiPointer<T>)
template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    NiPointer(const NiPointer& arPointer) : m_pObject(arPointer.m_pObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    unsigned int iHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle Untyped;
};

class HandleManager;

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static __declspec(noalias) bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arSmartPointer);
};

class Actor : public TESForm, public BSHandleRefObject
{
};

class TESObjectREFR
{
public:
    BSPointerHandle<Actor> GetMarkerUser(unsigned int auiIndex, bool abCheckReserved) const;
};

class ExtraReservedMarkers
{
public:
    BSPointerHandle<Actor> GetMarkerReserver(unsigned int auiIndex) const;
};

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorHandleManager;

// The lambda of the caller: is the marker taken by someone other than rpActor?
struct MarkerTakenByOtherFunctor
{
    TESObjectREFR* pRef;
    Actor*& rpActor;
    bool& rbTaken;
    ExtraReservedMarkers*& rpReserved;

    static __forceinline NiPointer<Actor> GetActor(const BSPointerHandle<Actor>& ahActor)
    {
        NiPointer<Actor> spActor;
        ActorHandleManager::GetSmartPointer(ahActor, spActor);
        return spActor;
    }

    BSContainer::ForEachResult operator()(unsigned int auiIndex)
    {
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        NiPointer<Actor> spUser = GetActor(pRef->GetMarkerUser(auiIndex, true));
        if (spUser && spUser != rpActor)
        {
            rbTaken = true;
            eResult = BSContainer::kStop;
        }
        else if (rpReserved)
        {
            NiPointer<Actor> spReserver = GetActor(rpReserved->GetMarkerReserver(auiIndex));
            if (spReserver && spReserver != rpActor)
            {
                rbTaken = true;
                eResult = BSContainer::kStop;
            }
        }
        return eResult;
    }
};

class TESFurniture
{
public:
    enum { MAX_MARKERS = 22 };

    bool GetMarkerEnabled(unsigned int auiIndex) const;
    void FUN_140484af0(MarkerTakenByOtherFunctor& arFunc) throw();
};

void TESFurniture::FUN_140484af0(MarkerTakenByOtherFunctor& arFunc) throw()
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (unsigned int i = 0; eResult == BSContainer::kContinue && i < MAX_MARKERS; ++i)
    {
        if (GetMarkerEnabled(i))
            eResult = arFunc(i);
    }
}
}   // namespace f4m_140484af0

// @f4 0x140484c20
namespace f4m_140484c20 {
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
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arOther) : m_handle(arOther.m_handle) {}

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

// src: PC_PDB_2019 (TESObjectCELL; the members up to the cell state)
// src: modding-community layout (the members)
class TESObjectCELL : public TESForm
{
public:
    void* fullNameComponent;    // 20  TESFullName (its virtual table pointer)
    void* fullName;             // 28  TESFullName (its string)
    uint64_t unk30;             // 30
    uint64_t unk38;             // 38
    uint16_t cellFlags;         // 40
    uint16_t cellGameFlags;     // 42
    uint8_t cellState;          // 44
};

class Actor;

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20, then the base sub-objects listed below)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    // src: PC_PDB_2019 0x14047bd90
    BSPointerHandle<Actor> GetMarkerUser(unsigned int auiMarkerIndex, bool abCheckForPlayer) const;

    // src: RTTI (further base sub-objects, each one virtual table pointer)
    void* activeGraphIfInactiveEventSink;   // 30  BSTEventSink<BSActiveGraphIfInactiveEvent>
    void* animationGraphEventSink;          // 38  BSTEventSink<BSAnimationGraphEvent>
    void* inventoryListEventSink;           // 40  BSTEventSink<BGSInventoryListEvent::Event>
    void* animationGraphManagerHolder;      // 48  IAnimationGraphManagerHolder
    void* keywordFormBase;                  // 50  IKeywordFormBase
    void* actorValueOwner;                  // 58  ActorValueOwner
    // src: RTTI (BSTEventSource<ActorValueEvents::ActorValueChangedEvent> base sub-object, 60 to b8)
    uint64_t unk60;                         // 60
    uint64_t unk68;                         // 68
    uint64_t unk70;                         // 70
    uint64_t unk78;                         // 78
    uint64_t unk80;                         // 80
    uint64_t unk88;                         // 88
    uint64_t unk90;                         // 90
    uint64_t unk98;                         // 98
    uint64_t unka0;                         // a0
    uint64_t unka8;                         // a8
    uint64_t unkb0;                         // b0
    // src: modding-community layout (the parent cell)
    TESObjectCELL* parentCell;              // b8
};

// src: RTTI (Actor: its TESObjectREFR base is at 0; its own members are not used here)
class Actor : public TESObjectREFR
{
};

// src: PC_PDB_2019 (NiPointer<Actor>)
// Holds the pointer only: the reference it stands for is dropped by BSScopedHandleRef below.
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
    // src: PC_PDB_2019 0x140023740
    static bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& pointer);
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

// src: PC_PDB_2019 (TaskQueueInterface; its members are not used here)
class TaskQueueInterface
{
public:
    // src: PC_PDB_2019 0x140d5fcf0
    void QueueStopInteractingQuick(BSPointerHandle<Actor> ahActor, bool abImmediate, bool abForce);
};

// src: reasoned name (the task queue the game hands its deferred jobs to)
extern TaskQueueInterface* DAT_145ac64f0;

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

// src: PC_PDB_2019 (the closure of a lambda in Shared/TESForms/World/TESObjectREFR_ExtraData.cpp that makes the
// user of a furniture marker stop interacting with it)
struct lambda_d6da41d18ea15e21aaa3a3bc7ee7b18a
{
    TESObjectREFR* pRef;

    BSContainer::ForEachResult operator()(unsigned int auiMarkerIndex) const
    {
        // Find the actor using this marker of the furniture reference.
        BSPointerHandle<Actor> hUser = pRef->GetMarkerUser(auiMarkerIndex, true);
        // Q14: the lookup fills a plain pointer and a second holder takes over the release; one holder handed
        // straight to GetSmartPointer keeps different registers and is 4 bytes shorter.
        NiPointer<Actor> spuser;
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hUser, spuser);
        BSScopedHandleRef<Actor> spactor(spuser);
        if (spactor) {
            // An actor in a cell of state 4 or 8 is told to stop interacting at once.
            TESObjectCELL* pCell = spactor->parentCell;
            if (pCell && (pCell->cellState == 4 || pCell->cellState == 8))
                DAT_145ac64f0->QueueStopInteractingQuick(hUser, true, false);
        }
        return BSContainer::kContinue;
    }
};

// src: PC_PDB_2019 (TESObjectACTI, the base of TESFurniture; its members are not used here)
class TESObjectACTI
{
};

// src: PC_PDB_2019 (TESFurniture: TESObjectACTI at 0; its own members are not used here)
class TESFurniture : public TESObjectACTI
{
public:
    // src: reasoned name (the number of interaction markers a furniture can have)
    enum { MAX_MARKERS = 22 };

    // src: PC_PDB_2019 0x140315170
    bool GetMarkerEnabled(unsigned int auiMarkerIndex) const;

    template <class F>
    void ForEachEnabledMarkerIndex(F& arFunc) const;
};

// Hands the index of every enabled marker of the furniture to the function.
// src: PC_PDB_2019 0x140484c20
template <>
void TESFurniture::ForEachEnabledMarkerIndex<lambda_d6da41d18ea15e21aaa3a3bc7ee7b18a>(
    lambda_d6da41d18ea15e21aaa3a3bc7ee7b18a& arFunc) const
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    unsigned int i = 0;
    // Q14: the answer is tested before the index; testing the index first lets the compiler move the test to the
    // end of the loop, 5 bytes shorter.
    while (eResult == BSContainer::kContinue && i < MAX_MARKERS) {
        // Only enabled markers are handed on; the function's answer decides whether to go on.
        if (GetMarkerEnabled(i))
            eResult = arFunc(i);
        ++i;
    }
}
}   // namespace f4m_140484c20

// @f4 0x140484d00
namespace f4m_140484d00 {
class HandleManager;
class TESObjectCELL;
class Actor;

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

class BGSKeyword;
class TBO_InstanceData;

// src: RTTI (IKeywordFormBase)
// src: modding-community layout (HasKeyword in virtual slot 1)
class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const;
};

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20, then the base sub-objects listed below)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    // src: PC_PDB_2019 0x14047bd90
    BSPointerHandle<Actor> GetMarkerUser(unsigned int auiMarkerIndex, bool abCheckForPlayer) const;

    // src: RTTI (further base sub-objects, each one virtual table pointer)
    void* activeGraphIfInactiveEventSink;   // 30  BSTEventSink<BSActiveGraphIfInactiveEvent>
    void* animationGraphEventSink;          // 38  BSTEventSink<BSAnimationGraphEvent>
    void* inventoryListEventSink;           // 40  BSTEventSink<BGSInventoryListEvent::Event>
    void* animationGraphManagerHolder;      // 48  IAnimationGraphManagerHolder
    IKeywordFormBase keywordFormBase;       // 50  IKeywordFormBase
    void* actorValueOwner;                  // 58  ActorValueOwner
    // src: RTTI (BSTEventSource<ActorValueEvents::ActorValueChangedEvent> base sub-object, 60 to b8)
    uint64_t unk60;                         // 60
    uint64_t unk68;                         // 68
    uint64_t unk70;                         // 70
    uint64_t unk78;                         // 78
    uint64_t unk80;                         // 80
    uint64_t unk88;                         // 88
    uint64_t unk90;                         // 90
    uint64_t unk98;                         // 98
    uint64_t unka0;                         // a0
    uint64_t unka8;                         // a8
    uint64_t unkb0;                         // b0
    // src: modding-community layout (the parent cell, then a 30-byte block: a 16-byte rotation, a 16-byte position
    // and the base object)
    TESObjectCELL* parentCell;              // b8
    NiPoint3 angle;                         // c0
    float unkcc;                            // cc
    NiPoint3 location;                      // d0
    float unkdc;                            // dc
    TESForm* pObjectReference;              // e0
    uint64_t unke8;                         // e8  the last 8 bytes of the block
    // src: PC_PDB_2019 (TESObjectREFR: the members from f0 on; the three pointers stand for LOADED_REF_DATA*,
    // BGSInventoryList* and BSTSmartPointer<ExtraDataList>)
    void* pLoadedData;                      // f0
    void* pInventoryList;                   // f8
    void* spExtraList;                      // 100
    uint16_t usRefScale;                    // 108
    uint8_t eModelState;                    // 10a
    bool bPredestroyed;                     // 10b
};

// src: PC_PDB_2019 (Actor: its TESObjectREFR base is at 0; its own members are not used here)
class Actor : public TESObjectREFR
{
};

// src: PC_PDB_2019 (ExtraReservedMarkers; its members are not used here)
class ExtraReservedMarkers
{
public:
    // src: PC_PDB_2019 0x1400b96a0
    BSPointerHandle<Actor> GetMarkerReserver(unsigned int auiMarkerIndex) const;
};

// src: PC_PDB_2019 (NiPointer<Actor>)
// Holds the pointer only: the reference it stands for is dropped by BSScopedHandleRef below.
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
    NiPointer<Actor> spactor;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(handle, spactor);
    return spactor;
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

// src: PC_PDB_2019 (TESObjectACTI, the base of TESFurniture: a form; its own members are not used here)
class TESObjectACTI : public TESForm
{
};

// src: PC_PDB_2019 (TESFurniture: TESObjectACTI at 0; its own members are not used here)
class TESFurniture : public TESObjectACTI
{
public:
    // src: reasoned name (the number of interaction markers a furniture can have)
    enum { MAX_MARKERS = 22 };

    // src: PC_PDB_2019 0x140315170
    bool GetMarkerEnabled(unsigned int auiMarkerIndex) const;
    // src: PC_PDB_2019 0x1403153f0
    BGSKeyword* GetMarkerActorMustHaveKeyword(unsigned int auiMarkerIndex);

    template <class F>
    void ForEachEnabledMarkerIndex(F& arFunc) const;
};

namespace
{
    // src: PC_PDB_2019 (`anonymous namespace'::CalculateFirstFreeMarkerFunctor in
    // Shared/TESForms/World/TESObjectREFR_ExtraData.cpp)
    struct CalculateFirstFreeMarkerFunctor
    {
        Actor* pActor;                          // 00  the actor looking for a marker, or none
        TESObjectREFR* pRef;                    // 08  the furniture reference
        int iMarker;                            // 10  the marker found so far, -1 while none
        ExtraReservedMarkers* pReservedMarkers; // 18  the marker reservations of the reference, or none

        BSContainer::ForEachResult operator()(unsigned int auiMarkerIndex)
        {
            BSContainer::ForEachResult eResult = BSContainer::kContinue;
            // Find the actor using this marker; when it is the given actor, its own marker is the answer.
            BSScopedHandleRef<Actor> spactor(LookupActorByHandle(pRef->GetMarkerUser(auiMarkerIndex, true)));
            if (spactor) {
                if (spactor == pActor) {
                    iMarker = auiMarkerIndex;
                    eResult = BSContainer::kStop;
                }
                return eResult;
            }
            // Otherwise find the actor that reserved it; a reservation by the given actor is the answer too.
            if (pReservedMarkers) {
                BSScopedHandleRef<Actor> spreserver(
                    LookupActorByHandle(pReservedMarkers->GetMarkerReserver(auiMarkerIndex)));
                if (spreserver) {
                    if (spreserver == pActor) {
                        iMarker = auiMarkerIndex;
                        eResult = BSContainer::kStop;
                    }
                    return eResult;
                }
            }
            // A free marker. With an actor, a marker whose required keyword the actor has is the answer, and the
            // first marker that requires no keyword is kept while the search goes on; without one, it is the answer.
            // Q14: the case with an actor comes first; testing for no actor first puts that case's stores in another
            // place and makes the function 5 bytes longer.
            if (pActor) {
                TESFurniture* pFurniture = static_cast<TESFurniture*>(pRef->pObjectReference);
                BGSKeyword* pKeyword = pFurniture->GetMarkerActorMustHaveKeyword(auiMarkerIndex);
                if (pKeyword) {
                    if (pActor->keywordFormBase.HasKeyword(pKeyword, 0)) {
                        iMarker = auiMarkerIndex;
                        eResult = BSContainer::kStop;
                    }
                } else if (iMarker == -1) {
                    iMarker = auiMarkerIndex;
                }
            } else {
                iMarker = auiMarkerIndex;
                eResult = BSContainer::kStop;
            }
            return eResult;
        }
    };
}

// Hands the index of every enabled marker of the furniture to the function.
// src: PC_PDB_2019 0x140484d00
template <>
void TESFurniture::ForEachEnabledMarkerIndex<CalculateFirstFreeMarkerFunctor>(
    CalculateFirstFreeMarkerFunctor& arFunc) const
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    unsigned int i = 0;
    // Q14: the answer is tested before the index; testing the index first lets the compiler move the test to the end
    // of the loop, 5 bytes shorter.
    while (eResult == BSContainer::kContinue && i < MAX_MARKERS) {
        // Only enabled markers are handed on; the function's answer decides whether to go on.
        if (GetMarkerEnabled(i))
            eResult = arFunc(i);
        ++i;
    }
}
}   // namespace f4m_140484d00

// @f4 0x140484e60
namespace f4m_140484e60 {
class HandleManager;
class TESObjectCELL;
class Actor;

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

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20, then the base sub-objects listed below)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    // src: PC_PDB_2019 0x14047bd90
    BSPointerHandle<Actor> GetMarkerUser(unsigned int auiMarkerIndex, bool abCheckForPlayer) const;

    // src: RTTI (further base sub-objects, each one virtual table pointer)
    void* activeGraphIfInactiveEventSink;   // 30  BSTEventSink<BSActiveGraphIfInactiveEvent>
    void* animationGraphEventSink;          // 38  BSTEventSink<BSAnimationGraphEvent>
    void* inventoryListEventSink;           // 40  BSTEventSink<BGSInventoryListEvent::Event>
    void* animationGraphManagerHolder;      // 48  IAnimationGraphManagerHolder
    void* keywordFormBase;                  // 50  IKeywordFormBase
    void* actorValueOwner;                  // 58  ActorValueOwner
    // src: RTTI (BSTEventSource<ActorValueEvents::ActorValueChangedEvent> base sub-object, 60 to b8)
    uint64_t unk60;                         // 60
    uint64_t unk68;                         // 68
    uint64_t unk70;                         // 70
    uint64_t unk78;                         // 78
    uint64_t unk80;                         // 80
    uint64_t unk88;                         // 88
    uint64_t unk90;                         // 90
    uint64_t unk98;                         // 98
    uint64_t unka0;                         // a0
    uint64_t unka8;                         // a8
    uint64_t unkb0;                         // b0
    // src: modding-community layout (the parent cell, then a 30-byte block: a 16-byte rotation, a 16-byte position
    // and the base object)
    TESObjectCELL* parentCell;              // b8
    NiPoint3 angle;                         // c0
    float unkcc;                            // cc
    NiPoint3 location;                      // d0
    float unkdc;                            // dc
    TESForm* pObjectReference;              // e0
    uint64_t unke8;                         // e8  the last 8 bytes of the block
    // src: PC_PDB_2019 (TESObjectREFR: the members from f0 on; the three pointers stand for LOADED_REF_DATA*,
    // BGSInventoryList* and BSTSmartPointer<ExtraDataList>)
    void* pLoadedData;                      // f0
    void* pInventoryList;                   // f8
    void* spExtraList;                      // 100
    uint16_t usRefScale;                    // 108
    uint8_t eModelState;                    // 10a
    bool bPredestroyed;                     // 10b
};

// src: PC_PDB_2019 (AIProcess)
class AIProcess
{
public:
    bool IsInstantInteractionInProgress() const;   // src: PC_PDB_2019 0x140e38a80
};

// src: PC_PDB_2019 (Actor: its TESObjectREFR base is at 0, the members start at 2d0)
class Actor : public TESObjectREFR
{
public:
    // src: PC_PDB_2019 (base sub-objects: MagicTarget at 110, ActorState at 128, six event sinks from 138,
    // IPostAnimationChannelUpdateFunctor at 168 and four event sources of 0x58 bytes each from 170)
    void* magicTarget;                      // 110  MagicTarget (its virtual table pointer)
    uint64_t unk118;                        // 118
    uint64_t unk120;                        // 120
    void* actorState;                       // 128  ActorState (its virtual table pointer)
    // src: modding-community layout (the two flag words of ActorState)
    uint32_t uiActorStateFlags08;           // 130
    uint32_t uiActorStateFlags0C;           // 134
    void* movementDataChangedEventSink;     // 138  BSTEventSink<BSMovementDataChangedEvent>
    void* transformDeltaEventSink;          // 140  BSTEventSink<BSTransformDeltaEvent>
    void* subGraphActivationUpdateSink;     // 148  BSTEventSink<BSSubGraphActivationUpdate>
    void* characterMoveFinishEventSink;     // 150  BSTEventSink<bhkCharacterMoveFinishEvent>
    void* nonSupportContactEventSink;       // 158  BSTEventSink<bhkNonSupportContactEvent>
    void* characterStateChangeEventSink;    // 160  BSTEventSink<bhkCharacterStateChangeEvent>
    void* postAnimationChannelUpdateFunctor;   // 168  IPostAnimationChannelUpdateFunctor
    // BSTEventSource<MovementMessageUpdateRequestImmediate>, 170 to 1c8
    uint64_t unk170;                        // 170
    uint64_t unk178;                        // 178
    uint64_t unk180;                        // 180
    uint64_t unk188;                        // 188
    uint64_t unk190;                        // 190
    uint64_t unk198;                        // 198
    uint64_t unk1a0;                        // 1a0
    uint64_t unk1a8;                        // 1a8
    uint64_t unk1b0;                        // 1b0
    uint64_t unk1b8;                        // 1b8
    uint64_t unk1c0;                        // 1c0
    // BSTEventSource<PerkValueEvents::PerkValueChangedEvent>, 1c8 to 220
    uint64_t unk1c8;                        // 1c8
    uint64_t unk1d0;                        // 1d0
    uint64_t unk1d8;                        // 1d8
    uint64_t unk1e0;                        // 1e0
    uint64_t unk1e8;                        // 1e8
    uint64_t unk1f0;                        // 1f0
    uint64_t unk1f8;                        // 1f8
    uint64_t unk200;                        // 200
    uint64_t unk208;                        // 208
    uint64_t unk210;                        // 210
    uint64_t unk218;                        // 218
    // BSTEventSource<PerkValueEvents::PerkEntryUpdatedEvent>, 220 to 278
    uint64_t unk220;                        // 220
    uint64_t unk228;                        // 228
    uint64_t unk230;                        // 230
    uint64_t unk238;                        // 238
    uint64_t unk240;                        // 240
    uint64_t unk248;                        // 248
    uint64_t unk250;                        // 250
    uint64_t unk258;                        // 258
    uint64_t unk260;                        // 260
    uint64_t unk268;                        // 268
    uint64_t unk270;                        // 270
    // BSTEventSource<ActorCPMEvent>, 278 to 2d0
    uint64_t unk278;                        // 278
    uint64_t unk280;                        // 280
    uint64_t unk288;                        // 288
    uint64_t unk290;                        // 290
    uint64_t unk298;                        // 298
    uint64_t unk2a0;                        // 2a0
    uint64_t unk2a8;                        // 2a8
    uint64_t unk2b0;                        // 2b0
    uint64_t unk2b8;                        // 2b8
    uint64_t unk2c0;                        // 2c0
    uint64_t unk2c8;                        // 2c8
    // src: PC_PDB_2019 (the members)
    uint32_t m_uFlags;                      // 2d0  NiTFlags<unsigned int,Actor>
    float fUpdateTargetTimer;               // 2d4
    NiPoint3 EditorLocCoord;                // 2d8
    NiPoint3 EditorLocRot;                  // 2e4
    TESForm* pEditorLocForm;                // 2f0
    void* pEditorLocation;                  // 2f8  BGSLocation*
    AIProcess* pCurrentProcess;             // 300
};

// src: PC_PDB_2019 (NiPointer<Actor>)
// Holds the pointer only: the reference it stands for is dropped by BSScopedHandleRef below.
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
    NiPointer<Actor> spactor;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(handle, spactor);
    return spactor;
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

namespace
{
    // src: PC_PDB_2019 (`anonymous namespace'::CheckFurnitureInteractingStateFunctor in
    // Shared/TESForms/World/TESObjectREFR_ExtraData.cpp)
    struct CheckFurnitureInteractingStateFunctor
    {
        TESObjectREFR* pRef;        // 00  the furniture reference
        bool bInteracting;          // 08  stays true while every marker user is interacting

        BSContainer::ForEachResult operator()(unsigned int auiMarkerIndex)
        {
            BSContainer::ForEachResult eResult = BSContainer::kContinue;
            // Find the actor using this marker of the furniture reference.
            // Q14: the lookup fills a plain pointer and the holder that drops the reference is made only once it is
            // known to be set; one holder made right after the lookup tests the pointer again before the release.
            NiPointer<Actor> spuser(LookupActorByHandle(pRef->GetMarkerUser(auiMarkerIndex, true)));
            if (spuser) {
                BSScopedHandleRef<Actor> spactor(spuser);
                // The actor counts as interacting when its process has no instant interaction running and its
                // actor state says it is in the furniture.
                AIProcess* pProcess = spactor->pCurrentProcess;
                bool bActorInteracting = pProcess && !pProcess->IsInstantInteractionInProgress()
                    && (spactor->uiActorStateFlags0C & 0xc0000) == 0x80000;
                bInteracting &= bActorInteracting;
            } else {
                // A marker without a user: the furniture is not fully in use, stop looking.
                bInteracting = false;
                eResult = BSContainer::kStop;
            }
            return eResult;
        }
    };
}

// src: PC_PDB_2019 (TESObjectACTI, the base of TESFurniture; its members are not used here)
class TESObjectACTI
{
};

// src: PC_PDB_2019 (TESFurniture: TESObjectACTI at 0; its own members are not used here)
class TESFurniture : public TESObjectACTI
{
public:
    // src: reasoned name (the number of interaction markers a furniture can have)
    enum { MAX_MARKERS = 22 };

    // src: PC_PDB_2019 0x140315170
    bool GetMarkerEnabled(unsigned int auiMarkerIndex) const;

    template <class F>
    void ForEachEnabledMarkerIndex(F& arFunc) const;
};

// Hands the index of every enabled marker of the furniture to the function.
// src: PC_PDB_2019 0x140484e60
template <>
void TESFurniture::ForEachEnabledMarkerIndex<CheckFurnitureInteractingStateFunctor>(
    CheckFurnitureInteractingStateFunctor& arFunc) const
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    unsigned int i = 0;
    // Q14: the answer is tested before the index; testing the index first moves the answer's test to the top of
    // the loop and the index test to its end.
    while (eResult == BSContainer::kContinue && i < MAX_MARKERS) {
        // Only enabled markers are handed on; the function's answer decides whether to go on.
        if (GetMarkerEnabled(i))
            eResult = arFunc(i);
        ++i;
    }
}
}   // namespace f4m_140484e60
