// src/f4staging/f4blk_1424f0000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray_inst.h"
#include "BSReadWriteLock.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include <stdlib.h>
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x1424ff5d0
namespace f4m_1424ff5d0 {
class BSPathingRequest {
public:
    virtual ~BSPathingRequest();
    long uiRefCount;
    char requestData[0xd8 - 12];
    unsigned int actorFlags;
    bool IsValid() const;
    bool IsStaticPath() const { return ((actorFlags >> 11) & 1) != 0; }
    void Release() { if (!_InterlockedDecrement(&uiRefCount)) delete this; }
};
class BSPathingSolution;
extern void FUN_14249c4f0(BSPathingSolution*);
class BSPathingSolution {
public:
    long uiRefCount;
    void Release() {
        if (!_InterlockedDecrement(&uiRefCount)) {
            FUN_14249c4f0(this);
            MemoryManager::Instance().Deallocate(this, false);
        }
    }
};
class BSActorPathingMessageQueue;
extern void* FUN_14000da30(BSActorPathingMessageQueue*, unsigned);
extern void* FUN_1400030d0(size_t);
class BSActorPathingMessageQueue {
public:
    long uiRefCount;
    char queueStorage[52];
    BSActorPathingMessageQueue();
    static void* operator new(size_t size) { return FUN_1400030d0(size); }
    void Release() { if (!_InterlockedDecrement(&uiRefCount)) FUN_14000da30(this, 1); }
};
template<class T> struct BSTSmartPointerIntrusiveRefCount;
template<class T, template<class> class Policy> class BSTSmartPointer {
public:
    T* pPtr;
    void operator=(T* p) {
        if (p != pPtr) {
            T* old = pPtr;
            if (p) _InterlockedIncrement(&p->uiRefCount);
            pPtr = p;
            if (old) old->Release();
        }
    }
};
typedef BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> RequestPtr;
typedef BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> SolutionPtr;
typedef BSTSmartPointer<BSActorPathingMessageQueue, BSTSmartPointerIntrusiveRefCount> QueuePtr;

extern void FUN_141b109b0(BSReadWriteLock*);
extern void FUN_141b10c00(BSReadWriteLock*);
template<class T> struct WriteLockPolicy {
    static void Lock(T& lock) { FUN_141b109b0(&lock); }
    static void Unlock(T& lock) { FUN_141b10c00(&lock); }
};
class BSPathManager {
public:
    bool BuildPath(const RequestPtr&, const QueuePtr&, bool);
};
extern BSPathManager DAT_1458cd0a8;
extern unsigned DAT_1458cd0c8;
extern void FUN_1424a4830(BSPathManager*);
extern void DAT_142b51850();

class MovementArbiter {
public:
    virtual ~MovementArbiter();
    char arbiterState[16];
};
class IMovementSetGoal {
public:
    virtual ~IMovementSetGoal();
    virtual bool SetGoal(const RequestPtr&) = 0;
    virtual void SetCurrentRequest(const RequestPtr&) = 0;
};
class IMovementQueryPathingState { public: virtual ~IMovementQueryPathingState(); };
class IMovementPathManagerDataTracker {
public:
    virtual ~IMovementPathManagerDataTracker();
    virtual void ProcessAgentUpdate();
    virtual void SetGoal(const RequestPtr&);
};
class IMovementPathManagerAgent;
class IMovementControllerRegisterInterface;
class MovementPathManagerArbiter : public MovementArbiter, public IMovementSetGoal, public IMovementQueryPathingState {
public:
    virtual bool SetGoal(const RequestPtr&);
    BSTArray<IMovementPathManagerAgent*, BSTArrayHeapAllocator> pAgentsA;
    IMovementControllerRegisterInterface* pRegisterInterface;
    unsigned eState;
    RequestPtr spRequest;
    SolutionPtr spPath;
    QueuePtr spMessageQueue;
    BSReadWriteLock Lock;
    unsigned MyID;
    IMovementPathManagerDataTracker* pDataTracker;
private:
    void SetStaticPathState(bool);
    void ClearPath(bool);
};

// src: symbol map
bool MovementPathManagerArbiter::SetGoal(const RequestPtr& aspRequest) {
    BSAutoLock<BSReadWriteLock, WriteLockPolicy> guard(Lock);
    bool success = false;
    if (aspRequest.pPtr->IsValid()) {
        pDataTracker->SetGoal(aspRequest);
        spPath = 0;
        switch (eState) {
        case 1:
            spMessageQueue = new BSActorPathingMessageQueue;
        case 2:
            if (spRequest.pPtr && spRequest.pPtr->IsStaticPath())
                SetStaticPathState(false);
        case 0:
        case 3:
            spRequest = aspRequest.pPtr;
            SetCurrentRequest(spRequest);
            eState = 1;
            if (!(DAT_1458cd0c8 & 1)) {
                DAT_1458cd0c8 |= 1;
                FUN_1424a4830(&DAT_1458cd0a8);
                atexit(DAT_142b51850);
            }
            if (DAT_1458cd0a8.BuildPath(spRequest, spMessageQueue, true))
                success = true;
            else
                ClearPath(true);
            break;
        }
    }
    return success;
}
}   // namespace f4m_1424ff5d0

