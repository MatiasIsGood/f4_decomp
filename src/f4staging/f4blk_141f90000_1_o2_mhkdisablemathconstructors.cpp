// src/f4staging/f4blk_141f90000_1_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141f91b00
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141f91b00 {
#define HK_DISABLE_MATH_CONSTRUCTORS

// src: PC_PDB_2019 hclMxBatchReaderCpu (size 8: only m_currentBatch)
template <class BATCH>
struct hclMxBatchReaderCpu
{
    hclMxBatchReaderCpu(const BATCH* batches) : m_currentBatch(batches) {}
    const BATCH* next()
    {
        hkMath::forcePrefetch<256>(m_currentBatch + 1);
        return m_currentBatch++;
    }

    const BATCH* m_currentBatch;
};

// src: PC_PDB_2019 (hclVolumeConstraintMx: hclConstraintSet base 0x20 bytes, m_frameBatchDatas at +0x20)
class hclVolumeConstraintMx
{
public:
    struct FrameBatchData
    {
        hkVector4f m_frameVector[16];
        hkUint16 m_particleIndex[16];
        hkVector4f m_weight[4];
    };

protected:
    template <class BATCHREADER>
    void _calculateBatchesFramePosition(hkTransformf& instanceTransform, const hkVector4f* positionsIn) const;

public:
    unsigned char m_constraintSet[0x20];
    hkArray<FrameBatchData> m_frameBatchDatas;
};

// src: PC_PDB_2019 0x141f91b00
template <class BATCHREADER>
void hclVolumeConstraintMx::_calculateBatchesFramePosition(hkTransformf& instanceTransform, const hkVector4f* positionsIn) const
{
    hkMxVector<4> sum;
    sum.setZero();
    const hkUint32 numBatches = m_frameBatchDatas.getSize();
    if (numBatches != 0)
    {
        BATCHREADER reader(m_frameBatchDatas.begin());
        for (hkUint32 b = 0; b < numBatches; ++b)
        {
            const FrameBatchData& batch = *reader.next();
            const hkUint16* particleIndices = batch.m_particleIndex;
            const hkVector4f* batchWeights = batch.m_weight;
            for (int i = 0; i < 4; ++i)
            {
                hkMxVector<4> positions;
                positions.gather<sizeof(hkVector4f)>(positionsIn, &particleIndices[i * 4]);
                hkMxReal<4> weights;
                weights.setBroadcast(batchWeights[i]);
                sum.addMul(weights, positions);
            }
        }
        hkVector4f s01; s01.setAdd(sum.getVector<0>(), sum.getVector<1>());
        hkVector4f s23; s23.setAdd(sum.getVector<2>(), sum.getVector<3>());
        hkVector4f result; result.setAdd(s01, s23);
        instanceTransform.setTranslation(result);
    }
    else
    {
        hkVector4f zero;
        zero.setZero();
        instanceTransform.setTranslation(zero);
    }
}

template void hclVolumeConstraintMx::_calculateBatchesFramePosition<hclMxBatchReaderCpu<hclVolumeConstraintMx::FrameBatchData> >(hkTransformf&, const hkVector4f*) const;
}   // namespace f4m_141f91b00
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141f91c30
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141f91c30 {
#define HK_DISABLE_MATH_CONSTRUCTORS

// src: PC_PDB_2019 hclConstraintSet
// The enum's values are not needed for this existing-object operation.
enum hclConstraintSetType;
class hclConstraintSet : public hkReferencedObject
{
public:
    hkStringPtr m_name;
    hkEnum<hclConstraintSetType, hkUint32> m_type;
};

// src: PC_PDB_2019 hclMxBatchReaderCpu<hclVolumeConstraintMx::FrameBatchData>
template<class Batch> struct hclMxBatchReaderCpu
{
    const Batch* m_currentBatch;
};

// src: PC_PDB_2019 hclVolumeConstraintMx
class hclVolumeConstraintMx : public hclConstraintSet
{
public:
    // src: PC_PDB_2019 hclVolumeConstraintMx::FrameBatchData
    struct FrameBatchData
    {
        hkVector4f m_frameVector[16];
        hkUint16 m_particleIndex[16];
        hkReal m_weight[16];
    };
    struct FrameSingleData;
    struct ApplyBatchData;
    struct ApplySingleData;

    hkArray<FrameBatchData, hkContainerHeapAllocator> m_frameBatchDatas;
    hkArray<FrameSingleData, hkContainerHeapAllocator> m_frameSingleDatas;
    hkArray<ApplyBatchData, hkContainerHeapAllocator> m_applyBatchDatas;
    hkArray<ApplySingleData, hkContainerHeapAllocator> m_applySingleDatas;

protected:
    template<class Reader>
    void _calculateBatchesOptimalRigidTransform(const hkTransformf& instanceTransform,
        hkMatrix3f& rigidTransform, const hkVector4f* positionsIn) const;
};

// Add this batch's contribution to the output matrix.
void FUN_14169cdf0(hkMatrix3f* destination, const hkMatrix3f* contribution);

// src: PC_PDB_2019 0x141f91c30
template<>
void hclVolumeConstraintMx::_calculateBatchesOptimalRigidTransform<
    hclMxBatchReaderCpu<hclVolumeConstraintMx::FrameBatchData> >(
    const hkTransformf& instanceTransform, hkMatrix3f& rigidTransform,
    const hkVector4f* positionsIn) const
{
    hkVector4f columns[3];
    columns[0].setConstant<HK_QUADREAL_EPS>();
    columns[1].setConstant<HK_QUADREAL_EPS>();
    columns[2].setConstant<HK_QUADREAL_EPS>();
    hkMxVectorf<4> accumulatedX, accumulatedY, accumulatedZ;
    accumulatedX.setVector<0>(columns[0]);
    accumulatedX.setVector<1>(columns[0]);
    accumulatedX.setVector<2>(columns[0]);
    accumulatedX.setVector<3>(columns[0]);
    accumulatedY.setVector<0>(columns[1]);
    accumulatedY.setVector<1>(columns[1]);
    accumulatedY.setVector<2>(columns[1]);
    accumulatedY.setVector<3>(columns[1]);
    accumulatedZ.setVector<0>(columns[2]);
    accumulatedZ.setVector<1>(columns[2]);
    accumulatedZ.setVector<2>(columns[2]);
    accumulatedZ.setVector<3>(columns[2]);
    const hkMxSinglef<4> translation(instanceTransform.getTranslation());
    const int numBatches = m_frameBatchDatas.getSize();
    if (numBatches != 0) {
        hclMxBatchReaderCpu<FrameBatchData> reader;
        reader.m_currentBatch = m_frameBatchDatas.begin();
        for (hkUint32 batchIndex = 0; batchIndex < hkUint32(numBatches); batchIndex++) {
            hkMath::forcePrefetch<256>(reader.m_currentBatch + 1);
            const FrameBatchData& batch = *reader.m_currentBatch++;
            for (hkUint32 group = 0; group < 16; group += 4) {
                hkMxVectorf<4> frames, positions, frameX, frameY, frameZ, productX, productY, productZ;
                frames.load<4>((const hkFloat32*)(batch.m_frameVector + group));
                positions.gather<sizeof(hkVector4f)>(positionsIn, &batch.m_particleIndex[group]);
                positions.sub(translation);
                frameX.setScalarBroadcast<0>(frames);
                frameY.setScalarBroadcast<1>(frames);
                frameZ.setScalarBroadcast<2>(frames);
                productX = frameX;
                productX.mul(positions);
                productY = frameY;
                productY.mul(positions);
                productZ = frameZ;
                productZ.mul(positions);
                hkVector4f packedWeights;
                packedWeights.load<4>(&batch.m_weight[group]);
                hkMxRealf<4> weights(packedWeights);
                accumulatedX.addMul(weights, productX);
                accumulatedY.addMul(weights, productY);
                accumulatedZ.addMul(weights, productZ);
            }
        }
        hkVector4f xLow, xHigh, xSum;
        xLow.setAdd(accumulatedX.getVector<0>(), accumulatedX.getVector<1>());
        xHigh.setAdd(accumulatedX.getVector<2>(), accumulatedX.getVector<3>());
        xSum.setAdd(xLow, xHigh);
        hkVector4f yLow, yHigh, ySum;
        yLow.setAdd(accumulatedY.getVector<0>(), accumulatedY.getVector<1>());
        yHigh.setAdd(accumulatedY.getVector<2>(), accumulatedY.getVector<3>());
        ySum.setAdd(yLow, yHigh);
        hkVector4f zLow, zHigh, zSum;
        zLow.setAdd(accumulatedZ.getVector<0>(), accumulatedZ.getVector<1>());
        zHigh.setAdd(accumulatedZ.getVector<2>(), accumulatedZ.getVector<3>());
        zSum.setAdd(zLow, zHigh);
        columns[0] = xSum;
        columns[1] = ySum;
        columns[2] = zSum;
    }
    hkMatrix3f batchRigidTransform;
    batchRigidTransform.setCols(columns[0], columns[1], columns[2]);
    FUN_14169cdf0(&rigidTransform, &batchRigidTransform);
}

static_assert(sizeof(hclConstraintSet) == 32, "PDB constraint base");
static_assert(sizeof(hclVolumeConstraintMx::FrameBatchData) == 352, "PDB frame batch");
static_assert(sizeof(hclMxBatchReaderCpu<hclVolumeConstraintMx::FrameBatchData>) == 8,
    "PDB reader has one real pointer");
static_assert(sizeof(hclVolumeConstraintMx) == 96, "PDB volume constraint");
}   // namespace f4m_141f91c30
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
