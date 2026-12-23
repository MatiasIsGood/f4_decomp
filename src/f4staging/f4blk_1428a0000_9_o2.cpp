// src/f4staging/f4blk_1428a0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include <cstdint>

// @f4 0x1428a9020
namespace f4m_1428a9020 {
struct Value_1428a9020 {
    uint64_t a;
    uint64_t b;
};

// Copies the 16-byte value stored (8-aligned) in source to the one in destination.
char* FUN_1428a9020(char* destination, char* source)
{
    Value_1428a9020* from;
    if (!source) {
        from = 0;
    } else {
        from = reinterpret_cast<Value_1428a9020*>((reinterpret_cast<uintptr_t>(source) + 7) & ~static_cast<uintptr_t>(7));
    }
    Value_1428a9020* to = destination ? reinterpret_cast<Value_1428a9020*>((reinterpret_cast<uintptr_t>(destination) + 7) & ~static_cast<uintptr_t>(7)) : 0;
    to->a = from->a;
    to->b = from->b;
    return destination;
}
}   // namespace f4m_1428a9020

// @f4 0x1428a9060
namespace f4m_1428a9060 {
// A 64-byte block kept in 8-byte aligned storage.
struct FUN_1428a9060_Block
{
    uint64_t data[8];
};

inline FUN_1428a9060_Block* FUN_1428a9060_Align(void* storage)
{
    return !storage ? NULL : (FUN_1428a9060_Block*)(((uintptr_t)storage + 7) & ~(uintptr_t)7);
}

// Reasoned: copies the block held in one aligned storage into another; returns the destination storage.
void* FUN_1428a9060(void* destination, void* source)
{
    *FUN_1428a9060_Align(destination) = *FUN_1428a9060_Align(source);
    return destination;
}
}   // namespace f4m_1428a9060

// @f4 0x1428a90d0
namespace f4m_1428a90d0 {
namespace Umbra
{
class Matrix4x4
{
 public:
    Matrix4x4& operator=(const Matrix4x4& o);

    float m[4][4];
};

// src: PDB 1.10.155 0x1428a90d0 (Umbra::Matrix4x4::operator=)
Matrix4x4& Matrix4x4::operator=(const Matrix4x4& o)
{
    float* d = &m[0][0];
    const float* s = &o.m[0][0];
    for (int i = 0; i < 16; i++)
        d[i] = s[i];
    return *this;
}
}
}   // namespace f4m_1428a90d0

// @f4 0x1428a9140
namespace f4m_1428a9140 {
// src: reasoned name — copies a six-word record, align4-ing both pointers.
int* FUN_1428a9140(int* dst, int* src) {
    int* d = nullptr;
    const int* s = !src ? nullptr : (const int*)(((uintptr_t)src + 3) & ~(uintptr_t)3);
    if (dst) d = (int*)(((uintptr_t)dst + 3) & ~(uintptr_t)3);
    for (int i = 0; i < 6; ++i) d[i] = s[i];
    return dst;
}
}   // namespace f4m_1428a9140

// @f4 0x1428a9190
namespace f4m_1428a9190 {
void FUN_1428a8d70(char* a, char* b);

// Runs FUN_1428a8d70 on the 16-aligned buffers.
char* FUN_1428a9190(char* first, char* second)
{
    char* b;
    if (!second) {
        b = 0;
    } else {
        b = reinterpret_cast<char*>((reinterpret_cast<uintptr_t>(second) + 0xF) & ~static_cast<uintptr_t>(0xF));
    }
    char* a = first ? reinterpret_cast<char*>((reinterpret_cast<uintptr_t>(first) + 0xF) & ~static_cast<uintptr_t>(0xF)) : 0;
    FUN_1428a8d70(a, b);
    return first;
}
}   // namespace f4m_1428a9190

