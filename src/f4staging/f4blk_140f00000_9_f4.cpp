// src/f4staging/f4blk_140f00000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include <intrin.h>
#include "BSTArray.h"
#include "NiPoint3.h"
#include "BSSpinLock.h"
#include "Setting.h"
#include <new>
#include <type_traits>

// @f4 0x140f09430
namespace f4m_140f09430 {
// An object that handles can point at; the low 10 bits of its count are references.  src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)) & 0x3ff) == 0) {
            DeleteThis();
        }
    }

    uint32_t uiRefCount;
};

// A placed reference.  src: PC_PDB_2019 (TESObjectREFR bases)
class TESObjectREFR : public TESForm, public BSHandleRefObject {
};

// A smart pointer that holds a reference.  src: PC_PDB_2019 (NiPointer)
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject) {
                apObject->IncRefCount();
            }
            m_pObject = apObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// A handle: 21 bits of entry index, then 5 bits of age.  src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int I, int J>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : iBits(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : iBits(aRhs.iBits) {}

    unsigned int iBits;
};

// A handle to an object.  src: PC_PDB_2019 (BSPointerHandle)
template <class T, class Handle>
class BSPointerHandle : public Handle {
};

// The table of objects that handles point at.  src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >
template <class Handle>
class BSPointerHandleManager {
public:
    // src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::Entry
    struct Entry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

// src: PC_PDB_2019 HandleManager
class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> > {
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries.  src: PC_PDB_2019 (static member)
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry DAT_1438cd030[];

// Turns handles into objects.  src: PC_PDB_2019 BSPointerHandleManagerInterface
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

// Points the smart pointer at the handle's object, or at nothing when the handle is null or stale.
// src: PC_PDB_2019 0x140023870 (Actor), 0x14000ac90 (TESObjectREFR)
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = DAT_1438cd030[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// Points the smart pointer at the handle's object; a stale handle is cleared.
// src: PC_PDB_2019 0x14000ab60 (TESObjectREFR)
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = DAT_1438cd030[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}


// An actor.  src: RTTI (Actor)
class Actor : public TESObjectREFR {
public:
    void ClearPath();
};


// A position in a BSTArray of actor handles.
class Unknown140f09430Iterator {
public:
    explicit Unknown140f09430Iterator(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >* apItem) : pItem(apItem) {}
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >*& Get() { return pItem; }
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >& operator*() const { return *pItem; }
    Unknown140f09430Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown140f09430Iterator& arOther) const { return pItem != arOther.pItem; }

    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >* pItem;
};

// BSTArray<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocator>.  src: PC_PDB_2019 (layout)
class Unknown140f09430HandleArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    Unknown140f09430Iterator begin()
    {
        BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >* pFirst = nullptr;
        if (size) {
            pFirst = static_cast<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >*>(data);
        }
        return Unknown140f09430Iterator(pFirst);
    }
    Unknown140f09430Iterator end()
    {
        BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >* pLast;
        if (size == 0) {
            pLast = nullptr;
        } else {
            pLast = static_cast<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >*>(data) + size;
        }
        return Unknown140f09430Iterator(pLast);
    }
};

// src: PC_PDB_2019 BSSemaphoreBase
class BSSemaphoreBase {
public:
    void* hSemaphore;
};

// src: PC_PDB_2019 BSSemaphore
class BSSemaphore : public BSSemaphoreBase {
};

// Event sink interface.  src: RTTI
template <class T>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};

struct PositionPlayerEvent;

// The singleton bases.  src: RTTI (BSTSingletonSDM, BSTSingletonSDMBase, BSTSDMTraits, BSTSingletonSDMOpStaticBuffer)
template <class T>
struct BSTSingletonSDMOpStaticBuffer {
};

template <class T, class Op>
struct BSTSDMTraits {
};

template <class Traits, class Op>
struct BSTSingletonSDMBase : Traits, Op {
};

template <class T, template <class> class Op>
struct BSTSingletonSDM : BSTSingletonSDMBase<BSTSDMTraits<T, Op<T> >, Op<T> > {
};

// The lists of actors by process level.  src: PC_PDB_2019 ProcessLists (layout)
class ProcessLists : public BSTEventSink<PositionPlayerEvent>, public BSTSingletonSDM<ProcessLists, BSTSingletonSDMOpStaticBuffer> {
public:
    void TurnOffMovementinHigh();

