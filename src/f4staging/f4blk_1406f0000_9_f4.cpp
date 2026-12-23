// src/f4staging/f4blk_1406f0000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <new>

// @f4 0x1406f96a0
namespace f4m_1406f96a0 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void FUN_141b10d00(BSTArrayBase* array);

inline void* AllocateMemory(size_t size)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
}

// The reference-counted part of a reference.
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&refCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long refCount;
};

class TESForm
{
public:
    virtual ~TESForm();

    void* formFields[3];
};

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
    NiPointer& operator=(T* object)
    {
        T* previous = m_pObject;
        if (previous != object) {
            if (object)
                object->IncRefCount();
            m_pObject = object;
            if (previous)
                previous->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// A reference handle (index and age bits).
template <int INDEX_BITS, int AGE_SHIFT>
class BSUntypedPointerHandle
{
public:
    uint32_t handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& other) { this->handle = other.handle; }
    BSPointerHandle& operator=(const BSPointerHandle& other)
    {
        this->handle = other.handle;
        return *this;
    }
    template <class U>
    BSPointerHandle(const BSPointerHandle<U>& other) { this->handle = other.handle; }
};

class Actor;
class TESObjectREFR;
typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;
typedef BSPointerHandle<Actor> ActorHandle;

extern ObjectRefHandle DAT_1438cce04;

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    ActorHandle GetMarkerUser(uint32_t marker, bool includeDead) const;
    bool SetMarkerReserved(uint32_t marker, Actor* user, bool reserved, bool force);
    uint32_t SetFirstFreeMarkerReserved(Actor* user, bool force);
};

class Actor : public TESObjectREFR
{
};

class HandleManager;

template <class T, class Manager = HandleManager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

// One slot of the global handle table: the age and in-use bits, and the referenced object's handle base.
struct HandleEntry
{
    uint32_t bits;
    BSHandleRefObject* object;
};

extern HandleEntry DAT_1438cd030[];

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& pointer)
{
    uint32_t value = handle.handle;
    if (value == 0) {
        pointer = 0;
        return false;
    }

    uint32_t index = value & 0x1fffff;
    HandleEntry& entry = DAT_1438cd030[index];
    pointer = entry.object ? static_cast<T*>(entry.object) : 0;
    if ((entry.bits & 0x4000000) != 0 && (entry.bits & 0x3e00000) == (value & 0x3e00000) &&
        (pointer->refCount >> 11) == index)
        return true;

    handle.handle = 0;
    pointer = 0;
    return false;
}

// A reference pointer filled from a handle that is only read.
struct SmartPtr_14000ac90 : public NiPointer<TESObjectREFR>
{
    using NiPointer<TESObjectREFR>::operator=;
};

// Looks up a handle without clearing it when it is stale.
inline bool ResolveHandle_14000ac90(const uint32_t* handle, SmartPtr_14000ac90& pointer)
{
    uint32_t value = *handle;
    if (value == 0) {
        pointer = 0;
        return false;
    }

    uint32_t index = value & 0x1fffff;
    HandleEntry& entry = DAT_1438cd030[index];
    pointer = entry.object ? static_cast<TESObjectREFR*>(entry.object) : 0;
    if ((entry.bits & 0x4000000) != 0 && (entry.bits & 0x3e00000) == (value & 0x3e00000) &&
        (pointer->refCount >> 11) == index)
        return true;

    pointer = 0;
    return false;
}
// Load buffer flag and actor accessors.
class BGSLoadFormData
{
public:
    Actor* GetActor();

    void* form;
    void* reserved08;
    void* reserved10;
    void* reserved18;
    uint16_t flags;

    bool IsReferenceRestored() const { return (static_cast<uint8_t>(flags >> 5) & 1) != 0; }
};

class BGSLoadGameBuffer
{
public:
    void* vtable;
    char* data;
    uint32_t capacity;
    uint32_t position;
    void* reserved18;
    void* reserved20;
};

class BGSLoadFormBuffer : public BGSLoadGameBuffer, public BGSLoadFormData
{
};

class IAITarget
{
public:
    virtual void Reserved00();
};

enum PACK_TARG_TYPE
{
    PACK_TARG_REFERENCE = 0
};

class PackageTarget
{
public:
    void SetTargType(PACK_TARG_TYPE type);
    void SetTargReference(ObjectRefHandle reference);
};

