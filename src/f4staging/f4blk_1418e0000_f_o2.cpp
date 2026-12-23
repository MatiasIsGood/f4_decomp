// src/f4staging/f4blk_1418e0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "havok_base.h"

// @f4 0x1418ef250
namespace f4m_1418ef250 {
struct Object_1418ef250 {
    int32_t unk00;
    uint8_t unk04;
    uint8_t unk05;
    uint16_t unk06;
    int32_t unk08;
};

struct Object2_1418ef250 {
    Object_1418ef250* data;
    int32_t size;
    uint32_t capacityFlags;
};

struct Owner_1418ef250 {
    uint8_t unk000[0x330];
    Object2_1418ef250 array;
    int32_t unk33c;
};

extern char DAT_14382a4d0;

void FUN_1414d7200(void* allocator, Object2_1418ef250* array, uint32_t itemSize);
void FUN_1418ef4c0(Owner_1418ef250* owner);

void FUN_1418ef250(Owner_1418ef250* owner, int32_t a, uint8_t b, int32_t c)
{
    int32_t count = owner->array.size;
    if (count >= 1) {
        for (int64_t i = 0; i < count; ++i) {
            Object_1418ef250* entry = &owner->array.data[i];
            if (entry->unk00 == a && entry->unk04 == b && entry->unk08 == c)
                return;
        }
    }

    Object2_1418ef250* array = &owner->array;
    if (array->size == (int32_t)(array->capacityFlags & 0x3fffffff))
        FUN_1414d7200(&DAT_14382a4d0, array, 0xc);

    int32_t index = array->size;
    Object_1418ef250* slot = &array->data[index];
    array->size = index + 1;
    slot->unk00 = a;
    slot->unk04 = b;
    slot->unk08 = c;
    FUN_1418ef4c0(owner);
}
}   // namespace f4m_1418ef250

// @f4 0x1418ef330
namespace f4m_1418ef330 {
// Job queue types are modelled privately.
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern unsigned long DAT_145b02f18;
extern const char DAT_142c630d0[];

extern const char DAT_142dd4458[];
template <class T> struct hkQueue { uint8_t raw[24]; };

struct hkMonitorStream {
    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinus16;
};

struct hkMonitorTimerCommand {
    const char* m_commandAndMonitor;
    uint32_t m_time0;
    uint32_t m_time1;
    void setTime() { m_time0 = (uint32_t)__rdtsc(); }
};

static inline void MonitorTimer(hkMonitorStream* apStream, const char* apName)
{
    if (apStream->m_end < apStream->m_capacityMinus16) {
        hkMonitorTimerCommand* pCommand = (hkMonitorTimerCommand*)apStream->m_end;
        pCommand->m_commandAndMonitor = apName;
        pCommand->setTime();
        apStream->m_end = (char*)(pCommand + 1);
    }
}

struct hkJob {
    uint8_t pad[4];
    uint16_t m_size;
};


struct hkJobArray {
    hkJob** m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkJobQueue {
public:
    enum JobPriority { JOB_HIGH_PRIORITY = 0, JOB_LOW_PRIORITY = 1 };
    union JobQueueEntry {
        hkJob m_job;
        uint8_t m_data[256];
    };
    struct DynamicData {
        uint16_t usCounts[28];
        hkQueue<JobQueueEntry> queues[16];
    };
    uint8_t pad[0x28];

    DynamicData* lockQueue(char* apStorage) throw();
    void unlockQueue(DynamicData* apData) throw();
    int getQueueIndexForJob(const hkJob& arJob) throw();
    void checkQueueAndReleaseOneWaitingThread(int aiQueue, DynamicData* apData) throw();
    void addJobBatch(const hkJobArray& jobs, JobPriority priority) throw();
};
void FUN_1418f19e0(hkQueue<hkJobQueue::JobQueueEntry>* apQueue, const hkJobQueue::JobQueueEntry& arEntry) throw();
void FUN_1418f1900(hkQueue<hkJobQueue::JobQueueEntry>* apQueue, const hkJobQueue::JobQueueEntry& arEntry) throw();
void FUN_1416550a0(void* apDest, const void* apSrc, int aiSize) throw();

// src: PC_PDB_2019 0x1418ef330
void hkJobQueue::addJobBatch(const hkJobArray& jobs, JobPriority priority) throw()
{
    hkMonitorStream* pStream = (hkMonitorStream*)TlsGetValue(DAT_145b02f18);
    MonitorTimer(pStream, DAT_142dd4458);
    char dynamicDataStorage[544];
    hkJobQueue::DynamicData* pData = lockQueue(dynamicDataStorage);
    for (int i = 0; i < jobs.m_size; i++) {
        hkJobQueue::JobQueueEntry entry;
        FUN_1416550a0(&entry, jobs.m_data[i], jobs.m_data[i]->m_size);
        int iQueue = getQueueIndexForJob(entry.m_job);
        if (priority == JOB_HIGH_PRIORITY) {
            FUN_1418f19e0(&pData->queues[iQueue], entry);
        } else {
            FUN_1418f1900(&pData->queues[iQueue], entry);
        }
        checkQueueAndReleaseOneWaitingThread(iQueue, pData);
    }
    unlockQueue(pData);
    MonitorTimer(pStream, DAT_142c630d0);
}
}   // namespace f4m_1418ef330

// @f4 0x1418ef930
namespace f4m_1418ef930 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x28];
    Object2* m28; // +0x28
};

