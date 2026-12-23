// src/f4staging/f4blk_141e20000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <xmmintrin.h>

// @f4 0x141e27230
namespace f4m_141e27230 {
// src: PC_PDB_2019 0x141e27230 (declaration types; members are read and written at byte offsets)

extern uint8_t DAT_142e858f8[];
extern uint8_t DAT_142e88458[];
extern uint8_t DAT_142e9bc58[];
uint8_t* FUN_1414b01e0(uint8_t*, uint8_t*);
void FUN_1414b0120(uint8_t*, uint8_t*);

uint64_t FUN_141e27230(uint8_t* a0)
{
    *(uint32_t*)(a0 + 0x8) = 0xffff0001u;
    *(uint64_t*)(a0) = (uint64_t)DAT_142e858f8;
    FUN_1414b0120((a0 + 0x10), 0);
    *(uint32_t*)(a0 + 0x18) = 4;
    ((uint64_t*)(a0))[0] = (uint64_t)DAT_142e88458;
    *(uint64_t*)(a0 + 0x28) = (uint64_t)0;
    *(uint32_t*)(a0 + 0x30) = 0;
    FUN_1414b01e0((a0 + 0x10), DAT_142e9bc58);
    *(uint8_t*)(a0 + 0x34) = (uint8_t)0x0;
    return (uint64_t)a0;
}
}   // namespace f4m_141e27230

// @f4 0x141e272a0
namespace f4m_141e272a0 {
class hclCopyVerticesOperator;

unsigned int FUN_141e272a0(const hclCopyVerticesOperator*)
{
    return 0x1u;
}
}   // namespace f4m_141e272a0

// @f4 0x141e272b0
namespace f4m_141e272b0 {
unsigned char* FUN_141e272b0(const void* context, unsigned char* value)
{
    *value = 0x1u;
    return value;
}
}   // namespace f4m_141e272b0

// @f4 0x141e272c0
namespace f4m_141e272c0 {
// Each call copies one vertex attribute: the destination object, a source
// attribute index, a running vertex index and a flag selecting the direction.
void FUN_141fb0650(void* dest, uint32_t srcIndex, uint32_t vertexIndex, uint32_t reverse);
void FUN_141fb06c0(void* dest, uint32_t srcIndex, uint32_t vertexIndex, uint32_t reverse);

struct CopyVerticesOperator {
    char reserved0[0x20];
    uint32_t field20;
    uint32_t field24;
    uint32_t vertexCount;
    uint32_t field2c;
    uint32_t field30;
    uint8_t flag34;
};

// hclCopyVerticesOperator (virtual slot 7): copy every tracked vertex into
// the destination, optionally copying back the second attribute set.
void FUN_141e272c0(CopyVerticesOperator* self, void* dest)
{
    for (uint32_t i = 0; i < self->vertexCount; i++) {
        FUN_141fb0650(dest, self->field20, self->field2c + i, 0);
        FUN_141fb06c0(dest, self->field24, self->field30 + i, 0);
        if (self->flag34 != 0) {
            FUN_141fb0650(dest, self->field20, self->field2c + i, 1);
            FUN_141fb06c0(dest, self->field24, self->field30 + i, 1);
        }
    }
}
}   // namespace f4m_141e272c0

// @f4 0x141e27360
namespace f4m_141e27360 {
class hclCopyVerticesOperator;

// src: RTTI (slot 8 of hclCopyVerticesOperator's vtable); the function's name is not known. It does nothing (an empty virtual function).
void FUN_141e27360(hclCopyVerticesOperator* object)
{
}
}   // namespace f4m_141e27360

