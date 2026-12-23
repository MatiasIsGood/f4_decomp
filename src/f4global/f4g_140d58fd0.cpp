// src: PC_PDB_2019 0x140d58fd0
#include "BSSpinLock.h"
#include <stdint.h>
#include <string.h>

extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

class TESObjectREFR {
public:
    uint64_t m_vtable;
    uint64_t m_unk08;
    uint64_t m_unk10;
    uint64_t m_unk18;
    uint64_t m_unk20;
    long m_handleRefCount;
};

class HitData {
public:
    HitData(const HitData& other);
    uint64_t m_data[0x1c];
};

inline void* operator new(size_t, void* p) { return p; }
inline void operator delete(void*, void*) {}

class MemoryManager {
    friend class TaskQueueInterface;
protected:
    static void UpdateInitState(char* mgr, unsigned int* state);
public:
    void* Allocate(size_t size, unsigned int align, bool allowZero);
};

extern char DAT_1438cc980;
extern unsigned int DAT_1438cce00;
extern bool DAT_1437905d8;
extern unsigned long DAT_145ac64e8;
extern BSSpinLock DAT_145ac6528;

struct BSPackedTask {
    uint32_t type;
    uint32_t m_flags;
    TESObjectREFR* target;
    HitData* hitData;
    uint64_t m_payload[13];
};

class TaskQueueBase {
public:
    virtual ~TaskQueueBase();
    virtual bool Enqueue(const BSPackedTask& task);
};

class TaskQueueInterface {
public:
    static void TaskUnpackFunc(const BSPackedTask& task);
    void QueueHitData(TESObjectREFR* target, const HitData& hit);

    uint64_t m_vtable;
    uint64_t m_unk08;
    TaskQueueBase* m_queue;
};

void TaskQueueInterface::QueueHitData(TESObjectREFR* target, const HitData& hit) {
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 6;
    task.target = target;
    if (target) {
        _InterlockedIncrement(&target->m_handleRefCount);
    }
    if (DAT_1438cce00 != 2) {
        MemoryManager::UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* mem = reinterpret_cast<MemoryManager*>(&DAT_1438cc980)->Allocate(0xe0, 0, false);
    HitData* copy = mem ? new (mem) HitData(hit) : 0;
    task.hitData = copy;

    if (DAT_1437905d8) {
        unsigned long mainThread = DAT_145ac64e8;
        if (mainThread != GetCurrentThreadId()) {
            DAT_145ac6528.Lock();
            bool ok = m_queue->Enqueue(task);
            DAT_145ac6528.Unlock();
            if (ok) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}
