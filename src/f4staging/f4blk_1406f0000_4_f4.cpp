// src/f4staging/f4blk_1406f0000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include <intrin.h>
#include <string.h>

// @f4 0x1406f41e0
namespace f4m_1406f41e0 {
// The game's heap.  src: PC_PDB_2019 (class name)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
        }
        return DAT_1438cc980;
    }
    // src: PC_PDB_2019 (bound name)
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
    // src: PC_PDB_2019 (bound name)
    void Deallocate(void* block, bool aligned);
protected:
    // src: PC_PDB_2019 (bound name)
    static void UpdateInitState(char* instance, unsigned int* state);
    // The singleton and its init state (2 when ready).  src: reasoned
    static MemoryManager DAT_1438cc980;
    static unsigned int DAT_1438cce00;
};

// A reference count kept in the object.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
class BSIntrusiveRefCounted {
public:
    BSIntrusiveRefCounted() : refCount(0) {}
    long refCount;
};
// A counted pointer to an object with its own count.  src: PC_PDB_2019 (class name)
template <class T>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pointer(0) {}
    BSTSmartPointer(T* object) : pointer(object)
    {
        if (object)
            _InterlockedIncrement(&object->refCount);
    }
    ~BSTSmartPointer();
    __forceinline BSTSmartPointer& operator=(T* object)
    {
        T* old = pointer;
        if (object != old) {
            if (object)
                _InterlockedIncrement(&object->refCount);
            pointer = object;
            if (old && _InterlockedDecrement(&old->refCount) == 0)
                delete old;
        }
        return *this;
    }
    T* pointer;
};

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(void* array);
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b10fd0(void* allocator);
// A BSTArray on the heap.  src: PC_PDB_2019 (class name BSTArray)
struct ExecArray {
    ExecArray() { FUN_141b10fd0(&allocator); FUN_141b10d00(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};
// A BSTArray with room for a few items inside it.  src: PC_PDB_2019 (class name BSTSmallArray); layout src: reasoned
struct SmallArray {
    SmallArray() : capacity(0x80000000) { FUN_141b10d00(&base); }
    ~SmallArray()
    {
        if (!(capacity & 0x80000000) && heap) {
            MemoryManager::GetSingleton().Deallocate(heap, false);
            heap = 0;
        }
        FUN_141b10fc0(&base);
    }
    uint32_t capacity;
    union {
        void* heap;
        uint8_t local[0x18];
    };
    BSTArrayBase base;
};
// A lock that many readers or one writer can hold.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSReadWriteLock {
    BSReadWriteLock() : writerThread(0), lockCount(0) {}
    volatile uint32_t writerThread;
    volatile uint32_t lockCount;
};

// A value that is -1 until set.  src: reasoned (the first parameter is built by its own constructor)
struct DefaultFloat {
    DefaultFloat() : value(-1.0f) {}
    float value;
};
// The speeds and rotation rates an actor moves with (-1: the default).  src: PC_PDB_2019 (class name); layout src:
// reasoned
class MovementParameters : public BSIntrusiveRefCounted {
public:
    MovementParameters() : speedRun(-1.0f), speedSprint(-1.0f), speedSneak(-1.0f),
                           rotateWalk(-1.0f), rotateRun(-1.0f), rotateSprint(-1.0f) {}
    virtual ~MovementParameters();
    static void* operator new(size_t size) { return MemoryManager::GetSingleton().Allocate(size, 0, false); }
    static void operator delete(void* block) { MemoryManager::GetSingleton().Deallocate(block, false); }
    uint32_t padC;
    DefaultFloat speedWalk;
    float speedRun, speedSprint, speedSneak, rotateWalk, rotateRun, rotateSprint;
};
// An actor's queue of pathing messages, with its lock.  src: PC_PDB_2019 (class name); layout src: reasoned
struct BSActorPathingMessageQueue : public BSIntrusiveRefCounted {
    static void* operator new(size_t size) { return MemoryManager::GetSingleton().Allocate(size, 0, false); }
    static void operator delete(void* block) { MemoryManager::GetSingleton().Deallocate(block, false); }