class BGSPackageDataRef : public IAITarget
{
public:
    void* reserved08;
    void* reserved10;
    PackageTarget* target;
};

class IAIWorldLocation
{
public:
    virtual void Reserved00();
    virtual void Reserved08();
    virtual void Reserved10();
    virtual void Reserved18();
    virtual void Reserved20();
    virtual void Reserved28();
    virtual void Reserved30();
    virtual void Reserved38();
    virtual void* GetSecondaryLocation() const;
    virtual void* GetPrimaryLocation() const;
    virtual void Reserved50();
    virtual void Reserved58();
    virtual void Reserved60();
    virtual void Reserved68();
    virtual void Reserved70();
    virtual void Reserved78();
    virtual void Reserved80();
    virtual void Reserved88();
    virtual void Reserved90();
    virtual void Reserved98();
    virtual void ReservedA0();
    virtual void ReservedA8();
    virtual void ReservedB0();
    virtual void ReservedB8();
    virtual void ReservedC0();
    virtual void ReservedC8();
    virtual void InitLoadGame(BGSLoadFormBuffer* buffer);
};

class BGSAIWorldLocationFactory
{
public:
    static void DestroySafe(const IAIWorldLocation* location);
};

class IProcedureTreeExecState
{
public:
    virtual void Reserved00();
};

class BGSProcedureSitSleepExecState : public IProcedureTreeExecState
{
public:
    void SetExternalTarget(IAITarget* target);
};

// Array storage that starts in the object and moves to the heap when it grows.
struct SmallArrayAllocator
{
    uint32_t capacity;
    union {
        void* heapItems;
        uint8_t localItems[0x18];
    };
};

// Reader/writer lock: the writing thread and the lock count.
struct BSReadWriteLock
{
    BSReadWriteLock() : writerThread(0), lockValue(0) {}

    volatile uint32_t writerThread;
    volatile uint32_t lockValue;
};

struct MessageArray
{
    MessageArray()
    {
        allocator.capacity = 0x80000000;
        FUN_141b10d00(&base);
    }

    SmallArrayAllocator allocator;
    BSTArrayBase base;
};

class BSActorPathingMessageQueue
{
public:
    BSActorPathingMessageQueue() : refCount(0)
    {
    }

    volatile long refCount;
    MessageArray messages;
    BSReadWriteLock lock;
};

void FUN_14000da30(BSActorPathingMessageQueue* queue, uint32_t flags);


class QueuePointer
{
public:
    void operator=(BSActorPathingMessageQueue* queue)
    {
        BSActorPathingMessageQueue* previous = object;
        if (queue != previous) {
            if (queue)
                _InterlockedIncrement(&queue->refCount);
            object = queue;
            if (previous && _InterlockedDecrement(&previous->refCount) == 0)
                FUN_14000da30(previous, 1);
        }
    }

    BSActorPathingMessageQueue* object;
};

struct SandBoxTarget
{
    uint32_t kind;
    uint32_t type;
    uint32_t reserved08;
    uint32_t reserved0C;
    uint32_t reserved10;
};

struct SandBoxTargetArray : BSTArrayHeapAllocator, BSTArrayBase
{
    SandBoxTarget& operator[](uint32_t index) { return static_cast<SandBoxTarget*>(data)[index]; }

    void RemoveFast(uint32_t index)
    {
        const uint32_t count = 1;
        const uint32_t following = size - index - count;
        const uint32_t moved = following < count ? following : count;
        MoveItems(data, index, size - moved, moved, sizeof(SandBoxTarget));
        size -= count;
    }
};

struct AITimeStamp
{
    float time;
};

extern float DAT_142c4b1f4;

class BGSProcedureSandboxExecState : public IProcedureTreeExecState
{
public:
    // src: PC_PDB_2019 0x1406f96a0
    virtual void InitLoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    int32_t eState;
    SandBoxTargetArray PotentialTargets;
    uint8_t PotentialFurnitures[0x18];
    IAIWorldLocation* pLocation;
    const PackageTarget* pAllowedTargets;
    void* spPathRequest;
    QueuePointer spPathToFurnitureQueue;
    int32_t iNumPendingPathRequests;
    uint32_t uiBitFlag;
    int32_t eProcedure;
    IProcedureTreeExecState* pProcedureExecState;
    BGSPackageDataRef TargetWrapper;
    float fProcedureDuration;
    float fLastTimeChanged;
    AITimeStamp NextTimeToChangeLocations;
    AITimeStamp NextTimeToScanWorld;
    AITimeStamp AtLocationLongEnough;
    int32_t iIdleMarkers;
    float HeightUp;
    float HeightDown;
    ObjectRefHandle hCurrentTargetObject;
    uint8_t cCurrentTargetMarker;
    ObjectRefHandle hPrevTargetObject;
    uint32_t iActivityStartDay;
    float fActivityStartHour;
    float fActivityDuration;
    float fEnergy;
    float fMinWanderDist;
    int32_t eActivity;
    uint8_t ucProcedureWeight[7];
    bool bStarted;
    bool bShouldPickNewProcedure;
};

