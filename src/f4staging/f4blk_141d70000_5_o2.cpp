// src/f4staging/f4blk_141d70000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <new>
#include <intrin.h>
#include "MemoryManager.h"

// @f4 0x141d75080
namespace f4m_141d75080 {
struct ScatterEntry_141d75080 {
    uint64_t key;
    ScatterEntry_141d75080* next;
    ScatterEntry_141d75080(const uint64_t& newKey, ScatterEntry_141d75080* nextEntry)
        : key(newKey), next(nextEntry) {}
};

struct ScatterTable_141d75080;
extern ScatterEntry_141d75080* FUN_141d7b760(ScatterTable_141d75080* table, ScatterEntry_141d75080* entries);
extern void FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterTable_141d75080 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_141d75080* sentinel;
    int SetAtIfNotPresent(ScatterEntry_141d75080* entries, uint32_t hash, const uint64_t* key);
};

// src: PC_PDB_2019 0x141d75080
int ScatterTable_141d75080::SetAtIfNotPresent(ScatterEntry_141d75080* entries, uint32_t hash, const uint64_t* key) {
    int result = 0;
    if (entries) {
        ScatterEntry_141d75080* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_141d75080(*key, sentinel);
            --freeCount;
            result = 1;
        } else {
            ScatterEntry_141d75080* cur = entry;
            do {
                if (cur->key == *key) {
                    result = -1;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_141d75080* freeEntry = FUN_141d7b760(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b10830(&existingHash, entry->key, 0);
                    ScatterEntry_141d75080* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_141d75080(*key, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_141d75080), entry, sizeof(ScatterEntry_141d75080));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_141d75080(*key, sentinel);
                    }
                    result = 1;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_141d75080

// @f4 0x141d751d0
namespace f4m_141d751d0 {
void FUN_141b10830(uint32_t* a_hash, uint64_t a_key, uint32_t a_seed);

struct HashMap_140bc0110_141d751d0
{
    uint32_t unk00;     // 00
    uint32_t capacity;  // 04
    uint64_t unk08;     // 08
    void* sentinel;     // 10
    uint64_t unk18;     // 18
    void* entries;      // 20

    int FUN_141d75080(void* a_entries, uint32_t a_hash, void** a_key, void* a_value, void* a_extra);
    void FUN_141d7c210();
    static uint32_t CalculateHash(void* a_key)
    {
        uint32_t hash;
        FUN_141b10830(&hash, (uint64_t)a_key, 0);
        return hash;
    }

    bool FUN_141d751d0(void** a_key, void* a_value, void* a_extra);
};

bool HashMap_140bc0110_141d751d0::FUN_141d751d0(void** a_key, void* a_value, void* a_extra)
{
    uint32_t hash = CalculateHash(*a_key);
    int result = FUN_141d75080(entries, hash, a_key, a_value, a_extra);
    while (result == 0) {
        FUN_141d7c210();
        result = FUN_141d75080(entries, hash, a_key, a_value, a_extra);
    }
    return result == 1;
}
}   // namespace f4m_141d751d0

// @f4 0x141d75270
namespace f4m_141d75270 {
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void* handle, unsigned long milliseconds);
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObjectEx(void* handle, unsigned long milliseconds, int alertable);
extern "C" __declspec(dllimport) int __stdcall ReleaseSemaphore(void* handle, long releaseCount, long* previousCount);

struct Job {
    virtual void slot_0();
    virtual void slot_1();
    virtual void slot_2();
    virtual void DeleteThis();
    virtual void Run();
    uint32_t memSizeAndRefCount;
};

struct Entry {
    Job* job;
    int state;
    int field_0c;
};

struct Queue {
    Entry* entries;
    int count;
    int field_0c;
    int field_10;
    int field_14;
    int field_18;
};

struct Batch {
    uint8_t pad_00[0x20];
    uint32_t count;
    uint32_t signalCount;
    uint32_t releaseCount;
};

struct Pool;

struct Group {
    uint8_t pad_00[0x38];
    void* handle;
};

void FUN_141d77490(Batch* batch, Queue* queue);
void FUN_141b50520(Pool* pool);
void FUN_141b503d0(Pool* pool, void* callback, Batch* batch, int flags);
void FUN_141b50500(Pool* pool, int mode, bool wait);
void FUN_141b0ed40(Batch* batch);

extern void* DAT_146542cb0;
extern Group* DAT_1459db6b0;
extern char DAT_141d73240;

static inline void RemoveReference(Job* job)
{
    if (static_cast<uint16_t>(job->memSizeAndRefCount >> 16) != 0) {
        uint32_t oldValue;
        uint32_t newValue;
        do {
            oldValue = job->memSizeAndRefCount;
            newValue = (oldValue & 0xFFFF0000) | (((oldValue & 0xFFFF) - 1) & 0xFFFF);
        } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&job->memSizeAndRefCount), newValue, oldValue) != oldValue);
        if ((newValue & 0xFFFF) == 0)
            job->DeleteThis();
    }
}

