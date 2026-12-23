// src/f4staging/f4blk_1416c0000_c_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1416cc780
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1416cc780 {
#define HK_DISABLE_MATH_CONSTRUCTORS

class hknpCsUint8Reader;
class hknpManifoldCollisionCache;
struct hknpSolverVelocity;

// src: PC_PDB_2019 0x1416cc780
struct hknpBodyId
{
    unsigned int value;
};

struct hknpStreamContactJacobian
{
    unsigned char m_type;
    unsigned char m_flags;
    unsigned char m_numPoints;
    unsigned char m_frictionType;
    unsigned char m_modTypes;
    unsigned char m_manifoldType;
    unsigned char m_clipImpulseFraction;
    unsigned char m_padding0;
    hknpBodyId m_bodyA;
    hknpBodyId m_bodyB;
    unsigned int m_solverVelIdA;
    unsigned int m_solverVelIdB;
    float m_clipMaxImpulse;
    unsigned int m_padding1;
    hkVector4f m_normal;
    hkPackedUnitVector<3> m_contactPlaneNormal;
    unsigned short m_padding2;
    hknpManifoldCollisionCache* m_manifoldCache;
};

namespace StreamContactSolver
{
    // src: PC_PDB_2019 0x1416cd8f0
    struct JacAngular
    {
        hkVector4f m_angularA;
        hkVector4f m_angularB;
    };

    // src: reasoned: the accumulator's pair of velocities for the two bodies.
    struct PairVelocities
    {
        hkVector4f m_angularVelA;
        hkVector4f m_angularVelB;
        hkVector4f m_linearVelA;
        hkVector4f m_linearVelB;
    };

    // src: PC_PDB_2019 0x1416cc780
    struct VelocityAccumulator : PairVelocities
    {
        hkVector4f m_invMassA;
        hkVector4f m_invMassB;
        hknpSolverVelocity* m_velA;
        hknpSolverVelocity* m_velB;
        hkSimdFloat32 m_iterSumImpulses;
    };

    struct ImpulseClipper
    {
        hkSimdFloat32 maxImpulseThreshold;
        hkSimdFloat32 maxImpulseToAppply;
        float sumUnclipped;
        float sumClipped;
        unsigned int wasClipped;
        bool hasModifier;
        bool enableSticky;
    };

    struct SolveStateHdr
    {
        float frictionFraction;
        float firstNormalImpulse;
    };

    struct ConvergeState
    {
        hkSimdFloat32 maxDv;
    };

    struct Stats;

    template <int, int, int, int, int, int>
    void solveContactNormals(hknpCsUint8Reader&, const hknpStreamContactJacobian*,
                             VelocityAccumulator&, ImpulseClipper&, SolveStateHdr*,
                             ConvergeState&, Stats&);

    // src: PC_PDB_2019 0x1416cc780
    template <>
    void solveContactNormals<1, 1, 0, 1, 1, 1>(
        hknpCsUint8Reader& reader, const hknpStreamContactJacobian* jh,
        VelocityAccumulator& accum, ImpulseClipper& clipper, SolveStateHdr* state,
        ConvergeState& converge, Stats& stats)
    {
        const JacAngular* point =
            reinterpret_cast<const JacAngular*>(jh + 1);
        for (int pointIndex = 0; pointIndex < jh->m_numPoints; ++pointIndex, ++point)
        {
            float& normalImpulse = (&state->firstNormalImpulse)[pointIndex];
            hkVector4f projectedVelocity;
            projectedVelocity.setMul(accum.m_angularVelA, point->m_angularA);
            projectedVelocity.addMul(jh->m_normal, accum.m_linearVelA);
            hkSimdFloat32 dv;
            dv.setSub(point->m_angularB.getComponent<3>(), projectedVelocity.horizontalAdd<3>());
            converge.maxDv.setMax(converge.maxDv, dv);

            hkSimdFloat32 previousImpulse = hkSimdFloat32::fromFloat(normalImpulse);
            hkSimdFloat32 active;
            active.setMax(previousImpulse, dv);
            if (active.isGreaterZero())
            {
                hkSimdFloat32 impulse;
                impulse.setMul(point->m_angularA.getComponent<3>(), dv);
                hkSimdFloat32 minImpulse;
                minImpulse.setZero();
                if (clipper.enableSticky)
                {
                    minImpulse.sub(previousImpulse);
                }
                impulse.setMax(minImpulse, impulse);

                const hkSimdFloat32 unclipped = impulse;
                const hkSimdFloat32 limit = clipper.maxImpulseToAppply;
                clipper.wasClipped |= unclipped.isGreater(clipper.maxImpulseThreshold);
                const hkVector4fComparison exceeds = unclipped.greater(clipper.maxImpulseThreshold);
                hkSimdFloat32 clippedImpulse;
                clippedImpulse.m_real = _mm_or_ps(_mm_and_ps(limit.m_real, exceeds.m_mask),
                                                  _mm_andnot_ps(exceeds.m_mask, unclipped.m_real));
                hkSimdFloat32 clippedSum, unclippedSum;
                unclippedSum = hkSimdFloat32::fromFloat(clipper.sumUnclipped);
                unclippedSum.add(unclipped);
                clippedSum.load<1>(&clipper.sumClipped);
                clippedSum.add(clippedImpulse);
                unclippedSum.store<1>(&clipper.sumUnclipped);
                clippedSum.store<1>(&clipper.sumClipped);
                previousImpulse.add(clippedImpulse);
                previousImpulse.store<1>(&normalImpulse);

                hkVector4f scaledImpulse;
                scaledImpulse.setMul(accum.m_invMassA, clippedImpulse);
                accum.m_linearVelA.addMul(jh->m_normal, scaledImpulse.getComponent<3>());
                accum.m_angularVelA.addMul(scaledImpulse, point->m_angularA);
                accum.m_iterSumImpulses.add(clippedImpulse);
            }
        }
    }
}
}   // namespace f4m_1416cc780
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1416cca40
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1416cca40 {
#define HK_DISABLE_MATH_CONSTRUCTORS

// src: PC_PDB_2019 0x1416cca40
class hknpCsUint8Reader;
class hknpSolverVelocity;
struct hknpManifoldCollisionCache;

// src: reasoned storage for the two body IDs.
struct hknpBodyId
{
    hkUint32 m_value;
};

// src: PC_PDB_2019 0x1416cca40
struct hknpStreamContactJacobian
{
    unsigned char m_type;
    unsigned char m_flags;
    unsigned char m_numPoints;
    unsigned char m_frictionType;
    unsigned char m_modTypes;
    unsigned char m_manifoldType;
    unsigned char m_clipImpulseFraction;
    unsigned char m_padding0;
    hknpBodyId m_bodyA;
    hknpBodyId m_bodyB;
    unsigned int m_solverVelIdA;
    unsigned int m_solverVelIdB;
    float m_clipMaxImpulse;
    unsigned int m_padding1;
    hkVector4f m_normal;
    hkPackedUnitVector<3> m_contactPlaneNormal;
    unsigned short m_padding2;
    hknpManifoldCollisionCache* m_manifoldCache;
};

namespace StreamContactSolver
{
    struct JacAngular
    {
        // src: reasoned names from the angular Jacobian and its packed scalars.
        hkVector4f angularA;
        hkVector4f angularB;
    };

    struct PairVelocities
    {
        // src: reasoned names from the two bodies' angular and linear velocities.
        hkVector4f angularA;
        hkVector4f angularB;
        hkVector4f linearA;
        hkVector4f linearB;
    };

    struct VelocityAccumulator : PairVelocities
    {
        hkVector4f m_invMassA;
        hkVector4f m_invMassB;
        hknpSolverVelocity* m_velA;
        hknpSolverVelocity* m_velB;
        hkSimdFloat32 m_iterSumImpulses;
    };

    struct ImpulseClipper
    {
        hkSimdFloat32 maxImpulseThreshold;
        hkSimdFloat32 maxImpulseToAppply;
        float sumUnclipped;
        float sumClipped;
        unsigned int wasClipped;
        bool hasModifier;
        bool enableSticky;
    };

    struct SolveStateHdr
    {
        float frictionFraction;
        float firstNormalImpulse;
    };

    struct ConvergeState
    {
        hkSimdFloat32 maxDv;
    };

    struct Stats;

    template <bool, bool, bool, bool, bool, bool>
    void solveContactNormals(hknpCsUint8Reader& reader, const hknpStreamContactJacobian* jh,
        VelocityAccumulator& accum, ImpulseClipper& clipper, SolveStateHdr* state,
        ConvergeState& converge, Stats& stats);

    // src: PC_PDB_2019 0x1416cca40
    template <>
    void solveContactNormals<true, true, false, true, false, true>(hknpCsUint8Reader&,
        const hknpStreamContactJacobian* jh, VelocityAccumulator& accum, ImpulseClipper& clipper,
        SolveStateHdr* state, ConvergeState& converge, Stats&)
    {
        // The angular Jacobians follow the contact header.
        const JacAngular* points = reinterpret_cast<const JacAngular*>(jh + 1);

        for (int index = 0; index < jh->m_numPoints; ++index)
        {
            const JacAngular& point = points[index];
            hkVector4f projectedVelocity;
            projectedVelocity.setMul(accum.angularA, point.angularA);
            projectedVelocity.addMul(accum.linearA, jh->m_normal);

            // Q14: Keep the zero initialization between the projection and its reduction.
            hkSimdFloat32 zero;
            zero.setZero();
            const hkSimdFloat32 dv = point.angularB.getComponent<3>() - projectedVelocity.horizontalAdd<3>();
            converge.maxDv.setMax(converge.maxDv, dv);

            // The normal impulses are packed starting at the first impulse.
            float& normalImpulse = (&state->firstNormalImpulse)[index];
            hkSimdFloat32 previousImpulse;
            previousImpulse.load<1>(&normalImpulse);
            hkSimdFloat32 activity;
            activity.setMax(previousImpulse, dv);
            if (activity.isGreater(zero))
            {
                hkSimdFloat32 impulse = point.angularA.getComponent<3>() * dv;
                hkSimdFloat32 minImpulse;
                minImpulse = zero;
                if (clipper.enableSticky)
                    minImpulse.sub(previousImpulse);
                impulse.setMax(minImpulse, impulse);
                (previousImpulse + impulse).store<1>(&normalImpulse);

                hkVector4f velocityImpulse = accum.m_invMassA;
                velocityImpulse.mul(impulse);
                const hkSimdFloat32 linearImpulse = velocityImpulse.getComponent<3>();
                accum.linearA.addMul(linearImpulse, jh->m_normal);
                velocityImpulse.mul(point.angularA);
                accum.angularA.add(velocityImpulse);
                accum.m_iterSumImpulses.add(impulse);
            }
        }
    }
}
}   // namespace f4m_1416cca40
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1416ccf60
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1416ccf60 {
#define HK_DISABLE_MATH_CONSTRUCTORS

class hknpCsUint8Reader;
struct hknpBodyIdBaseDiscriminant;
struct hknpManifoldCollisionCache;
struct hknpSolverVelocity;

struct hknpBodyId : hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>
{
};

struct hknpStreamContactJacobian
{
    unsigned char m_type;
    unsigned char m_flags;
    unsigned char m_numPoints;
    unsigned char m_frictionType;
    unsigned char m_modTypes;
    unsigned char m_manifoldType;
    unsigned char m_clipImpulseFraction;
    hknpBodyId m_bodyA;
    hknpBodyId m_bodyB;
    unsigned int m_solverVelIdA;
    unsigned int m_solverVelIdB;
    float m_clipMaxImpulse;
    hkVector4f m_normal;
    hkPackedUnitVector<3> m_contactPlaneNormal;
    hknpManifoldCollisionCache* m_manifoldCache;
};

namespace StreamContactSolver
{
    struct JacAngular
    {
        hkVector4f m_angular[2];
    };

    struct PairVelocities
    {
        hkVector4f uiUnknown00;  // meaning unknown
        hkVector4f uiUnknown10;  // meaning unknown
        hkVector4f uiUnknown20;  // meaning unknown
        hkVector4f uiUnknown30;  // meaning unknown
    };

    struct VelocityAccumulator : public PairVelocities
    {
        hkVector4f m_invMassA;
        hkVector4f m_invMassB;
        hknpSolverVelocity* m_velA;
        hknpSolverVelocity* m_velB;
        hkSimdFloat32 m_iterSumImpulses;
    };

    struct ImpulseClipper
    {
        hkSimdFloat32 maxImpulseThreshold;
        hkSimdFloat32 maxImpulseToAppply;
        float sumUnclipped;
        float sumClipped;
        unsigned int wasClipped;
        bool hasModifier;
        bool enableSticky;
    };

    struct SolveStateHdr
    {
        float frictionFraction;
        float firstNormalImpulse;
    };

    struct ConvergeState
    {
        hkSimdFloat32 maxDv;
    };

    struct Stats;

    template <int, int, int, int, int, int>
    void solveContactNormals(hknpCsUint8Reader& reader, const hknpStreamContactJacobian* jh,
        VelocityAccumulator& accum, ImpulseClipper& clipper, SolveStateHdr* state,
        ConvergeState& converge, Stats& stats);

    // src: PC_PDB_2019 0x1416ccf60
    template <>
    void solveContactNormals<1, 0, 0, 1, 0, 1>(hknpCsUint8Reader&,
        const hknpStreamContactJacobian* jh, VelocityAccumulator& accum,
        ImpulseClipper& clipper, SolveStateHdr* state, ConvergeState& converge, Stats&)
    {
        int pi = 0;
        // The angular Jacobians follow the contact header.
        const JacAngular* point = reinterpret_cast<const JacAngular*>(jh + 1);
        if (jh->m_numPoints > 0)
        do
        {
            hkVector4f angularA;
            angularA.setMul(point->m_angular[0], accum.uiUnknown00);
            hkVector4f linear;
            linear.setSub(accum.uiUnknown20, accum.uiUnknown30);
            linear.mul(jh->m_normal);
            hkVector4f angularB;
            angularB.setMul(point->m_angular[1], accum.uiUnknown10);
            hkVector4f projected;
            projected.setAdd(angularA, angularB);
            projected.add(linear);
            const hkSimdFloat32 dv = point->m_angular[1].getComponent<3>() - projected.horizontalAdd<3>();
            converge.maxDv.setMax(converge.maxDv, dv);

            // The normal impulses are contiguous starting at firstNormalImpulse.
            float& normalImpulse = (&state->firstNormalImpulse)[pi];
            hkSimdFloat32 impulse;
            impulse.load<1>(&normalImpulse);
            hkSimdFloat32 activity;
            activity.setMax(impulse, dv);

            hkSimdFloat32 zero;
            zero.setZero();
            if (activity.isGreater(zero))
            {
                hkSimdFloat32 impulseApplied = point->m_angular[0].getComponent<3>() * dv;
                hkSimdFloat32 minimum;  // Q14: assign separately in both branches to keep the minimum in a SIMD register.
                if (clipper.enableSticky)
                    minimum.setSub(zero, impulse);
                else
                    minimum.setZero();
                impulseApplied.setMax(minimum, impulseApplied);
                impulse = impulse + impulseApplied;
                impulse.store<1>(&normalImpulse);

                hkVector4f impB = accum.m_invMassB;
                impB.mul(impulseApplied);
                hkVector4f impA = accum.m_invMassA;
                impA.mul(impulseApplied);
                accum.uiUnknown20.addMul(jh->m_normal, impA.getW());
                accum.uiUnknown30.subMul(jh->m_normal, impB.getW());
                impA.mul(point->m_angular[0]);
                accum.uiUnknown00.add(impA);
                hkVector4f& impBRef = impB;
                impBRef.mul(point->m_angular[1]);
                accum.uiUnknown10.setAdd(accum.uiUnknown10, impBRef);
                accum.m_iterSumImpulses.add(impulseApplied);
            }
            ++pi;
            ++point;
        } while (pi < jh->m_numPoints);
    }
}
}   // namespace f4m_1416ccf60
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
