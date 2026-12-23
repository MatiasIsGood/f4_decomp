// src/f4staging/f4blk_141eb0000_c_f1.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>

// @f4 0x141ebc830
namespace f4m_141ebc830 {
extern "C" __declspec(dllimport) void* TlsGetValue(unsigned long tlsIndex);
extern "C" unsigned long DAT_145b02f18;

class hkMonitorStream
{
public:
    struct TimerCommand // name guessed
    {
        const char* pUnknown00; // meaning unknown
        hkUint32 uiUnknown08; // meaning unknown
    };

    TimerCommand* pUnknown00; // meaning unknown
    TimerCommand* pUnknown08; // meaning unknown
    TimerCommand* pUnknown10; // meaning unknown
    TimerCommand* pUnknown18; // meaning unknown
};

struct hclVectorBuffer
{
    const void* pUnknown00; // meaning unknown
    hkUint32 uiUnknown08; // meaning unknown
    hkUint8 uiUnknown0C; // meaning unknown
    hkUint32 uiUnknown10; // meaning unknown
};

struct hclTriangleBuffer
{
    const void* pUnknown00; // meaning unknown
    hkUint32 uiUnknown08; // meaning unknown
};

class hclBuffer : public hkReferencedObject
{
public:
    hclVectorBuffer m_positions;
    hclTriangleBuffer m_triangles;
};

class hclOperator : public hkReferencedObject
{
    hkStringPtr sUnknown10; // meaning unknown
    hkUint32 uiUnknown18; // meaning unknown
};

class hclTransformSet : public hkReferencedObject
{
public:
    hkArray<hkMatrix4f> m_transforms;
};

class hclSimpleMeshBoneDeformOperator : public hclOperator
{
    struct TriangleBonePair
    {
        hkUint16 uiUnknown00; // meaning unknown
        hkUint16 uiUnknown02; // meaning unknown
    };
    unsigned int m_inputBufferIdx;
    unsigned int m_outputTransformSetIdx;
    hkArray<TriangleBonePair> m_triangleBonePairs;
    hkArray<hkMatrix4f> m_localBoneTransforms;

public:
    void executeCpu(const hclBuffer& inputMesh, hclTransformSet& outputTransformSet) const;
};

// src: PC_PDB_2019 0x141ebc830
void hclSimpleMeshBoneDeformOperator::executeCpu(const hclBuffer& inputMesh, hclTransformSet& outputTransformSet) const
{
    hkMonitorStream* monitor = static_cast<hkMonitorStream*>(TlsGetValue(DAT_145b02f18));
    hkMonitorStream::TimerCommand* cursor = monitor->pUnknown08;
    if (cursor < monitor->pUnknown18)
    {
        cursor->pUnknown00 = "TtMesh Bone Deform";
        cursor->uiUnknown08 = static_cast<hkUint32>(__rdtsc());
        monitor->pUnknown08 = cursor + 1;
    }
    if (!inputMesh.m_triangles.uiUnknown08)
        return;

    const TriangleBonePair* pairs = m_triangleBonePairs.begin();
    const hkMatrix4f* locals = m_localBoneTransforms.begin();
    const hkUint16* triangles = static_cast<const hkUint16*>(inputMesh.m_triangles.pUnknown00);
    const hkVector4f* positions = static_cast<const hkVector4f*>(inputMesh.m_positions.pUnknown00);
    hkMatrix4f* transforms = outputTransformSet.m_transforms.begin();
    const int count = m_triangleBonePairs.getSize();
    for (int i = 0; i < count; ++i, ++pairs, ++locals)
    {
        const TriangleBonePair& pair = *pairs;
        const hkUint16* indices = hkAddByteOffsetConst(triangles, pair.uiUnknown02);
        const hkVector4f& first = positions[indices[0]];
        const hkVector4f& second = positions[indices[1]];
        const hkVector4f& third = positions[indices[2]];
        hkVector4f center;
        center.setAdd(first, second);
        center.add(third);
        center.mul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_3>());
        hkVector4f a, b;
        a.setSub(first, center);
        b.setSub(second, center);
        hkVector4f normal;
        normal.setCross(a, b);
        hkMatrix4f frame;
        frame.setCols(a, b, normal, center);
        frame.resetFourthRow();

        hkMatrix4f product;
        product.setMul(frame, *locals);
        hkVector4f x = product.getColumn<0>();
        hkVector4f z = product.getColumn<2>();
        hkVector4f y;
        y.setCross(z, x);
        x.setCross(y, z);
        hkMatrix4f& output = *hkAddByteOffset(transforms, pair.uiUnknown00);
        z.fastNormalize3();
        y.fastNormalize3();
        x.fastNormalize3();
        output.setCols(x, y, z, product.getColumn<3>());
        output.resetFourthRow();
    }
    monitor = static_cast<hkMonitorStream*>(TlsGetValue(DAT_145b02f18));
    cursor = monitor->pUnknown08;
    if (cursor < monitor->pUnknown18)
    {
        cursor->pUnknown00 = "Et";
        cursor->uiUnknown08 = static_cast<hkUint32>(__rdtsc());
        monitor->pUnknown08 = cursor + 1;
    }
}
}   // namespace f4m_141ebc830
