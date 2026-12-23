// src/f4staging/f4blk_142000000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>
#include <emmintrin.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include "havok_base.h"
#include <windows.h>

// @f4 0x142004090
namespace f4m_142004090 {
struct hkVertexFormatElement
{
    uint8_t m_dataType;
    uint8_t m_numValues;
    uint8_t m_usage;
    uint8_t m_subUsage;
};

struct hkMeshVertexBufferUtilBuffer
{
    void* m_start;
    int32_t m_stride;
    hkVertexFormatElement m_element;
};

// src: PC_PDB_2019 0x142004090
void hkMeshVertexBufferUtil_convertInt16ToUint8(const hkMeshVertexBufferUtilBuffer& srcBuffer, const hkMeshVertexBufferUtilBuffer& dstBuffer, int numVertices)
{
    const int srcStride = srcBuffer.m_stride;
    const int dstStride = dstBuffer.m_stride;
    const char* src = static_cast<const char*>(srcBuffer.m_start);
    char* dst = static_cast<char*>(dstBuffer.m_start);

    if (srcBuffer.m_element.m_numValues != dstBuffer.m_element.m_numValues)
    {
        return;
    }
    const int numValues = srcBuffer.m_element.m_numValues;

    for (int i = 0; i < numVertices; i++)
    {
        const int16_t* srcValues = reinterpret_cast<const int16_t*>(src);
        uint8_t* dstValues = reinterpret_cast<uint8_t*>(dst);
        for (int j = 0; j < numValues; j++)
        {
            dstValues[j] = static_cast<uint8_t>(srcValues[j]);
        }
        dst += dstStride;
        src += srcStride;
    }
}
}   // namespace f4m_142004090

// @f4 0x142004100
namespace f4m_142004100 {
struct FloatBuffer_142004100
{
    float* data;                    
    int32_t stride;                 
    uint8_t channelType;            
    uint8_t componentCount;         
};

// src: PC_PDB_2019 0x142004100
void FUN_142004100(FloatBuffer_142004100* srcBuffer, FloatBuffer_142004100* dstBuffer, int32_t numVertices)
{
    int32_t srcCount = srcBuffer->componentCount;
    int32_t dstCount = dstBuffer->componentCount;
    if (srcCount > dstCount)
        return;
    if (srcBuffer->channelType != 0xa || dstBuffer->channelType != 0xa)
        return;

    float* srcData = srcBuffer->data;
    float* dstData = dstBuffer->data;
    int32_t srcStep = (int32_t)((size_t)srcBuffer->stride / 4);
    int32_t dstStep = (int32_t)((size_t)dstBuffer->stride / 4);
    int64_t srcComponents = srcCount;
    int64_t dstComponents = dstCount;

    for (int32_t vertex = 0; vertex < numVertices; ++vertex)
    {
        for (int64_t component = 0; component < srcComponents; ++component)
            dstData[component] = srcData[component];
        for (int64_t component = srcComponents; component < dstComponents; ++component)
            dstData[component] = 0.0f;
        srcData += srcStep;
        dstData += dstStep;
    }
}
}   // namespace f4m_142004100

// @f4 0x142004380
namespace f4m_142004380 {
// src: PC_PDB_2019 0x142004380

struct VertexDesc_142004380 {
    void* data;
    int32_t stride;
    uint8_t dataType;
    uint8_t subType;
};

void target_142004380(const VertexDesc_142004380* src, VertexDesc_142004380* dst, int numElems, int numVerts) {
    if (src->subType != 1 || dst->subType != numElems || src->dataType != 11 || dst->dataType != 10) {
        return;
    }
    const float* s = static_cast<const float*>(src->data);
    float* d = static_cast<float*>(dst->data);
    int srcStride = src->stride / sizeof(float);
    int dstStride = dst->stride / sizeof(float);
    for (int v = 0; v < numVerts; ++v) {
        for (int i = 0; i < numElems; ++i) {
            d[i] = s[i];
        }
        s += srcStride;
        d += dstStride;
    }
}
}   // namespace f4m_142004380