void FUN_141d75270(Queue* queue, Pool* pool, uint32_t limit, bool flag)
{
    bool empty;
    do {
        empty = queue->count == 0;
        if (!empty) {
            if (queue->count == 1 && queue->entries[0].state == 1) {
                queue->entries[0].job->Run();
            } else {
                Batch batch;
                FUN_141d77490(&batch, queue);
                FUN_141b50520(pool);
                uint32_t count = batch.count;
                if (limit < count)
                    count = limit;
                batch.signalCount = flag ? count : 0;
                if (batch.signalCount != 0) {
                    while (WaitForSingleObject(DAT_146542cb0, 0) != 0x102) {
                    }
                    ReleaseSemaphore(DAT_146542cb0, batch.releaseCount, 0);
                }
                if (count != 0) {
                    uint64_t remaining = count;
                    do {
                        FUN_141b503d0(pool, &DAT_141d73240, &batch, 0);
                        --remaining;
                    } while (remaining != 0);
                }
                FUN_141b50500(pool, 0, !flag);
                WaitForSingleObjectEx(DAT_1459db6b0->handle, 0xFFFFFFFF, 0);
                FUN_141b0ed40(&batch);
            }
        }
        Entry* entries = queue->entries;
        for (int index = queue->count - 1; index >= 0; --index) {
            Job* job = entries[index].job;
            if (job != 0)
                RemoveReference(job);
            entries[index].job = 0;
        }
        queue->count = 0;
        queue->field_18 = 0;
    } while (!empty);
}
}   // namespace f4m_141d75270

// @f4 0x141d75410
namespace f4m_141d75410 {
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void* handle, unsigned long milliseconds);
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObjectEx(void* handle, unsigned long milliseconds, int alertable);
extern "C" __declspec(dllimport) int __stdcall ReleaseSemaphore(void* handle, long releaseCount, long* previousCount);

struct Job {
    virtual void slot_0();
    virtual void slot_1();
    virtual void slot_2();
    virtual void DeleteThis();
    virtual void Run();
    uint32_t memSizeAndRefCount;
};

struct Entry {
    Job* job;
    int state;
    int field_0c;
};

struct Queue {
    Entry* entries;
    int count;
    int field_0c;
    int field_10;
    int field_14;
    int field_18;
};

struct Batch {
    uint8_t pad_00[0x20];
    uint32_t count;
    uint32_t signalCount;
    uint32_t releaseCount;
};

struct Pool;

struct Group {
    uint8_t pad_00[0x38];
    void* handle;
};

void FUN_141d77490(Batch* batch, Queue* queue);
void FUN_141b50520(Pool* pool);
void FUN_141b503d0(Pool* pool, void* callback, Batch* batch, int flags);
void FUN_141b50500(Pool* pool, int mode, bool wait);
void FUN_141b0ed40(Batch* batch);

extern void* DAT_146542cb0;
extern Group* DAT_1459db6b0;
extern char DAT_141d73240;

static inline void RemoveReference(Job* job)
{
    if (static_cast<uint16_t>(job->memSizeAndRefCount >> 16) != 0) {
        uint32_t oldValue;
        uint32_t newValue;
        do {
            oldValue = job->memSizeAndRefCount;
            newValue = (oldValue & 0xFFFF0000) | (((oldValue & 0xFFFF) - 1) & 0xFFFF);
        } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&job->memSizeAndRefCount), newValue, oldValue) != oldValue);
        if ((newValue & 0xFFFF) == 0)
            job->DeleteThis();
    }
}

