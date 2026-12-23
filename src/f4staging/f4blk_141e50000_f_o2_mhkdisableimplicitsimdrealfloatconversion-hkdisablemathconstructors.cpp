// src/f4staging/f4blk_141e50000_f_o2_mhkdisableimplicitsimdrealfloatconversion-hkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <windows.h>

// @f4 0x141e5f230
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")
#pragma push_macro("NDEBUG")
namespace f4m_141e5f230 {
#define NDEBUG
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_OLD_VECTOR4_INTERFACE

extern unsigned int DAT_145b02f18;
extern const char DAT_142c630d0[];

// src: PC_PDB_2019 hkMonitorStream, TimerCommand
class hkMonitorStream
{
public:
    struct Command { const char* m_commandAndMonitor; };
    struct TimerCommand : Command { unsigned int m_time0, m_time1; };
    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinus16;
    hkBool m_isBufferAllocatedOnTheHeap;

    static void timer(const char* label)
    {
        hkMonitorStream* stream = static_cast<hkMonitorStream*>(TlsGetValue(DAT_145b02f18));
        if (stream->m_end < stream->m_capacityMinus16)
        {
            TimerCommand* event = reinterpret_cast<TimerCommand*>(stream->m_end);
            event->m_commandAndMonitor = label;
            event->m_time0 = static_cast<unsigned int>(__rdtsc());
            stream->m_end = reinterpret_cast<char*>(event + 1);
        }
    }
};

struct hclVectorBuffer
{
    void* m_bufferStart;
    unsigned int m_numElements;
    unsigned char m_stride;
    unsigned int m_flags;
};
struct hclTriangleBuffer
{
    const void* m_bufferStart;
    unsigned int m_numElements;
    unsigned char m_stride;
    hkBool m_use16BitsIndices;
};
class hclBuffer : public hkReferencedObject
{
public:
    hclVectorBuffer m_positions;
    hclTriangleBuffer m_triangles;
    hclVectorBuffer m_normals, m_tangents, m_biTangents;
    hkMatrix4f m_worldFromMesh, m_meshFromWorld;
    unsigned int m_currentShadowIndex;
};
class hclTransformSet : public hkReferencedObject
{
public:
    hkArray<hkMatrix4f> m_transforms, m_inverseTransposes;
};
class hclOperator : public hkReferencedObject
{
public:
    const char* m_name;
    unsigned int m_type;
};
class hclSkinOperator : public hclOperator
{
public:
    struct BoneInfluence { unsigned char m_boneIndex, m_weight; };
    hkArray<BoneInfluence> m_boneInfluences;
    hkArray<unsigned short> m_boneInfluenceStartPerVertex;
    hkArray<hkMatrix4f> m_boneFromSkinMeshTransforms;
    hkArray<unsigned short> m_usedBoneGroupIds;
    hkBool m_skinPositions, m_skinNormals, m_skinTangents, m_skinBiTangents;
    unsigned int m_inputBufferIndex, m_outputBufferIndex, m_transformSetIndex;
    unsigned short m_startVertex, m_endVertex;
    hkBool m_partialSkinning, m_dualQuaternionSkinning;
    unsigned char m_boneGroupSize;

    void buildCompositeMatrices(hkArray<hkMatrix4f>& compositeMatrices,
        const hclTransformSet& transformSetIn, const hclBuffer& bufferOut) const;
};

static_assert(offsetof(hclBuffer,m_meshFromWorld)==192, "mesh transform");
static_assert(offsetof(hclSkinOperator,m_boneGroupSize)==118, "group width");

namespace
{
    inline void prefetchNext(const hkMatrix4f* matrix)
    {
        _mm_prefetch(reinterpret_cast<const char*>(matrix + 1), _MM_HINT_NTA);
    }
    __forceinline void compose(hkMatrix4f& out, const hkMatrix4f& boneFromMesh,
                        const hkMatrix4f& worldFromBone, const hkMatrix4f& meshFromWorld)
    {
        hkMatrix4f worldFromSkin;
        worldFromSkin.setMulAffine(worldFromBone, boneFromMesh);
        out.setMulAffine(meshFromWorld, worldFromSkin);
    }
}

// src: PC_PDB_2019 0x141e5f230
void hclSkinOperator::buildCompositeMatrices(hkArray<hkMatrix4f>& compositeMatrices,
    const hclTransformSet& transformSetIn, const hclBuffer& bufferOut) const
{
    hkMonitorStream::timer("TtBuild composite matrices");
    const int groups = m_usedBoneGroupIds.getSize();
    if (groups > 0)
    {
        compositeMatrices.setSizeUnchecked(groups * m_boneGroupSize);
        const unsigned int count = transformSetIn.m_transforms.getSize();
        const hkMatrix4f* bind = m_boneFromSkinMeshTransforms.begin();
        hkMatrix4f* out = compositeMatrices.begin();
        for (unsigned int i = 0; i < static_cast<unsigned int>(groups); ++i)
        {
            const hkMatrix4f* pose = transformSetIn.m_transforms.begin()
                + m_usedBoneGroupIds[i] * m_boneGroupSize;
            for (unsigned int j = 0; j < m_boneGroupSize; ++j, ++bind, ++pose, ++out)
            {
                prefetchNext(bind);
                prefetchNext(pose);
                prefetchNext(out);
                // The final group may extend beyond the pose array.
                if (m_usedBoneGroupIds[i] * m_boneGroupSize + j < count)
                    compose(*out, *bind, *pose, bufferOut.m_meshFromWorld);
            }
        }
    }
    else
    {
        const int count = transformSetIn.m_transforms.getSize();
        compositeMatrices.setSizeUnchecked(count);
        const hkMatrix4f* bind = m_boneFromSkinMeshTransforms.begin();
        const hkMatrix4f* pose = transformSetIn.m_transforms.begin();
        hkMatrix4f* out = compositeMatrices.begin();
        for (unsigned int i = 0; i < static_cast<unsigned int>(count); ++i, ++bind, ++pose, ++out)
        {
            prefetchNext(bind);
            prefetchNext(pose);
            prefetchNext(out);
            compose(*out, *bind, *pose, bufferOut.m_meshFromWorld);
        }
    }
    hkMonitorStream::timer(DAT_142c630d0);
}
}   // namespace f4m_141e5f230
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")
#pragma pop_macro("NDEBUG")
