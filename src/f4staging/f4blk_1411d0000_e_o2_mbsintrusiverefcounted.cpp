// src/f4staging/f4blk_1411d0000_e_o2_mbsintrusiverefcounted.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSIntrusiveRefCounted.h"
#include "BSReadWriteLock.h"
#include "BSTSingletonSDM.h"
#include "MemoryManager.h"

// @f4 0x1411def60
#pragma push_macro("BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS")
namespace f4m_1411def60 {
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x1411def60, path update results
class CombatPath
{
public:
    enum STATE
    {
        kPathUnavailable = 6,
        kPathPending = 7,
        kPathReady = 8
    };
};

// src: PC_PDB_2019 0x1424c2110
class BSPathingRequest : public BSIntrusiveRefCounted
{
public:
    virtual void* Delete(unsigned int flags); // src: reasoned name for the deleting destructor slot
};

// src: PC_PDB_2019 0x14249c4f0
class BSPathingSolution : public BSIntrusiveRefCounted
{
public:
    ~BSPathingSolution();
};


// src: PC_PDB_2019 0x1424a4760
class BSActorPathingMessage;
class BSActorPathingMessageQueue : public BSIntrusiveRefCounted
{
public:
    bool TryPop(BSActorPathingMessage& message) throw(); // Q14: The queue read leaves the message eligible for scoped cleanup.
};

void* FUN_14000da30(BSActorPathingMessageQueue* queue, unsigned int flags) throw(); // Q14: Queue deletion is nonthrowing.

// src: PC_PDB_2019 0x14000d7d0, intrusive ownership policy
template<class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Acquire(T* object)
    {
        _InterlockedIncrement(reinterpret_cast<long*>(&object->uiRefCount));
    }

    static void Release(T* object)
    {
        delete object;
    }
};

template<>
inline void BSTSmartPointerIntrusiveRefCount<BSPathingRequest>::Release(BSPathingRequest* object)
{
    object->Delete(1);
}

template<>
inline void BSTSmartPointerIntrusiveRefCount<BSActorPathingMessageQueue>::Release(BSActorPathingMessageQueue* object)
{
    FUN_14000da30(object, 1);
}

template<>
inline void BSTSmartPointerIntrusiveRefCount<BSPathingSolution>::Release(BSPathingSolution* object)
{
    object->~BSPathingSolution();
    MemoryManager::Instance().Deallocate(object, false);
}

// src: PC_PDB_2019 0x14000d7d0
template<class T, template<class> class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(nullptr) {}
    explicit BSTSmartPointer(T* object) : pPtr(object) {}
    void Release()
    {
        if (pPtr && pPtr->DecRef() == 0)
            RefCount<T>::Release(pPtr);
    }

    const BSTSmartPointer& operator=(const BSTSmartPointer& other)
    {
        return operator=(other.pPtr);
    }

    BSTSmartPointer& operator=(T* object)
    {
        if (pPtr != object)
        {
            T* previous = pPtr;
            if (object)
                RefCount<T>::Acquire(object);
            pPtr = object;
            if (previous && previous->DecRef() == 0)
                RefCount<T>::Release(previous);
        }
        return *this;
    }

    T* get() const { return pPtr; }

    void Attach(T* object)
    {
        if (object)
        {
            RefCount<T>::Acquire(object);
            pPtr = object;
        }
    }

    void Release(T* object)
    {
        if (object && object->DecRef() == 0)
            RefCount<T>::Release(pPtr);
    }

    void Reset(T* previous)
    {
        pPtr = nullptr;
        if (reinterpret_cast<uintptr_t>(previous) > 0 && previous->DecRef() == 0)
            RefCount<T>::Release(previous);
    }

private:
    T* pPtr;
};

template<>
inline void BSTSmartPointer<BSPathingSolution>::Release()
{
    if (pPtr && pPtr->DecRef() == 0)
    {
        BSPathingSolution* solution = pPtr;
        solution->~BSPathingSolution();
        MemoryManager::Instance().Deallocate(solution, false);
    }
}

template<>
const BSTSmartPointer<BSPathingSolution>& BSTSmartPointer<BSPathingSolution>::operator=(
    const BSTSmartPointer<BSPathingSolution>& other);

// src: PC_PDB_2019 0x1424a4430, message carries the result of a request
class BSActorPathingMessage
{
public:
    enum Result
    {
        kSuccess
    };

    BSActorPathingMessage();
    ~BSActorPathingMessage() throw();

    Result result;
    BSTSmartPointer<BSPathingRequest> spRequest;
    BSTSmartPointer<BSPathingSolution> spSolution;
};

