// src/f4staging/f4blk_141b50000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include "Setting.h"
#include <new>

// @f4 0x141b51030
namespace f4m_141b51030 {
// Closes a job list: records where the last signal group ends and appends the terminating job.

// Files the thread's allocations under one memory context for the life of the object.
class ScopedMemoryContext_
{
public:
    explicit ScopedMemoryContext_(uint32_t auiContext) : uiOldContext(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~ScopedMemoryContext_() { DAT_146a8c9c0 = uiOldContext; }

    uint32_t uiOldContext;
};

template <class T>
class BSTAtomicValue
{
public:
    BSTAtomicValue() : value(0) {}
    BSTAtomicValue& operator=(T aValue) { value = aValue; return *this; }

    T value;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    template <class T2, class Allocator2>
    bool CopyTo(BSTArray<T2, Allocator2>& arDestArray) const;

    uint32_t AddDefault_()
    {
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        uint32_t uiIndex = AddUninitialized(functor, capacity, sizeof(T));
        if (uiIndex != (uint32_t)-1)
            new (&static_cast<T*>(data)[uiIndex]) T();
        return uiIndex;
    }
    uint32_t AddUninitialized_()
    {
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        return AddUninitialized(functor, capacity, sizeof(T));
    }
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(data)[auiIndex]; }
    uint32_t GetSize() const { return size; }
};

class BSEventFlag;
extern char DAT_141b53380;
extern char DAT_145be8088;

namespace BSJobs
{
    class JobListLocal
    {
    public:
        struct JobInstance
        {
            void* pJob;
            void* pData;
            void* pUnk10;
        };

        enum
        {
            FLAG_TERMINATED = 0x8,
            FLAG_STATIC_SIGNALS = 0x10
        };

        void AddTerminator();

        BSTArray<JobInstance> JobA;
        BSTArray<BSTAtomicValue<__int64> > SignalJobCountA;
        BSTArray<BSTAtomicValue<__int64> > SignalJobCountAStatic;
        BSTArray<BSTAtomicValue<unsigned int> > StalledJobCountA;
        BSFixedString Name;
        BSEventFlag* ThreadSignOffEvent;
        BSTAtomicValue<__int64> lDoneGuards[4];
        BSTAtomicValue<__int64> CurrentJob;
        BSTAtomicValue<__int64> lNumThreadsSignedUp;
        BSTAtomicValue<__int64> lVersion;
        BSTAtomicValue<__int64>* lpWaitForGuard;
        BSEventFlag* pEventFlag;
        unsigned int NumSyncs;
        unsigned int LastSignalJob;
        unsigned int CurrentDoneGuard;
        unsigned int UsedThreads;
        unsigned int Flags;
        unsigned char OverallPriority;
    };
}

// src: PC_PDB_2019 0x141b51030
void BSJobs::JobListLocal::AddTerminator()
{
    ScopedMemoryContext_ context(0x56);
    if (static_cast<unsigned char>(Flags >> 3) & 1)
        return;

    uint32_t uiNumJobs = JobA.GetSize();
    uint32_t uiSignal = SignalJobCountA.AddDefault_();
    SignalJobCountA[uiSignal] = uiNumJobs - LastSignalJob;
    if (static_cast<unsigned char>(Flags >> 4) & 1)
        SignalJobCountA.CopyTo(SignalJobCountAStatic);

    JobInstance& rJob = JobA[JobA.AddUninitialized_()];
    rJob.pJob = &DAT_141b53380;
    rJob.pData = &DAT_145be8088;
    Flags |= FLAG_TERMINATED;
}
}   // namespace f4m_141b51030

// @f4 0x141b51720
namespace f4m_141b51720 {
namespace BSJobs {
class JobList;
}

// Result of a conditional-remove predicate: remove the element and stop, or keep it and go on.
enum ConditionalRemoveResult
{
    kRemoveAndStop = 0,
    kKeepAndContinue = 1
};

// Removes one specific job list from an array of job lists.
struct RemoveJobListFunctor
{
    BSJobs::JobList* pJobList;

    bool operator()(BSJobs::JobList* apJobList) const
    {
        return apJobList == pJobList;
    }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class iterator
    {
    public:
        iterator(T* apPtr) : pPtr(apPtr) {}
        ~iterator() {}

        T& operator*() const { return *pPtr; }
        iterator& operator++() { ++pPtr; return *this; }
        bool operator!=(const iterator& aRhs) const { return pPtr != aRhs.pPtr; }

        T* pPtr;
    };

    iterator begin()
    {
        return iterator(this->size == 0 ? static_cast<T*>(0) : static_cast<T*>(this->data));
    }

    iterator end()
    {
        return iterator(this->size == 0 ? static_cast<T*>(0) : static_cast<T*>(this->data) + this->size);
    }

    void Clear()
    {
        if (this->data)
        {
            this->size = 0;
        }
    }

    void RemoveFast(uint32_t auiIndex, uint32_t auiCount)
    {
        uint32_t moveCount = auiCount;
        uint32_t tail = this->size - auiIndex - auiCount;
        if (tail < moveCount)
            moveCount = tail;
        this->MoveItems(this->data, auiIndex, this->size - moveCount, moveCount, sizeof(T));
        this->size -= auiCount;
    }

    void Remove(uint32_t auiIndex, uint32_t auiCount)
    {
        if (auiCount == this->size)
        {
            Clear();
        }
        else
        {
            this->MoveItems(this->data, auiIndex, auiIndex + auiCount, this->size - auiIndex - auiCount, sizeof(T));
            this->size -= auiCount;
        }
    }

    iterator EraseFast(iterator aIter)
    {
        uint32_t index = static_cast<uint32_t>(aIter.pPtr - static_cast<T*>(this->data));
        RemoveFast(index, 1);
        return iterator(this->size == 0 ? static_cast<T*>(0) : static_cast<T*>(this->data) + index);
    }

    iterator Erase(iterator aIter)
    {
        uint32_t index = static_cast<uint32_t>(aIter.pPtr - static_cast<T*>(this->data));
        Remove(index, 1);
        return iterator(this->size == 0 ? static_cast<T*>(0) : static_cast<T*>(this->data) + index);
    }

    void FUN_141b51720(const RemoveJobListFunctor& aFunctor, bool abRemoveFast);
};

// src: PC_PDB_2019 0x141b51720
template <class T, class Allocator>
void BSTArray<T, Allocator>::FUN_141b51720(const RemoveJobListFunctor& aFunctor, bool abRemoveFast)
{
    iterator it = begin();
    ConditionalRemoveResult result = kKeepAndContinue;
    while (it != end() && result == kKeepAndContinue)
    {
        bool bRemove = aFunctor(*it);
        result = bRemove ? kRemoveAndStop : kKeepAndContinue;
        if (bRemove)
        {
            if (abRemoveFast)
                it = EraseFast(it);
            else
                it = Erase(it);
        }
        else
        {
            ++it;
        }
    }
}

template void BSTArray<BSJobs::JobList*, BSTArrayHeapAllocator>::FUN_141b51720(const RemoveJobListFunctor& aFunctor, bool abRemoveFast);
}   // namespace f4m_141b51720
