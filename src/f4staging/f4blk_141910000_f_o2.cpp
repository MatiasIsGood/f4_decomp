// src/f4staging/f4blk_141910000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x14191f8f0
namespace f4m_14191f8f0 {
// src: PC_PDB_2019 0x14191f8f0

template <int M, int N>
void hknpContactSolverSetup_setRhsSubLastVelocity(
    const hkVector4f& linear0,
    const hkMxVectorf<M>& angular0,
    const hkMxVectorf<M>& angular1,
    const hkVector4f& mALastLinearVelocity,
    const hkVector4f& mBLastLinearVelocity,
    const hkVector4f& mALastAngularVelocity,
    const hkVector4f& mBLastAngularVelocity,
    const hkVector4f& rhs,
    hkVector4f& updatedRhs)
{
    hkMxSinglef<M> aLast;
    aLast.setVector(mALastAngularVelocity);

    hkMxSinglef<M> bLast;
    bLast.setVector(mBLastAngularVelocity);

    hkMxVectorf<M> b;
    b.setMul(angular1, bLast);

    hkMxVectorf<M> c;
    c.setAddMul(b, angular0, aLast);

    hkVector4f vel;
    vel.setSub(mALastLinearVelocity, mBLastLinearVelocity);

    hkMxSinglef<M> v;
    v.setVector(vel);

    hkMxSinglef<M> l0;
    l0.setVector(linear0);

    c.addMul(v, l0);

    hkVector4f sc;
    c.horizontalAdd<3>(sc);
    updatedRhs.setAdd(sc, rhs);
}

template void hknpContactSolverSetup_setRhsSubLastVelocity<4, 1>(
    const hkVector4f& linear0,
    const hkMxVectorf<4>& angular0,
    const hkMxVectorf<4>& angular1,
    const hkVector4f& mALastLinearVelocity,
    const hkVector4f& mBLastLinearVelocity,
    const hkVector4f& mALastAngularVelocity,
    const hkVector4f& mBLastAngularVelocity,
    const hkVector4f& rhs,
    hkVector4f& updatedRhs);
}   // namespace f4m_14191f8f0
