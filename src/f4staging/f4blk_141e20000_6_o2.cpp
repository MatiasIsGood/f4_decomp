// src/f4staging/f4blk_141e20000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>
#include <xmmintrin.h>

// @f4 0x141e26140
namespace f4m_141e26140 {
struct hclVectorBuffer
{
    hkVector4f* uiUnknown00; // meaning unknown
    hkUint32 uiUnknown08; // meaning unknown
    hkUint8 uiUnknown0C; // meaning unknown
    hkUint32 uiUnknown10; // meaning unknown
};

struct hclTriangleBuffer
{
    void* uiUnknown00; // meaning unknown
    hkUint32 uiUnknown08; // meaning unknown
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

class hclGatherAllVerticesOperator : public hclOperator
{
    hkArray<short, hkContainerHeapAllocator> m_vertexInputFromVertexOutput;

protected:
    void _execute_simd_PN(const hclBuffer& meshIn, const hclBuffer& meshOut) const;
};

// src: PC_PDB_2019 0x141e26140
void hclGatherAllVerticesOperator::_execute_simd_PN(const hclBuffer& meshIn, const hclBuffer& meshOut) const
{
    const unsigned int count = m_vertexInputFromVertexOutput.getSize();
    const hkVector4f* positions = meshIn.m_positions.uiUnknown00;
    const hkVector4f* normals = meshIn.m_normals.uiUnknown00;
    const hkUint8 positionStride = meshIn.m_positions.uiUnknown0C;
    const hkUint8 normalStride = meshIn.m_normals.uiUnknown0C;
    hkVector4f* outPositions = meshOut.m_positions.uiUnknown00;
    hkVector4f* outNormals = meshOut.m_normals.uiUnknown00;

    hkMatrix4f transform;
    transform.setMulAffine(meshOut.m_meshFromWorld, meshIn.m_worldFromMesh);

    const hkUint8 outPositionStride = meshOut.m_positions.uiUnknown0C;
    const hkUint8 outNormalStride = meshOut.m_normals.uiUnknown0C;
    for (unsigned int i = 0; i < count; ++i)
    {
        const int vertex = m_vertexInputFromVertexOutput[i];
        if (vertex >= 0)
        {
            const hkVector4f* position = hkAddByteOffset(positions, vertex * positionStride);
            transform.transformPosition(*position, *outPositions);
            const hkVector4f* normal = hkAddByteOffset(normals, vertex * normalStride);
            transform.transformDirection(*normal, *outNormals);
        }
        outPositions = hkAddByteOffset(outPositions, outPositionStride);
        outNormals = hkAddByteOffset(outNormals, outNormalStride);
    }
}
}   // namespace f4m_141e26140

// @f4 0x141e26340
namespace f4m_141e26340 {
// Buffer member names below are inferred from setup and use.
struct hclVectorBuffer
{
    hkVector4f* vectors;
    hkUint32 numVectors;
    hkUint8 strideBytes;
    hkUint32 bufferFlags;
};

struct hclTriangleBuffer
{
    void* triangles;
    hkUint32 numTriangles;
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
    hkStringPtr operatorName; // Inferred from construction with the operator name.
    hkUint32 operatorKind; // Inferred from the CPU dispatcher.
};

class hclGatherAllVerticesOperator : public hclOperator
{
    hkArray<short, hkContainerHeapAllocator> m_vertexInputFromVertexOutput;
    hkUint32 m_inputBufferIdx;
    hkUint32 m_outputBufferIdx;
    hkBool m_gatherNormals;
    hkBool m_partialGather;

protected:
    void _execute_float_P(const hclBuffer& meshIn, const hclBuffer& meshOut) const;
};

// src: PC_PDB_2019 0x141e26340
void hclGatherAllVerticesOperator::_execute_float_P(const hclBuffer& meshIn, const hclBuffer& meshOut) const
{
    const unsigned int count = m_vertexInputFromVertexOutput.getSize();
    const hkUint8* inPositions = reinterpret_cast<const hkUint8*>(meshIn.m_positions.vectors);
    const hkUint8 inStride = meshIn.m_positions.strideBytes;
    hkUint8* outPositions = reinterpret_cast<hkUint8*>(meshOut.m_positions.vectors);
    const hkUint8 outStride = meshOut.m_positions.strideBytes;

    hkMatrix4f transform;
    transform.setMulAffine(meshOut.m_meshFromWorld, meshIn.m_worldFromMesh);

    for (unsigned int i = 0; i < count; ++i)
    {
        const int input = m_vertexInputFromVertexOutput[i];
        if (input >= 0)
        {
            const float* source = reinterpret_cast<const float*>(inPositions + input * inStride);
            hkVector4f position;
            position.set(source[0], source[1], source[2], 0.0f);
            transform.transformPosition(position, position);
            float* target = reinterpret_cast<float*>(outPositions);
            target[0] = position(0);
            target[1] = position(1);
            target[2] = position(2);
        }
        outPositions += outStride;
    }
}
}   // namespace f4m_141e26340

// @f4 0x141e264f0
namespace f4m_141e264f0 {
struct hclVectorBuffer {
  void *m_bufferStart;
  unsigned m_numElements;
  hkUint8 m_stride;
  unsigned m_flags;
};
struct hclTriangleBuffer {
  const void *m_bufferStart;
  unsigned m_numElements;
  hkUint8 m_stride;
  hkBool m_use16BitsIndices;
};
class hclBuffer : public hkReferencedObject {
public:
  hclVectorBuffer m_positions;
  hclTriangleBuffer m_triangles;
  hclVectorBuffer m_normals, m_tangents, m_biTangents;
  hkMatrix4f m_worldFromMesh, m_meshFromWorld;
};
enum hclOperatorType {};
class hclOperator : public hkReferencedObject {
protected:
  hkStringPtr m_name;
  hkEnum<hclOperatorType, unsigned> m_type;
};
class hclGatherAllVerticesOperator : public hclOperator {
protected:
  hkArray<short> m_vertexInputFromVertexOutput;
  void _execute_float_PN(const hclBuffer &, const hclBuffer &) const;
};

// src: PC_PDB_2019 0x141e264f0
void hclGatherAllVerticesOperator::_execute_float_PN(const hclBuffer &meshIn,
                                                     const hclBuffer &meshOut) const {
  const char *positions = static_cast<const char *>(meshIn.m_positions.m_bufferStart);
  const char *normals = static_cast<const char *>(meshIn.m_normals.m_bufferStart);
  hkUint8 positionStride = meshIn.m_positions.m_stride, normalStride = meshIn.m_normals.m_stride;
  char *outPosition = static_cast<char *>(meshOut.m_positions.m_bufferStart);
  char *outNormal = static_cast<char *>(meshOut.m_normals.m_bufferStart);
  hkUint8 outPositionStride = meshOut.m_positions.m_stride, outNormalStride = meshOut.m_normals.m_stride;
  hkMatrix4f outputFromInput;
  outputFromInput.setMulAffine(meshOut.m_meshFromWorld, meshIn.m_worldFromMesh);
  unsigned count = m_vertexInputFromVertexOutput.getSize();
  for (unsigned i = 0; i < count; ++i) {
    int input = m_vertexInputFromVertexOutput[i];
    if (input >= 0) {
      const float *p = reinterpret_cast<const float *>(positions + input * positionStride);
      hkVector4f position, transformed;
      position.set(p[0], p[1], p[2], 0.0f);
      outputFromInput.transformPosition(position, transformed);
      float *destPosition = reinterpret_cast<float *>(outPosition);
      destPosition[0] = transformed(0);
      destPosition[1] = transformed(1);
      destPosition[2] = transformed(2);

      const float *n = reinterpret_cast<const float *>(normals + input * normalStride);
      hkVector4f normal;
      normal.set(n[0], n[1], n[2], 0.0f);
      outputFromInput.transformDirection(normal, transformed);
      float *destNormal = reinterpret_cast<float *>(outNormal);
      destNormal[0] = transformed(0);
      destNormal[1] = transformed(1);
      destNormal[2] = transformed(2);
    }
    outPosition += outPositionStride;
    outNormal += outNormalStride;
  }
}
}   // namespace f4m_141e264f0

// @f4 0x141e26760
namespace f4m_141e26760 {
struct Object;

struct Member10_Object
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	unsigned int u8;
	char pad0c[0x4];
	Member10_Object k10;
	unsigned int u18;
};

extern void* DAT_142e858f8[];
void FUN_1414b0120(void*, unsigned int);

Object* FUN_141e26760(Object* apThis, unsigned int auiArg1)
{
	apThis->u8 = 0xffff0001;
	apThis->pVtable = DAT_142e858f8;
	FUN_1414b0120(&apThis->k10, 0);
	apThis->u18 = (unsigned int)auiArg1;
	return apThis;
}
}   // namespace f4m_141e26760

