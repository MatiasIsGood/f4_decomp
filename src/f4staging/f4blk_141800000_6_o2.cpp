// src/f4staging/f4blk_141800000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x141806490
namespace f4m_141806490 {
extern const __m128 DAT_143828580;

__m128* FUN_141806490(__m128* result, const __m128* a, const __m128* b, const __m128* c)
{
    *result = _mm_mul_ps(_mm_add_ps(_mm_add_ps(*a, *b), *c), DAT_143828580);
    return result;
}
}   // namespace f4m_141806490

// @f4 0x1418064b0
namespace f4m_1418064b0 {
extern const __m128 DAT_143828590;

__m128* FUN_1418064b0(__m128* result, const __m128* a, const __m128* b, const __m128* c, const __m128* d)
{
    __m128 sum = _mm_add_ps(*c, *d);
    __m128 total = _mm_add_ps(sum, _mm_add_ps(*a, *b));
    *result = _mm_mul_ps(total, DAT_143828590);
    return result;
}
}   // namespace f4m_1418064b0

// @f4 0x1418064e0
namespace f4m_1418064e0 {
struct VisitorContext_1418064e0
{
    uint8_t data[0xa0];
};

extern uint8_t DAT_143828620;

void FUN_141947820(VisitorContext_1418064e0* context);
void FUN_14194b9b0(VisitorContext_1418064e0* context, void* target, uint8_t* filter,
                   int flags, uint8_t a, uint8_t b);
void FUN_14182f140(void* target);
void FUN_14194b7a0(VisitorContext_1418064e0* context, void* target, int mode);
void FUN_141947950(VisitorContext_1418064e0* context);

void FUN_1418064e0(void* target)
{
    VisitorContext_1418064e0 context;
    FUN_141947820(&context);
    FUN_14194b9b0(&context, target, &DAT_143828620, -1, 0, 0);
    FUN_14182f140(target);
    FUN_14194b7a0(&context, target, 0);
    FUN_141947950(&context);
}
}   // namespace f4m_1418064e0

// @f4 0x141806550
namespace f4m_141806550 {
struct Parser_141806550
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint32_t unk78;
    uint32_t unk7c;
    uint64_t unk80;
    uint64_t unk88;
};

void FUN_141978040(Parser_141806550* parser, void* arg);
void FUN_141978440(Parser_141806550* parser, void* arg);
void FUN_14180cdf0(Parser_141806550* parser);

bool* FUN_141806550(bool* output, void* arg)
{
    Parser_141806550 parser;
    FUN_141978040(&parser, arg);
    FUN_141978440(&parser, arg);
    *output = (parser.unk78 == 0);
    FUN_14180cdf0(&parser);
    return output;
}
}   // namespace f4m_141806550

// @f4 0x1418065b0
namespace f4m_1418065b0 {
extern __declspec(align(16)) const int DAT_142db9eb0[4];
extern __declspec(align(16)) const int DAT_142db9ea0[4];
extern const float DAT_142c4b1a0;

struct Vertex_1418065b0 {
    __m128 position;
};

struct TriangleIndices_1418065b0 {
    int first;
    int second;
    int third;
    int unk0c;
};

struct Mesh_1418065b0 {
    uint64_t unk00;
    uint64_t unk08;
    Vertex_1418065b0* vertices;
    uint64_t unk18;
    TriangleIndices_1418065b0* indices;
    int32_t count;
};

struct hkGeometryProcessing {
    static float computeSurfaceArea(const Mesh_1418065b0& geometry);
};

// src: PC_PDB_2019 0x1418065b0
float hkGeometryProcessing::computeSurfaceArea(const Mesh_1418065b0& geometry)
{
    int64_t count = geometry.count;
    const Vertex_1418065b0* vertices = geometry.vertices;
    __m128 zero = _mm_setzero_ps();
    __m128 sum = zero;

    if (count > 0) {
        const TriangleIndices_1418065b0* triangle = geometry.indices;
        __m128 factor = *(__m128*)DAT_142db9eb0;
        __m128 bias = *(__m128*)DAT_142db9ea0;

        do {
            __m128 v0 = vertices[triangle->first].position;
            __m128 edge0 = _mm_sub_ps(vertices[triangle->second].position, v0);
            __m128 edge1 = _mm_sub_ps(vertices[triangle->third].position, v0);
            ++triangle;

            __m128 term0 = _mm_mul_ps(_mm_shuffle_ps(edge1, edge1, 0xc9), edge0);
            __m128 term1 = _mm_mul_ps(_mm_shuffle_ps(edge0, edge0, 0xc9), edge1);
            __m128 cross = _mm_sub_ps(term0, term1);

            cross = _mm_shuffle_ps(cross, cross, 0xc9);
            cross = _mm_mul_ps(cross, cross);
            __m128 x = _mm_shuffle_ps(cross, cross, 0);
            __m128 y = _mm_shuffle_ps(cross, cross, 0x55);
            __m128 z = _mm_shuffle_ps(cross, cross, 0xaa);
            __m128 magnitudeSquared = _mm_add_ps(_mm_add_ps(y, x), z);

            __m128 inverse = _mm_rsqrt_ps(magnitudeSquared);
            __m128 mask = _mm_cmple_ps(magnitudeSquared, zero);
            __m128 approx = _mm_mul_ps(_mm_mul_ps(inverse, magnitudeSquared), inverse);
            __m128 scaled = _mm_mul_ps(inverse, factor);
            __m128 correction = _mm_sub_ps(bias, approx);
            __m128 length = _mm_mul_ps(_mm_mul_ps(correction, scaled), magnitudeSquared);
            sum = _mm_add_ps(sum, _mm_andnot_ps(mask, length));
        } while (--count != 0);
    }

    sum = _mm_mul_ss(sum, _mm_load_ss(&DAT_142c4b1a0));
    return _mm_cvtss_f32(sum);
}
}   // namespace f4m_1418065b0

