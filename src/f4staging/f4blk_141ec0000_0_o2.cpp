// src/f4staging/f4blk_141ec0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>
#include <emmintrin.h>

// @f4 0x141ec0000
namespace f4m_141ec0000 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long DAT_145b02960;  // the TLS slot of the thread's memory router

void* FUN_1414ae9f0(void* allocator, int size);

// Allocates `count` 0x90-byte blocks from the current thread's allocator (FUN_1414ae9f0).
void* FUN_141ec0000(int count)
{
    char* router = static_cast<char*>(TlsGetValue(DAT_145b02960));
    return FUN_1414ae9f0(*reinterpret_cast<void**>(router + 0x58), count * 0x90);
}
}   // namespace f4m_141ec0000

// @f4 0x141ec0030
namespace f4m_141ec0030 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t DAT_145b02960;
extern "C" void* FUN_141506f20(void* stack, int bytes);

struct hkLifoAllocator {
    uint64_t unk00[2];
    int32_t m_maxAllocSize;
    uint32_t pad14;
    uint8_t* m_cur;
    uint8_t* m_end;
};

struct hkMemoryRouter {
    hkLifoAllocator m_stack;
};

struct Elem { uint64_t d[4]; };

Elem* FUN_141ec0030(int numElems) {
    hkMemoryRouter* r = (hkMemoryRouter*)TlsGetValue(DAT_145b02960);
    int bytes = ((numElems * (int)sizeof(Elem)) + 0x7f) & ~0x7f;
    uint8_t* cur = r->m_stack.m_cur;
    uint8_t* next = cur + bytes;
    if (bytes <= r->m_stack.m_maxAllocSize && next <= r->m_stack.m_end) {
        r->m_stack.m_cur = next;
        return (Elem*)cur;
    }
    return (Elem*)FUN_141506f20(&r->m_stack, bytes);
}
}   // namespace f4m_141ec0030

// @f4 0x141ec0080
namespace f4m_141ec0080 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// The TLS slot holding this thread's scrap heap.  src: reasoned name
extern unsigned long DAT_145b02960;

// A per-thread bump allocator: blocks grow up from base; top is the next free byte.  src: reasoned name
struct ScrapHeap {
    char pad0[0x10];
    int limit;
    char pad14[0x4];
    char* top;
    char pad20[0x8];
    char* base;
};

void FUN_141507190(ScrapHeap* heap, void* block, int size);

// An entry of 0x20 bytes.  src: reasoned name
struct Entry20 {
    char data[0x20];
};

// Frees a block of count entries: pops it off the scrap heap when it is the last block, else hands it back.
void FUN_141ec0080(Entry20* block, int count)
{
    int size = (count * (int)sizeof(Entry20) + 0x7f) & ~0x7f;
    ScrapHeap* heap = (ScrapHeap*)TlsGetValue(DAT_145b02960);
    int aligned = (size + 0xf) & ~0xf;
    if (size <= heap->limit && (char*)block + aligned == heap->top && heap->base != (char*)block)
        heap->top = (char*)block;
    else
        FUN_141507190(heap, block, aligned);
}
}   // namespace f4m_141ec0080

// @f4 0x141ec0100
namespace f4m_141ec0100 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's per-thread last-in-first-out allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator {
public:
    // hkLifoAllocator::slowBlockAlloc  // src: modding community (Buffout 4 PDB)
    void* FUN_141506f20(int numBytes);
    // hkLifoAllocator::slowBlockFree  // src: modding community (Buffout 4 PDB)
    void FUN_141507190(void* block, int numBytes);

    // Takes a block from the top of the current slab, or asks for a new slab.  src: reasoned
    void* blockAlloc(int numBytes)
    {
        void* block = current;
        char* end = static_cast<char*>(block) + numBytes;
        if (numBytes <= slabSize && end <= slabEnd) {
            current = end;
            return block;
        }
        return FUN_141506f20(numBytes);
    }

    // Frees a block; the top block of the current slab just moves the top back.  src: reasoned
    void blockFree(void* block, int numBytes)
    {
        int alignedBytes = (numBytes + 15) & ~15;
        if (numBytes <= slabSize && static_cast<char*>(block) + alignedBytes == current && firstNonLifoEnd != block) {
            current = block;
        } else {
            FUN_141507190(block, alignedBytes);
        }
    }

    uint8_t pad00[0x10];
    // Field names: src: reasoned
    int slabSize;
    void* current;
    void* slabEnd;
    void* firstNonLifoEnd;
};

