// src/f4staging/f4blk_141e60000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <intrin.h>
#include <emmintrin.h>
#include <xmmintrin.h>

// @f4 0x141e60060
namespace f4m_141e60060 {
extern "C" {
    extern void* DAT_142e864d8[];
    void __fastcall FUN_141f80260(void* p, uint32_t id);
    void __fastcall FUN_1414b01e0(void* dst, const char* s);
}

struct _141e60060_Arr {
    void* data;
    uint32_t size;
    uint32_t cap;
    _141e60060_Arr() : data(0), size(0), cap(0x80000000u) {}
};

struct _141e60060_Base {
    void* vtbl;
    uint8_t pad08[8];
    uint8_t nameSlot[0x80];
    _141e60060_Base(uint32_t id) { FUN_141f80260(this, id); }
};

struct _141e60060_Mid : public _141e60060_Base {
    _141e60060_Mid(uint32_t id) : _141e60060_Base(id) {
        vtbl = DAT_142e864d8;
    }
};

struct _141e60060_Op : public _141e60060_Mid {
    _141e60060_Arr a1;
    _141e60060_Arr a2;

    // Constructs mesh operator with identifier, empty arrays, and operator name.
    // src: reasoned name
    _141e60060_Op();
};

_141e60060_Op::_141e60060_Op() : _141e60060_Mid(0x12) {
    FUN_1414b01e0(nameSlot, "Bone-Space Skin Operator (P)");
}
}   // namespace f4m_141e60060

// @f4 0x141e60190
namespace f4m_141e60190 {
class hclBoneSpaceSkinPOperator;

unsigned int FUN_141e60190(const hclBoneSpaceSkinPOperator*)
{
    return 0x1u;
}
}   // namespace f4m_141e60190

// @f4 0x141e601a0
namespace f4m_141e601a0 {
unsigned char* FUN_141e601a0(const void* context, unsigned char* value)
{
    *value = 0x1u;
    return value;
}
}   // namespace f4m_141e601a0

// @f4 0x141e601b0
namespace f4m_141e601b0 {
void FUN_141fb2580(void* target, void* arg, uint32_t count, uint32_t flags);

class hclBoneSpaceSkinPOperator
{
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void FUN_141e601b0(void* arg);

    char pad08[0x28];
    uint32_t count;         // 0x30
    char pad34[4];
    char data[1];           // 0x38
};

void hclBoneSpaceSkinPOperator::FUN_141e601b0(void* arg)
{
    FUN_141fb2580(data, arg, count, 0);
}
}   // namespace f4m_141e601b0

// @f4 0x141e601d0
namespace f4m_141e601d0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern unsigned long DAT_145b02f18;

struct hkMonitorStreamTimerCommand {
    const char* m_commandAndMonitor;
    uint32_t m_time0;
    uint32_t m_pad;
};

struct hkMonitorStream {
    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinus16;

    void setTimer(const char* name) {
        if (m_end < m_capacityMinus16) {
            hkMonitorStreamTimerCommand* cmd = reinterpret_cast<hkMonitorStreamTimerCommand*>(m_end);
            cmd->m_commandAndMonitor = name;
            cmd->m_time0 = static_cast<uint32_t>(__rdtsc());
            m_end = reinterpret_cast<char*>(cmd + 1);
        }
    }
};

class hclBoneSpaceDeformer {
public:
    struct LocalBlockP;
    struct LocalBlockUnpackedP;
};

namespace hclNSBoneSpaceDeformer {
    struct PackedBlockData;
    struct UnpackedBlockData;
    struct FloatComponent;
    struct SIMDComponent;
    struct IgnoreComponent;
}

class hclTransformSet;

struct hclVectorBuffer {
    uint8_t pad00[0x10];
    uint8_t m_flags;
    uint8_t pad11[0x07];
};

class hclBuffer {
public:
    uint8_t pad00[0x10];
    hclVectorBuffer m_positions;
};

template <class T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hclBoneSpaceSkinOperator {
protected:
    template <class BlockType, class BlockData, class PosComp, class NormComp, class TangComp, class BiTangComp>
    void _executeCpu(const BlockType* blocks, const hclTransformSet& transformSetIn, const hclBuffer& bufferOut) const;

    uint8_t pad00[0x90];
};

class hclBoneSpaceSkinPOperator : public hclBoneSpaceSkinOperator {
public:
    void executeCpu(const hclTransformSet& transformSetIn, const hclBuffer& bufferOut) const;

    hkArray<hclBoneSpaceDeformer::LocalBlockP> m_localPs;
    hkArray<hclBoneSpaceDeformer::LocalBlockUnpackedP> m_localUnpackedPs;
};

// src: PC_PDB_2019 0x141e601d0
void hclBoneSpaceSkinPOperator::executeCpu(const hclTransformSet& transformSetIn, const hclBuffer& bufferOut) const {
    hkMonitorStream* stream = static_cast<hkMonitorStream*>(TlsGetValue(DAT_145b02f18));
    stream->setTimer("TtBone-Space Skin (P)");

    if (m_localPs.m_size > 0) {
        if (bufferOut.m_positions.m_flags & 1) {
            _executeCpu<
                hclBoneSpaceDeformer::LocalBlockP,
                hclNSBoneSpaceDeformer::PackedBlockData,
                hclNSBoneSpaceDeformer::SIMDComponent,
                hclNSBoneSpaceDeformer::IgnoreComponent,
                hclNSBoneSpaceDeformer::IgnoreComponent,
                hclNSBoneSpaceDeformer::IgnoreComponent>(m_localPs.m_data, transformSetIn, bufferOut);
        } else {
            _executeCpu<
                hclBoneSpaceDeformer::LocalBlockP,
                hclNSBoneSpaceDeformer::PackedBlockData,
                hclNSBoneSpaceDeformer::FloatComponent,
                hclNSBoneSpaceDeformer::IgnoreComponent,
                hclNSBoneSpaceDeformer::IgnoreComponent,
                hclNSBoneSpaceDeformer::IgnoreComponent>(m_localPs.m_data, transformSetIn, bufferOut);
        }
    } else {
        if (bufferOut.m_positions.m_flags & 1) {
            _executeCpu<
                hclBoneSpaceDeformer::LocalBlockUnpackedP,
                hclNSBoneSpaceDeformer::UnpackedBlockData,
                hclNSBoneSpaceDeformer::SIMDComponent,
                hclNSBoneSpaceDeformer::IgnoreComponent,
                hclNSBoneSpaceDeformer::IgnoreComponent,
                hclNSBoneSpaceDeformer::IgnoreComponent>(m_localUnpackedPs.m_data, transformSetIn, bufferOut);
        } else {
            _executeCpu<
                hclBoneSpaceDeformer::LocalBlockUnpackedP,
                hclNSBoneSpaceDeformer::UnpackedBlockData,
                hclNSBoneSpaceDeformer::FloatComponent,
                hclNSBoneSpaceDeformer::IgnoreComponent,
                hclNSBoneSpaceDeformer::IgnoreComponent,
                hclNSBoneSpaceDeformer::IgnoreComponent>(m_localUnpackedPs.m_data, transformSetIn, bufferOut);
        }
    }

    stream->setTimer("Et");
}
}   // namespace f4m_141e601d0

