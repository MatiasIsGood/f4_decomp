// src/f4staging/f4blk_1416c0000_d_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1416cd1c0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1416cd1c0 {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hknpBodyId
{
    hkUint32 m_serialAndIndex;
};

struct hknpManifoldCollisionCache;
struct hknpSolverVelocity;

struct hknpStreamContactJacobian
{
    hkUint8 m_type;
    hkUint8 m_flags;
    hkUint8 m_numPoints;
    hkUint8 m_frictionType;
    hkUint8 m_modTypes;
    hkUint8 m_manifoldType;
    hkUint8 m_clipImpulseFraction;
    hkUint8 m_padding0;
    hknpBodyId m_bodyA;
    hknpBodyId m_bodyB;
    hkUint32 m_solverVelIdA;
    hkUint32 m_solverVelIdB;
    hkReal m_clipMaxImpulse;
    hkUint32 m_padding1;
    hkVector4f m_normal;
    hkPackedUnitVector<3> m_contactPlaneNormal;
    hkUint16 m_padding2;
    hknpManifoldCollisionCache* m_manifoldCache;
};

class hknpCsUint8Reader;

namespace StreamContactSolver
{
    struct JacAngular
    {
        hkVector4f m_angular[2];

        hkSimdFloat32 getEffMass() const { return m_angular[0].getW(); }
        hkSimdFloat32 getRhs() const { return m_angular[1].getW(); }
    };

    struct PairVelocities
    {
        hkVector4f m_angVelA;
        hkVector4f m_angVelB;
        hkVector4f m_linVelA;
        hkVector4f m_linVelB;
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

        void clipBelow(const hkSimdFloat32& prevImpulse, hkSimdFloat32& impulse) const
        {
            hkSimdFloat32 minImpulse;
            minImpulse.setZero();
            if (enableSticky)
            {
                minImpulse.sub(prevImpulse);
            }
            impulse.setMax(minImpulse, impulse);
        }

        void clipAbove(hkSimdFloat32& impulse)
        {
            wasClipped |= impulse.isGreater(maxImpulseThreshold);
            hkSimdFloat32 sc;
            sc.load<1>(&sumClipped);
            hkSimdFloat32 suc;
            suc.load<1>(&sumUnclipped);
            suc.add(impulse);
            hkVector4fComparison over = maxImpulseThreshold.less(impulse);
            impulse.setSelect(over, maxImpulseToAppply, impulse);
            sc.add(impulse);
            suc.store<1>(&sumUnclipped);
            sc.store<1>(&sumClipped);
        }

        template <int CLIP_ABOVE>
        void clip(const hkSimdFloat32& prevImpulse, hkSimdFloat32& impulse)
        {
            clipBelow(prevImpulse, impulse);
            if (CLIP_ABOVE)
            {
                clipAbove(impulse);
            }
        }
    };

    struct SolveStateHdr
    {
        float frictionFraction;
        float firstNormalImpulse;

        float* normalImpulse(int pi) { return &firstNormalImpulse + pi; }
    };

    struct ConvergeState
    {
        hkSimdFloat32 maxDv;

        void update(const hkSimdFloat32& dv) { maxDv.setMax(maxDv, dv); }
        void reset(hkSimdFloat32Parameter z) { maxDv = z; }
    };

    struct Stats
    {
        hkUint32 m_pad;
    };

    template <int SINGLE_BODY>
    inline hkSimdFloat32 calcNormalVelDiff(const hkVector4f& normal, const JacAngular* aj, const hkVector4f& linVelA, const hkVector4f& angVelA, const hkVector4f& linVelB, const hkVector4f& angVelB)
    {
        hkVector4f a;
        a.setMul(angVelA, aj->m_angular[0]);
        hkVector4f c;
        if (SINGLE_BODY)
        {
            c.setMul(linVelA, normal);
        }
        else
        {
            hkVector4f b;
            b.setMul(angVelB, aj->m_angular[1]);
            c.setSub(linVelA, linVelB);
            c.mul(normal);
            a.add(b);
        }
        a.add(c);
        return a.horizontalAdd<3>();
    }

    template <int SINGLE_BODY>
    inline hkSimdFloat32 calcNormalVelDiff(const hknpStreamContactJacobian* jh, const JacAngular* aj, VelocityAccumulator& accum)
    {
        return aj->getRhs() - calcNormalVelDiff<SINGLE_BODY>(jh->m_normal, aj, accum.m_linVelA, accum.m_angVelA, accum.m_linVelB, accum.m_angVelB);
    }

