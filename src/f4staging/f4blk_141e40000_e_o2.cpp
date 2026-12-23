// src/f4staging/f4blk_141e40000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141e4eaf0
namespace f4m_141e4eaf0 {
extern unsigned long DAT_145b02f18;   // hkMonitorStream TLS slot
extern char DAT_142c630d0[];          // timer end command string

class hkMonitorStream
{
public:
    struct TimerCommand
    {
        const char* m_commandAndMonitor;
        hkUint32 m_time0;
        hkUint32 m_time1;
    };

    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinus16;
};

// src: reasoned (Havok Cloth operator base, 32 bytes)
class hclOperator : public hkReferencedObject
{
public:
    const char* m_name;
    unsigned int m_operatorID;
    unsigned int m_type;
};

// src: reasoned (one vertex channel of a cloth buffer, 24 bytes)
struct hclVectorBuffer
{
    void* m_vectors;
    int m_numVectors;
    hkUint8 m_stride;
    hkUint32 m_flags;   // bit 0: SIMD-aligned vectors
};

// src: reasoned (16 bytes)
struct hclTriangleBuffer
{
    void* m_triangles;
    int m_numTriangles;
    hkUint8 m_stride;
};

class hclBuffer : public hkReferencedObject
{
public:
    hclVectorBuffer m_positions;
    hclTriangleBuffer m_triangles;
    hclVectorBuffer m_normals;
    hclVectorBuffer m_tangents;
    hclVectorBuffer m_biTangents;
    hkMatrix4f m_worldFromMesh;
    hkMatrix4f m_meshFromWorld;
    unsigned int m_currentShadowIndex;
};

struct hclSkinningParameters;
class hclTransformSet;
class hclWorld;
struct hclDualQuaternion;

class hclSkinOperator : public hclOperator
{
public:
    struct BoneInfluence;

    template <class SKINNING>
    void executeCpu(hclSkinningParameters& parameters, hclBuffer const& bufferIn, hclTransformSet const& transformSetIn,
                    hclBuffer const& bufferOut, hclWorld const* world) const;

