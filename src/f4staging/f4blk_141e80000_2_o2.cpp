// src/f4staging/f4blk_141e80000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>

// @f4 0x141e821a0
namespace f4m_141e821a0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

// Havok hkLifoAllocator (thread-local stack allocator)
struct hkLifoAllocator {
    uint8_t unk00[0x10];
    int32_t m_slabSize;          // +0x10
    uint8_t unk14[4];
    uint8_t* m_cur;              // +0x18
    uint8_t* m_end;              // +0x20
    uint8_t* m_firstNonLifoEnd;  // +0x28
};

// Havok hkMonitorStream (thread-local timer stream)
struct hkMonitorStream {
    uint8_t unk00[8];
    uint8_t* m_end;               // +0x08
    uint8_t unk10[8];
    uint8_t* m_capacityMinus16;   // +0x18
};

struct hkTimerCommand {
    const char* m_commandAndMonitor;
    uint32_t m_time0;
};

struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

struct hkVector4 {
    __m128 m_quad;

    __forceinline void operator=(const hkVector4& v)
    {
        m_quad = v.m_quad;
    }

    template <int I>
    __forceinline void setBroadcast(const hkVector4& v)
    {
        m_quad = _mm_shuffle_ps(v.m_quad, v.m_quad, _MM_SHUFFLE(I, I, I, I));
    }
    __forceinline void setMul(const hkVector4& a, const hkVector4& b)
    {
        m_quad = _mm_mul_ps(a.m_quad, b.m_quad);
    }
    __forceinline void setAddMul(const hkVector4& a, const hkVector4& b, const hkVector4& c)
    {
        m_quad = _mm_add_ps(a.m_quad, _mm_mul_ps(b.m_quad, c.m_quad));
    }
    __forceinline void addMul(const hkVector4& a, const hkVector4& b)
    {
        m_quad = _mm_add_ps(m_quad, _mm_mul_ps(a.m_quad, b.m_quad));
    }
};

struct hkMatrix4 {
    hkVector4 m_col0;
    hkVector4 m_col1;
    hkVector4 m_col2;
    hkVector4 m_col3;

    __forceinline void transformDirection(const hkVector4& directionIn, hkVector4& directionOut) const
    {
        hkVector4 xb; xb.setBroadcast<0>(directionIn);
        hkVector4 yb; yb.setBroadcast<1>(directionIn);
        hkVector4 zb; zb.setBroadcast<2>(directionIn);
        hkVector4 t0;
        t0.setMul(xb, m_col0);
        t0.addMul(yb, m_col1);
        t0.addMul(zb, m_col2);
        directionOut = t0;
    }

    __forceinline void transformPosition(const hkVector4& positionIn, hkVector4& positionOut) const
    {
        hkVector4 xb; xb.setBroadcast<0>(positionIn);
        hkVector4 yb; yb.setBroadcast<1>(positionIn);
        hkVector4 zb; zb.setBroadcast<2>(positionIn);
        hkVector4 t0;
        t0.setAddMul(m_col3, xb, m_col0);
        t0.addMul(yb, m_col1);
        t0.addMul(zb, m_col2);
        positionOut = t0;
    }

    __forceinline void setMulAffine(const hkMatrix4& a, const hkMatrix4& b)
    {
        hkVector4 col0; a.transformDirection(b.m_col0, col0);
        hkVector4 col1; a.transformDirection(b.m_col1, col1);
        hkVector4 col2; a.transformDirection(b.m_col2, col2);
        hkVector4 col3; a.transformPosition(b.m_col3, col3);
        m_col0 = col0;
        m_col1 = col1;
        m_col2 = col2;
        m_col3 = col3;
    }
};