// @f4 0x1420044a0
namespace f4m_1420044a0 {
// src: PC_PDB_2019 0x1420044a0

// src: Havok (hkVertexFormat)
struct hkVertexFormat
{
    enum ComponentType
    {
        TYPE_ARGB32 = 8,
        TYPE_FLOAT32 = 10,
    };

    struct Element
    {
        uint8_t m_dataType;     // 00 (hkEnum<ComponentType, hkUint8>)
        uint8_t m_numValues;    // 01
    };
};

// src: Havok (hkMeshVertexBuffer)
class hkMeshVertexBuffer
{
public:
    struct LockedVertices
    {
        struct Buffer
        {
            void* m_start;                      // 00
            int m_stride;                       // 08
            hkVertexFormat::Element m_element;  // 0c
        };
    };
};

extern const __m128 DAT_142eac400;   // 8388608.0f in each lane (float to int bits)
extern __m128 DAT_143828520;         // 255.0f in each lane

void hkMeshVertexBufferUtil_convertFloat32ToArgb32(const hkMeshVertexBuffer::LockedVertices::Buffer& srcBuffer,
    const hkMeshVertexBuffer::LockedVertices::Buffer& dstBuffer, int numVertices)
{
    if (srcBuffer.m_element.m_numValues != 4 || dstBuffer.m_element.m_numValues != 1 ||
        srcBuffer.m_element.m_dataType != hkVertexFormat::TYPE_FLOAT32 ||
        dstBuffer.m_element.m_dataType != hkVertexFormat::TYPE_ARGB32) {
        return;
    }

    uint32_t* dst = (uint32_t*)dstBuffer.m_start;
    const float* src = (const float*)srcBuffer.m_start;
    const int srcStride = srcBuffer.m_stride / sizeof(float);
    const int dstStride = dstBuffer.m_stride / sizeof(uint32_t);

    const __m128 zero = _mm_setzero_ps();
    const __m128 magic = DAT_142eac400;
    const __m128 scale = DAT_143828520;

    for (int i = 0; i < numVertices; i++) {
        __m128 v = _mm_loadu_ps(src);
        v = _mm_mul_ps(v, scale);
        v = _mm_max_ps(zero, v);
        v = _mm_min_ps(scale, v);
        v = _mm_add_ps(v, magic);

        const __m128i iv = _mm_castps_si128(v);
        const int r = _mm_cvtsi128_si32(iv);
        const int g = _mm_cvtsi128_si32(_mm_shuffle_epi32(iv, 0x55));
        const int b = _mm_cvtsi128_si32(_mm_shuffle_epi32(iv, 0xaa));
        const int a = _mm_cvtsi128_si32(_mm_shuffle_epi32(iv, 0xff));

        *dst = (((((a << 8) | (b & 0xff)) << 8) | (g & 0xff)) << 8) | (r & 0xff);

        src += srcStride;
        dst += dstStride;
    }
}
}   // namespace f4m_1420044a0

// @f4 0x142004580
namespace f4m_142004580 {
struct VertexElement
{
    unsigned char m_type;
    unsigned char m_numValues;
};

struct hkVector4
{
    __m128 m_quad;
};

extern const unsigned char DAT_142e08fc0[];
extern const __m128 DAT_143828570;    // g_vectorConstants[HK_QUADREAL_INV_2]
void FUN_1416550a0(void* dst, const void* src, int numBytes);

// src: PC_PDB_2019 0x142004580
void hkMeshVertexBufferUtil_interpolateCopy(const VertexElement* element, const char* a, const char* b,
                                            const hkVector4& interp, char* dst)
{
    int elementSize;
    if (element->m_type == 8)
        elementSize = 4;
    else
        elementSize = DAT_142e08fc0[element->m_type] * element->m_numValues;
    __m128 t = interp.m_quad;
    int aligned = (elementSize + 3) & ~3;
    if (_mm_ucomilt_ss(t, DAT_143828570)) {
        const int* src = (const int*)a;
        int* out = (int*)dst;
        for (int i = 0; i < aligned / 4; i++)
            *out++ = *src++;
    } else {
        FUN_1416550a0(dst, b, aligned / 4);
    }
}
}   // namespace f4m_142004580

