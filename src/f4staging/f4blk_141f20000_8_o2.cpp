// src/f4staging/f4blk_141f20000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <emmintrin.h>
#include <intrin.h>
#include <cstdint>
#include <xmmintrin.h>
#include <atomic>

// @f4 0x141f28090
namespace f4m_141f28090 {
// int hkIntVector::horizontalMaxS32<3>() const
// src: PC_PDB_2019 0x141f28090
struct hkIntVector_141f28090
{
    __m128i m_quad;
    int FUN_141f28090() const;
};

int hkIntVector_141f28090::FUN_141f28090() const
{
    const __m128i x = _mm_shuffle_epi32(m_quad, _MM_SHUFFLE(0, 0, 0, 0));
    const __m128i y = _mm_shuffle_epi32(m_quad, _MM_SHUFFLE(1, 1, 1, 1));
    const __m128i z = _mm_shuffle_epi32(m_quad, _MM_SHUFFLE(2, 2, 2, 2));
    const __m128i gt0 = _mm_cmpgt_epi32(x, y);
    const __m128i xy = _mm_or_si128(_mm_andnot_si128(gt0, y), _mm_and_si128(gt0, x));
    const __m128i gt1 = _mm_cmpgt_epi32(xy, z);
    const __m128i xyz = _mm_or_si128(_mm_and_si128(gt1, xy), _mm_andnot_si128(gt1, z));
    return _mm_cvtsi128_si32(xyz);
}
}   // namespace f4m_141f28090

// @f4 0x141f280e0
namespace f4m_141f280e0 {
class hkIntVector {
public:
    template <int N> int horizontalMinS32() const;
    template <int I> void setBroadcast(const hkIntVector& v) { m_quad = _mm_shuffle_epi32(v.m_quad, _MM_SHUFFLE(I, I, I, I)); }
    void setMinS32(const hkIntVector& a, const hkIntVector& b) {
        const __m128i aLtB = _mm_cmpgt_epi32(b.m_quad, a.m_quad);
        m_quad = _mm_or_si128(_mm_and_si128(aLtB, a.m_quad), _mm_andnot_si128(aLtB, b.m_quad));
    }
    int getComponent0() const { return _mm_cvtsi128_si32(m_quad); }
    __m128i m_quad;
};

// src: PC_PDB_2019 0x141f280e0
template <>
int hkIntVector::horizontalMinS32<3>() const {
    hkIntVector x, y, z;
    y.setBroadcast<1>(*this);
    x.setBroadcast<0>(*this);
    z.setBroadcast<2>(*this);
    x.setMinS32(x, y);
    x.setMinS32(x, z);
    return x.getComponent0();
}
}   // namespace f4m_141f280e0

// @f4 0x141f28130
namespace f4m_141f28130 {
struct Mask32_141f28130
{
    int32_t v[8];
};

Mask32_141f28130* FUN_141f28130(const int32_t* source, Mask32_141f28130* dest)
{
    __m128i a = _mm_load_si128((const __m128i*)source);
    __m128i b = _mm_load_si128((const __m128i*)(source + 4));
    a = _mm_srai_epi32(a, 31);
    b = _mm_srai_epi32(b, 31);
    a = _mm_shuffle_epi32(a, 0xf5);
    _mm_store_pd((double*)dest->v, _mm_castsi128_pd(a));
    b = _mm_shuffle_epi32(b, 0xf5);
    _mm_store_pd((double*)(dest->v + 4), _mm_castsi128_pd(b));
    return dest;
}
}   // namespace f4m_141f28130

// @f4 0x141f28160
namespace f4m_141f28160 {
class hkIntVector {
public:
    template <int I> void setComponent(int value);
    __m128i m_quad;
};

// src: PC_PDB_2019 0x141f28160
template <>
void hkIntVector::setComponent<1>(int value) {
    m_quad = _mm_insert_epi16(_mm_insert_epi16(m_quad, value, 2), value >> 16, 3);
}
}   // namespace f4m_141f28160

// @f4 0x141f28180
namespace f4m_141f28180 {
struct hkQuadUlong
{
    __m128i xy;
    __m128i zw;
};

class hkInt64Vector4
{
public:
    template <int Component>
    void setComponent(__int64 value);