template <class T>
struct hkArray {
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

struct MatrixSource {
    uint8_t unk00[0x10];
    hkArray<hkMatrix4> m_matrices;   // +0x10
};

struct MatrixTransform {
    uint8_t unk00[0xc0];
    hkMatrix4 m_transform;           // +0xc0
};

struct MatrixPreparer {
    uint8_t unk00[0x20];
    hkArray<uint16_t> m_indices;     // +0x20
    uint8_t unk30[8];
    uint8_t m_consumer[8];           // +0x38
};

extern "C" uint32_t DAT_145b02960;   // hkLifoAllocator TLS slot
extern "C" uint32_t DAT_145b02f18;   // hkMonitorStream TLS slot
extern "C" const char DAT_142c630d0[];
extern "C" hkMemoryAllocator DAT_14382a4d0;   // container heap allocator

extern "C" void* FUN_141506f20(hkLifoAllocator* lifo, int32_t numBytes);
extern "C" void FUN_141507190(hkLifoAllocator* lifo, void* p, int32_t numBytes);
extern "C" void FUN_141e7a710(void* consumer, void* context, hkMatrix4* matrices, MatrixTransform* transform);

static __forceinline void TimerCommand(hkMonitorStream* stream, const char* name)
{
    if (stream->m_end < stream->m_capacityMinus16) {
        hkTimerCommand* h = reinterpret_cast<hkTimerCommand*>(stream->m_end);
        h->m_commandAndMonitor = name;
        h->m_time0 = static_cast<uint32_t>(__rdtsc());
        stream->m_end = reinterpret_cast<uint8_t*>(h + 1);
    }
}

// src: reasoned name (Havok "TtPrepare Matrices": transform source matrices into a LIFO local array)
extern "C" void FUN_141e821a0(MatrixPreparer* self, void* context, MatrixSource* source, MatrixTransform* transform)
{
    int32_t numMatrices = self->m_indices.m_size;
    bool useIndices = numMatrices > 0;
    if (!useIndices) {
        numMatrices = source->m_matrices.m_size;
    }

    hkMatrix4* matrices;
    if (numMatrices != 0) {
        hkLifoAllocator* lifo = static_cast<hkLifoAllocator*>(TlsGetValue(DAT_145b02960));
        int32_t numBytes = (numMatrices * static_cast<int32_t>(sizeof(hkMatrix4)) + 127) & ~127;
        uint8_t* cur = lifo->m_cur;
        uint8_t* next = cur + numBytes;
        if (numBytes <= lifo->m_slabSize && next <= lifo->m_end) {
            lifo->m_cur = next;
            matrices = reinterpret_cast<hkMatrix4*>(cur);
        } else {
            matrices = static_cast<hkMatrix4*>(FUN_141506f20(lifo, numBytes));
        }
    } else {
        matrices = 0;
    }
    int32_t capacityAndFlags = numMatrices | static_cast<int32_t>(0x80000000);

    hkMonitorStream* stream = static_cast<hkMonitorStream*>(TlsGetValue(DAT_145b02f18));
    TimerCommand(stream, "TtPrepare Matrices");

    const hkMatrix4* src = source->m_matrices.m_data;
    if (!useIndices) {
        hkMatrix4* dst = matrices;
        for (uint32_t i = 0; i < static_cast<uint32_t>(numMatrices); i++) {
            _mm_prefetch(reinterpret_cast<const char*>(src + 1), _MM_HINT_NTA);
            _mm_prefetch(reinterpret_cast<const char*>(dst + 1), _MM_HINT_NTA);
            dst->setMulAffine(transform->m_transform, *src);
            src++;
            dst++;
        }
    } else {
        const uint16_t* indices = self->m_indices.m_data;
        hkMatrix4* dst = matrices;
        for (uint32_t i = 0; i < static_cast<uint32_t>(numMatrices); i++) {
            _mm_prefetch(reinterpret_cast<const char*>(dst + 1), _MM_HINT_NTA);
            dst->setMulAffine(transform->m_transform, src[*indices]);
            indices++;
            dst++;
        }
    }

    TimerCommand(stream, DAT_142c630d0);

    FUN_141e7a710(self->m_consumer, context, matrices, transform);

    int32_t numBytes = (numMatrices * static_cast<int32_t>(sizeof(hkMatrix4)) + 127) & ~127;
    hkLifoAllocator* lifo = static_cast<hkLifoAllocator*>(TlsGetValue(DAT_145b02960));
    int32_t numBytes16 = (numBytes + 15) & ~15;
    if (numBytes <= lifo->m_slabSize && reinterpret_cast<uint8_t*>(matrices) + numBytes16 == lifo->m_cur &&
        lifo->m_firstNonLifoEnd != reinterpret_cast<uint8_t*>(matrices)) {
        lifo->m_cur = reinterpret_cast<uint8_t*>(matrices);
    } else {
        FUN_141507190(lifo, matrices, numBytes16);
    }

    if (capacityAndFlags >= 0) {
        hkMemoryAllocator* heap = &DAT_14382a4d0;
        heap->bufFree(matrices, (capacityAndFlags & 0x3fffffff) * static_cast<int32_t>(sizeof(hkMatrix4)));
    }
}
}   // namespace f4m_141e821a0