// @f4 0x141e60350
namespace f4m_141e60350 {
struct Output_141e60350 {
    char* data;                 // 0x00
    char pad08[4];
    uint8_t stride;             // 0x0c
};

// Skins four vertices: each blends four weighted 4x4 matrices and stores the xyz result.
void FUN_141e60350(const __m128* input, const uint16_t* indices, const __m128* palette, Output_141e60350** output)
{
    _mm_prefetch((const char*)indices, _MM_HINT_NTA);
    const uint16_t* matrixIndex = indices + 4;
    for (int vertex = 0; vertex < 4; ++vertex) {
        __m128 sum = _mm_setzero_ps();
        uint32_t outIndex = indices[vertex];
        for (int bone = 0; bone < 4; ++bone, ++input, ++matrixIndex) {
            const __m128* m = palette + (uint64_t)*matrixIndex * 4;
            __m128 v = *input;
            __m128 t = _mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(v, v, 0x55), m[1]), _mm_mul_ps(_mm_shuffle_ps(v, v, 0x00), m[0]));
            t = _mm_add_ps(t, _mm_mul_ps(_mm_shuffle_ps(v, v, 0xaa), m[2]));
            t = _mm_add_ps(t, _mm_mul_ps(_mm_shuffle_ps(v, v, 0xff), m[3]));
            sum = _mm_add_ps(sum, t);
        }
        Output_141e60350* out = *output;
        float* dst = (float*)(out->data + outIndex * out->stride);
        _mm_store_sd((double*)dst, _mm_castps_pd(sum));
        _mm_store_ss(dst + 2, _mm_movehl_ps(sum, sum));
    }
}
}   // namespace f4m_141e60350

// @f4 0x141e60410
namespace f4m_141e60410 {
struct Matrix4x4 {
    __m128 col[4];
};

struct Batch {
    uint16_t outIdx[5];
    uint16_t matIdx[15];
};

struct OutBuf {
    uint8_t* data;
    uint32_t unk08;
    uint8_t stride;
};

struct OutHolder {
    OutBuf* buf;
};

void FUN_141e60410(const __m128* in, const Batch* batch, const Matrix4x4* mats, OutHolder* out)
{
    _mm_prefetch((const char*)batch, _MM_HINT_NTA);
    const uint16_t* matIdx = batch->matIdx;
    for (int i = 0; i < 5; ++i)
    {
        __m128 acc = _mm_setzero_ps();
        uint32_t dstIdx = batch->outIdx[i];
        for (int j = 0; j < 3; ++j)
        {
            const Matrix4x4& m = mats[*matIdx];
            __m128 v = *in++;
            acc = _mm_add_ps(acc,
                _mm_add_ps(
                    _mm_add_ps(
                        _mm_add_ps(
                            _mm_mul_ps(_mm_shuffle_ps(v, v, 0x55), m.col[1]),
                            _mm_mul_ps(_mm_shuffle_ps(v, v, 0x00), m.col[0])),
                        _mm_mul_ps(_mm_shuffle_ps(v, v, 0xaa), m.col[2])),
                    _mm_mul_ps(_mm_shuffle_ps(v, v, 0xff), m.col[3])));
            ++matIdx;
        }
        OutBuf* buf = out->buf;
        uint8_t* dst = buf->data + dstIdx * buf->stride;
        _mm_store_sd((double*)dst, _mm_castps_pd(acc));
        _mm_store_ss((float*)(dst + 8), _mm_movehl_ps(acc, acc));
    }
}
}   // namespace f4m_141e60410

// @f4 0x141e604d0
namespace f4m_141e604d0 {
struct hkMatrix4f {
    __m128 c0;
    __m128 c1;
    __m128 c2;
    __m128 c3;
};

struct hclVectorBuffer {
    uint8_t* m_buffer;
    uint32_t m_numElements;
    uint8_t m_stride;
};

namespace hclNSBoneSpaceDeformer {
struct BaseComponent {};
struct FloatComponent : BaseComponent {
    const hclVectorBuffer& m_vectorBuffer;
};
struct IgnoreComponent : BaseComponent {};
struct PackedBlockData {};
}

struct hclBoneSpaceDeformer {
    struct LocalBlockP {
        __m128 m_v[16];
    };
    struct TwoBlendEntryBlock {
        uint16_t m_vertexIndices[8];
        uint16_t m_boneIndices[16];
        
    };
    template <class A, class B, class C, class D, class E, class F, class G>
    static void _boneSpaceDeformBlock(
        const LocalBlockP* currentBlendValues,
        const TwoBlendEntryBlock* currentBlendBlock,
        const hkMatrix4f* compositeMatrices,
        const hclNSBoneSpaceDeformer::FloatComponent& positionAccess,
        const hclNSBoneSpaceDeformer::IgnoreComponent& normalAccess,
        const hclNSBoneSpaceDeformer::IgnoreComponent& tangentAccess,
        const hclNSBoneSpaceDeformer::IgnoreComponent& biTangentAccess
    );
};

// src: PC_PDB_2019 0x141e604d0
template <>
void hclBoneSpaceDeformer::_boneSpaceDeformBlock<
    hclBoneSpaceDeformer::LocalBlockP,
    hclNSBoneSpaceDeformer::PackedBlockData,
    hclNSBoneSpaceDeformer::FloatComponent,
    hclNSBoneSpaceDeformer::IgnoreComponent,
    hclNSBoneSpaceDeformer::IgnoreComponent,
    hclNSBoneSpaceDeformer::IgnoreComponent,
    hclBoneSpaceDeformer::TwoBlendEntryBlock
>(
    const LocalBlockP* currentBlendValues,
    const TwoBlendEntryBlock* currentBlendBlock,
    const hkMatrix4f* compositeMatrices,
    const hclNSBoneSpaceDeformer::FloatComponent& positionAccess,
    const hclNSBoneSpaceDeformer::IgnoreComponent&,
    const hclNSBoneSpaceDeformer::IgnoreComponent&,
    const hclNSBoneSpaceDeformer::IgnoreComponent&
) {
    _mm_prefetch(reinterpret_cast<const char*>(currentBlendBlock), _MM_HINT_NTA);
    const __m128* verts = currentBlendValues->m_v;
    const uint16_t* boneIdx = currentBlendBlock->m_boneIndices;
    for (int64_t i = 0; i < 8; ++i) {
        uint32_t vIdx = currentBlendBlock->m_vertexIndices[i];
        __m128 acc = _mm_setzero_ps();
        for (int j = 0; j < 2; ++j) {
            const hkMatrix4f& m = compositeMatrices[*boneIdx];
            __m128 v = *verts;
            ++verts;
            ++boneIdx;
            __m128 t = _mm_mul_ps(m.c1, _mm_shuffle_ps(v, v, 0x55));
            t = _mm_add_ps(t, _mm_mul_ps(m.c0, _mm_shuffle_ps(v, v, 0x00)));
            t = _mm_add_ps(t, _mm_mul_ps(m.c2, _mm_shuffle_ps(v, v, 0xaa)));
            t = _mm_add_ps(t, _mm_mul_ps(m.c3, _mm_shuffle_ps(v, v, 0xff)));
            acc = _mm_add_ps(acc, t);
        }
        const hclVectorBuffer& vb = positionAccess.m_vectorBuffer;
        uint8_t* dst = vb.m_buffer + (vIdx * vb.m_stride);
        _mm_store_sd(reinterpret_cast<double*>(dst), _mm_castps_pd(acc));
        _mm_store_ss(reinterpret_cast<float*>(dst + 8), _mm_movehl_ps(acc, acc));
    }
}
}   // namespace f4m_141e604d0

