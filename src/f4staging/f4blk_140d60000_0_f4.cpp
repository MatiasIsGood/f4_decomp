// src/f4staging/f4blk_140d60000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <string.h>
#include "MemoryManager.h"
#include "NiRefObject.h"

// @f4 0x140d60040
namespace f4m_140d60040 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
	unsigned int iHandle;
};

template <class T, class HANDLE = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
	BSPointerHandle() {}

	HANDLE Handle;
};

class TESObjectREFR
{
public:
	virtual ~TESObjectREFR();

	BSPointerHandle<TESObjectREFR> GetHandle();
};

class Projectile : public TESObjectREFR
{
};

struct BSPackedTask
{
	BSPackedTask() { memset(this, 0, sizeof(*this)); }

	unsigned int eType;
	unsigned int pad04;
	BSPointerHandle<TESObjectREFR> hRef;
	unsigned char Data[0x80 - 0x0c];
};

class BSPackedTaskQueue
{
public:
	virtual ~BSPackedTaskQueue();
	virtual bool Queue(const BSPackedTask& arTask);
};

// Task-queue globals (no symbols yet): queueing is enabled, the main thread's id, and the lock the queues share.
extern bool g_1437905d8;
extern unsigned int g_145ac64e8;

// Whether the calling thread is the main thread.
inline bool IsMainThread()
{
	const unsigned int mainThreadID = g_145ac64e8;
	return mainThreadID == GetCurrentThreadId();
}
extern BSSpinLock g_145ac6528;

class TaskQueueInterface
{
public:
	enum TASK_TYPE
	{
		TASK_PROJECTILE_3D_LOADED = 0x87
	};

	static void TaskUnpackFunc(const BSPackedTask& arTask);
	void QueueProjectile3DLoaded(Projectile* apProjectileRef);

	BSPackedTaskQueue* pQueue;
	BSPackedTaskQueue* pSecondaryQueue;
	BSPackedTaskQueue* pActiveQueue;
};

// src: PC_PDB_2019 0x140d60040
void TaskQueueInterface::QueueProjectile3DLoaded(Projectile* apProjectileRef)
{
	if (apProjectileRef)
	{
		BSPackedTask task;
		task.eType = TASK_PROJECTILE_3D_LOADED;
		task.hRef = apProjectileRef->GetHandle();
		if (g_1437905d8 && !IsMainThread())
		{
			bool queued;
			{
				BSAutoLock<BSSpinLock> lock(g_145ac6528);
				queued = pActiveQueue->Queue(task);
			}
			if (queued)
			{
				return;
			}
		}
		TaskUnpackFunc(task);
	}
}
}   // namespace f4m_140d60040

// @f4 0x140d602c0
namespace f4m_140d602c0 {
// src: PC_PDB_2019 TaskQueueInterface::Shutdown

namespace BSJobs {
class JobList {
public:
    ~JobList();
};
}

class TaskQueueInterface {
public:
    static void Shutdown();
};

struct TaskQueueEntry {
    NiRefObject* ptr;
    TaskQueueEntry* next;
};

struct TaskQueueMap {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    void* sentinel;
    uint64_t pad18;
    TaskQueueEntry* entries;
};

extern "C" {
extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern TaskQueueMap DAT_143790648;
extern BSJobs::JobList* DAT_145ac64e0;
extern void* DAT_145ac64f0;
void FUN_140d655a0(void* a, void* b);
}

struct AutoMemContext {
    uint32_t prev;
    AutoMemContext(uint32_t ctx) : prev(DAT_146a8c9c0) { DAT_146a8c9c0 = ctx; }
    ~AutoMemContext() { DAT_146a8c9c0 = prev; }
};

static inline void FreeMemory(void* p)
{
    MemoryManager::Instance().Deallocate(p, false);
}

void TaskQueueInterface::Shutdown()
{
    AutoMemContext ctx(0x57);

    if (DAT_143790648.entries) {
        uint32_t count = DAT_143790648.capacity;
        TaskQueueEntry* entry = DAT_143790648.entries;
        while (count--) {
            if (entry->next) {
                FUN_140d655a0(entry, entry);
                NiRefObject* obj = entry->ptr;
                entry->next = 0;
                if (obj) {
                    obj->DecRefCount();
                }
            }
            ++entry;
        }
        FreeMemory(DAT_143790648.entries);
        DAT_143790648.entries = 0;
        DAT_143790648.capacity = 0;
    } else {
        DAT_143790648.capacity = 0;
    }
    DAT_143790648.freeCount = 0;
    DAT_143790648.lastFree = 0;

    BSJobs::JobList* jobList = DAT_145ac64e0;
    if (jobList) {
        jobList->~JobList();
        FreeMemory(jobList);
        DAT_145ac64e0 = 0;
    }

    void* aux = DAT_145ac64f0;
    if (aux) {
        FreeMemory(aux);
    }
    DAT_145ac64f0 = 0;
}
}   // namespace f4m_140d602c0