// @f4 0x141e825c0
namespace f4m_141e825c0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

// Havok hkLifoAllocator (thread-local stack allocator)
struct hkLifoAllocator {
    uint8_t unk00[0x10];
    int32_t m_slabSize;          // +0x10
    uint8_t unk14[4];
    uint8_t* m_cur;              // +0x18
    uint8_t* m_end;              // +0x20
    uint8_t* m_firstNonLifoEnd;  // +0x28
};

// Havok hkMonitorStream (thread-local timer stream)
struct hkMonitorStream {
    uint8_t unk00[8];
    uint8_t* m_end;               // +0x08
    uint8_t unk10[8];
    uint8_t* m_capacityMinus16;   // +0x18
};

struct hkTimerCommand {
    const char* m_commandAndMonitor;
    uint32_t m_time0;
};

struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

struct hkVector4 {
    __m128 m_quad;

    __forceinline void operator=(const hkVector4& v)
    {
        m_quad = v.m_quad;
    }

    template <int I>
    __forceinline void setBroadcast(const hkVector4& v)
    {
        m_quad = _mm_shuffle_ps(v.m_quad, v.m_quad, _MM_SHUFFLE(I, I, I, I));
    }
    __forceinline void setMul(const hkVector4& a, const hkVector4& b)
    {
        m_quad = _mm_mul_ps(a.m_quad, b.m_quad);
    }
    __forceinline void setAddMul(const hkVector4& a, const hkVector4& b, const hkVector4& c)
    {
        m_quad = _mm_add_ps(a.m_quad, _mm_mul_ps(b.m_quad, c.m_quad));
    }
    __forceinline void addMul(const hkVector4& a, const hkVector4& b)
    {
        m_quad = _mm_add_ps(m_quad, _mm_mul_ps(a.m_quad, b.m_quad));
    }
};

struct hkMatrix4 {
    hkVector4 m_col0;
    hkVector4 m_col1;
    hkVector4 m_col2;
    hkVector4 m_col3;

    __forceinline void transformDirection(const hkVector4& directionIn, hkVector4& directionOut) const
    {
        hkVector4 xb; xb.setBroadcast<0>(directionIn);
        hkVector4 yb; yb.setBroadcast<1>(directionIn);
        hkVector4 zb; zb.setBroadcast<2>(directionIn);
        hkVector4 t0;
        t0.setMul(xb, m_col0);
        t0.addMul(yb, m_col1);
        t0.addMul(zb, m_col2);
        directionOut = t0;
    }

    __forceinline void transformPosition(const hkVector4& positionIn, hkVector4& positionOut) const
    {
        hkVector4 xb; xb.setBroadcast<0>(positionIn);
        hkVector4 yb; yb.setBroadcast<1>(positionIn);
        hkVector4 zb; zb.setBroadcast<2>(positionIn);
        hkVector4 t0;
        t0.setAddMul(m_col3, xb, m_col0);
        t0.addMul(yb, m_col1);
        t0.addMul(zb, m_col2);
        positionOut = t0;
    }

    __forceinline void setMulAffine(const hkMatrix4& a, const hkMatrix4& b)
    {
        hkVector4 col0; a.transformDirection(b.m_col0, col0);
        hkVector4 col1; a.transformDirection(b.m_col1, col1);
        hkVector4 col2; a.transformDirection(b.m_col2, col2);
        hkVector4 col3; a.transformPosition(b.m_col3, col3);
        m_col0 = col0;
        m_col1 = col1;
        m_col2 = col2;
        m_col3 = col3;
    }
};

