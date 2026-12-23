// src/f4staging/f4blk_1417b0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1417b5320
namespace f4m_1417b5320 {
class hknpSimulationThreadContext;
class hknpSolverStepInfo;
struct hknpSolverStep;
class hknpSolverVelocity;
struct hknpIdxRange;

class hknpCsJacRange
{
public:
    char pad00[0x10];
    hknpCsJacRange* m_next;         // 0x10
    char pad18[8];
    unsigned char m_solverId;       // 0x20
    char pad21[0x0f];
};

class hknpCsContactJacRange : public hknpCsJacRange {};

class hknpConstraintSolver
{
public:
    template <typename JacRange, typename Impl>
    static const hknpCsJacRange* iterateSolveJacobians(
        Impl impl,
        const hknpSimulationThreadContext& tl,
        const hknpSolverStepInfo& stepInfo,
        const hknpSolverStep& solverStep,
        const hknpCsJacRange* jacRange_,
        hknpSolverVelocity* solverVelA,
        hknpSolverVelocity* solverVelB,
        const hknpIdxRange& motionEntryA,
        const hknpIdxRange& motionEntryB);
};

// src: PC_PDB_2019 0x1417b5320
template <typename JacRange, typename Impl>
const hknpCsJacRange* hknpConstraintSolver::iterateSolveJacobians(
    Impl impl,
    const hknpSimulationThreadContext& tl,
    const hknpSolverStepInfo& stepInfo,
    const hknpSolverStep& solverStep,
    const hknpCsJacRange* jacRange_,
    hknpSolverVelocity* solverVelA,
    hknpSolverVelocity* solverVelB,
    const hknpIdxRange& motionEntryA,
    const hknpIdxRange& motionEntryB)
{
    const JacRange* jacRange = static_cast<const JacRange*>(jacRange_);
    unsigned char solverId = jacRange->m_solverId;
    do
    {
        if (impl)
            impl(tl, stepInfo, solverStep, jacRange, solverVelA, solverVelB, motionEntryA, motionEntryB);
        jacRange = static_cast<const JacRange*>(jacRange->m_next);
    } while (jacRange && jacRange->m_solverId == solverId);
    return jacRange;
}

typedef void (*SolveFn_1417b5320)(const hknpSimulationThreadContext&, const hknpSolverStepInfo&, const hknpSolverStep&,
    const hknpCsContactJacRange*, hknpSolverVelocity*, hknpSolverVelocity*, const hknpIdxRange&, const hknpIdxRange&);

template const hknpCsJacRange* hknpConstraintSolver::iterateSolveJacobians<hknpCsContactJacRange, SolveFn_1417b5320>(
    SolveFn_1417b5320, const hknpSimulationThreadContext&, const hknpSolverStepInfo&, const hknpSolverStep&,
    const hknpCsJacRange*, hknpSolverVelocity*, hknpSolverVelocity*, const hknpIdxRange&, const hknpIdxRange&);
}   // namespace f4m_1417b5320

// @f4 0x1417b5750
namespace f4m_1417b5750 {
namespace hkMxVectorUtil
{
template <int M>
void rotateInverseDirection(const hkMxVectorf<4>& rotation, const hkMxVectorf<M>& direction, hkMxVectorf<M>& result);

// src: PC_PDB_2019 0x1417b5750
template <>
void rotateInverseDirection<3>(const hkMxVectorf<4>& rotation, const hkMxVectorf<3>& direction, hkMxVectorf<3>& result)
{
    hkMatrix3f matrix;
    matrix.setCols(rotation.m_vec.v[0], rotation.m_vec.v[1], rotation.m_vec.v[2]);
    hkMatrix3f inverse;
    inverse._setTranspose(matrix);
    hkVector4f in0, in1, in2;
    direction.getVector<0>(in0);
    direction.getVector<1>(in1);
    direction.getVector<2>(in2);
    result.m_vec.v[0]._setRotatedDir(inverse, in0);
    result.m_vec.v[1]._setRotatedDir(inverse, in1);
    result.m_vec.v[2]._setRotatedDir(inverse, in2);
}
}
}   // namespace f4m_1417b5750
