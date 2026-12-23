// src/f4staging/f4blk_141f70000_b_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141f7b310
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141f7b310 {
#define HK_DISABLE_MATH_CONSTRUCTORS

// src: PC_PDB_2019 0x141f7b310
class hclSimClothData
{
public:
    struct ParticleData
    {
        float m_mass;
        float m_invMass;
        float m_radius;
        float m_friction;
    };
};

// src: PC_PDB_2019 0x141f7b310
class hclBendStiffnessConstraintSet
{
public:
    // src: Reasoned from the four weighted positions and the per-link stiffness.
    struct Link
    {
        float m_weightA;
        float m_weightB;
        float m_weightC;
        float m_weightD;
        float m_stiffness;
        float m_restCurvature;
        hkUint16 m_particleA;
        hkUint16 m_particleB;
        hkUint16 m_particleC;
        hkUint16 m_particleD;
    };
};

// src: PC_PDB_2019 0x141f7b310
void solveBendStiffnessBatch(int batchSize, hkVector4f* positions,
                             hclSimClothData::ParticleData const* datas, void const* linkData,
                             hkSimdFloat32 const& constraintStiffness)
{
    typedef hclBendStiffnessConstraintSet::Link BendStiffnessLink;
    const BendStiffnessLink* links = static_cast<const BendStiffnessLink*>(linkData);
    for (int i = 0; i < batchSize; ++i)
    {
        const BendStiffnessLink& link = links[i];
        // Q14: Keep the particle and weight calculations in this order.
        const int a = link.m_particleA;
        const int b = link.m_particleB;
        const int c = link.m_particleC;
        const int d = link.m_particleD;

        hkVector4f* __restrict positionA = &positions[a];
        hkVector4f* __restrict positionB = &positions[b];
        hkVector4f* __restrict positionC = &positions[c];
        hkVector4f* __restrict positionD = &positions[d];

        const hkSimdFloat32 weightA = hkSimdFloat32::convert(_mm_set1_ps(link.m_weightA));
        const hkSimdFloat32 weightB = hkSimdFloat32::convert(_mm_set1_ps(link.m_weightB));
        const hkSimdFloat32 weightC = hkSimdFloat32::convert(_mm_set1_ps(link.m_weightC));
        const hkSimdFloat32 weightD = hkSimdFloat32::convert(_mm_set1_ps(link.m_weightD));

        hkVector4f bend;
        bend.setMul(*positionA, weightA);
        bend.addMul(*positionB, weightB);
        bend.addMul(*positionC, weightC);
        bend.addMul(*positionD, weightD);

        hkSimdFloat32 stiffness;
        stiffness.m_real = _mm_set1_ps(link.m_stiffness);
        stiffness.mul(constraintStiffness);

        const hkSimdFloat32 scaleA = weightA * stiffness;
        const hkSimdFloat32 scaleB = weightB * stiffness;
        const hkSimdFloat32 scaleC = weightC * stiffness;
        const hkSimdFloat32 scaleD = weightD * stiffness;

        positionA->addMul(bend, hkSimdFloat32::convert(_mm_set1_ps(datas[a].m_invMass)) * scaleA);
        positionB->addMul(bend, hkSimdFloat32::convert(_mm_set1_ps(datas[b].m_invMass)) * scaleB);
        positionC->addMul(bend, hkSimdFloat32::convert(_mm_set1_ps(datas[c].m_invMass)) * scaleC);
        positionD->addMul(bend, hkSimdFloat32::convert(_mm_set1_ps(datas[d].m_invMass)) * scaleD);
    }
}
}   // namespace f4m_141f7b310
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141f7ba20
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141f7ba20 {
#define HK_DISABLE_MATH_CONSTRUCTORS

extern unsigned long DAT_145b02f18;
extern const char DAT_142c630d0[];
struct hkMonitorStream {
    struct Command {
        const char *m_commandAndMonitor;
    };
    struct TimerCommand : Command {
        unsigned m_time0, m_time1;
    };
    char *m_start;
    char *m_end;
    char *m_capacity;
    char *m_capacityMinus16;
    void timer(const char *name) {
        TimerCommand *entry = reinterpret_cast<TimerCommand *>(m_end);
        if (m_end < m_capacityMinus16) {
            entry->m_commandAndMonitor = name;
            entry->m_time0 = static_cast<unsigned>(__rdtsc());
            m_end = reinterpret_cast<char *>(entry + 1);
        }
    }
    static hkMonitorStream &getInstance() {
        return *static_cast<hkMonitorStream *>(TlsGetValue(DAT_145b02f18));
    }
};

class hclConstraintSet : public hkReferencedObject {
    hkStringPtr m_name;
    unsigned m_type;
};

template <class Batch>
struct hclMxBatchReaderCpu {
    const Batch *m_currentBatch;
    const Batch &next() {
        hkMath::forcePrefetch<sizeof(Batch)>(m_currentBatch + 1);
        return *m_currentBatch++;
    }
};

class hclBendStiffnessConstraintSetMx : public hclConstraintSet {
public:
    struct Batch {
        float m_weightsA[16], m_weightsB[16], m_weightsC[16], m_weightsD[16];
        float m_bendStiffnesses[16];
        float m_restCurvatures[16];
        float m_invMassesA[16], m_invMassesB[16], m_invMassesC[16], m_invMassesD[16];
        hkUint16 m_particlesA[16], m_particlesB[16], m_particlesC[16], m_particlesD[16];
    };

private:
    hkArray<Batch> m_batches;

    template <class Reader>
    void _solveBatches(hkVector4f *positions, const hkSimdFloat32 &constraintStiffness) const;
};

static __forceinline hkVector4f readFour(const float* data) {
    hkVector4f packed;
    packed.load<4>(data);
    return packed;
}

// src: PC_PDB_2019 0x141f7ba20
template <class Reader>
void hclBendStiffnessConstraintSetMx::_solveBatches(
    hkVector4f *positions, const hkSimdFloat32 &constraintStiffness) const {
    Reader reader = { m_batches.begin() };
    unsigned count = m_batches.getSize();
    hkMonitorStream &monitor = hkMonitorStream::getInstance();
    monitor.timer("TtBatched Bend Stiffness");

    for (unsigned block = 0; block < count; ++block) {
        const Batch &batch = reader.next();
        for (unsigned group = 0; group < 4; ++group) {
            const unsigned i = group * 4;
            hkVector4f weightA, weightB, weightC, weightD;
            hkMxRealf<4> wA, wB, wC, wD;
            hkVector4f stiffness, factorA, factorB, factorC, factorD;
            hkMxVectorf<4> a, b, c, d, bend;
            hkMxRealf<4> scaleA, scaleB, scaleC, scaleD;

            weightA = readFour(batch.m_weightsA + i);
            weightB = readFour(batch.m_weightsB + i);
            weightC = readFour(batch.m_weightsC + i);
            weightD = readFour(batch.m_weightsD + i);

            wA.setBroadcast(weightA);
            wB.setBroadcast(weightB);
            wC.setBroadcast(weightC);
            wD.setBroadcast(weightD);

            factorA = readFour(batch.m_invMassesA + i);
            factorA.mul(weightA);
            factorB = readFour(batch.m_invMassesB + i);
            factorB.mul(weightB);
            factorC = readFour(batch.m_invMassesC + i);
            factorC.mul(weightC);
            factorD = readFour(batch.m_invMassesD + i);
            factorD.mul(weightD);

            const hkSimdFloat32 strength = constraintStiffness;
            hkVector4f magnitude;
            magnitude.setAll(strength);
            stiffness.setMul(readFour(batch.m_bendStiffnesses + i), magnitude);

            factorA.mul(stiffness);
            factorB.mul(stiffness);
            factorC.mul(stiffness);
            factorD.mul(stiffness);

            a.gather<16>(positions, batch.m_particlesA + i);
            b.gather<16>(positions, batch.m_particlesB + i);
            c.gather<16>(positions, batch.m_particlesC + i);
            d.gather<16>(positions, batch.m_particlesD + i);

            bend.setMul(wA, a);
            bend.addMul(wB, b);
            bend.addMul(wC, c);
            bend.addMul(wD, d);

            scaleA.setBroadcast(factorA);
            scaleB.setBroadcast(factorB);
            scaleC.setBroadcast(factorC);
            scaleD.setBroadcast(factorD);

            a.addMul(scaleA, bend);
            b.addMul(scaleB, bend);
            c.addMul(scaleC, bend);
            d.addMul(scaleD, bend);

            a.scatter<16>(positions, batch.m_particlesA + i);
            b.scatter<16>(positions, batch.m_particlesB + i);
            c.scatter<16>(positions, batch.m_particlesC + i);
            d.scatter<16>(positions, batch.m_particlesD + i);
        }
    }
    monitor.timer(DAT_142c630d0);
}

template void hclBendStiffnessConstraintSetMx::_solveBatches<hclMxBatchReaderCpu<hclBendStiffnessConstraintSetMx::Batch> >(
    hkVector4f *, const hkSimdFloat32 &) const;
}   // namespace f4m_141f7ba20
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