template <class T>
struct hkArray {
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

struct MatrixSource {
    uint8_t unk00[0x10];
    hkArray<hkMatrix4> m_matrices;   // +0x10
};

struct MatrixTransform {
    uint8_t unk00[0xc0];
    hkMatrix4 m_transform;           // +0xc0
};

struct MatrixPreparer {
    uint8_t unk00[0x20];
    hkArray<uint16_t> m_indices;     // +0x20
    uint8_t unk30[8];
    uint8_t m_consumer[8];           // +0x38
};

extern "C" uint32_t DAT_145b02960;   // hkLifoAllocator TLS slot
extern "C" uint32_t DAT_145b02f18;   // hkMonitorStream TLS slot
extern "C" const char DAT_142c630d0[];
extern "C" hkMemoryAllocator DAT_14382a4d0;   // container heap allocator

extern "C" void* FUN_141506f20(hkLifoAllocator* lifo, int32_t numBytes);
extern "C" void FUN_141507190(hkLifoAllocator* lifo, void* p, int32_t numBytes);
extern "C" void FUN_141e7b250(void* consumer, void* context, hkMatrix4* matrices, MatrixTransform* transform);

static __forceinline void TimerCommand(hkMonitorStream* stream, const char* name)
{
    if (stream->m_end < stream->m_capacityMinus16) {
        hkTimerCommand* h = reinterpret_cast<hkTimerCommand*>(stream->m_end);
        h->m_commandAndMonitor = name;
        h->m_time0 = static_cast<uint32_t>(__rdtsc());
        stream->m_end = reinterpret_cast<uint8_t*>(h + 1);
    }
}

// src: reasoned name (Havok "TtPrepare Matrices": transform source matrices into a LIFO local array)
extern "C" void FUN_141e825c0(MatrixPreparer* self, void* context, MatrixSource* source, MatrixTransform* transform)
{
    int32_t numMatrices = self->m_indices.m_size;
    bool useIndices = numMatrices > 0;
    if (!useIndices) {
        numMatrices = source->m_matrices.m_size;
    }

    hkMatrix4* matrices;
    if (numMatrices != 0) {
        hkLifoAllocator* lifo = static_cast<hkLifoAllocator*>(TlsGetValue(DAT_145b02960));
        int32_t numBytes = (numMatrices * static_cast<int32_t>(sizeof(hkMatrix4)) + 127) & ~127;
        uint8_t* cur = lifo->m_cur;
        uint8_t* next = cur + numBytes;
        if (numBytes <= lifo->m_slabSize && next <= lifo->m_end) {
            lifo->m_cur = next;
            matrices = reinterpret_cast<hkMatrix4*>(cur);
        } else {
            matrices = static_cast<hkMatrix4*>(FUN_141506f20(lifo, numBytes));
        }
    } else {
        matrices = 0;
    }
    int32_t capacityAndFlags = numMatrices | static_cast<int32_t>(0x80000000);

    hkMonitorStream* stream = static_cast<hkMonitorStream*>(TlsGetValue(DAT_145b02f18));
    TimerCommand(stream, "TtPrepare Matrices");

    const hkMatrix4* src = source->m_matrices.m_data;
    if (!useIndices) {
        hkMatrix4* dst = matrices;
        for (uint32_t i = 0; i < static_cast<uint32_t>(numMatrices); i++) {
            _mm_prefetch(reinterpret_cast<const char*>(src + 1), _MM_HINT_NTA);
            _mm_prefetch(reinterpret_cast<const char*>(dst + 1), _MM_HINT_NTA);
            dst->setMulAffine(transform->m_transform, *src);
            src++;
            dst++;
        }
    } else {
        const uint16_t* indices = self->m_indices.m_data;
        hkMatrix4* dst = matrices;
        for (uint32_t i = 0; i < static_cast<uint32_t>(numMatrices); i++) {
            _mm_prefetch(reinterpret_cast<const char*>(dst + 1), _MM_HINT_NTA);
            dst->setMulAffine(transform->m_transform, src[*indices]);
            indices++;
            dst++;
        }
    }

    TimerCommand(stream, DAT_142c630d0);

    FUN_141e7b250(self->m_consumer, context, matrices, transform);

    int32_t numBytes = (numMatrices * static_cast<int32_t>(sizeof(hkMatrix4)) + 127) & ~127;
    hkLifoAllocator* lifo = static_cast<hkLifoAllocator*>(TlsGetValue(DAT_145b02960));
    int32_t numBytes16 = (numBytes + 15) & ~15;
    if (numBytes <= lifo->m_slabSize && reinterpret_cast<uint8_t*>(matrices) + numBytes16 == lifo->m_cur &&
        lifo->m_firstNonLifoEnd != reinterpret_cast<uint8_t*>(matrices)) {
        lifo->m_cur = reinterpret_cast<uint8_t*>(matrices);
    } else {
        FUN_141507190(lifo, matrices, numBytes16);
    }

    if (capacityAndFlags >= 0) {
        hkMemoryAllocator* heap = &DAT_14382a4d0;
        heap->bufFree(matrices, (capacityAndFlags & 0x3fffffff) * static_cast<int32_t>(sizeof(hkMatrix4)));
    }
}
}   // namespace f4m_141e825c0