    BSSemaphore MovementSyncSema;
    float fCrimeUpdateTimer;
    float fRemoveExcessDeadTimer;
    int iNumberHighActors;
    int iNumberFullyEnabledHighActors;
    int iCrimeNumber;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hStatdetect;
    bool bRunDetection;
    bool bShowDetectionStats;
    bool bProcessHigh;
    bool bProcessLow;
    bool bProcessMHigh;
    bool bProcessMLow;
    bool bProcessSche;
    bool bShowSubtitle;
    bool bUpdatingLowList;
    float fSecondsPassedNoProcess;
    Unknown140f09430HandleArray HighActorHandleArray;
};

// Clears the path of every high-process actor.
// src: PC_PDB_2019 0x140f09430
void ProcessLists::TurnOffMovementinHigh()
{
    for (BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hactor : HighActorHandleArray) {
        NiPointer<Actor> spactor;
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hactor, spactor);
        if (spactor) {
            spactor->ClearPath();
        }
    }
}
}   // namespace f4m_140f09430

// @f4 0x140f09680
namespace f4m_140f09680 {
class BGSLocation;
class AIProcess;
class HandleManager;
class TESObjectCELL;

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

    // src: reasoned name (drops one reference; the low 10 bits of the count hold the references)
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;          // 08
};

// src: RTTI (IAnimationGraphManagerHolder)
class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
};

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20, then the base sub-objects listed below)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    // src: RTTI (further base sub-objects, each one virtual table pointer)
    void* activeGraphIfInactiveEventSink;   // 30  BSTEventSink<BSActiveGraphIfInactiveEvent>
    void* animationGraphEventSink;          // 38  BSTEventSink<BSAnimationGraphEvent>
    void* inventoryListEventSink;           // 40  BSTEventSink<BGSInventoryListEvent::Event>
    IAnimationGraphManagerHolder animationGraphManagerHolder;   // 48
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
    // src: modding-community layout (the parent cell, then a 16-byte rotation and a 16-byte position)
    TESObjectCELL* parentCell;              // b8
    NiPoint3 angle;                         // c0
    float unkcc;                            // cc
    NiPoint3 location;                      // d0
    float unkdc;                            // dc
    // src: PC_PDB_2019 (TESObjectREFR is 0x110 bytes: the first base sub-object of Actor after it starts at 110)
    uint64_t unke0;                         // e0
    uint64_t unke8;                         // e8
    uint64_t unkf0;                         // f0
    uint64_t unkf8;                         // f8
    uint64_t unk100;                        // 100
    uint64_t unk108;                        // 108
};

// src: PC_PDB_2019 (Actor: its TESObjectREFR base is at 0, the members start at 2d0)
class Actor : public TESObjectREFR
{
public:
    // src: PC_PDB_2019 0x140d828a0
    bool IsAlarmed();

    // src: PC_PDB_2019 (base sub-objects: MagicTarget at 110, ActorState at 128, six event sinks from 138,
    // IPostAnimationChannelUpdateFunctor at 168 and four event sources of 0x58 bytes each from 170)
    void* magicTarget;                      // 110  MagicTarget (its virtual table pointer)
    uint64_t unk118;                        // 118
    uint64_t unk120;                        // 120
    void* actorState;                       // 128  ActorState (its virtual table pointer)
    uint64_t unk130;                        // 130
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
    BGSLocation* pEditorLocation;           // 2f8
    AIProcess* pCurrentProcess;             // 300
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

// src: reasoned name (looks an actor up by its handle; the pointer comes back holding one reference)
inline NiPointer<Actor> LookupActorByHandle(BSPointerHandle<Actor>& handle)
{
    NiPointer<Actor> spactor;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(handle, spactor);
    return spactor;
}

// src: PC_PDB_2019 (BSTArrayIterator<T>: the element pointer)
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

// src: PC_PDB_2019 (BSTArray<T,Allocator>: the allocator at 0, BSTArrayBase with the count at 10)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    // src: reasoned name (the first element, or no element when the array is empty)
    iterator GetFirst()
    {
        T* p = 0;
        if (size != 0)
            p = static_cast<T*>(this->data);
        return iterator(p);
    }
    // src: reasoned name (one past the last element, or no element when the array is empty)
    iterator GetPastLast() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data) + size); }
};


