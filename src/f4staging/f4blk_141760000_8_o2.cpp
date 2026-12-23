// src/f4staging/f4blk_141760000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <emmintrin.h>
#include <new>
#include <cstdint>

// @f4 0x1417680d0
namespace f4m_1417680d0 {
struct hkVector4f
{
    __m128 m_quad;
};

struct hkSimdFloat32
{
    __m128 m_real;
};

struct hkMatrix3f
{
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
};

void FUN_141768030(const hkVector4f& arShift, const hkSimdFloat32& arMass, hkMatrix3f& arInertia);

// src: PC_PDB_2019 0x1417680d0
void FUN_1417680d0(const hkVector4f& arShift, const hkSimdFloat32& arMass, hkMatrix3f& arInertia)
{
    hkSimdFloat32 negatedMass;
    negatedMass.m_real = _mm_sub_ps(_mm_setzero_ps(), arMass.m_real);
    FUN_141768030(arShift, negatedMass, arInertia);
}
}   // namespace f4m_1417680d0

// @f4 0x141768100
namespace f4m_141768100 {
struct VectorSource_141768100 {
    __m128 values;              
};

struct ScalarTarget_141768100 {
    uint32_t unk00;             
    float scalar;               
    uint64_t unk08;             
    uint64_t unk10;             
    uint64_t unk18;             
    uint64_t unk20;             
};

void FUN_14169ce90(void* target, VectorSource_141768100* source);

void FUN_141768100(VectorSource_141768100* source, ScalarTarget_141768100* target)
{
    __m128 factor = _mm_set1_ps(target->scalar);
    __m128 product = _mm_mul_ps(factor, source->values);
    FUN_14169ce90(&target->unk20, source);
    _mm_store_ss(&target->scalar, product);
}
}   // namespace f4m_141768100

// @f4 0x141768c50
namespace f4m_141768c50 {
class hkVector4f {
public:
    __m128 m_quad;

    void setZero() {
        m_quad = _mm_setzero_ps();
    }

    void setNeg4(const hkVector4f& v) {
        __m128i sign = _mm_insert_epi16(_mm_setzero_si128(), 0x8000, 1);
        __m128 signMask = _mm_castsi128_ps(_mm_shuffle_epi32(sign, 0));
        m_quad = _mm_xor_ps(v.m_quad, signMask);
    }

    void setMax(const hkVector4f& a, const hkVector4f& b) {
        m_quad = _mm_max_ps(a.m_quad, b.m_quad);
    }

    void setMin(const hkVector4f& a, const hkVector4f& b) {
        m_quad = _mm_min_ps(a.m_quad, b.m_quad);
    }

    void setSub(const hkVector4f& a, const hkVector4f& b) {
        m_quad = _mm_sub_ps(a.m_quad, b.m_quad);
    }

    void setAdd(const hkVector4f& a, const hkVector4f& b) {
        m_quad = _mm_add_ps(a.m_quad, b.m_quad);
    }

    void mul(const hkVector4f& a) {
        m_quad = _mm_mul_ps(m_quad, a.m_quad);
    }

    void add(const hkVector4f& a) {
        m_quad = _mm_add_ps(m_quad, a.m_quad);
    }

    void setInterpolate(const hkVector4f& a, const hkVector4f& b, const hkVector4f& t) {
        __m128 diff = _mm_sub_ps(b.m_quad, a.m_quad);
        m_quad = _mm_add_ps(a.m_quad, _mm_mul_ps(diff, t.m_quad));
    }
};

extern const hkVector4f DAT_143828660;
extern const hkVector4f DAT_143828570;

struct hkAabb {
    hkVector4f m_min;
    hkVector4f m_max;

    void setEmpty() {
        m_min.m_quad = DAT_143828660.m_quad;
        m_max.setNeg4(m_min);
    }

    void includePoint(const hkVector4f& point) {
        m_min.setMin(point, m_min);
        m_max.setMax(point, m_max);
    }

    void getCenter(hkVector4f& centerOut) const {
        centerOut.setInterpolate(m_min, m_max, DAT_143828570);
    }