// @f4 0x141e274a0
namespace f4m_141e274a0 {
struct hclBufferChannel
{
    char* m_data;
    hkUint32 m_numVertices;
    hkUint8 m_stride;
    hkUint8 m_formatMetadata[3];
    hkUint32 m_accessFlags;
};

class hclBuffer : public hkReferencedObject
{
public:
    hclBufferChannel m_positions;
    hkUint8 m_triangleData[0x10];
    hclBufferChannel m_normals;
    hclBufferChannel m_tangents;
    hclBufferChannel m_bitangents;
    hkMatrix4f m_bufferToWorld;
    hkMatrix4f m_worldToBuffer;
};

class hclOperator : public hkReferencedObject
{
protected:
    hkStringPtr m_name;
    int m_type;
};

class hclCopyVerticesOperator : public hclOperator
{
protected:
    hkResult _execute_simd_P(const hclBuffer& input, const hclBuffer& output) const;

private:
    hkUint32 m_inputBufferIdx;
    hkUint32 m_outputBufferIdx;
    hkUint32 m_numberOfVertices;
    hkUint32 m_startVertexIn;
    hkUint32 m_startVertexOut;
    hkBool m_copyNormals;
};

// src: PC_PDB_2019 0x141e274a0
hkResult hclCopyVerticesOperator::_execute_simd_P(const hclBuffer& input, const hclBuffer& output) const
{
    const hkUint32 inputStride = input.m_positions.m_stride;
    const char* inputVertex = input.m_positions.m_data + m_startVertexIn * inputStride;
    const hkUint32 outputStride = output.m_positions.m_stride;
    char* outputVertex = output.m_positions.m_data + m_startVertexOut * outputStride;
    const int numVertices = static_cast<int>(m_numberOfVertices);
    hkMatrix4f transform;
    transform.setMulAffine(output.m_worldToBuffer, input.m_bufferToWorld);
    for (int vertex = 0; vertex < numVertices; ++vertex)
    {
        hkVector4f position = *reinterpret_cast<const hkVector4f*>(inputVertex);
        inputVertex += inputStride;
        transform.transformPosition(position, position);
        *reinterpret_cast<hkVector4f*>(outputVertex) = position;
        outputVertex += outputStride;
    }
    return HK_SUCCESS;
}
}   // namespace f4m_141e274a0

// @f4 0x141e27610
namespace f4m_141e27610 {
struct hclVectorBuffer
{
    void* m_bufferStart;
    unsigned int m_numElements;
    unsigned __int8 m_stride;
    unsigned int m_flags;
};

struct hclTriangleBuffer
{
    const void* m_bufferStart;
    unsigned int m_numElements;
    unsigned __int8 m_stride;
    hkBool m_use16BitsIndices;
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

class hclOperator : public hkReferencedObject
{
public:
    hkStringPtr m_name;
    unsigned int m_type;
};

class hclCopyVerticesOperator : public hclOperator
{
public:
    hkResult _execute_simd_PN(const hclBuffer& meshIn, const hclBuffer& meshOut) const;

