// src/f4staging/f4blk_140490000_d_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include "NiPoint3.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x14049d4a0
namespace f4m_14049d4a0 {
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

    // src: reasoned name (drops one reference, as DecRefCount does on the engine's other counted classes;
    // the low 10 bits of the count hold the references)
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;          // 08
};

// src: PC_PDB_2019 (OBJ_REFR: the angle at 00, the location at 10)
class OBJ_REFR
{
public:
    NiPoint3 angle;             // 00
    uint32_t uiAnglePad;        // 0c
    NiPoint3 location;          // 10
};

// src: PC_PDB_2019 (BSTArray<T,BSTArrayHeapAllocator>: the heap block at 00, then the count at 10)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t auiIndex) const { return static_cast<T*>(data)[auiIndex]; }
};

// src: modding-community layout (BSTEventSource<ActorValueEvents::ActorValueChangedEvent>; 0x58 bytes: three
// sink arrays, a lock and a busy flag)
class ActorValueChangedEventSource
{
public:
    BSTArray<void*> eventSinks;         // 00
    BSTArray<void*> pendingRegisters;   // 18
    BSTArray<void*> pendingUnregisters; // 30
    BSSpinLock lock;                    // 48
    bool notifying;                     // 50
};

// src: PC_PDB_2019 (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20; only the members used here)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    float GetDistanceSqFromPoint(const NiPoint3& arPoint) const;       // src: PC_PDB_2019 0x14040f5b0

    void* pEventSinkActiveGraph;        // 30  BSTEventSink<BSActiveGraphIfInactiveEvent>
    void* pEventSinkAnimationGraph;     // 38  BSTEventSink<BSAnimationGraphEvent>
    void* pEventSinkInventoryList;      // 40  BSTEventSink<BGSInventoryListEvent::Event>
    void* pAnimationGraphManagerHolder; // 48  IAnimationGraphManagerHolder
    void* pKeywordFormBase;             // 50  IKeywordFormBase
    void* pActorValueOwner;             // 58  ActorValueOwner
    ActorValueChangedEventSource actorValueEventSource; // 60  BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
    TESObjectCELL* pParentCell;         // b8
    OBJ_REFR data;                      // c0
};

// src: RTTI (Actor: its TESObjectREFR base is at 0)
class Actor : public TESObjectREFR
{
public:
    float GetRadius() const;   // src: PC_PDB_2019 0x140d864d0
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

// src: PC_PDB_2019 (ProcessLists; 0x218 bytes, only the members up to the ones used here)
class ProcessLists
{
public:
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
};

// src: PC_PDB_2019 (ProcessLists::pinstanceS, the process lists singleton)
extern ProcessLists* DAT_1458cee98;

// src: RTTI (TES)
class TES
{
public:
    bool IsCellLoaded(TESObjectCELL* apCell, bool abIgnoreBuffer);     // src: PC_PDB_2019 0x1400f73a0
};

// The game's TES singleton.
extern TES* DAT_145aa4288;     // src: reasoned name (the TES singleton)

// The clearance added to each actor's radius around a landing marker.
extern float DAT_1436eb288;    // src: reasoned name (landing clearance padding)

// src: PC_PDB_2019 (FindClosestLandingZoneFunctor; 0x28 bytes)
class FindClosestLandingZoneFunctor
{
public:
    bool IsLandingAreaClear(TESObjectREFR* apLandingMarker);

    NiPoint3 StartLocation;                         // 00
    float fClosestLandMarkerDistanceSquared;        // 0c
    TESObjectREFR* pClosestLandMarker;              // 10
    float fClosestCrashMarkerDistanceSquared;       // 18
    TESObjectREFR* pClosestCrashMarker;             // 20
};

// src: PC_PDB_2019 0x14049d4a0
// A landing marker is clear when no high-process actor stands within its radius plus a clearance of it.
bool FindClosestLandingZoneFunctor::IsLandingAreaClear(TESObjectREFR* apLandingMarker)
{
    // Q14: one result with a break out of the loop; returning false and true directly from the loop and the
    // cell test lays out the exits and the saved registers differently.
    bool bClear = true;
    // Only a marker in a loaded cell can have actors around it.
    if (DAT_145aa4288->IsCellLoaded(apLandingMarker->pParentCell, true)) {
        ProcessLists* pLists = DAT_1458cee98;
        for (uint32_t i = 0; i < pLists->HighActorHandleArray.size; ++i) {
            // Look each actor up; the holder drops the reference at the end of the pass.
        BSScopedHandleRef<Actor> spactor(LookupActorByHandle(pLists->HighActorHandleArray[i]));
            if (spactor) {
                // Q14: the clearance is read into a local before the radius call; adding the global straight to
                // the call's result reads it after the call and keeps the sum in a different register.
                float fPadding = DAT_1436eb288;
                float fRadius = spactor->GetRadius() + fPadding;
                // An actor closer than its radius plus the clearance blocks the landing.
                if (spactor->GetDistanceSqFromPoint(apLandingMarker->data.location) < fRadius * fRadius) {
                    bClear = false;
                    break;
                }
            }
        }
    }
    return bClear;
}
}   // namespace f4m_14049d4a0
