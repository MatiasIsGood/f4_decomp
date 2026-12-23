// src/f4staging/f4blk_141760000_8_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141768230
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141768230 {
// src: Havok 2013.2 Common/GeometryUtilities/Inertia/hkInertiaTensorComputer.cpp + PC_PDB_2019 0x141768230
#define HK_DISABLE_MATH_CONSTRUCTORS

// src: PC_PDB_2019 InternalInertiaTensorComputer_mod3table
extern "C" const int DAT_142dc45c0[3];
// src: PC_PDB_2019 InternalInertiaTensorComputer_scaleConst = { 1/6, 1/12, 1/20, 2 }
extern "C" const hkVector4f DAT_142dc45d0;

class InternalInertiaTensorComputer
{
public:
    void compProjectionIntegrals(const hkVector4f* v);

    static inline const hkVector4f forwardSubstitute(int C, hkVector4fParameter n)
    {
        hkVector4f r;
        if (C == 0)
        {
            r.setPermutation<hkVectorPermutation::YZXW>(n);
        }
        else if (C == 1)
        {
            r.setPermutation<hkVectorPermutation::ZXYW>(n);
        }
        else
        {
            r = n;
        }
        return r;
    }

    int m_C;
    int m_A;
    int m_B;

    hkSimdFloat32 m_P1;
    hkSimdFloat32 m_Pab;
    hkSimdFloat32 m_Paab;
    hkSimdFloat32 m_Pabb;
    hkVector4f m_P_a;
    hkVector4f m_P_b;
};

// InternalInertiaTensorComputer::compProjectionIntegrals  // src: PC_PDB_2019 0x141768230
void InternalInertiaTensorComputer::compProjectionIntegrals(const hkVector4f* v)
{
    m_P1.setZero();
    m_Pab.setZero();
    m_Paab.setZero();
    m_Pabb.setZero();

    m_P_a.setZero();
    m_P_b.setZero();

    const hkSimdFloat32 two = hkSimdFloat32::getConstant<HK_QUADREAL_2>();
    const hkSimdFloat32 three = hkSimdFloat32::getConstant<HK_QUADREAL_3>();
    const hkSimdFloat32 four = hkSimdFloat32::getConstant<HK_QUADREAL_4>();

    // We are only dealing with triangle meshes so
    // number of vertices is always 3!
    for (int i = 0; i < 3; i++)
    {
        const hkVector4f v_perm = forwardSubstitute(m_C, v[i]);
        const hkSimdFloat32 a0 = v_perm.getComponent<0>();
        const hkSimdFloat32 b0 = v_perm.getComponent<1>();

        const int next = DAT_142dc45c0[i];
        const hkVector4f v1_perm = forwardSubstitute(m_C, v[next]);
        const hkSimdFloat32 a1 = v1_perm.getComponent<0>();
        const hkSimdFloat32 b1 = v1_perm.getComponent<1>();

        const hkSimdFloat32 da = a1 - a0;
        const hkSimdFloat32 db = b1 - b0;
        const hkSimdFloat32 a0_2 = a0 * a0;
        const hkSimdFloat32 a0_3 = a0_2 * a0;
        const hkSimdFloat32 a0_4 = a0_2 * a0_2;
        const hkSimdFloat32 b0_2 = b0 * b0;
        const hkSimdFloat32 b0_3 = b0_2 * b0;
        const hkSimdFloat32 b0_4 = b0_2 * b0_2;
        const hkSimdFloat32 a1_2 = a1 * a1;
        const hkSimdFloat32 a1_3 = a1_2 * a1;
        const hkSimdFloat32 b1_2 = b1 * b1;
        const hkSimdFloat32 b1_3 = b1_2 * b1;

        const hkSimdFloat32 C1 = a1 + a0;
        const hkSimdFloat32 Cab = three*a1_2 + two*a1*a0 + a0_2;
        const hkSimdFloat32 Kab = a1_2 + two*a1*a0 + three*a0_2;
        const hkSimdFloat32 Caab = a0*Cab + four*a1_3;
        const hkSimdFloat32 Kaab = a1*Kab + four*a0_3;
        const hkSimdFloat32 Cabb = four*b1_3 + three*b1_2*b0 + two*b1*b0_2 + b0_3;
        const hkSimdFloat32 Kabb = b1_3 + two*b1_2*b0 + three*b1*b0_2 + four*b0_3;

        m_P1.add(db*C1);

        {
            const hkSimdFloat32 Ca = a1*C1 + a0_2;
            const hkSimdFloat32 Caa = a1*Ca + a0_3;
            const hkSimdFloat32 Caaa = a1*Caa + a0_4;
            hkVector4f P_a; P_a.set(Ca, Caa, Caaa, two);
            m_P_a.addMul(db, P_a);
        }
        {
            const hkSimdFloat32 Cb = b1*(b1 + b0) + b0_2;
            const hkSimdFloat32 Cbb = b1*Cb + b0_3;
            const hkSimdFloat32 Cbbb = b1*Cbb + b0_4;
            hkVector4f P_b; P_b.set(Cb, Cbb, Cbbb, two);
            m_P_b.addMul(da, P_b);
        }

        m_Pab.add(db*(b1*Cab + b0*Kab));
        m_Paab.add(db*(b1*Caab + b0*Kaab));
        m_Pabb.add(da*(a1*Cabb + a0*Kabb));
    }

    const hkSimdFloat32 invTwentyFour = hkSimdFloat32::fromFloat(1.0f / 24.0f);
    const hkSimdFloat32 invSixty = hkSimdFloat32::fromFloat(1.0f / 60.0f);

    hkVector4f scaleA = DAT_142dc45d0;
    hkVector4f scaleB; scaleB.setNeg<4>(scaleA);

    m_P1.mul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>());

    m_P_a.mul(scaleA);
    m_P_b.mul(scaleB);

    m_Pab.mul(invTwentyFour);
    m_Paab.mul(invSixty);
    m_Pabb.mul(-invSixty);
}
}   // namespace f4m_141768230
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1417685c0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1417685c0 {
// src: Havok 2013.2 Common/GeometryUtilities/Inertia/hkInertiaTensorComputer.cpp + PC_PDB_2019 0x1417685c0
#define HK_DISABLE_MATH_CONSTRUCTORS

class InternalInertiaTensorComputer
{
public:
    void compProjectionIntegrals(const hkVector4f* v);
    void compFaceIntegrals(const hkVector4f* v, hkVector4fParameter n);

    static inline const hkVector4f forwardSubstitute(int C, hkVector4fParameter n)
    {
        hkVector4f r;
        if (C == 0)
        {
            r.setPermutation<hkVectorPermutation::YZXW>(n);
        }
        else if (C == 1)
        {
            r.setPermutation<hkVectorPermutation::ZXYW>(n);
        }
        else
        {
            r = n;
        }
        return r;
    }

    int m_C;
    int m_A;
    int m_B;

    hkSimdFloat32 m_P1;
    hkSimdFloat32 m_Pab;
    hkSimdFloat32 m_Paab;
    hkSimdFloat32 m_Pabb;
    hkVector4f m_P_a;
    hkVector4f m_P_b;

    hkSimdFloat32 m_Faab;
    hkSimdFloat32 m_Fbbc;
    hkSimdFloat32 m_Fcca;
    hkVector4f m_F_a;
    hkVector4f m_F_b;
    hkVector4f m_F_c;
};

// InternalInertiaTensorComputer::compFaceIntegrals  // src: PC_PDB_2019 0x1417685c0
void InternalInertiaTensorComputer::compFaceIntegrals(const hkVector4f* v, hkVector4fParameter n)
{
    compProjectionIntegrals(v);

    const hkSimdFloat32 w = -n.dot<3>(v[0]);

    const hkVector4f n_perm = forwardSubstitute(m_C, n);
    hkSimdFloat32 k1; k1.setReciprocal<HK_ACC_FULL,HK_DIV_IGNORE>(n_perm.getComponent<2>());
    const hkSimdFloat32 k2 = k1 * k1;
    const hkSimdFloat32 k3 = k2 * k1;
    const hkSimdFloat32 k4 = k2 * k2;

    hkVector4f n_perm2; n_perm2.setMul(n_perm, n_perm);
    const hkSimdFloat32 nA = n_perm.getComponent<0>();
    const hkSimdFloat32 nB = n_perm.getComponent<1>();
    const hkSimdFloat32 nA_2 = n_perm2.getComponent<0>();
    const hkSimdFloat32 nB_2 = n_perm2.getComponent<1>();

    const hkSimdFloat32 two = hkSimdFloat32::getConstant<HK_QUADREAL_2>();
    const hkSimdFloat32 three = hkSimdFloat32::getConstant<HK_QUADREAL_3>();

    m_F_a.setMul(k1, m_P_a);
    m_F_b.setMul(k1, m_P_b);

    hkVector4f nAPa; nAPa.setMul(nA, m_P_a);
    hkVector4f nBPb; nBPb.setMul(nB, m_P_b);

    m_F_c.set( -k2 * (nAPa.getComponent<0>() + nBPb.getComponent<0>() + w*m_P1),
                k3 * (nA*nAPa.getComponent<1>() + two*nA*nB*m_Pab + nB*nBPb.getComponent<1>() + w*(two*(nAPa.getComponent<0>() + nBPb.getComponent<0>()) + w*m_P1)),
               -k4 * (nA_2*nAPa.getComponent<2>() + three*nA_2*nB*m_Paab
                    + three*nA*nB_2*m_Pabb + nB_2*nBPb.getComponent<2>()
                    + three*w*(nA*nAPa.getComponent<1>() + two*nA*nB*m_Pab + nB*nBPb.getComponent<1>())
                + w*w*(three*(nAPa.getComponent<0>() + nBPb.getComponent<0>()) + w*m_P1)),
                two);

    m_Faab = k1 * m_Paab;
    m_Fbbc = -k2 * (nA*m_Pabb + nBPb.getComponent<2>() + w*m_P_b.getComponent<1>());
    m_Fcca = k3 * (nA*nAPa.getComponent<2>() + two*nA*nB*m_Paab + nB_2*m_Pabb
            + w*(two*(nAPa.getComponent<1>() + nB*m_Pab) + w*m_P_a.getComponent<0>()));
}
}   // namespace f4m_1417685c0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
