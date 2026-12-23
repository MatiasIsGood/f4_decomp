// src/f4staging/f4blk_1427a0000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1427ae2f0
namespace f4m_1427ae2f0 {
typedef uint64_t vfunc_t(...);

class NiCamera;
namespace BSJobs {
class JobList;
}
namespace BSPrecomputedVisibility {
class MultiCellVisibilityData;
}
namespace BSPreCulledObjects { bool QEnabled(); }
namespace BSJobs {
class JobList {
public:
    void Submit(BSJobs::JobList *, bool);
};
}
namespace BSPrecomputedVisibility {
class MultiCellVisibilityData {
public:
    void LaunchQuery(NiCamera * apCamera);
};
}

extern uint8_t DAT_1427afe60;
extern char DAT_1438c41d0;
extern __declspec(thread) uint32_t DAT_146a8c9c0;
void FUN_141b503d0(uint8_t *, vfunc_t *, uint8_t *, char *);

void FUN_1427b2d30(uint8_t *, uint8_t *, uint8_t *);
void FUN_1427b2f10(uint8_t *, uint8_t *, uint8_t *);
void FUN_1427b33a0(uint8_t *);
void FUN_1427b3500(uint8_t *);

int FUN_1428a43f0(uint64_t);

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }
    uint32_t uiPrevious;
};
// src: PC_PDB_2019 0x1427ae2f0
void BSPrecomputedVisibility::MultiCellVisibilityData::LaunchQuery(NiCamera * apCamera)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)apCamera;
    uint8_t *v2;
    bool v3;
    int v4;
    int64_t v5;
    int64_t v7;

    MemoryContextScope ctx0(0x27);
    v3 = BSPreCulledObjects::QEnabled();
    if (((v3) && (a1 != (uint8_t *)0x0)) && (DAT_1438c41d0 != '\0')) {
        if (*(int *)(self + 0x80) == 1) {
            v2 = *(uint8_t **)(**(int64_t **)(self + 0x70) + 8);
            *(uint8_t **)(self + 0xd8) = v2;
            if (v2 != (uint8_t *)0x0) {
                FUN_1427b33a0(v2);
                v7 = 0;
                v5 = 4;
                do {
                    FUN_1427b2d30 ((uint8_t *)(*(int64_t *)(self + 0x108) + v7),a1, *(uint8_t **)(self + 0xd8));
                    FUN_141b503d0(*(uint8_t **)(self + 0x48),(vfunc_t *)&DAT_1427afe60, (uint8_t *)(*(int64_t *)(self + 0x108) + v7),(char *)0x0);
                    v7 = v7 + 0x19220;
                    v5 = v5 + -1;
                } while (v5 != 0);
                ((BSJobs::JobList *)(*(uint8_t **)(self + 0x48)))->Submit((BSJobs::JobList *)((uint8_t *)0x0), false);
                *(uint32_t *)(self + 0x100) = 1;
            }
        }
        else if ((*(int64_t *)(self + 0xe0) != 0) && (v4 = FUN_1428a43f0(*(uint64_t *)(*(int64_t *)(self + 0xe0) + 8)), 0 < v4)) {
            FUN_1427b3500(*(uint8_t **)(*(int64_t *)(self + 0xe0) + 8));
            v7 = 0;
            v5 = 4;
            do {
                FUN_1427b2f10 ((uint8_t *)(*(int64_t *)(self + 0x108) + v7),a1, *(uint8_t **)(*(int64_t *)(self + 0xe0) + 8));
                FUN_141b503d0(*(uint8_t **)(self + 0x48),(vfunc_t *)&DAT_1427afe60, (uint8_t *)(*(int64_t *)(self + 0x108) + v7),(char *)0x0);
                v7 = v7 + 0x19220;
                v5 = v5 + -1;
            } while (v5 != 0);
            ((BSJobs::JobList *)(*(uint8_t **)(self + 0x48)))->Submit((BSJobs::JobList *)((uint8_t *)0x0), false);
            *(uint32_t *)(self + 0x100) = 2;
        }
    }
    return;
}
}   // namespace f4m_1427ae2f0