// The thread-local slot of the thread's memory router (its stack allocator comes first).  src: reasoned
extern unsigned long DAT_145b02960;

inline hkLifoAllocator& hkStackAllocator()
{
    return *static_cast<hkLifoAllocator*>(TlsGetValue(DAT_145b02960));
}

// Takes numElements Ts from the thread's Havok stack allocator (blocks are 128-byte multiples).
// src: modding community (Buffout 4 PDB)
template <class T>
T* hkAllocateStack(int numElements, const char* what);

template <class T>
inline T* hkAllocateStackInline(int numElements)
{
    hkLifoAllocator& allocator = hkStackAllocator();
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    return static_cast<T*>(allocator.blockAlloc(numBytes));
}

// Frees numElements Ts taken from the thread's Havok stack allocator.  src: modding community (Buffout 4 PDB)
template <class T>
inline void hkDeallocateStackInline(T* elements, int numElements)
{
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    hkStackAllocator().blockFree(elements, numBytes);
}

// src: RTTI (class key)
class hclSimulateOperator {
public:
    // class key unknown (no RTTI)
    struct ParticleInterpolation {
        uint8_t data[0x20];  // src: reasoned (the size the code uses)
    };
};

// A block of Ts on the thread's Havok stack for the lifetime of the object.  src: modding community (Buffout 4 PDB)
template <class T>
class hkLocalBuffer {
public:
    hkLocalBuffer(int numElements, const char* what);
    ~hkLocalBuffer();

    T* m_p;
    int m_size;
};

template <>
hkLocalBuffer<hclSimulateOperator::ParticleInterpolation>::hkLocalBuffer(int numElements, const char* what)
{
    m_p = hkAllocateStackInline<hclSimulateOperator::ParticleInterpolation>(numElements);
    m_size = numElements;
}
}   // namespace f4m_141ec0100

// @f4 0x141ec0170
namespace f4m_141ec0170 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's per-thread last-in-first-out allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator {
public:
    // hkLifoAllocator::slowBlockAlloc  // src: modding community (Buffout 4 PDB)
    void* FUN_141506f20(int numBytes);
    // hkLifoAllocator::slowBlockFree  // src: modding community (Buffout 4 PDB)
    void FUN_141507190(void* block, int numBytes);

    // Takes a block from the top of the current slab, or asks for a new slab.  src: reasoned
    void* blockAlloc(int numBytes)
    {
        void* block = current;
        char* end = static_cast<char*>(block) + numBytes;
        if (numBytes <= slabSize && end <= slabEnd) {
            current = end;
            return block;
        }
        return FUN_141506f20(numBytes);
    }

    // Frees a block; the top block of the current slab just moves the top back.  src: reasoned
    void blockFree(void* block, int numBytes)
    {
        int alignedBytes = (numBytes + 15) & ~15;
        if (numBytes <= slabSize && static_cast<char*>(block) + alignedBytes == current && firstNonLifoEnd != block) {
            current = block;
        } else {
            FUN_141507190(block, alignedBytes);
        }
    }

    uint8_t pad00[0x10];
    // Field names: src: reasoned
    int slabSize;
    void* current;
    void* slabEnd;
    void* firstNonLifoEnd;
};

// The thread-local slot of the thread's memory router (its stack allocator comes first).  src: reasoned
extern unsigned long DAT_145b02960;

inline hkLifoAllocator& hkStackAllocator()
{
    return *static_cast<hkLifoAllocator*>(TlsGetValue(DAT_145b02960));
}

// Takes numElements Ts from the thread's Havok stack allocator (blocks are 128-byte multiples).
// src: modding community (Buffout 4 PDB)
template <class T>
T* hkAllocateStack(int numElements, const char* what);

template <class T>
inline T* hkAllocateStackInline(int numElements)
{
    hkLifoAllocator& allocator = hkStackAllocator();
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    return static_cast<T*>(allocator.blockAlloc(numBytes));
}