void FUN_141d75410(Queue* queue, Pool* pool, uint32_t limit, bool flag)
{
    bool empty;
    do {
        empty = queue->count == 0;
        if (!empty) {
            if (queue->count == 1 && queue->entries[0].state == 1) {
                queue->entries[0].job->Run();
            } else {
                Batch batch;
                FUN_141d77490(&batch, queue);
                FUN_141b50520(pool);
                uint32_t count = batch.count;
                if (limit < count)
                    count = limit;
                batch.signalCount = flag ? count : 0;
                if (batch.signalCount != 0) {
                    while (WaitForSingleObject(DAT_146542cb0, 0) != 0x102) {
                    }
                    ReleaseSemaphore(DAT_146542cb0, batch.releaseCount, 0);
                }
                if (count != 0) {
                    uint64_t remaining = count;
                    do {
                        FUN_141b503d0(pool, &DAT_141d73240, &batch, 0);
                        --remaining;
                    } while (remaining != 0);
                }
                FUN_141b50500(pool, 0, !flag);
                WaitForSingleObjectEx(DAT_1459db6b0->handle, 0xFFFFFFFF, 0);
                FUN_141b0ed40(&batch);
            }
        }
        Entry* entries = queue->entries;
        for (int index = queue->count - 1; index >= 0; --index) {
            Job* job = entries[index].job;
            if (job != 0)
                RemoveReference(job);
            entries[index].job = 0;
        }
        queue->count = 0;
        queue->field_18 = 0;
    } while (!empty);
}
}   // namespace f4m_141d75410

// @f4 0x141d755b0
namespace f4m_141d755b0 {
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void* handle, unsigned long milliseconds);
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObjectEx(void* handle, unsigned long milliseconds, int alertable);
extern "C" __declspec(dllimport) int __stdcall ReleaseSemaphore(void* handle, long releaseCount, long* previousCount);

struct Job {
    virtual void slot_0();
    virtual void slot_1();
    virtual void slot_2();
    virtual void DeleteThis();
    virtual void Run();
    uint32_t memSizeAndRefCount;
};

struct Entry {
    Job* job;
    int state;
    int field_0c;
};

struct Queue {
    Entry* entries;
    int count;
    int field_0c;
    int field_10;
    int field_14;
    int field_18;
};

struct Batch {
    uint8_t pad_00[0x20];
    uint32_t count;
    uint32_t signalCount;
    uint32_t releaseCount;
};

struct Pool;

struct Group {
    uint8_t pad_00[0x38];
    void* handle;
};

void FUN_141d77490(Batch* batch, Queue* queue);
void FUN_141b50520(Pool* pool);
void FUN_141b503d0(Pool* pool, void* callback, Batch* batch, int flags);
void FUN_141b50500(Pool* pool, int mode, bool wait);
void FUN_141b0ed40(Batch* batch);

extern void* DAT_146542cb0;
extern Group* DAT_1459db6b0;
extern char DAT_141d73240;

static inline void RemoveReference(Job* job)
{
    if (static_cast<uint16_t>(job->memSizeAndRefCount >> 16) != 0) {
        uint32_t oldValue;
        uint32_t newValue;
        do {
            oldValue = job->memSizeAndRefCount;
            newValue = (oldValue & 0xFFFF0000) | (((oldValue & 0xFFFF) - 1) & 0xFFFF);
        } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&job->memSizeAndRefCount), newValue, oldValue) != oldValue);
        if ((newValue & 0xFFFF) == 0)
            job->DeleteThis();
    }
}