    hkArray<BoneInfluence, hkContainerHeapAllocator> m_boneInfluences;
    hkArray<unsigned short, hkContainerHeapAllocator> m_boneInfluenceStartPerVertex;
    hkArray<hkMatrix4f, hkContainerHeapAllocator> m_boneFromSkinMeshTransforms;
    hkArray<unsigned short, hkContainerHeapAllocator> m_usedBoneGroupIds;
    hkBool m_skinPositions;
    hkBool m_skinNormals;
    hkBool m_skinTangents;
    hkBool m_skinBiTangents;
    unsigned int m_inputBufferIndex;
    unsigned int m_outputBufferIndex;
    unsigned int m_transformSetIndex;
    unsigned short m_startVertex;
    unsigned short m_endVertex;
    hkBool m_partialSkinning;
    hkBool m_dualQuaternionSkinning;
    unsigned char m_boneGroupSize;
};

struct hclSkinningParameters
{
    const hkMatrix4f* m_compositeMatrices;
    const hclDualQuaternion* m_dualQuaternions;
    const hclSkinOperator::BoneInfluence* m_boneInfluences;
    const unsigned short* m_startInfluencePerVertex;
    hclBuffer m_bufferIn;
    hclBuffer m_bufferOut;
    int m_numBones;
};

class DualQuaternionSkinning;

void FUN_141e5f080(hclBuffer* buffer, hclBuffer const& other);
void FUN_141e48660(hclSkinningParameters& parameters);
void FUN_141e48fe0(hclSkinningParameters& parameters);
void FUN_141e499a0(hclSkinningParameters& parameters);
void FUN_141e4a360(hclSkinningParameters& parameters);
void FUN_141e4ad30(hclSkinningParameters& parameters);
void FUN_141e4b5b0(hclSkinningParameters& parameters);
void FUN_141e4be70(hclSkinningParameters& parameters);
void FUN_141e4c700(hclSkinningParameters& parameters);
void FUN_141e4ce80(hclSkinningParameters& parameters);
void FUN_141e4d620(hclSkinningParameters& parameters);
void FUN_141e4ddc0(hclSkinningParameters& parameters);
void FUN_141e4e430(hclSkinningParameters& parameters);

// src: PC_PDB_2019 0x141e4eaf0
template <>
void hclSkinOperator::executeCpu<DualQuaternionSkinning>(hclSkinningParameters& parameters, hclBuffer const& bufferIn,
                                                      hclTransformSet const& transformSetIn, hclBuffer const& bufferOut,
                                                      hclWorld const* world) const
{
    hkMonitorStream& stream = *static_cast<hkMonitorStream*>(TlsGetValue(DAT_145b02f18));
    if (stream.m_end < stream.m_capacityMinus16)
    {
        hkMonitorStream::TimerCommand* h = reinterpret_cast<hkMonitorStream::TimerCommand*>(stream.m_end);
        h->m_commandAndMonitor = "TtSkin";
        h->m_time0 = hkUint32(__rdtsc());
        stream.m_end = reinterpret_cast<char*>(h + 1);
    }

    const bool skinPositions = m_skinPositions && bufferIn.m_positions.m_vectors && bufferOut.m_positions.m_vectors;
    const bool skinNormals = m_skinNormals && bufferIn.m_normals.m_vectors && bufferOut.m_normals.m_vectors;
    const bool skinTangents = m_skinTangents && bufferIn.m_tangents.m_vectors && bufferOut.m_tangents.m_vectors;
    const bool skinBiTangents = m_skinBiTangents && bufferIn.m_biTangents.m_vectors && bufferOut.m_biTangents.m_vectors;

    const bool simdPositions = (bufferIn.m_positions.m_flags & 1) && (bufferOut.m_positions.m_flags & 1);
    const bool simdNormals = (bufferIn.m_normals.m_flags & 1) && (bufferOut.m_normals.m_flags & 1);
    const bool simdTangents = (bufferIn.m_tangents.m_flags & 1) && (bufferOut.m_tangents.m_flags & 1);
    const bool simdBiTangents = (bufferIn.m_biTangents.m_flags & 1) && (bufferOut.m_biTangents.m_flags & 1);

    const int numVertices = m_endVertex - m_startVertex + 1;

    parameters.m_boneInfluences = m_boneInfluences.begin();
    parameters.m_startInfluencePerVertex = m_boneInfluenceStartPerVertex.begin();

    {
        const hkUint32 startVertex = m_startVertex;
        hclBuffer& buffer = parameters.m_bufferIn;
        FUN_141e5f080(&buffer, bufferIn);
        buffer.m_positions.m_vectors = static_cast<char*>(bufferIn.m_positions.m_vectors) + bufferIn.m_positions.m_stride * startVertex;
        buffer.m_normals.m_vectors = static_cast<char*>(bufferIn.m_normals.m_vectors) + bufferIn.m_normals.m_stride * startVertex;
        buffer.m_tangents.m_vectors = static_cast<char*>(bufferIn.m_tangents.m_vectors) + bufferIn.m_tangents.m_stride * startVertex;
        buffer.m_biTangents.m_vectors = static_cast<char*>(bufferIn.m_biTangents.m_vectors) + bufferIn.m_biTangents.m_stride * startVertex;
        buffer.m_positions.m_numVectors = numVertices;
        buffer.m_normals.m_numVectors = numVertices;
        buffer.m_tangents.m_numVectors = numVertices;
        buffer.m_biTangents.m_numVectors = numVertices;
    }

    {
        const hkUint32 startVertex = m_startVertex;
        hclBuffer& buffer = parameters.m_bufferOut;
        FUN_141e5f080(&buffer, bufferOut);
        buffer.m_positions.m_vectors = static_cast<char*>(bufferOut.m_positions.m_vectors) + bufferOut.m_positions.m_stride * startVertex;
        buffer.m_normals.m_vectors = static_cast<char*>(bufferOut.m_normals.m_vectors) + bufferOut.m_normals.m_stride * startVertex;
        buffer.m_tangents.m_vectors = static_cast<char*>(bufferOut.m_tangents.m_vectors) + bufferOut.m_tangents.m_stride * startVertex;
        buffer.m_biTangents.m_vectors = static_cast<char*>(bufferOut.m_biTangents.m_vectors) + bufferOut.m_biTangents.m_stride * startVertex;
        buffer.m_positions.m_numVectors = numVertices;
        buffer.m_normals.m_numVectors = numVertices;
        buffer.m_tangents.m_numVectors = numVertices;
        buffer.m_biTangents.m_numVectors = numVertices;
    }

    // Q14: the stream combinations are chained through named flags (the game tests the positions+normals flag as a
    // materialized value before falling back to positions only).
    const bool skinTwoStreams = skinPositions && skinNormals;
    const bool skinThreeStreams = skinTwoStreams && skinTangents;
    const bool skinFourStreams = skinThreeStreams && skinBiTangents;
    if (skinFourStreams)
    {
        if (simdPositions && simdNormals)
        {
            if (simdTangents && simdBiTangents)
            {
                FUN_141e48660(parameters);
            }
            else if ((bufferIn.m_tangents.m_flags & 1) && (bufferIn.m_biTangents.m_flags & 1))
            {
                FUN_141e48fe0(parameters);
            }
            else
            {
                FUN_141e499a0(parameters);
            }
        }
        else
        {
            FUN_141e4a360(parameters);
        }
    }
    else if (skinThreeStreams)
    {
        if (simdPositions && simdNormals)
        {
            if (simdTangents)
            {
                FUN_141e4ad30(parameters);
            }
            else
            {
                FUN_141e4b5b0(parameters);
            }
        }
        else
        {
            FUN_141e4be70(parameters);
        }
    }
    else if (skinTwoStreams)
    {
        if (simdPositions)
        {
            if (simdNormals)
            {
                FUN_141e4c700(parameters);
            }
            else
            {
                FUN_141e4ce80(parameters);
            }
        }
        else
        {
            FUN_141e4d620(parameters);
        }
    }
    else if (skinPositions)
    {
        if (simdPositions)
        {
            FUN_141e4ddc0(parameters);
        }
        else
        {
            FUN_141e4e430(parameters);
        }
    }

    if (stream.m_end < stream.m_capacityMinus16)
    {
        hkMonitorStream::TimerCommand* h = reinterpret_cast<hkMonitorStream::TimerCommand*>(stream.m_end);
        h->m_commandAndMonitor = DAT_142c630d0;
        h->m_time0 = hkUint32(__rdtsc());
        stream.m_end = reinterpret_cast<char*>(h + 1);
    }
}
}   // namespace f4m_141e4eaf0