    template <int SINGLE_BODY>
    inline void applyImpulseBroadscast(const hkSimdFloat32& impulse, const hkVector4f& linear, const hkVector4f& angJacA, const hkVector4f& angJacB, VelocityAccumulator& accum)
    {
        hkVector4f impA;
        hkVector4f impB;
        impB.setMul(accum.m_invMassB, impulse);
        impA.setMul(accum.m_invMassA, impulse);
        if (SINGLE_BODY)
        {
            accum.m_linVelA.addMul(impA.getComponent<3>(), linear);
            accum.m_angVelA.addMul(impA, angJacA);
        }
        else
        {
            accum.m_linVelA.addMul(impA.getComponent<3>(), linear);
            accum.m_linVelB.subMul(impB.getComponent<3>(), linear);
            impB.mul(angJacB);
            accum.m_angVelA.addMul(impA, angJacA);
            impB.add(accum.m_angVelB);
            accum.m_angVelB = impB;
        }
        accum.m_iterSumImpulses.add(impulse);
    }

    template <int CLIP_ABOVE>
    inline void clipAndStoreImpulse(ImpulseClipper& clipper, hkSimdFloat32& impulse, float* prevImpulseMem)
    {
        hkSimdFloat32 prevImpulse;
        prevImpulse.load<1>(prevImpulseMem);
        clipper.clip<CLIP_ABOVE>(prevImpulse, impulse);
        hkSimdFloat32 impulseApplied;
        impulseApplied.setAdd(prevImpulse, impulse);
        impulseApplied.store<1>(prevImpulseMem);
    }

    template <int BODY_A_ONLY, int NORMAL_MODE, int CLIP_ABOVE, int UPDATE_CONVERGE>
    __forceinline void solveNormal(const hknpStreamContactJacobian* header, const JacAngular* aj, int pi, VelocityAccumulator& accum, ImpulseClipper& clipper, SolveStateHdr* state, ConvergeState& converge, Stats& stats)
    {
        (void)stats;
        hkSimdFloat32 dv = calcNormalVelDiff<BODY_A_ONLY>(header, aj, accum);
        if (UPDATE_CONVERGE)
        {
            converge.update(dv);
        }
        hkSimdFloat32 impulse;
        impulse.load<1>(state->normalImpulse(pi));
        hkSimdFloat32 checkdv;
        checkdv.setMax(impulse, dv);
        if (!checkdv.isLessEqualZero())
        {
            impulse = aj->getEffMass() * dv;
            clipAndStoreImpulse<CLIP_ABOVE>(clipper, impulse, state->normalImpulse(pi));
            applyImpulseBroadscast<BODY_A_ONLY>(impulse, header->m_normal, aj->m_angular[0], aj->m_angular[1], accum);
        }
    }

    template <int A, int B, int C, int D, int E>
    void solveContactNormalsConverge(hknpCsUint8Reader& reader, const hknpStreamContactJacobian* jh, VelocityAccumulator& accum, ImpulseClipper& clipper, SolveStateHdr* state, ConvergeState& converge, Stats& stats);

