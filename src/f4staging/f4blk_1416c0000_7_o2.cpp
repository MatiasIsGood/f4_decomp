// src/f4staging/f4blk_1416c0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1416c7d90
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1416c7d90 {
#define HK_DISABLE_MATH_CONSTRUCTORS

class hkp1Lin2AngJacobian {
public:
    hkVector4f m_linear0;
    hkVector4f m_angular[2];

    hkSimdFloat32 getEffMassSr() const {
        return m_angular[0].getComponent<3>();
    }
};

namespace StreamContactSolver {

template <int N>
static inline hkSimdFloat32 calcNonDiag(
    const hkVector4f& invInertiaA,
    const hkp1Lin2AngJacobian& jacA,
    const hkVector4f& invInertiaB,
    const hkp1Lin2AngJacobian& jacB)
{
    (void)invInertiaB;
    hkVector4f lin;
    lin.setMul(jacA.m_linear0, jacB.m_linear0);
    lin.setMul(invInertiaA.getComponent<3>(), lin);

    hkVector4f ang;
    ang.setMul(jacB.m_angular[0], jacA.m_angular[0]);
    ang.mul(invInertiaA);

    hkVector4f sum;
    sum.setAdd(lin, ang);
    return sum.horizontalAdd<3>();
}

template <int N>
void calcEffMassBlock2D(
    const hkVector4f& invInertiaA,
    const hkp1Lin2AngJacobian& jacA,
    const hkVector4f& invInertiaB,
    const hkp1Lin2AngJacobian& jacB,
    const hkSimdFloat32& effmFactor,
    hkSimdFloat32& invA,
    hkSimdFloat32& invC,
    hkSimdFloat32& invD);

// src: PC_PDB_2019 0x1416c7d90
template <>
void calcEffMassBlock2D<1>(
    const hkVector4f& invInertiaA,
    const hkp1Lin2AngJacobian& jacA,
    const hkVector4f& invInertiaB,
    const hkp1Lin2AngJacobian& jacB,
    const hkSimdFloat32& effmFactor,
    hkSimdFloat32& invA,
    hkSimdFloat32& invC,
    hkSimdFloat32& invD)
{
    hkSimdFloat32 nonDiag = calcNonDiag<1>(invInertiaA, jacA, invInertiaB, jacB);
    hkSimdFloat32 a = effmFactor * jacA.getEffMassSr().reciprocal();
    hkSimdFloat32 b = effmFactor * jacB.getEffMassSr().reciprocal();

    hkSimdFloat32 det = a * b - nonDiag * nonDiag;
    hkSimdFloat32 idet;
    idet.setDiv(effmFactor, det);

    invA = idet * b;
    invC = idet * a;
    invD = (-nonDiag) * idet;
}

} // namespace StreamContactSolver
}   // namespace f4m_1416c7d90
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
