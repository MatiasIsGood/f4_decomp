// src/f4staging/f4blk_141d70000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "Setting.h"
#include <new>
#include "BSSpinLock.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141d72090
namespace f4m_141d72090 {
// Files the allocations of a scope under one memory context.
struct MemoryContextScope {
    MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }

    uint32_t uiPrevious;
};

class BSReadWriteLock {
public:
    void LockForWrite();
    void UnlockWrite();

    unsigned int uiWriterThread;
    unsigned int uiLock;
};

// Holds a write lock for the length of a scope.
class BSAutoWriteLock {
public:
    explicit BSAutoWriteLock(BSReadWriteLock& arLock) : pLock(&arLock) { pLock->LockForWrite(); }
    ~BSAutoWriteLock()
    {
        if (pLock)
            pLock->UnlockWrite();
    }

    BSReadWriteLock* pLock;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* QData() { return static_cast<T*>(this->data); }

    int GetItemIndex(const T& aItem)
    {
        int iIndex = -1;
        for (uint32_t i = 0; i < this->size && iIndex == -1; ++i)
        {
            if (QData()[i] == aItem)
                iIndex = i;
        }
        return iIndex;
    }

    uint32_t Add(const T& aItem)
    {
        BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
        const uint32_t uiIndex = this->AddUninitialized(kFunctor, this->capacity, sizeof(T));
        new (&QData()[uiIndex]) T(aItem);
        return uiIndex;
    }
};

class bhkIWorldStepListener;

class bhkWorld {
public:
    void AddPhysicsStepListener(bhkIWorldStepListener& arListener);

    unsigned char unknown0[0x18];
    BSTArray<bhkIWorldStepListener*, BSTArrayHeapAllocator> StepListenerA;   // 0x18
    unsigned char unknown30[0x18];
    BSReadWriteLock StepListenerALock;                                        // 0x48
};

// src: PC_PDB_2019 0x141d72090
// Adds a listener to the physics step, once, under the listener list's write lock (memory context 51).
void bhkWorld::AddPhysicsStepListener(bhkIWorldStepListener& arListener)
{
    MemoryContextScope kContext(51);
    BSAutoWriteLock kLock(StepListenerALock);
    bhkIWorldStepListener* pListener = &arListener;
    if (StepListenerA.GetItemIndex(pListener) == -1)
        StepListenerA.Add(pListener);
}
}   // namespace f4m_141d72090

// @f4 0x141d72190
namespace f4m_141d72190 {
class BSReadWriteLock {
public:
    void LockForWrite();
    void UnlockWrite();

private:
    uint32_t writerThread;
    volatile uint32_t lockState;
};

template <class T> struct BSAutoLockWriteLockPolicy {
    static void Lock(T& lock) { lock.LockForWrite(); }
    static void Unlock(T& lock) { lock.UnlockWrite(); }
};

enum MEM_CONTEXT { kHavokContext = 0x33 };
extern __declspec(thread) MEM_CONTEXT DAT_146a8c9c0;

class AutoMemContext {
public:
    explicit AutoMemContext(MEM_CONTEXT context) : previousContext(DAT_146a8c9c0)
    {
        DAT_146a8c9c0 = context;
    }
    ~AutoMemContext() { DAT_146a8c9c0 = previousContext; }

private:
    MEM_CONTEXT previousContext;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Find(const T& value) const
    {
        const uint32_t notFound = static_cast<uint32_t>(-1);
        uint32_t index = notFound;
        for (uint32_t i = 0; i < size && index == notFound; ++i) {
            if (static_cast<const T*>(data)[i] == value) {
                index = i;
            }
        }
        return index;
    }

    void Remove(uint32_t index)
    {
        if (size == 1) {
            if (data) {
                size = 0;
            }
        } else {
            MoveItems(data, index, index + 1, size - index - 1, sizeof(T));
            --size;
        }
    }
};

class bhkIWorldStepListener;

class bhkWorld {
public:
    bool RemovePhysicsStepListener(bhkIWorldStepListener& listener);

private:
    unsigned char m_baseAndTaskQueue[0x18];
    BSTArray<bhkIWorldStepListener*> StepListenerA;
    void* spBehaviorInterface;
    BSReadWriteLock CharProxyManagerLock;
    BSReadWriteLock CharRigidBodyManagerLock;
    BSReadWriteLock StepListenerALock;
};

// src: PC_PDB_2019 0x141d72190
bool bhkWorld::RemovePhysicsStepListener(bhkIWorldStepListener& listener)
{
    AutoMemContext context(kHavokContext);
    bool removed = false;
    BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> lock(StepListenerALock);
    const uint32_t index = StepListenerA.Find(&listener);
    if (index != static_cast<uint32_t>(-1)) {
        StepListenerA.Remove(index);
        removed = true;
    }
    return removed;
}
}   // namespace f4m_141d72190