    void getExtents(hkVector4f& extentsOut) const {
        extentsOut.setSub(m_max, m_min);
    }
};

struct InternalInertiaTensorComputer {
    static void compGeometryAabb(const float* vertices, int numVerts, int striding, hkVector4f& centerOut, hkVector4f& aabbExtentsOut);
};

// src: PC_PDB_2019 0x141768c50
void InternalInertiaTensorComputer::compGeometryAabb(const float* vertices, int numVerts, int striding, hkVector4f& centerOut, hkVector4f& aabbExtentsOut) {
    centerOut.setZero();
    aabbExtentsOut.setZero();

    hkAabb aabb;
    aabb.setEmpty();

    const char* pVert = reinterpret_cast<const char*>(vertices);
    for (int i = 0; i < numVerts; ++i) {
        hkVector4f v;
        v.m_quad = _mm_load_ps(reinterpret_cast<const float*>(pVert));
        pVert += striding;
        aabb.includePoint(v);
    }

    if (numVerts != 0) {
        aabb.getCenter(centerOut);
        aabb.getExtents(aabbExtentsOut);
    }
}
}   // namespace f4m_141768c50

// @f4 0x141768cd0
namespace f4m_141768cd0 {
class hkSimdFloat32;

namespace hkTrait
{
    template <bool b> struct TraitBool {};
}

template <class T> struct TraitValue { enum { value = 0 }; };

struct hkArrayUtil
{
    template <class T>
    static void construct(T* t, int n, hkTrait::TraitBool<TraitValue<T>::value>);
};

template <class T>
void hkArrayUtil::construct(T* t, int n, hkTrait::TraitBool<TraitValue<T>::value>)
{
}

// src: PC_PDB_2019 0x141768cd0
template void hkArrayUtil::construct<hkSimdFloat32>(hkSimdFloat32* t, int n, hkTrait::TraitBool<false>);
}   // namespace f4m_141768cd0

// @f4 0x141768ce0
namespace f4m_141768ce0 {
class hkVector4f
{
    __m128 m_quad;
};

class hkMatrix3f
{
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
};

class hkRotationf : public hkMatrix3f
{
};

class hkTransformf
{
    hkRotationf m_rotation;
    hkVector4f m_translation;
};

struct hkMassProperties
{
    float m_volume;
    float m_mass;
    hkVector4f m_centerOfMass;
    hkMatrix3f m_inertiaTensor;
};

struct hkMassElement
{
    hkMassProperties m_properties;
    hkTransformf m_transform;
};

namespace hkTrait
{
template <int Value>
struct TraitBool {};
}

class hkArrayUtil
{
public:
    template <class Element>
    static void constructWithCopy(Element* elements, int count, const Element& value, hkTrait::TraitBool<0>);
};

// src: PC_PDB_2019 0x141768ce0
template <>
void hkArrayUtil::constructWithCopy<hkMassElement>(
    hkMassElement* elements, int count, const hkMassElement& value, hkTrait::TraitBool<0>)
{
    for (int index = 0; index < count; ++index)
        new (elements + index) hkMassElement(value);
}
}   // namespace f4m_141768ce0

// @f4 0x141768d50
namespace f4m_141768d50 {
class hkBaseObject
{
public:
    virtual void firstVirtualFunction();
};

// src: PC_PDB_2019 0x141768d50
void hkBaseObject::firstVirtualFunction()
{
}
}   // namespace f4m_141768d50

// @f4 0x141768d60
namespace f4m_141768d60 {
void FUN_141768d60(__m128* value, const __m128* divisor)
{
    *value = _mm_div_ps(*value, *divisor);
}
}   // namespace f4m_141768d60

// @f4 0x141768d70
namespace f4m_141768d70 {
extern __m128 DAT_1438284a0;

__m128* FUN_141768d70(__m128* result)
{
    *result = DAT_1438284a0;
    return result;
}
}   // namespace f4m_141768d70

// @f4 0x141768d80
namespace f4m_141768d80 {
extern __m128 DAT_1438287a0;

__m128* FUN_141768d80(__m128* result)
{
    *result = DAT_1438287a0;
    return result;
}
}   // namespace f4m_141768d80

// @f4 0x141768d90
namespace f4m_141768d90 {
// FUN_141768d90: adds a byte offset to a buffer pointer.
char* FUN_141768d90(char* a, size_t b) {
    return a + b;
}
}   // namespace f4m_141768d90

// @f4 0x141768de0
namespace f4m_141768de0 {
void FUN_141768de0(__m128* result, const __m128* a, const __m128* b)
{
    *result = _mm_div_ps(*a, *b);
}
}   // namespace f4m_141768de0

// @f4 0x141768df0
namespace f4m_141768df0 {
void FUN_141768df0(__m128* dst, const __m128* src)
{
    *dst = _mm_shuffle_ps(*src, *src, 0x41);
}
}   // namespace f4m_141768df0

