// src/f4staging/f4blk_141e60000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141e69250
namespace f4m_141e69250 {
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
extern "C" void FUN_141e66df0(void* consumer, void* context, hkMatrix4* matrices, MatrixTransform* transform);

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
extern "C" void FUN_141e69250(MatrixPreparer* self, void* context, MatrixSource* source, MatrixTransform* transform)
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

    FUN_141e66df0(self->m_consumer, context, matrices, transform);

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
}   // namespace f4m_141e69250

// @f4 0x141e69670
namespace f4m_141e69670 {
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
extern "C" void FUN_141e67440(void* consumer, void* context, hkMatrix4* matrices, MatrixTransform* transform);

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
extern "C" void FUN_141e69670(MatrixPreparer* self, void* context, MatrixSource* source, MatrixTransform* transform)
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

    FUN_141e67440(self->m_consumer, context, matrices, transform);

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
}   // namespace f4m_141e69670

// @f4 0x141e69c70
namespace f4m_141e69c70 {
extern "C" {
    extern void* DAT_142e863d8[];
    void __fastcall FUN_141f80260(void* p, uint32_t id);
    void __fastcall FUN_1414b01e0(void* dst, const char* s);
}

struct _141e69c70_Arr {
    void* data;
    uint32_t size;
    uint32_t cap;
    _141e69c70_Arr() : data(0), size(0), cap(0x80000000u) {}
};

struct _141e69c70_Base {
    void* vtbl;
    uint8_t pad08[8];
    uint8_t nameSlot[0x80];
    _141e69c70_Base(uint32_t id) { FUN_141f80260(this, id); }
};

struct _141e69c70_Mid : public _141e69c70_Base {
    _141e69c70_Mid(uint32_t id) : _141e69c70_Base(id) {
        vtbl = DAT_142e863d8;
    }
};

struct _141e69c70_Op : public _141e69c70_Mid {
    _141e69c70_Arr a1;
    _141e69c70_Arr a2;

    // Constructs mesh operator with identifier, empty arrays, and operator name.
    // src: reasoned name
    _141e69c70_Op();
};

_141e69c70_Op::_141e69c70_Op() : _141e69c70_Mid(0x14) {
    FUN_1414b01e0(nameSlot, "Bone-Space Skin Operator (PNT)");
}
}   // namespace f4m_141e69c70

// @f4 0x141e69da0
namespace f4m_141e69da0 {
class hclBoneSpaceSkinPNTOperator;

unsigned int FUN_141e69da0(const hclBoneSpaceSkinPNTOperator*)
{
    return 0x1u;
}
}   // namespace f4m_141e69da0

// @f4 0x141e69db0
namespace f4m_141e69db0 {
unsigned char* FUN_141e69db0(const void* context, unsigned char* value)
{
    *value = 0x1u;
    return value;
}
}   // namespace f4m_141e69db0

// @f4 0x141e69dc0
namespace f4m_141e69dc0 {
struct Object;

struct Member38_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x30];
	unsigned int u30;
	char pad34[0x4];
	Member38_Object k38;
};

void FUN_141fb2580(void*, unsigned __int64, unsigned int, unsigned int);

void FUN_141e69dc0(Object* apThis, unsigned __int64 auiArg1)
{
	FUN_141fb2580(&apThis->k38, auiArg1, apThis->u30, 0);
	FUN_141fb2580(&apThis->k38, auiArg1, apThis->u30, 1);
	FUN_141fb2580(&apThis->k38, auiArg1, apThis->u30, 2);
}
}   // namespace f4m_141e69dc0

// @f4 0x141e69e30
namespace f4m_141e69e30 {
extern unsigned long DAT_145b02f18; // Monitor stream TLS slot.
extern const char DAT_142c630d0[]; // Monitor stream timer-end command.

class hkMonitorStream
{
public:
    static hkMonitorStream* getInstancePtr()
    {
        return static_cast<hkMonitorStream*>(TlsGetValue(DAT_145b02f18));
    }

    void addTimer(const char* command)
    {
        if (m_end < m_capacity) {
            TimerCommand* timer = reinterpret_cast<TimerCommand*>(m_end);
            timer->m_command = command;
            timer->m_time = static_cast<unsigned int>(__rdtsc());
            m_end = reinterpret_cast<char*>(timer + 1);
        }
    }

private:
    struct TimerCommand
    {
        const char* m_command;
        unsigned int m_time;
        unsigned int m_time1;
    };

