// src/f4staging/f4blk_141d60000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "havok_base.h"

// @f4 0x141d6fcc0
namespace f4m_141d6fcc0 {
namespace BSClothUtils {
struct BSTransformSet;
}

namespace BSClothJobs {
void SolveClothJob(void* apData);
}

namespace BSJobs {
enum SyncType {
    SYNC_NONE,
    SYNC_FENCE,
    SYNC_BARRIER
};

class JobList {
public:
    void AddJob(void (*apFunc)(void*), void* apData, const char* apName);
    void InsertSyncPoint(SyncType aeType);
    void* pJob;
};
}

struct hkMonitorStream {
    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinus16;
};

struct ClothTransformArray {
    BSClothUtils::BSTransformSet** m_data;
    int m_size;
};

struct ClothInstance {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    ClothTransformArray TransformSets;
};

struct ClothEntry {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    ClothInstance* pInstance;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
};

extern unsigned long DAT_145b02f18;
extern unsigned int DAT_146542c38;
extern int DAT_143851fa8;
extern ClothEntry* DAT_143851fa0;
extern const char DAT_142c630d0[];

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

class bhkWorld {
public:
    void BuildClothJobsForStep(BSJobs::JobList* apJobList, bool (*apFilter)(BSClothUtils::BSTransformSet*));
};

// src: PC_PDB_2019 0x141d6fcc0
void bhkWorld::BuildClothJobsForStep(BSJobs::JobList* apJobList, bool (*apFilter)(BSClothUtils::BSTransformSet*))
{
    hkMonitorStream* pStream = (hkMonitorStream*)TlsGetValue(DAT_145b02f18);
    MonitorTimer(pStream, "TtbhkWorld::BuildClothJobsForStep");
    if (apJobList) {
        for (unsigned int iIteration = 0; iIteration < DAT_146542c38; ++iIteration) {
            for (int i = 0; i < DAT_143851fa8; ++i) {
                ClothInstance* pInstance = DAT_143851fa0[i].pInstance;
                BSClothUtils::BSTransformSet* pSet = pInstance->TransformSets.m_size ? pInstance->TransformSets.m_data[0] : nullptr;
                if (!apFilter || apFilter(pSet)) {
                    apJobList->AddJob(BSClothJobs::SolveClothJob, (void*)(int64_t)i, nullptr);
                }
            }
            if (iIteration < DAT_146542c38 - 1) {
                apJobList->InsertSyncPoint(BSJobs::SYNC_FENCE);
                apJobList->InsertSyncPoint(BSJobs::SYNC_BARRIER);
            }
        }
    }
    MonitorTimer(pStream, DAT_142c630d0);
}
}   // namespace f4m_141d6fcc0

// @f4 0x141d6fe20
namespace f4m_141d6fe20 {
void FUN_141dd0240(void* target, float value);

struct Object_141d6fe20 {
    char unk000[0x148];
    void* target;  // 148
};

// src: reasoned; FUN_141dd0240 on the target with 0.016 (one 60 Hz frame), when there is one. Name unknown.
void FUN_141d6fe20(const Object_141d6fe20* object)
{
    void* target = object->target;
    if (target) {
        FUN_141dd0240(target, 0.016f);
    }
}
}   // namespace f4m_141d6fe20