// @f4 0x141e829e0
namespace f4m_141e829e0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

// Havok hkLifoAllocator (thread-local stack allocator)
struct hkLifoAllocator {
    uint8_t unk00[0x10];
    int32_t m_slabSize;          // +0x10
    uint8_t unk14[4];
    uint8_t* m_cur;              // +0x18
    uint8_t* m_end;              // +0x20
    uint8_t* m_firstNonLifoEnd;  // +0x28
};

// Havok hkMonitorStream (thread-local timer stream)
struct hkMonitorStream {
    uint8_t unk00[8];
    uint8_t* m_end;               // +0x08
    uint8_t unk10[8];
    uint8_t* m_capacityMinus16;   // +0x18
};

struct hkTimerCommand {
    const char* m_commandAndMonitor;
    uint32_t m_time0;
};

struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

struct hkVector4 {
    __m128 m_quad;

    __forceinline void operator=(const hkVector4& v)
    {
        m_quad = v.m_quad;
    }

    template <int I>
    __forceinline void setBroadcast(const hkVector4& v)
    {
        m_quad = _mm_shuffle_ps(v.m_quad, v.m_quad, _MM_SHUFFLE(I, I, I, I));
    }
    __forceinline void setMul(const hkVector4& a, const hkVector4& b)
    {
        m_quad = _mm_mul_ps(a.m_quad, b.m_quad);
    }
    __forceinline void setAddMul(const hkVector4& a, const hkVector4& b, const hkVector4& c)
    {
        m_quad = _mm_add_ps(a.m_quad, _mm_mul_ps(b.m_quad, c.m_quad));
    }
    __forceinline void addMul(const hkVector4& a, const hkVector4& b)
    {
        m_quad = _mm_add_ps(m_quad, _mm_mul_ps(a.m_quad, b.m_quad));
    }
};

struct hkMatrix4 {
    hkVector4 m_col0;
    hkVector4 m_col1;
    hkVector4 m_col2;
    hkVector4 m_col3;

    __forceinline void transformDirection(const hkVector4& directionIn, hkVector4& directionOut) const
    {
        hkVector4 xb; xb.setBroadcast<0>(directionIn);
        hkVector4 yb; yb.setBroadcast<1>(directionIn);
        hkVector4 zb; zb.setBroadcast<2>(directionIn);
        hkVector4 t0;
        t0.setMul(xb, m_col0);
        t0.addMul(yb, m_col1);
        t0.addMul(zb, m_col2);
        directionOut = t0;
    }

    __forceinline void transformPosition(const hkVector4& positionIn, hkVector4& positionOut) const
    {
        hkVector4 xb; xb.setBroadcast<0>(positionIn);
        hkVector4 yb; yb.setBroadcast<1>(positionIn);
        hkVector4 zb; zb.setBroadcast<2>(positionIn);
        hkVector4 t0;
        t0.setAddMul(m_col3, xb, m_col0);
        t0.addMul(yb, m_col1);
        t0.addMul(zb, m_col2);
        positionOut = t0;
    }

    __forceinline void setMulAffine(const hkMatrix4& a, const hkMatrix4& b)
    {
        hkVector4 col0; a.transformDirection(b.m_col0, col0);
        hkVector4 col1; a.transformDirection(b.m_col1, col1);
        hkVector4 col2; a.transformDirection(b.m_col2, col2);
        hkVector4 col3; a.transformPosition(b.m_col3, col3);
        m_col0 = col0;
        m_col1 = col1;
        m_col2 = col2;
        m_col3 = col3;
    }
};

