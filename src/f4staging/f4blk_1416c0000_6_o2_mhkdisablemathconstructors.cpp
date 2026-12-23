// src/f4staging/f4blk_1416c0000_6_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1416c60f0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1416c60f0 {
#define HK_DISABLE_MATH_CONSTRUCTORS

namespace StreamContactSolver
{
    struct JacAngular
    {
        hkVector4f m_angular[2];

        inline void setEffMass(hkSimdFloat32Parameter effMass)
        {
            m_angular[0].setW(effMass);
        }
    };

    template <int N, typename T>
    __forceinline void buildPairEffMass(
        hkVector4fParameter invInertiaA,
        hkVector4fParameter invInertiaB,
        hkSimdFloat32Parameter effmFactor,
        T* __restrict ja0,
        T* __restrict ja1)
    {
        hkVector4f angA0; angA0.setMul(ja0->m_angular[0], ja0->m_angular[0]); angA0.zeroComponent<3>();
        hkVector4f effm0; effm0.setMul(angA0, invInertiaA);
        hkVector4f angA1; angA1.setMul(ja1->m_angular[0], ja1->m_angular[0]); angA1.zeroComponent<3>();
        hkVector4f effm1;
        hkVector4f sm;
        if (N == 0)
        {
            hkVector4f angB0; angB0.setMul(ja0->m_angular[1], ja0->m_angular[1]); angB0.zeroComponent<3>();
            hkVector4f angB1; angB1.setMul(ja1->m_angular[1], ja1->m_angular[1]); angB1.zeroComponent<3>();
            angB0.mul(invInertiaB);
            effm0.add(angB0);
            effm1.setMul(angA1, invInertiaA);
            angB1.mul(invInertiaB);
            effm1.add(angB1);
            sm.setAdd(invInertiaA, invInertiaB);
        }
        else
        {
            effm1.setMul(angA1, invInertiaA);
            sm = invInertiaA;
        }
        effm0.setW(sm);
        effm1.setW(sm);

        hkSimdFloat32 invEffm0;
        invEffm0.setDiv<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(effmFactor, effm0.horizontalAdd<4>());
        hkSimdFloat32 invEffm1;
        invEffm1.setDiv<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(effmFactor, effm1.horizontalAdd<4>());

        ja0->setEffMass(invEffm0);
        ja1->setEffMass(invEffm1);
    }

    template <int N, typename T>
    void buildPairLinearJac_fromAxes(
        const hkRotationf& orientA, hkVector4fParameter invInertiaA,
        const hkRotationf& orientB, hkVector4fParameter invInertiaB,
        hkSimdFloat32Parameter effmFactor,
        hkVector4fParameter angAxisA0, hkVector4fParameter angAxisB0,
        hkVector4fParameter angAxisA1, hkVector4fParameter angAxisB1,
        T* __restrict ja0, T* __restrict ja1)
    {
        ja0->m_angular[0]._setRotatedInverseDir(orientA, angAxisA0);
        ja1->m_angular[0]._setRotatedInverseDir(orientA, angAxisA1);
        if (N == 0)
        {
            ja0->m_angular[1]._setRotatedInverseDir(orientB, angAxisB0);
            ja1->m_angular[1]._setRotatedInverseDir(orientB, angAxisB1);
        }
        else
        {
            ja0->m_angular[1].setZero();
            ja1->m_angular[1].setZero();
        }
        buildPairEffMass<N>(invInertiaA, invInertiaB, effmFactor, ja0, ja1);
    }

    // src: PC_PDB_2019 0x1416c60f0
    template void buildPairLinearJac_fromAxes<1, JacAngular>(
        const hkRotationf& orientA, hkVector4fParameter invInertiaA,
        const hkRotationf& orientB, hkVector4fParameter invInertiaB,
        hkSimdFloat32Parameter effmFactor,
        hkVector4fParameter angAxisA0, hkVector4fParameter angAxisB0,
        hkVector4fParameter angAxisA1, hkVector4fParameter angAxisB1,
        JacAngular* __restrict ja0, JacAngular* __restrict ja1);
}
}   // namespace f4m_1416c60f0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1416c62c0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1416c62c0 {
#define HK_DISABLE_MATH_CONSTRUCTORS