// @f4 0x141e267b0
namespace f4m_141e267b0 {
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
    uint8_t pad30[0x8];
    unsigned char m38; // +0x38
};

extern unsigned char DAT_142e858f8[];
extern unsigned char DAT_142e88738[];
void FUN_1414b0120(void*, int);
void FUN_1414b01e0(void*, const char*);

void* FUN_141e267b0(Object* apArg1)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m0 = DAT_142e858f8;
    FUN_1414b0120(&apArg1->m10, 0);
    (&apArg1->m18)[0] = 3;
    apArg1->m0 = DAT_142e88738;
    apArg1->m2c = 0x80000000;
    apArg1->m20 = 0;
    apArg1->m28 = 0;
    FUN_1414b01e0(&apArg1->m10, "Gather Some Vertices");
    apArg1->m38 = 0;
    return apArg1;
}
}   // namespace f4m_141e267b0

// @f4 0x141e26830
namespace f4m_141e26830 {
class hclGatherSomeVerticesOperator;

unsigned int FUN_141e26830(const hclGatherSomeVerticesOperator*)
{
    return 0x1u;
}
}   // namespace f4m_141e26830

// @f4 0x141e26840
namespace f4m_141e26840 {
// A small object whose first byte is a flag.
struct FlagByte
{
    unsigned char flag;
};

// src: reasoned name (sets the flag on the second argument and returns it).
FlagByte* FUN_141e26840(void* unused, FlagByte* target)
{
    target->flag = 1;
    return target;
}
}   // namespace f4m_141e26840