    template <int Mode>
    void setShiftRight(const hkInt64Vector4& v, int shift);

private:
    hkQuadUlong m_quad;
};

// src: PC_PDB_2019 0x141f28180
template <>
void hkInt64Vector4::setComponent<3>(__int64 value)
{
    m_quad.zw = _mm_unpacklo_epi64(
        m_quad.zw,
        _mm_unpacklo_epi64(
            _mm_loadl_epi64(reinterpret_cast<const __m128i*>(&value)),
            _mm_setzero_si128()));
}
}   // namespace f4m_141f28180

// @f4 0x141f281c0
namespace f4m_141f281c0 {
struct hkIntVector
{
    __m128i m_quad;
    void FUN_141f281c0(const hkIntVector& v);
};
// src: PC_PDB_2019 0x141f281c0
void hkIntVector::FUN_141f281c0(const hkIntVector& v)
{
    __m128i q = v.m_quad;
    __m128i x = _mm_shuffle_epi32(q, 0);
    __m128i y = _mm_shuffle_epi32(q, 0x55);
    __m128i z = _mm_shuffle_epi32(q, 0xaa);
    __m128i m1 = _mm_cmpgt_epi32(x, y);
    __m128i t = _mm_or_si128(_mm_and_si128(m1, x), _mm_andnot_si128(m1, y));
    __m128i m2 = _mm_cmpgt_epi32(t, z);
    m_quad = _mm_or_si128(_mm_and_si128(m2, t), _mm_andnot_si128(m2, z));
}
}   // namespace f4m_141f281c0

// @f4 0x141f28230
namespace f4m_141f28230 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

struct hkQuadUlong
{
    __m128i lower;
    __m128i upper;
};

class hkInt64Vector4
{
public:
    hkQuadUlong m_quad;

    void FUN_141f28230(const hkInt64Vector4& v);
};

void hkInt64Vector4::FUN_141f28230(const hkInt64Vector4& v)
{
    __m128d upper = _mm_load_pd((const double*)&v.m_quad.upper);
    __m128d swapped = _mm_shuffle_pd(upper, upper, 3);
    __m128i value = _mm_castpd_si128(swapped);
    _mm_store_si128(&m_quad.upper, value);
    _mm_store_si128(&m_quad.lower, value);
}
}   // namespace f4m_141f28230

// @f4 0x141f28250
namespace f4m_141f28250 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

struct hkQuadUlong
{
    __m128i unknown000;
    __m128i unknown010;
};

struct hkInt64Vector4
{
    hkQuadUlong m_quad;

    void FUN_141f28250(const hkInt64Vector4& v);
};

void hkInt64Vector4::FUN_141f28250(const hkInt64Vector4& v)
{
    m_quad.unknown000 = _mm_slli_epi64(v.m_quad.unknown000, 4);
    m_quad.unknown010 = _mm_slli_epi64(v.m_quad.unknown010, 4);
}
}   // namespace f4m_141f28250

// @f4 0x141f28270
namespace f4m_141f28270 {
struct hkQuadUlong
{
    __m128i xy;
    __m128i zw;
};

class hkInt64Vector4
{
public:
    template <int Component>
    void setComponent(__int64 value);

    template <int Mode>
    void setShiftRight(const hkInt64Vector4& v, int shift);

private:
    hkQuadUlong m_quad;
};

// src: PC_PDB_2019 0x141f28270
template <>
void hkInt64Vector4::setShiftRight<1>(const hkInt64Vector4& v, int shift)
{
    m_quad.xy = _mm_srli_epi64(v.m_quad.xy, shift);
    m_quad.zw = _mm_srli_epi64(v.m_quad.zw, shift);
}
}   // namespace f4m_141f28270

// @f4 0x141f282a0
namespace f4m_141f282a0 {
class hkInt64Vector4
{
public:
    __m128i m_quad[2];  // 0x00, 0x10

    template <int SHIFT>
    void setShiftRight(const hkInt64Vector4& v)
    {
        m_quad[0] = _mm_srli_epi64(v.m_quad[0], SHIFT);
        m_quad[1] = _mm_srli_epi64(v.m_quad[1], SHIFT);
    }
};

void FUN_141f282a0(hkInt64Vector4* pThis, const hkInt64Vector4* pValue)
{
    pThis->setShiftRight<0>(*pValue);
}
}   // namespace f4m_141f282a0

// @f4 0x141f282c0
namespace f4m_141f282c0 {
void FUN_141f282c0(__m128i* result, const __m128i* source)
{
    __m128i shifted = _mm_srli_si128(_mm_load_si128(source), 3);
    __m128i high = _mm_slli_epi64(shifted, 0x3f);
    __m128i low = _mm_srli_epi64(shifted, 1);
    high = _mm_castps_si128(_mm_shuffle_ps(_mm_castsi128_ps(high), _mm_castsi128_ps(_mm_setzero_si128()), 0x4e));
    _mm_store_si128(result, _mm_or_si128(high, low));
}
}   // namespace f4m_141f282c0