// @f4 0x142004610
namespace f4m_142004610 {
struct VertexElement
{
    uint8_t m_dataType;
    uint8_t m_numValues;
};

enum
{
    TYPE_ARGB32 = 8,
    TYPE_FLOAT32 = 10,
    TYPE_VECTOR4 = 11
};

extern const __m128 DAT_142eac400;

// hkMeshVertexBufferUtil_interpolateCopy (the map binds it with the 1.10.155 struct hkVector4 parameter)
void FUN_142004580(const VertexElement* element, const char* aIn, const char* bIn, const hkVector4& interp, char* dstIn);

// src: PC_PDB_2019 0x142004610
void hkMeshVertexBufferUtil_interpolate(const VertexElement* element, const char* aIn, const char* bIn,
                                        const hkVector4& interp, char* dstIn)
{
    const int numValues = element->m_numValues;
    switch (element->m_dataType)
    {
        case TYPE_ARGB32:
        {
            const __m128 magic = DAT_142eac400;
            const uint32_t* a = (const uint32_t*)aIn;
            const uint32_t* b = (const uint32_t*)bIn;
            uint32_t* dst = (uint32_t*)dstIn;
            for (int i = 0; i < numValues; i++)
            {
                const uint32_t va = a[i];
                const uint32_t vb = b[i];
                const __m128 fa = _mm_cvtepi32_ps(_mm_setr_epi32(va >> 24, (va >> 16) & 0xff, (va >> 8) & 0xff, va & 0xff));
                const __m128 fb = _mm_cvtepi32_ps(_mm_setr_epi32(vb >> 24, (vb >> 16) & 0xff, (vb >> 8) & 0xff, vb & 0xff));
                const __m128 r = _mm_add_ps(_mm_add_ps(_mm_mul_ps(_mm_sub_ps(fb, fa), interp.m_quad), fa), magic);
                const __m128i ri = _mm_castps_si128(r);
                const uint32_t x = _mm_cvtsi128_si32(ri);
                const uint32_t y = _mm_cvtsi128_si32(_mm_shuffle_epi32(ri, 0x55));
                const uint32_t z = _mm_cvtsi128_si32(_mm_shuffle_epi32(ri, 0xaa));
                const uint32_t w = _mm_cvtsi128_si32(_mm_shuffle_epi32(ri, 0xff));
                dst[i] = (x << 24) | ((y & 0xff) << 16) | ((z & 0xff) << 8) | (w & 0xff);
            }
            break;
        }
        case TYPE_FLOAT32:
        {
            for (int i = 0; i < numValues; i++)
            {
                const __m128 fa = _mm_set1_ps(*(const float*)aIn);
                const __m128 fb = _mm_set1_ps(*(const float*)bIn);
                _mm_store_ss((float*)dstIn, _mm_add_ps(_mm_mul_ps(_mm_sub_ps(fb, fa), interp.m_quad), fa));
                aIn += sizeof(float);
                bIn += sizeof(float);
                dstIn += sizeof(float);
            }
            break;
        }
        case TYPE_VECTOR4:
        {
            for (int i = 0; i < numValues; i++)
            {
                hkVector4 a;
                a.load<4, HK_IO_NATIVE_ALIGNED>((const hkFloat32*)aIn);
                hkVector4 b;
                b.load<4, HK_IO_NATIVE_ALIGNED>((const hkFloat32*)bIn);
                hkVector4 d;
                d.setSub(b, a);
                d.mul(interp);
                d.add(a);
                d.store<4, HK_IO_NATIVE_ALIGNED>((hkFloat32*)dstIn);
                aIn += sizeof(hkVector4);
                bIn += sizeof(hkVector4);
                dstIn += sizeof(hkVector4);
            }
            break;
        }
        default:
            FUN_142004580(element, aIn, bIn, interp, dstIn);
            break;
    }
}
}   // namespace f4m_142004610