// @f4 0x1428a9210
namespace f4m_1428a9210 {
static inline void* Align8_1428a9210(const void* p)
{
    if (!p)
        return 0;
    return (void*)(((uintptr_t)p + 7) & ~(uintptr_t)7);
}

void* FUN_1428a9210(void* dst, const void* src)
{
    memcpy(Align8_1428a9210(dst), Align8_1428a9210(src), 0x98);
    return dst;
}
}   // namespace f4m_1428a9210

// @f4 0x1428a92d0
namespace f4m_1428a92d0 {
extern "C" void FUN_1428af450(void* self, void* ptr);
extern "C" void FUN_1428af3e0(void* self, void* ptr);

extern "C" void* FUN_1428a92d0(void* self, void* param)
{
    void* p = param;
    if (p != nullptr) {
        p = reinterpret_cast<void*>((reinterpret_cast<uintptr_t>(p) + 7) & ~static_cast<uintptr_t>(7));
    }
    void* value = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(p) + 8);
    if (value != nullptr) {
        FUN_1428af450(self, value);
    } else {
        FUN_1428af3e0(self, *reinterpret_cast<void**>(p));
    }
    return self;
}
}   // namespace f4m_1428a92d0

// @f4 0x1428a9320
namespace f4m_1428a9320 {
extern "C" void FUN_1428a8e60(uint64_t a, uint64_t b);

extern "C" uint64_t FUN_1428a9320(uint64_t self, uint64_t param)
{
    uint64_t a = 0;
    uint64_t b;
    if (param == 0) {
        b = 0;
    } else {
        b = (param + 1) & 0xFFFFFFFFFFFFFFFEULL;
    }
    if (self != 0) {
        a = (self + 1) & 0xFFFFFFFFFFFFFFFEULL;
    }
    FUN_1428a8e60(a, b);
    return self;
}
}   // namespace f4m_1428a9320

// @f4 0x1428a9360
namespace f4m_1428a9360 {
void UmbraMatrix4x4SetIdentity(float* m);

namespace Umbra
{
class Vector3
{
 public:
    Vector3() : x(0.0f), y(0.0f), z(0.0f)
    {
    }

    float x;
    float y;
    float z;
};

class Vector4
{
 public:
    Vector4() : x(0.0f), y(0.0f), z(0.0f), w(0.0f)
    {
    }

    float x;
    float y;
    float z;
    float w;
};

class Matrix4x4
{
 public:
    Matrix4x4()
    {
        UmbraMatrix4x4SetIdentity(&m[0][0]);
    }

    Matrix4x4& operator=(const Matrix4x4& o)
    {
        float* d = &m[0][0];
        const float* s = &o.m[0][0];
        for (int i = 0; i < 16; i++)
            d[i] = s[i];
        return *this;
    }

    float m[4][4];
};

struct ReceiverMaskData
{
    __m128 m_bounds[3];
    unsigned short m_mask[0x4000];
};

class ReceiverMaskCuller
{
 public:
    ReceiverMaskCuller& operator=(const ReceiverMaskCuller& other);

 private:
    Matrix4x4 m_worldToLight;
    Matrix4x4 m_lightToWorld;
    Matrix4x4 m_worldToMask;
    ReceiverMaskData m_data;
};

// src: PDB 1.10.155 0x1428a9360 (Umbra::ReceiverMaskCuller::operator=)
ReceiverMaskCuller& ReceiverMaskCuller::operator=(const ReceiverMaskCuller& other)
{
    m_worldToLight = other.m_worldToLight;
    m_lightToWorld = other.m_lightToWorld;
    m_worldToMask = other.m_worldToMask;
    m_data = other.m_data;
    return *this;
}
}
}   // namespace f4m_1428a9360