// @f4 0x141e60590
namespace f4m_141e60590 {
struct Matrix4_141e60590 {
    __m128 r0, r1, r2, r3;
};

struct Buffer_141e60590 {
    char* data;                 // 0x00
    char pad08[4];
    uint8_t stride;             // 0x0c
};

void FUN_141e60590(const __m128* vectors, const uint16_t* indices, const Matrix4_141e60590* matrices, Buffer_141e60590** out)
{
    _mm_prefetch((const char*)indices, _MM_HINT_NTA);
    const uint16_t* matIndex = indices + 4;
    for (int64_t i = 0; i < 4; ++i)
    {
        uint32_t vertex = indices[i];
        __m128 acc = _mm_setzero_ps();
        for (int64_t j = 4; j != 0; --j)
        {
            const Matrix4_141e60590& m = matrices[*matIndex];
            __m128 v = *vectors++;
            ++matIndex;
            __m128 t = _mm_mul_ps(_mm_shuffle_ps(v, v, 0x55), m.r1);
            t = _mm_add_ps(t, _mm_mul_ps(_mm_shuffle_ps(v, v, 0x00), m.r0));
            t = _mm_add_ps(t, _mm_mul_ps(_mm_shuffle_ps(v, v, 0xaa), m.r2));
            t = _mm_add_ps(t, _mm_mul_ps(_mm_shuffle_ps(v, v, 0xff), m.r3));
            acc = _mm_add_ps(acc, t);
        }
        Buffer_141e60590* b = *out;
        *(__m128*)(b->data + b->stride * vertex) = acc;
    }
}
}   // namespace f4m_141e60590

// @f4 0x141e60650
namespace f4m_141e60650 {
struct Buffer_141e60650
{
    char* data;             // 0x00
    char pad08[4];
    uint8_t stride;         // 0x0c
};

void FUN_141e60650(const __m128* weights, const uint16_t* indices, const __m128* matrices, Buffer_141e60650** out) throw()
{
    _mm_prefetch((const char*)indices, _MM_HINT_NTA);
    const uint16_t* bones = indices + 5;
    for (int64_t i = 0; i < 5; ++i) {
        uint32_t slot = indices[i];
        __m128 sum = _mm_setzero_ps();
        for (int64_t j = 0; j < 3; ++j) {
            const __m128* m = matrices + (uint64_t)*bones * 4;
            __m128 w = *weights++;
            ++bones;
            __m128 r = _mm_mul_ps(_mm_shuffle_ps(w, w, 0x55), m[1]);
            r = _mm_add_ps(r, _mm_mul_ps(_mm_shuffle_ps(w, w, 0), m[0]));
            r = _mm_add_ps(r, _mm_mul_ps(_mm_shuffle_ps(w, w, 0xaa), m[2]));
            r = _mm_add_ps(r, _mm_mul_ps(_mm_shuffle_ps(w, w, 0xff), m[3]));
            sum = _mm_add_ps(sum, r);
        }
        Buffer_141e60650* b = *out;
        *(__m128*)(b->data + b->stride * slot) = sum;
    }
}
}   // namespace f4m_141e60650

// @f4 0x141e60710
namespace f4m_141e60710 {
struct Matrix4x4 {
    __m128 col[4];
};

struct Batch {
    uint16_t outIdx[8];
    uint16_t matIdx[16];
};

struct OutBuf {
    uint8_t* data;
    uint32_t unk08;
    uint8_t stride;
};

struct OutHolder {
    OutBuf* buf;
};

void FUN_141e60710(const __m128* in, const Batch* batch, const Matrix4x4* mats, OutHolder* out)
{
    _mm_prefetch((const char*)batch, _MM_HINT_NTA);
    const uint16_t* matIdx = batch->matIdx;
    for (int i = 0; i < 8; ++i)
    {
        __m128 acc = _mm_setzero_ps();
        uint32_t dstIdx = batch->outIdx[i];
        for (int j = 0; j < 2; ++j)
        {
            const Matrix4x4& m = mats[*matIdx];
            __m128 v = *in++;
            acc = _mm_add_ps(acc,
                _mm_add_ps(
                    _mm_add_ps(
                        _mm_add_ps(
                            _mm_mul_ps(_mm_shuffle_ps(v, v, 0x55), m.col[1]),
                            _mm_mul_ps(_mm_shuffle_ps(v, v, 0x00), m.col[0])),
                        _mm_mul_ps(_mm_shuffle_ps(v, v, 0xaa), m.col[2])),
                    _mm_mul_ps(_mm_shuffle_ps(v, v, 0xff), m.col[3])));
            ++matIdx;
        }
        OutBuf* buf = out->buf;
        *(__m128*)(buf->data + dstIdx * buf->stride) = acc;
    }
}
}   // namespace f4m_141e60710