// @f4 0x141e26850
namespace f4m_141e26850 {
struct hclBufferUsageTracker {
};

extern "C" void FUN_141fb0650(hclBufferUsageTracker* tracker, uint32_t bufferIdx, uint32_t vertexIdx, uint32_t component);
extern "C" void FUN_141fb06c0(hclBufferUsageTracker* tracker, uint32_t bufferIdx, uint32_t vertexIdx, uint32_t component);

struct VertexPair {
    uint16_t a;
    uint16_t b;
};

struct hclGatherSomeVerticesOperator {
    uint64_t pad0;
    uint64_t pad1;
    uint64_t pad2;
    uint64_t pad3;
    VertexPair* m_data;
    int32_t m_size;
    uint32_t pad4;
    uint32_t m_inputBufferIdx;
    uint32_t m_outputBufferIdx;
    uint8_t m_gatherNormals;

    void FUN_141e26850(hclBufferUsageTracker& tracker) const;
};

void hclGatherSomeVerticesOperator::FUN_141e26850(hclBufferUsageTracker& tracker) const
{
    for (int32_t i = 0; i < m_size; ++i)
    {
        uint32_t a = m_data[i].a;
        uint32_t b = m_data[i].b;
        FUN_141fb0650(&tracker, m_inputBufferIdx, a, 0);
        FUN_141fb06c0(&tracker, m_outputBufferIdx, b, 0);
        if (m_gatherNormals)
        {
            FUN_141fb0650(&tracker, m_inputBufferIdx, a, 1);
            FUN_141fb06c0(&tracker, m_outputBufferIdx, b, 1);
        }
    }
}
}   // namespace f4m_141e26850

// @f4 0x141e26910
namespace f4m_141e26910 {
class hclGatherSomeVerticesOperator;

// src: RTTI (slot 8 of hclGatherSomeVerticesOperator's vtable); the function's name is not known. It does nothing (an empty virtual function).
void FUN_141e26910(hclGatherSomeVerticesOperator* object)
{
}
}   // namespace f4m_141e26910