    unsigned int m_inputBufferIdx;
    unsigned int m_outputBufferIdx;
    unsigned int m_numberOfVertices;
    unsigned int m_startVertexIn;
    unsigned int m_startVertexOut;
    hkBool m_copyNormals;
};

// src: PC_PDB_2019 0x141e27610
hkResult hclCopyVerticesOperator::_execute_simd_PN(const hclBuffer& meshIn, const hclBuffer& meshOut) const
{
    const unsigned int positionStrideIn = meshIn.m_positions.m_stride;
    const unsigned int normalStrideIn = meshIn.m_normals.m_stride;
    const unsigned int positionStrideOut = meshOut.m_positions.m_stride;
    const unsigned int normalStrideOut = meshOut.m_normals.m_stride;

    const unsigned char* positionIn = static_cast<const unsigned char*>(meshIn.m_positions.m_bufferStart) +
        positionStrideIn * m_startVertexIn;

    hkMatrix4f combinedTransform;
    {
        const hkVector4f& columnIn = meshIn.m_worldFromMesh.getColumn<0>();
        hkVector4f col0;
        col0.setMul(columnIn.getComponent<0>(), meshOut.m_meshFromWorld.getColumn<0>());
        col0.addMul(columnIn.getComponent<1>(), meshOut.m_meshFromWorld.getColumn<1>());
        col0.addMul(columnIn.getComponent<2>(), meshOut.m_meshFromWorld.getColumn<2>());
        combinedTransform.setColumn<0>(col0);
    }
    {
        const hkVector4f& columnIn = meshIn.m_worldFromMesh.getColumn<1>();
        hkVector4f& col1 = combinedTransform.getColumn(1);
        col1.setMul(columnIn.getComponent<1>(), meshOut.m_meshFromWorld.getColumn<1>());
        col1.addMul(columnIn.getComponent<0>(), meshOut.m_meshFromWorld.getColumn<0>());
        col1.addMul(columnIn.getComponent<2>(), meshOut.m_meshFromWorld.getColumn<2>());
    }
    {
        const hkVector4f& columnIn = meshIn.m_worldFromMesh.getColumn<2>();
        hkVector4f col2;
        col2.setMul(columnIn.getComponent<0>(), meshOut.m_meshFromWorld.getColumn<0>());
        col2.addMul(columnIn.getComponent<1>(), meshOut.m_meshFromWorld.getColumn<1>());
        col2.addMul(columnIn.getComponent<2>(), meshOut.m_meshFromWorld.getColumn<2>());
        combinedTransform.setColumn<2>(col2);
    }
    {
        const hkVector4f& columnIn = meshIn.m_worldFromMesh.getColumn<3>();
        hkVector4f col3;
        col3.setAddMul(meshOut.m_meshFromWorld.getColumn<3>(), meshOut.m_meshFromWorld.getColumn<0>(), columnIn.getComponent<0>());
        col3.addMul(columnIn.getComponent<1>(), meshOut.m_meshFromWorld.getColumn<1>());
        col3.addMul(columnIn.getComponent<2>(), meshOut.m_meshFromWorld.getColumn<2>());
        combinedTransform.setColumn<3>(col3);
    }

    unsigned char* positionOut = static_cast<unsigned char*>(meshOut.m_positions.m_bufferStart) +
        positionStrideOut * m_startVertexOut;
    const unsigned char* normalIn = static_cast<const unsigned char*>(meshIn.m_normals.m_bufferStart) +
        normalStrideIn * m_startVertexIn;
    unsigned char* normalOut = static_cast<unsigned char*>(meshOut.m_normals.m_bufferStart) +
        normalStrideOut * m_startVertexOut;

    const int numVertices = static_cast<int>(m_numberOfVertices);
    for (int vertexIndex = 0; vertexIndex < numVertices; ++vertexIndex)
    {
        combinedTransform.transformPosition(*reinterpret_cast<const hkVector4f*>(positionIn),
                                            *reinterpret_cast<hkVector4f*>(positionOut));
        positionIn += positionStrideIn;
        positionOut += positionStrideOut;

        combinedTransform.transformDirection(*reinterpret_cast<const hkVector4f*>(normalIn),
                                             *reinterpret_cast<hkVector4f*>(normalOut));
        normalIn += normalStrideIn;
        normalOut += normalStrideOut;
    }

    return HK_SUCCESS;
}
}   // namespace f4m_141e27610

// @f4 0x141e277f0
namespace f4m_141e277f0 {
// src: reasoned from the position buffer layout
struct hclVectorBuffer
{
    unsigned char* m_data;
    hkUint32 m_numVectors;
    hkUint8 m_stride;
    unsigned char* m_shadowData;
};

// src: reasoned from the triangle buffer layout
struct hclTriangleBuffer
{
    void* m_indices;
    hkUint32 m_numTriangles;
};

// src: PC_PDB_2019 0x141e277f0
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
    hkUint32 m_currentShadowIndex;
};

// src: reasoned from the operator base layout
class hclOperator : public hkReferencedObject
{
    hkStringPtr m_name;
    hkUint32 m_operatorID;
    hkUint32 m_type;
};

// src: PC_PDB_2019 0x141e277f0
class hclCopyVerticesOperator : public hclOperator
{
protected:
    hkResult _execute_float_P(const hclBuffer& meshIn, const hclBuffer& meshOut) const;