// src: PC_PDB_2019 (ProcessLists; 0x218 bytes, only the members up to the ones used here)
class ProcessLists
{
public:
    bool GetAlarmRunningOnPlayer() const;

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

// src: PC_PDB_2019 0x140f09680
// Tells whether any actor of the four process lists is an alarmed one with flag bit 30 set.
bool ProcessLists::GetAlarmRunningOnPlayer() const
{
    bool bAlarm = false;

    // Walk the four process lists.
    for (auto pArray : AllProcessArrays)
    {
        if (!pArray)
            continue;

        // Walk the handles of the actors in this list.
        for (auto it = pArray->GetFirst(), itEnd = pArray->GetPastLast(); it != itEnd; ++it)
        {
            // Q14: the element is read through a const reference to the iterator; dereferencing the iterator
            // directly keeps it in a register, where the game keeps it on the stack and reloads it after the release.
            const BSTArray<BSPointerHandle<Actor> >::iterator& itCurrent = it;
            BSPointerHandle<Actor> hactor = *itCurrent;

            // Look the actor up by its handle.
            // Q14: the lookup goes through an inline helper whose result is copied into the owning holder; a holder
            // handed straight to GetSmartPointer keeps other stack slots and gives other registers their roles.
            BSScopedHandleRef<Actor> spactor(LookupActorByHandle(hactor));

            // An actor with flag bit 30 set that is alarmed ends the search.
            // Q14: the bit is shifted down and tested as a byte; a mask test on the whole flags word is one byte
            // shorter.
            if (spactor && ((uint8_t)(spactor->m_uFlags >> 30) & 1) && spactor->IsAlarmed())
            {
                bAlarm = true;
                break;
            }
        }
    }
    return bAlarm;
}
}   // namespace f4m_140f09680

// @f4 0x140f097d0
namespace f4m_140f097d0 {
class Actor;
class TESObjectREFR;
class AIProcess;
class TESForm;
class BGSLocation;
class Crime;
class BSTempEffect;
class MuzzleFlash;
struct PositionPlayerEvent;

// src: PC_PDB_2019 (array layout and element types)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    enum { InvalidIndex = 0xFFFFFFFFu };