// @f4 0x1428a9540
namespace f4m_1428a9540 {
void FUN_1428a8ee0(char* a, char* b);

// Runs FUN_1428a8ee0 on the 16-aligned buffers.
char* FUN_1428a9540(char* first, char* second)
{
    char* b;
    if (!second) {
        b = 0;
    } else {
        b = reinterpret_cast<char*>((reinterpret_cast<uintptr_t>(second) + 0xF) & ~static_cast<uintptr_t>(0xF));
    }
    char* a = first ? reinterpret_cast<char*>((reinterpret_cast<uintptr_t>(first) + 0xF) & ~static_cast<uintptr_t>(0xF)) : 0;
    FUN_1428a8ee0(a, b);
    return first;
}
}   // namespace f4m_1428a9540

// @f4 0x1428a9580
namespace f4m_1428a9580 {
struct ChannelValues {
  float x, y, z, w;
};

struct MatrixBlock {
  float m[16];
  MatrixBlock &operator=(const MatrixBlock &other) {
    const float *src = other.m;
    float *dst = m;
    for (size_t i = 0; i < 16; ++i)
      dst[i] = src[i];
    return *this;
  }
};
struct Weight {
  float value;
};
struct RenderStateBlock {
  MatrixBlock firstMatrix, secondMatrix;
  ChannelValues channels[22];
  __m128 vectors[22], secondaryVectors[22];
  float x, y, z, w, scale;
  bool enabled;
  __m128 direction;
  bool active;
  Weight weights[22];
  __m128 axisX, axisY, axisZ;
  bool flagsA, flagsB;
  __declspec(align(16)) float tailX;
  float tailY, tailZ, tailW, tailScale, tailBias, tailLimit;
  RenderStateBlock &operator=(const RenderStateBlock &source);
};

// src: reasoned from the render-state copies in the caller
RenderStateBlock &RenderStateBlock::operator=(const RenderStateBlock &source) {
  firstMatrix = source.firstMatrix;
  secondMatrix = source.secondMatrix;
  for (size_t i = 0; i < 22; ++i)
    channels[i] = source.channels[i];
  for (size_t i = 0; i < 22; ++i)
    vectors[i] = source.vectors[i];
  for (size_t i = 0; i < 22; ++i)
    secondaryVectors[i] = source.secondaryVectors[i];
  x = source.x;
  y = source.y;
  z = source.z;
  w = source.w;
  scale = source.scale;
  enabled = source.enabled;
  direction = source.direction;
  active = source.active;
  for (size_t i = 0; i < 22; ++i)
    weights[i] = source.weights[i];
  axisX = source.axisX;
  axisY = source.axisY;
  axisZ = source.axisZ;
  flagsA = source.flagsA;
  flagsB = source.flagsB;
  tailX = source.tailX;
  tailY = source.tailY;
  tailZ = source.tailZ;
  tailW = source.tailW;
  tailScale = source.tailScale;
  tailBias = source.tailBias;
  tailLimit = source.tailLimit;
  return *this;
}
}   // namespace f4m_1428a9580