// @f4 0x1424ff830
namespace f4m_1424ff830 {
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

class MemoryManager
{
protected:
    static void UpdateInitState(char* buffer, unsigned int* initFence);

public:
    void* Allocate(size_t size, unsigned int alignment, bool aligned);

    static inline MemoryManager* GetSingleton()
    {
        if (DAT_1438cce00 != 2)
        {
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }
};

static inline void* AllocateMemory(size_t size)
{
    return MemoryManager::GetSingleton()->Allocate(size, 0, false);
}

struct BSReadWriteLock
{
    void LockForWrite();
    void UnlockWrite();

    uint32_t writerThread;
    volatile uint32_t lockCount;
};

template <class T>
struct BSAutoLockWriteLockPolicy
{
    static void Lock(T& lock) { lock.LockForWrite(); }
    static void Unlock(T& lock) { lock.UnlockWrite(); }
};

void FUN_141b10d00(BSTArrayBase* base);

struct BSIntrusiveRefCounted
{
    long uiRefCount;

    BSIntrusiveRefCounted() : uiRefCount(0) {}

    void IncRef()
    {
        _InterlockedIncrement(&uiRefCount);
    }

    long DecRef()
    {
        return _InterlockedDecrement(&uiRefCount);
    }
};

struct BSPathingRequest
{
    virtual ~BSPathingRequest();
    long uiRefCount;
};

struct BSPathingSolution;
struct IMovementPathManagerAgent;
struct IMovementControllerRegisterInterface;

template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Acquire(T* ptr)
    {
        if (ptr)
        {
            _InterlockedIncrement(&ptr->uiRefCount);
        }
    }

    static void Release(T* ptr)
    {
        if (ptr && _InterlockedDecrement(&ptr->uiRefCount) == 0)
        {
            delete ptr;
        }
    }
};

template <class T, template <class> class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* pObject;

    BSTSmartPointer& operator=(T* ptr)
    {
        T* prev = pObject;
        if (ptr != prev)
        {
            if (ptr)
            {
                RefCount<T>::Acquire(ptr);
            }
            pObject = ptr;
            if (prev)
            {
                RefCount<T>::Release(prev);
            }
        }
        return *this;
    }

    void Reset()
    {
        T* prev = pObject;
        if (prev)
        {
            pObject = 0;
            RefCount<T>::Release(prev);
        }
    }
};

struct BSActorPathingMessageQueueLock : BSSpinLock
{
    BSActorPathingMessageQueueLock()
    {
        owningThread = 0;
        lockCount = 0;
    }
};

struct BSActorPathingMessageSmallArray
{
    uint32_t capacity;
    uint32_t pad04;
    uint64_t storage0;
    uint64_t storage1;
    uint64_t storage2;
    BSTArrayBase base;

    BSActorPathingMessageSmallArray()
        : capacity(0x80000000u)
    {
        FUN_141b10d00(&base);
    }
};

class BSActorPathingMessageQueue;
void FUN_14000da30(BSActorPathingMessageQueue* queue, unsigned int flags);

class BSActorPathingMessageQueue : public BSIntrusiveRefCounted
{
public:
    uint32_t pad04;
    BSActorPathingMessageSmallArray messages;
    BSActorPathingMessageQueueLock lock;

    BSActorPathingMessageQueue() {}

    static void* operator new(size_t size)
    {
        return AllocateMemory(size);
    }
};

template <>
struct BSTSmartPointerIntrusiveRefCount<BSActorPathingMessageQueue>
{
    static void Acquire(BSActorPathingMessageQueue* ptr)
    {
        _InterlockedIncrement(&ptr->uiRefCount);
    }

    static void Release(BSActorPathingMessageQueue* ptr)
    {
        if (_InterlockedDecrement(&ptr->uiRefCount) == 0)
        {
            FUN_14000da30(ptr, 1);
        }
    }
};

