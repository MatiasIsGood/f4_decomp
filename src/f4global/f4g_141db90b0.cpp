#include "f4_common.h"
#include "havok_base.h"
#include "MemoryManager.h"
#include "Setting.h"
#include "BSNonReentrantSpinLock.h"
#include <new>

extern const char DAT_142e43708[];  // "HavokJobs"
namespace BSStringPool { class Entry; }
class BSFixedString {
public:
    BSFixedString(const char*);
    ~BSFixedString();
    BSStringPool::Entry* pData;
};
class BSEventFlag { void* hEvent; };

inline void* operator new(size_t size)
{
    return MemoryManager::Instance().Allocate(size, 0, false);
}

namespace BSJobs {
class JobListLocal;
class JobList {
    JobListLocal* pJob;
public:
    JobList(const BSFixedString&, unsigned char, unsigned, unsigned, unsigned, bool, BSEventFlag*, bool);
};
}
class hkTaskQueue;
class hkThreadPool : public hkReferencedObject {};
class bhkThreadPool : public hkThreadPool {
public:
    hkTaskQueue* uiUnknown10; // meaning unknown
    unsigned uiUnknown18; // meaning unknown
    BSJobs::JobList* uiUnknown20; // meaning unknown
    BSEventFlag* uiUnknown28; // meaning unknown
    BSNonReentrantSpinLock uiUnknown30; // meaning unknown
    unsigned uiUnknown34; // meaning unknown

    bhkThreadPool(BSJobs::JobList* list, BSEventFlag* event)
        : uiUnknown20(list), uiUnknown28(event)
    {
        uiUnknown30.uiLock = 0;
    }
};
struct hkJobQueueHwSetup {
    hkJobQueueHwSetup();
    ~hkJobQueueHwSetup();
    unsigned uiUnknown00; // meaning unknown
    bool uiUnknown04; // meaning unknown
    unsigned uiUnknown08; // meaning unknown
    unsigned uiUnknown0C; // meaning unknown
    void* uiUnknown10; // meaning unknown
    int uiUnknown18; // meaning unknown
    unsigned uiUnknown1C; // meaning unknown
};
struct hkJobQueueCinfo {
    hkJobQueueHwSetup uiUnknown00; // meaning unknown
    unsigned uiUnknown20; // meaning unknown
};
class hkJobQueue {
public:
    hkJobQueue(const hkJobQueueCinfo&);
};
class hclWorld { public: static void registerWithJobQueue(hkJobQueue*); };
class hkbBehaviorJobQueueUtils { public: static void registerWithJobQueue(hkJobQueue*); };
enum MEM_CONTEXT
{
};
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT eContext, bool bUnknown, const char* pFile, int iLine)
        : eOldContext(static_cast<MEM_CONTEXT>(DAT_146a8c9c0))
    {
        DAT_146a8c9c0 = eContext;
    }
    ~AutoMemContext() { DAT_146a8c9c0 = eOldContext; }

    MEM_CONTEXT eOldContext;
};
template <class T> struct BSTSingletonSDMOpStaticBuffer {};
template <class T, class Storage> struct BSTSDMTraits { typedef Storage Allocator; };
template <class Traits> struct BSTSingletonSDMBase : Traits, Traits::Allocator {};
template <class T, template <class> class Storage>
struct BSTSingletonSDM : BSTSingletonSDMBase<BSTSDMTraits<T, Storage<T> > > {};
class bhkMultithreadedSystem : public BSTSingletonSDM<bhkMultithreadedSystem, BSTSingletonSDMOpStaticBuffer> {
    SettingT<INISettingCollection> iNumThreads;
    unsigned uiMTResourceOwner;
    hkJobQueue* pJobQueue;
    hkThreadPool* pJobThreadPool;
    BSEventFlag JobsComplete;
    BSJobs::JobList* pJobList;
    void InitMTSystem(unsigned const& arIdToAcquireFor, bool abLargerSPUBufferSize);
};

// src: PC_PDB_2019 0x141db90b0
void bhkMultithreadedSystem::InitMTSystem(unsigned const& arIdToAcquireFor, bool abLargerSPUBufferSize)
{
    AutoMemContext context(static_cast<MEM_CONTEXT>(50), false, 0, 0);
    uiMTResourceOwner = arIdToAcquireFor;
    pJobList = new BSJobs::JobList(BSFixedString(DAT_142e43708), 1, 6, 3, 1, false, &JobsComplete, false);

    bhkThreadPool* pool = new bhkThreadPool(pJobList, &JobsComplete);
    if (pool) {
        pool->uiUnknown34 = 4;
    }
    pJobThreadPool = pool;

    hkJobQueueCinfo jobQueueInfo;
    jobQueueInfo.uiUnknown00.uiUnknown0C = iNumThreads.uValue.i;
    jobQueueInfo.uiUnknown20 = 15;
    jobQueueInfo.uiUnknown00.uiUnknown00 = 1;
    void* queueMemory = hkMemoryRouter::getInstance().heap().blockAlloc(0x350);
    pJobQueue = queueMemory ? new (queueMemory) hkJobQueue(jobQueueInfo) : 0;
    hkbBehaviorJobQueueUtils::registerWithJobQueue(pJobQueue);
    hclWorld::registerWithJobQueue(pJobQueue);
}