struct Object2
{
    uint8_t pad0[0x24];
    int m24; // +0x24
};

void* FUN_1418f05c0(void*, void*, void*) throw();
void* FUN_1418f06c0(void*, void*);
void FUN_1418f06e0(void*, void*);

void FUN_1418ef930(Object* __restrict apArg1, int apArg2)
{
    void* __restrict result;
    {
        unsigned char tmp[544];
        result = FUN_1418f06c0(apArg1, tmp);
    }
    void* __restrict value2;
    value2 = apArg1->m28;
    apArg1->m28->m24 = apArg2;
    if (0 == apArg2)
    {
        FUN_1418f05c0(apArg1, result, value2);
    }
    FUN_1418f06e0(apArg1, result);
}
}   // namespace f4m_1418ef930

// @f4 0x1418efc60
namespace f4m_1418efc60 {
extern unsigned long DAT_145b02f18;

struct hkMonitorStream {
    struct TimerCommand {
        const char* command;
        unsigned time;
        unsigned time1;
    };
    TimerCommand *m_start, *m_end, *m_capacity, *m_capacityMinus16;
    void timer(const char* name) {
        if (m_end < m_capacityMinus16) {
            TimerCommand* entry = m_end;
            entry->command = name;
            entry->time = (unsigned)__rdtsc();
            m_end = entry + 1;
        }
    }
};

class hkExternalJobProfiler {
public:
    virtual ~hkExternalJobProfiler();
    virtual void onStartJob(int type, int subtype) = 0;
    virtual void onEndJob(int type) = 0;
};

class hkJobQueue {
public:
    enum JobStatus { GOT_NEXT_JOB };
    enum WaitStatus { WAIT_FOR_NEXT_JOB };
    struct __declspec(align(16)) JobQueueEntry {
        unsigned char m_jobSubType, m_jobType;
        unsigned char jobData[254];
    };
    struct hkJobHandlerFuncs {
        typedef JobStatus (*ProcessJob)(hkJobQueue&, JobQueueEntry&);
        ProcessJob* m_processJobFuncs;
        int m_numProcessJobFuncs;
        void *m_popJobFunc, *m_finishJobFunc;
    };
    char queueConfiguration[0x148];
    hkJobHandlerFuncs m_jobFuncs[15];
    void* m_threadPool;
    char m_customJobSetup[16];
    hkExternalJobProfiler* m_externalJobProfiler;
    JobStatus getNextJob(JobQueueEntry&, WaitStatus);
    JobStatus processAllJobs(bool addTimers);
};

// src: PC_PDB_2019 0x1418efc60
hkJobQueue::JobStatus hkJobQueue::processAllJobs(bool addTimers) {
    JobQueueEntry job;
    JobStatus status = getNextJob(job, WAIT_FOR_NEXT_JOB);
    while (status == GOT_NEXT_JOB) {
        int type = job.m_jobType;
        const char* name;
        switch (type) {
        case 0: case 1: case 13: name = "TtPhysics 2012"; break;
        case 2: name = "TtCollision Query"; break;
        case 3: name = "TtRayCast Query"; break;
        case 4: name = "TtAnimation Sample and Combine"; break;
        case 5: name = "TtAnimation Sample and Blend"; break;
        case 6: name = "TtAnimation Mapping"; break;
        case 7: name = "TtBehavior"; break;
        case 8: name = "TtCloth"; break;
        case 9: name = "TtDestruction"; break;
        case 11: name = "TtCharacter Proxy"; break;
        case 12: name = "TtVehicle"; break;
        case 14: name = "TtUserJob"; break;
        default: name = "TtOther"; break;
        }
        hkMonitorStream* stream = static_cast<hkMonitorStream*>(TlsGetValue(DAT_145b02f18));
        if (addTimers) stream->timer(name);
        if (m_externalJobProfiler) m_externalJobProfiler->onStartJob(type, job.m_jobSubType);
        status = m_jobFuncs[type].m_processJobFuncs[job.m_jobSubType](*this, job);
        if (m_externalJobProfiler) m_externalJobProfiler->onEndJob(type);
        if (addTimers) stream->timer("Et");
    }
    return status;
}
}   // namespace f4m_1418efc60