struct IMovementPathManagerDataTracker
{
    virtual void Track0();
    virtual void Track1();
    virtual void SetRequest(const BSTSmartPointer<BSPathingRequest>& request);
};

class MovementArbiter
{
public:
    virtual ~MovementArbiter();
    uint64_t unk08;
    uint64_t unk10;
};

class IMovementSetGoal
{
public:
    virtual ~IMovementSetGoal();
    virtual bool SetGoal(const BSTSmartPointer<BSPathingRequest>& request) = 0;
    virtual void SetRequestRestrictions(const BSTSmartPointer<BSPathingRequest>& request) = 0;
    virtual void ClearGoal() = 0;
};

class IMovementQueryPathingState
{
public:
    virtual ~IMovementQueryPathingState();
};

class MovementPathManagerArbiter
    : public MovementArbiter
    , public IMovementSetGoal
    , public IMovementQueryPathingState
{
public:
    enum PATH_MANAGER_STATE
    {
        kState_None = 0,
        kState_Building = 1
    };

    BSTArrayHeapAllocator agentsAlloc;
    BSTArrayBase agentsBase;
    uint32_t pad3C;
    IMovementControllerRegisterInterface* pRegisterInterface;
    PATH_MANAGER_STATE eState;
    uint32_t pad4C;
    BSTSmartPointer<BSPathingRequest> spRequest;
    BSTSmartPointer<BSPathingSolution> spPath;
    BSTSmartPointer<BSActorPathingMessageQueue> spMessageQueue;
    BSReadWriteLock Lock;
    unsigned int MyID;
    uint32_t pad74;
    IMovementPathManagerDataTracker* pDataTracker;

    virtual void ClearGoal();

private:
    void ClearPath(bool clear);
};

// src: PC_PDB_2019 0x1424ff830
void MovementPathManagerArbiter::ClearGoal()
{
    BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> lock(Lock);

    if (eState == kState_Building)
    {
        spMessageQueue = new BSActorPathingMessageQueue();
    }

    ClearPath(false);
    spRequest.Reset();
    pDataTracker->SetRequest(spRequest);
}
}   // namespace f4m_1424ff830

// @f4 0x1424ff960
namespace f4m_1424ff960 {
class BSReadWriteLock
{
public:
    void UnlockWrite();

    uint32_t writerThread;
    uint32_t lockCount;
};

void FUN_141b109b0(BSReadWriteLock* lock);

class BSAutoWriteLock_1424ff960
{
public:
    explicit BSAutoWriteLock_1424ff960(BSReadWriteLock* lock) : lock(lock) { FUN_141b109b0(lock); }
    ~BSAutoWriteLock_1424ff960()
    {
        if (lock)
            lock->UnlockWrite();
    }

    BSReadWriteLock* lock;
};

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);

void* AllocateDefaultAlignedBytes(size_t size);

// A block whose reference count sits at 0x00.
struct UnknownData_1424ff960
{
    long refCount;
};

// A reference-counted object (0x38 bytes) whose count sits at 0x00.
struct UnknownShared_1424ff960
{
    long refCount;
};

struct UnknownHandle_1424ff960
{
    void* object;
};

void FUN_14249c4f0(UnknownData_1424ff960* data);
UnknownShared_1424ff960* FUN_14000d3a0(void* memory);
void FUN_14000da30(UnknownShared_1424ff960* shared, uint32_t flags);
void* FUN_14000e820();
bool FUN_1424a4ab0(void* manager, UnknownHandle_1424ff960* handle, UnknownShared_1424ff960** shared, bool flag);

class UnknownOwner_1424ff960
{
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void FUN_1424ff960();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual void Unk40();
    virtual void Unk48();
    virtual void Unk50();
    virtual void Unk58();
    virtual void Unk60();
    virtual void Unk68();
    virtual void Unk70();
    virtual void Unk78();
    virtual void Unk80();
    virtual void Unk88();
    virtual void Unk90();
    virtual void Unk98();
    virtual void UnkA0();
    virtual void UnkA8();
    virtual void UnkB0();
    virtual void UnkB8();
    virtual void UnkC0();
    virtual bool UnkC8(UnknownHandle_1424ff960* handle);
};

class UnknownListener_1424ff960
{
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10(UnknownHandle_1424ff960* handle);
};

class UnknownBaseA_1424ff960
{
public:
    virtual void Unk00();

    uint64_t unk08;
    UnknownOwner_1424ff960* owner;
};

class UnknownBaseB_1424ff960
{
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10(UnknownHandle_1424ff960* handle);
    virtual void FUN_1424ff960();
};