// @f4 0x141768e00
namespace f4m_141768e00 {
void FUN_141768e00(__m128* dst, const __m128* src) {
    *dst = _mm_shuffle_ps(*src, *src, 0xE9);
}
}   // namespace f4m_141768e00

// @f4 0x141768e10
namespace f4m_141768e10 {
void FUN_141768e10(__m128* dst, const __m128* src) {
    *dst = _mm_shuffle_ps(*src, *src, 0xe6);
}
}   // namespace f4m_141768e10

// @f4 0x141768e20
namespace f4m_141768e20 {
void FUN_141768e20(__m128* dst, const __m128* src) {
    *dst = _mm_shuffle_ps(*src, *src, 0x5a);
}
}   // namespace f4m_141768e20

// @f4 0x141768e30
namespace f4m_141768e30 {
struct Float4
{
    float x;
    float y;
    float z;
    float w;
};

extern const __m128 DAT_142dc4550;

void FUN_141768e30(Float4* out, const Float4& a, const Float4& b)
{
    __m128 selector = DAT_142dc4550;
    __m128 first = _mm_load_ps(&a.x);
    __m128 fromSecond = _mm_andnot_ps(selector, _mm_load_ps(&b.x));
    __m128 fromFirst = _mm_and_ps(first, DAT_142dc4550);
    __m128 combined = _mm_or_ps(fromSecond, fromFirst);
    _mm_store_ps(&out->x, combined);
}
}   // namespace f4m_141768e30

// @f4 0x141768e50
namespace f4m_141768e50 {
// The 16-byte component mask the select uses.
extern __m128 DAT_142dc4560;

class hkVector4f {
public:
    __m128 m_quad;   // +0x00

    template <int MASK>
    void setSelect(const hkVector4f& trueValue, const hkVector4f& falseValue);
};

template <int MASK>
void hkVector4f::setSelect(const hkVector4f& trueValue, const hkVector4f& falseValue)
{
    m_quad = _mm_or_ps(_mm_andnot_ps(DAT_142dc4560, falseValue.m_quad),
                       _mm_and_ps(trueValue.m_quad, DAT_142dc4560));
}

// src: PC_PDB_2019 0x141768e50
template void hkVector4f::setSelect<10>(const hkVector4f& trueValue, const hkVector4f& falseValue);
}   // namespace f4m_141768e50

// @f4 0x141768e70
namespace f4m_141768e70 {
void FUN_141768e70(__m128* result, const __m128* a, const __m128* b)
{
    *result = _mm_shuffle_ps(*b, *a, 0xe4);
}
}   // namespace f4m_141768e70

// @f4 0x141768e80
namespace f4m_141768e80 {
// addr: 0x141768e80
// src: reasoned from instruction sequence

struct hkSimdFloat32_141768e80 { __m128 m_quad; };

hkSimdFloat32_141768e80* FUN_141768e80(const hkSimdFloat32_141768e80* in, hkSimdFloat32_141768e80* out)
{
    __m128 v = _mm_load_ps((const float*)in);
    __m128 m = _mm_cmple_ps(v, _mm_setzero_ps());
    __m128 s = _mm_sqrt_ps(v);
    __m128& mask = m;
    out->m_quad = _mm_andnot_ps(mask, s);
    return out;
}
}   // namespace f4m_141768e80

// @f4 0x141768ea0
namespace f4m_141768ea0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    unsigned int mc; // +0xc
};


Object* FUN_141768ea0(Object* apArg1)
{
    apArg1->mc = 0x80000000;
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    return apArg1;
}
}   // namespace f4m_141768ea0

// @f4 0x141768ec0
namespace f4m_141768ec0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    unsigned int mc; // +0xc
};


Object* FUN_141768ec0(Object* apArg1)
{
    apArg1->mc = 0x80000000;
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    return apArg1;
}
}   // namespace f4m_141768ec0