void FUN_141d755b0(Queue* queue, Pool* pool, uint32_t limit, bool flag)
{
    bool empty;
    do {
        empty = queue->count == 0;
        if (!empty) {
            if (queue->count == 1 && queue->entries[0].state == 1) {
                queue->entries[0].job->Run();
            } else {
                Batch batch;
                FUN_141d77490(&batch, queue);
                FUN_141b50520(pool);
                uint32_t count = batch.count;
                if (limit < count)
                    count = limit;
                batch.signalCount = flag ? count : 0;
                if (batch.signalCount != 0) {
                    while (WaitForSingleObject(DAT_146542cb0, 0) != 0x102) {
                    }
                    ReleaseSemaphore(DAT_146542cb0, batch.releaseCount, 0);
                }
                if (count != 0) {
                    uint64_t remaining = count;
                    do {
                        FUN_141b503d0(pool, &DAT_141d73240, &batch, 0);
                        --remaining;
                    } while (remaining != 0);
                }
                FUN_141b50500(pool, 0, !flag);
                WaitForSingleObjectEx(DAT_1459db6b0->handle, 0xFFFFFFFF, 0);
                FUN_141b0ed40(&batch);
            }
        }
        Entry* entries = queue->entries;
        for (int index = queue->count - 1; index >= 0; --index) {
            Job* job = entries[index].job;
            if (job != 0)
                RemoveReference(job);
            entries[index].job = 0;
        }
        queue->count = 0;
        queue->field_18 = 0;
    } while (!empty);
}
}   // namespace f4m_141d755b0

// @f4 0x141d75750
namespace f4m_141d75750 {
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void* handle, unsigned long milliseconds);
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObjectEx(void* handle, unsigned long milliseconds, int alertable);
extern "C" __declspec(dllimport) int __stdcall ReleaseSemaphore(void* handle, long releaseCount, long* previousCount);

struct Job {
    virtual void slot_0();
    virtual void slot_1();
    virtual void slot_2();
    virtual void DeleteThis();
    virtual void Run();
    uint32_t memSizeAndRefCount;
};

struct Entry {
    Job* job;
    int state;
    int field_0c;
};

struct Queue {
    Entry* entries;
    int count;
    int field_0c;
    int field_10;
    int field_14;
    int field_18;
};

struct Batch {
    uint8_t pad_00[0x20];
    uint32_t count;
    uint32_t signalCount;
    uint32_t releaseCount;
};

struct Pool;

struct Group {
    uint8_t pad_00[0x38];
    void* handle;
};

void FUN_141d77490(Batch* batch, Queue* queue);
void FUN_141b50520(Pool* pool);
void FUN_141b503d0(Pool* pool, void* callback, Batch* batch, int flags);
void FUN_141b50500(Pool* pool, int mode, bool wait);
void FUN_141b0ed40(Batch* batch);

extern void* DAT_146542cb0;
extern Group* DAT_1459db6b0;
extern char DAT_141d73240;

static inline void RemoveReference(Job* job)
{
    if (static_cast<uint16_t>(job->memSizeAndRefCount >> 16) != 0) {
        uint32_t oldValue;
        uint32_t newValue;
        do {
            oldValue = job->memSizeAndRefCount;
            newValue = (oldValue & 0xFFFF0000) | (((oldValue & 0xFFFF) - 1) & 0xFFFF);
        } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&job->memSizeAndRefCount), newValue, oldValue) != oldValue);
        if ((newValue & 0xFFFF) == 0)
            job->DeleteThis();
    }
}

void FUN_141d75750(Queue* queue, Pool* pool, uint32_t limit, bool flag)
{
    bool empty;
    do {
        empty = queue->count == 0;
        if (!empty) {
            if (queue->count == 1 && queue->entries[0].state == 1) {
                queue->entries[0].job->Run();
            } else {
                Batch batch;
                FUN_141d77490(&batch, queue);
                FUN_141b50520(pool);
                uint32_t count = batch.count;
                if (limit < count)
                    count = limit;
                batch.signalCount = flag ? count : 0;
                if (batch.signalCount != 0) {
                    while (WaitForSingleObject(DAT_146542cb0, 0) != 0x102) {
                    }
                    ReleaseSemaphore(DAT_146542cb0, batch.releaseCount, 0);
                }
                if (count != 0) {
                    uint64_t remaining = count;
                    do {
                        FUN_141b503d0(pool, &DAT_141d73240, &batch, 0);
                        --remaining;
                    } while (remaining != 0);
                }
                FUN_141b50500(pool, 0, !flag);
                WaitForSingleObjectEx(DAT_1459db6b0->handle, 0xFFFFFFFF, 0);
                FUN_141b0ed40(&batch);
            }
        }
        Entry* entries = queue->entries;
        for (int index = queue->count - 1; index >= 0; --index) {
            Job* job = entries[index].job;
            if (job != 0)
                RemoveReference(job);
            entries[index].job = 0;
        }
        queue->count = 0;
        queue->field_18 = 0;
    } while (!empty);
}
}   // namespace f4m_141d75750