// @f4 0x141f282f0
namespace f4m_141f282f0 {
void FUN_141f282f0(__m128i* result, const __m128i* source)
{
    __m128i shifted = _mm_srli_si128(_mm_load_si128(source), 3);
    __m128i high = _mm_slli_epi64(shifted, 0x3f);
    __m128i low = _mm_srli_epi64(shifted, 1);
    high = _mm_castps_si128(_mm_shuffle_ps(_mm_castsi128_ps(high), _mm_castsi128_ps(_mm_setzero_si128()), 0x4e));
    _mm_store_si128(result, _mm_or_si128(high, low));
}
}   // namespace f4m_141f282f0

// @f4 0x141f28320
namespace f4m_141f28320 {
struct Obj_141f28320
{
    void* FUN_141f28320();
};

void* Obj_141f28320::FUN_141f28320()
{
    return this;
}
}   // namespace f4m_141f28320

// @f4 0x141f28330
namespace f4m_141f28330 {
struct Object;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    unsigned int mc; // +0xc
};


Object* FUN_141f28330(Object* apArg1)
{
    apArg1->mc = 0x80000000;
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    return apArg1;
}
}   // namespace f4m_141f28330

// @f4 0x141f28350
namespace f4m_141f28350 {
struct Obj_141f28350
{
    void* FUN_141f28350();
};

void* Obj_141f28350::FUN_141f28350()
{
    return this;
}
}   // namespace f4m_141f28350

// @f4 0x141f28360
namespace f4m_141f28360 {
struct Object;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    unsigned int mc; // +0xc
};


Object* FUN_141f28360(Object* apArg1)
{
    apArg1->mc = 0x80000000;
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    return apArg1;
}
}   // namespace f4m_141f28360

// @f4 0x141f28380
namespace f4m_141f28380 {
// src: PC_PDB_2019 0x140060630 (twin 0x141f28380)

struct hkMemoryAllocator_141f28380 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141f28380 {
    uint64_t f[2];
};

template <typename T>
struct hkArray_141f28380 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141f28380*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141f28380<Elem_141f28380>;
}   // namespace f4m_141f28380

// @f4 0x141f283e0
namespace f4m_141f283e0 {
// src: PC_PDB_2019 0x140060630 (twin 0x141f283e0)

struct hkMemoryAllocator_141f283e0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141f283e0 {
    uint64_t f[8];
};

template <typename T>
struct hkArray_141f283e0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141f283e0*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141f283e0<Elem_141f283e0>;
}   // namespace f4m_141f283e0

// @f4 0x141f28450
namespace f4m_141f28450 {
// addr: 0x1400656d0
// src: reasoned

extern unsigned int DAT_145b02960;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned int index);

struct ThreadData_1400656d0
{
    uint8_t unk00[0x58];
    void* unk58;
};

struct Allocator_1400656d0
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* object, uint32_t size);
};

void FUN_141f28450(void* object)
{
    if (object != nullptr)
    {
        void* tls = TlsGetValue(DAT_145b02960);
        ThreadData_1400656d0* threadData = (ThreadData_1400656d0*)tls;
        Allocator_1400656d0* allocator = (Allocator_1400656d0*)threadData->unk58;
        allocator->unk10(object, 0x30);
    }
}
}   // namespace f4m_141f28450

// @f4 0x141f28490
namespace f4m_141f28490 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long DAT_145b02960;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void FUN_141f28490(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141f28490

// @f4 0x141f284f0
namespace f4m_141f284f0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;

struct HeapAlloc {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void* p, uint32_t size);
};

extern "C" void* DAT_14382a4d0[];

struct TlsAlloc {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    TlsAlloc* alloc58;
};

struct hkArr {
    void* data;
    uint32_t size;
    uint32_t capAndFlags;
};

hkArr* target_141f284f0(hkArr* self, uint32_t flags) {
    uint32_t cap = self->capAndFlags;
    self->size = 0;
    if ((cap & 0x80000000u) == 0) {
        reinterpret_cast<HeapAlloc*>(DAT_14382a4d0)->Free(self->data, static_cast<uint32_t>((cap & 0x3fffffffu) * static_cast<size_t>(16)));
    }
    self->data = nullptr;
    self->capAndFlags = 0x80000000u;
    if (flags & 1) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, 0x30);
    }
    return self;
}
}   // namespace f4m_141f284f0