// @f4 0x142004820
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_142004820 {
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatHalf DAT_142db9eb0
#define g_vectorfConstants DAT_143828450
class hkVertexFormat {
public:
  struct Element {
    unsigned char m_dataType, m_numValues, m_usage, m_subUsage, m_flags,
        m_pad[3];
  };
};
extern void FUN_142004610(const hkVertexFormat::Element &, const void *,
                          const void *, const hkSimdFloat32 &, void *);
extern const hkQuadReal DAT_142eac400;
static inline hkVector4f unpackColor(unsigned value) {
  hkIntVector v;
  v.set(value & 255, (value >> 8) & 255, (value >> 16) & 255, value >> 24);
  hkVector4f result;
  v.convertS32ToF32(result);
  return result;
}
static inline unsigned packColor(hkVector4f v, const hkQuadReal &bias) {
  v.m_quad = _mm_add_ps(v.m_quad, bias);
  hkIntVector bits;
  bits.loadAsFloat32BitRepresentation(v);
  return (bits.getComponent<3>() << 24) |
         ((bits.getComponent<2>() & 255) << 16) |
         ((bits.getComponent<1>() & 255) << 8) | (bits.getComponent<0>() & 255);
}
// src: PC_PDB_2019 0x142004820
void hkMeshVertexBufferUtil_interpolateNormalize(
    const hkVertexFormat::Element &element, const void *aIn, const void *bIn,
    const hkSimdFloat32 &interp, void *dstIn) {
  const int n = element.m_numValues;
  const float *a = static_cast<const float *>(aIn),
              *b = static_cast<const float *>(bIn);
  float *dst = static_cast<float *>(dstIn);
  switch (element.m_dataType) {
  case 8: {
    const unsigned *left = static_cast<const unsigned *>(aIn),
                   *right = static_cast<const unsigned *>(bIn);
    unsigned *out = static_cast<unsigned *>(dstIn);
    const hkQuadReal bias = DAT_142eac400;
    for (int i = 0; i < n; i++) {
      hkVector4f v;
      const unsigned leftValue = left[i], rightValue = right[i];
      v.setInterpolate(unpackColor(leftValue), unpackColor(rightValue), interp);
      hkIntVector packed;
      packed.loadAsFloat32BitRepresentation(v);
      hkSimdFloat32 len = v.lengthSquared<3>();
      if (len.isGreater(hkSimdFloat32::fromFloat(1.0e-12f))) {
        hkSimdFloat32 scale;
        scale = len.sqrtInverse();
        scale.mul(hkSimdFloat32::getConstant<HK_QUADREAL_255>());
        hkVector4f normalized;
        normalized.setMul(scale, v);
        packed.loadAsFloat32BitRepresentation(normalized);
      }
      hkVector4f result;
      packed.storeAsFloat32BitRepresentation(result);
      result.setW(v);
      out[i] = packColor(result, bias);
    }
    break;
  }
  case 10: {
    hkVector4f va, vb, v;
    switch (n) {
    case 3: {
      va.load<3, HK_IO_NATIVE_ALIGNED>(a);
      vb.load<3, HK_IO_NATIVE_ALIGNED>(b);
      v.setInterpolate(va, vb, interp);
      v.normalize<3>();
      v.store<3, HK_IO_NATIVE_ALIGNED>(dst);
      return;
    }
    case 4: {
      va.load<4, HK_IO_NATIVE_ALIGNED>(a);
      vb.load<4, HK_IO_NATIVE_ALIGNED>(b);
      v.setInterpolate(va, vb, interp);
      v.normalize<4>();
      v.store<4, HK_IO_NATIVE_ALIGNED>(dst);
    }
    }
    FUN_142004610(element, aIn, bIn, interp, dstIn);
    break;
  }
  default:
    FUN_142004610(element, aIn, bIn, interp, dstIn);
    break;
  case 11:
    for (int i = 0; i < n; i++) {
      hkVector4f va, vb, v;
      va.load<4, HK_IO_NATIVE_ALIGNED>(a + i * 4);
      vb.load<4, HK_IO_NATIVE_ALIGNED>(b + i * 4);
      v.setInterpolate(va, vb, interp);
      v.normalizeIfNotZero<3>();
      v.store<4, HK_IO_NATIVE_ALIGNED>(dst + i * 4);
    }
    break;
  }
}
}   // namespace f4m_142004820
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x142004c50
namespace f4m_142004c50 {
// Havok's per-thread LIFO (stack) allocator, the first member of the memory router.  src: reasoned
struct hkLifoAllocator_142004c50 {
    void* vtable;      // src: reasoned
    void* m_impl;      // src: reasoned
    int m_slabSize;    // src: reasoned
    char* m_cur;       // src: reasoned
    char* m_end;       // src: reasoned

