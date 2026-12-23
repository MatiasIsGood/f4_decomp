// src/f4staging/f4blk_141690000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <windows.h>
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <emmintrin.h>

// @f4 0x141699120
namespace f4m_141699120 {
extern "C" uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

class hkMemoryAllocator {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void* bufAlloc(int& reqNumBytesInOut);

    template <typename T>
    T* _bufAlloc(int& reqNumInOut) {
        int n = reqNumInOut * static_cast<int>(sizeof(T));
        void* p = bufAlloc(n);
        reqNumInOut = n / static_cast<int>(sizeof(T));
        return static_cast<T*>(p);
    }
};

class hkMemoryRouter {
public:
    uint8_t pad00[0x60];
    hkMemoryAllocator* m_debug;
};

class hkMonitorStream {
public:
    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinus16;
    bool m_isBufferAllocatedOnTheHeap;

    void clear();
    void resize(int newSize);
};

// src: PC_PDB_2019 0x141699120
void hkMonitorStream::resize(int newSize) {
    if (newSize == m_capacity - m_start) {
        return;
    }
    clear();
    if (newSize > 0) {
        m_isBufferAllocatedOnTheHeap = true;
        hkMemoryRouter* router = static_cast<hkMemoryRouter*>(TlsGetValue(DAT_145b02960));
        char* buf = router->m_debug->_bufAlloc<char>(newSize);
        m_start = buf;
        m_end = buf;
        m_capacity = buf + newSize;
        m_capacityMinus16 = m_capacity - 32;
    }
}
}   // namespace f4m_141699120

// @f4 0x1416991a0
namespace f4m_1416991a0 {
void FUN_141699200(void* self);

struct CursorRange_1416991a0 {
    char* begin;
    char* cursor;
    char* end;
    char* limit;
    uint8_t flag;
};

void FUN_1416991a0(CursorRange_1416991a0* self, char* data, int length, bool release)
{
    if (release) {
        FUN_141699200(self);
    }

    uint8_t& flagRef = self->flag;
    flagRef = 0;

    char* last = data + length;
    self->end = last;
    self->limit = last + -0x20;
    self->begin = data;
    self->cursor = data;
}
}   // namespace f4m_1416991a0

// @f4 0x141699200
namespace f4m_141699200 {
class DispatchInterface141699200_3f {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};

extern uint32_t DAT_145b02960;

uint32_t FUN_141699200(uint64_t arg1)
{
    const uint64_t value101 = *reinterpret_cast<const uint64_t*>(arg1);
    if (!(value101 == 0)) {
        const uint8_t value211 = *reinterpret_cast<const uint8_t*>(arg1 + 0x20);
        if (!(value211 == 0)) {
            const uint64_t value321 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
            const uint32_t value361 = DAT_145b02960;
            const uint64_t callResult421 = reinterpret_cast<uintptr_t>(TlsGetValue(static_cast<DWORD>(value361)));
            const uint64_t value531 = *reinterpret_cast<const uint64_t*>(callResult421 + 0x60);
            const uint64_t value601 = *reinterpret_cast<const uint64_t*>(value531);
            reinterpret_cast<DispatchInterface141699200_3f*>(value531)->Invoke(value101, (static_cast<uint32_t>(value321) - static_cast<uint32_t>(value101)));
        }
    }
    *reinterpret_cast<uint8_t*>(arg1 + 0x20) = 0;
    *reinterpret_cast<uint64_t*>(arg1) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x10) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x18) = static_cast<uint64_t>(0);
    return 0;
}
}   // namespace f4m_141699200

// @f4 0x141699270
namespace f4m_141699270 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
extern "C" __declspec(dllimport) int __stdcall TlsSetValue(unsigned long index, void* value);

class MemoryAllocator
{
public:
    virtual ~MemoryAllocator();
    virtual void* BlockAlloc(int32_t size);
};

struct StackAllocator
{
    void* dispatch;
    void* implementation;
    int32_t slabSize;
    void* cursor;
    void* limit;
    void* firstNonLifoEnd;
    void* cachedEmptySlab;
    MemoryAllocator* slabAllocator;
    MemoryAllocator* largeAllocator;
    MemoryAllocator* internalAllocator;
};

struct MemoryRouter
{
    StackAllocator stack;
    MemoryAllocator* temporary;
    MemoryAllocator* heap;
    MemoryAllocator* debug;
};

struct ThreadDebugState
{
    void* activeScope;
    void* previousScope;
    void* firstRecord;
    void* lastRecord;
    bool enabled;
};

extern unsigned long DAT_145b02960;
extern unsigned long DAT_145b02f18;

void FUN_141699270()
{
    MemoryRouter* router = static_cast<MemoryRouter*>(TlsGetValue(DAT_145b02960));
    ThreadDebugState* state = static_cast<ThreadDebugState*>(router->debug->BlockAlloc(sizeof(ThreadDebugState)));
    TlsSetValue(DAT_145b02f18, state);
    state->enabled = false;
    state->activeScope = 0;
    state->firstRecord = 0;
    state->previousScope = 0;
    state->lastRecord = 0;
}
}   // namespace f4m_141699270

// @f4 0x1416992d0
namespace f4m_1416992d0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t index);
extern "C" __declspec(dllimport) int __stdcall TlsSetValue(uint32_t index, void* value);
extern "C" void FUN_141699200(void* self);
extern "C" uint32_t DAT_145b02f18;
extern "C" uint32_t DAT_145b02960;