// @f4 0x141f28570
namespace f4m_141f28570 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_141f22f10(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_141f28570(hkObj* self, uint32_t flags) {
    FUN_141f22f10(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x40 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141f28570

// @f4 0x141f285d0
namespace f4m_141f285d0 {
struct Plane
{
    __m128 m_iEqn0;
    __m128 m_iEqn1;
    __m128 m_dEqn0;
    __m128 m_dEqn1;
};

struct hkArrayBasePlane
{
    Plane* m_data;
    int m_size;
    int m_capacityAndFlags;

    void FUN_141f285d0(void* alloc, const Plane* items, int count);
};

extern "C" void FUN_1414d7140(int* result, void* alloc, void** data, int capacity, int alignment);

void hkArrayBasePlane::FUN_141f285d0(void* alloc, const Plane* items, int count)
{
    int newSize = m_size + count;
    int capacity = m_capacityAndFlags & 0x3fffffff;
    if (newSize > capacity)
    {
        std::atomic_signal_fence(std::memory_order_seq_cst);
        if (capacity < newSize)
        {
            int newCapacity = newSize;
            int doubled = capacity * 2;
            if (newSize < doubled)
                newCapacity = doubled;
            int reserveResult;
            FUN_1414d7140(&reserveResult, alloc, (void**)&m_data, newCapacity, 64);
        }
    }
    Plane* dest = m_data + m_size;
    __int64 n = count;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    for (__int64 i = 0; i < n; ++i)
    {
        Plane* current = dest + i;
        if (current)
            *current = items[i];
    }
    m_size = newSize;
}
}   // namespace f4m_141f285d0

// @f4 0x141f28690
namespace f4m_141f28690 {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x141f28690)

struct hkMemoryAllocator_141f28690 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem_141f28690 {
    uint64_t f[8];
};

template <typename T>
struct hkArrayBase_141f28690 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator_141f28690& a) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            a.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase_141f28690<Elem_141f28690>;
}   // namespace f4m_141f28690

// @f4 0x141f286f0
namespace f4m_141f286f0 {
class hkMemoryAllocator;

enum hkResultEnum { HK_SUCCESS = 0, HK_FAILURE = 1 };
struct hkResult
{
    hkResult(hkResultEnum value) : m_enum(value) {}
    hkResultEnum m_enum;
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& allocator, void* array, int capacity, int elementSize);
};

namespace hkMemUtil
{
    void memMove(void* dest, const void* src, int numBytes);
}

template <class Element>
class hkArrayBase
{
protected:
    Element* m_data;
    int m_size;
    int m_capacityAndFlags;
public:
    int* _expandAt(hkMemoryAllocator& alloc, int index, int numtoinsert);
};

// src: PC_PDB_2019 0x141f286f0
template <>
int* hkArrayBase<int>::_expandAt(hkMemoryAllocator& alloc, int index, int numtoinsert)
{
    int oldSize = m_size;
    int newSize = oldSize + numtoinsert;
    int capacity = m_capacityAndFlags & 0x3fffffff;
    int numToMove = oldSize - index;
    if (newSize > capacity && (m_capacityAndFlags & 0x3fffffff) < newSize)
    {
        int doubled = capacity + capacity;
        int reserveSize = (newSize < doubled) ? doubled : newSize;
        hkArrayUtil::_reserve(alloc, this, reserveSize, sizeof(int));
    }
    hkMemUtil::memMove(m_data + index + numtoinsert, m_data + index, numToMove * sizeof(int));
    m_size = newSize;
    return m_data + index;
}
}   // namespace f4m_141f286f0

// @f4 0x141f28790
namespace f4m_141f28790 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator DAT_14382a4d0;   // hkContainerHeapAllocator::s_alloc
struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};
struct hkResult {
    hkResult() {}
    int m_enum;
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& a, void* array, int reqCapacity, int sizeElem);
};
template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    void _reserve(hkMemoryAllocator& alloc, int n) {
        const int capacity = getCapacity();
        if (capacity < n) {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }
    T* _expandBy(hkMemoryAllocator& alloc, int n);
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    ~hkArray();
    void releaseMemory() {
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(this->m_data, this->getCapacity() * sizeof(T));
        this->m_data = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
};

namespace hkcdPlanarGeometryPrimitives { struct Plane { int64_t m_iEqn[4]; double m_dEqn[4]; }; }
typedef hkcdPlanarGeometryPrimitives::Plane GPlane;

// src: PC_PDB_2019 0x141f28790
template <>
GPlane* hkArrayBase<GPlane>::_expandBy(hkMemoryAllocator& alloc, int n) {
    const int oldSize = m_size;
    _reserve(alloc, oldSize + n);
    m_size += n;
    return m_data + oldSize;
}
}   // namespace f4m_141f28790

