// src/f4staging/f4blk_141f70000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141f79da0
namespace f4m_141f79da0 {
// MATCH


extern unsigned long DAT_145b02f18;

class hkMonitorStream
{
public:
    struct TimerCommand
    {
        void setTime() { m_time0 = (hkUint32)__rdtsc(); }

        const char* m_commandAndMonitor;
        hkUint32 m_time0;
        hkUint32 m_time1;
    };

    static hkMonitorStream* getInstancePtr() { return (hkMonitorStream*)TlsGetValue(DAT_145b02f18); }
    hkBool32 memoryAvailable() const { return m_end < m_capacityMinus16; }
    char* getEnd() const { return m_end; }
    void setEnd(char* end) { m_end = end; }

    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinus16;
};

template <typename T>
class hkLocalBuffer
{
public:
    hkLocalBuffer(int n) : m_p(hkAllocateStack<T>(n)), m_size(n) {}
    ~hkLocalBuffer() { hkDeallocateStack<T>(m_p, m_size); }
    T& operator[](int i) { return m_p[i]; }
    T* begin() { return m_p; }

    T* m_p;
    int m_size;
};

class hclConstraintSet : public hkReferencedObject
{
public:
    hkStringPtr m_name;
    hkUint32 m_constraintId;
    int m_type;
};

template <typename BATCH>
class hclMxBatchReaderCpu
{
public:
    hclMxBatchReaderCpu(const BATCH* batches) : m_batch(batches) {}

    const BATCH& getNextBatch()
    {
        hkMath::forcePrefetch<256>(m_batch + 1);
        return *m_batch++;
    }

    const BATCH* m_batch;
};

class hclBendLinkConstraintSetMx : public hclConstraintSet
{
public:
    struct Batch
    {
        hkReal m_bendMinLengths[16];
        hkReal m_stretchMaxLengths[16];
        hkReal m_stretchStiffnesses[16];
        hkReal m_bendStiffnesses[16];
        hkReal m_invMassesA[16];
        hkReal m_invMassesB[16];
        hkUint16 m_particlesA[16];
        hkUint16 m_particlesB[16];
    };

    struct Single
    {
        hkReal m_bendMinLength;
        hkReal m_stretchMaxLength;
        hkReal m_stretchStiffness;
        hkReal m_bendStiffness;
        hkReal m_invMassA;
        hkReal m_invMassB;
        hkUint16 m_particleA;
        hkUint16 m_particleB;
    };