extern "C" void FUN_1416992d0()
{
    void* value = TlsGetValue(DAT_145b02f18);
    void* saved = value;
    FUN_141699200(value);
    void* other = TlsGetValue(DAT_145b02960);
    void* obj = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(other) + 0x60);
    void** vtable = *reinterpret_cast<void***>(obj);
    typedef void (__fastcall *Fn)(void*, void*, uint32_t);
    Fn fn = reinterpret_cast<Fn>(vtable[2]);
    fn(obj, saved, 0x28);
    TlsSetValue(DAT_145b02f18, nullptr);
}
}   // namespace f4m_1416992d0

// @f4 0x141699350
namespace f4m_141699350 {
struct Allocator { virtual void slot0(); virtual void slot1(); virtual void slot2(); virtual void* Allocate(int& bytes); char* FUN_141699350(int& count); };
char* Allocator::FUN_141699350(int& count) { int bytes=count; void* p=Allocate(bytes); count=bytes; return static_cast<char*>(p); }
}   // namespace f4m_141699350

// @f4 0x141699390
namespace f4m_141699390 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long DAT_145b02960;

class Allocator_141699390 {
public:
    virtual void Slot00();
    virtual void* Slot01(unsigned int size);
};

// src: reasoned; the per-thread context keeps a second allocator at +0x60
struct ThreadContext_141699390 {
    char unk00[0x60];
    Allocator_141699390* allocator;  // 60
};

// src: Windows import (TlsGetValue); allocates count 40-byte items from this thread +0x60 allocator (slot 1). Name unknown.
void* FUN_141699390(unsigned int count)
{
    ThreadContext_141699390* context = static_cast<ThreadContext_141699390*>(TlsGetValue(DAT_145b02960));
    return context->allocator->Slot01(count * 40);
}
}   // namespace f4m_141699390

// @f4 0x1416993c0
namespace f4m_1416993c0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t index);
extern "C" uint32_t DAT_145b02960;

struct TlsBlock_1416993c0 {
    uint8_t unk00[0x60];
    void* unk60;
};

struct Target_1416993c0 {
    void* vtable;
};

extern "C" void FUN_1416993c0(void* self, uint32_t index)
{
    TlsBlock_1416993c0* tls = static_cast<TlsBlock_1416993c0*>(TlsGetValue(DAT_145b02960));
    Target_1416993c0* target = static_cast<Target_1416993c0*>(tls->unk60);
    void** vtable = static_cast<void**>(target->vtable);
    typedef void (*Func)(void*, void*, uint32_t);
    Func func = reinterpret_cast<Func>(vtable[2]);
    func(target, self, index * 40);
}
}   // namespace f4m_1416993c0

// @f4 0x141699400
namespace f4m_141699400 {
class DispatchInterface141699400_27 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};

extern uint32_t DAT_145b02960;

uint64_t FUN_141699400(uint64_t arg1)
{
    uint32_t outputValue1;
    const uint32_t value1 = DAT_145b02960;
    const uint64_t callResult1 = reinterpret_cast<uintptr_t>(TlsGetValue(static_cast<DWORD>(value1)));
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(callResult1 + 0x60);
    const uint32_t value4 = *reinterpret_cast<const uint32_t*>(arg1);
    outputValue1 = value4;
    const uint64_t callResult2 = reinterpret_cast<DispatchInterface141699400_27*>(value3)->Invoke(reinterpret_cast<uintptr_t>(&outputValue1));
    const uint32_t value8 = outputValue1;
    *reinterpret_cast<uint32_t*>(arg1) = value8;
    return callResult2;
}
}   // namespace f4m_141699400

// @f4 0x141699440
namespace f4m_141699440 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Allocator interface; only the buffer free (slot 4) is used here.
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

// Per-thread memory router; the allocator used here sits at 0x60.
struct hkMemoryRouter
{
    uint8_t pad00[0x60];
    hkMemoryAllocator* allocator;  // 0x60
};

// TLS slot holding the current thread's memory router.
extern unsigned long DAT_145b02960;

// Returns a buffer to the current thread's router allocator.
void FUN_141699440(void* buffer, int numBytes)
{
    hkMemoryRouter* router = (hkMemoryRouter*)TlsGetValue(DAT_145b02960);
    router->allocator->bufFree(buffer, numBytes);
}
}   // namespace f4m_141699440

// @f4 0x141699480
namespace f4m_141699480 {
extern "C" __declspec(dllimport) unsigned long __stdcall TlsAlloc();

// src: reasoned layout: a thread-local slot index
struct TlsSlot_141699480 {
    unsigned long index;  // 00
};

// src: Windows import (TlsAlloc); allocates the slot index and returns the object. Name unknown.
TlsSlot_141699480* FUN_141699480(TlsSlot_141699480* slot)
{
    slot->index = TlsAlloc();
    return slot;
}
}   // namespace f4m_141699480