// @f4 0x141f28800
namespace f4m_141f28800 {
class hkMemoryAllocator;

inline int hkNextPowerOf2(unsigned int in)
{
	in -= 1;
	in |= in >> 16;
	in |= in >> 8;
	in |= in >> 4;
	in |= in >> 2;
	in |= in >> 1;
	return in + 1;
}

struct hkArrayUtil
{
	static void _reduce(hkMemoryAllocator& alloc, void* array, int sizeElem, char* inplaceMem, int requestedCapacity);
};

namespace hkcdPlanarGeometryPrimitives { struct Plane { uint8_t raw[0x40]; }; }

template <class T> class hkArrayBase
{
public:
	int getCapacity() const { return m_capacityAndFlags & 0x3FFFFFFF; }
	void _optimizeCapacity(hkMemoryAllocator& alloc, int numFreeElemsLeft, unsigned int shrinkExact);
	T* m_data;
	int m_size;
	int m_capacityAndFlags;
};

// src: PC_PDB_2019 0x141f28800
template <>
void hkArrayBase<hkcdPlanarGeometryPrimitives::Plane>::_optimizeCapacity(hkMemoryAllocator& alloc, int numFreeElemsLeft, unsigned int shrinkExact)
{
	const int totalCapacity = shrinkExact ? numFreeElemsLeft + m_size : hkNextPowerOf2(m_size + numFreeElemsLeft);
	if (totalCapacity < getCapacity())
		hkArrayUtil::_reduce(alloc, this, sizeof(hkcdPlanarGeometryPrimitives::Plane), 0, totalCapacity);
}
}   // namespace f4m_141f28800

// @f4 0x141f28870
namespace f4m_141f28870 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem_141f28870 {
    uint8_t unk00[64];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    hkResult _reserve(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x141f28870
template <>
hkResult hkArrayBase<Elem_141f28870>::_reserve(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem_141f28870)));
    }
    return hkResult(0);
}
}   // namespace f4m_141f28870

// @f4 0x141f288c0
namespace f4m_141f288c0 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem_141f288c0 {
    uint8_t unk00[64];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    void _setSize(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x141f288c0
template <>
void hkArrayBase<Elem_141f288c0>::_setSize(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem_141f288c0)));
    }
    m_size = n;
}
}   // namespace f4m_141f288c0

// @f4 0x141f28960
namespace f4m_141f28960 {
// src: PC_PDB_2019 0x140060630 (twin 0x141f28960)

struct hkMemoryAllocator_141f28960 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141f28960 {
    uint64_t f[8];
};

template <typename T>
struct hkArray_141f28960 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141f28960*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141f28960<Elem_141f28960>;
}   // namespace f4m_141f28960

// @f4 0x141f289c0
namespace f4m_141f289c0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x30];
    Object2* m30; // +0x30
};

struct Object2
{
    void* m0; // +0x0
    int m8; // +0x8
    int mc; // +0xc
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(void*, int);
};

struct Object4
{
    uint8_t pad0[0x58];
    Object5* m58; // +0x58
};

struct Object5
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(void*, int);
};

extern int DAT_145b02960;
extern unsigned char DAT_14382a4d0[];
extern "C" __declspec(dllimport) Object4* __stdcall TlsGetValue(int);

void FUN_141f289c0(Object* apArg1)
{
    void* value3 = apArg1->m30;
    if (apArg1->m30 != 0)
    {
        Object2* value = apArg1->m30;
        int value2 = apArg1->m30->mc;
        apArg1->m30->m8 = 0;
        if (value2 >= 0)
        {
            ((Object3*)DAT_14382a4d0)->vf4(value->m0, (value2 & 0x3fffffff) * 0x10);
        }
        value->m0 = 0;
        value->mc = 0x80000000;
        TlsGetValue(DAT_145b02960)->m58->vf2(value, 0x30);
        apArg1->m30 = 0;
        value3 = value;
    }
}
}   // namespace f4m_141f289c0