// @f4 0x141806b50
namespace f4m_141806b50 {
struct FloatArray {
    float* m_data;
    int m_size;
    int m_capacityAndFlags;

    __forceinline int getSize() const { return m_size; }
    __forceinline const float& operator[](int i) const { return m_data[i]; }
};

struct __declspec(align(16)) Vector4 {
    __m128 m_quad;

    __forceinline void setComponent0(const float& x) {
        m_quad = _mm_move_ss(m_quad, _mm_load_ss(&x));
    }
    __forceinline Vector4& operator=(const Vector4& v) {
        m_quad = v.m_quad;
        return *this;
    }
};

struct VectorArray {
    Vector4* m_data;
    int m_size;
    int m_capacityAndFlags;

    __forceinline int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    __forceinline int getCapacityAndFlags() const { return m_capacityAndFlags; }
    __forceinline Vector4& operator[](int i) { return m_data[i]; }
    __forceinline Vector4* begin() { return m_data; }
};

extern unsigned char DAT_14382a4d0[];
extern const __m128 DAT_143828470;

extern "C" void FUN_1414d7140(void* result, unsigned char* alloc, void** data, int n, int elemSize);
extern "C" void FUN_1418066b0(void* data, const void* weights, int numClusters, void* clusterIds, int maxIterations);

// src: PC_PDB_2019 0x141806b50
struct hkGeometryProcessing {
    static void generateClusters(const hkArray<float>& data,
                                 const hkArray<hkSimdFloat32>* weights,
                                 int numClusters,
                                 hkArray<int>& clusterIds,
                                 int maxIterations);
};

void hkGeometryProcessing::generateClusters(const hkArray<float>& data,
                                            const hkArray<hkSimdFloat32>* weights,
                                            int numClusters,
                                            hkArray<int>& clusterIds,
                                            int maxIterations)
{
    const FloatArray* src = reinterpret_cast<const FloatArray*>(&data);

    VectorArray vdata;
    vdata.m_data = 0;
    vdata.m_size = 0;
    vdata.m_capacityAndFlags = 0x80000000;

    int size = src->m_size;
    hkResult reserveResult;
    if (vdata.getCapacity() < size) {
        int cap2 = 2 * vdata.getCapacity();
        int newSize = (size < cap2) ? cap2 : size;
        FUN_1414d7140(&reserveResult, DAT_14382a4d0, (void**)&vdata, newSize, 16);
    }

    Vector4 zero;
    zero.m_quad = DAT_143828470;
    Vector4* out = vdata.begin();
    int remaining = src->m_size - 1;
    vdata.m_size = size;
    if (remaining >= 0) {
        do {
            *out++ = zero;
        } while (--remaining >= 0);
    }

    for (int i = 0; i < src->m_size; ++i)
        vdata[i].setComponent0(src->m_data[i]);

    FUN_1418066b0(&vdata, weights, numClusters, &clusterIds, maxIterations);

    int capacityAndFlags = vdata.getCapacityAndFlags();
    vdata.m_size = 0;
    if (capacityAndFlags >= 0) {
        hkMemoryAllocator* allocator = reinterpret_cast<hkMemoryAllocator*>(DAT_14382a4d0);
        allocator->bufFree(vdata.begin(), vdata.getCapacity() * 16);
    }
}
}   // namespace f4m_141806b50