class hkp1Lin2AngJacobian
{
public:
    hkVector4f m_linear0;
    hkVector4f m_angular[2];

    inline void setEffMass(hkSimdFloat32Parameter effMass)
    {
        m_angular[0].setW(effMass);
    }
};

namespace StreamContactSolver
{
    template <int N, typename T>
    __forceinline void buildPairEffMass(
        hkVector4fParameter invInertiaA,
        hkVector4fParameter invInertiaB,
        hkSimdFloat32Parameter effmFactor,
        T* __restrict ja0,
        T* __restrict ja1)
    {
        hkVector4f angA0; angA0.setMul(ja0->m_angular[0], ja0->m_angular[0]); angA0.zeroComponent<3>();
        hkVector4f effm0; effm0.setMul(angA0, invInertiaA);
        hkVector4f angA1; angA1.setMul(ja1->m_angular[0], ja1->m_angular[0]); angA1.zeroComponent<3>();
        hkVector4f effm1;
        hkVector4f sm;
        if (N == 0)
        {
            hkVector4f angB0; angB0.setMul(ja0->m_angular[1], ja0->m_angular[1]); angB0.zeroComponent<3>();
            hkVector4f angB1; angB1.setMul(ja1->m_angular[1], ja1->m_angular[1]); angB1.zeroComponent<3>();
            angB0.mul(invInertiaB);
            effm0.add(angB0);
            effm1.setMul(angA1, invInertiaA);
            angB1.mul(invInertiaB);
            effm1.add(angB1);
            sm.setAdd(invInertiaA, invInertiaB);
        }
        else
        {
            effm1.setMul(angA1, invInertiaA);
            sm = invInertiaA;
        }
        effm0.setW(sm);
        effm1.setW(sm);

        hkSimdFloat32 invEffm0;
        invEffm0.setDiv<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(effmFactor, effm0.horizontalAdd<4>());
        hkSimdFloat32 invEffm1;
        invEffm1.setDiv<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(effmFactor, effm1.horizontalAdd<4>());

        ja0->setEffMass(invEffm0);
        ja1->setEffMass(invEffm1);
    }

    template <int N, typename T>
    void buildPairLinearJac_fromAxes(
        const hkRotationf& orientA, hkVector4fParameter invInertiaA,
        const hkRotationf& orientB, hkVector4fParameter invInertiaB,
        hkSimdFloat32Parameter effmFactor,
        hkVector4fParameter angAxisA0, hkVector4fParameter angAxisB0,
        hkVector4fParameter angAxisA1, hkVector4fParameter angAxisB1,
        T* __restrict ja0, T* __restrict ja1)
    {
        ja0->m_angular[0]._setRotatedInverseDir(orientA, angAxisA0);
        ja1->m_angular[0]._setRotatedInverseDir(orientA, angAxisA1);
        if (N == 0)
        {
            ja0->m_angular[1]._setRotatedInverseDir(orientB, angAxisB0);
            ja1->m_angular[1]._setRotatedInverseDir(orientB, angAxisB1);
        }
        else
        {
            ja0->m_angular[1].setZero();
            ja1->m_angular[1].setZero();
        }
        buildPairEffMass<N>(invInertiaA, invInertiaB, effmFactor, ja0, ja1);
    }