// @f4 0x141e26920
namespace f4m_141e26920 {
extern "C" unsigned long DAT_145b02f18;
extern "C" char DAT_142c630d0[];
extern "C" __declspec(dllimport) void* TlsGetValue(unsigned long index);

struct hkVector4 {
    float m_x, m_y, m_z, m_w;
};

struct hkVectorStorage {
    hkVector4* m_data;
    unsigned int m_size;
    unsigned int m_capacity;
};

struct hclVectorBuffer {
    hkVectorStorage m_storage;
    unsigned char m_storageType;
    unsigned char m_padding[7];
};

struct hclTriangleBuffer {
    void* m_data;
    unsigned int m_size;
    unsigned int m_capacity;
};

class hclBuffer {
public:
    unsigned char m_base[16];
    hclVectorBuffer m_positions;
    hclTriangleBuffer m_triangles;
    hclVectorBuffer m_normals;
};

struct ProfileEvent {
    char const* m_name;
    unsigned int m_ticks;
};

struct ThreadProfile {
    void* m_reserved0;
    unsigned char* m_write;
    void* m_reserved10;
    unsigned char* m_end;
};

class hclGatherSomeVerticesOperator {
public:
    void executeCpu(hclBuffer const& meshIn, hclBuffer& meshOut) const;

protected:
    void _execute_float_P(hclBuffer const& meshIn, hclBuffer const& meshOut) const;
    void _execute_float_PN(hclBuffer const& meshIn, hclBuffer const& meshOut) const;
    void _execute_simd_P(hclBuffer const& meshIn, hclBuffer const& meshOut) const;
    void _execute_simd_PN(hclBuffer const& meshIn, hclBuffer const& meshOut) const;

    unsigned char m_opaque[56];
    unsigned char m_gatherNormals;
};

// src: PC_PDB_2019 0x141e26920
void hclGatherSomeVerticesOperator::executeCpu(hclBuffer const& meshIn, hclBuffer& meshOut) const
{
    ThreadProfile* profile = reinterpret_cast<ThreadProfile*>(TlsGetValue(DAT_145b02f18));
    unsigned char* write = profile->m_write;
    if (write < profile->m_end) {
        ProfileEvent* event = reinterpret_cast<ProfileEvent*>(write);
        event->m_name = "TtGather Some Vertices";
        unsigned int ticks = static_cast<unsigned int>(__rdtsc());
        memcpy(&event->m_ticks, &ticks, sizeof(ticks));
        profile->m_write = write + sizeof(ProfileEvent);
    }

    if (m_gatherNormals) {
        if (meshIn.m_normals.m_storage.m_data && meshOut.m_normals.m_storage.m_data) {
            if ((meshIn.m_positions.m_storageType & 1) && (meshIn.m_normals.m_storageType & 1) &&
                (meshOut.m_positions.m_storageType & 1) && (meshOut.m_normals.m_storageType & 1))
                _execute_simd_PN(meshIn, meshOut);
            else
                _execute_float_PN(meshIn, meshOut);
        } else {
            if ((meshIn.m_positions.m_storageType & 1) && (meshOut.m_positions.m_storageType & 1))
                _execute_simd_P(meshIn, meshOut);
            else
                _execute_float_P(meshIn, meshOut);
        }
    } else {
        if ((meshIn.m_positions.m_storageType & 1) && (meshOut.m_positions.m_storageType & 1))
            _execute_simd_P(meshIn, meshOut);
        else
            _execute_float_P(meshIn, meshOut);
    }

    write = profile->m_write;
    if (write < profile->m_end) {
        ProfileEvent* event = reinterpret_cast<ProfileEvent*>(write);
        event->m_name = DAT_142c630d0;
        event->m_ticks = static_cast<unsigned int>(__rdtsc());
        profile->m_write = write + sizeof(ProfileEvent);
    }
}
}   // namespace f4m_141e26920