    void* FUN_141506f20(int numBytes);  // slowBlockAlloc  src: reasoned

    void* fastBlockAlloc(int numBytesIn) {
        int numBytes = (numBytesIn + 127) & ~127;
        void* result = m_cur;
        char* nextPtr = m_cur + numBytes;
        if (numBytes <= m_slabSize && nextPtr <= m_end) {
            m_cur = nextPtr;
            return result;
        }
        return FUN_141506f20(numBytes);
    }
};

extern DWORD DAT_145b02960;  // TLS slot of the memory router  src: reasoned

void* FUN_142004c50(int count)
{
    hkLifoAllocator_142004c50* stack = (hkLifoAllocator_142004c50*)TlsGetValue(DAT_145b02960);
    return stack->fastBlockAlloc(count * 24);
}
}   // namespace f4m_142004c50

// @f4 0x142004ca0
namespace f4m_142004ca0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern unsigned long DAT_145b02960;   // hkMemoryRouter TLS slot
class hkLifoAllocator {
public:
    virtual ~hkLifoAllocator();
    void fastBlockFree(void* p, int numBytesIn) {
        int numBytes = (numBytesIn + 15) & ~15;
        if (numBytesIn <= m_slabSize && (static_cast<char*>(p) + numBytes == m_cur) && (m_firstNonLifoEnd != p))
            m_cur = p;
        else
            slowBlockFree(p, numBytes);
    }
protected:
    void slowBlockFree(void* p, int numBytes);
public:
    void* m_impl;              // 08
    int m_slabSize;            // 10
    void* m_cur;               // 18
    void* m_end;               // 20
    void* m_firstNonLifoEnd;   // 28
};
class hkMemoryRouter {
public:
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(DAT_145b02960)); }
    hkLifoAllocator& stack() { return m_stack; }
    hkLifoAllocator m_stack;
};
template <class T>
void hkDeallocateStack(T* ptr, int n) {
    hkMemoryRouter::getInstance().stack().fastBlockFree(ptr, (n * static_cast<int>(sizeof(T)) + 127) & ~127);
}
class hkMeshVertexBuffer { public: struct LockedVertices { struct Buffer { void* m_start; int m_stride; int m_pad; uint64_t m_element; }; }; };

// src: PC_PDB_2019 0x142004ca0
template void hkDeallocateStack<hkMeshVertexBuffer::LockedVertices::Buffer>(hkMeshVertexBuffer::LockedVertices::Buffer* ptr, int n);
}   // namespace f4m_142004ca0