    hkUint32 m_inputBufferIdx;
    hkUint32 m_outputBufferIdx;
    hkUint32 m_numberOfVertices;
    hkUint32 m_startVertexIn;
    hkUint32 m_startVertexOut;
    hkBool m_copyNormals;
};

// src: PC_PDB_2019 0x141e277f0
hkResult hclCopyVerticesOperator::_execute_float_P(const hclBuffer& meshIn, const hclBuffer& meshOut) const
{
    const unsigned char* input = meshIn.m_positions.m_data;
    unsigned char* output = meshOut.m_positions.m_data;
    const hkUint8 inputStride = meshIn.m_positions.m_stride;
    const hkUint8 outputStride = meshOut.m_positions.m_stride;
    input += m_startVertexIn * inputStride;
    output += outputStride * m_startVertexOut;

    hkMatrix4f outFromIn;
    const hkMatrix4f& worldFromIn = meshIn.m_worldFromMesh;
    const hkMatrix4f& outFromWorld = meshOut.m_meshFromWorld;
    outFromWorld.transformDirection(worldFromIn.getColumn<0>(), outFromIn.getColumn(0));
    outFromWorld.transformDirection(worldFromIn.getColumn<1>(), outFromIn.getColumn(1));

    hkVector4f& outZ = outFromIn.getColumn(2);
    const hkVector4f& inZ = worldFromIn.getColumn<2>();
    outZ.setMul(inZ.getComponent<1>(), outFromWorld.getColumn<1>());
    outZ.addMul(inZ.getComponent<0>(), outFromWorld.getColumn<0>());
    outZ.addMul(inZ.getComponent<2>(), outFromWorld.getColumn<2>());

    outFromWorld.transformPosition(worldFromIn.getColumn<3>(), outFromIn.getColumn(3));

    for (hkUint32 vertex = 0; vertex < m_numberOfVertices; ++vertex)
    {
        const float* source = reinterpret_cast<const float*>(input);
        hkVector4f position(source[0], source[1], source[2], 0.0f);
        hkVector4f transformed;
        outFromIn.transformPosition(position, transformed);

        float* destination = reinterpret_cast<float*>(output);
        destination[0] = transformed(0);
        destination[1] = transformed.getComponent<1>().getReal();
        destination[2] = transformed.getComponent<2>().getReal();
        output += outputStride;
        input += inputStride;
    }
    return HK_SUCCESS;
}
}   // namespace f4m_141e277f0

// @f4 0x141e279a0
namespace f4m_141e279a0 {
struct hclVectorBuffer
{
    void* m_bufferStart;
    hkUint32 m_numElements;
    hkUint8 m_stride;
    hkUint32 m_flags;
};

struct hclTriangleBuffer
{
    void* uiUnknown00; // meaning unknown
    hkUint32 uiUnknown08; // meaning unknown
    hkUint16 uiUnknown0C; // meaning unknown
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
};

class hclOperator : public hkReferencedObject
{
    hkStringPtr uiUnknown10; // meaning unknown
    hkUint32 uiUnknown18; // meaning unknown
};

class hclCopyVerticesOperator : public hclOperator
{
    hkUint32 m_inputBufferIdx;
    hkUint32 m_outputBufferIdx;
    hkUint32 m_numberOfVertices;
    hkUint32 m_startVertexIn;
    hkUint32 m_startVertexOut;

protected:
    hkResult _execute_float_PN(const hclBuffer& meshIn, const hclBuffer& meshOut) const;
};

// src: PC_PDB_2019 0x141e279a0
hkResult hclCopyVerticesOperator::_execute_float_PN(const hclBuffer& meshIn, const hclBuffer& meshOut) const
{
    const unsigned int startVertexIn = m_startVertexIn;
    hkMatrix4f transform;
    transform.setMulAffine(meshOut.m_meshFromWorld, meshIn.m_worldFromMesh);
    const unsigned int startVertexOut = m_startVertexOut;
    const hkUint8 inPositionStride = meshIn.m_positions.m_stride;
    const hkUint8 inNormalStride = meshIn.m_normals.m_stride;
    const hkUint8 outPositionStride = meshOut.m_positions.m_stride;
    const hkUint8 outNormalStride = meshOut.m_normals.m_stride;

    hkUint8* outPositions = reinterpret_cast<hkUint8*>(meshOut.m_positions.m_bufferStart) + startVertexOut * outPositionStride;
    const hkUint8* inPositions = reinterpret_cast<const hkUint8*>(meshIn.m_positions.m_bufferStart) + startVertexIn * inPositionStride;
    const hkUint8* inNormals = reinterpret_cast<const hkUint8*>(meshIn.m_normals.m_bufferStart) + startVertexIn * inNormalStride;
    hkUint8* outNormals = reinterpret_cast<hkUint8*>(meshOut.m_normals.m_bufferStart) + startVertexOut * outNormalStride;

    for (unsigned int i = 0; i < m_numberOfVertices; ++i)
    {
        const float* source = reinterpret_cast<const float*>(inPositions);
        hkVector4f position;
        position.set(source[0], source[1], source[2], 0.0f);
        transform.transformPosition(position, position);
        float* target = reinterpret_cast<float*>(outPositions);
        target[0] = position(0);
        target[1] = position(1);
        target[2] = position(2);
        outPositions += outPositionStride;

        const float* sourceNormal = reinterpret_cast<const float*>(inNormals);
        hkVector4f normal;
        normal.set(sourceNormal[0], sourceNormal[1], sourceNormal[2], 0.0f);
        transform.transformDirection(normal, normal);
        float* targetNormal = reinterpret_cast<float*>(outNormals);
        targetNormal[0] = normal(0);
        targetNormal[1] = normal(1);
        targetNormal[2] = normal(2);

        inPositions += inPositionStride;
        outNormals += outNormalStride;
        inNormals += inNormalStride;
    }

    return HK_SUCCESS;
}
}   // namespace f4m_141e279a0