// Frees numElements Ts taken from the thread's Havok stack allocator.  src: modding community (Buffout 4 PDB)
template <class T>
inline void hkDeallocateStackInline(T* elements, int numElements)
{
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    hkStackAllocator().blockFree(elements, numBytes);
}

// src: RTTI (class key)
class hclSimulateOperator {
public:
    // class key unknown (no RTTI)
    struct ParticleInterpolation {
        uint8_t data[0x20];  // src: reasoned (the size the code uses)
    };
};

// A block of Ts on the thread's Havok stack for the lifetime of the object.  src: modding community (Buffout 4 PDB)
template <class T>
class hkLocalBuffer {
public:
    hkLocalBuffer(int numElements, const char* what);
    ~hkLocalBuffer();

    T* m_p;
    int m_size;
};

template <>
hkLocalBuffer<hclSimulateOperator::ParticleInterpolation>::~hkLocalBuffer()
{
    hkDeallocateStackInline(m_p, m_size);
}
}   // namespace f4m_141ec0170

// @f4 0x141ec0250
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_141ec0250 {
// FUN_141ec0250: 390 bytes.
// Real name (PC_PDB_2019): hclCollidable::_stepForward
// Declaration: void hclCollidable::_stepForward(float step)
// Decorated: ?_stepForward@hclCollidable@@QEAAXM@Z
// Locals: rotation, dq
// Original source file: Havok/Cloth/Internal/Cloth/Operator/Simulate/hclSimulateOperatorCpu.cpp
// Tag it: // src: PC_PDB_2019 0x141ec0250   (pack.json "pdb" has the layouts of the classes involved)
// Read it with `python3 f4check.py --disasm 0x141ec0250` (from your own executable),
// write it below, then check with `python3 f4check.py starter.cpp --pack .`

#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatHalf DAT_142db9eb0

// src: PC_PDB_2019 0x141ec0250

class hclShape;

class hclCollidable : public hkReferencedObject
{
public:
    void _stepForward(float step);

    hkStringPtr m_name;                 // 10
    hkTransformf m_transform;           // 20
    hkVector4f m_linearVelocity;        // 60
    hkVector4f m_angularVelocity;       // 70
    hkBool m_pinchDetectionEnabled;     // 80
    char m_pinchDetectionPriority;      // 81
    float m_pinchDetectionRadius;       // 84
    const hclShape* m_shape;            // 88
};

void hclCollidable::_stepForward(float step)
{
    m_transform.getTranslation().addMul(hkSimdFloat32(step), m_linearVelocity);

    hkQuaternionf rotation;
    rotation.set(m_transform.getRotation());

    // small-angle approximation of the half-angle rotation
    hkQuaternionf dq;
    dq.m_vec.setMul(hkSimdFloat32(step * 0.5f), m_angularVelocity);
    const float x = dq.m_vec.lengthSquared<3>().getReal() * 0.4052847f;
    const float x2 = x * x;
    dq.m_vec(3) = 1.0f - x * 0.822948f - x2 * 0.130529f - x * 0.044408f * x2;

    rotation.setMul(dq, rotation);
    rotation.m_vec.normalize<4, HK_ACC_23_BIT, HK_SQRT_IGNORE>();
    m_transform.getRotation().set(rotation);
}
}   // namespace f4m_141ec0250
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x141ec0430
namespace f4m_141ec0430 {
// Parses a "YYYY-MM-DD" date string (stopping at '.' or 10 characters) into a day count since 1970-01-01.
// src: PC_PDB_2019 0x141ec0430
__int64 getExpiryValueFromStr(const char* s)
{
    int date[3] = { 0, 0, 0 };
    int* cur = date;
    for (int64_t i = 0; i < 10; ++i)
    {
        if (s[i] == '.')
        {
            break;
        }
        if (s[i] == '-')
        {
            ++cur;
            ++i;
        }
        *cur = *cur * 10 + s[i] - '0';
    }

    date[0] -= 1970;
    int cumulative[12] = { 0, 31, 59, 90, 120, 151, 181, 212, 243, 273, 304, 334 };
    int days = date[0] * 365 + date[0] / 400 - date[0] / 100 + date[0] / 4;
    return static_cast<__int64>(days) + cumulative[date[1] - 1] + (date[2] - 1);
}
}   // namespace f4m_141ec0430