// src: PC_PDB_2019 0x141b10830
namespace BSCRC32
{
    void GenerateCRC(unsigned int& crc, uint64_t key, unsigned int seed);
}

// src: reasoned name, retains a read lock for a scoped lookup
class PathMapReadGuard
{
public:
    explicit PathMapReadGuard(BSReadWriteLock* lock) : lock(lock)
    {
        lock->LockForRead();
    }

    ~PathMapReadGuard()
    {
        if (lock)
            lock->UnlockRead();
    }

private:
    BSReadWriteLock* lock;
};

// src: PC_PDB_2019 0x1411def60
class CombatPathManager : public BSTSingletonSDM<CombatPathManager, BSTSingletonSDMOpStaticBuffer>
{
public:
    struct QueuedPathData
    {
        explicit QueuedPathData(BSPathingSolution*& solution) : spSolution(solution = nullptr) {}

        BSTSmartPointer<BSActorPathingMessageQueue> spQueue;
        BSTSmartPointer<BSPathingRequest> spRequest;
        BSTSmartPointer<BSPathingSolution> spSolution;
    };

    CombatPath::STATE UpdatePath(const CombatPath* apPath);

protected:
    void SetPathData(const CombatPath* path, const QueuedPathData& pathData) throw(); // Q14: Path publication is nonthrowing.

private:
    // src: PC_PDB_2019 0x1411e01b0, scatter table entry and collision link
    struct PathEntry
    {
        const CombatPath* key;
        QueuedPathData value;
        PathEntry* next;
    };

    // src: reasoned names, scatter table storage and lookup
    struct PathTable
    {
        const PathEntry* Find(const CombatPath* path, unsigned int hash) const
        {
            const PathEntry* match = nullptr;
            if (entries)
            {
                const PathEntry* entry = &entries[hash & (capacity - 1)];
                if (entry && entry->next)
                {
                    do
                    {
                        if (entry->key == path)
                        {
                            match = entry;
                            break;
                        }
                        entry = entry->next;
                    } while (entry && entry != sentinel);
                }
            }
            return match;
        }

        bool GetAt(const CombatPath* path, QueuedPathData& value, BSPathingSolution*& solution) const
        {
            unsigned int hash;
            BSCRC32::GenerateCRC(hash, reinterpret_cast<uint64_t>(path), 0);
            const PathEntry* entry = Find(path, hash);
            bool found = entry != nullptr;
            if (found)
            {
                value.spQueue.Attach(entry->value.spQueue.get());
                value.spRequest.Attach(entry->value.spRequest.get());
                value.spSolution = entry->value.spSolution;
                solution = value.spSolution.get();
            }
            return found;
        }

        uint64_t tableState;
        unsigned int minimumCapacity;
        unsigned int capacity;
        unsigned int freeCount;
        unsigned int freeOffset;
        const PathEntry* sentinel;
        uint64_t allocatorState;
        PathEntry* entries;
    };

    PathTable PathMap;
    BSReadWriteLock Lock;


};

// src: PC_PDB_2019 0x1411def60
CombatPath::STATE CombatPathManager::UpdatePath(const CombatPath* apPath)
{
    CombatPath::STATE state = CombatPath::kPathUnavailable;
    BSPathingSolution* solution;
    QueuedPathData pathData(solution);
    // Q14: The lookup lock and the message queue occupy disjoint phases.
    union
    {
        BSReadWriteLock* readLock;
        BSActorPathingMessageQueue* queue;
    };
    readLock = &Lock;
    readLock->LockForRead();
    bool found = PathMap.GetAt(apPath, pathData, solution);
    if (readLock)
        readLock->UnlockRead();

    if (found)
    {
        if (solution)
        {
            state = CombatPath::kPathReady;
        }
        else if ((queue = pathData.spQueue.get()) != nullptr)
        {
            state = CombatPath::kPathPending;
            BSActorPathingMessage pathMsg;
            if (queue->TryPop(pathMsg))
            {
                pathData.spQueue.Reset(queue);
                if (pathMsg.result == BSActorPathingMessage::kSuccess)
                {
                    pathData.spSolution.Attach(pathMsg.spSolution.get());
                    state = CombatPath::kPathReady;
                }
                else
                {
                    state = CombatPath::kPathUnavailable;
                }
                SetPathData(apPath, pathData);
                solution = pathData.spSolution.get();
            }
        }
    }
    pathData.spSolution.Release(solution);
    pathData.spRequest.Release();
    pathData.spQueue.Release();
    return state;
}
}   // namespace f4m_1411def60
#pragma pop_macro("BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS")