// @f4 0x141e27c70
namespace f4m_141e27c70 {
// The strided-buffer job this Havok Cloth helper works on; only the fields it reads are known.
struct PositionTransformJob {
    void TransformPositions();

    int32_t sourceStride;      // 00
    const char* source;        // 08
    char unknown[0x20 - 0x10];
    int32_t destStride;        // 20
    char* dest;                // 28
    char unknown2[0x40 - 0x30];
    int32_t count;             // 40
    __m128 column0;            // 50
    __m128 column1;            // 60
    __m128 column2;            // 70
    __m128 translation;        // 80
};

// src: reasoned name. Transforms count positions from the source buffer by the affine matrix and writes them to the
// destination buffer, both walked with their own byte strides.
void PositionTransformJob::TransformPositions()
{
    int n = count;
    const char* src = source;
    char* dst = dest;
    if (n <= 0)
        return;
    const __m128 c0 = column0;
    const __m128 t = translation;
    const __m128 c1 = column1;
    const int64_t dstStride = destStride;
    const int64_t srcStride = sourceStride;
    const __m128 c2 = column2;
    for (int i = 0; i < n; ++i) {
        __m128 v = *(const __m128*)src;
        src += srcStride;
        __m128 result = _mm_add_ps(_mm_add_ps(_mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(v, v, 0x00), c0), t),
                                              _mm_mul_ps(_mm_shuffle_ps(v, v, 0x55), c1)),
                                   _mm_mul_ps(_mm_shuffle_ps(v, v, 0xAA), c2));
        *(__m128*)dst = result;
        dst += dstStride;
    }
}
}   // namespace f4m_141e27c70

// @f4 0x141e27de0
namespace f4m_141e27de0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
    uint8_t pad11[0x7];
    int m18; // +0x18
    uint8_t pad1c[0x4];
    void* m20; // +0x20
    int m28; // +0x28
    unsigned int m2c; // +0x2c
    void* m30; // +0x30
    int m38; // +0x38
    unsigned int m3c; // +0x3c
    void* m40; // +0x40
    int m48; // +0x48
    uint32_t m4c; // +0x4c
    void* m50; // +0x50
    int m58; // +0x58
    unsigned int m5c; // +0x5c
    void* m60; // +0x60
    int m68; // +0x68
    unsigned int m6c; // +0x6c
    void* m70; // +0x70
    int m78; // +0x78
    unsigned int m7c; // +0x7c
    int m80; // +0x80
    uint8_t pad84[0x4];
    uint8_t m88;
    uint8_t m88_hi; // +0x88
    unsigned char m8a; // +0x8a
};

extern unsigned char DAT_142e858f8[];
extern unsigned char DAT_142e8f248[];
void FUN_1414b0120(void*, int);
void FUN_1414b01e0(void*, const char*);

void* FUN_141e27de0(Object* apArg1)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m0 = DAT_142e858f8;
    FUN_1414b0120(&apArg1->m10, 0);
    apArg1->m18 = 0xc;
    apArg1->m0 = DAT_142e8f248;
    (&apArg1->m2c)[0] = 0x80000000;
    apArg1->m20 = 0;
    apArg1->m28 = 0;
    apArg1->m30 = 0;
    apArg1->m38 = 0;
    (&apArg1->m3c)[0] = 0x80000000;
    apArg1->m40 = 0;
    apArg1->m48 = 0;
    apArg1->m4c = 0x80000000;
    apArg1->m50 = 0;
    apArg1->m58 = 0;
    apArg1->m5c = 0x80000000;
    apArg1->m60 = 0;
    apArg1->m68 = 0;
    apArg1->m6c = 0x80000000;
    apArg1->m70 = 0;
    apArg1->m78 = 0;
    apArg1->m7c = 0x80000000;
    (&apArg1->m80)[0] = 0;
    (&apArg1->m88)[0] = 0x1; apArg1->m88_hi = 0x1;
    apArg1->m8a = 1;
    FUN_1414b01e0(&apArg1->m10, "Update All Vertex Frames");
    return apArg1;
}
}   // namespace f4m_141e27de0

