// src/f4staging/f4blk_141e70000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include "hkPlanarPrelude.h"

// @f4 0x141e743b0
namespace f4m_141e743b0 {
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
extern "C" void FUN_141e710c0(void* consumer, void* context, hkMatrix4* matrices, MatrixTransform* transform);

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
extern "C" void FUN_141e743b0(MatrixPreparer* self, void* context, MatrixSource* source, MatrixTransform* transform)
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

    FUN_141e710c0(self->m_consumer, context, matrices, transform);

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
}   // namespace f4m_141e743b0

// @f4 0x141e74890
namespace f4m_141e74890 {
extern "C" {
    extern void* DAT_142e862d8[];
    void __fastcall FUN_141f80260(void* p, uint32_t id);
    void __fastcall FUN_1414b01e0(void* dst, const char* s);
}

struct _141e74890_Arr {
    void* data;
    uint32_t size;
    uint32_t cap;
    _141e74890_Arr() : data(0), size(0), cap(0x80000000u) {}
};

struct _141e74890_Base {
    void* vtbl;
    uint8_t pad08[8];
    uint8_t nameSlot[0x80];
    _141e74890_Base(uint32_t id) { FUN_141f80260(this, id); }
};

struct _141e74890_Mid : public _141e74890_Base {
    _141e74890_Mid(uint32_t id) : _141e74890_Base(id) {
        vtbl = DAT_142e862d8;
    }
};

struct _141e74890_Op : public _141e74890_Mid {
    _141e74890_Arr a1;
    _141e74890_Arr a2;

    // Constructs mesh operator with identifier, empty arrays, and operator name.
    // src: reasoned name
    _141e74890_Op();
};

_141e74890_Op::_141e74890_Op() : _141e74890_Mid(0x15) {
    FUN_1414b01e0(nameSlot, "Bone-Space Skin Operator (PNTB)");
}
}   // namespace f4m_141e74890

// @f4 0x141e74900
namespace f4m_141e74900 {
struct ArrayAllocator;
struct AllocatorVtable {void* slots[4];void (*FreeArray)(ArrayAllocator*,void*,unsigned);};
struct ArrayAllocator {AllocatorVtable* vtable;void FreeArray(void* data,unsigned size){vtable->FreeArray(this,data,size);}};
extern ArrayAllocator DAT_14382a4d0;
struct ArrayStorage {void* data;int count;unsigned capacity;void release(unsigned elementSize){unsigned cap=capacity;count=0;if((cap&0x80000000u)==0)DAT_14382a4d0.FreeArray(data,(cap&0x3fffffffu)*elementSize);data=0;capacity=0x80000000u;}};
extern void* DAT_142e862d8[];
struct Owner {void* vtable;unsigned long long unk008; unsigned long long unk010; unsigned long long unk018; unsigned long long unk020; unsigned long long unk028; unsigned long long unk030; unsigned long long unk038; unsigned long long unk040; unsigned long long unk048; unsigned long long unk050; unsigned long long unk058; unsigned long long unk060; unsigned long long unk068; unsigned long long unk070; unsigned long long unk078; unsigned long long unk080; unsigned long long unk088;  ArrayStorage first,second;void FUN_141f80330();void FUN_141e74900();};
void Owner::FUN_141e74900(){vtable=DAT_142e862d8;second.release(1024);first.release(640);FUN_141f80330();}
}   // namespace f4m_141e74900

// @f4 0x141e749c0
namespace f4m_141e749c0 {
class hclBoneSpaceSkinPNTBOperator;

unsigned int FUN_141e749c0(const hclBoneSpaceSkinPNTBOperator*)
{
    return 0x1u;
}
}   // namespace f4m_141e749c0

// @f4 0x141e749d0
namespace f4m_141e749d0 {
unsigned char* FUN_141e749d0(const void* context, unsigned char* value)
{
    *value = 0x1u;
    return value;
}
}   // namespace f4m_141e749d0

// @f4 0x141e749e0
namespace f4m_141e749e0 {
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

void FUN_141e749e0(Object* apThis, unsigned __int64 auiArg1)
{
	FUN_141fb2580(&apThis->k38, auiArg1, apThis->u30, 0);
	FUN_141fb2580(&apThis->k38, auiArg1, apThis->u30, 1);
	FUN_141fb2580(&apThis->k38, auiArg1, apThis->u30, 2);
	FUN_141fb2580(&apThis->k38, auiArg1, apThis->u30, 3);
}
}   // namespace f4m_141e749e0

// @f4 0x141e74a60
namespace f4m_141e74a60 {
class hclTransformSet;

class hclBuffer
{
public:
    int getPositionFormat() const { return m_position.m_flags; }
    int getNormalFormat() const { return m_normal.m_flags; }
    int getTangentFormat() const { return m_tangent.m_flags; }
    int getBitangentFormat() const { return m_bitangent.m_flags; }

private:
    struct Component
    {
        signed char m_flags;
        char m_unknown01[0x17];
    };

    char m_unknown00[0x20];
    Component m_position;
    char m_unknown38[0x10];
    Component m_normal;
    Component m_tangent;
    Component m_bitangent;
};

namespace hclNSBoneSpaceDeformer
{
    struct PackedBlockData;
    struct UnpackedBlockData;
    struct FloatComponent;
    struct SIMDComponent;
}

class hclBoneSpaceDeformer
{
public:
    struct LocalBlockPNTB;
    struct LocalBlockUnpackedPNTB;
};

class hclBoneSpaceSkinOperator
{
protected:
    template<class LocalBlock, class BlockData, class Position, class Normal, class Tangent, class Bitangent>
    void _executeCpu(const LocalBlock* blocks, const hclTransformSet& transformSet, const hclBuffer& buffer) const;