    hkArray<Batch, hkContainerHeapAllocator> m_batches;
    hkArray<Single, hkContainerHeapAllocator> m_singles;

private:
    template <typename BatchReader>
    void _solveBatches(hkVector4f* positions, const hkSimdFloat32& constraintStiffness) const;
};

// src: PC_PDB_2019 0x141f79da0
template <>
void hclBendLinkConstraintSetMx::_solveBatches<hclMxBatchReaderCpu<hclBendLinkConstraintSetMx::Batch> >(hkVector4f* positions, const hkSimdFloat32& constraintStiffness) const
{
    hclMxBatchReaderCpu<Batch> batchReader(m_batches.begin());
    hkVector4f zero; zero.setZero();
    // A dead float leaf sets c2's per-function float flag (FUNC+0xe4 & 0x80), which turns off
    // NColMdAdjustPriority's hoist of the top int global: the loop-1 index pointer is then coloured
    // after the index temporaries and lands in r10 as in the game.
    hkReal unusedFloat = 0.0f; (void)unusedFloat;
    const hkUint32 numBatches = m_batches.getSize();

    hkMonitorStream* mStream = hkMonitorStream::getInstancePtr();
    if (mStream->memoryAvailable())
    {
        hkMonitorStream::TimerCommand* h = (hkMonitorStream::TimerCommand*)mStream->getEnd();
        h->m_commandAndMonitor = "TtBatched Bend Links";
        h->setTime();
        mStream->setEnd(reinterpret_cast<char*>(h + 1));
    }
    {

    hkLocalBuffer<hkVector4f> invLengths(16);
    hkLocalBuffer<hkVector4f> lengthsSquared(16);

    for (hkUint32 b = 0; b < numBatches; b++)
    {
        const Batch& batch = batchReader.getNextBatch();

        for (int i = 0; i < 4; i++)
        {
            hkMxVectorf<4> particlesA; particlesA.gather<sizeof(hkVector4f)>(positions, &batch.m_particlesA[i * 4]);
            hkMxVectorf<4> particlesB; particlesB.gather<sizeof(hkVector4f)>(positions, &batch.m_particlesB[i * 4]);
            hkMxVectorf<4> delta; delta.setSub(particlesB, particlesA);
            hkMxRealf<4> lengthSquared; lengthSquared.setDot<3>(delta, delta);
            lengthSquared.storePacked(lengthsSquared[i]);
        }

        {
            hkMxVectorf<4> lengthSquared; lengthSquared.load<4>(reinterpret_cast<const hkReal*>(lengthsSquared.begin()));
            hkMxVectorf<4> invLength; invLength.setSqrtInverse<HK_ACC_23_BIT, HK_SQRT_SET_ZERO>(lengthSquared);
            invLength.store(reinterpret_cast<hkReal*>(invLengths.begin()));
        }

        for (hkUint32 i = 0; i < 4; i++)
        {
            hkMxVectorf<4> particlesA; particlesA.gather<sizeof(hkVector4f)>(positions, &batch.m_particlesA[i * 4]);
            hkMxVectorf<4> particlesB; particlesB.gather<sizeof(hkVector4f)>(positions, &batch.m_particlesB[i * 4]);
            hkMxVectorf<4> delta; delta.setSub(particlesB, particlesA);
            delta.mul(hkMxRealf<4>(invLengths[i]));

            hkVector4f invMassA; invMassA.load<4>(&batch.m_invMassesA[i * 4]);
            hkVector4f invMassB; invMassB.load<4>(&batch.m_invMassesB[i * 4]);

            hkVector4f length; length.setMul(lengthsSquared[i], invLengths[i]);
            hkVector4f bendMinLength; bendMinLength.load<4>(&batch.m_bendMinLengths[i * 4]);
            hkVector4f bend; bend.setSub(bendMinLength, length);
            bend.setMax(zero, bend);
            hkVector4f bendStiffness; bendStiffness.load<4>(&batch.m_bendStiffnesses[i * 4]);
            bend.mul(bendStiffness);
            hkVector4f stretchMaxLength; stretchMaxLength.load<4>(&batch.m_stretchMaxLengths[i * 4]);
            hkVector4f stretch; stretch.setSub(length, stretchMaxLength);
            stretch.setMax(zero, stretch);
            hkVector4f stretchStiffness; stretchStiffness.load<4>(&batch.m_stretchStiffnesses[i * 4]);
            stretch.mul(stretchStiffness);
            hkVector4f correction; correction.setSub(stretch, bend);
            correction.mul(constraintStiffness);
            delta.mul(hkMxRealf<4>(correction));

            hkMxVectorf<4> deltaA = delta;
            deltaA.mul(hkMxRealf<4>(invMassA));
            delta.mul(hkMxRealf<4>(invMassB));
            particlesA.add(deltaA);
            particlesB.sub(delta);
            particlesA.scatter<sizeof(hkVector4f)>(positions, &batch.m_particlesA[i * 4]);
            particlesB.scatter<sizeof(hkVector4f)>(positions, &batch.m_particlesB[i * 4]);
        }
    }
    }

    if (mStream->memoryAvailable())
    {
        hkMonitorStream::TimerCommand* h = (hkMonitorStream::TimerCommand*)mStream->getEnd();
        h->m_commandAndMonitor = "Et";
        h->setTime();
        mStream->setEnd(reinterpret_cast<char*>(h + 1));
    }
}
}   // namespace f4m_141f79da0