// @f4 0x141ec07a0
namespace f4m_141ec07a0 {
extern const void* DAT_142e858f8;
extern const void* DAT_142e88898;
void FUN_1414b0120(void* base, uint32_t arg);
void FUN_1414b01e0(void* base, const char* name);

struct hclOperator_141ec07a0
{
    const void** vtable;
    uint32_t m_memSizeAndRefCount;
    uint32_t m_pad0c;
    const char* m_name;
    uint32_t m_type;
    uint32_t m_pad1c;
    uint32_t m_userBufferIndex;
    uint32_t m_shadowBufferIndex;
};

// src: PC_PDB_2019 0x141ec07a0 (??0hclInputConvertOperator@@QEAA@XZ bound to 0x141dfbea0)
hclOperator_141ec07a0* FUN_141ec07a0(hclOperator_141ec07a0* self)
{
    self->m_memSizeAndRefCount = 0xffff0001u;
    self->vtable = &DAT_142e858f8;
    FUN_1414b0120(&self->m_name, 0);

    self->m_type = 14;
    self->vtable = &DAT_142e88898;
    memset(&self->m_userBufferIndex, 0, sizeof(uint64_t));
    FUN_1414b01e0(&self->m_name, "Convert Input Operator");

    return self;
}
}   // namespace f4m_141ec07a0

// @f4 0x141ec0810
namespace f4m_141ec0810 {
struct Member10
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x8];
	Member10 k10;
};
extern void* DAT_142e858f8[];
void FUN_1414b01c0(void* apThis);
extern void* DAT_142c4a7c0[];

void FUN_141ec0810(Object* apThis)
{
	apThis->pVtable = DAT_142e858f8;
	FUN_1414b01c0(&apThis->k10);
	apThis->pVtable = DAT_142c4a7c0;
}
}   // namespace f4m_141ec0810

// @f4 0x141ec0850
namespace f4m_141ec0850 {
class hclInputConvertOperator;

unsigned int FUN_141ec0850(const hclInputConvertOperator*)
{
    return 0x1u;
}
}   // namespace f4m_141ec0850

// @f4 0x141ec0860
namespace f4m_141ec0860 {
// One-byte boolean class returned through a hidden pointer.
struct hkBool {
    char value;
    hkBool(bool b) { value = static_cast<char>(b); }
};

// Conversion entry: type code and two buffer indices.
struct ConvertEntry {
    uint8_t type;
    uint8_t unk01;
    uint8_t unk02;
};

// Cloth operator converting input buffers.  src: RTTI
class hclInputConvertOperator {
public:
    hkBool FUN_141ec0860() const;

    uint8_t EntryCount() const { return *reinterpret_cast<const uint8_t*>(reinterpret_cast<uintptr_t>(this) + 0x51); }
    const ConvertEntry* Entries() const { return reinterpret_cast<const ConvertEntry*>(reinterpret_cast<uintptr_t>(this) + 0x46); }
};

// True when every entry uses a known conversion type (0 to 4).
hkBool hclInputConvertOperator::FUN_141ec0860() const {
    int count = EntryCount();
    for (int i = 0; i < count; ++i) {
        switch (Entries()[i].type) {
        case 0:
            break;
        case 1:
            break;
        case 2:
            break;
        case 3:
            break;
        case 4:
            break;
        default:
            return false;
        }
    }
    return true;
}
}   // namespace f4m_141ec0860

// @f4 0x141ec08b0
namespace f4m_141ec08b0 {
class hclInputConvertOperator;

// src: RTTI (slot 7 of hclInputConvertOperator's vtable); the function's name is not known. It does nothing (an empty virtual function).
void FUN_141ec08b0(hclInputConvertOperator* object)
{
}
}   // namespace f4m_141ec08b0

// @f4 0x141ec08c0
namespace f4m_141ec08c0 {
class hclInputConvertOperator;

// src: RTTI (slot 8 of hclInputConvertOperator's vtable); the function's name is not known. It does nothing (an empty virtual function).
void FUN_141ec08c0(hclInputConvertOperator* object)
{
}
}   // namespace f4m_141ec08c0