// @f4 0x141699530
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatTwo")
namespace f4m_141699530 {
#define g_vectorfConstants DAT_143828450
#define hkSse_floatTwo DAT_142db9e90

extern const float DAT_142d8342c;
extern const float DAT_142c7a5e0;

class hkIntSpaceUtil
{
public:
    void set(const hkAabb& aabb);

private:
    hkVector4f m_offsetLow;
    hkVector4f m_offsetHigh;
    hkVector4f m_scale;
    hkVector4f m_inverseScale;
    hkAabb m_aabb;
};

// src: PC_PDB_2019 0x141699530
void hkIntSpaceUtil::set(const hkAabb& aabb)
{
    m_aabb = aabb;
    hkVector4f range;
    range.setSub(aabb.m_max, aabb.m_min);
    hkVector4f inverseRange;
    inverseRange.setReciprocal3(range);

    float cells = DAT_142d8342c;
    hkVector4f cellSize;
    cellSize.setMul(hkSimdFloat32::fromFloat(cells), range);
    cells = DAT_142c7a5e0;
    m_scale.setMul(hkSimdFloat32::fromFloat(cells), inverseRange);
    m_offsetLow.setNeg<4>(aabb.m_min);
    m_offsetHigh.setAdd(cellSize, m_offsetLow);
    m_scale.zeroComponent<3>();
    m_offsetLow.zeroComponent<3>();
    m_offsetHigh.zeroComponent<3>();
    m_inverseScale.setReciprocal4(m_scale);
    m_inverseScale.zeroComponent<3>();
}
}   // namespace f4m_141699530
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x141699630
namespace f4m_141699630 {
// One Newton-Raphson step refining an approximate reciprocal of four floats.
__m128 FUN_141699630(const __m128* values)
{
    const __m128 estimate = _mm_rcp_ps(*values);
    const __m128 product = _mm_mul_ps(*values, estimate);
    return _mm_mul_ps(_mm_sub_ps(_mm_set1_ps(2.0f), product), estimate);
}
}   // namespace f4m_141699630

// @f4 0x141699650
namespace f4m_141699650 {
struct Vector4
{
    __m128 value;
};

// Reciprocal square root of four values with one Newton-Raphson refinement step.
__m128 FUN_141699650(const Vector4* vector)
{
    const __m128 estimate = _mm_rsqrt_ps(vector->value);
    const __m128 squared = _mm_mul_ps(_mm_mul_ps(vector->value, estimate), estimate);
    const __m128 residual = _mm_sub_ps(_mm_set1_ps(3.0f), squared);
    return _mm_mul_ps(residual, _mm_mul_ps(_mm_set1_ps(0.5f), estimate));
}
}   // namespace f4m_141699650

// @f4 0x141699680
namespace f4m_141699680 {
// Reasoned: the square root of a float.
float FUN_141699680(float value)
{
    return _mm_cvtss_f32(_mm_sqrt_ss(_mm_load_ss(&value)));
}
}   // namespace f4m_141699680

// @f4 0x1416996a0
namespace f4m_1416996a0 {
// src: reasoned; clears the sign bit of each lane (a vector absolute value). Name unknown.
__m128 FUN_1416996a0(const __m128i* value)
{
    return _mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(*value, 1), 1));
}
}   // namespace f4m_1416996a0

// @f4 0x1416996c0
namespace f4m_1416996c0 {
extern "C" __m128 DAT_142dc0140;

extern "C" __m128 FUN_1416996c0(__m128* self)
{
    __m128 xmm3 = DAT_142dc0140;
    __m128 xmm4 = *self;
    __m128 xmm2 = _mm_sub_ps(xmm4, xmm3);
    __m128i xmm0i = _mm_slli_epi32(_mm_castps_si128(xmm4), 1);
    xmm0i = _mm_srli_epi32(xmm0i, 1);
    xmm2 = _mm_add_ps(xmm2, xmm3);
    xmm2 = _mm_add_ps(xmm2, xmm3);
    xmm2 = _mm_sub_ps(xmm2, xmm3);
    __m128 xmm0 = _mm_castsi128_ps(xmm0i);
    xmm3 = _mm_cmplt_ps(xmm3, xmm0);
    xmm0 = xmm4;
    xmm4 = _mm_and_ps(xmm4, xmm3);
    xmm0 = _mm_cmplt_ps(xmm0, xmm2);
    __m128 xmm1 = _mm_cvtepi32_ps(_mm_castps_si128(xmm0));
    xmm0 = xmm3;
    xmm1 = _mm_add_ps(xmm1, xmm2);
    xmm0 = _mm_andnot_ps(xmm0, xmm1);
    xmm0 = _mm_or_ps(xmm0, xmm4);
    return xmm0;
}
}   // namespace f4m_1416996c0

// @f4 0x141699710
namespace f4m_141699710 {
// Vector constants used by the sine approximation: pi, 2*pi, 4/pi, -4/pi^2 and 0.225,
// four floats each.  src: reasoned name
extern "C" const __m128 DAT_142db9e10;
extern "C" const __m128 DAT_142db9e20;
extern "C" const __m128 DAT_142db9e40;
extern "C" const __m128 DAT_142dc0150;
extern "C" const __m128 DAT_142dc0160;

// Fast sine of four angles at once: the angle range is folded into [-pi, pi) and the
// remaining arc is approximated with the cubic y*(0.775 + 0.225*|y|).
// src: reasoned name
__m128 FUN_141699710(const float* angles)
{
    __m128 x = _mm_load_ps(angles);

    __m128 high = _mm_cmpnlt_ps(x, DAT_142db9e10);
    x = _mm_sub_ps(x, _mm_and_ps(high, DAT_142db9e20));

    __m128 y = _mm_mul_ps(DAT_142db9e40, x);

    __m128 absX = _mm_castsi128_ps(
        _mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(x), 1), 1));
    __m128 q = _mm_mul_ps(_mm_mul_ps(absX, x), DAT_142dc0150);
    q = _mm_add_ps(q, y);

    __m128 absQ = _mm_castsi128_ps(
        _mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(q), 1), 1));
    __m128 r = _mm_sub_ps(_mm_mul_ps(absQ, q), q);
    r = _mm_mul_ps(r, DAT_142dc0160);
    return _mm_add_ps(r, q);
}
}   // namespace f4m_141699710