template <class T>
struct hkArray {
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

struct MatrixSource {
    uint8_t unk00[0x10];
    hkArray<hkMatrix4> m_matrices;   // +0x10
};

struct MatrixTransform {
    uint8_t unk00[0xc0];
    hkMatrix4 m_transform;           // +0xc0
};

struct MatrixPreparer {
    uint8_t unk00[0x20];
    hkArray<uint16_t> m_indices;     // +0x20
    uint8_t unk30[8];
    uint8_t m_consumer[8];           // +0x38
};

extern "C" uint32_t DAT_145b02960;   // hkLifoAllocator TLS slot
extern "C" uint32_t DAT_145b02f18;   // hkMonitorStream TLS slot
extern "C" const char DAT_142c630d0[];
extern "C" hkMemoryAllocator DAT_14382a4d0;   // container heap allocator

extern "C" void* FUN_141506f20(hkLifoAllocator* lifo, int32_t numBytes);
extern "C" void FUN_141507190(hkLifoAllocator* lifo, void* p, int32_t numBytes);
extern "C" void FUN_141e7bdc0(void* consumer, void* context, hkMatrix4* matrices, MatrixTransform* transform);

static __forceinline void TimerCommand(hkMonitorStream* stream, const char* name)
{
    if (stream->m_end < stream->m_capacityMinus16) {
        hkTimerCommand* h = reinterpret_cast<hkTimerCommand*>(stream->m_end);
        h->m_commandAndMonitor = name;
        h->m_time0 = static_cast<uint32_t>(__rdtsc());
        stream->m_end = reinterpret_cast<uint8_t*>(h + 1);
    }
}

// src: reasoned name (Havok "TtPrepare Matrices": transform source matrices into a LIFO local array)
extern "C" void FUN_141e829e0(MatrixPreparer* self, void* context, MatrixSource* source, MatrixTransform* transform)
{
    int32_t numMatrices = self->m_indices.m_size;
    bool useIndices = numMatrices > 0;
    if (!useIndices) {
        numMatrices = source->m_matrices.m_size;
    }

    hkMatrix4* matrices;
    if (numMatrices != 0) {
        hkLifoAllocator* lifo = static_cast<hkLifoAllocator*>(TlsGetValue(DAT_145b02960));
        int32_t numBytes = (numMatrices * static_cast<int32_t>(sizeof(hkMatrix4)) + 127) & ~127;
        uint8_t* cur = lifo->m_cur;
        uint8_t* next = cur + numBytes;
        if (numBytes <= lifo->m_slabSize && next <= lifo->m_end) {
            lifo->m_cur = next;
            matrices = reinterpret_cast<hkMatrix4*>(cur);
        } else {
            matrices = static_cast<hkMatrix4*>(FUN_141506f20(lifo, numBytes));
        }
    } else {
        matrices = 0;
    }
    int32_t capacityAndFlags = numMatrices | static_cast<int32_t>(0x80000000);

    hkMonitorStream* stream = static_cast<hkMonitorStream*>(TlsGetValue(DAT_145b02f18));
    TimerCommand(stream, "TtPrepare Matrices");

    const hkMatrix4* src = source->m_matrices.m_data;
    if (!useIndices) {
        hkMatrix4* dst = matrices;
        for (uint32_t i = 0; i < static_cast<uint32_t>(numMatrices); i++) {
            _mm_prefetch(reinterpret_cast<const char*>(src + 1), _MM_HINT_NTA);
            _mm_prefetch(reinterpret_cast<const char*>(dst + 1), _MM_HINT_NTA);
            dst->setMulAffine(transform->m_transform, *src);
            src++;
            dst++;
        }
    } else {
        const uint16_t* indices = self->m_indices.m_data;
        hkMatrix4* dst = matrices;
        for (uint32_t i = 0; i < static_cast<uint32_t>(numMatrices); i++) {
            _mm_prefetch(reinterpret_cast<const char*>(dst + 1), _MM_HINT_NTA);
            dst->setMulAffine(transform->m_transform, src[*indices]);
            indices++;
            dst++;
        }
    }

    TimerCommand(stream, DAT_142c630d0);

    FUN_141e7bdc0(self->m_consumer, context, matrices, transform);

    int32_t numBytes = (numMatrices * static_cast<int32_t>(sizeof(hkMatrix4)) + 127) & ~127;
    hkLifoAllocator* lifo = static_cast<hkLifoAllocator*>(TlsGetValue(DAT_145b02960));
    int32_t numBytes16 = (numBytes + 15) & ~15;
    if (numBytes <= lifo->m_slabSize && reinterpret_cast<uint8_t*>(matrices) + numBytes16 == lifo->m_cur &&
        lifo->m_firstNonLifoEnd != reinterpret_cast<uint8_t*>(matrices)) {
        lifo->m_cur = reinterpret_cast<uint8_t*>(matrices);
    } else {
        FUN_141507190(lifo, matrices, numBytes16);
    }

    if (capacityAndFlags >= 0) {
        hkMemoryAllocator* heap = &DAT_14382a4d0;
        heap->bufFree(matrices, (capacityAndFlags & 0x3fffffff) * static_cast<int32_t>(sizeof(hkMatrix4)));
    }
}
}   // namespace f4m_141e829e0

