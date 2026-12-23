// src/f4staging/f4blk_141e60000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include <intrin.h>

// @f4 0x141e610f0
namespace f4m_141e610f0 {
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

    // Writes a blended vector into an aligned hkVector4f vertex buffer.
    struct SIMDComponent : public BaseComponent {
        const hclVectorBuffer& m_vectorBuffer;

        explicit SIMDComponent(const hclVectorBuffer& vectorBuffer)
            : m_vectorBuffer(vectorBuffer)
        {
        }
        __forceinline void store(uint32_t vertexIndex, const hkVector4f& v) const
        {
            hkVector4f* p = reinterpret_cast<hkVector4f*>(static_cast<uint8_t*>(m_vectorBuffer.m_bufferStart) +
                                                          vertexIndex * m_vectorBuffer.m_stride);
            *p = v;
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

// src: PC_PDB_2019 0x141e610f0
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
                                                        hclNSBoneSpaceDeformer::SIMDComponent,
                                                        hclNSBoneSpaceDeformer::IgnoreComponent,
                                                        hclNSBoneSpaceDeformer::IgnoreComponent,
                                                        hclNSBoneSpaceDeformer::IgnoreComponent>(
    const hclBoneSpaceDeformer::LocalBlockP* currentBlendValues, const hkMatrix4f* compositeMatrices,
    const hclBuffer& bufferOut) const;
}   // namespace f4m_141e610f0

// @f4 0x141e61560
namespace f4m_141e61560 {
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
    struct UnpackedBlockData;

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
    struct LocalBlockUnpackedP {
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

// src: PC_PDB_2019 0x141e61560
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

template void hclBoneSpaceDeformer::_boneSpaceDeformCpu<hclBoneSpaceDeformer::LocalBlockUnpackedP,
                                                        hclNSBoneSpaceDeformer::UnpackedBlockData,
                                                        hclNSBoneSpaceDeformer::FloatComponent,
                                                        hclNSBoneSpaceDeformer::IgnoreComponent,
                                                        hclNSBoneSpaceDeformer::IgnoreComponent,
                                                        hclNSBoneSpaceDeformer::IgnoreComponent>(
    const hclBoneSpaceDeformer::LocalBlockUnpackedP* currentBlendValues, const hkMatrix4f* compositeMatrices,
    const hclBuffer& bufferOut) const;
}   // namespace f4m_141e61560

// @f4 0x141e61a00
namespace f4m_141e61a00 {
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
    struct UnpackedBlockData;

    struct BaseComponent {
    };

    // Writes a blended vector into an aligned hkVector4f vertex buffer.
    struct SIMDComponent : public BaseComponent {
        const hclVectorBuffer& m_vectorBuffer;