// @f4 0x141699780
namespace f4m_141699780 {
extern __m128 DAT_142db9e00;
extern __m128 DAT_142db9e40;
extern __m128 DAT_142db9e50;
extern __m128 DAT_142db9e60;
extern __m128 DAT_142db9e70;
extern __m128i DAT_142db9ec0;
extern __m128 DAT_142db9dd0;
extern __m128 DAT_142db9de0;
extern __m128 DAT_142db9df0;
extern __m128 DAT_142db9eb0;
extern __m128 DAT_142db9e80;
extern __m128 DAT_142db9da0;
extern __m128 DAT_142db9db0;
extern __m128 DAT_142db9dc0;

// Four-lane math routine driven by constant tables.
__m128 FUN_141699780(const __m128* input)
{
    __m128 x = _mm_andnot_ps(DAT_142db9e00, *input);
    __m128 signBit = _mm_and_ps(DAT_142db9e00, *input);

    __m128 y = _mm_mul_ps(x, DAT_142db9e40);

    __m128i one = DAT_142db9ec0;
    __m128i two = _mm_add_epi32(one, one);
    __m128i four = _mm_add_epi32(two, two);
    __m128i quadrant = _mm_cvttps_epi32(y);
    quadrant = _mm_add_epi32(quadrant, one);
    quadrant = _mm_andnot_si128(one, quadrant);
    y = _mm_cvtepi32_ps(quadrant);
    __m128i swap = _mm_and_si128(quadrant, four);
    swap = _mm_slli_epi32(swap, 29);
    signBit = _mm_xor_ps(signBit, _mm_castsi128_ps(swap));

    __m128 reduce1 = DAT_142db9e50;
    __m128 reduce2 = DAT_142db9e60;
    __m128 reduce3 = DAT_142db9e70;
    reduce1 = _mm_mul_ps(y, reduce1);
    reduce2 = _mm_mul_ps(y, reduce2);
    reduce3 = _mm_mul_ps(y, reduce3);
    x = _mm_add_ps(x, reduce1);
    x = _mm_add_ps(x, reduce2);
    x = _mm_add_ps(x, reduce3);

    y = DAT_142db9dd0;
    __m128 z = _mm_mul_ps(x, x);
    y = _mm_mul_ps(y, z);
    y = _mm_add_ps(y, DAT_142db9de0);
    y = _mm_mul_ps(y, z);
    y = _mm_add_ps(y, DAT_142db9df0);
    y = _mm_mul_ps(y, z);
    y = _mm_mul_ps(y, z);
    __m128 half = _mm_mul_ps(z, DAT_142db9eb0);
    y = _mm_sub_ps(y, half);
    y = _mm_add_ps(y, DAT_142db9e80);

    __m128 y2 = DAT_142db9da0;
    y2 = _mm_mul_ps(y2, z);
    y2 = _mm_add_ps(y2, DAT_142db9db0);
    y2 = _mm_mul_ps(y2, z);
    y2 = _mm_add_ps(y2, DAT_142db9dc0);
    y2 = _mm_mul_ps(y2, z);
    y2 = _mm_mul_ps(y2, x);
    y2 = _mm_add_ps(y2, x);

    quadrant = _mm_and_si128(quadrant, two);
    quadrant = _mm_cmpeq_epi32(quadrant, _mm_setzero_si128());
    __m128 polyMask = _mm_castsi128_ps(quadrant);
    y2 = _mm_and_ps(polyMask, y2);
    y = _mm_andnot_ps(polyMask, y);
    y = _mm_or_ps(y, y2);

    y = _mm_min_ps(y, DAT_142db9e80);
    y = _mm_xor_ps(y, signBit);
    return y;
}
}   // namespace f4m_141699780