    // src: PC_PDB_2019 0x1416c62c0
    template void buildPairLinearJac_fromAxes<1, hkp1Lin2AngJacobian>(
        const hkRotationf& orientA, hkVector4fParameter invInertiaA,
        const hkRotationf& orientB, hkVector4fParameter invInertiaB,
        hkSimdFloat32Parameter effmFactor,
        hkVector4fParameter angAxisA0, hkVector4fParameter angAxisB0,
        hkVector4fParameter angAxisA1, hkVector4fParameter angAxisB1,
        hkp1Lin2AngJacobian* __restrict ja0, hkp1Lin2AngJacobian* __restrict ja1);
}
}   // namespace f4m_1416c62c0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1416c6490
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1416c6490 {
#define HK_DISABLE_MATH_CONSTRUCTORS

namespace StreamContactSolver
{
    struct JacAngular
    {
        hkVector4f m_angular[2];

        inline void setEffMass(hkSimdFloat32Parameter effMass)
        {
            m_angular[0].setW(effMass);
        }
    };

    template <int N, typename T>
    __forceinline void buildPairEffMass(
        hkVector4fParameter invInertiaA,
        hkVector4fParameter invInertiaB,
        hkSimdFloat32Parameter effmFactor,
        T* __restrict ja0,
        T* __restrict ja1)
    {
        hkVector4f angA0; angA0.setMul(ja0->m_angular[0], ja0->m_angular[0]); angA0.zeroComponent<3>();
        hkVector4f effm0; effm0.setMul(angA0, invInertiaA);
        hkVector4f angA1; angA1.setMul(ja1->m_angular[0], ja1->m_angular[0]); angA1.zeroComponent<3>();
        hkVector4f effm1;
        hkVector4f sm;
        if (N == 0)
        {
            hkVector4f angB0; angB0.setMul(ja0->m_angular[1], ja0->m_angular[1]); angB0.zeroComponent<3>();
            hkVector4f angB1; angB1.setMul(ja1->m_angular[1], ja1->m_angular[1]); angB1.zeroComponent<3>();
            angB0.mul(invInertiaB);
            effm0.add(angB0);
            effm1.setMul(angA1, invInertiaA);
            angB1.mul(invInertiaB);
            effm1.add(angB1);
            sm.setAdd(invInertiaA, invInertiaB);
        }
        else
        {
            effm1.setMul(angA1, invInertiaA);
            sm = invInertiaA;
        }
        effm0.setW(sm);
        effm1.setW(sm);

        hkSimdFloat32 invEffm0;
        invEffm0.setDiv<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(effmFactor, effm0.horizontalAdd<4>());
        hkSimdFloat32 invEffm1;
        invEffm1.setDiv<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(effmFactor, effm1.horizontalAdd<4>());

        ja0->setEffMass(invEffm0);
        ja1->setEffMass(invEffm1);
    }

    template <int N, typename T>
    void buildPairLinearJac_fromAxes(
        const hkRotationf& orientA, hkVector4fParameter invInertiaA,
        const hkRotationf& orientB, hkVector4fParameter invInertiaB,
        hkSimdFloat32Parameter effmFactor,
        hkVector4fParameter angAxisA0, hkVector4fParameter angAxisB0,
        hkVector4fParameter angAxisA1, hkVector4fParameter angAxisB1,
        T* __restrict ja0, T* __restrict ja1)
    {
        ja0->m_angular[0]._setRotatedInverseDir(orientA, angAxisA0);
        ja1->m_angular[0]._setRotatedInverseDir(orientA, angAxisA1);
        if (N == 0)
        {
            ja0->m_angular[1]._setRotatedInverseDir(orientB, angAxisB0);
            ja1->m_angular[1]._setRotatedInverseDir(orientB, angAxisB1);
        }
        else
        {
            ja0->m_angular[1].setZero();
            ja1->m_angular[1].setZero();
        }
        buildPairEffMass<N>(invInertiaA, invInertiaB, effmFactor, ja0, ja1);
    }

    // src: PC_PDB_2019 0x1416c6490
    template void buildPairLinearJac_fromAxes<0, JacAngular>(
        const hkRotationf& orientA, hkVector4fParameter invInertiaA,
        const hkRotationf& orientB, hkVector4fParameter invInertiaB,
        hkSimdFloat32Parameter effmFactor,
        hkVector4fParameter angAxisA0, hkVector4fParameter angAxisB0,
        hkVector4fParameter angAxisA1, hkVector4fParameter angAxisB1,
        JacAngular* __restrict ja0, JacAngular* __restrict ja1);
}
}   // namespace f4m_1416c6490
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1416c6750
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1416c6750 {
#define HK_DISABLE_MATH_CONSTRUCTORS

class hkp1Lin2AngJacobian
{
public:
    hkVector4f m_linear0;
    hkVector4f m_angular[2];

    inline void setEffMass(hkSimdFloat32Parameter effMass)
    {
        m_angular[0].setW(effMass);
    }
};

namespace StreamContactSolver
{
    template <int N, typename T>
    __forceinline void buildPairEffMass(
        hkVector4fParameter invInertiaA,
        hkVector4fParameter invInertiaB,
        hkSimdFloat32Parameter effmFactor,
        T* __restrict ja0,
        T* __restrict ja1)
    {
        hkVector4f angA0; angA0.setMul(ja0->m_angular[0], ja0->m_angular[0]); angA0.zeroComponent<3>();
        hkVector4f effm0; effm0.setMul(angA0, invInertiaA);
        hkVector4f angA1; angA1.setMul(ja1->m_angular[0], ja1->m_angular[0]); angA1.zeroComponent<3>();
        hkVector4f effm1;
        hkVector4f sm;
        if (N == 0)
        {
            hkVector4f angB0; angB0.setMul(ja0->m_angular[1], ja0->m_angular[1]); angB0.zeroComponent<3>();
            hkVector4f angB1; angB1.setMul(ja1->m_angular[1], ja1->m_angular[1]); angB1.zeroComponent<3>();
            angB0.mul(invInertiaB);
            effm0.add(angB0);
            effm1.setMul(angA1, invInertiaA);
            angB1.mul(invInertiaB);
            effm1.add(angB1);
            sm.setAdd(invInertiaA, invInertiaB);
        }
        else
        {
            effm1.setMul(angA1, invInertiaA);
            sm = invInertiaA;
        }
        effm0.setW(sm);
        effm1.setW(sm);

        hkSimdFloat32 invEffm0;
        invEffm0.setDiv<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(effmFactor, effm0.horizontalAdd<4>());
        hkSimdFloat32 invEffm1;
        invEffm1.setDiv<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(effmFactor, effm1.horizontalAdd<4>());

        ja0->setEffMass(invEffm0);
        ja1->setEffMass(invEffm1);
    }

    template <int N, typename T>
    void buildPairLinearJac_fromAxes(
        const hkRotationf& orientA, hkVector4fParameter invInertiaA,
        const hkRotationf& orientB, hkVector4fParameter invInertiaB,
        hkSimdFloat32Parameter effmFactor,
        hkVector4fParameter angAxisA0, hkVector4fParameter angAxisB0,
        hkVector4fParameter angAxisA1, hkVector4fParameter angAxisB1,
        T* __restrict ja0, T* __restrict ja1)
    {
        ja0->m_angular[0]._setRotatedInverseDir(orientA, angAxisA0);
        ja1->m_angular[0]._setRotatedInverseDir(orientA, angAxisA1);
        if (N == 0)
        {
            ja0->m_angular[1]._setRotatedInverseDir(orientB, angAxisB0);
            ja1->m_angular[1]._setRotatedInverseDir(orientB, angAxisB1);
        }
        else
        {
            ja0->m_angular[1].setZero();
            ja1->m_angular[1].setZero();
        }
        buildPairEffMass<N>(invInertiaA, invInertiaB, effmFactor, ja0, ja1);
    }

    // src: PC_PDB_2019 0x1416c6750
    template void buildPairLinearJac_fromAxes<0, hkp1Lin2AngJacobian>(
        const hkRotationf& orientA, hkVector4fParameter invInertiaA,
        const hkRotationf& orientB, hkVector4fParameter invInertiaB,
        hkSimdFloat32Parameter effmFactor,
        hkVector4fParameter angAxisA0, hkVector4fParameter angAxisB0,
        hkVector4fParameter angAxisA1, hkVector4fParameter angAxisB1,
        hkp1Lin2AngJacobian* __restrict ja0, hkp1Lin2AngJacobian* __restrict ja1);
}
}   // namespace f4m_1416c6750
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1416c6a10
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1416c6a10 {
#define HK_DISABLE_MATH_CONSTRUCTORS

namespace StreamContactSolver
{
    struct JacAngular
    {
        hkVector4f m_angular[2];

        inline void setEffMass(hkSimdFloat32Parameter effMass)
        {
            m_angular[0].setW(effMass);
        }
    };

    template <int N, typename T>
    __forceinline void buildPairEffMass(
        hkVector4fParameter invInertiaA,
        hkVector4fParameter invInertiaB,
        hkSimdFloat32Parameter effmFactor,
        T* __restrict ja0,
        T* __restrict ja1)
    {
        hkVector4f angA0; angA0.setMul(ja0->m_angular[0], ja0->m_angular[0]); angA0.zeroComponent<3>();
        hkVector4f effm0; effm0.setMul(angA0, invInertiaA);
        hkVector4f angA1; angA1.setMul(ja1->m_angular[0], ja1->m_angular[0]); angA1.zeroComponent<3>();
        hkVector4f effm1;
        hkVector4f sm;
        if (N == 0)
        {
            hkVector4f angB0; angB0.setMul(ja0->m_angular[1], ja0->m_angular[1]); angB0.zeroComponent<3>();
            hkVector4f angB1; angB1.setMul(ja1->m_angular[1], ja1->m_angular[1]); angB1.zeroComponent<3>();
            angB0.mul(invInertiaB);
            effm0.add(angB0);
            effm1.setMul(angA1, invInertiaA);
            angB1.mul(invInertiaB);
            effm1.add(angB1);
            sm.setAdd(invInertiaA, invInertiaB);
        }
        else
        {
            effm1.setMul(angA1, invInertiaA);
            sm = invInertiaA;
        }
        effm0.setW(sm);
        effm1.setW(sm);

        hkSimdFloat32 invEffm0;
        invEffm0.setDiv<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(effmFactor, effm0.horizontalAdd<4>());
        hkSimdFloat32 invEffm1;
        invEffm1.setDiv<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(effmFactor, effm1.horizontalAdd<4>());

        ja0->setEffMass(invEffm0);
        ja1->setEffMass(invEffm1);
    }

    template <int N, typename T>
     void buildPairLinearJac_fromAxes(
        const hkRotationf& orientA, hkVector4fParameter invInertiaA,
        const hkRotationf& orientB, hkVector4fParameter invInertiaB,
        hkSimdFloat32Parameter effmFactor,
        hkVector4fParameter angAxisA0, hkVector4fParameter angAxisB0,
        hkVector4fParameter angAxisA1, hkVector4fParameter angAxisB1,
        T* __restrict ja0, T* __restrict ja1)
    {
        ja0->m_angular[0]._setRotatedInverseDir(orientA, angAxisA0);
        ja1->m_angular[0]._setRotatedInverseDir(orientA, angAxisA1);
        if (N == 0)
        {
            ja0->m_angular[1]._setRotatedInverseDir(orientB, angAxisB0);
            ja1->m_angular[1]._setRotatedInverseDir(orientB, angAxisB1);
        }
        else
        {
            ja0->m_angular[1].setZero();
            ja1->m_angular[1].setZero();
        }
        buildPairEffMass<N>(invInertiaA, invInertiaB, effmFactor, ja0, ja1);
    }

    template <int N, typename T>
    void buildPairLinearJac_sameDir(
        hkVector4fParameter comA, const hkRotationf& orientA, hkVector4fParameter invInertiaA,
        hkVector4fParameter comB, const hkRotationf& orientB, hkVector4fParameter invInertiaB,
        hkVector4fParameter position0, hkVector4fParameter position1, hkVector4fParameter direction,
        hkSimdFloat32Parameter effmFactor, T* __restrict ja0, T* __restrict ja1)
    {
        hkVector4f armA0; armA0.setSub(position0, comA);
        hkVector4f armA1; armA1.setSub(position1, comA);
        hkVector4f armB0; armB0.setSub(position0, comB);
        hkVector4f armB1; armB1.setSub(position1, comB);
        hkVector4f angAxisA0; angAxisA0.setCross(armA0, direction);
        hkVector4f angAxisA1; angAxisA1.setCross(armA1, direction);
        hkVector4f angAxisB0; angAxisB0.setCross(direction, armB0);
        hkVector4f angAxisB1; angAxisB1.setCross(direction, armB1);
        buildPairLinearJac_fromAxes<N>(orientA, invInertiaA, orientB, invInertiaB, effmFactor,
            angAxisA0, angAxisB0, angAxisA1, angAxisB1, ja0, ja1);
    }

    // src: PC_PDB_2019 0x1416c6a10
    template void buildPairLinearJac_sameDir<1, JacAngular>(
        hkVector4fParameter comA, const hkRotationf& orientA, hkVector4fParameter invInertiaA,
        hkVector4fParameter comB, const hkRotationf& orientB, hkVector4fParameter invInertiaB,
        hkVector4fParameter position0, hkVector4fParameter position1, hkVector4fParameter direction,
        hkSimdFloat32Parameter effmFactor, JacAngular* __restrict ja0, JacAngular* __restrict ja1);
}
}   // namespace f4m_1416c6a10
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1416c6c20
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1416c6c20 {
#define HK_DISABLE_MATH_CONSTRUCTORS

namespace StreamContactSolver
{
    struct JacAngular
    {
        hkVector4f m_angular[2];

        inline void setEffMass(hkSimdFloat32Parameter effMass)
        {
            m_angular[0].setW(effMass);
        }
    };

    template <int N, typename T>
    __forceinline void buildPairEffMass(
        hkVector4fParameter invInertiaA,
        hkVector4fParameter invInertiaB,
        hkSimdFloat32Parameter effmFactor,
        T* __restrict ja0,
        T* __restrict ja1)
    {
        hkVector4f angA0; angA0.setMul(ja0->m_angular[0], ja0->m_angular[0]); angA0.zeroComponent<3>();
        hkVector4f effm0; effm0.setMul(angA0, invInertiaA);
        hkVector4f angA1; angA1.setMul(ja1->m_angular[0], ja1->m_angular[0]); angA1.zeroComponent<3>();
        hkVector4f effm1;
        hkVector4f sm;
        if (N == 0)
        {
            hkVector4f angB0; angB0.setMul(ja0->m_angular[1], ja0->m_angular[1]); angB0.zeroComponent<3>();
            hkVector4f angB1; angB1.setMul(ja1->m_angular[1], ja1->m_angular[1]); angB1.zeroComponent<3>();
            angB0.mul(invInertiaB);
            effm0.add(angB0);
            effm1.setMul(angA1, invInertiaA);
            angB1.mul(invInertiaB);
            effm1.add(angB1);
            sm.setAdd(invInertiaA, invInertiaB);
        }
        else
        {
            effm1.setMul(angA1, invInertiaA);
            sm = invInertiaA;
        }
        effm0.setW(sm);
        effm1.setW(sm);

        hkSimdFloat32 invEffm0;
        invEffm0.setDiv<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(effmFactor, effm0.horizontalAdd<4>());
        hkSimdFloat32 invEffm1;
        invEffm1.setDiv<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(effmFactor, effm1.horizontalAdd<4>());

        ja0->setEffMass(invEffm0);
        ja1->setEffMass(invEffm1);
    }

    template <int N, typename T>
    __forceinline void buildPairLinearJac_fromAxes(
        const hkRotationf& orientA, hkVector4fParameter invInertiaA,
        const hkRotationf& orientB, hkVector4fParameter invInertiaB,
        hkSimdFloat32Parameter effmFactor,
        hkVector4fParameter angAxisA0, hkVector4fParameter angAxisB0,
        hkVector4fParameter angAxisA1, hkVector4fParameter angAxisB1,
        T* __restrict ja0, T* __restrict ja1)
    {
        ja0->m_angular[0]._setRotatedInverseDir(orientA, angAxisA0);
        ja1->m_angular[0]._setRotatedInverseDir(orientA, angAxisA1);
        if (N == 0)
        {
            ja0->m_angular[1]._setRotatedInverseDir(orientB, angAxisB0);
            ja1->m_angular[1]._setRotatedInverseDir(orientB, angAxisB1);
        }
        else
        {
            ja0->m_angular[1].setZero();
            ja1->m_angular[1].setZero();
        }
        buildPairEffMass<N>(invInertiaA, invInertiaB, effmFactor, ja0, ja1);
    }

    template <int N, typename T>
    void buildPairLinearJac_sameDir(
        hkVector4fParameter comA, const hkRotationf& orientA, hkVector4fParameter invInertiaA,
        hkVector4fParameter comB, const hkRotationf& orientB, hkVector4fParameter invInertiaB,
        hkVector4fParameter position0, hkVector4fParameter position1, hkVector4fParameter direction,
        hkSimdFloat32Parameter effmFactor, T* __restrict ja0, T* __restrict ja1)
    {
        hkVector4f armA0; armA0.setSub(position0, comA);
        hkVector4f armA1; armA1.setSub(position1, comA);
        hkVector4f armB0; armB0.setSub(position0, comB);
        hkVector4f armB1; armB1.setSub(position1, comB);
        hkVector4f angAxisA0; angAxisA0.setCross(armA0, direction);
        hkVector4f angAxisA1; angAxisA1.setCross(armA1, direction);
        hkVector4f angAxisB0; angAxisB0.setCross(direction, armB0);
        hkVector4f angAxisB1; angAxisB1.setCross(direction, armB1);
        buildPairLinearJac_fromAxes<N>(orientA, invInertiaA, orientB, invInertiaB, effmFactor,
            angAxisA0, angAxisB0, angAxisA1, angAxisB1, ja0, ja1);
    }

    // src: PC_PDB_2019 0x1416c6c20
    template void buildPairLinearJac_sameDir<0, JacAngular>(
        hkVector4fParameter comA, const hkRotationf& orientA, hkVector4fParameter invInertiaA,
        hkVector4fParameter comB, const hkRotationf& orientB, hkVector4fParameter invInertiaB,
        hkVector4fParameter position0, hkVector4fParameter position1, hkVector4fParameter direction,
        hkSimdFloat32Parameter effmFactor, JacAngular* __restrict ja0, JacAngular* __restrict ja1);
}
}   // namespace f4m_1416c6c20
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1416c6f80
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1416c6f80 {
#define HK_DISABLE_MATH_CONSTRUCTORS

class hkp1Lin2AngJacobian
{
public:
    hkVector4f m_linear0;
    hkVector4f m_angular[2];

    inline void setEffMass(hkSimdFloat32Parameter effMass)
    {
        m_angular[0].setW(effMass);
    }
};

namespace StreamContactSolver
{
    struct JacAngular
    {
        hkVector4f m_angular[2];

        inline void setEffMass(hkSimdFloat32Parameter effMass)
        {
            m_angular[0].setW(effMass);
        }
    };

    template <int N, typename T>
    __forceinline void buildPairEffMass(
        hkVector4fParameter invInertiaA,
        hkVector4fParameter invInertiaB,
        hkSimdFloat32Parameter effmFactor,
        T* __restrict ja0,
        T* __restrict ja1)
    {
        hkVector4f angA0; angA0.setMul(ja0->m_angular[0], ja0->m_angular[0]); angA0.zeroComponent<3>();
        hkVector4f effm0; effm0.setMul(angA0, invInertiaA);
        hkVector4f angA1; angA1.setMul(ja1->m_angular[0], ja1->m_angular[0]); angA1.zeroComponent<3>();
        hkVector4f effm1;
        hkVector4f sm;
        if (N == 0)
        {
            hkVector4f angB0; angB0.setMul(ja0->m_angular[1], ja0->m_angular[1]); angB0.zeroComponent<3>();
            hkVector4f angB1; angB1.setMul(ja1->m_angular[1], ja1->m_angular[1]); angB1.zeroComponent<3>();
            angB0.mul(invInertiaB);
            effm0.add(angB0);
            effm1.setMul(angA1, invInertiaA);
            angB1.mul(invInertiaB);
            effm1.add(angB1);
            sm.setAdd(invInertiaA, invInertiaB);
        }
        else
        {
            effm1.setMul(angA1, invInertiaA);
            sm = invInertiaA;
        }
        effm0.setW(sm);
        effm1.setW(sm);

        hkSimdFloat32 invEffm0;
        invEffm0.setDiv<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(effmFactor, effm0.horizontalAdd<4>());
        hkSimdFloat32 invEffm1;
        invEffm1.setDiv<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(effmFactor, effm1.horizontalAdd<4>());

        ja0->setEffMass(invEffm0);
        ja1->setEffMass(invEffm1);
    }

    template <int N, typename T>
    __forceinline void buildPairLinearJac_fromAxes(
        const hkRotationf& orientA, hkVector4fParameter invInertiaA,
        const hkRotationf& orientB, hkVector4fParameter invInertiaB,
        hkSimdFloat32Parameter effmFactor,
        hkVector4fParameter angAxisA0, hkVector4fParameter angAxisB0,
        hkVector4fParameter angAxisA1, hkVector4fParameter angAxisB1,
        T* __restrict ja0, T* __restrict ja1)
    {
        ja0->m_angular[0]._setRotatedInverseDir(orientA, angAxisA0);
        ja1->m_angular[0]._setRotatedInverseDir(orientA, angAxisA1);
        if (N == 0)
        {
            ja0->m_angular[1]._setRotatedInverseDir(orientB, angAxisB0);
            ja1->m_angular[1]._setRotatedInverseDir(orientB, angAxisB1);
        }
        else
        {
            ja0->m_angular[1].setZero();
            ja1->m_angular[1].setZero();
        }
        buildPairEffMass<N>(invInertiaA, invInertiaB, effmFactor, ja0, ja1);
    }

    template <int N, int P, typename T>
    void buildPairLinearJac_samePos(
        hkVector4fParameter comA, const hkRotationf& orientA, hkVector4fParameter invInertiaA,
        hkVector4fParameter comB, const hkRotationf& orientB, hkVector4fParameter invInertiaB,
        hkVector4fParameter projDirA, hkSimdFloat32Parameter projDistA,
        hkVector4fParameter position, hkVector4fParameter direction0, hkVector4fParameter direction1,
        hkSimdFloat32Parameter effmFactor, T* __restrict ja0, T* __restrict ja1)
    {
        hkVector4f armA; armA.setSub(position, comA);
        if (P)
        {
            armA.addMul(projDirA, projDistA);
        }
        hkVector4f armB; armB.setSub(position, comB);
        hkVector4f angAxisA0; angAxisA0.setCross(armA, direction0);
        hkVector4f angAxisA1; angAxisA1.setCross(armA, direction1);
        hkVector4f angAxisB0; angAxisB0.setCross(direction0, armB);
        hkVector4f angAxisB1; angAxisB1.setCross(direction1, armB);
        buildPairLinearJac_fromAxes<N>(orientA, invInertiaA, orientB, invInertiaB, effmFactor,
            angAxisA0, angAxisB0, angAxisA1, angAxisB1, ja0, ja1);
    }

    // src: PC_PDB_2019 0x1416c6f80
    template void buildPairLinearJac_samePos<1, 1, hkp1Lin2AngJacobian>(
        hkVector4fParameter comA, const hkRotationf& orientA, hkVector4fParameter invInertiaA,
        hkVector4fParameter comB, const hkRotationf& orientB, hkVector4fParameter invInertiaB,
        hkVector4fParameter projDirA, hkSimdFloat32Parameter projDistA,
        hkVector4fParameter position, hkVector4fParameter direction0, hkVector4fParameter direction1,
        hkSimdFloat32Parameter effmFactor, hkp1Lin2AngJacobian* __restrict ja0, hkp1Lin2AngJacobian* __restrict ja1);
}
}   // namespace f4m_1416c6f80
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