    uint32_t Find(const T& item) const {
        uint32_t index = InvalidIndex;
        for (uint32_t i = 0; i < size && index == InvalidIndex; ++i) {
            if (static_cast<const T*>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void PushBack(const T& item) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        const uint32_t index = AddUninitialized(allocator, capacity, sizeof(T));
        if (index != InvalidIndex)
            new (static_cast<T*>(data) + index) T(item);
    }
};

// src: PC_PDB_2019 (handle types in ProcessLists and TESObjectREFR)
template <unsigned IndexBits, unsigned GenerationBits>
class BSUntypedPointerHandle {
public:
    uint32_t handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle {
public:
    BSPointerHandle() : handle() {}

    bool operator==(const BSPointerHandle& rhs) const {
        return handle.handle == rhs.handle.handle;
    }

    Handle handle;
};

// src: PC_PDB_2019 (base layout and GetHandle return type)
class TESForm {
public:
    virtual ~TESForm();
    void SetNeedToChangeProcess(bool needToChange);
};

class TESObjectREFR : public TESForm {
public:
    BSPointerHandle<TESObjectREFR> GetHandle();

private:
    std::aligned_storage<264, 8>::type referenceState;
};

// src: PC_PDB_2019 (base layouts preceding the fields used here)
class MagicTarget {
    std::aligned_storage<24, 8>::type magicTargetState;
};

class ActorState {
    std::aligned_storage<16, 8>::type actorState;
};

template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};

template <class Event>
class BSTEventSource {
    BSSpinLock lock;
    BSTArray<BSTEventSink<Event>*> sinks;
    BSTArray<BSTEventSink<Event>*> pendingRegisters;
    BSTArray<BSTEventSink<Event>*> pendingUnregisters;
    bool notifying;
};

class IPostAnimationChannelUpdateFunctor {
public:
    virtual ~IPostAnimationChannelUpdateFunctor();
};

struct BSMovementDataChangedEvent;
struct BSTransformDeltaEvent;
struct BSSubGraphActivationUpdate;
struct bhkCharacterMoveFinishEvent;
struct bhkNonSupportContactEvent;
struct bhkCharacterStateChangeEvent;
struct MovementMessageUpdateRequestImmediate;
namespace PerkValueEvents {
struct PerkValueChangedEvent;
struct PerkEntryUpdatedEvent;
}
struct ActorCPMEvent;

// src: PC_PDB_2019 (Actor base classes and fields)
class Actor
    : public TESObjectREFR,
      public MagicTarget,
      public ActorState,
      public BSTEventSink<BSMovementDataChangedEvent>,
      public BSTEventSink<BSTransformDeltaEvent>,
      public BSTEventSink<BSSubGraphActivationUpdate>,
      public BSTEventSink<bhkCharacterMoveFinishEvent>,
      public BSTEventSink<bhkNonSupportContactEvent>,
      public BSTEventSink<bhkCharacterStateChangeEvent>,
      public IPostAnimationChannelUpdateFunctor,
      public BSTEventSource<MovementMessageUpdateRequestImmediate>,
      public BSTEventSource<PerkValueEvents::PerkValueChangedEvent>,
      public BSTEventSource<PerkValueEvents::PerkEntryUpdatedEvent>,
      public BSTEventSource<ActorCPMEvent> {
public:
    // src: reasoned name from the flag set when adding an actor to the list
    enum { InTempChangeList = 0x200 };

    // The base reference is the primary polymorphic subobject.
    uint32_t m_uFlags;
    float fUpdateTargetTimer;
    float EditorLocCoord[3];
    float EditorLocRot[3];
    TESForm* pEditorLocForm;
    BGSLocation* pEditorLocation;
    AIProcess* pCurrentProcess;
};

// src: PC_PDB_2019 (ProcessLists base classes and member layout)
class BSSemaphore {
    void* semaphore;
};

class BSTSingletonSDMOpStaticBuffer;

template <class T, class Policy>
class BSTSingletonSDM {
    bool initialized;
};

template <class T>
class NiPointer {
    T* object;
};

class ProcessLists
    : public BSTEventSink<PositionPlayerEvent>,
      public BSTSingletonSDM<ProcessLists, BSTSingletonSDMOpStaticBuffer> {
public:
    void AddActorToTempChangeList(Actor* apActor);

private:
    BSSemaphore MovementSyncSema;
    float fCrimeUpdateTimer;
    float fRemoveExcessDeadTimer;
    int iNumberHighActors;
    int iNumberFullyEnabledHighActors;
    int iCrimeNumber;
    BSPointerHandle<Actor> hStatdetect;
    bool bRunDetection;
    bool bShowDetectionStats;
    bool bProcessHigh;
    bool bProcessLow;
    bool bProcessMHigh;
    bool bProcessMLow;
    bool bProcessSche;
    bool bShowSubtitle;
    bool bUpdatingLowList;
    float fSecondsPassedNoProcess;
    BSTArray<BSPointerHandle<Actor> > HighActorHandleArray;
    BSTArray<BSPointerHandle<Actor> > LowActorHandleArray;
    BSTArray<BSPointerHandle<Actor> > MiddleHighActorHandleArray;
    BSTArray<BSPointerHandle<Actor> > MiddleLowActorHandleArray;
    BSTArray<BSPointerHandle<Actor> >* AllProcessArrays[4];
    BSSimpleList<Crime*>* GlobalCrimeListArray[7];
    BSTArray<NiPointer<BSTempEffect> > GlobalTempEffectA;
    BSSpinLock GlobalEffectsLock;
    BSTArray<NiPointer<BSTempEffect> > MagicEffectA;
    BSSpinLock MagicEffectsLock;
    BSTArray<NiPointer<BSTempEffect> > InterfaceEffectA;
    BSSpinLock InterfaceEffectsLock;
    BSSimpleList<MuzzleFlash*> ReferenceMuzzleFlashList;
    BSTArray<BSPointerHandle<TESObjectREFR> > TempShouldMoveArray;
};

extern BSSpinLock DAT_145ac8ec8;  // src: PC_PDB_2019 (TempChangeListLock)

// src: reasoned name for the memory context used by the temporary change list
enum MEM_CONTEXT { TempChangeListMemoryContext = 0x70 };

// src: PC_PDB_2019 (AutoMemContext)
class AutoMemContext {
public:
    explicit AutoMemContext(MEM_CONTEXT context)
        : previousContext(DAT_146a8c9c0) {
        DAT_146a8c9c0 = context;
    }

    ~AutoMemContext() { DAT_146a8c9c0 = previousContext; }

private:
    uint32_t previousContext;
};

// src: PC_PDB_2019 0x140f097d0
void ProcessLists::AddActorToTempChangeList(Actor* apActor) {
    BSAutoLock<BSSpinLock> lock(&DAT_145ac8ec8);
    BSPointerHandle<TESObjectREFR> hactor = apActor->GetHandle();

    if (TempShouldMoveArray.Find(hactor) == TempShouldMoveArray.InvalidIndex &&
        apActor->pCurrentProcess) {
        AutoMemContext context(TempChangeListMemoryContext);

        apActor->SetNeedToChangeProcess(true);
        TempShouldMoveArray.PushBack(hactor);
        apActor->m_uFlags |= Actor::InTempChangeList;

    }

}
}   // namespace f4m_140f097d0

// @f4 0x140f09e60
namespace f4m_140f09e60 {
class Actor;
class TESObjectREFR;
inline bool IsBitSet(unsigned int auiFlags, unsigned int auiBit) {
  return ((auiFlags >> auiBit) & 1) != 0;
}

class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  void IncRefCount() {
    _InterlockedIncrement(reinterpret_cast<long *>(&uiRefCount));
  }
  void DecRefCount() {
    if ((_InterlockedDecrement(reinterpret_cast<long *>(&uiRefCount)) &
         0x3ff) == 0) {
      DeleteThis();
    }
  }
  uint32_t uiRefCount;
};

template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(nullptr) {}
  ~NiPointer() {
    if (m_pObject) {
      m_pObject->DecRefCount();
    }
  }
  NiPointer &operator=(T *apObject) {
    T *pOld = m_pObject;
    if (pOld != apObject) {
      if (apObject) {
        apObject->IncRefCount();
      }
      m_pObject = apObject;
      if (pOld) {
        pOld->DecRefCount();
      }
    }
    return *this;
  }
  NiPointer &operator=(const NiPointer &arOther) {
    return *this = arOther.m_pObject;
  }
  T *operator->() const { return m_pObject; }
  operator T *() const { return m_pObject; }
  T *m_pObject;
};