// @f4 0x1416998d0
namespace f4m_1416998d0 {
extern __m128 DAT_142db9e00;
extern __m128 DAT_142db9e40;
extern __m128 DAT_142db9e50;
extern __m128 DAT_142db9e60;
extern __m128 DAT_142db9e70;
extern __m128i DAT_142db9ec0;
extern __declspec(align(16)) float DAT_142db9dd0[4];
extern __m128 DAT_142db9de0;
extern __m128 DAT_142db9df0;
extern __declspec(align(16)) float DAT_142db9eb0[4];
extern __m128 DAT_142db9e80;
extern __declspec(align(16)) float DAT_142db9da0[4];
extern __m128 DAT_142db9db0;
extern __m128 DAT_142db9dc0;

// Four-lane polynomial approximation with range reduction and quadrant select.
__m128 FUN_1416998d0(__m128 value)
{
    __m128 magnitude = _mm_andnot_ps(DAT_142db9e00, value);
    __m128i two = _mm_add_epi32(DAT_142db9ec0, DAT_142db9ec0);
    __m128i count = _mm_cvttps_epi32(_mm_mul_ps(DAT_142db9e40, magnitude));
    count = _mm_add_epi32(count, DAT_142db9ec0);
    count = _mm_andnot_si128(DAT_142db9ec0, count);
    __m128 countF = _mm_cvtepi32_ps(count);
    __m128i shifted = _mm_sub_epi32(count, two);
    __m128i quadrant = _mm_and_si128(shifted, two);
    __m128i four = _mm_add_epi32(two, two);
    __m128i sign = _mm_slli_epi32(_mm_andnot_si128(shifted, four), 29);
    __m128 stepB = _mm_mul_ps(DAT_142db9e60, countF);
    __m128 stepC = _mm_mul_ps(DAT_142db9e70, countF);
    __m128 stepA = _mm_mul_ps(DAT_142db9e50, countF);
    __m128 reduced = _mm_add_ps(stepA, magnitude);
    reduced = _mm_add_ps(reduced, stepB);
    reduced = _mm_add_ps(reduced, stepC);
    __m128 select = _mm_castsi128_ps(_mm_cmpeq_epi32(quadrant, _mm_setzero_si128()));
    __m128 square = _mm_mul_ps(reduced, reduced);
    __m128 damping = _mm_mul_ps(_mm_load_ps(DAT_142db9eb0), square);
    __m128 evenPart = _mm_mul_ps(_mm_load_ps(DAT_142db9dd0), square);
    evenPart = _mm_add_ps(evenPart, DAT_142db9de0);
    evenPart = _mm_mul_ps(evenPart, square);
    evenPart = _mm_add_ps(evenPart, DAT_142db9df0);
    evenPart = _mm_mul_ps(evenPart, square);
    evenPart = _mm_mul_ps(evenPart, square);
    evenPart = _mm_sub_ps(evenPart, damping);
    evenPart = _mm_add_ps(evenPart, DAT_142db9e80);
    __m128 oddPart = _mm_mul_ps(_mm_load_ps(DAT_142db9da0), square);
    oddPart = _mm_add_ps(oddPart, DAT_142db9db0);
    oddPart = _mm_mul_ps(oddPart, square);
    oddPart = _mm_add_ps(oddPart, DAT_142db9dc0);
    oddPart = _mm_mul_ps(oddPart, square);
    oddPart = _mm_mul_ps(oddPart, reduced);
    oddPart = _mm_add_ps(oddPart, reduced);
    __m128 result = _mm_or_ps(_mm_and_ps(oddPart, select), _mm_andnot_ps(select, evenPart));
    result = _mm_min_ps(result, DAT_142db9e80);
    return _mm_xor_ps(result, _mm_castsi128_ps(sign));
}
}   // namespace f4m_1416998d0

// @f4 0x141699a00
namespace f4m_141699a00 {
extern "C" const __m128 DAT_142db9da0;
extern "C" const __m128 DAT_142db9db0;
extern "C" const __m128 DAT_142db9dc0;
extern "C" const __m128 DAT_142db9dd0;
extern "C" const __m128 DAT_142db9de0;
extern "C" const __m128 DAT_142db9df0;
extern "C" const __m128 DAT_142db9e00;
extern "C" const __m128 DAT_142db9e40;
extern "C" const __m128 DAT_142db9e50;
extern "C" const __m128 DAT_142db9e60;
extern "C" const __m128 DAT_142db9e70;
extern "C" const __m128 DAT_142db9e80;
extern "C" const __m128 DAT_142db9eb0;
extern "C" const __m128i DAT_142db9ec0;

namespace hkMath {

// src: PC_PDB_2019 0x141699a00
void quadSinCos_141699a00(__m128 inX, __m128& s, __m128& c) {
    __m128 x = _mm_andnot_ps(DAT_142db9e00, inX);
    __m128 sign_bit_sin = _mm_and_ps(inX, DAT_142db9e00);

    __m128 y = _mm_mul_ps(x, DAT_142db9e40);

    __m128i one = DAT_142db9ec0;
    __m128i two = _mm_add_epi32(one, one);
    __m128i four = _mm_add_epi32(two, two);

    __m128i emm2 = _mm_cvttps_epi32(y);
    emm2 = _mm_add_epi32(emm2, one);
    emm2 = _mm_andnot_si128(one, emm2);
    y = _mm_cvtepi32_ps(emm2);

    __m128i emm4 = emm2;

    __m128i poly_i = _mm_and_si128(emm2, two);

    __m128i swap_sign_sin = _mm_and_si128(emm2, four);
    swap_sign_sin = _mm_slli_epi32(swap_sign_sin, 29);

    emm4 = _mm_sub_epi32(emm4, two);
    emm4 = _mm_andnot_si128(emm4, four);
    emm4 = _mm_slli_epi32(emm4, 29);

    sign_bit_sin = _mm_xor_ps(_mm_castsi128_ps(swap_sign_sin), sign_bit_sin);
    __m128 sign_bit_cos = _mm_castsi128_ps(emm4);

    __m128 xmm1 = _mm_mul_ps(y, DAT_142db9e50);
    __m128 xmm2 = _mm_mul_ps(y, DAT_142db9e60);
    __m128 xmm3 = _mm_mul_ps(y, DAT_142db9e70);
    x = _mm_add_ps(xmm1, x);
    x = _mm_add_ps(x, xmm2);
    x = _mm_add_ps(x, xmm3);

    __m128 z = _mm_mul_ps(x, x);
    __m128 y1 = DAT_142db9dd0;
    y1 = _mm_mul_ps(y1, z);
    y1 = _mm_add_ps(y1, DAT_142db9de0);
    y1 = _mm_mul_ps(y1, z);
    y1 = _mm_add_ps(y1, DAT_142db9df0);
    y1 = _mm_mul_ps(y1, z);
    y1 = _mm_mul_ps(y1, z);
    __m128 tmp = DAT_142db9eb0;
    tmp = _mm_mul_ps(tmp, z);
    y1 = _mm_sub_ps(y1, tmp);
    y1 = _mm_add_ps(y1, DAT_142db9e80);

    __m128 y2 = DAT_142db9da0;
    y2 = _mm_mul_ps(y2, z);
    y2 = _mm_add_ps(y2, DAT_142db9db0);
    y2 = _mm_mul_ps(y2, z);
    y2 = _mm_add_ps(y2, DAT_142db9dc0);
    y2 = _mm_mul_ps(y2, z);
    y2 = _mm_mul_ps(y2, x);
    y2 = _mm_add_ps(y2, x);

    poly_i = _mm_cmpeq_epi32(poly_i, _mm_setzero_si128());
    __m128 poly_mask = _mm_castsi128_ps(poly_i);
    __m128 ysin2 = _mm_and_ps(poly_mask, y2);
    __m128 ysin1 = _mm_andnot_ps(poly_mask, y1);
    y2 = _mm_sub_ps(y2, ysin2);
    y1 = _mm_sub_ps(y1, ysin1);

    __m128 yc = _mm_add_ps(y2, y1);
    __m128 ys = _mm_add_ps(ysin1, ysin2);

    yc = _mm_min_ps(yc, DAT_142db9e80);
    ys = _mm_min_ps(ys, DAT_142db9e80);

    s = _mm_xor_ps(sign_bit_sin, ys);
    c = _mm_xor_ps(sign_bit_cos, yc);
}

}  // namespace hkMath
}   // namespace f4m_141699a00