// Restores the sandbox state after a load: drops targets that cannot be restored, re-reserves the furniture
// marker the actor was using, and re-initialises the world location.
void BGSProcedureSandboxExecState::InitLoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    Actor* actor = apLoadGameBuffer->GetActor();
    int32_t targetCount = PotentialTargets.size;
    int32_t index = 0;
    void* queueMemory = AllocateMemory(sizeof(BSActorPathingMessageQueue));
    spPathToFurnitureQueue = new (queueMemory) BSActorPathingMessageQueue;
    iNumPendingPathRequests = 0;
    bool targetLost = false;
    while (index < targetCount) {
        SandBoxTarget& target = PotentialTargets[index];
        bool keep = true;
        if (target.kind == 0) {
            switch (target.type) {
            case 2:
            case 4:
                break;
            default:
                keep = false;
                break;
            }
        }
        if (!keep) {
            PotentialTargets.RemoveFast(index);
            --targetCount;
            targetLost = true;
        } else {
            ++index;
        }
    }

    NiPointer<TESObjectREFR> spcurrentTargetObject;
    BSPointerHandleManagerInterface<TESObjectREFR>::GetSmartPointer(hCurrentTargetObject, spcurrentTargetObject);
    if (!apLoadGameBuffer->IsReferenceRestored() && spcurrentTargetObject) {
        ActorHandle ahuser = spcurrentTargetObject->GetMarkerUser(cCurrentTargetMarker, false);
        const ObjectRefHandle userHandle(ahuser);
        SmartPtr_14000ac90 spuser;
        ResolveHandle_14000ac90(&userHandle.handle, spuser);
        if (spuser) {
            if (spuser != actor) {
                const uint32_t marker = spcurrentTargetObject->SetFirstFreeMarkerReserved(actor, false);
                if (marker == 0xffffffff)
                    targetLost = true;
                else
                    cCurrentTargetMarker = static_cast<uint8_t>(marker);
            }
        } else {
            spcurrentTargetObject->SetMarkerReserved(cCurrentTargetMarker, actor, true, false);
        }
    }

    PackageTarget* packageTarget = TargetWrapper.target;
    packageTarget->SetTargType(PACK_TARG_REFERENCE);
    packageTarget->SetTargReference(hCurrentTargetObject);
    if (!targetLost && spcurrentTargetObject) {
        switch (eProcedure) {
        case 0:
            static_cast<BGSProcedureSitSleepExecState*>(pProcedureExecState)->SetExternalTarget(&TargetWrapper);
            break;
        case 1:
            static_cast<BGSProcedureSitSleepExecState*>(pProcedureExecState)->SetExternalTarget(&TargetWrapper);
            break;
        case 3:
            static_cast<BGSProcedureSitSleepExecState*>(pProcedureExecState)->SetExternalTarget(&TargetWrapper);
            break;
        case 6:
            static_cast<BGSProcedureSitSleepExecState*>(pProcedureExecState)->SetExternalTarget(&TargetWrapper);
            break;
        }
    } else {
        eProcedure = -1;
        fProcedureDuration = 0.0f;
        hCurrentTargetObject = DAT_1438cce04;
        cCurrentTargetMarker = 0xff;
        bShouldPickNewProcedure = true;
        if (targetLost) {
            AITimeStamp nextScan;
            nextScan.time = DAT_142c4b1f4;
            NextTimeToScanWorld = nextScan;
        }
    }

    if (pLocation && !pLocation->GetPrimaryLocation() && !pLocation->GetSecondaryLocation()) {
        BGSAIWorldLocationFactory::DestroySafe(pLocation);
        pLocation = 0;
    }
    if (pLocation)
        pLocation->InitLoadGame(apLoadGameBuffer);
    pAllowedTargets = 0;
}
}   // namespace f4m_1406f96a0