template <int I, int J> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle() : iBits(0) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs)
      : iBits(aRhs.iBits) {}
  unsigned int iBits;
};

template <class T, class Handle> class BSPointerHandle : public Handle {};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;

template <class Handle> class BSPointerHandleManager {
public:
  struct Entry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};

class HandleManager
    : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5>> {};

extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry
    DAT_1438cd030[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool
  GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
                  NiPointer<T> &spSmartPointerOut);
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
      NiPointer<T> &spSmartPointerOut);
};

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
    NiPointer<T> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry &rEntry =
        DAT_1438cd030[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.m_pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
      aHandle.iBits = 0;
      spSmartPointerOut = nullptr;
    }
  } else {
    spSmartPointerOut = nullptr;
  }
  return spSmartPointerOut.m_pObject != nullptr;
}

typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorManager;

class BSTArrayIteratorBase {
public:
  ~BSTArrayIteratorBase() {}
};

template <class T> struct BSTArrayIterator : BSTArrayIteratorBase {
  T *pCurrent;
  explicit BSTArrayIterator(T *p) : pCurrent(p) {}
  T &operator*() const { return *pCurrent; }
  BSTArrayIterator &operator++() {
    ++pCurrent;
    return *this;
  }
  bool operator!=(const BSTArrayIterator &arOther) const {
    return pCurrent != arOther.pCurrent;
  }
};

template <class T> struct BSTArray : BSTArrayHeapAllocator, BSTArrayBase {
  typedef BSTArrayIterator<T> Iterator;
  Iterator begin() { return Iterator(!size ? 0 : static_cast<T *>(data)); }
  Iterator end() { return Iterator(!size ? 0 : static_cast<T *>(data) + size); }
  T &operator[](unsigned int auiIndex) {
    return static_cast<T *>(data)[auiIndex];
  }
};