// @f4 0x141699b80
namespace f4m_141699b80 {
// Four-lane constants of the vector arcsine.  src: reasoned name
extern "C" __m128 DAT_142db9e00;  // -0.0
extern "C" __m128 DAT_142db9e30;  // pi/2
extern "C" __m128 DAT_142db9e80;  // 1.0
extern "C" __m128 DAT_142db9eb0;  // 0.5
extern "C" __m128 DAT_142dc0170;  // 1e-4
extern "C" __m128 DAT_142dc0180;
extern "C" __m128 DAT_142dc0190;
extern "C" __m128 DAT_142dc01a0;
extern "C" __m128 DAT_142dc01b0;
extern "C" __m128 DAT_142dc01c0;

// Approximates asin for four floats at once.  src: reasoned name
__m128 FUN_141699b80(__m128* in)
{
    __m128 negzero = DAT_142db9e00;
    __m128 x = *(const __m128*)in;
    __m128 one = DAT_142db9e80;
    __m128 half = DAT_142db9eb0;

    __m128 ax = _mm_andnot_ps(negzero, x);
    __m128 sign = _mm_and_ps(x, negzero);

    ax = _mm_min_ps(one, ax);
    __m128 t = _mm_sub_ps(one, ax);
    __m128 tiny = _mm_cmplt_ps(ax, DAT_142dc0170);
    t = _mm_mul_ps(t, half);
    __m128 sq = _mm_sqrt_ps(t);
    __m128 large = _mm_cmplt_ps(half, ax);

    __m128 y = _mm_or_ps(_mm_and_ps(large, sq), _mm_andnot_ps(large, ax));
    __m128 z = _mm_or_ps(_mm_and_ps(large, t), _mm_andnot_ps(large, _mm_mul_ps(ax, ax)));

    __m128 p = _mm_mul_ps(DAT_142dc0180, z);
    p = _mm_add_ps(p, DAT_142dc0190);
    p = _mm_mul_ps(p, z);
    p = _mm_add_ps(p, DAT_142dc01a0);
    p = _mm_mul_ps(p, z);
    p = _mm_add_ps(p, DAT_142dc01b0);
    p = _mm_mul_ps(p, z);
    p = _mm_add_ps(p, DAT_142dc01c0);
    p = _mm_mul_ps(p, z);
    p = _mm_mul_ps(p, y);
    p = _mm_add_ps(p, y);

    __m128 r = _mm_or_ps(_mm_and_ps(large, _mm_sub_ps(DAT_142db9e30, _mm_add_ps(p, p))),
                         _mm_andnot_ps(large, p));

    r = _mm_or_ps(_mm_andnot_ps(tiny, r), _mm_and_ps(tiny, ax));

    return _mm_xor_ps(r, sign);
}
}   // namespace f4m_141699b80