// @f4 0x141e607d0
namespace f4m_141e607d0 {
struct hkMatrix4f {
    __m128 c0;
    __m128 c1;
    __m128 c2;
    __m128 c3;
};

struct hclVectorBuffer {
    uint8_t* m_buffer;
    uint32_t m_numElements;
    uint8_t m_stride;
};

namespace hclNSBoneSpaceDeformer {
struct BaseComponent {};
struct FloatComponent : BaseComponent {
    const hclVectorBuffer& m_vectorBuffer;
};
struct IgnoreComponent : BaseComponent {};
struct UnpackedBlockData {};
}

struct hclBoneSpaceDeformer {
    struct LocalBlockUnpackedP {
        __m128 m_v[16];
    };
    struct FourBlendEntryBlock {
        uint16_t m_vertexIndices[4];
        uint16_t m_boneIndices[16];
        uint8_t m_padding[8];
    };
    template <class A, class B, class C, class D, class E, class F, class G>
    static void _boneSpaceDeformBlock(
        const LocalBlockUnpackedP* currentBlendValues,
        const FourBlendEntryBlock* currentBlendBlock,
        const hkMatrix4f* compositeMatrices,
        const hclNSBoneSpaceDeformer::FloatComponent& positionAccess,
        const hclNSBoneSpaceDeformer::IgnoreComponent& normalAccess,
        const hclNSBoneSpaceDeformer::IgnoreComponent& tangentAccess,
        const hclNSBoneSpaceDeformer::IgnoreComponent& biTangentAccess
    );
};

// src: PC_PDB_2019 0x141e607d0
template <>
void hclBoneSpaceDeformer::_boneSpaceDeformBlock<
    hclBoneSpaceDeformer::LocalBlockUnpackedP,
    hclNSBoneSpaceDeformer::UnpackedBlockData,
    hclNSBoneSpaceDeformer::FloatComponent,
    hclNSBoneSpaceDeformer::IgnoreComponent,
    hclNSBoneSpaceDeformer::IgnoreComponent,
    hclNSBoneSpaceDeformer::IgnoreComponent,
    hclBoneSpaceDeformer::FourBlendEntryBlock
>(
    const LocalBlockUnpackedP* currentBlendValues,
    const FourBlendEntryBlock* currentBlendBlock,
    const hkMatrix4f* compositeMatrices,
    const hclNSBoneSpaceDeformer::FloatComponent& positionAccess,
    const hclNSBoneSpaceDeformer::IgnoreComponent&,
    const hclNSBoneSpaceDeformer::IgnoreComponent&,
    const hclNSBoneSpaceDeformer::IgnoreComponent&
) {
    _mm_prefetch(reinterpret_cast<const char*>(currentBlendBlock), _MM_HINT_NTA);
    const __m128* verts = currentBlendValues->m_v;
    const uint16_t* boneIdx = currentBlendBlock->m_boneIndices;
    for (int64_t i = 0; i < 4; ++i) {
        uint32_t vIdx = currentBlendBlock->m_vertexIndices[i];
        __m128 acc = _mm_setzero_ps();
        for (int j = 0; j < 4; ++j) {
            const hkMatrix4f& m = compositeMatrices[*boneIdx];
            __m128 v = *verts;
            ++verts;
            ++boneIdx;
            __m128 t = _mm_mul_ps(m.c1, _mm_shuffle_ps(v, v, 0x55));
            t = _mm_add_ps(t, _mm_mul_ps(m.c0, _mm_shuffle_ps(v, v, 0x00)));
            t = _mm_add_ps(t, _mm_mul_ps(m.c2, _mm_shuffle_ps(v, v, 0xaa)));
            t = _mm_add_ps(t, _mm_mul_ps(m.c3, _mm_shuffle_ps(v, v, 0xff)));
            acc = _mm_add_ps(acc, t);
        }
        const hclVectorBuffer& vb = positionAccess.m_vectorBuffer;
        uint8_t* dst = vb.m_buffer + (vIdx * vb.m_stride);
        _mm_store_sd(reinterpret_cast<double*>(dst), _mm_castps_pd(acc));
        _mm_store_ss(reinterpret_cast<float*>(dst + 8), _mm_movehl_ps(acc, acc));
    }
}
}   // namespace f4m_141e607d0

// @f4 0x141e60890
namespace f4m_141e60890 {
struct hkMatrix4f {
    __m128 c0;
    __m128 c1;
    __m128 c2;
    __m128 c3;
};

struct hclVectorBuffer {
    uint8_t* m_buffer;
    uint32_t m_numElements;
    uint8_t m_stride;
};

namespace hclNSBoneSpaceDeformer {
struct BaseComponent {};
struct FloatComponent : BaseComponent {
    const hclVectorBuffer& m_vectorBuffer;
};
struct IgnoreComponent : BaseComponent {};
struct PackedBlockData {};
}

struct hclBoneSpaceDeformer {
    struct LocalBlockP {
        __m128 m_v[15];
    };
    struct ThreeBlendEntryBlock {
        uint16_t m_vertexIndices[5];
        uint16_t m_boneIndices[15];
        uint8_t m_padding[8];
    };
    template <class A, class B, class C, class D, class E, class F, class G>
    static void _boneSpaceDeformBlock(
        const LocalBlockP* currentBlendValues,
        const ThreeBlendEntryBlock* currentBlendBlock,
        const hkMatrix4f* compositeMatrices,
        const hclNSBoneSpaceDeformer::FloatComponent& positionAccess,
        const hclNSBoneSpaceDeformer::IgnoreComponent& normalAccess,
        const hclNSBoneSpaceDeformer::IgnoreComponent& tangentAccess,
        const hclNSBoneSpaceDeformer::IgnoreComponent& biTangentAccess
    );
};

// src: PC_PDB_2019 0x141e60890
template <>
void hclBoneSpaceDeformer::_boneSpaceDeformBlock<
    hclBoneSpaceDeformer::LocalBlockP,
    hclNSBoneSpaceDeformer::PackedBlockData,
    hclNSBoneSpaceDeformer::FloatComponent,
    hclNSBoneSpaceDeformer::IgnoreComponent,
    hclNSBoneSpaceDeformer::IgnoreComponent,
    hclNSBoneSpaceDeformer::IgnoreComponent,
    hclBoneSpaceDeformer::ThreeBlendEntryBlock
>(
    const LocalBlockP* currentBlendValues,
    const ThreeBlendEntryBlock* currentBlendBlock,
    const hkMatrix4f* compositeMatrices,
    const hclNSBoneSpaceDeformer::FloatComponent& positionAccess,
    const hclNSBoneSpaceDeformer::IgnoreComponent&,
    const hclNSBoneSpaceDeformer::IgnoreComponent&,
    const hclNSBoneSpaceDeformer::IgnoreComponent&
) {
    _mm_prefetch(reinterpret_cast<const char*>(currentBlendBlock), _MM_HINT_NTA);
    const __m128* verts = currentBlendValues->m_v;
    const uint16_t* boneIdx = currentBlendBlock->m_boneIndices;
    for (int64_t i = 0; i < 5; ++i) {
        uint32_t vIdx = currentBlendBlock->m_vertexIndices[i];
        __m128 acc = _mm_setzero_ps();
        for (int j = 0; j < 3; ++j) {
            const hkMatrix4f& m = compositeMatrices[*boneIdx];
            __m128 v = *verts;
            ++verts;
            ++boneIdx;
            __m128 t = _mm_mul_ps(m.c1, _mm_shuffle_ps(v, v, 0x55));
            t = _mm_add_ps(t, _mm_mul_ps(m.c0, _mm_shuffle_ps(v, v, 0x00)));
            t = _mm_add_ps(t, _mm_mul_ps(m.c2, _mm_shuffle_ps(v, v, 0xaa)));
            t = _mm_add_ps(t, _mm_mul_ps(m.c3, _mm_shuffle_ps(v, v, 0xff)));
            acc = _mm_add_ps(acc, t);
        }
        const hclVectorBuffer& vb = positionAccess.m_vectorBuffer;
        uint8_t* dst = vb.m_buffer + (vIdx * vb.m_stride);
        _mm_store_sd(reinterpret_cast<double*>(dst), _mm_castps_pd(acc));
        _mm_store_ss(reinterpret_cast<float*>(dst + 8), _mm_movehl_ps(acc, acc));
    }
}
}   // namespace f4m_141e60890