class Unknown_1424ff960;
void FUN_142500ce0(Unknown_1424ff960* object, bool flag);

class Unknown_1424ff960 : public UnknownBaseA_1424ff960, public UnknownBaseB_1424ff960
{
public:
    virtual void FUN_1424ff960();


    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    int state;
    UnknownHandle_1424ff960 handle;
    UnknownData_1424ff960* data;
    UnknownShared_1424ff960* shared;
    BSReadWriteLock lock;
    uint64_t unk70;
    UnknownListener_1424ff960* listener;
};

void Unknown_1424ff960::FUN_1424ff960()
{
    BSAutoWriteLock_1424ff960 guard(&lock);
    if (!handle.object)
        return;
    listener->Unk10(&handle);
    // State 1 first replaces the shared object, then continues as state 2.
    if (state != 0) {
        switch (state) {
        case 1: {
            void* memory = AllocateDefaultAlignedBytes(0x38);
            UnknownShared_1424ff960* created = memory ? FUN_14000d3a0(memory) : nullptr;
            UnknownShared_1424ff960* old = shared;
            if (created != old) {
                if (created)
                    _InterlockedIncrement(&created->refCount);
                shared = created;
                if (old && !_InterlockedDecrement(&old->refCount))
                    FUN_14000da30(old, 1);
            }
        }
        case 2: {
            bool accepted = owner->UnkC8(&handle);
            Unk10(&handle);
            UnknownData_1424ff960* held = data;
            if (held) {
                data = nullptr;
                if (!_InterlockedDecrement(&held->refCount)) {
                    FUN_14249c4f0(held);
                    if (DAT_1438cce00 != 2)
                        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                    DAT_1438cc980.Deallocate(held, false);
                }
            }
            if (accepted && FUN_1424a4ab0(FUN_14000e820(), &handle, &shared, true))
                state = 1;
            else
                FUN_142500ce0(this, true);
            break;
        }
        }
    }
    UnknownData_1424ff960* held = data;
    if (held) {
        data = nullptr;
        if (!_InterlockedDecrement(&held->refCount)) {
            FUN_14249c4f0(held);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            DAT_1438cc980.Deallocate(held, false);
        }
    }
}
}   // namespace f4m_1424ff960

// @f4 0x1424ffb50
namespace f4m_1424ffb50 {
extern char DAT_1438cc980;        // MemoryManager cbuffer (the singleton's storage)
extern uint32_t DAT_1438cce00;    // MemoryManager uiInitFence (2 = ready)

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return *(MemoryManager*)&DAT_1438cc980;
    }
    void* Allocate(size_t auiSize, uint32_t auiAlignment, bool abAligned);
protected:
    static void UpdateInitState(char* buffer, uint32_t* initFence);
};

class BSReadWriteLock
{
public:
    void LockForWrite();
    void UnlockWrite();

    uint32_t uiWriterThread;
    volatile uint32_t uiLockCount;
};

class BSAutoWriteLock
{
public:
    explicit BSAutoWriteLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForWrite(); }
    ~BSAutoWriteLock()
    {
        if (pLock)
            pLock->UnlockWrite();
    }

    BSReadWriteLock* pLock;
};

struct BSTArrayBase_FUN_141b10d00 : BSTArrayBase
{
    BSTArrayBase_FUN_141b10d00();
};

struct BSSpinLock_Zeroed : BSSpinLock
{
    BSSpinLock_Zeroed() { owningThread = 0; lockCount = 0; }
};

template <uint32_t N>
class BSTSmallArrayHeapAllocator
{
public:
    BSTSmallArrayHeapAllocator() : uiCapacity(0x80000000) {}

    uint32_t uiCapacity;            // high bit: the local buffer is in use
    union
    {
        void* pHeap;
        char LocalBuffer[N];
    };
};

// a BSTSmallArray<T, N> with sizeof(T) * N == 0x18 (element type not known)
struct MessageArray_1424ffb50 : public BSTSmallArrayHeapAllocator<0x18>, public BSTArrayBase_FUN_141b10d00
{
};

class BSActorPathingMessageQueue
{
public:
    BSActorPathingMessageQueue() : uiRefCount(0) {}
    void* FUN_14000da30(unsigned int auiFlags);     // scalar deleting destructor
    void* operator new(size_t auiSize) { return MemoryManager::GetSingleton().Allocate(auiSize, 0, false); }