// @f4 0x141ec08d0
namespace f4m_141ec08d0 {
extern unsigned long DAT_145b02f18;
extern const char DAT_142c630d0[];
class hkMonitorStream {
    struct TimerCommand {
        const char *m_command;
        unsigned m_time0, m_time1;
    };
    hkPadSpu<char *> m_start, m_end, m_capacity, m_capacityMinus16;

  public:
    static hkMonitorStream &getInstance() {
        return *static_cast<hkMonitorStream *>(TlsGetValue(DAT_145b02f18));
    }
    void timer(const char *label) {
        if (m_end.val() < m_capacityMinus16.val()) {
            TimerCommand *command = reinterpret_cast<TimerCommand *>(m_end.val());
            command->m_command = label;
            command->m_time0 = static_cast<unsigned>(__rdtsc());
            m_end = reinterpret_cast<char *>(command + 1);
        }
    }
};

extern const __m128 DAT_143865b10;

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
};

struct hclRuntimeConversionInfo {
    enum VectorConversion { FLOAT4, FLOAT3, UNORM8X4, SNORM16X3, HALF3 };
    struct SlotConversion {
        hkUint8 m_elements[4], m_numElements, m_index;
        hkBool m_partialWrite;
    };
    struct ElementConversion {
        hkUint8 m_index, m_offset;
        hkEnum<VectorConversion, hkUint8> m_conversion;
    };
    SlotConversion m_slotConversions[4];
    ElementConversion m_elementConversions[4];
    hkUint8 m_numSlotsConverted, m_numElementsConverted;
};

class hclOperator : public hkReferencedObject {
    hkStringPtr m_name;
    unsigned m_type;
};

class hclInputConvertOperator : public hclOperator {
    unsigned m_userBufferIndex, m_shadowBufferIndex;
    hclRuntimeConversionInfo m_conversionInfo;

  public:
    void executeCpu(const hclBuffer &userBuffer, const hclBuffer &shadowBuffer) const;
};

// src: PC_PDB_2019 0x141ec08d0
void hclInputConvertOperator::executeCpu(const hclBuffer &userBuffer, const hclBuffer &shadowBuffer) const {
    const hclVectorBuffer *userVBuffers[] = {&userBuffer.m_positions, &userBuffer.m_normals,
                                             &userBuffer.m_tangents, &userBuffer.m_biTangents};
    const hclVectorBuffer *shadowVBuffers[] = {&shadowBuffer.m_positions, &shadowBuffer.m_normals,
                                               &shadowBuffer.m_tangents, &shadowBuffer.m_biTangents};
    hkMonitorStream::getInstance().timer("TtInput Conversion");
    for (int i = 0; i < m_conversionInfo.m_numElementsConverted; ++i) {
        const hclRuntimeConversionInfo::ElementConversion &element =
            m_conversionInfo.m_elementConversions[i];
        int index = element.m_index;
        const hclVectorBuffer &user = *userVBuffers[index];
        const hkUint8 *src = static_cast<const hkUint8 *>(user.m_bufferStart);
        hkUint8 srcStride = user.m_stride;
        const hclVectorBuffer &shadow = *shadowVBuffers[index];
        unsigned count = user.m_numElements;
        hkUint8 *dst = static_cast<hkUint8 *>(shadow.m_bufferStart);
        hkUint8 dstStride = shadow.m_stride;
        switch (element.m_conversion) {
        case hclRuntimeConversionInfo::FLOAT4:
            for (unsigned j = 0; j < count; ++j) {
                *reinterpret_cast<hkVector4f *>(dst) = *reinterpret_cast<const hkVector4f *>(src);
                dst += dstStride;
                src += srcStride;
            }
            break;
        case hclRuntimeConversionInfo::FLOAT3:
            for (unsigned j = 0; j < count; ++j) {
                hkVector4f v;
                v.load<3, HK_IO_BYTE_ALIGNED>(reinterpret_cast<const float *>(src));
                *reinterpret_cast<hkVector4f *>(dst) = v;
                dst += dstStride;
                src += srcStride;
            }
            break;
        case hclRuntimeConversionInfo::UNORM8X4:
            for (unsigned j = 0; j < count; ++j) {
                hkIntVector components;
                components.setZero();
                for (int channel = 0; channel < 4; ++channel)
                    components.m_quad.m128i_u8[channel * 4] = src[channel];
                hkVector4f v;
                components.convertS32ToF32(v);
                hkVector4f scale;
                scale.m_quad = DAT_143865b10;
                v.mul(scale);
                v.add(hkVector4f::getConstant<HK_QUADREAL_MINUS1>());
                *reinterpret_cast<hkVector4f *>(dst) = v;
                dst += dstStride;
                src += srcStride;
            }
            break;
        case hclRuntimeConversionInfo::SNORM16X3:
            for (unsigned j = 0; j < count; ++j) {
                const hkInt16 *data = reinterpret_cast<const hkInt16 *>(src);
                hkVector4f xyz;
                xyz.set(float(data[0]), float(data[1]), float(data[2]), 0.0f);
                reinterpret_cast<hkVector4f *>(dst)->m_quad =
                    _mm_mul_ps(xyz.m_quad, _mm_set1_ps(1.0f / 32767.0f));
                dst += dstStride;
                src += srcStride;
            }
            break;
        case hclRuntimeConversionInfo::HALF3:
            for (unsigned j = 0; j < count; ++j) {
                hkUint32 *out = reinterpret_cast<hkUint32 *>(dst);
                const hkFloat16 *in = reinterpret_cast<const hkFloat16 *>(src);
                for (int k = 0; k < 3; ++k) {
                    unsigned bits = in[k].getBits();
                    unsigned sign = (bits >> 15) & 1;
                    int exponent = (bits >> 10) & 31;
                    unsigned mantissa = bits & 1023;
                    // Preserve signed zero and normalize subnormal components.
                    if (exponent == 0) {
                        if (mantissa == 0) {
                            out[k] = sign << 31;
                            continue;
                        }
                        while (!(mantissa & 1024)) {
                            mantissa <<= 1;
                            --exponent;
                        }
                        ++exponent;
                        mantissa &= ~1024u;
                    }
                    out[k] = (sign << 31) | ((exponent + 112) << 23) | (mantissa << 13);
                }
                dst += dstStride;
                src += srcStride;
            }
            break;
        }
    }
    hkMonitorStream::getInstance().timer(DAT_142c630d0);
}
}   // namespace f4m_141ec08d0