// @f4 0x141e60950
namespace f4m_141e60950 {
struct hkMatrix4f {
    __m128 c0;
    __m128 c1;
    __m128 c2;
    __m128 c3;
};

struct hclVectorBuffer {
    uint8_t* m_buffer;
    uint32_t m_numElements;
    uint8_t m_stride;
};

namespace hclNSBoneSpaceDeformer {
struct BaseComponent {};
struct FloatComponent : BaseComponent {
    const hclVectorBuffer& m_vectorBuffer;
};
struct IgnoreComponent : BaseComponent {};
struct UnpackedBlockData {};
}

struct hclBoneSpaceDeformer {
    struct LocalBlockUnpackedP {
        __m128 m_v[16];
    };
    struct TwoBlendEntryBlock {
        uint16_t m_vertexIndices[8];
        uint16_t m_boneIndices[16];
        
    };
    template <class A, class B, class C, class D, class E, class F, class G>
    static void _boneSpaceDeformBlock(
        const LocalBlockUnpackedP* currentBlendValues,
        const TwoBlendEntryBlock* currentBlendBlock,
        const hkMatrix4f* compositeMatrices,
        const hclNSBoneSpaceDeformer::FloatComponent& positionAccess,
        const hclNSBoneSpaceDeformer::IgnoreComponent& normalAccess,
        const hclNSBoneSpaceDeformer::IgnoreComponent& tangentAccess,
        const hclNSBoneSpaceDeformer::IgnoreComponent& biTangentAccess
    );
};

// src: PC_PDB_2019 0x141e60950
template <>
void hclBoneSpaceDeformer::_boneSpaceDeformBlock<
    hclBoneSpaceDeformer::LocalBlockUnpackedP,
    hclNSBoneSpaceDeformer::UnpackedBlockData,
    hclNSBoneSpaceDeformer::FloatComponent,
    hclNSBoneSpaceDeformer::IgnoreComponent,
    hclNSBoneSpaceDeformer::IgnoreComponent,
    hclNSBoneSpaceDeformer::IgnoreComponent,
    hclBoneSpaceDeformer::TwoBlendEntryBlock
>(
    const LocalBlockUnpackedP* currentBlendValues,
    const TwoBlendEntryBlock* currentBlendBlock,
    const hkMatrix4f* compositeMatrices,
    const hclNSBoneSpaceDeformer::FloatComponent& positionAccess,
    const hclNSBoneSpaceDeformer::IgnoreComponent&,
    const hclNSBoneSpaceDeformer::IgnoreComponent&,
    const hclNSBoneSpaceDeformer::IgnoreComponent&
) {
    _mm_prefetch(reinterpret_cast<const char*>(currentBlendBlock), _MM_HINT_NTA);
    const __m128* verts = currentBlendValues->m_v;
    const uint16_t* boneIdx = currentBlendBlock->m_boneIndices;
    for (int64_t i = 0; i < 8; ++i) {
        uint32_t vIdx = currentBlendBlock->m_vertexIndices[i];
        __m128 acc = _mm_setzero_ps();
        for (int j = 0; j < 2; ++j) {
            const hkMatrix4f& m = compositeMatrices[*boneIdx];
            __m128 v = *verts;
            ++verts;
            ++boneIdx;
            __m128 t = _mm_mul_ps(m.c1, _mm_shuffle_ps(v, v, 0x55));
            t = _mm_add_ps(t, _mm_mul_ps(m.c0, _mm_shuffle_ps(v, v, 0x00)));
            t = _mm_add_ps(t, _mm_mul_ps(m.c2, _mm_shuffle_ps(v, v, 0xaa)));
            t = _mm_add_ps(t, _mm_mul_ps(m.c3, _mm_shuffle_ps(v, v, 0xff)));
            acc = _mm_add_ps(acc, t);
        }
        const hclVectorBuffer& vb = positionAccess.m_vectorBuffer;
        uint8_t* dst = vb.m_buffer + (vIdx * vb.m_stride);
        _mm_store_sd(reinterpret_cast<double*>(dst), _mm_castps_pd(acc));
        _mm_store_ss(reinterpret_cast<float*>(dst + 8), _mm_movehl_ps(acc, acc));
    }
}
}   // namespace f4m_141e60950

// @f4 0x141e60a10
namespace f4m_141e60a10 {
struct Matrix4_141e60a10
{
    __m128 column[4];
};

struct VertexBuffer_141e60a10
{
    char* data;                 // 0x00
    char pad08[0x4];
    uint8_t stride;             // 0x0C
};

// Blends four vertices, each from four weighted bone transforms, and writes them to the buffer
// (Havok skinning: vertex indices first, then four bone indices per vertex).
void FUN_141e60a10(const __m128* weighted, const uint16_t* indices, const Matrix4_141e60a10* bones, VertexBuffer_141e60a10** output)
{
    _mm_prefetch((const char*)indices, _MM_HINT_NTA);
    const uint16_t* boneIndex = indices + 4;
    for (__int64 i = 0; i < 4; ++i)
    {
        uint32_t vertex = indices[i];
        __m128 sum = _mm_setzero_ps();
        for (__int64 j = 4; j; --j)
        {
            const __m128& v = *weighted;
            const Matrix4_141e60a10& m = bones[*boneIndex];
            __m128 r = _mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(v, v, 0x55), m.column[1]), _mm_mul_ps(_mm_shuffle_ps(v, v, 0x00), m.column[0]));
            r = _mm_add_ps(r, _mm_mul_ps(_mm_shuffle_ps(v, v, 0xaa), m.column[2]));
            r = _mm_add_ps(r, _mm_mul_ps(_mm_shuffle_ps(v, v, 0xff), m.column[3]));
            sum = _mm_add_ps(sum, r);
            ++weighted;
            ++boneIndex;
        }
        VertexBuffer_141e60a10* buffer = *output;
        *(__m128*)(buffer->data + buffer->stride * vertex) = sum;
    }
}
}   // namespace f4m_141e60a10