// @f4 0x141e26a30
namespace f4m_141e26a30 {
struct hclVectorBuffer {
    char* m_start;
    unsigned int m_numElements;
    unsigned char m_stride;
    unsigned char m_elementType;
    unsigned char m_numComponents;
    hkBool m_isOwned;
    void* m_buffer;
};
struct hclTriangleBuffer {
    void* m_start;
    unsigned int m_numElements;
    unsigned int m_stride;
};
class hclBuffer : public hkReferencedObject {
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
class hclOperator : public hkReferencedObject {
public:
    hkStringPtr m_name;
    unsigned int m_type;
    unsigned int m_userId;
};
class hclGatherSomeVerticesOperator : public hclOperator {
public:
    struct VertexPair {
        unsigned short m_inputVertex;
        unsigned short m_outputVertex;
    };
    hkArray<VertexPair, hkContainerHeapAllocator> m_vertexPairs;
    unsigned int m_inputBufferIdx;
    unsigned int m_outputBufferIdx;
    hkBool m_gatherNormals;
protected:
    void _execute_float_P(const hclBuffer& meshIn, const hclBuffer& meshOut) const;
};
// src: PC_PDB_2019 0x141e26a30
void hclGatherSomeVerticesOperator::_execute_float_P(const hclBuffer& meshIn, const hclBuffer& meshOut) const {
    const unsigned int numPairs=m_vertexPairs.getSize();
    hkMatrix4f meshOutFromMeshIn;
    meshOutFromMeshIn.setMulAffine(meshOut.m_meshFromWorld, meshIn.m_worldFromMesh);
    const char* inputPositions=meshIn.m_positions.m_start;
    char* outputPositions=meshOut.m_positions.m_start;
    if (numPairs) {
        const unsigned int inputStride=meshIn.m_positions.m_stride;
        const unsigned int outputStride=meshOut.m_positions.m_stride;
        for (unsigned int pairIndex=0; pairIndex<numPairs; ++pairIndex) {
            const VertexPair& pair=m_vertexPairs[pairIndex];
            const float* input=reinterpret_cast<const float*>(inputPositions+pair.m_inputVertex*inputStride);
            float* output=reinterpret_cast<float*>(outputPositions+pair.m_outputVertex*outputStride);
            hkVector4f position, transformed;
            position.set(input[0],input[1],input[2],0.0f);
            meshOutFromMeshIn.transformPosition(position, transformed);
            output[0]=transformed(0);
            output[1]=transformed(1);
            output[2]=transformed(2);
        }
    }
}
}   // namespace f4m_141e26a30

// @f4 0x141e26bf0
namespace f4m_141e26bf0 {
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUint64;
typedef int hkInt32;

struct hkBool {
    char m_bool;
};

struct hkVector4f {
    __m128 m_quad;

    inline void load3(const float* p) {
        m_quad = _mm_set_ps(0.0f, p[2], p[1], p[0]);
    }

    inline void store3(float* p) const {
        p[0] = _mm_cvtss_f32(m_quad);
        p[1] = _mm_cvtss_f32(_mm_shuffle_ps(m_quad, m_quad, 0x55));
        p[2] = _mm_cvtss_f32(_mm_shuffle_ps(m_quad, m_quad, 0xaa));
    }
};

struct hkMatrix4f {
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
    hkVector4f m_col3;

    inline hkVector4f transformDirection(const hkVector4f& d) const {
        hkVector4f out;
        __m128 vx = _mm_shuffle_ps(d.m_quad, d.m_quad, 0x00);
        __m128 vy = _mm_shuffle_ps(d.m_quad, d.m_quad, 0x55);
        __m128 vz = _mm_shuffle_ps(d.m_quad, d.m_quad, 0xaa);
        out.m_quad = _mm_add_ps(_mm_add_ps(_mm_mul_ps(vx, m_col0.m_quad), _mm_mul_ps(vy, m_col1.m_quad)), _mm_mul_ps(vz, m_col2.m_quad));
        return out;
    }

    inline hkVector4f transformPosition(const hkVector4f& p) const {
        hkVector4f out;
        __m128 vx = _mm_shuffle_ps(p.m_quad, p.m_quad, 0x00);
        __m128 vy = _mm_shuffle_ps(p.m_quad, p.m_quad, 0x55);
        __m128 vz = _mm_shuffle_ps(p.m_quad, p.m_quad, 0xaa);
        out.m_quad = _mm_add_ps(_mm_add_ps(_mm_add_ps(_mm_mul_ps(vx, m_col0.m_quad), m_col3.m_quad), _mm_mul_ps(vy, m_col1.m_quad)), _mm_mul_ps(vz, m_col2.m_quad));
        return out;
    }