    // src: PC_PDB_2019 0x1416cd1c0
    template <>
    void solveContactNormalsConverge<1, 1, 0, 1, 1>(hknpCsUint8Reader& reader, const hknpStreamContactJacobian* jh, VelocityAccumulator& accum, ImpulseClipper& clipper, SolveStateHdr* state, ConvergeState& converge, Stats& stats)
    {
        hkSimdFloat32 z;
        z.setZero();
        converge.reset(z);
        int iter = 0;
        do
        {
            const JacAngular* aj = reinterpret_cast<const JacAngular*>(jh + 1);
            for (int pi = 0; pi < jh->m_numPoints; pi++, aj++)
            {
                solveNormal<1, 0, 1, 1>(jh, aj, pi, accum, clipper, state, converge, stats);
            }
        }
        while (++iter < 16 && converge.maxDv >= hkSimdFloat32::getConstant<HK_QUADREAL_1>());
    }
}
}   // namespace f4m_1416cd1c0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1416cd480
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1416cd480 {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hknpBodyIdBaseDiscriminant;
struct hknpManifoldCollisionCache;
struct hknpSolverVelocity;

struct hknpBodyId : public hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>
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

class hknpCsUint8Reader;

namespace StreamContactSolver
{

    struct JacAngular
    {
        hkVector4f m_angular[2];

        hkSimdFloat32 getEffMass() const { return m_angular[0].getW(); }
        hkSimdFloat32 getRhs() const { return m_angular[1].getW(); }
    };

    struct PairVelocities
    {
        hkVector4f m_angVelA;
        hkVector4f m_angVelB;
        hkVector4f m_linVelA;
        hkVector4f m_linVelB;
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

        void clipBelow(const hkSimdFloat32& prevImpulse, hkSimdFloat32& impulse) const
        {
            hkSimdFloat32 minImpulse;
            minImpulse.setZero();
            if (enableSticky)
            {
                minImpulse.sub(prevImpulse);
            }
            impulse.setMax(minImpulse, impulse);
        }

        void clipAbove(hkSimdFloat32& impulse)
        {
            wasClipped |= impulse.isGreater(maxImpulseThreshold);
            hkSimdFloat32 sc;
            sc.load<1>(&sumClipped);
            hkSimdFloat32 suc;
            suc.load<1>(&sumUnclipped);
            suc.add(impulse);
            hkVector4fComparison over = maxImpulseThreshold.less(impulse);
            impulse.setSelect(over, maxImpulseToAppply, impulse);
            sc.add(impulse);
            suc.store<1>(&sumUnclipped);
            sc.store<1>(&sumClipped);
        }

        template <int CLIP_ABOVE>
        void clip(const hkSimdFloat32& prevImpulse, hkSimdFloat32& impulse)
        {
            clipBelow(prevImpulse, impulse);
            if (CLIP_ABOVE)
            {
                clipAbove(impulse);
            }
        }
    };

    struct SolveStateHdr
    {
        float frictionFraction;
        float firstNormalImpulse;

        float* normalImpulse(int pi) { return &firstNormalImpulse + pi; }
    };

    struct ConvergeState
    {
        hkSimdFloat32 maxDv;

        void reset() { maxDv.setZero(); }
        void update(const hkSimdFloat32& dv) { maxDv.setMax(maxDv, dv); }
    };

    struct Stats
    {
        int iter;
        unsigned int id;
        unsigned int solveJacCallCount;
        unsigned int manifoldCount;
        unsigned int contactPointCount;
        unsigned int contactPairPointCount;
        unsigned int solveSingleNoEarlyOutCount;
        unsigned int contiguousManifoldCount;
        unsigned int staticManifoldCount;
        unsigned int staticContactPointCount;
    };

    template <int FIRST_MODE, int BODY_A_ONLY, int NORMAL_MODE, int CLIP_ABOVE, int UPDATE_CONVERGE>
    void solveContactNormalsConverge(hknpCsUint8Reader& reader, const hknpStreamContactJacobian* header, VelocityAccumulator& accum, ImpulseClipper& clipper, SolveStateHdr* state, ConvergeState& converge, Stats& stats);

    // src: PC_PDB_2019 0x1416cd480
    template <>
    void solveContactNormalsConverge<1, 0, 0, 1, 1>(hknpCsUint8Reader& reader, const hknpStreamContactJacobian* header, VelocityAccumulator& accum, ImpulseClipper& clipper, SolveStateHdr* state, ConvergeState& converge, Stats& stats)
    {
        hkSimdFloat32& running = accum.m_iterSumImpulses; // Q14: Bind the running impulse total before the convergence loop.
        converge.reset();
        int z = 0;
        do
        {
            const JacAngular* aj = reinterpret_cast<const JacAngular*>(header + 1);
            for (int pi = 0; pi < header->m_numPoints; ++pi, ++aj)
            {
                hkVector4f angSum;
                angSum.setMul(aj->m_angular[1], accum.m_angVelB);
                angSum.addMul(accum.m_angVelA, aj->m_angular[0]);
                hkVector4f lin;
                lin.setSub(accum.m_linVelA, accum.m_linVelB);
                lin.mul(header->m_normal);
                angSum.add(lin);
                hkSimdFloat32 dv = aj->getRhs() - angSum.horizontalAdd<3>();
                converge.update(dv);
                hkSimdFloat32 impulse;
                impulse.load<1>(state->normalImpulse(pi));
                hkSimdFloat32 checkdv;
                checkdv.setMax(impulse, dv);
                if (!checkdv.isLessEqualZero())
                {
                    hkSimdFloat32 imp = aj->getEffMass() * dv;
                    hkSimdFloat32 minImpulse;
                    minImpulse.setZero();
                    if (clipper.enableSticky)
                    {
                        minImpulse.sub(impulse);
                    }
                    imp.setMax(minImpulse, imp);
                    clipper.wasClipped |= imp.isGreater(clipper.maxImpulseThreshold);
                    hkSimdFloat32 sc;
                    sc.load<1>(&clipper.sumClipped);
                    hkSimdFloat32 suc;
                    suc.load<1>(&clipper.sumUnclipped);
                    suc.add(imp);
                    hkVector4fComparison over = clipper.maxImpulseThreshold.less(imp);
                    imp.setSelect(over, clipper.maxImpulseToAppply, imp);
                    sc.add(imp);
                    suc.store<1>(&clipper.sumUnclipped);
                    sc.store<1>(&clipper.sumClipped);
                    hkSimdFloat32 impulseApplied;
                    impulseApplied.setAdd(impulse, imp);
                    impulseApplied.store<1>(state->normalImpulse(pi));
                    hkVector4f impA;
                    impA.setMul(accum.m_invMassA, imp);
                    hkVector4f impB;
                    impB.setMul(accum.m_invMassB, imp);
                    accum.m_linVelA.addMul(impA.getComponent<3>(), header->m_normal);
                    accum.m_linVelB.subMul(impB.getComponent<3>(), header->m_normal);
                    accum.m_angVelA.addMul(impA, aj->m_angular[0]);
                    accum.m_angVelB.addMul(aj->m_angular[1], impB);
                    running = imp + running;
                }
            }
            ++z;
        } while (z < 16 && converge.maxDv >= hkSimdFloat32::getConstant<HK_QUADREAL_1>());
    }
}
}   // namespace f4m_1416cd480
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