// @f4 0x141ec0c70
namespace f4m_141ec0c70 {
extern __m128 DAT_143865b10;
extern __m128 DAT_143828460;

struct ByteLanes_141ec0c70
{
    uint8_t lane0;   
    uint8_t pad00;   
    uint8_t pad01;   
    uint8_t pad02;   
    uint8_t lane1;   
    uint8_t pad10;   
    uint8_t pad11;   
    uint8_t pad12;   
    uint8_t lane2;   
    uint8_t pad20;   
    uint8_t pad21;   
    uint8_t pad22;   
    uint8_t lane3;   
    uint8_t pad30;   
    uint8_t pad31;   
    uint8_t pad32;   
};

union PackedVector_141ec0c70
{
    __m128i vec;                 
    ByteLanes_141ec0c70 bytes;   
};

void FUN_141ec0c70(const uint8_t* src, uint8_t srcStride, uint8_t* dst, uint8_t dstStride,
                   uint32_t count)
{
    for (uint32_t i = 0; i < count; ++i)
    {
        PackedVector_141ec0c70 packed;
        packed.vec = _mm_castps_si128(_mm_setzero_ps());
        packed.bytes.lane0 = src[0];
        packed.bytes.lane1 = src[1];
        packed.bytes.lane2 = src[2];
        packed.bytes.lane3 = src[3];

        __m128 result = _mm_cvtepi32_ps(packed.vec);
        result = _mm_mul_ps(result, DAT_143865b10);
        result = _mm_add_ps(result, DAT_143828460);
        _mm_store_ps((float*)dst, result);

        src += srcStride;
        dst += dstStride;
    }
}
}   // namespace f4m_141ec0c70