// @f4 0x141d72510
namespace f4m_141d72510 {
// The thread is inside a Havok world step (the world is already locked for it).
extern __declspec(thread) bool DAT_146a8d539;

class BSReadWriteLock
{
public:
    void LockForRead();
    void LockForWrite();
    void UnlockRead();
    void UnlockWrite();
};

class hknpWorld
{
public:
    enum AdditionMode { DO_NOT_ADD_BODIES, ADD_BODIES_NOW, ADD_BODIES_LATER };
    enum AdditionFlagsEnum { ADD_AS_ACTIVE = 1 };
};

struct hknpActivationMode
{
    enum Enum { KEEP_DEACTIVATED, ACTIVATE };
};

template <typename BITS, typename STORAGE>
class hkFlags
{
public:
    hkFlags(STORAGE s) : m_storage(s) {}
    STORAGE m_storage;
};

class hknpPhysicsSystem
{
public:
    void addToWorld(hknpWorld::AdditionMode mode, hkFlags<hknpWorld::AdditionFlagsEnum, unsigned char> flags,
                    hknpActivationMode::Enum activationMode);
};

class hknpBSWorld : public hknpWorld
{
public:
    char unk00[0x6d8];
    BSReadWriteLock worldLock;   // 6d8
};

// Scoped lock on a Havok world; does nothing while the thread is inside the world's step.
struct hknpBSWorldLock
{
    enum { kRead, kWrite, kNone };

    hknpBSWorldLock(hknpBSWorld* w, int m) : world(w), mode(m)
    {
        if (!DAT_146a8d539)
        {
            if (world)
            {
                if (mode == kRead)
                    world->worldLock.LockForRead();
                else
                    world->worldLock.LockForWrite();
            }
        }
        else
        {
            world = 0;
            mode = kNone;
        }
    }
    ~hknpBSWorldLock()
    {
        if (world)
        {
            if (mode == kRead)
                world->worldLock.UnlockRead();
            else
                world->worldLock.UnlockWrite();
        }
    }

    hknpBSWorld* world;
    int mode;
};

class bhkWorld
{
public:
    void AddPhysicsSystem(hknpPhysicsSystem& system, bool activate);

    char unk00[0x60];
    hknpBSWorld* pWorld;   // 60
    char unk68[0x15c - 0x68];
    hknpWorld::AdditionMode additionMode;   // 15c
};

// src: symbol map (?AddPhysicsSystem@bhkWorld@@QEAAXAEAVhknpPhysicsSystem@@_N@Z)
void bhkWorld::AddPhysicsSystem(hknpPhysicsSystem& system, bool activate)
{
    hknpBSWorldLock lock(pWorld, hknpBSWorldLock::kWrite);
    if (!activate)
        system.addToWorld(additionMode, hknpWorld::ADD_AS_ACTIVE, hknpActivationMode::KEEP_DEACTIVATED);
    else
        system.addToWorld(additionMode, 0, hknpActivationMode::ACTIVATE);
}
}   // namespace f4m_141d72510

// @f4 0x141d72770
namespace f4m_141d72770 {
class BSReadWriteLock {
public:
    void LockForWrite();
    void UnlockRead();
    void UnlockWrite();
};

extern __declspec(thread) bool DAT_146a8d539;

class hknpWorld {
public:
    enum AdditionMode { ADD_BODY_NOW = 0 };
    enum AdditionFlagsEnum { NO_ADDITION_FLAGS = 0 };
};

class hknpBSWorld : public hknpWorld {
public:
    BSReadWriteLock& GetWorldLock()
    {
        return *reinterpret_cast<BSReadWriteLock*>(reinterpret_cast<char*>(this) + 0x6d8);
    }

    static bool IsLockingDisabled()
    {
        return DAT_146a8d539;
    }
};

class hknpRagdollData;
class hknpPhysicsSystem {
public:
    enum Flags { ADD_TO_WORLD_AND_ACTIVATE = 5 };
};

class hknpRagdoll {
public:
    hknpRagdoll(const hknpRagdollData* data, hknpWorld* world, const hkTransformf& transform,
                hknpWorld::AdditionMode mode, hkFlags<hknpWorld::AdditionFlagsEnum, unsigned char> additionFlags,
                hknpPhysicsSystem::Flags flags);

    static hknpRagdoll* Allocate()
    {
        const int objectSize = 88;
        return static_cast<hknpRagdoll*>(static_cast<hkMemoryRouter*>(TlsGetValue(DAT_145b02960))->heap().blockAlloc(objectSize));
    }
};

class bhkWorld {
    hknpBSWorld* GetWorldNP() const
    {
        return *reinterpret_cast<hknpBSWorld* const*>(reinterpret_cast<const char*>(this) + 0x60);
    }

public:
    hknpRagdoll* CreateRagdollInstance(hknpRagdollData& arPhysicsSystem, const hkTransformf& arInitialTransf);
};

// src: PC_PDB_2019 0x141d72770
hknpRagdoll* bhkWorld::CreateRagdollInstance(hknpRagdollData& arPhysicsSystem, const hkTransformf& arInitialTransf)
{
    hknpBSWorld* world = GetWorldNP();
    enum LockMode { kRead, kWrite, kNone };
    LockMode lockMode = kWrite;
    if (!hknpBSWorld::IsLockingDisabled()) {
        if (world)
            world->GetWorldLock().LockForWrite();
    } else {
        world = nullptr;
        lockMode = kNone;
    }

    hknpRagdoll* result = nullptr;
    if (hknpRagdoll* storage = hknpRagdoll::Allocate()) {
        result = ::new (storage) hknpRagdoll(&arPhysicsSystem, GetWorldNP(), arInitialTransf,
                                             hknpWorld::ADD_BODY_NOW, hknpWorld::NO_ADDITION_FLAGS,
                                             hknpPhysicsSystem::ADD_TO_WORLD_AND_ACTIVATE);
    }
    if (world) {
        if (lockMode == kRead)
            world->GetWorldLock().UnlockRead();
        else
            world->GetWorldLock().UnlockWrite();
    }
    return result;
}
}   // namespace f4m_141d72770