// @f4 0x141768ee0
namespace f4m_141768ee0 {
// src: PDB 1.10.155
struct hkMassProperties_141768ee0
{
    float m_volume;
    float m_mass;
    __m128 m_centerOfMass;
    __m128 m_inertiaCol0;
    __m128 m_inertiaCol1;
    __m128 m_inertiaCol2;
};

// src: PDB 1.10.155
struct hkTransform_141768ee0
{
    __m128 m_rotationCol0;
    __m128 m_rotationCol1;
    __m128 m_rotationCol2;
    __m128 m_translation;
};

// src: PDB 1.10.155
struct hkMassElement_141768ee0
{
    hkMassProperties_141768ee0 m_properties;
    hkTransform_141768ee0 m_transform;
};

// src: PDB 1.10.155
struct hkInplaceMassArray_141768ee0
{
    hkMassElement_141768ee0* m_data;
    int m_size;
    int m_capacityAndFlags;
    hkMassElement_141768ee0 m_storage[1];
};

extern __m128 DAT_143828620;
extern __m128 DAT_143828630;
extern __m128 DAT_143828640;

// FUN_141768ee0: initializes an inplace mass-element array.
hkInplaceMassArray_141768ee0* FUN_141768ee0(hkInplaceMassArray_141768ee0* thisArray, int size)
{
    thisArray->m_size = size;
    thisArray->m_capacityAndFlags = 0x80000001;
    thisArray->m_data = thisArray->m_storage;

    __m128 zero = _mm_setzero_ps();
    hkMassElement_141768ee0& element = thisArray->m_storage[0];
    element.m_properties.m_volume = 0.0f;
    element.m_properties.m_mass = 0.0f;
    element.m_properties.m_centerOfMass = zero;
    element.m_properties.m_inertiaCol0 = zero;
    element.m_properties.m_inertiaCol1 = zero;
    element.m_properties.m_inertiaCol2 = zero;
    element.m_transform.m_rotationCol0 = DAT_143828620;
    element.m_transform.m_rotationCol1 = DAT_143828630;
    element.m_transform.m_rotationCol2 = DAT_143828640;
    (&element.m_transform.m_translation)[0] = zero;

    return thisArray;
}
}   // namespace f4m_141768ee0

// @f4 0x141768f40
namespace f4m_141768f40 {
// src: PC_PDB_2019 0x141768f40

extern "C" {
extern const __m128 DAT_143828620;
extern const __m128 DAT_143828630;
extern const __m128 DAT_143828640;
}

class hkVector4f
{
public:
    __m128 m_quad;
    __forceinline hkVector4f() {}
    __forceinline hkVector4f(const __m128& q) : m_quad(q) {}
    __forceinline void setZero() { m_quad = _mm_setzero_ps(); }
};

class hkMatrix3f
{
public:
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
    __forceinline void setZero() {
        m_col0.setZero();
        m_col1.setZero();
        m_col2.setZero();
    }
};

class hkRotationf : public hkMatrix3f
{
public:
    __forceinline void setIdentity() {
        m_col0.m_quad = DAT_143828620;
        m_col1.m_quad = DAT_143828630;
        m_col2.m_quad = DAT_143828640;
    }
};

class hkTransformf
{
public:
    hkRotationf m_rotation;
    hkVector4f m_translation;
    __forceinline hkTransformf() {
        m_rotation.setIdentity();
        m_translation.setZero();
    }
};

struct hkMassProperties
{
    float m_volume;
    float m_mass;
    hkVector4f m_centerOfMass;
    hkMatrix3f m_inertiaTensor;
    __forceinline hkMassProperties() {
        m_volume = 0.0f;
        m_mass = 0.0f;
        m_centerOfMass.setZero();
        m_inertiaTensor.setZero();
    }
};

struct hkMassElement
{
    hkMassProperties m_properties;
    hkTransformf m_transform;
    __forceinline hkMassElement() : m_properties(), m_transform() {}
};

struct hkContainerHeapAllocator {};

template <typename T, typename Allocator = hkContainerHeapAllocator>
class hkArray
{
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    __forceinline hkArray(T* buffer, int size, int capacity)
        : m_data(buffer), m_size(size), m_capacityAndFlags(capacity | 0x80000000)
    {
    }
};

template <typename T, unsigned int N, typename Allocator = hkContainerHeapAllocator>
class hkInplaceArray : public hkArray<T, Allocator>
{
public:
    T m_storage[N];

    hkInplaceArray(int size);
};

template <typename T, unsigned int N, typename Allocator>
hkInplaceArray<T, N, Allocator>::hkInplaceArray(int size)
    : hkArray<T, Allocator>(m_storage, size, N)
{
}

template hkInplaceArray<hkMassElement, 3, hkContainerHeapAllocator>::hkInplaceArray(int);
}   // namespace f4m_141768f40

// @f4 0x141768fb0
namespace f4m_141768fb0 {
// src: PC_PDB_2019 0x140060630 (twin 0x141768fb0)

struct hkMemoryAllocator_141768fb0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141768fb0 {
    uint64_t f[2];
};

template <typename T>
struct hkArray_141768fb0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141768fb0*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141768fb0<Elem_141768fb0>;
}   // namespace f4m_141768fb0