// @f4 0x1418efe80
namespace f4m_1418efe80 {
struct Data_1418efe80
{
    uint64_t unk00;   
    uint64_t unk08;   
    uint64_t unk10;   
    uint64_t unk18;   
};

struct Table_1418efe80
{
    uint8_t unk00[0x148];        
    Data_1418efe80 rows[1];      
};

void FUN_1418efe80(Table_1418efe80* table, int index, Data_1418efe80* source)
{
    table->rows[index] = *source;
}
}   // namespace f4m_1418efe80

// @f4 0x1418efec0
namespace f4m_1418efec0 {
struct SourceData_1418efec0
{
    uint16_t unk00;      
    uint16_t unk02;      
    uint16_t unk04;      
};

struct ScratchBuffer_1418efec0
{
    uint8_t data[0x100];  
};

void FUN_1416550a0(ScratchBuffer_1418efec0* output, SourceData_1418efec0* source, uint16_t arg);
void FUN_1418eff10(void* target, ScratchBuffer_1418efec0* buffer, uint32_t value);

void FUN_1418efec0(void* target, SourceData_1418efec0* source, uint32_t value)
{
    ScratchBuffer_1418efec0 buffer;
    FUN_1416550a0(&buffer, source, source->unk04);
    FUN_1418eff10(target, &buffer, value);
}
}   // namespace f4m_1418efec0

// @f4 0x1418eff10
namespace f4m_1418eff10 {
void* FUN_1418eff80(void*, void*, void*, unsigned int);
void* FUN_1418f06c0(void*, void*, int);
void FUN_1418f06e0(void*, void*);

void FUN_1418eff10(void* apArg1, void* apArg2, int apArg3)
{
    void* __restrict result;
    {
        unsigned char tmp[544];
        result = FUN_1418f06c0(apArg1, tmp, apArg3);
        FUN_1418eff80(apArg1, result, apArg2, apArg3);
    }
    FUN_1418f06e0(apArg1, result);
}
}   // namespace f4m_1418eff10

// @f4 0x1418eff80
namespace f4m_1418eff80 {
int FUN_1418f0660(void* self, void* key);
void FUN_1418f19e0(void* entry, void* key);
void FUN_1418f1900(void* entry, void* key);
void FUN_1418f0580(void* self, int index, void* base);

void FUN_1418eff80(void* self, void* base, void* key, int flag)
{
    int index = FUN_1418f0660(self, key);
    int64_t i = index;

    void* entry = (uint8_t*)base + (i * 2 + 7 + i) * 8;

    if (flag == 0)
        FUN_1418f19e0(entry, key);
    else
        FUN_1418f1900(entry, key);

    FUN_1418f0580(self, index, base);
}
}   // namespace f4m_1418eff80