// @f4 0x141d75ac0
namespace f4m_141d75ac0 {

extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void* handle, unsigned long milliseconds);
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObjectEx(void* handle, unsigned long milliseconds, int alertable);
extern "C" __declspec(dllimport) int __stdcall ReleaseSemaphore(void* handle, long releaseCount, long* previousCount);

class hknpSolverData;
struct hkTaskGraph;

class hknpWorld {
public:
    void generateSolveTasks(hknpSolverData*& apSolverData, hkTaskGraph* apGraph);
};

class hkTask {
public:
    virtual ~hkTask();
    virtual void getClassType() const;
    virtual void calcContentStatistics() const;
    virtual void deleteThisReferencedObject() const;
    virtual void process();

    long m_memSizeAndRefCount;
};

struct hkTaskGraph {
    struct TaskInfo {
        hkTask* m_task;
        int32_t m_numSubtasks;
        int32_t m_pad0c;
    };

    TaskInfo* m_tasksData;
    int32_t m_tasksSize;
    int32_t m_tasksCapacity;
    void* m_dependenciesData;
    int32_t m_dependenciesSize;
    int32_t m_dependenciesCapacity;
};

namespace BSJobs {
    class JobList {
    public:
        void AddJob(void (*apJobFunc)(void*), void* apJobData, const char* apName);
        void Submit(JobList* apWaitList, bool abWait);
    };
}

struct bhkTaskSchedule {
    uint8_t pad00[0x20];
    uint32_t m_maxThreads;
    uint32_t m_signalCount;
    long m_releaseCount;
};

struct StepFunctor {
    hknpWorld* m_world;
    hknpSolverData** m_solverData;
};

struct ThreadWaitContext {
    uint8_t pad00[0x38];
    void* m_eventHandle;
};

void FUN_141d77490(bhkTaskSchedule* apSchedule, hkTaskGraph* apGraph);
void FUN_141b50520(BSJobs::JobList* apJobList);
void DAT_141d73240(void* apSchedule);

extern void* DAT_146542cb0;
extern ThreadWaitContext* DAT_1459db6b0;

// src: PC_PDB_2019 0x141d75ac0
void FUN_141d75ac0(
    hkTaskGraph& arGraph,
    BSJobs::JobList* apJobList,
    unsigned int aTotalThreads,
    bool abThread,
    const StepFunctor& aFunctor)
{
    bool done;
    do {
        aFunctor.m_world->generateSolveTasks(*aFunctor.m_solverData, &arGraph);
        done = (arGraph.m_tasksSize == 0);
        if (!done) {
            if (arGraph.m_tasksSize == 1 && arGraph.m_tasksData[0].m_numSubtasks == 1) {
                arGraph.m_tasksData[0].m_task->process();
            } else {
                bhkTaskSchedule schedule;
                FUN_141d77490(&schedule, &arGraph);
                FUN_141b50520(apJobList);
                uint32_t count = schedule.m_maxThreads;
                if (aTotalThreads < count) {
                    count = aTotalThreads;
                }
                schedule.m_signalCount = abThread ? count : 0;
                if (schedule.m_signalCount != 0) {
                    while (WaitForSingleObject(DAT_146542cb0, 0) != 0x102ul) {
                    }
                    ReleaseSemaphore(DAT_146542cb0, schedule.m_releaseCount, 0);
                }
                if (count != 0) {
                    uint64_t remaining = count;
                    do {
                        apJobList->AddJob(DAT_141d73240, &schedule, 0);
                        --remaining;
                    } while (remaining != 0);
                }
                apJobList->Submit(0, !abThread);
                WaitForSingleObjectEx(DAT_1459db6b0->m_eventHandle, 0xFFFFFFFFul, 0);
                MemoryManager::AutoScrapBuffer* scrapBuffer = static_cast<MemoryManager::AutoScrapBuffer*>(static_cast<void*>(&schedule));
                scrapBuffer->~AutoScrapBuffer();
            }
        }
        hkTaskGraph::TaskInfo* tasks = arGraph.m_tasksData;
        for (int i = arGraph.m_tasksSize - 1; i >= 0; --i) {
            hkTask* task = tasks[i].m_task;
            if (task != 0) {
                if (static_cast<uint16_t>(static_cast<uint32_t>(task->m_memSizeAndRefCount) >> 16) != 0) {
                    uint32_t oldValue;
                    uint32_t newValue;
                    do {
                        oldValue = static_cast<uint32_t>(task->m_memSizeAndRefCount);
                        newValue = (oldValue & 0xFFFF0000u) | (((oldValue & 0xFFFFu) - 1u) & 0xFFFFu);
                    } while (_InterlockedCompareExchange(&task->m_memSizeAndRefCount, static_cast<long>(newValue), static_cast<long>(oldValue)) != static_cast<long>(oldValue));
                    if ((newValue & 0xFFFFu) == 0) {
                        task->deleteThisReferencedObject();
                    }
                }
            }
            tasks[i].m_task = 0;
        }
        arGraph.m_tasksSize = 0;
        arGraph.m_dependenciesSize = 0;
    } while (!done);
}
}   // namespace f4m_141d75ac0