// @f4 0x141e82e00
namespace f4m_141e82e00 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

// Havok hkLifoAllocator (thread-local stack allocator)
struct hkLifoAllocator {
    uint8_t unk00[0x10];
    int32_t m_slabSize;          // +0x10
    uint8_t unk14[4];
    uint8_t* m_cur;              // +0x18
    uint8_t* m_end;              // +0x20
    uint8_t* m_firstNonLifoEnd;  // +0x28
};

// Havok hkMonitorStream (thread-local timer stream)
struct hkMonitorStream {
    uint8_t unk00[8];
    uint8_t* m_end;               // +0x08
    uint8_t unk10[8];
    uint8_t* m_capacityMinus16;   // +0x18
};

struct hkTimerCommand {
    const char* m_commandAndMonitor;
    uint32_t m_time0;
};

struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

struct hkVector4 {
    __m128 m_quad;

    __forceinline void operator=(const hkVector4& v)
    {
        m_quad = v.m_quad;
    }

    template <int I>
    __forceinline void setBroadcast(const hkVector4& v)
    {
        m_quad = _mm_shuffle_ps(v.m_quad, v.m_quad, _MM_SHUFFLE(I, I, I, I));
    }
    __forceinline void setMul(const hkVector4& a, const hkVector4& b)
    {
        m_quad = _mm_mul_ps(a.m_quad, b.m_quad);
    }
    __forceinline void setAddMul(const hkVector4& a, const hkVector4& b, const hkVector4& c)
    {
        m_quad = _mm_add_ps(a.m_quad, _mm_mul_ps(b.m_quad, c.m_quad));
    }
    __forceinline void addMul(const hkVector4& a, const hkVector4& b)
    {
        m_quad = _mm_add_ps(m_quad, _mm_mul_ps(a.m_quad, b.m_quad));
    }
};

struct hkMatrix4 {
    hkVector4 m_col0;
    hkVector4 m_col1;
    hkVector4 m_col2;
    hkVector4 m_col3;

    __forceinline void transformDirection(const hkVector4& directionIn, hkVector4& directionOut) const
    {
        hkVector4 xb; xb.setBroadcast<0>(directionIn);
        hkVector4 yb; yb.setBroadcast<1>(directionIn);
        hkVector4 zb; zb.setBroadcast<2>(directionIn);
        hkVector4 t0;
        t0.setMul(xb, m_col0);
        t0.addMul(yb, m_col1);
        t0.addMul(zb, m_col2);
        directionOut = t0;
    }

    __forceinline void transformPosition(const hkVector4& positionIn, hkVector4& positionOut) const
    {
        hkVector4 xb; xb.setBroadcast<0>(positionIn);
        hkVector4 yb; yb.setBroadcast<1>(positionIn);
        hkVector4 zb; zb.setBroadcast<2>(positionIn);
        hkVector4 t0;
        t0.setAddMul(m_col3, xb, m_col0);
        t0.addMul(yb, m_col1);
        t0.addMul(zb, m_col2);
        positionOut = t0;
    }

    __forceinline void setMulAffine(const hkMatrix4& a, const hkMatrix4& b)
    {
        hkVector4 col0; a.transformDirection(b.m_col0, col0);
        hkVector4 col1; a.transformDirection(b.m_col1, col1);
        hkVector4 col2; a.transformDirection(b.m_col2, col2);
        hkVector4 col3; a.transformPosition(b.m_col3, col3);
        m_col0 = col0;
        m_col1 = col1;
        m_col2 = col2;
        m_col3 = col3;
    }
};