// @f4 0x141699c80
namespace f4m_141699c80 {
extern const __m128 DAT_142db9e80;
extern const __m128 DAT_142db9e00;
extern const __m128 DAT_142dc0180;
extern const __m128 DAT_142db9eb0;
extern const __m128 DAT_142dc0170;
extern const __m128 DAT_142db9e30;
extern const __m128 DAT_142dc0190;
extern const __m128 DAT_142dc01a0;
extern const __m128 DAT_142dc01b0;
extern const __m128 DAT_142dc01c0;

// Four-wide polynomial approximation with a half-angle reduction above one half.
__m128 FUN_141699c80(__m128 value)
{
    __m128 magnitude = _mm_min_ps(DAT_142db9e80, _mm_andnot_ps(DAT_142db9e00, value));
    __m128 sign = _mm_and_ps(value, DAT_142db9e00);
    __m128 reduced = _mm_mul_ps(_mm_sub_ps(DAT_142db9e80, magnitude), DAT_142db9eb0);
    __m128 isSmall = _mm_cmplt_ps(magnitude, DAT_142dc0170);
    __m128 isLarge = _mm_cmplt_ps(DAT_142db9eb0, magnitude);
    __m128 root = _mm_sqrt_ps(reduced);
    __m128 x = _mm_or_ps(_mm_and_ps(root, isLarge), _mm_andnot_ps(isLarge, magnitude));
    __m128 y = _mm_or_ps(_mm_andnot_ps(isLarge, _mm_mul_ps(magnitude, magnitude)), _mm_and_ps(isLarge, reduced));
    __m128 poly = _mm_mul_ps(DAT_142dc0180, y);
    poly = _mm_mul_ps(_mm_add_ps(poly, DAT_142dc0190), y);
    poly = _mm_mul_ps(_mm_add_ps(poly, DAT_142dc01a0), y);
    poly = _mm_mul_ps(_mm_add_ps(poly, DAT_142dc01b0), y);
    poly = _mm_mul_ps(_mm_add_ps(poly, DAT_142dc01c0), y);
    __m128 result = _mm_add_ps(_mm_mul_ps(poly, x), x);
    __m128 folded = _mm_or_ps(_mm_and_ps(_mm_sub_ps(DAT_142db9e30, _mm_add_ps(result, result)), isLarge), _mm_andnot_ps(isLarge, result));
    __m128 selected = _mm_or_ps(_mm_andnot_ps(isSmall, folded), _mm_and_ps(isSmall, magnitude));
    return _mm_sub_ps(DAT_142db9e30, _mm_xor_ps(selected, sign));
}
}   // namespace f4m_141699c80

// @f4 0x141699e10
namespace f4m_141699e10 {
extern "C" const __m128 DAT_142db9da0;
extern "C" const __m128 DAT_142db9db0;
extern "C" const __m128 DAT_142db9dc0;
extern "C" const __m128 DAT_142db9dd0;
extern "C" const __m128 DAT_142db9de0;
extern "C" const __m128 DAT_142db9df0;
extern "C" const __m128 DAT_142db9e00;
extern "C" const __m128 DAT_142db9e40;
extern "C" const __m128 DAT_142db9e50;
extern "C" const __m128 DAT_142db9e60;
extern "C" const __m128 DAT_142db9e70;
extern "C" const __m128 DAT_142db9e80;
extern "C" const __m128 DAT_142db9eb0;
extern "C" const __m128i DAT_142db9ec0;

namespace hkMath {

__forceinline __m128 quadSinInl_141699e10(const __m128& inX) {
    __m128 sign_bit = _mm_and_ps(DAT_142db9e00, inX);
    __m128 x = _mm_andnot_ps(DAT_142db9e00, inX);
    __m128 y = _mm_mul_ps(x, DAT_142db9e40);

    __m128i one = DAT_142db9ec0;
    __m128i two = _mm_add_epi32(one, one);
    __m128i four = _mm_add_epi32(two, two);

    __m128i emm2 = _mm_cvttps_epi32(y);
    emm2 = _mm_add_epi32(emm2, one);
    emm2 = _mm_andnot_si128(one, emm2);
    y = _mm_cvtepi32_ps(emm2);

    __m128i emm0 = _mm_and_si128(emm2, four);
    emm0 = _mm_slli_epi32(emm0, 29);

    emm2 = _mm_and_si128(emm2, two);
    emm2 = _mm_cmpeq_epi32(emm2, _mm_setzero_si128());

    __m128 swap_sign_bit = _mm_castsi128_ps(emm0);
    __m128 poly_mask = _mm_castsi128_ps(emm2);
    sign_bit = _mm_xor_ps(swap_sign_bit, sign_bit);

    __m128 xmm1 = _mm_mul_ps(y, DAT_142db9e50);
    __m128 xmm2 = _mm_mul_ps(y, DAT_142db9e60);
    __m128 xmm3 = _mm_mul_ps(y, DAT_142db9e70);
    x = _mm_add_ps(x, xmm1);
    x = _mm_add_ps(x, xmm2);
    x = _mm_add_ps(x, xmm3);

    __m128 z = _mm_mul_ps(x, x);
    __m128 y1 = DAT_142db9dd0;
    y1 = _mm_mul_ps(y1, z);
    y1 = _mm_add_ps(y1, DAT_142db9de0);
    y1 = _mm_mul_ps(y1, z);
    y1 = _mm_add_ps(y1, DAT_142db9df0);
    y1 = _mm_mul_ps(y1, z);
    y1 = _mm_mul_ps(y1, z);
    __m128 tmp = _mm_mul_ps(z, DAT_142db9eb0);
    y1 = _mm_sub_ps(y1, tmp);
    y1 = _mm_add_ps(y1, DAT_142db9e80);

    __m128 y2 = DAT_142db9da0;
    y2 = _mm_mul_ps(y2, z);
    y2 = _mm_add_ps(y2, DAT_142db9db0);
    y2 = _mm_mul_ps(y2, z);
    y2 = _mm_add_ps(y2, DAT_142db9dc0);
    y2 = _mm_mul_ps(y2, z);
    y2 = _mm_mul_ps(y2, x);
    y2 = _mm_add_ps(y2, x);

    xmm3 = poly_mask;
    y2 = _mm_and_ps(xmm3, y2);
    y1 = _mm_andnot_ps(xmm3, y1);
    y1 = _mm_or_ps(y2, y1);

    y1 = _mm_min_ps(y1, DAT_142db9e80);
    y1 = _mm_xor_ps(y1, sign_bit);
    return y1;
}

// src: PC_PDB_2019 0x141699e10
float sin_141699e10(float r) {
    __m128 rr = _mm_load_ss(&r);
    return _mm_cvtss_f32(hkMath::quadSinInl_141699e10(rr));
}

}  // namespace hkMath
}   // namespace f4m_141699e10