// @f4 0x141d75c90
namespace f4m_141d75c90 {
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void* handle, unsigned long milliseconds);
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObjectEx(void* handle, unsigned long milliseconds, int alertable);
extern "C" __declspec(dllimport) int __stdcall ReleaseSemaphore(void* handle, long releaseCount, long* previousCount);

struct Job {
    virtual void slot_0();
    virtual void slot_1();
    virtual void slot_2();
    virtual void DeleteThis();
    virtual void Run();
    uint32_t memSizeAndRefCount;
};

struct Entry {
    Job* job;
    int state;
    int field_0c;
};

struct Queue {
    Entry* entries;
    int count;
    int field_0c;
    int field_10;
    int field_14;
    int field_18;
};

struct Batch {
    uint8_t pad_00[0x20];
    uint32_t count;
    uint32_t signalCount;
    uint32_t releaseCount;
};

struct Pool;

struct Group {
    uint8_t pad_00[0x38];
    void* handle;
};

void FUN_141d77490(Batch* batch, Queue* queue);
void FUN_141b50520(Pool* pool);
void FUN_141b503d0(Pool* pool, void* callback, Batch* batch, int flags);
void FUN_141b50500(Pool* pool, int mode, bool wait);
void FUN_141b0ed40(Batch* batch);

extern void* DAT_146542cb0;
extern Group* DAT_1459db6b0;
extern char DAT_141d73240;

static inline void RemoveReference(Job* job)
{
    if (static_cast<uint16_t>(job->memSizeAndRefCount >> 16) != 0) {
        uint32_t oldValue;
        uint32_t newValue;
        do {
            oldValue = job->memSizeAndRefCount;
            newValue = (oldValue & 0xFFFF0000) | (((oldValue & 0xFFFF) - 1) & 0xFFFF);
        } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&job->memSizeAndRefCount), newValue, oldValue) != oldValue);
        if ((newValue & 0xFFFF) == 0)
            job->DeleteThis();
    }
}

