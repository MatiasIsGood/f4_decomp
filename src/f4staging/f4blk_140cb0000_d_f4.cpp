// src/f4staging/f4blk_140cb0000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x140cbd190
namespace f4m_140cbd190 {
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObjectEx(void* hHandle, unsigned long dwMilliseconds, int bAlertable);

// src: PC_PDB_2019 (BSTIteratorBase)
struct BSTIteratorBase
{
    ~BSTIteratorBase() {}
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class iterator : public BSTIteratorBase
    {
    public:
        iterator(T* apCur) : pCur(apCur) {}
        T& operator*() const { return *pCur; }
        iterator& operator++()
        {
            ++pCur;
            return *this;
        }
        bool operator!=(const iterator& arOther) const { return pCur != arOther.pCur; }
        T* pCur;
    };

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(data) + size); }
};

// src: reasoned (JobList completion callback wrapper)
struct JobListCallback
{
    void (*pFunction)(void*);
};

// src: PC_PDB_2019 (BSJobs::JobList)
namespace BSJobs
{
    class JobList
    {
    public:
        void Submit(JobList* apParent, bool abWait);
        bool IsSubmitted() const;

        void* pUnknown00;
        void* hDoneEvent;
        JobListCallback* pCallback;
    };
}

// src: PC_PDB_2019 0x141b50520 (BSJobs::JobList::Reset)
void FUN_141b50520(BSJobs::JobList* apJobList);

// src: reasoned (global job list array)
extern BSTArray<BSJobs::JobList*, BSTArrayHeapAllocator> DAT_145a6bd40;

// src: PC_PDB_2019 (BSThread)
class BSThread
{
public:
    uint8_t uiThreadData[0x50];
};

// src: PC_PDB_2019 (BSTSingletonSDMOpStaticBuffer)
struct BSTSingletonSDMOpStaticBuffer {};

// src: PC_PDB_2019 (BSTSingletonSDM)
template <class T, class Op>
struct BSTSingletonSDM
{
    Op Storage;
};

// src: PC_PDB_2019 (BSEventFlag)
class BSEventFlag
{
public:
    void* hEvent;
};

// src: PC_PDB_2019 0x140cbd190
namespace JobListManager
{
    enum RUNNING_STATE
    {
        RUNNING_STATE_STOPPED = 0
    };

    class ServingThread : public BSThread, public BSTSingletonSDM<ServingThread, BSTSingletonSDMOpStaticBuffer>
    {
    private:
        void RunJobLists();

        BSEventFlag NewWork;
        BSEventFlag WorkDone;
        RUNNING_STATE eState;
        volatile bool bShutDown;
        volatile bool bProcessing;
        volatile bool bRunning;
    };
}

// src: PC_PDB_2019 0x140cbd190
void JobListManager::ServingThread::RunJobLists()
{
    bProcessing = true;
    for (BSJobs::JobList* pJobList : DAT_145a6bd40)
    {
        pJobList->Submit(0, false);
        WaitForSingleObjectEx(pJobList->hDoneEvent, 0xFFFFFFFFu, 0);
        if (pJobList->pCallback)
            pJobList->pCallback->pFunction(0);
    }
    bProcessing = false;
    for (BSJobs::JobList* pJobList : DAT_145a6bd40)
    {
        if (pJobList->IsSubmitted())
            FUN_141b50520(pJobList);
    }
}
}   // namespace f4m_140cbd190