    volatile long uiRefCount;                       // 0x00
    MessageArray_1424ffb50 Messages;                // 0x08 (BSTSmallArray of an unknown element type)
    BSSpinLock_Zeroed QueueLock;                    // 0x30
};

class BSPathingSolution;

class BSPathingRequest
{
public:
    virtual ~BSPathingRequest();
    volatile long uiRefCount;                       // 0x08
    char pad0c[0xd8 - 0x0c];
    uint32_t uiFlags;                               // 0xd8
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCount>
class BSTSmartPointer
{
public:
    T* pPtr;
};

class IMovementPathManagerDataTracker
{
public:
    virtual ~IMovementPathManagerDataTracker();
    virtual void v1();
    virtual void SetRequest(const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>&);
    virtual void SetPath(const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>&, const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount>&);
};

class MovementArbiter
{
public:
    virtual ~MovementArbiter();
    char pad08[0x18 - 8];
};

class IMovementSetGoal
{
public:
    virtual ~IMovementSetGoal();
    virtual void v1();
    virtual void v2();
    virtual void SetPath(const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount>& aspPath, const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>& aspRequest) = 0;
};

class IMovementQueryPathingState
{
public:
    virtual ~IMovementQueryPathingState();
};

class MovementPathManagerArbiter : public MovementArbiter, public IMovementSetGoal, public IMovementQueryPathingState
{
public:
    // src: PC_PDB_2019 0x1424ffb50
    virtual void SetPath(const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount>& aspPath, const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>& aspRequest);
private:
    void SetCurrentPath(const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount>& aspPath);
    void SetStaticPathState(bool abStatic);
public:
    char pAgentsA[0x18];                                                        // 0x28
    void* pRegisterInterface;                                                   // 0x40
    int eState;                                                                 // 0x48
    BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> spRequest;          // 0x50
    BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> spPath;            // 0x58
    BSTSmartPointer<BSActorPathingMessageQueue, BSTSmartPointerIntrusiveRefCount> spMessageQueue; // 0x60
    BSReadWriteLock Lock;                                                       // 0x68
    unsigned int MyID;                                                          // 0x70
    IMovementPathManagerDataTracker* pDataTracker;                              // 0x78
};

// src: PC_PDB_2019 0x1424ffb50
void MovementPathManagerArbiter::SetPath(const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount>& aspPath, const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>& aspRequest)
{
    BSAutoWriteLock lock(&Lock);
    if (eState == 1)
    {
        BSActorPathingMessageQueue* pNew = new BSActorPathingMessageQueue;
        BSActorPathingMessageQueue* pOld = spMessageQueue.pPtr;
        if (pNew != pOld)
        {
            if (pNew)
                _InterlockedIncrement(&pNew->uiRefCount);
            spMessageQueue.pPtr = pNew;
            if (pOld && _InterlockedDecrement(&pOld->uiRefCount) == 0)
                pOld->FUN_14000da30(1);
        }
    }
    {
        BSPathingRequest* pNew = aspRequest.pPtr;
        BSPathingRequest* pOld = spRequest.pPtr;
        if (pNew != pOld)
        {
            if (pNew)
                _InterlockedIncrement(&pNew->uiRefCount);
            spRequest.pPtr = pNew;
            if (pOld && _InterlockedDecrement(&pOld->uiRefCount) == 0)
                delete pOld;
        }
    }
    SetCurrentPath(aspPath);
    pDataTracker->SetRequest(aspRequest);
    pDataTracker->SetPath(aspRequest, aspPath);
    if (spRequest.pPtr && (bool)((spRequest.pPtr->uiFlags >> 11) & 1))
        SetStaticPathState(true);
}
}   // namespace f4m_1424ffb50

// @f4 0x1424ffd50
namespace f4m_1424ffd50 {
struct LockedSlot_1424ffd50 {
    uint8_t unk00[0x38];
    void* value;
    uint8_t unk40[0x08];
    uint8_t lock[8];
};

void FUN_141b10930(void* lock);
void FUN_141b10bf0(void* lock);
void FUN_14000d7d0(void* source, void* destination);

struct LockGuard_1424ffd50 {
    void* lock;
    explicit LockGuard_1424ffd50(void* l) : lock(l) { FUN_141b10930(lock); }
    ~LockGuard_1424ffd50() { if (lock) FUN_141b10bf0(lock); }
};

bool FUN_1424ffd50(LockedSlot_1424ffd50* table, void* source)
{
    LockGuard_1424ffd50 guard(table->lock);
    FUN_14000d7d0(source, &table->value);
    return table->value != 0;
}
}   // namespace f4m_1424ffd50