    SmallArray messages;     // +08
    BSReadWriteLock lock;    // +30
};

// The state of one running procedure of an actor's package.  src: PC_PDB_2019 (class name)
class IProcedureTreeExecState {
public:
    virtual ~IProcedureTreeExecState();
};
class BSFixedString;
// A handle to a world location.  src: PC_PDB_2019 (class name)
class IAIWorldLocationHandle {
public:
    virtual ~IAIWorldLocationHandle();
};
// One value of a package.  src: PC_PDB_2019 (class name)
class IPackageData {
public:
    virtual ~IPackageData();
};
// The type name of package reference data.  src: PC_PDB_2019 (bound name)
extern const BSFixedString kPackageDataRef2TypeName;
class IAITarget;
class PackageTarget;
// Package data that holds a pointer to one target type.  src: PC_PDB_2019 (class name)
template <class Interface, class Target, const BSFixedString& TypeName>
class BGSPackageDataPointerTemplate : public IAIWorldLocationHandle, public IPackageData {
public:
    // src: PC_PDB_2019 (bound name)
    BGSPackageDataPointerTemplate();
    virtual ~BGSPackageDataPointerTemplate();
    void* pTarget;   // +10
    uint8_t pad18[0x8];
};
// A point in AI time; -FLT_MAX when unset.  src: PC_PDB_2019 (class name); layout src: reasoned
struct AITimeStamp {
    AITimeStamp() : fTime(-3.402823466e+38f) {}
    float fTime;
};
// A handle to a reference.  src: PC_PDB_2019 (class name BSPointerHandle); layout src: reasoned
struct RefHandle {
    RefHandle() : iHandle(0) {}
    RefHandle& operator=(const RefHandle& other) { iHandle = other.iHandle; return *this; }
    uint32_t iHandle;
};
// The empty handle.  src: reasoned
extern const RefHandle DAT_1438cce04;
// A package value that names a reference.  src: PC_PDB_2019 (class name); size src: PC_PDB_2019 (field offsets)
class BGSPackageDataRef : public BGSPackageDataPointerTemplate<IAITarget, PackageTarget, kPackageDataRef2TypeName> {
public:
    BGSPackageDataRef() {}
    virtual ~BGSPackageDataRef();
};

class IAIWorldLocation;
class BSPathingRequest;
namespace BGSSandbox {
    // The sandbox's state, procedure and activity.  src: PC_PDB_2019 (enum names); values src: reasoned
    enum STATE {
        kState_1 = 1
    };
    enum PROCEDURE {
        kProcedure_None = -1
    };
    enum ACTIVITY {
        kActivity_None = -1
    };
}
// The state of a running Sandbox procedure.  src: PC_PDB_2019 (class name, bases and layout)
class BGSProcedureSandboxExecState : public IProcedureTreeExecState {
public:
    // src: PC_PDB_2019 (bound name)
    BGSProcedureSandboxExecState();
    virtual ~BGSProcedureSandboxExecState();

    BGSSandbox::STATE eState;                                         // +08
    ExecArray PotentialTargets;                                       // +10  (of SandBoxTarget)
    ExecArray PotentialFurnitures;                                    // +28  (of SandboxFurnitureInfo)
    const IAIWorldLocation* pLocation;                                // +40
    const PackageTarget* pAllowedTargets;                             // +48
    BSTSmartPointer<BSPathingRequest> spPathRequest;                  // +50
    BSTSmartPointer<BSActorPathingMessageQueue> spPathToFurnitureQueue; // +58
    int32_t iNumPendingPathRequests;                                  // +60
    uint32_t uiBitFlag;                                               // +64
    BGSSandbox::PROCEDURE eProcedure;                                 // +68
    IProcedureTreeExecState* pProcedureExecState;                     // +70
    BGSPackageDataRef TargetWrapper;                                  // +78
    float fProcedureDuration;                                         // +98
    float fLastTimeChanged;                                           // +9C
    AITimeStamp NextTimeToChangeLocations;                            // +A0
    AITimeStamp NextTimeToScanWorld;                                  // +A4
    AITimeStamp AtLocationLongEnough;                                 // +A8
    int32_t iIdleMarkers;                                             // +AC
    float HeightUp;                                                   // +B0
    float HeightDown;                                                 // +B4
    RefHandle hCurrentTargetObject;                                   // +B8
    uint8_t cCurrentTargetMarker;                                     // +BC
    RefHandle hPrevTargetObject;                                      // +C0
    uint32_t iActivityStartDay;                                       // +C4
    float fActivityStartHour;                                         // +C8
    float fActivityDuration;                                          // +CC
    float fEnergy;                                                    // +D0
    float fMinWanderDist;                                             // +D4
    BGSSandbox::ACTIVITY eActivity;                                   // +D8
    uint8_t ucProcedureWeight[7];                                     // +DC
    bool bStarted;                                                    // +E3
    bool bShouldPickNewProcedure;                                     // +E4
    bool bChair;                                                      // +E5
    bool bBed;                                                        // +E6
    bool bWanderPreferred;                                            // +E7
    bool bMightHaveNextLocation;                                      // +E8
    bool bReservationWasStolen;                                       // +E9
    bool bUseOwnedOnly;                                               // +EA
    bool bSceneFiller;                                                // +EB
};

// Builds an idle sandbox state with no target, equal procedure weights and a new path queue.
// src: PC_PDB_2019 0x1406f41e0
BGSProcedureSandboxExecState::BGSProcedureSandboxExecState()
    : pLocation(0), pAllowedTargets(0)
{
    uiBitFlag = 0;
    eProcedure = BGSSandbox::kProcedure_None;
    pProcedureExecState = 0;
    fProcedureDuration = 0.0f;
    fLastTimeChanged = 0.0f;
    NextTimeToScanWorld.fTime = -3.402823466e+38f;
    NextTimeToChangeLocations.fTime = -3.402823466e+38f;
    AtLocationLongEnough.fTime = -3.402823466e+38f;
    bMightHaveNextLocation = true;
    hCurrentTargetObject = DAT_1438cce04;
    hPrevTargetObject = DAT_1438cce04;
    cCurrentTargetMarker = 0xff;
    eState = BGSSandbox::kState_1;
    iActivityStartDay = 0;
    fActivityStartHour = 0.0f;
    fActivityDuration = 0.0f;
    fEnergy = 0.0f;
    fMinWanderDist = 0.0f;
    eActivity = BGSSandbox::kActivity_None;
    memset(ucProcedureWeight, 0x80, 7);
    bStarted = false;
    bShouldPickNewProcedure = true;
    bChair = false;
    bBed = false;
    bWanderPreferred = false;
    bReservationWasStolen = false;
    bSceneFiller = false;
    spPathToFurnitureQueue = new BSActorPathingMessageQueue;
    iNumPendingPathRequests = 0;
}
}   // namespace f4m_1406f41e0