// @f4 0x141e27eb0
namespace f4m_141e27eb0 {
class hclUpdateAllVertexFramesOperator;

unsigned int FUN_141e27eb0(const hclUpdateAllVertexFramesOperator*)
{
    return 0x1u;
}
}   // namespace f4m_141e27eb0

// @f4 0x141e27ec0
namespace f4m_141e27ec0 {
extern "C" float DAT_142c5a81c;

struct Cls_141e27ec0 {
    uint8_t unk00[0x28];
    int32_t unk28;
    uint8_t unk2c[0xc];
    int32_t unk38;
    uint8_t unk3c[0xc];
    int32_t unk48;
    uint8_t unk4c[0xc];
    int32_t unk58;
    uint8_t unk5c[0xc];
    int32_t unk68;
    uint8_t unk6c[0xc];
    int32_t unk78;
    uint8_t unk7c[8];
    int32_t unk84;
    uint8_t unk88;
    uint8_t unk89;
    uint8_t unk8a;
};

extern "C" uint8_t* FUN_141e27ec0(Cls_141e27ec0* self, uint8_t* out)
{
    float scale = DAT_142c5a81c;
    uint32_t r8d = 0;
    uint32_t r10d = 0;
    if (self->unk88 != 0) {
        int32_t eax = self->unk28;
        int32_t r8v = self->unk84 + 0x500;
        int32_t r9d = eax + r8v * 8;
        int32_t eax2 = self->unk38;
        int32_t r8w = eax2 + r9d * 2;
        r8d = static_cast<uint32_t>(static_cast<int32_t>(static_cast<float>(r8w) * scale));
    }
    if (self->unk89 != 0) {
        int32_t eax = self->unk68 + self->unk58 + self->unk48;
        int32_t edx = eax * 4 + 0x7400;
        if (self->unk8a != 0) {
            int32_t eax2 = self->unk78;
            edx = edx + eax2 * 4;
            edx += 0x2800;
        }
        r10d = static_cast<uint32_t>(static_cast<int32_t>(static_cast<float>(edx) * scale));
    }
    if (static_cast<int32_t>(r8d) > static_cast<int32_t>(r10d)) {
        r10d = r8d;
    }
    *out = (r10d <= 0x1e000U) ? 1 : 0;
    return out;
}
}   // namespace f4m_141e27ec0

// @f4 0x141e27f70
namespace f4m_141e27f70 {
struct hclBufferUsage;

void FUN_141fb0710(hclBufferUsage* usage, uint32_t bufferIndex);
void FUN_141fb0540(hclBufferUsage* usage, uint32_t bufferIndex, uint32_t component);
void FUN_141fb0600(hclBufferUsage* usage, uint32_t bufferIndex, uint32_t component);

// src: RTTI (class name)
class hclUpdateAllVertexFramesOperator {
public:
    void registerBufferUsage(hclBufferUsage* usage) const;

    char base[0x80];
    uint32_t bufferIdx;
    uint32_t pad84;
    bool updateNormals;
    bool updateTangents;
    bool updateBiTangents;
};

// src: reasoned name (virtual slot 7: declares which buffer components the operator reads and writes)
void hclUpdateAllVertexFramesOperator::registerBufferUsage(hclBufferUsage* usage) const
{
    if (updateNormals) {
        FUN_141fb0710(usage, bufferIdx);
        FUN_141fb0540(usage, bufferIdx, 0);
        FUN_141fb0600(usage, bufferIdx, 1);
    }
    if (updateTangents) {
        FUN_141fb0540(usage, bufferIdx, 0);
        FUN_141fb0540(usage, bufferIdx, 1);
        FUN_141fb0600(usage, bufferIdx, 2);
    }
    if (updateBiTangents) {
        FUN_141fb0540(usage, bufferIdx, 0);
        FUN_141fb0540(usage, bufferIdx, 1);
        FUN_141fb0600(usage, bufferIdx, 3);
    }
}
}   // namespace f4m_141e27f70