// @f4 0x141e4ee90
namespace f4m_141e4ee90 {
extern unsigned long DAT_145b02f18;   // hkMonitorStream TLS slot
extern char DAT_142c630d0[];          // timer end command string

class hkMonitorStream
{
public:
    struct TimerCommand
    {
        const char* m_commandAndMonitor;
        hkUint32 m_time0;
        hkUint32 m_time1;
    };

    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinus16;
};

// src: reasoned (Havok Cloth operator base, 32 bytes)
class hclOperator : public hkReferencedObject
{
public:
    const char* m_name;
    unsigned int m_operatorID;
    unsigned int m_type;
};

// src: reasoned (one vertex channel of a cloth buffer, 24 bytes)
struct hclVectorBuffer
{
    void* m_vectors;
    int m_numVectors;
    hkUint8 m_stride;
    hkUint32 m_flags;   // bit 0: SIMD-aligned vectors
};

// src: reasoned (16 bytes)
struct hclTriangleBuffer
{
    void* m_triangles;
    int m_numTriangles;
    hkUint8 m_stride;
};

class hclBuffer : public hkReferencedObject
{
public:
    hclVectorBuffer m_positions;
    hclTriangleBuffer m_triangles;
    hclVectorBuffer m_normals;
    hclVectorBuffer m_tangents;
    hclVectorBuffer m_biTangents;
    hkMatrix4f m_worldFromMesh;
    hkMatrix4f m_meshFromWorld;
    unsigned int m_currentShadowIndex;
};

struct hclSkinningParameters;
class hclTransformSet;
class hclWorld;
struct hclDualQuaternion;

class hclSkinOperator : public hclOperator
{
public:
    struct BoneInfluence;

    template <class SKINNING>
    void executeCpu(hclSkinningParameters& parameters, hclBuffer const& bufferIn, hclTransformSet const& transformSetIn,
                    hclBuffer const& bufferOut, hclWorld const* world) const;