// @f4 0x141699f60
namespace f4m_141699f60 {
struct VectorConstant_141699f60
{
    union
    {
        float f[4];
        __m128 v;
    };
    operator __m128() const { return v; }
};

extern const VectorConstant_141699f60 DAT_142db9e00;  // sign mask (-0.0f)
extern const VectorConstant_141699f60 DAT_142db9e40;  // 4 / pi
extern const VectorConstant_141699f60 DAT_142db9e50;  // -pi/4 extended-precision part 1
extern const VectorConstant_141699f60 DAT_142db9e60;  // -pi/4 extended-precision part 2
extern const VectorConstant_141699f60 DAT_142db9e70;  // -pi/4 extended-precision part 3
extern const VectorConstant_141699f60 DAT_142db9e80;  // 1.0f
extern const VectorConstant_141699f60 DAT_142db9eb0;  // 0.5f
extern const VectorConstant_141699f60 DAT_142db9dd0;  // cosine coefficient 0
extern const VectorConstant_141699f60 DAT_142db9de0;  // cosine coefficient 1
extern const VectorConstant_141699f60 DAT_142db9df0;  // cosine coefficient 2
extern const VectorConstant_141699f60 DAT_142db9da0;  // sine coefficient 0
extern const VectorConstant_141699f60 DAT_142db9db0;  // sine coefficient 1
extern const VectorConstant_141699f60 DAT_142db9dc0;  // sine coefficient 2
extern const __m128i DAT_142db9ec0; // integer 1

// Cosine of a scalar (Cephes-style polynomial), returned in the low lane.
__m128 FUN_141699f60(float angle)
{
    __m128 x = _mm_andnot_ps(DAT_142db9e00, _mm_load_ss(&angle));
    __m128 y = _mm_mul_ps(DAT_142db9e40, x);

    __m128i one = DAT_142db9ec0;
    __m128i two = _mm_add_epi32(one, one);
    __m128i j = _mm_add_epi32(_mm_cvttps_epi32(y), one);
    j = _mm_andnot_si128(one, j);
    y = _mm_cvtepi32_ps(j);
    j = _mm_sub_epi32(j, two);

    __m128i polyMask = _mm_and_si128(j, two);
    __m128i four = _mm_add_epi32(two, two);
    __m128i sign = _mm_slli_epi32(_mm_andnot_si128(j, four), 29);
    polyMask = _mm_cmpeq_epi32(polyMask, _mm_setzero_si128());

    x = _mm_add_ps(_mm_add_ps(_mm_add_ps(_mm_mul_ps(DAT_142db9e50, y), x), _mm_mul_ps(DAT_142db9e60, y)),
                   _mm_mul_ps(DAT_142db9e70, y));

    __m128 z = _mm_mul_ps(x, x);
    __m128 halfZ = _mm_mul_ps(z, DAT_142db9eb0);
    __m128 cosPoly = _mm_mul_ps(z, DAT_142db9dd0);
    cosPoly = _mm_add_ps(cosPoly, DAT_142db9de0);
    cosPoly = _mm_mul_ps(cosPoly, z);
    cosPoly = _mm_add_ps(cosPoly, DAT_142db9df0);
    cosPoly = _mm_mul_ps(cosPoly, z);
    cosPoly = _mm_mul_ps(cosPoly, z);
    cosPoly = _mm_sub_ps(cosPoly, halfZ);
    cosPoly = _mm_add_ps(cosPoly, DAT_142db9e80);

    __m128 sinPoly = _mm_mul_ps(z, DAT_142db9da0);
    sinPoly = _mm_add_ps(sinPoly, DAT_142db9db0);
    sinPoly = _mm_mul_ps(sinPoly, z);
    sinPoly = _mm_add_ps(sinPoly, DAT_142db9dc0);
    sinPoly = _mm_mul_ps(sinPoly, z);
    sinPoly = _mm_mul_ps(sinPoly, x);
    sinPoly = _mm_add_ps(sinPoly, x);

    __m128 mask = _mm_castsi128_ps(polyMask);
    __m128 result = _mm_or_ps(_mm_and_ps(sinPoly, mask), _mm_andnot_ps(mask, cosPoly));
    result = _mm_min_ps(result, DAT_142db9e80);
    return _mm_xor_ps(result, _mm_castsi128_ps(sign));
}
}   // namespace f4m_141699f60