// @f4 0x1428a9af0
namespace f4m_1428a9af0 {
void FUN_142902bd0(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* FUN_1428a9af0(void* apArg1, int apArg2)
{
    FUN_142902bd0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1428a9af0

// @f4 0x1428a9b20
namespace f4m_1428a9b20 {
namespace Umbra
{
class StackAlloc
{
 public:
    void deallocate(void* memory);

 private:
    unsigned char m_data[0x28];
};

class ArrayMapper
{
 public:
    ~ArrayMapper();

 private:
    unsigned char m_data[0x38];
};

class QueryContext
{
 public:
    StackAlloc* getAllocator()
    {
        return &m_allocator;
    }

 private:
    void* m_state;
    StackAlloc m_allocator;
};

class DepthFirstRegionFinder
{
 public:
    ~DepthFirstRegionFinder();

 private:
    QueryContext* m_query;
    unsigned char m_pad8[8];
    ArrayMapper m_mapperA;
    ArrayMapper m_mapperB;
    unsigned char m_pad80[0x13938 - 0x80];
    int* m_stack;
};

inline DepthFirstRegionFinder::~DepthFirstRegionFinder()
{
    if (m_stack)
        m_query->getAllocator()->deallocate((char*)m_stack - 16);
}

template <class T> void callDestructor(T* object)
{
    object->~T();
}

// src: PDB 1.10.155 0x1428a9b20 (Umbra::DepthFirstRegionFinder scalar deleting destructor ??_G, which the compiler emits beside
// this explicit destructor call of Umbra::callDestructor<Umbra::DepthFirstRegionFinder>)
template void callDestructor<DepthFirstRegionFinder>(DepthFirstRegionFinder* object);
}
}   // namespace f4m_1428a9b20

// @f4 0x1428a9b90
namespace f4m_1428a9b90 {
namespace Umbra
{
class StackAlloc
{
 public:
    void deallocate(void* memory);

 private:
    unsigned char m_data[0x28];
};

class ArrayMapper
{
 public:
    ~ArrayMapper();

 private:
    unsigned char m_data[0x38];
};

class QueryContext
{
 public:
    StackAlloc* getAllocator()
    {
        return &m_allocator;
    }

 private:
    void* m_state;
    StackAlloc m_allocator;
};

class LineSegmentFinder
{
 public:
    ~LineSegmentFinder();

 private:
    QueryContext* m_query;
    unsigned char m_pad8[0x1040 - 8];
    void* m_buffer;
    ArrayMapper m_mapperA;
    ArrayMapper m_mapperB;
    unsigned char m_pad10b8[0x10e0 - 0x10b8];
    ArrayMapper m_mapperC;
};

inline LineSegmentFinder::~LineSegmentFinder()
{
    m_query->getAllocator()->deallocate(m_buffer);
}

template <class T> void callDestructorLSF(T* object)
{
    object->~T();
}

// src: PDB 1.10.155 0x1428a9b90 (Umbra::LineSegmentFinder scalar deleting destructor ??_G, which the compiler emits beside this
// explicit destructor call of Umbra::callDestructorLSF<Umbra::LineSegmentFinder>)
template void callDestructorLSF<LineSegmentFinder>(LineSegmentFinder* object);
}
}   // namespace f4m_1428a9b90

// @f4 0x1428a9c10
namespace f4m_1428a9c10 {
void FUN_14290bab0(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* FUN_1428a9c10(void* apArg1, int apArg2)
{
    FUN_14290bab0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1428a9c10

// @f4 0x1428a9c40
namespace f4m_1428a9c40 {
void FUN_142911770(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* FUN_1428a9c40(void* apArg1, int apArg2)
{
    FUN_142911770(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1428a9c40

// @f4 0x1428a9c70
namespace f4m_1428a9c70 {
void FUN_142906b90(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* FUN_1428a9c70(void* apArg1, int apArg2)
{
    FUN_142906b90(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1428a9c70

// @f4 0x1428a9ca0
namespace f4m_1428a9ca0 {
void FUN_14290bb30(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* FUN_1428a9ca0(void* apArg1, int apArg2)
{
    FUN_14290bb30(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1428a9ca0

// @f4 0x1428a9ce0
namespace f4m_1428a9ce0 {
extern __m128i DAT_142ea1ca0;

// src: reasoned interpretation of the signed extrema and selection mask.
__m128i FUN_1428a9ce0(const __m128i& left, const __m128i& right)
{
    const __m128i leftValues = left;
    const __m128i rightValues = right;
    const __m128i maximumMask = DAT_142ea1ca0;
    const __m128i leftGreater = _mm_cmpgt_epi32(leftValues, rightValues);
    const __m128i minima = _mm_or_si128(_mm_and_si128(leftGreater, rightValues),
                                       _mm_andnot_si128(leftGreater, leftValues));
    const __m128 minimaSelected = _mm_andnot_ps(_mm_castsi128_ps(_mm_setr_epi32(-1, -1, 0, 0)),
                                                _mm_castsi128_ps(minima));
    const __m128i maxima = _mm_or_si128(_mm_andnot_si128(leftGreater, rightValues),
                                       _mm_and_si128(leftGreater, leftValues));
    const __m128 maximaSelected = _mm_and_ps(_mm_castsi128_ps(maxima), _mm_castsi128_ps(maximumMask));
    return _mm_castps_si128(_mm_or_ps(maximaSelected, minimaSelected));
}
}   // namespace f4m_1428a9ce0

// @f4 0x1428a9da0
namespace f4m_1428a9da0 {
// Packs four 32-bit values into a vector.
__m128 FUN_1428a9da0(uint32_t x, uint32_t y, uint32_t z, uint32_t w)
{
    __declspec(align(16)) uint32_t values[4];
    values[0] = x;
    values[1] = y;
    values[2] = z;
    values[3] = w;
    return *reinterpret_cast<__m128*>(values);
}
}   // namespace f4m_1428a9da0

// @f4 0x1428a9e10
namespace f4m_1428a9e10 {
extern float DAT_142c48d60;
union Vector_1428a9e10 {
    float f[4];
    __m128 v;
};

// The point (x, y, z, 1) as a vector.
__m128 FUN_1428a9e10(const float* point)
{
    Vector_1428a9e10 result;
    result.f[0] = point[0];
    result.f[1] = point[1];
    result.f[2] = point[2];
    result.f[3] = DAT_142c48d60;
    return result.v;
}
}   // namespace f4m_1428a9e10

// @f4 0x1428a9f50
namespace f4m_1428a9f50 {
namespace Umbra
{

template <class T> inline const T& max2(const T& a, const T& b) { return (a >= b) ? a : b; }
template <class T> inline const T& min2(const T& a, const T& b) { return (a <= b) ? a : b; }

class Vector3
{
public:
    float x;
    float y;
    float z;
};

class ReceiverMask
{
    uint8_t unknown000[0x30];

public:
    uint16_t cells[128 * 128];

    bool addAABB(const Vector3& minCorner, const Vector3& maxCorner);
};

bool ReceiverMask::addAABB(const Vector3& minCorner, const Vector3& maxCorner) // src: PDB 1.10.155 (function name)
{
    int startX = (int)((minCorner.x + 1.0f) * 0.5f * 128.0f);
    startX = max2(startX, 0);
    int startY = (int)((minCorner.y + 1.0f) * 0.5f * 128.0f);
    startY = max2(startY, 0);
    int endX = 1 - (int)((maxCorner.x + 1.0f) * -0.5f * 128.0f);
    endX = min2(endX, 128);
    int endY = 1 - (int)((maxCorner.y + 1.0f) * -0.5f * 128.0f);
    endY = min2(endY, 128);
    if (startX >= endX || startY >= endY || maxCorner.z < 0.0f)
        return false;

    int depth = min2(1 - (int)(maxCorner.z * -65534.0f), 65535);
    int alignedEndX = endX - ((endX - startX) & 3);
    for (int y = startY; y < endY; ++y)
    {
        for (int x = startX; x < alignedEndX; x += 4)
        {
            uint16_t* cell = &cells[y * 128 + x];
            uint16_t v0 = cell[0];
            uint16_t v1 = cell[1];
            uint16_t v2 = cell[2];
            uint16_t v3 = cell[3];
            cell[0] = max2(v0, (uint16_t)depth);
            cell[1] = max2(v1, (uint16_t)depth);
            cell[2] = max2(v2, (uint16_t)depth);
            cell[3] = max2(v3, (uint16_t)depth);
        }
        for (int x = alignedEndX; x < endX; ++x)
        {
            uint16_t* cell = &cells[y * 128 + x];
            uint16_t v = cell[0];
            cell[0] = max2(v, (uint16_t)depth);
        }
    }
    return true;
}

} // namespace Umbra
}   // namespace f4m_1428a9f50