    hkArray<BoneInfluence, hkContainerHeapAllocator> m_boneInfluences;
    hkArray<unsigned short, hkContainerHeapAllocator> m_boneInfluenceStartPerVertex;
    hkArray<hkMatrix4f, hkContainerHeapAllocator> m_boneFromSkinMeshTransforms;
    hkArray<unsigned short, hkContainerHeapAllocator> m_usedBoneGroupIds;
    hkBool m_skinPositions;
    hkBool m_skinNormals;
    hkBool m_skinTangents;
    hkBool m_skinBiTangents;
    unsigned int m_inputBufferIndex;
    unsigned int m_outputBufferIndex;
    unsigned int m_transformSetIndex;
    unsigned short m_startVertex;
    unsigned short m_endVertex;
    hkBool m_partialSkinning;
    hkBool m_dualQuaternionSkinning;
    unsigned char m_boneGroupSize;
};

struct hclSkinningParameters
{
    const hkMatrix4f* m_compositeMatrices;
    const hclDualQuaternion* m_dualQuaternions;
    const hclSkinOperator::BoneInfluence* m_boneInfluences;
    const unsigned short* m_startInfluencePerVertex;
    hclBuffer m_bufferIn;
    hclBuffer m_bufferOut;
    int m_numBones;
};

class LinearBlendSkinning;

void FUN_141e5f080(hclBuffer* buffer, hclBuffer const& other);
void FUN_141e380a0(hclSkinningParameters& parameters);
void FUN_141e397b0(hclSkinningParameters& parameters);
void FUN_141e3ae50(hclSkinningParameters& parameters);
void FUN_141e3c4e0(hclSkinningParameters& parameters);
void FUN_141e3dbc0(hclSkinningParameters& parameters);
void FUN_141e3f170(hclSkinningParameters& parameters);
void FUN_141e40790(hclSkinningParameters& parameters);
void FUN_141e41dd0(hclSkinningParameters& parameters);
void FUN_141e433c0(hclSkinningParameters& parameters);
void FUN_141e44900(hclSkinningParameters& parameters);
void FUN_141e45e30(hclSkinningParameters& parameters);
void FUN_141e47210(hclSkinningParameters& parameters);

// src: PC_PDB_2019 0x141e4ee90
template <>
void hclSkinOperator::executeCpu<LinearBlendSkinning>(hclSkinningParameters& parameters, hclBuffer const& bufferIn,
                                                      hclTransformSet const& transformSetIn, hclBuffer const& bufferOut,
                                                      hclWorld const* world) const
{
    hkMonitorStream& stream = *static_cast<hkMonitorStream*>(TlsGetValue(DAT_145b02f18));
    if (stream.m_end < stream.m_capacityMinus16)
    {
        hkMonitorStream::TimerCommand* h = reinterpret_cast<hkMonitorStream::TimerCommand*>(stream.m_end);
        h->m_commandAndMonitor = "TtSkin";
        h->m_time0 = hkUint32(__rdtsc());
        stream.m_end = reinterpret_cast<char*>(h + 1);
    }

    const bool skinPositions = m_skinPositions && bufferIn.m_positions.m_vectors && bufferOut.m_positions.m_vectors;
    const bool skinNormals = m_skinNormals && bufferIn.m_normals.m_vectors && bufferOut.m_normals.m_vectors;
    const bool skinTangents = m_skinTangents && bufferIn.m_tangents.m_vectors && bufferOut.m_tangents.m_vectors;
    const bool skinBiTangents = m_skinBiTangents && bufferIn.m_biTangents.m_vectors && bufferOut.m_biTangents.m_vectors;

    const bool simdPositions = (bufferIn.m_positions.m_flags & 1) && (bufferOut.m_positions.m_flags & 1);
    const bool simdNormals = (bufferIn.m_normals.m_flags & 1) && (bufferOut.m_normals.m_flags & 1);
    const bool simdTangents = (bufferIn.m_tangents.m_flags & 1) && (bufferOut.m_tangents.m_flags & 1);
    const bool simdBiTangents = (bufferIn.m_biTangents.m_flags & 1) && (bufferOut.m_biTangents.m_flags & 1);

    const int numVertices = m_endVertex - m_startVertex + 1;

    parameters.m_boneInfluences = m_boneInfluences.begin();
    parameters.m_startInfluencePerVertex = m_boneInfluenceStartPerVertex.begin();

    {
        const hkUint32 startVertex = m_startVertex;
        hclBuffer& buffer = parameters.m_bufferIn;
        FUN_141e5f080(&buffer, bufferIn);
        buffer.m_positions.m_vectors = static_cast<char*>(bufferIn.m_positions.m_vectors) + bufferIn.m_positions.m_stride * startVertex;
        buffer.m_normals.m_vectors = static_cast<char*>(bufferIn.m_normals.m_vectors) + bufferIn.m_normals.m_stride * startVertex;
        buffer.m_tangents.m_vectors = static_cast<char*>(bufferIn.m_tangents.m_vectors) + bufferIn.m_tangents.m_stride * startVertex;
        buffer.m_biTangents.m_vectors = static_cast<char*>(bufferIn.m_biTangents.m_vectors) + bufferIn.m_biTangents.m_stride * startVertex;
        buffer.m_positions.m_numVectors = numVertices;
        buffer.m_normals.m_numVectors = numVertices;
        buffer.m_tangents.m_numVectors = numVertices;
        buffer.m_biTangents.m_numVectors = numVertices;
    }

    {
        const hkUint32 startVertex = m_startVertex;
        hclBuffer& buffer = parameters.m_bufferOut;
        FUN_141e5f080(&buffer, bufferOut);
        buffer.m_positions.m_vectors = static_cast<char*>(bufferOut.m_positions.m_vectors) + bufferOut.m_positions.m_stride * startVertex;
        buffer.m_normals.m_vectors = static_cast<char*>(bufferOut.m_normals.m_vectors) + bufferOut.m_normals.m_stride * startVertex;
        buffer.m_tangents.m_vectors = static_cast<char*>(bufferOut.m_tangents.m_vectors) + bufferOut.m_tangents.m_stride * startVertex;
        buffer.m_biTangents.m_vectors = static_cast<char*>(bufferOut.m_biTangents.m_vectors) + bufferOut.m_biTangents.m_stride * startVertex;
        buffer.m_positions.m_numVectors = numVertices;
        buffer.m_normals.m_numVectors = numVertices;
        buffer.m_tangents.m_numVectors = numVertices;
        buffer.m_biTangents.m_numVectors = numVertices;
    }

    // Q14: the stream combinations are chained through named flags (the game tests the positions+normals flag as a
    // materialized value before falling back to positions only).
    const bool skinTwoStreams = skinPositions && skinNormals;
    const bool skinThreeStreams = skinTwoStreams && skinTangents;
    const bool skinFourStreams = skinThreeStreams && skinBiTangents;
    if (skinFourStreams)
    {
        if (simdPositions && simdNormals)
        {
            if (simdTangents && simdBiTangents)
            {
                FUN_141e380a0(parameters);
            }
            else if ((bufferIn.m_tangents.m_flags & 1) && (bufferIn.m_biTangents.m_flags & 1))
            {
                FUN_141e397b0(parameters);
            }
            else
            {
                FUN_141e3ae50(parameters);
            }
        }
        else
        {
            FUN_141e3c4e0(parameters);
        }
    }
    else if (skinThreeStreams)
    {
        if (simdPositions && simdNormals)
        {
            if (simdTangents)
            {
                FUN_141e3dbc0(parameters);
            }
            else
            {
                FUN_141e3f170(parameters);
            }
        }
        else
        {
            FUN_141e40790(parameters);
        }
    }
    else if (skinTwoStreams)
    {
        if (simdPositions)
        {
            if (simdNormals)
            {
                FUN_141e41dd0(parameters);
            }
            else
            {
                FUN_141e433c0(parameters);
            }
        }
        else
        {
            FUN_141e44900(parameters);
        }
    }
    else if (skinPositions)
    {
        if (simdPositions)
        {
            FUN_141e45e30(parameters);
        }
        else
        {
            FUN_141e47210(parameters);
        }
    }

    if (stream.m_end < stream.m_capacityMinus16)
    {
        hkMonitorStream::TimerCommand* h = reinterpret_cast<hkMonitorStream::TimerCommand*>(stream.m_end);
        h->m_commandAndMonitor = DAT_142c630d0;
        h->m_time0 = hkUint32(__rdtsc());
        stream.m_end = reinterpret_cast<char*>(h + 1);
    }
}
}   // namespace f4m_141e4ee90