// @f4 0x1406f43e0
namespace f4m_1406f43e0 {
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

template <class T>
class BSTArray
{
public:
    ~BSTArray()
    {
        Clear();
        FUN_141b10fc0(&base);
        FUN_141b11250(&allocator);
    }

    void Clear()
    {
        if (allocator.data)
        {
            allocator.Deallocate();
            base.size = 0;
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

class BSIntrusiveRefCounted
{
public:
    virtual ~BSIntrusiveRefCounted();

    unsigned int DecRef() { return _InterlockedDecrement(&uiRefCount); }

    volatile long uiRefCount;
};

template <class T>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer()
    {
        T* pTemp = pObject;
        if (pTemp)
        {
            if (pTemp->DecRef() == 0)
                delete pTemp;
        }
    }

    T* pObject;
};

class BSPathingRequest : public BSIntrusiveRefCounted
{
};

class BSActorPathingMessageQueue
{
public:
    volatile long uiRefCount;
};

// The game releases this queue through its scalar deleting destructor.
void* FUN_14000da30(BSActorPathingMessageQueue* queue, unsigned int flags);

class BSActorPathingMessageQueuePtr
{
public:
    ~BSActorPathingMessageQueuePtr()
    {
        BSActorPathingMessageQueue* pTemp = pObject;
        if (pTemp)
        {
            if (_InterlockedDecrement(&pTemp->uiRefCount) == 0)
                FUN_14000da30(pTemp, 1);
        }
    }

    BSActorPathingMessageQueue* pObject;
};

struct SandBoxTarget;
class SandboxFurnitureArray;
void FUN_1406fc500(SandboxFurnitureArray* array);

// BSTArray<SandboxFurnitureInfo>: its destructor is out of line in the game.
class SandboxFurnitureArray
{
public:
    ~SandboxFurnitureArray() { FUN_1406fc500(this); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

class BGSPackageDataRef;
void FUN_1406b1df0(BGSPackageDataRef* ref);

// BGSPackageDataPointerTemplate<IAITarget, PackageTarget, kPackageDataRef2TypeName>; destructor out of line.
class BGSPackageDataRef
{
public:
    ~BGSPackageDataRef() { FUN_1406b1df0(this); }

    void* refVtable;
    void* pInterfaceVtable;
    void* pData;
    void* pPackage;
};

class IAIWorldLocation;
class PackageTarget;

class IProcedureTreeExecState
{
public:
    virtual ~IProcedureTreeExecState() {}
    virtual void RecycleChildren();
};

template <class T, class Base>
class BGSTypedItem : public Base
{
};

class BGSProcedureSandboxExecState : public BGSTypedItem<BGSProcedureSandboxExecState, IProcedureTreeExecState>
{
public:
    virtual ~BGSProcedureSandboxExecState();
    virtual void RecycleChildren();

    int eState;
    BSTArray<SandBoxTarget> PotentialTargets;
    SandboxFurnitureArray PotentialFurnitures;
    const IAIWorldLocation* pLocation;
    const PackageTarget* pAllowedTargets;
    BSTSmartPointer<BSPathingRequest> spPathRequest;
    BSActorPathingMessageQueuePtr spPathToFurnitureQueue;
    int iNumPendingPathRequests;
    unsigned int uiBitFlag;
    int eProcedure;
    IProcedureTreeExecState* pProcedureExecState;
    BGSPackageDataRef TargetWrapper;
};

// src: PC_PDB_2019 0x1406f43e0
BGSProcedureSandboxExecState::~BGSProcedureSandboxExecState()
{
    RecycleChildren();
}
}   // namespace f4m_1406f43e0