template <class T>
struct hkArray {
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

struct MatrixSource {
    uint8_t unk00[0x10];
    hkArray<hkMatrix4> m_matrices;   // +0x10
};

struct MatrixTransform {
    uint8_t unk00[0xc0];
    hkMatrix4 m_transform;           // +0xc0
};

struct MatrixPreparer {
    uint8_t unk00[0x20];
    hkArray<uint16_t> m_indices;     // +0x20
    uint8_t unk30[8];
    uint8_t m_consumer[8];           // +0x38
};

extern "C" uint32_t DAT_145b02960;   // hkLifoAllocator TLS slot
extern "C" uint32_t DAT_145b02f18;   // hkMonitorStream TLS slot
extern "C" const char DAT_142c630d0[];
extern "C" hkMemoryAllocator DAT_14382a4d0;   // container heap allocator

extern "C" void* FUN_141506f20(hkLifoAllocator* lifo, int32_t numBytes);
extern "C" void FUN_141507190(hkLifoAllocator* lifo, void* p, int32_t numBytes);
extern "C" void FUN_141e7c960(void* consumer, void* context, hkMatrix4* matrices, MatrixTransform* transform);

static __forceinline void TimerCommand(hkMonitorStream* stream, const char* name)
{
    if (stream->m_end < stream->m_capacityMinus16) {
        hkTimerCommand* h = reinterpret_cast<hkTimerCommand*>(stream->m_end);
        h->m_commandAndMonitor = name;
        h->m_time0 = static_cast<uint32_t>(__rdtsc());
        stream->m_end = reinterpret_cast<uint8_t*>(h + 1);
    }
}

// src: reasoned name (Havok "TtPrepare Matrices": transform source matrices into a LIFO local array)
extern "C" void FUN_141e82e00(MatrixPreparer* self, void* context, MatrixSource* source, MatrixTransform* transform)
{
    int32_t numMatrices = self->m_indices.m_size;
    bool useIndices = numMatrices > 0;
    if (!useIndices) {
        numMatrices = source->m_matrices.m_size;
    }

    hkMatrix4* matrices;
    if (numMatrices != 0) {
        hkLifoAllocator* lifo = static_cast<hkLifoAllocator*>(TlsGetValue(DAT_145b02960));
        int32_t numBytes = (numMatrices * static_cast<int32_t>(sizeof(hkMatrix4)) + 127) & ~127;
        uint8_t* cur = lifo->m_cur;
        uint8_t* next = cur + numBytes;
        if (numBytes <= lifo->m_slabSize && next <= lifo->m_end) {
            lifo->m_cur = next;
            matrices = reinterpret_cast<hkMatrix4*>(cur);
        } else {
            matrices = static_cast<hkMatrix4*>(FUN_141506f20(lifo, numBytes));
        }
    } else {
        matrices = 0;
    }
    int32_t capacityAndFlags = numMatrices | static_cast<int32_t>(0x80000000);

    hkMonitorStream* stream = static_cast<hkMonitorStream*>(TlsGetValue(DAT_145b02f18));
    TimerCommand(stream, "TtPrepare Matrices");

    const hkMatrix4* src = source->m_matrices.m_data;
    if (!useIndices) {
        hkMatrix4* dst = matrices;
        for (uint32_t i = 0; i < static_cast<uint32_t>(numMatrices); i++) {
            _mm_prefetch(reinterpret_cast<const char*>(src + 1), _MM_HINT_NTA);
            _mm_prefetch(reinterpret_cast<const char*>(dst + 1), _MM_HINT_NTA);
            dst->setMulAffine(transform->m_transform, *src);
            src++;
            dst++;
        }
    } else {
        const uint16_t* indices = self->m_indices.m_data;
        hkMatrix4* dst = matrices;
        for (uint32_t i = 0; i < static_cast<uint32_t>(numMatrices); i++) {
            _mm_prefetch(reinterpret_cast<const char*>(dst + 1), _MM_HINT_NTA);
            dst->setMulAffine(transform->m_transform, src[*indices]);
            indices++;
            dst++;
        }
    }

    TimerCommand(stream, DAT_142c630d0);

    FUN_141e7c960(self->m_consumer, context, matrices, transform);

    int32_t numBytes = (numMatrices * static_cast<int32_t>(sizeof(hkMatrix4)) + 127) & ~127;
    hkLifoAllocator* lifo = static_cast<hkLifoAllocator*>(TlsGetValue(DAT_145b02960));
    int32_t numBytes16 = (numBytes + 15) & ~15;
    if (numBytes <= lifo->m_slabSize && reinterpret_cast<uint8_t*>(matrices) + numBytes16 == lifo->m_cur &&
        lifo->m_firstNonLifoEnd != reinterpret_cast<uint8_t*>(matrices)) {
        lifo->m_cur = reinterpret_cast<uint8_t*>(matrices);
    } else {
        FUN_141507190(lifo, matrices, numBytes16);
    }

    if (capacityAndFlags >= 0) {
        hkMemoryAllocator* heap = &DAT_14382a4d0;
        heap->bufFree(matrices, (capacityAndFlags & 0x3fffffff) * static_cast<int32_t>(sizeof(hkMatrix4)));
    }
}
}   // namespace f4m_141e82e00