// @f4 0x142004d30
namespace f4m_142004d30 {
// src: PDB 1.10.155

struct Buf_142004d30 { uint64_t a; uint64_t b; uint64_t c; };

template <class T>
static __forceinline void hkSwapB(T& a, T& b) {
    __declspec(align(16)) T t = b;
    b = a;
    a = t;
}

void quickSortRecursive_142004d30(
    Buf_142004d30* pArr,
    int d,
    int h,
    bool (*cmpLess)(const Buf_142004d30&, const Buf_142004d30&))
{
    int i, j;
    __declspec(align(16)) Buf_142004d30 str;

begin:
    i = h;
    j = d;
    str = pArr[(d + h) >> 1];

    do {
        while (cmpLess(pArr[j], str)) j++;
        while (cmpLess(str, pArr[i])) i--;

        if (i >= j) {
            if (i != j) {
                Buf_142004d30& a = pArr[i];
                Buf_142004d30& b = pArr[j];
                __declspec(align(16)) Buf_142004d30 t = a;
                a = b;
                b = t;
            }
            i--;
            j++;
        }
    } while (j <= i);

    if (d < i) {
        quickSortRecursive_142004d30(pArr, d, i, cmpLess);
    }
    if (j < h) {
        d = j;
        goto begin;
    }
}
}   // namespace f4m_142004d30

// @f4 0x142004f80
namespace f4m_142004f80 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern unsigned long DAT_145b02960;   // hkMemoryRouter TLS slot
class hkLifoAllocator {
public:
    virtual ~hkLifoAllocator();
    void fastBlockFree(void* p, int numBytesIn) {
        int numBytes = (numBytesIn + 15) & ~15;
        if (numBytesIn <= m_slabSize && (static_cast<char*>(p) + numBytes == m_cur) && (m_firstNonLifoEnd != p))
            m_cur = p;
        else
            slowBlockFree(p, numBytes);
    }
    void* fastBlockAlloc(int numBytesIn) {
        int numBytes = (numBytesIn + 15) & ~15;
        void* cur = m_cur;
        void* next = static_cast<char*>(cur) + numBytes;
        if (numBytes <= m_slabSize && next <= m_end) {
            m_cur = next;
            return cur;
        }
        return allocateFromNewSlab(numBytes);
    }
protected:
    void slowBlockFree(void* p, int numBytes);
    void* allocateFromNewSlab(int nbytes);
public:
    void* m_impl;              // 08
    int m_slabSize;            // 10
    void* m_cur;               // 18
    void* m_end;               // 20
    void* m_firstNonLifoEnd;   // 28
};
class hkMemoryRouter {
public:
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(DAT_145b02960)); }
    hkLifoAllocator& stack() { return m_stack; }
    hkLifoAllocator m_stack;
};
template <typename T>
T* hkAllocateStack(int n, const char* what = 0) {
    (void)what;
    hkLifoAllocator& a = hkMemoryRouter::getInstance().stack();
    return static_cast<T*>(a.fastBlockAlloc((n * static_cast<int>(sizeof(T)) + 127) & ~127));
}
template <class T>
class hkArrayBase {
public:
    enum { DONT_DEALLOCATE_FLAG = 0x80000000 };
    hkArrayBase() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <class T>
class hkLocalArray : public hkArrayBase<T> {
public:
    hkLocalArray(int capacity) : m_initialCapacity(capacity) {
        this->m_data = capacity ? hkAllocateStack<T>(capacity) : 0;
        m_localMemory = this->m_data;
        this->m_capacityAndFlags = capacity | hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
    T* m_localMemory;        // 10
    int m_initialCapacity;   // 18
};

// src: PC_PDB_2019 0x142004f80
class hkMeshVertexBuffer { public: struct LockedVertices { struct Buffer { void* m_start; int m_stride; int m_pad; uint64_t m_element; }; }; };
template hkLocalArray<hkMeshVertexBuffer::LockedVertices::Buffer>::hkLocalArray(int capacity);
}   // namespace f4m_142004f80