// @f4 0x141e60ad0
namespace f4m_141e60ad0 {
class hkVector4f {
public:
    __m128 m_quad;

    __forceinline void operator=(const hkVector4f& v)
    {
        m_quad = v.m_quad;
    }
    template <int I>
    __forceinline void setBroadcast(const hkVector4f& v)
    {
        m_quad = _mm_shuffle_ps(v.m_quad, v.m_quad, _MM_SHUFFLE(I, I, I, I));
    }
    __forceinline void setZero()
    {
        m_quad = _mm_setzero_ps();
    }
    __forceinline void add(const hkVector4f& a)
    {
        m_quad = _mm_add_ps(m_quad, a.m_quad);
    }
    __forceinline void setMul(const hkVector4f& a, const hkVector4f& b)
    {
        m_quad = _mm_mul_ps(a.m_quad, b.m_quad);
    }
    __forceinline void addMul(const hkVector4f& a, const hkVector4f& b)
    {
        m_quad = _mm_add_ps(m_quad, _mm_mul_ps(a.m_quad, b.m_quad));
    }
};

class hkMatrix4f {
public:
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
    hkVector4f m_col3;

    __forceinline void multiplyVector(const hkVector4f& v, hkVector4f& resultOut) const
    {
        hkVector4f xb; xb.setBroadcast<0>(v);
        hkVector4f yb; yb.setBroadcast<1>(v);
        hkVector4f zb; zb.setBroadcast<2>(v);
        hkVector4f wb; wb.setBroadcast<3>(v);
        hkVector4f t0;
        t0.setMul(xb, m_col0);
        t0.addMul(yb, m_col1);
        t0.addMul(zb, m_col2);
        t0.addMul(wb, m_col3);
        resultOut = t0;
    }
};

struct hclVectorBuffer {
    void* m_bufferStart;
    uint32_t m_numElements;
    uint8_t m_stride;
    uint32_t m_flags;
};

namespace hclNSBoneSpaceDeformer {
struct BaseComponent {};
struct SIMDComponent : public BaseComponent {
    const hclVectorBuffer& m_vectorBuffer;

    __forceinline void store(uint32_t vertexIndex, const hkVector4f& v) const
    {
        __m128* p = reinterpret_cast<__m128*>(static_cast<uint8_t*>(m_vectorBuffer.m_bufferStart) +
                                              m_vectorBuffer.m_stride * vertexIndex);
        *p = v.m_quad;
    }
};
struct IgnoreComponent : public BaseComponent {};
struct UnpackedBlockData {};
}

class hclBoneSpaceDeformer {
public:
    struct LocalBlockUnpackedP {
        hkVector4f m_localPosition[16];
    };
    struct ThreeBlendEntryBlock {
        uint16_t m_vertexIndices[5];
        uint16_t m_boneIndices[15];
        uint8_t m_padding[8];
    };
    template <class A, class B, class C, class D, class E, class F, class G>
    static void _boneSpaceDeformBlock(
        const A* currentBlendValues,
        const G* currentBlendBlock,
        const hkMatrix4f* compositeMatrices,
        const C& positionAccess,
        const D& normalAccess,
        const E& tangentAccess,
        const F& biTangentAccess);
};

// src: PC_PDB_2019 0x141e60ad0
template <>
void hclBoneSpaceDeformer::_boneSpaceDeformBlock<
    hclBoneSpaceDeformer::LocalBlockUnpackedP,
    hclNSBoneSpaceDeformer::UnpackedBlockData,
    hclNSBoneSpaceDeformer::SIMDComponent,
    hclNSBoneSpaceDeformer::IgnoreComponent,
    hclNSBoneSpaceDeformer::IgnoreComponent,
    hclNSBoneSpaceDeformer::IgnoreComponent,
    hclBoneSpaceDeformer::ThreeBlendEntryBlock
>(
    const LocalBlockUnpackedP* currentBlendValues,
    const ThreeBlendEntryBlock* currentBlendBlock,
    const hkMatrix4f* compositeMatrices,
    const hclNSBoneSpaceDeformer::SIMDComponent& positionAccess,
    const hclNSBoneSpaceDeformer::IgnoreComponent&,
    const hclNSBoneSpaceDeformer::IgnoreComponent&,
    const hclNSBoneSpaceDeformer::IgnoreComponent&)
{
    _mm_prefetch(reinterpret_cast<const char*>(currentBlendBlock), _MM_HINT_NTA);
    const hkVector4f* pos = currentBlendValues->m_localPosition;
    const uint16_t* bones = currentBlendBlock->m_boneIndices;
    for (int64_t v = 0; v < 5; v++) {
        uint32_t vertexIndex = currentBlendBlock->m_vertexIndices[v];
        hkVector4f accP; accP.setZero();
        for (int32_t k = 0; k < 3; k++) {
            hkVector4f rp; compositeMatrices[*bones].multiplyVector(*pos, rp);
            accP.add(rp);
            pos++;
            bones++;
        }
        positionAccess.store(vertexIndex, accP);
    }
}
}   // namespace f4m_141e60ad0

// @f4 0x141e60b90
namespace f4m_141e60b90 {
class hkVector4f {
public:
    __m128 m_quad;

    __forceinline void operator=(const hkVector4f& v)
    {
        m_quad = v.m_quad;
    }
    template <int I>
    __forceinline void setBroadcast(const hkVector4f& v)
    {
        m_quad = _mm_shuffle_ps(v.m_quad, v.m_quad, _MM_SHUFFLE(I, I, I, I));
    }
    __forceinline void setZero()
    {
        m_quad = _mm_setzero_ps();
    }
    __forceinline void add(const hkVector4f& a)
    {
        m_quad = _mm_add_ps(m_quad, a.m_quad);
    }
    __forceinline void setMul(const hkVector4f& a, const hkVector4f& b)
    {
        m_quad = _mm_mul_ps(a.m_quad, b.m_quad);
    }
    __forceinline void addMul(const hkVector4f& a, const hkVector4f& b)
    {
        m_quad = _mm_add_ps(m_quad, _mm_mul_ps(a.m_quad, b.m_quad));
    }
};

class hkMatrix4f {
public:
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
    hkVector4f m_col3;

    __forceinline void multiplyVector(const hkVector4f& v, hkVector4f& resultOut) const
    {
        hkVector4f xb; xb.setBroadcast<0>(v);
        hkVector4f yb; yb.setBroadcast<1>(v);
        hkVector4f zb; zb.setBroadcast<2>(v);
        hkVector4f wb; wb.setBroadcast<3>(v);
        hkVector4f t0;
        t0.setMul(xb, m_col0);
        t0.addMul(yb, m_col1);
        t0.addMul(zb, m_col2);
        t0.addMul(wb, m_col3);
        resultOut = t0;
    }
};

struct hclVectorBuffer {
    void* m_bufferStart;
    uint32_t m_numElements;
    uint8_t m_stride;
    uint32_t m_flags;
};

namespace hclNSBoneSpaceDeformer {
struct BaseComponent {};
struct SIMDComponent : public BaseComponent {
    const hclVectorBuffer& m_vectorBuffer;