    char m_unknown00[0x90];
    hkArray<hclBoneSpaceDeformer::LocalBlockPNTB> m_localBlocks;
    hkArray<hclBoneSpaceDeformer::LocalBlockUnpackedPNTB> m_localBlocksUnpacked;
};

class hclBoneSpaceSkinPNTBOperator : public hclBoneSpaceSkinOperator
{
public:
    void executeCpu(const hclTransformSet& transformSet, const hclBuffer& buffer) const;
};

class hkMonitorStream
{
public:
    struct TimerCommand
    {
        const char* m_command;
        hkUint32 m_time0;
        hkUint32 m_time1;
    };

    bool memoryAvailable() const { return m_end < m_capacityMinusPadding; }
    TimerCommand* getEnd() const { return m_end; }
    void setEnd(TimerCommand* end) { m_end = end; }

    void addTimerCommand(const char* name)
    {
        if (memoryAvailable())
        {
            TimerCommand* command = getEnd();
            command->m_command = name;
            command->m_time0 = static_cast<hkUint32>(__rdtsc());
            setEnd(command + 1);
        }
    }

private:
    TimerCommand* m_start;
    TimerCommand* m_end;
    TimerCommand* m_capacity;
    TimerCommand* m_capacityMinusPadding;
};

extern hkThreadLocalData<hkMonitorStream*> DAT_145b02f18;
extern const char DAT_142e9c008[];
extern const char DAT_142c630d0[];

inline void endSkinTimer(hkMonitorStream& monitor)
{
    monitor.addTimerCommand(DAT_142c630d0);
}

// src: PC_PDB_2019 0x141e74a60
void hclBoneSpaceSkinPNTBOperator::executeCpu(const hclTransformSet& transformSet, const hclBuffer& buffer) const
{
    using namespace hclNSBoneSpaceDeformer;
    typedef hclBoneSpaceDeformer::LocalBlockPNTB PackedBlock;
    typedef hclBoneSpaceDeformer::LocalBlockUnpackedPNTB UnpackedBlock;

    hkMonitorStream* monitor = DAT_145b02f18.getData();
    monitor->addTimerCommand(DAT_142e9c008);

    const int positionIsSimd = buffer.getPositionFormat() & 1;
    const int normalIsSimd = buffer.getNormalFormat() & 1;
    const int tangentIsSimd = buffer.getTangentFormat() & 1;
    const int bitangentIsSimd = buffer.getBitangentFormat() & 1;
    // Encode one SIMD flag per nibble, from position through bitangent.
    const int format = (tangentIsSimd ? 0x10 : 0) + (normalIsSimd ? 0x100 : 0) +
                       (positionIsSimd ? 0x1000 : 0) + bitangentIsSimd;

    if (m_localBlocks.getSize() > 0)
    {
        const PackedBlock* blocks = m_localBlocks.begin();
        switch (format)
        {
        case 0x1000:
            _executeCpu<PackedBlock, PackedBlockData, SIMDComponent, FloatComponent, FloatComponent, FloatComponent>(blocks, transformSet, buffer);
            break;
        case 0x1100:
            _executeCpu<PackedBlock, PackedBlockData, SIMDComponent, SIMDComponent, FloatComponent, FloatComponent>(blocks, transformSet, buffer);
            break;
        case 0x1110:
            _executeCpu<PackedBlock, PackedBlockData, SIMDComponent, SIMDComponent, SIMDComponent, FloatComponent>(blocks, transformSet, buffer);
            break;
        case 0x1111:
            _executeCpu<PackedBlock, PackedBlockData, SIMDComponent, SIMDComponent, SIMDComponent, SIMDComponent>(blocks, transformSet, buffer);
            break;
        default:
            _executeCpu<PackedBlock, PackedBlockData, FloatComponent, FloatComponent, FloatComponent, FloatComponent>(blocks, transformSet, buffer);
            break;
        }
    }
    else
    {
        switch (format)
        {
        default:
            _executeCpu<UnpackedBlock, UnpackedBlockData, FloatComponent, FloatComponent, FloatComponent, FloatComponent>(m_localBlocksUnpacked.begin(), transformSet, buffer);
            break;
        case 0x1111:
            _executeCpu<UnpackedBlock, UnpackedBlockData, SIMDComponent, SIMDComponent, SIMDComponent, SIMDComponent>(m_localBlocksUnpacked.begin(), transformSet, buffer);
            break;
        case 0x1110:
            _executeCpu<UnpackedBlock, UnpackedBlockData, SIMDComponent, SIMDComponent, SIMDComponent, FloatComponent>(m_localBlocksUnpacked.begin(), transformSet, buffer);
            break;
        case 0x1100:
            _executeCpu<UnpackedBlock, UnpackedBlockData, SIMDComponent, SIMDComponent, FloatComponent, FloatComponent>(m_localBlocksUnpacked.begin(), transformSet, buffer);
            // Fall through and also run the position-only SIMD specialization.
        case 0x1000:
            _executeCpu<UnpackedBlock, UnpackedBlockData, SIMDComponent, FloatComponent, FloatComponent, FloatComponent>(m_localBlocksUnpacked.begin(), transformSet, buffer);
            break;
        }
    }
    endSkinTimer(*monitor);
}
}   // namespace f4m_141e74a60