class ActorValueInfo;
class ActorValue {
public:
  char valuesBeforeWaiting[0x278];
  ActorValueInfo *pWAITING_FOR_PLAYER;
};
template <class T> class BSTSingletonImplicit {
public:
  static T &QInstance();
};
class ActorValueOwner {
public:
  virtual ~ActorValueOwner();
  virtual float GetActorValue(const ActorValueInfo &) const;
  virtual float GetPermanentActorValue(const ActorValueInfo &) const;
  virtual float GetBaseActorValue(const ActorValueInfo &) const;
  virtual void SetBaseActorValue(const ActorValueInfo &, float);
  virtual void ModBaseActorValue();
  virtual void ModActorValue();
  virtual void RestoreActorValue();
  virtual void GetModifier();
  virtual void SetActorValue(const ActorValueInfo &, float);
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {};
struct ActorMethods {
  void *referenceMethods[192];
  bool (*IsDead)(const Actor *, bool);
  void *actorMethods[61];
  bool (*IsInCombat)(const Actor *);
  void (*UpdateCombat)(Actor *);
  void (*StopCombat)(Actor *);
};
enum PROCESS_TYPE { kHighProcess = 0 };
class Actor : public TESObjectREFR {
public:
  char eventInterfaces[0x28];
  ActorValueOwner values;
  char actorState[0x270];
  unsigned m_uFlags;
  char processData[0x168];
  unsigned actorFlagsLow : 16;
  unsigned commandedActor : 1;
  const ActorMethods &Methods() const {
    return **reinterpret_cast<const ActorMethods *const *>(this);
  }
  float GetWaitingForPlayer() const {
    ActorValueInfo &waiting =
        *BSTSingletonImplicit<ActorValue>::QInstance().pWAITING_FOR_PLAYER;
    return values.GetActorValue(waiting);
  }
  void ClearWaitingForPlayer() {
    ActorValueInfo &waiting =
        *BSTSingletonImplicit<ActorValue>::QInstance().pWAITING_FOR_PLAYER;
    values.SetActorValue(waiting, 0.0f);
  }
  void EndInterruptPackage(bool);
  void EvaluatePackage(bool, bool);
  bool IsFollowing(Actor *);
  bool ShouldEscortPlayerToRef(TESObjectREFR &);
  bool IsEscortingPlayer();
  void ClearPath();
  PROCESS_TYPE GetCurrentProcessType() const;
  void WarpActorAndFollowers(TESObjectREFR *, bool, bool, bool);
  bool MoveToSafePoint(bool);
};
extern Actor *DAT_145aa4388;
class ProcessLists {
public:
  char processState[0xa0];
  BSTArray<ActorHandle> *AllProcessArrays[4];
  void MoveActorsToReference(TESObjectREFR *, bool, TESObjectREFR *);
};
// src: PC_PDB_2019 0x140f09e60
void ProcessLists::MoveActorsToReference(TESObjectREFR *apMarker,
                                         bool abCommandedUseHorseMarker,
                                         TESObjectREFR *apHorseMarker) {
  if (!apMarker)
    return;
  for (BSTArray<ActorHandle> *list : AllProcessArrays) {
    if (!list)
      continue;
    for (ActorHandle hactor : *list) {
      NiPointer<Actor> spactor;
      ActorManager::GetSmartPointer(hactor, spactor);
      Actor *actor = spactor;
      if (!actor || actor->Methods().IsDead(actor, true))
        continue;
      actor->EndInterruptPackage(false);
      if (IsBitSet(actor->m_uFlags, 26) && actor->Methods().IsInCombat(actor)) {
        actor->Methods().StopCombat(actor);
        actor->EvaluatePackage(true, false);
      }
      if (actor->IsFollowing(DAT_145aa4388) ||
          actor->ShouldEscortPlayerToRef(*apMarker) ||
          actor->GetWaitingForPlayer() > 0) {
        int before = actor->GetCurrentProcessType();
        if (abCommandedUseHorseMarker && actor->commandedActor && apHorseMarker)
          actor->WarpActorAndFollowers(apHorseMarker, false, false, true);
        else
          actor->WarpActorAndFollowers(apMarker, false, false, true);
        int after = actor->GetCurrentProcessType();
        if (before == 0 && after == 0)
          actor->MoveToSafePoint(false);
        if (actor->GetWaitingForPlayer() > 0) {
          actor->ClearWaitingForPlayer();
          actor->EvaluatePackage(false, false);
        }
      } else if (actor->IsEscortingPlayer()) {
        actor->ClearPath();
      }
    }
  }
}
}   // namespace f4m_140f09e60