    __forceinline void store(uint32_t vertexIndex, const hkVector4f& v) const
    {
        __m128* p = reinterpret_cast<__m128*>(static_cast<uint8_t*>(m_vectorBuffer.m_bufferStart) +
                                              m_vectorBuffer.m_stride * vertexIndex);
        *p = v.m_quad;
    }
};
struct IgnoreComponent : public BaseComponent {};
struct UnpackedBlockData {};
}

class hclBoneSpaceDeformer {
public:
    struct LocalBlockUnpackedP {
        hkVector4f m_localPosition[16];
    };
    struct TwoBlendEntryBlock {
        uint16_t m_vertexIndices[8];
        uint16_t m_boneIndices[16];
    };
    template <class A, class B, class C, class D, class E, class F, class G>
    static void _boneSpaceDeformBlock(
        const A* currentBlendValues,
        const G* currentBlendBlock,
        const hkMatrix4f* compositeMatrices,
        const C& positionAccess,
        const D& normalAccess,
        const E& tangentAccess,
        const F& biTangentAccess);
};

// src: PC_PDB_2019 0x141e60b90
template <>
void hclBoneSpaceDeformer::_boneSpaceDeformBlock<
    hclBoneSpaceDeformer::LocalBlockUnpackedP,
    hclNSBoneSpaceDeformer::UnpackedBlockData,
    hclNSBoneSpaceDeformer::SIMDComponent,
    hclNSBoneSpaceDeformer::IgnoreComponent,
    hclNSBoneSpaceDeformer::IgnoreComponent,
    hclNSBoneSpaceDeformer::IgnoreComponent,
    hclBoneSpaceDeformer::TwoBlendEntryBlock
>(
    const LocalBlockUnpackedP* currentBlendValues,
    const TwoBlendEntryBlock* currentBlendBlock,
    const hkMatrix4f* compositeMatrices,
    const hclNSBoneSpaceDeformer::SIMDComponent& positionAccess,
    const hclNSBoneSpaceDeformer::IgnoreComponent&,
    const hclNSBoneSpaceDeformer::IgnoreComponent&,
    const hclNSBoneSpaceDeformer::IgnoreComponent&)
{
    _mm_prefetch(reinterpret_cast<const char*>(currentBlendBlock), _MM_HINT_NTA);
    const hkVector4f* pos = currentBlendValues->m_localPosition;
    const uint16_t* bones = currentBlendBlock->m_boneIndices;
    for (int64_t v = 0; v < 8; v++) {
        uint32_t vertexIndex = currentBlendBlock->m_vertexIndices[v];
        hkVector4f accP; accP.setZero();
        for (int32_t k = 0; k < 2; k++) {
            hkVector4f rp; compositeMatrices[*bones].multiplyVector(*pos, rp);
            accP.add(rp);
            pos++;
            bones++;
        }
        positionAccess.store(vertexIndex, accP);
    }
}
}   // namespace f4m_141e60b90

// @f4 0x141e60c50
namespace f4m_141e60c50 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

class hkMonitorStream {
public:
    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinus16;
    bool m_isBufferAllocatedOnTheHeap;
};

struct hkMonitorStreamTimerCommand {
    const char* m_commandAndMonitor;
    uint32_t m_time0;
};

class hkVector4f {
public:
    __m128 m_quad;

    __forceinline void operator=(const hkVector4f& v)
    {
        m_quad = v.m_quad;
    }
    template <int I>
    __forceinline void setBroadcast(const hkVector4f& v)
    {
        m_quad = _mm_shuffle_ps(v.m_quad, v.m_quad, _MM_SHUFFLE(I, I, I, I));
    }
    __forceinline void setZero()
    {
        m_quad = _mm_setzero_ps();
    }
    __forceinline void add(const hkVector4f& a)
    {
        m_quad = _mm_add_ps(m_quad, a.m_quad);
    }
    __forceinline void setMul(const hkVector4f& a, const hkVector4f& b)
    {
        m_quad = _mm_mul_ps(a.m_quad, b.m_quad);
    }
    __forceinline void addMul(const hkVector4f& a, const hkVector4f& b)
    {
        m_quad = _mm_add_ps(m_quad, _mm_mul_ps(a.m_quad, b.m_quad));
    }
};

class hkMatrix4f {
public:
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
    hkVector4f m_col3;

    __forceinline void multiplyVector(const hkVector4f& v, hkVector4f& resultOut) const
    {
        hkVector4f xb; xb.setBroadcast<0>(v);
        hkVector4f yb; yb.setBroadcast<1>(v);
        hkVector4f zb; zb.setBroadcast<2>(v);
        hkVector4f wb; wb.setBroadcast<3>(v);
        hkVector4f t0;
        t0.setMul(xb, m_col0);
        t0.addMul(yb, m_col1);
        t0.addMul(zb, m_col2);
        t0.addMul(wb, m_col3);
        resultOut = t0;
    }
};

template <class T>
struct hkArray {
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

struct hclVectorBuffer {
    void* m_bufferStart;
    uint32_t m_numElements;
    uint8_t m_stride;
    uint32_t m_flags;
};

class hclBuffer {
public:
    uint8_t unk00[0x10];             // hkReferencedObject
    hclVectorBuffer m_positions;     // +0x10
};

namespace hclNSBoneSpaceDeformer {
    struct PackedBlockData;

    struct BaseComponent {
    };

    // Writes the xyz of a blended vector into a float3 vertex buffer.
    struct FloatComponent : public BaseComponent {
        const hclVectorBuffer& m_vectorBuffer;

        explicit FloatComponent(const hclVectorBuffer& vectorBuffer)
            : m_vectorBuffer(vectorBuffer)
        {
        }
        __forceinline void store(uint32_t vertexIndex, const hkVector4f& v) const
        {
            float* p = reinterpret_cast<float*>(static_cast<uint8_t*>(m_vectorBuffer.m_bufferStart) +
                                                m_vectorBuffer.m_stride * vertexIndex);
            _mm_store_sd(reinterpret_cast<double*>(p), _mm_castps_pd(v.m_quad));
            _mm_store_ss(p + 2, _mm_movehl_ps(v.m_quad, v.m_quad));
        }
    };

    struct IgnoreComponent {
    };
}

class hclBoneSpaceDeformer {
public:
    struct FourBlendEntryBlock {
        uint16_t m_vertexIndices[4];
        uint16_t m_boneIndices[16];
        uint8_t m_padding[8];
    };
    struct ThreeBlendEntryBlock {
        uint16_t m_vertexIndices[5];
        uint16_t m_boneIndices[15];
        uint8_t m_padding[8];
    };
    struct TwoBlendEntryBlock {
        uint16_t m_vertexIndices[8];
        uint16_t m_boneIndices[16];
    };
    struct OneBlendEntryBlock {
        uint16_t m_vertexIndices[16];
        uint16_t m_boneIndices[16];
    };
    struct LocalBlockP {
        hkVector4f m_localPosition[16];
    };

