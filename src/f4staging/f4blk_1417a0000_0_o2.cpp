// src/f4staging/f4blk_1417a0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1417a0db0
namespace f4m_1417a0db0 {
extern void FUN_1418f7730(uint64_t, uint64_t, uint64_t, uint32_t, uint64_t, uint64_t, uint64_t);

void FUN_1417a0db0(uint64_t argument1,int64_t *argument2,uint64_t argument3,uint64_t argument4, uint64_t argument5)
{
  int64_t value1;

  value1 = *argument2;
  FUN_1418f7730((uint64_t)(value1), (uint64_t)(value1 + 0x330), (uint64_t)(*(uint64_t *)(value1 + 0x128)), (uint32_t)(*(int *)(value1 + 0x148) + 1), (uint64_t)(argument3), (uint64_t)(argument4), (uint64_t)(argument5));
  return;
}
}   // namespace f4m_1417a0db0

// @f4 0x1417a0e00
namespace f4m_1417a0e00 {
struct hknpSimulationThreadContext;
struct hknpSolverStep;
struct hknpSolverInfo;

// src: PC_PDB_2019 0x1417a0e00
struct hknpConstraintAtomSolver
{
    virtual const void* solveJacobians(const hknpSimulationThreadContext& tl, const void* stepInfo,
                                       const hknpSolverStep& solverStep, const void* jacRange, void* solverVelA,
                                       void* solverVelB, const void* motionEntryA, const void* motionEntryB) const;
};

// src: PDB 1.10.155
struct hknpSolverSumVelocity
{
    float m_linear[3];
    float m_angular[3];
    float m_extra[2];
};

// src: PDB 1.10.155 (hkBlockStreamBase::Range)
struct hkBlockStreamRange
{
    void* m_startBlock;
    int m_startByteLocation;
    int m_numElements;
};

// src: PDB 1.10.155
struct hknpCsJacRange
{
    void* m_startBlock;
    int m_startByteLocation;
    int m_numElements;
    hknpCsJacRange* m_next;
    void* m_reserved;
    unsigned char m_solverId;
    char m_pad[15];
    hkBlockStreamRange m_tempsRange;
};

// src: PDB 1.10.155
struct hknpIdxRange
{
    int m_start;
    int m_size;
};

// src: PDB 1.10.155
struct hknpSolverStepInfo
{
    char m_pad00[0x28];
    const hknpSolverInfo* m_solverInfo;
    char m_pad30[0x58];
    const hknpSolverSumVelocity* m_solverSumVelocities;
};

extern "C"
{
    extern unsigned char DAT_145b06db2;
    void FUN_1417c2af0(hknpConstraintAtomSolver* self);
    void FUN_1417c26c0(unsigned char* flag);
    const hknpCsJacRange* FUN_1417a0f40(const hknpSimulationThreadContext* tl, const hknpSolverInfo* solverInfo,
                                        const hknpSolverStep* solverStep, const hknpCsJacRange* jacRange,
                                        const hkBlockStreamRange* tempsRange,
                                        const hknpSolverSumVelocity* sumVelocitiesA, void* solverVelA,
                                        const hknpSolverSumVelocity* sumVelocitiesB, void* solverVelB);
    void FUN_1417a2e30();
}

const void* hknpConstraintAtomSolver::solveJacobians(const hknpSimulationThreadContext& tl, const void* stepInfo,
                                                    const hknpSolverStep& solverStep, const void* jacRange,
                                                    void* solverVelA, void* solverVelB,
                                                    const void* motionEntryA, const void* motionEntryB) const
{
    if (DAT_145b06db2 == 0)
    {
        FUN_1417c2af0(const_cast<hknpConstraintAtomSolver*>(this));
        FUN_1417c26c0(&DAT_145b06db2);
        if (DAT_145b06db2 == 0)
            return nullptr;
    }

    const hknpSolverStepInfo* info = static_cast<const hknpSolverStepInfo*>(stepInfo);
    const hknpIdxRange* entryA = static_cast<const hknpIdxRange*>(motionEntryA);
    const hknpIdxRange* entryB = static_cast<const hknpIdxRange*>(motionEntryB);
    const hknpCsJacRange* range = static_cast<const hknpCsJacRange*>(jacRange);
    unsigned char solverId = range->m_solverId;
    do
    {
        if (&FUN_1417a2e30 != nullptr)
        {
            FUN_1417a0f40(&tl, info->m_solverInfo, &solverStep, range, &range->m_tempsRange,
                          &info->m_solverSumVelocities[entryA->m_start], solverVelA,
                          &info->m_solverSumVelocities[entryB->m_start], solverVelB);
        }
        range = range->m_next;
    } while (range != nullptr && range->m_solverId == solverId);
    return range;
}
}   // namespace f4m_1417a0e00