void FUN_141d75c90(Queue* queue, Pool* pool, uint32_t limit, bool flag)
{
    bool empty;
    do {
        empty = queue->count == 0;
        if (!empty) {
            if (queue->count == 1 && queue->entries[0].state == 1) {
                queue->entries[0].job->Run();
            } else {
                Batch batch;
                FUN_141d77490(&batch, queue);
                FUN_141b50520(pool);
                uint32_t count = batch.count;
                if (limit < count)
                    count = limit;
                batch.signalCount = flag ? count : 0;
                if (batch.signalCount != 0) {
                    while (WaitForSingleObject(DAT_146542cb0, 0) != 0x102) {
                    }
                    ReleaseSemaphore(DAT_146542cb0, batch.releaseCount, 0);
                }
                if (count != 0) {
                    uint64_t remaining = count;
                    do {
                        FUN_141b503d0(pool, &DAT_141d73240, &batch, 0);
                        --remaining;
                    } while (remaining != 0);
                }
                FUN_141b50500(pool, 0, !flag);
                WaitForSingleObjectEx(DAT_1459db6b0->handle, 0xFFFFFFFF, 0);
                FUN_141b0ed40(&batch);
            }
        }
        Entry* entries = queue->entries;
        for (int index = queue->count - 1; index >= 0; --index) {
            Job* job = entries[index].job;
            if (job != 0)
                RemoveReference(job);
            entries[index].job = 0;
        }
        queue->count = 0;
        queue->field_18 = 0;
    } while (!empty);
}
}   // namespace f4m_141d75c90

// @f4 0x141d75e30
namespace f4m_141d75e30 {
struct SceneObject;
struct SceneNode;

// Reference-counted base: the count follows the vtable and slot 1 frees the object.
struct RefCountedObject
{
    virtual ~RefCountedObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        if (_InterlockedDecrement(&refCount) == 0)
            DeleteThis();
    }

    long refCount;
};

// The object attached to a scene object at 0x100; it points back at its owner.
struct AttachedObject : RefCountedObject
{
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual void Slot48();
    virtual void Slot50();
    virtual void Slot58();
    virtual void Slot60();
    virtual void Slot68();
    virtual void Slot70();
    virtual void Slot78();
    virtual void Slot80();
    virtual void Slot88();
    virtual void Slot90();
    virtual void Slot98();
    virtual void SlotA0();
    virtual void SlotA8();
    virtual void SlotB0();
    virtual void SlotB8();
    virtual void SlotC0();
    virtual void SlotC8();
    virtual void SlotD0();
    virtual void SlotD8();
    virtual void SlotE0();
    virtual void SlotE8();
    virtual void SlotF0();
    virtual void SlotF8();
    virtual void Slot100();
    virtual void Slot108();
    virtual void Slot110();
    virtual void Slot118();
    virtual void Slot120();
    virtual void Slot128();
    virtual void Slot130();
    virtual void Slot138();
    virtual void SetOwner(SceneObject* owner);

    SceneObject* owner;
};

struct SceneObject : RefCountedObject
{
    virtual void Slot10();
    virtual void Slot18();
    virtual SceneNode* AsNode();

    void ClearAttached()
    {
        AttachedObject* old = attached;
        if (old != NULL)
        {
            attached = NULL;
            old->DecRefCount();
        }
        if (attached != NULL && attached->owner != this)
            attached->SetOwner(this);
    }

    uint8_t unknown010[0xF0];
    AttachedObject* attached;
};

struct SceneNode : SceneObject
{
    uint8_t unknown108[0x20];
    SceneObject** children;
    unsigned short capacity;
    unsigned short childCount;
};

int FUN_141d75e30(SceneObject* object, void* context)
{
    int result = 0;
    if (object != NULL)
    {
        object->ClearAttached();

        SceneNode* node = object->AsNode();
        if (node != NULL)
        {
            unsigned int count = node->childCount;
            for (unsigned int i = 0; i < count && result != 1; ++i)
            {
                SceneObject* child = node->children[i];
                result = FUN_141d75e30(child, context);
            }
        }
    }
    return result;
}
}   // namespace f4m_141d75e30

// @f4 0x141d75f20
namespace f4m_141d75f20 {
struct Node;
struct Context;

struct NodeVtable {
    void* slots_00_1f[4];
    Node* (*getOwner)(Node* self);
    void* slots_28_c7[20];
    void* (*queryChild)(Node* self);
};

struct Node {
    NodeVtable* vtable;
    char pad_08[0xf8];
    Node* child;
    char pad_108[0x20];
    Node** items;
    char pad_130[2];
    unsigned short itemCount;
};

int FUN_141d73bc0(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int FUN_141d75f20(Node* node, Context* context)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        Node* child = node->child;
        if (child && child->vtable->queryChild(child)) {
            result = FUN_141d73bc0(context, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = node->vtable->getOwner(node);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = FUN_141d75f20(item, context);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_141d75f20