    inline void setMul(const hkMatrix4f& a, const hkMatrix4f& b) {
        hkVector4f c0 = a.transformDirection(b.m_col0);
        hkVector4f c1 = a.transformDirection(b.m_col1);
        hkVector4f c2 = a.transformDirection(b.m_col2);
        hkVector4f c3 = a.transformPosition(b.m_col3);
        m_col0 = c0;
        m_col1 = c1;
        m_col2 = c2;
        m_col3 = c3;
    }
};

struct hclVectorBuffer {
    void* m_data;
    hkUint32 m_numElements;
    hkUint8 m_stride;
    hkUint8 m_unk0D;
    hkUint16 m_unk0E;
    hkUint64 m_unk10;
};

struct hclTriangleBuffer {
    void* m_data;
    hkUint64 m_unk08;
};

class hkReferencedObject {
public:
    void* m_vtable;
    hkUint32 m_memSizeAndRefCount;
    hkUint32 m_pad0C;
};

class hclBuffer : public hkReferencedObject {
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

class hclOperator : public hkReferencedObject {
public:
    hkUint64 m_unk10;
    hkUint64 m_unk18;
};

class hclGatherSomeVerticesOperator : public hclOperator {
public:
    struct VertexPair {
        hkUint16 m_indexInput;
        hkUint16 m_indexOutput;
    };

    VertexPair* m_vertexPairsData;
    hkInt32 m_vertexPairsSize;
    hkInt32 m_vertexPairsCapacityAndFlags;
    hkUint32 m_inputBufferIdx;
    hkUint32 m_outputBufferIdx;
    hkBool m_gatherNormals;

protected:
    void _execute_float_PN(const hclBuffer& meshIn, const hclBuffer& meshOut) const;
};

// src: PC_PDB_2019 0x141e26bf0
void hclGatherSomeVerticesOperator::_execute_float_PN(const hclBuffer& meshIn, const hclBuffer& meshOut) const
{
    const hkUint8* posIn = static_cast<const hkUint8*>(meshIn.m_positions.m_data);
    const hkUint8* normIn = static_cast<const hkUint8*>(meshIn.m_normals.m_data);
    hkUint8* posOut = static_cast<hkUint8*>(meshOut.m_positions.m_data);
    hkUint8* normOut = static_cast<hkUint8*>(meshOut.m_normals.m_data);

    hkMatrix4f outFromIn;
    outFromIn.setMul(meshOut.m_meshFromWorld, meshIn.m_worldFromMesh);

    const hkUint32 numPairs = static_cast<hkUint32>(m_vertexPairsSize);
    if (numPairs != 0) {
        const hkUint8 posInStride = meshIn.m_positions.m_stride;
        const hkUint8 normOutStride = meshOut.m_normals.m_stride;
        const hkUint8 normInStride = meshIn.m_normals.m_stride;
        const hkUint8 posOutStride = meshOut.m_positions.m_stride;

        for (hkUint32 i = 0; i < numPairs; ++i) {
            const hkUint32 inIdx = reinterpret_cast<const hkUint16*>(m_vertexPairsData)[i * 2];
            const hkUint32 outIdx = reinterpret_cast<const hkUint16*>(m_vertexPairsData)[i * 2 + 1];

            const float* inPos = reinterpret_cast<const float*>(posIn + posInStride * inIdx);
            const float* inNorm = reinterpret_cast<const float*>(normIn + normInStride * inIdx);
            float* outPos = reinterpret_cast<float*>(posOut + posOutStride * outIdx);
            float* outNorm = reinterpret_cast<float*>(normOut + outIdx * normOutStride);

            hkVector4f pos;
            pos.load3(inPos);
            hkVector4f newPos = outFromIn.transformPosition(pos);
            newPos.store3(outPos);

            hkVector4f norm;
            norm.load3(inNorm);
            hkVector4f newNorm = outFromIn.transformDirection(norm);
            newNorm.store3(outNorm);
        }
    }
}
}   // namespace f4m_141e26bf0

// @f4 0x141e26e50
namespace f4m_141e26e50 {
// Buffer member names below are inferred from setup and use.
struct hclVectorBuffer
{
    hkVector4f* vectors;
    hkUint32 numVectors;
    hkUint8 strideBytes;
    hkUint32 bufferFlags;
};

struct hclTriangleBuffer
{
    void* triangles;
    hkUint32 numTriangles;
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
    hkStringPtr operatorName; // Inferred from construction with the operator name.
    hkUint32 operatorKind; // Inferred from the CPU dispatcher.
};

class hclGatherSomeVerticesOperator : public hclOperator
{
    struct VertexPair
    {
        hkUint16 inputIndex;
        hkUint16 outputIndex;
    };