// @f4 0x141ec0d50
namespace f4m_141ec0d50 {
// src: PC_PDB_2019 0x141ec0d50
void FUN_141ec0d50(uint8_t* userPointer, uint8_t userStride, uint8_t* shadowPointer, uint8_t shadowStride, uint32_t numVerts)
{
    if (numVerts == 0)
        return;

    uint64_t shadowAdvance = shadowStride;
    uint64_t userAdvance = userStride;
    uint64_t remaining = numVerts;

    do
    {
        for (int64_t i = 0; i < 3; ++i)
        {
            uint32_t half = ((const uint16_t*)userPointer)[i];
            uint32_t sign = (half >> 15) & 1;
            int exponent = (int)((half >> 10) & 0x1f);
            uint32_t mantissa = half & 0x3ff;
            uint32_t result;
            uint32_t signShift;
            uint32_t expShift;
            uint32_t lowPart;
            uint32_t expBits;
            if (exponent != 0)
                goto pack;
            if (mantissa == 0)
            {
                result = sign << 31;
                goto store;
            }
            while ((mantissa & 0x400) == 0)
            {
                mantissa <<= 1;
                --exponent;
            }
            ++exponent;
            mantissa &= ~0x400;
        pack:
            signShift = sign << 18;
            expShift = (uint32_t)(exponent << 23);
            lowPart = signShift | mantissa;
            expBits = (uint32_t)((int)expShift + 0x38000000);
            result = (lowPart << 13) | expBits;
        store:
            ((uint32_t*)shadowPointer)[i] = result;
        }
        shadowPointer += shadowAdvance;
        userPointer += userAdvance;
        --remaining;
    } while (remaining != 0);
}
}   // namespace f4m_141ec0d50

// @f4 0x141ec0e40
namespace f4m_141ec0e40 {
extern const __m128 DAT_143865b10;
extern const __m128 DAT_143828460;

class hkVector4f
{
public:
    __m128 m_quad;
};

class hclConverterByte4
{
public:
    static void read(const void* input, hkVector4f& output);
};

// src: PC_PDB_2019 0x141ec0e40
void hclConverterByte4::read(const void* input, hkVector4f& output)
{
    const unsigned char* bytes = (const unsigned char*)input;
    union
    {
        __m128i i32Input;
        unsigned char b[16];
    } u;
    u.i32Input = _mm_setzero_si128();
    u.b[0] = bytes[0];
    u.b[4] = bytes[1];
    u.b[8] = bytes[2];
    u.b[12] = bytes[3];
    output.m_quad = _mm_add_ps(_mm_mul_ps(_mm_cvtepi32_ps(u.i32Input), DAT_143865b10), DAT_143828460);
}
}   // namespace f4m_141ec0e40

// @f4 0x141ec0f70
namespace f4m_141ec0f70 {
// src: PC_PDB_2019 0x141ec0f70 (declaration types; members are read and written at byte offsets)

extern uint8_t DAT_142e858f8[];
extern uint8_t DAT_142e8a3e8[];
extern uint8_t DAT_142e9cd50[];
uint8_t* FUN_1414b01e0(uint8_t*, uint8_t*);
void FUN_1414b0120(uint8_t*, uint8_t*);

uint64_t FUN_141ec0f70(uint8_t* a0)
{
    *(uint32_t*)(a0 + 0x8) = 0xffff0001u;
    *(uint64_t*)(a0) = (uint64_t)DAT_142e858f8;
    FUN_1414b0120((a0 + 0x10), 0);
    *(uint32_t*)(a0 + 0x18) = 0xf;
    ((uint64_t*)(a0))[0] = (uint64_t)DAT_142e8a3e8;
    *(uint32_t*)((uint8_t*)(a0 + 0x20) + 4) = (uint32_t)0x0; *(uint32_t*)(a0 + 0x20) = (uint32_t)0x0;
    FUN_1414b01e0((a0 + 0x10), DAT_142e9cd50);
    return (uint64_t)a0;
}
}   // namespace f4m_141ec0f70

// @f4 0x141ec0fe0
namespace f4m_141ec0fe0 {
struct Member10
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x8];
	Member10 k10;
};
extern void* DAT_142e858f8[];
void FUN_1414b01c0(void* apThis);
extern void* DAT_142c4a7c0[];

void FUN_141ec0fe0(Object* apThis)
{
	apThis->pVtable = DAT_142e858f8;
	FUN_1414b01c0(&apThis->k10);
	apThis->pVtable = DAT_142c4a7c0;
}
}   // namespace f4m_141ec0fe0