    char* m_start;
    char* m_end;
    char* m_capacityEnd;
    char* m_capacity;
};

class hclTransformSet;
class hclBuffer
{
public:
    struct Component
    {
        signed char m_flags;
        unsigned char unknownComponentData[0x17];
    };

    unsigned char unknownBufferData[0x20];
    Component m_position;
    unsigned char unknownPositionData[0x10];
    Component m_normal;
    Component m_tangent;
};

class hclBoneSpaceDeformer
{
public:
    struct LocalBlockPNT;
    struct LocalBlockUnpackedPNT;
};

namespace hclNSBoneSpaceDeformer
{
struct PackedBlockData;
struct UnpackedBlockData;
struct FloatComponent;
struct SIMDComponent;
struct IgnoreComponent;
}

class hclBoneSpaceSkinOperator : public hkReferencedObject
{
protected:
    template <class Block, class Data, class Position, class Normal, class Tangent, class Bitangent>
    void _executeCpu(const Block* localBlocks, const hclTransformSet& transforms, const hclBuffer& buffer) const;

private:
    unsigned char unknownSkinOperatorData[0x80];
};

class hclBoneSpaceSkinPNTOperator : public hclBoneSpaceSkinOperator
{
public:
    void executeCpu(const hclTransformSet& transforms, const hclBuffer& buffer) const;

private:
    hkArray<hclBoneSpaceDeformer::LocalBlockPNT, hkContainerHeapAllocator> m_localPNTs;
    hkArray<hclBoneSpaceDeformer::LocalBlockUnpackedPNT, hkContainerHeapAllocator> m_localUnpackedPNTs;
};

// src: PC_PDB_2019 0x141e69e30
void hclBoneSpaceSkinPNTOperator::executeCpu(const hclTransformSet& transforms, const hclBuffer& buffer) const
{
    using namespace hclNSBoneSpaceDeformer;
    typedef hclBoneSpaceDeformer::LocalBlockPNT LocalBlockPNT;
    typedef hclBoneSpaceDeformer::LocalBlockUnpackedPNT LocalBlockUnpackedPNT;

    hkMonitorStream* monitor = hkMonitorStream::getInstancePtr();
    monitor->addTimer("TtBone-Space Skin (PNT)");

    const int simdTangent = buffer.m_tangent.m_flags & 1;
    const int format =
        ((buffer.m_normal.m_flags & 1) ? 0x10 : 0) + ((buffer.m_position.m_flags & 1) ? 0x100 : 0) + simdTangent;

    if (m_localPNTs.getSize() > 0) {
        const LocalBlockPNT* blocks = m_localPNTs.begin();
        switch (format) {
        case 0x100:
            _executeCpu<LocalBlockPNT, PackedBlockData, SIMDComponent, FloatComponent, FloatComponent, IgnoreComponent>(
                blocks, transforms, buffer);
            break;
        case 0x110:
            _executeCpu<LocalBlockPNT, PackedBlockData, SIMDComponent, SIMDComponent, FloatComponent, IgnoreComponent>(
                blocks, transforms, buffer);
            break;
        case 0x111:
            _executeCpu<LocalBlockPNT, PackedBlockData, SIMDComponent, SIMDComponent, SIMDComponent, IgnoreComponent>(
                blocks, transforms, buffer);
            break;
        default:
            _executeCpu<LocalBlockPNT, PackedBlockData, FloatComponent, FloatComponent, FloatComponent, IgnoreComponent>(
                blocks, transforms, buffer);
            break;
        }
    } else {
        const LocalBlockUnpackedPNT* blocks = m_localUnpackedPNTs.begin();
        switch (format) {
        case 0x100:
            _executeCpu<LocalBlockUnpackedPNT, UnpackedBlockData, SIMDComponent, FloatComponent, FloatComponent,
                IgnoreComponent>(blocks, transforms, buffer);
            break;
        case 0x110:
            _executeCpu<LocalBlockUnpackedPNT, UnpackedBlockData, SIMDComponent, SIMDComponent, FloatComponent,
                IgnoreComponent>(blocks, transforms, buffer);
            break;
        case 0x111:
            _executeCpu<LocalBlockUnpackedPNT, UnpackedBlockData, SIMDComponent, SIMDComponent, SIMDComponent,
                IgnoreComponent>(blocks, transforms, buffer);
            break;
        default:
            _executeCpu<LocalBlockUnpackedPNT, UnpackedBlockData, FloatComponent, FloatComponent, FloatComponent,
                IgnoreComponent>(blocks, transforms, buffer);
            break;
        }
    }

    monitor->addTimer(DAT_142c630d0);
}
}   // namespace f4m_141e69e30