    hkArray<VertexPair> m_vertexPairs;

protected:
    void _execute_simd_P(const hclBuffer& meshIn, const hclBuffer& meshOut) const;
};

// src: PC_PDB_2019 0x141e26e50
void hclGatherSomeVerticesOperator::_execute_simd_P(const hclBuffer& meshIn, const hclBuffer& meshOut) const
{
    hkMatrix4f transform;
    transform.setMulAffine(meshOut.m_meshFromWorld, meshIn.m_worldFromMesh);

    const hkVector4f* inPositions = meshIn.m_positions.vectors;
    hkVector4f* outPositions = meshOut.m_positions.vectors;
    const hkUint8 inPositionStride = meshIn.m_positions.strideBytes;
    const hkUint8 outPositionStride = meshOut.m_positions.strideBytes;
    const unsigned int count = m_vertexPairs.getSize();

    for (unsigned int i = 0; i < count; ++i)
    {
        const VertexPair& pair = m_vertexPairs[i];
        transform.transformPosition(*hkAddByteOffset(inPositions, hkUint32(inPositionStride * pair.inputIndex)),
                                    *hkAddByteOffset(outPositions, hkUint32(outPositionStride * pair.outputIndex)));
    }
}
}   // namespace f4m_141e26e50

// @f4 0x141e26fe0
namespace f4m_141e26fe0 {
struct hclVectorBuffer {
  void *m_bufferStart;
  unsigned m_numElements;
  hkUint8 m_stride;
  unsigned m_flags;
};
struct hclTriangleBuffer {
  const void *m_bufferStart;
  unsigned m_numElements;
  hkUint8 m_stride;
  hkBool m_use16BitsIndices;
};
class hclBuffer : public hkReferencedObject {
public:
  hclVectorBuffer m_positions;
  hclTriangleBuffer m_triangles;
  hclVectorBuffer m_normals, m_tangents, m_biTangents;
  hkMatrix4f m_worldFromMesh, m_meshFromWorld;
};
enum hclOperatorType {};
class hclOperator : public hkReferencedObject {
protected:
  hkStringPtr m_name;
  hkEnum<hclOperatorType, unsigned> m_type;
};
class hclGatherSomeVerticesOperator : public hclOperator {
protected:
  struct VertexPair {
    hkUint16 m_indexInput;
    hkUint16 m_indexOutput;
  };
  hkArray<VertexPair> m_vertexPairs;
  void _execute_simd_PN(const hclBuffer &, const hclBuffer &) const;
};

// src: PC_PDB_2019 0x141e26fe0
void hclGatherSomeVerticesOperator::_execute_simd_PN(const hclBuffer &meshIn,
                                                       const hclBuffer &meshOut) const {
  const char *inPosition = static_cast<const char *>(meshIn.m_positions.m_bufferStart);
  const char *inNormal = static_cast<const char *>(meshIn.m_normals.m_bufferStart);
  char *outPosition = static_cast<char *>(meshOut.m_positions.m_bufferStart);
  char *outNormal = static_cast<char *>(meshOut.m_normals.m_bufferStart);
  hkUint8 inPositionStride = meshIn.m_positions.m_stride;
  hkUint8 inNormalStride = meshIn.m_normals.m_stride;
  hkUint8 outPositionStride = meshOut.m_positions.m_stride;
  hkUint8 outNormalStride = meshOut.m_normals.m_stride;
  hkMatrix4f outputFromInput;
  outputFromInput.setMulAffine(meshOut.m_meshFromWorld, meshIn.m_worldFromMesh);
  unsigned count = m_vertexPairs.getSize();
  for (unsigned i = 0; i < count; ++i) {
    unsigned input = m_vertexPairs[i].m_indexInput;
    unsigned output = m_vertexPairs[i].m_indexOutput;
    const hkVector4f &position = *reinterpret_cast<const hkVector4f *>(inPosition + input * inPositionStride);
    hkVector4f &destPosition = *reinterpret_cast<hkVector4f *>(outPosition + output * outPositionStride);
    outputFromInput.transformPosition(position, destPosition);
    const hkVector4f &normal = *reinterpret_cast<const hkVector4f *>(inNormal + input * inNormalStride);
    hkVector4f &destNormal = *reinterpret_cast<hkVector4f *>(outNormal + output * outNormalStride);
    outputFromInput.transformDirection(normal, destNormal);
  }
}
}   // namespace f4m_141e26fe0