        explicit SIMDComponent(const hclVectorBuffer& vectorBuffer)
            : m_vectorBuffer(vectorBuffer)
        {
        }
        __forceinline void store(uint32_t vertexIndex, const hkVector4f& v) const
        {
            hkVector4f* p = reinterpret_cast<hkVector4f*>(static_cast<uint8_t*>(m_vectorBuffer.m_bufferStart) +
                                                          vertexIndex * m_vectorBuffer.m_stride);
            *p = v;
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
    struct LocalBlockUnpackedP {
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

// src: PC_PDB_2019 0x141e61a00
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

template void hclBoneSpaceDeformer::_boneSpaceDeformCpu<hclBoneSpaceDeformer::LocalBlockUnpackedP,
                                                        hclNSBoneSpaceDeformer::UnpackedBlockData,
                                                        hclNSBoneSpaceDeformer::SIMDComponent,
                                                        hclNSBoneSpaceDeformer::IgnoreComponent,
                                                        hclNSBoneSpaceDeformer::IgnoreComponent,
                                                        hclNSBoneSpaceDeformer::IgnoreComponent>(
    const hclBoneSpaceDeformer::LocalBlockUnpackedP* currentBlendValues, const hkMatrix4f* compositeMatrices,
    const hclBuffer& bufferOut) const;
}   // namespace f4m_141e61a00

// @f4 0x141e61e70
namespace f4m_141e61e70 {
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

struct hkPackedVector3 {
    short m_values[4];

    __forceinline void unpack(hkVector4f& vOut) const
    {
        __m128i zero = _mm_setzero_si128();
        __m128i packed = _mm_castpd_si128(_mm_load_sd(reinterpret_cast<const double*>(m_values)));
        __m128i unpacked = _mm_unpacklo_epi16(zero, packed);
        __m128 scale = _mm_castsi128_ps(_mm_shuffle_epi32(unpacked, _MM_SHUFFLE(3, 3, 3, 3)));
        vOut.m_quad = _mm_mul_ps(scale, _mm_cvtepi32_ps(unpacked));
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

    __forceinline void rotateDir(const hkVector4f& b, hkVector4f& out) const
    {
        const __m128 b0 = _mm_shuffle_ps(b.m_quad, b.m_quad, _MM_SHUFFLE(0, 0, 0, 0));
        const __m128 r0 = _mm_mul_ps(m_col0.m_quad, b0);
        const __m128 b1 = _mm_shuffle_ps(b.m_quad, b.m_quad, _MM_SHUFFLE(1, 1, 1, 1));
        const __m128 r1 = _mm_mul_ps(m_col1.m_quad, b1);
        const __m128 b2 = _mm_shuffle_ps(b.m_quad, b.m_quad, _MM_SHUFFLE(2, 2, 2, 2));
        const __m128 r2 = _mm_mul_ps(m_col2.m_quad, b2);
        out.m_quad = _mm_add_ps(_mm_add_ps(r0, r1), r2);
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

static __forceinline void Prefetch128(const void* p)
{
    _mm_prefetch(static_cast<const char*>(p), _MM_HINT_NTA);
}

class hclBoneSpaceDeformer {
public:
    struct FourBlendEntryBlock {
        enum { NUM_VERTICES = 4, NUM_BLENDS = 4 };
        uint16_t m_vertexIndices[4];
        uint16_t m_boneIndices[16];
        uint8_t m_padding[8];
    };
    struct ThreeBlendEntryBlock {
        enum { NUM_VERTICES = 5, NUM_BLENDS = 3 };
        uint16_t m_vertexIndices[5];
        uint16_t m_boneIndices[15];
        uint8_t m_padding[8];
    };
    struct TwoBlendEntryBlock {
        enum { NUM_VERTICES = 8, NUM_BLENDS = 2 };
        uint16_t m_vertexIndices[8];
        uint16_t m_boneIndices[16];
    };
    struct OneBlendEntryBlock {
        enum { NUM_VERTICES = 16, NUM_BLENDS = 1 };
        uint16_t m_vertexIndices[16];
        uint16_t m_boneIndices[16];
    };
    struct LocalBlockP {
        hkVector4f m_localPosition[16];
    };
    struct LocalBlockPN {
        hkVector4f m_localPosition[16];
        hkPackedVector3 m_localNormal[16];
    };
    struct LocalBlockPNT {
        hkVector4f m_localPosition[16];
        hkPackedVector3 m_localNormal[16];
        hkPackedVector3 m_localTangent[16];
    };
    struct LocalBlockPNTB {
        hkVector4f m_localPosition[16];
        hkPackedVector3 m_localNormal[16];
        hkPackedVector3 m_localTangent[16];
        hkPackedVector3 m_localBiTangent[16];
    };
    struct LocalBlockUnpackedP {
        hkVector4f m_localPosition[16];
    };
    struct LocalBlockUnpackedPN {
        hkVector4f m_localPosition[16];
        hkVector4f m_localNormal[16];
    };
    struct LocalBlockUnpackedPNT {
        hkVector4f m_localPosition[16];
        hkVector4f m_localNormal[16];
        hkVector4f m_localTangent[16];
    };
    struct LocalBlockUnpackedPNTB {
        hkVector4f m_localPosition[16];
        hkVector4f m_localNormal[16];
        hkVector4f m_localTangent[16];
        hkVector4f m_localBiTangent[16];
    };

    template <class BLOCK, class DATA, class POS, class NRM, class TAN, class BIT, class ENTRY>
    static void _boneSpaceDeformBlock(
        const BLOCK* currentBlendValues,
        const ENTRY* currentBlendBlock,
        const hkMatrix4f* compositeMatrices,
        const POS& positionAccess,
        const NRM& normalAccess,
        const TAN& tangentAccess,
        const BIT& biTangentAccess);

    template <class BLOCK, class DATA, class POS, class NRM, class TAN, class BIT>
    static void _boneSpaceDeformOneBlendBlock(
        const BLOCK* currentBlendValues,
        const OneBlendEntryBlock* current1BlendBlock,
        const hkMatrix4f* compositeMatrices,
        const POS& positionAccess,
        const NRM& normalAccess,
        const TAN& tangentAccess,
        const BIT& biTangentAccess);

    hkArray<FourBlendEntryBlock> m_fourBlendEntries;
    hkArray<ThreeBlendEntryBlock> m_threeBlendEntries;
    hkArray<TwoBlendEntryBlock> m_twoBlendEntries;
    hkArray<OneBlendEntryBlock> m_oneBlendEntries;
    hkArray<uint8_t> m_controlBytes;
    uint16_t m_startVertexIndex;
    uint16_t m_endVertexIndex;
    uint16_t m_batchSizeSpu;
    bool m_partialWrite;
};

namespace hclNSBoneSpaceDeformer {
    struct IgnoreComponent {
    };

    struct BaseComponent {
    };

    struct PackedBlockData {
        const hkPackedVector3* m_currentPacked;
        __forceinline PackedBlockData(const hkPackedVector3* p = 0) : m_currentPacked(p) {}
        __forceinline void unpack(hkVector4f& vOut) const { m_currentPacked->unpack(vOut); }
        __forceinline void next() { m_currentPacked++; }
    };

    struct UnpackedBlockData {
        const hkVector4f* m_currentUnpacked;
        __forceinline UnpackedBlockData(const hkVector4f* p = 0) : m_currentUnpacked(p) {}
        __forceinline void unpack(hkVector4f& vOut) const { vOut = *m_currentUnpacked; }
        __forceinline void next() { m_currentUnpacked++; }
    };

    struct FloatComponent : public BaseComponent {
        const hclVectorBuffer& m_vectorBuffer;
        explicit FloatComponent(const hclVectorBuffer& vectorBuffer) : m_vectorBuffer(vectorBuffer) {}
        __forceinline void store(uint32_t vertexIndex, const hkVector4f& v) const
        {
            float* p = reinterpret_cast<float*>(static_cast<uint8_t*>(m_vectorBuffer.m_bufferStart) +
                                                m_vectorBuffer.m_stride * vertexIndex);
            _mm_store_sd(reinterpret_cast<double*>(p), _mm_castps_pd(v.m_quad));
            _mm_store_ss(p + 2, _mm_movehl_ps(v.m_quad, v.m_quad));
        }
    };

    struct SIMDComponent : public BaseComponent {
        const hclVectorBuffer& m_vectorBuffer;
        explicit SIMDComponent(const hclVectorBuffer& vectorBuffer) : m_vectorBuffer(vectorBuffer) {}
        __forceinline void store(uint32_t vertexIndex, const hkVector4f& v) const
        {
            *reinterpret_cast<hkVector4f*>(static_cast<uint8_t*>(m_vectorBuffer.m_bufferStart) +
                                           m_vectorBuffer.m_stride * vertexIndex) = v;
        }
    };
}

// src: PC_PDB_2019 0x141e61e70
template <class BLOCK, class DATA, class POS, class NRM, class TAN, class BIT>
void hclBoneSpaceDeformer::_boneSpaceDeformOneBlendBlock(
    const BLOCK* currentBlendValues,
    const OneBlendEntryBlock* current1BlendBlock,
    const hkMatrix4f* compositeMatrices,
    const POS& positionAccess,
    const NRM&,
    const TAN&,
    const BIT&)
{
    Prefetch128(current1BlendBlock);
    const hkVector4f* localPos = currentBlendValues->m_localPosition;
    const uint16_t* bones = current1BlendBlock->m_boneIndices;
    for (int v = 0; v < 16; v++) {
        uint32_t vertexIndex = current1BlendBlock->m_vertexIndices[v];
        const hkMatrix4f& m = compositeMatrices[*bones];
        const hkVector4f& pIn = *localPos;
        hkVector4f pOut; m.multiplyVector(pIn, pOut);
        positionAccess.store(vertexIndex, pOut);
        localPos++;
        bones++;
    }
}

template void hclBoneSpaceDeformer::_boneSpaceDeformOneBlendBlock<
    hclBoneSpaceDeformer::LocalBlockP,
    hclNSBoneSpaceDeformer::PackedBlockData,
    hclNSBoneSpaceDeformer::FloatComponent,
    hclNSBoneSpaceDeformer::IgnoreComponent,
    hclNSBoneSpaceDeformer::IgnoreComponent,
    hclNSBoneSpaceDeformer::IgnoreComponent>(
    const hclBoneSpaceDeformer::LocalBlockP*,
    const hclBoneSpaceDeformer::OneBlendEntryBlock*,
    const hkMatrix4f*,
    const hclNSBoneSpaceDeformer::FloatComponent&,
    const hclNSBoneSpaceDeformer::IgnoreComponent&,
    const hclNSBoneSpaceDeformer::IgnoreComponent&,
    const hclNSBoneSpaceDeformer::IgnoreComponent&);
}   // namespace f4m_141e61e70

// @f4 0x141e61fa0
namespace f4m_141e61fa0 {
struct VertexBuffer_141e61fa0 {
    char* base;
    char pad[4];
    uint8_t stride;
};

void FUN_141e61fa0(const __m128* in, const uint16_t* indices, const __m128* matrices, VertexBuffer_141e61fa0** buffer)
{
    _mm_prefetch((const char*)indices, _MM_HINT_NTA);
    const uint16_t* bones = indices + 16;
    for (int64_t i = 0; i < 16; ++i) {
        __m128 v = *in++;
        const __m128* m = matrices + (uint64_t)*bones++ * 4;
        __m128 x = _mm_mul_ps(_mm_shuffle_ps(v, v, 0x00), m[0]);
        __m128 y = _mm_mul_ps(_mm_shuffle_ps(v, v, 0x55), m[1]);
        __m128 z = _mm_mul_ps(_mm_shuffle_ps(v, v, 0xaa), m[2]);
        __m128 w = _mm_mul_ps(_mm_shuffle_ps(v, v, 0xff), m[3]);
        __m128 r = _mm_add_ps(_mm_add_ps(_mm_add_ps(y, x), z), w);
        VertexBuffer_141e61fa0* vb = *buffer;
        char* dst = vb->base + (uint32_t)vb->stride * indices[i];
        _mm_store_sd((double*)dst, _mm_castps_pd(r));
        _mm_store_ss((float*)(dst + 8), _mm_movehl_ps(r, r));
    }
}
}   // namespace f4m_141e61fa0