    template <class BLOCK, class DATA, class POS, class NRM, class TAN, class BIT>
    void _boneSpaceDeformCpu(const BLOCK* currentBlendValues, const hkMatrix4f* compositeMatrices,
                             const hclBuffer& bufferOut) const;

    hkArray<FourBlendEntryBlock> m_fourBlendEntries;    // +0x00
    hkArray<ThreeBlendEntryBlock> m_threeBlendEntries;  // +0x10
    hkArray<TwoBlendEntryBlock> m_twoBlendEntries;      // +0x20
    hkArray<OneBlendEntryBlock> m_oneBlendEntries;      // +0x30
    hkArray<uint8_t> m_controlBytes;                    // +0x40
    uint16_t m_startVertexIndex;                        // +0x50
    uint16_t m_endVertexIndex;                          // +0x52
    uint16_t m_batchSizeSpu;                            // +0x54
    bool m_partialWrite;                                // +0x56
};

extern "C" uint32_t DAT_145b02f18;   // hkMonitorStream TLS slot
extern "C" const char DAT_142c630d0[];

static __forceinline void TimerCommand(hkMonitorStream* stream, const char* name)
{
    if (stream->m_end < stream->m_capacityMinus16) {
        hkMonitorStreamTimerCommand* h = reinterpret_cast<hkMonitorStreamTimerCommand*>(stream->m_end);
        h->m_commandAndMonitor = name;
        h->m_time0 = static_cast<uint32_t>(__rdtsc());
        stream->m_end = reinterpret_cast<char*>(h + 1);
    }
}

static __forceinline void Prefetch128(const void* p)
{
    _mm_prefetch(static_cast<const char*>(p), _MM_HINT_NTA);
}

static __forceinline void Prefetch256(const void* p)
{
    const char* q = static_cast<const char*>(p);
    Prefetch128(q);
    Prefetch128(q + 64);
    Prefetch128(q + 128);
    Prefetch128(q + 192);
}

// src: PC_PDB_2019 0x141e60c50
template <class BLOCK, class DATA, class POS, class NRM, class TAN, class BIT>
void hclBoneSpaceDeformer::_boneSpaceDeformCpu(const BLOCK* currentBlendValues, const hkMatrix4f* compositeMatrices,
                                               const hclBuffer& bufferOut) const
{
    hkMonitorStream* stream = static_cast<hkMonitorStream*>(TlsGetValue(DAT_145b02f18));
    TimerCommand(stream, "TtBone Space Deformer");

    POS positions(bufferOut.m_positions);

    const FourBlendEntryBlock* four = m_fourBlendEntries.m_data;
    const ThreeBlendEntryBlock* three = m_threeBlendEntries.m_data;
    const TwoBlendEntryBlock* two = m_twoBlendEntries.m_data;
    const OneBlendEntryBlock* one = m_oneBlendEntries.m_data;
    const uint8_t* control = m_controlBytes.m_data;
    int32_t numBlocks = m_controlBytes.m_size;

    for (int32_t b = 0; b < numBlocks; b++) {
        Prefetch256(currentBlendValues + 1);
        switch (*control) {
        case 0: {
            Prefetch128(four);
            const hkVector4f* in = currentBlendValues->m_localPosition;
            const uint16_t* bones = four->m_boneIndices;
            for (int64_t v = 0; v < 4; v++) {
                uint32_t vertexIndex = four->m_vertexIndices[v];
                hkVector4f acc; acc.setZero();
                for (int32_t k = 0; k < 4; k++) {
                    hkVector4f t; compositeMatrices[*bones].multiplyVector(*in, t);
                    acc.add(t);
                    in++;
                    bones++;
                }
                positions.store(vertexIndex, acc);
            }
            currentBlendValues++;
            four++;
            Prefetch256(four);
            break;
        }
        case 1: {
            Prefetch128(three);
            const hkVector4f* in = currentBlendValues->m_localPosition;
            const uint16_t* bones = three->m_boneIndices;
            for (int64_t v = 0; v < 5; v++) {
                uint32_t vertexIndex = three->m_vertexIndices[v];
                hkVector4f acc; acc.setZero();
                for (int32_t k = 0; k < 3; k++) {
                    hkVector4f t; compositeMatrices[*bones].multiplyVector(*in, t);
                    acc.add(t);
                    in++;
                    bones++;
                }
                positions.store(vertexIndex, acc);
            }
            currentBlendValues++;
            three++;
            Prefetch256(three);
            break;
        }
        case 2: {
            Prefetch128(two);
            const hkVector4f* in = currentBlendValues->m_localPosition;
            const uint16_t* bones = two->m_boneIndices;
            for (int64_t v = 0; v < 8; v++) {
                uint32_t vertexIndex = two->m_vertexIndices[v];
                hkVector4f acc; acc.setZero();
                for (int32_t k = 0; k < 2; k++) {
                    hkVector4f t; compositeMatrices[*bones].multiplyVector(*in, t);
                    acc.add(t);
                    in++;
                    bones++;
                }
                positions.store(vertexIndex, acc);
            }
            currentBlendValues++;
            two++;
            Prefetch256(two);
            break;
        }
        case 3: {
            Prefetch128(one);
            const hkVector4f* in = currentBlendValues->m_localPosition;
            const uint16_t* bones = one->m_boneIndices;
            for (int64_t v = 0; v < 16; v++) {
                uint32_t vertexIndex = one->m_vertexIndices[v];
                hkVector4f t; compositeMatrices[*bones].multiplyVector(*in, t);
                positions.store(vertexIndex, t);
                in++;
                bones++;
            }
            currentBlendValues++;
            one++;
            Prefetch256(one);
            break;
        }
        }
        control++;
    }

    TimerCommand(stream, DAT_142c630d0);
}

template void hclBoneSpaceDeformer::_boneSpaceDeformCpu<hclBoneSpaceDeformer::LocalBlockP,
                                                        hclNSBoneSpaceDeformer::PackedBlockData,
                                                        hclNSBoneSpaceDeformer::FloatComponent,
                                                        hclNSBoneSpaceDeformer::IgnoreComponent,
                                                        hclNSBoneSpaceDeformer::IgnoreComponent,
                                                        hclNSBoneSpaceDeformer::IgnoreComponent>(
    const hclBoneSpaceDeformer::LocalBlockP* currentBlendValues, const hkMatrix4f* compositeMatrices,
    const hclBuffer& bufferOut) const;
}   // namespace f4m_141e60c50
