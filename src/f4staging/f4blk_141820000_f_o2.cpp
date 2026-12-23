// src/f4staging/f4blk_141820000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include <intrin.h>

// @f4 0x14182f120
namespace f4m_14182f120 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142c68178[];

Object* FUN_14182f120(Object* apArg1)
{
    apArg1->m0 = DAT_142c68178;
    return apArg1;
}
}   // namespace f4m_14182f120

// @f4 0x14182f140
namespace f4m_14182f140 {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    int m18; // +0x18
    uint8_t pad1c[0xc];
    int m28; // +0x28
};


int FUN_14182f140(Object* apArg1)
{
    apArg1->m28 = 0;
    apArg1->m18 = 0;
    return 0;
}
}   // namespace f4m_14182f140

// @f4 0x14182f150
namespace f4m_14182f150 {
class hkBool
{
public:
    hkBool(bool value) : m_bool(static_cast<char>(value)) {}

    char m_bool;
};

__declspec(align(16)) class hkVector4f
{
public:
    __m128 m_quad;

    // True when the first three components are ordinary numbers (no NaN).
    bool IsFinite3() const
    {
        int mask = _mm_movemask_ps(_mm_cmpord_ps(m_quad, m_quad)) & 7;
        return mask == 7;
    }
};

template <class T>
struct hkArray
{
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    int getSize() const { return m_size; }
    const T& operator[](int index) const { return m_data[index]; }
};

class hkReferencedObject
{
public:
    const void* const* vtable;
    uint32_t m_memSizeAndRefCount;
};

struct hkGeometry : public hkReferencedObject
{
    struct Triangle
    {
        int m_a;
        int m_b;
        int m_c;
        int m_material;
    };

    hkArray<hkVector4f> m_vertices;
    hkArray<Triangle> m_triangles;

    hkBool isValid() const;
};

// Checks that every vertex is a real number and every triangle index refers to an existing vertex.
// src: PC_PDB_2019 0x14182f150
hkBool hkGeometry::isValid() const
{
    uint32_t numVertices = static_cast<uint32_t>(m_vertices.getSize());
    for (uint32_t i = 0; i < numVertices; ++i)
    {
        if (!m_vertices[i].IsFinite3())
            return false;
    }

    for (int t = 0; t < m_triangles.getSize(); ++t)
    {
        const Triangle& triangle = m_triangles[t];
        if (static_cast<uint32_t>(triangle.m_a) >= numVertices || static_cast<uint32_t>(triangle.m_b) >= numVertices ||
            static_cast<uint32_t>(triangle.m_c) >= numVertices)
            return false;
    }
    return true;
}
}   // namespace f4m_14182f150

// @f4 0x14182f1f0
namespace f4m_14182f1f0 {
struct hkGeometry : public hkReferencedObject {
    struct Triangle {
        int m_a;
        int m_b;
        int m_c;
        int m_material;
    };
    hkArray<hkVector4f> m_vertices;
    hkArray<Triangle> m_triangles;

    hkResult appendGeometry(const hkGeometry& geometry, const hkMatrix4f* transform);
};

hkResult hkGeometry::appendGeometry(const hkGeometry& geometry, const hkMatrix4f* transform) {
    int numVerts = m_vertices.getSize();
    int numTris = m_triangles.getSize();
    hkResult r1 = m_vertices.reserve(numVerts + geometry.m_vertices.getSize());
    if (r1 != HK_SUCCESS) {
        return HK_FAILURE;
    }
    hkResult r2 = m_triangles.reserve(numTris + geometry.m_triangles.getSize());
    if (r2 != HK_SUCCESS) {
        return HK_FAILURE;
    }
    m_vertices.append(geometry.m_vertices);
    m_triangles.append(geometry.m_triangles);
    if (transform) {
        for (int i = numVerts; i < m_vertices.getSize(); ++i) {
            hkVector4f v;
            transform->transformPosition(m_vertices[i], v);
            m_vertices[i].setXYZ(v);
        }
    }
    if (numVerts > 0) {
        for (int i = numTris; i < m_triangles.getSize(); ++i) {
            m_triangles[i].m_a += numVerts;
            m_triangles[i].m_b += numVerts;
            m_triangles[i].m_c += numVerts;
        }
    }
    return HK_SUCCESS;
}
}   // namespace f4m_14182f1f0

// @f4 0x14182f3c0
namespace f4m_14182f3c0 {
// src: PC_PDB_2019 0x14182f3c0
// The 2019 PDB name for this address is hkMemoryAllocator::_bufAlloc<hkSphere>.

// The sphere the allocation is made for.
struct hkSphere
{
    float m_values[4]; // 0x00
};

// The engine's allocator, whose vtable entry takes a size request.
class hkMemoryAllocator
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void* Alloc(int* pBytes); // slot 3
};

// Allocates room for count spheres and corrects count to the number of
// spheres the allocator actually granted.
hkSphere* FUN_14181d220(hkMemoryAllocator& alloc, int& count)
{
    int bytes = count * static_cast<int>(sizeof(hkSphere));
    void* pBuffer = alloc.Alloc(&bytes);
    count = bytes / static_cast<int>(sizeof(hkSphere));
    return static_cast<hkSphere*>(pBuffer);
}
}   // namespace f4m_14182f3c0

// @f4 0x14182f4b0
namespace f4m_14182f4b0 {
class Allocator_14182f4b0 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void* unk18(uint32_t* size);
    virtual void unk20(void* block, uint32_t size);
};

struct Item_14182f4b0 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
};

struct ItemList_14182f4b0 {
    Item_14182f4b0* data;   
    uint32_t size;          
    uint32_t capacity;      
};

extern uint8_t DAT_14382a4d0[];

static inline Allocator_14182f4b0* GlobalAllocator_14182f4b0()
{
    return reinterpret_cast<Allocator_14182f4b0*>(DAT_14382a4d0);
}

ItemList_14182f4b0* FUN_14182f4b0(ItemList_14182f4b0* dest, ItemList_14182f4b0* source)
{
    uint32_t capacity = dest->capacity;
    uint32_t used = capacity & 0x3fffffff;

    if ((int)used < (int)source->size) {
        if ((int)capacity >= 0)
            GlobalAllocator_14182f4b0()->unk20(dest->data, used * 16);

        uint32_t allocSize = source->size * 16;
        dest->data = (Item_14182f4b0*)GlobalAllocator_14182f4b0()->unk18(&allocSize);
        dest->capacity = (int)allocSize / 16;
    }

    int count = (int)source->size;
    dest->size = (uint32_t)count;
    Item_14182f4b0* src = source->data;
    Item_14182f4b0* dst = dest->data;
    for (int i = 0; i < count; ++i)
        dst[i] = src[i];

    return dest;
}
}   // namespace f4m_14182f4b0

// @f4 0x14182f6a0
namespace f4m_14182f6a0 {
namespace hkGeometry {

// Three vertex indices plus a material index.
struct Triangle {
    int m_a;
    int m_b;
    int m_c;
    int m_material;
};

}  // namespace hkGeometry

struct hkGeometryTriangleArray : public hkArrayBase<hkGeometry::Triangle> {
    hkArrayBase<hkGeometry::Triangle>& FUN_14182f6a0(hkMemoryAllocator& alloc, const hkArrayBase<hkGeometry::Triangle>& source, hkTrait::TypeIsPod podTag);
};

// src: PC_PDB_2019 0x14182f6a0
hkArrayBase<hkGeometry::Triangle>& hkGeometryTriangleArray::FUN_14182f6a0(hkMemoryAllocator& alloc, const hkArrayBase<hkGeometry::Triangle>& source, hkTrait::TypeIsPod podTag)
{
    return copyFromArray(alloc, source, podTag);
}
}   // namespace f4m_14182f6a0

// @f4 0x14182f830
namespace f4m_14182f830 {
// src: FUN_14182f830 (248 B, weak-key family 6068755f4a10a7ec, 5 open members; members differ only in the
// six polynomial constants, which sit in one 96-byte table per function).
//
// A four-lane evaluation: clamp the input against a shared limit, pick between the delta and the squared
// term with two comparison masks, evaluate a degree-six polynomial in Horner form, blend against sqrt, and
// put the sign lanes back.

extern "C"
{
    extern const __m128 DAT_142db9e00;   // sign mask
    extern const __m128 DAT_142db9e30;   // offset added after the polynomial
    extern const __m128 DAT_142db9e80;   // clamp limit
    extern const __m128 DAT_142db9eb0;   // delta scale

    extern const __m128 DAT_142dcb5d0;   // c0, the first threshold
    extern const __m128 DAT_142dcb5e0;   // c1
    extern const __m128 DAT_142dcb5f0;   // c2
    extern const __m128 DAT_142dcb600;   // c3
    extern const __m128 DAT_142dcb610;   // c4
    extern const __m128 DAT_142dcb620;   // c5
}

extern "C" __m128 FUN_14182f830(const __m128* apIn)
{
    const __m128 vSign = _mm_and_ps(*apIn, DAT_142db9e00);
    const __m128 vClamped = _mm_min_ps(DAT_142db9e80, _mm_andnot_ps(DAT_142db9e00, *apIn));
    const __m128 vBelow = _mm_cmplt_ps(vClamped, DAT_142dcb5d0);
    const __m128 vDelta = _mm_mul_ps(_mm_sub_ps(DAT_142db9e80, vClamped), DAT_142db9eb0);
    const __m128 vOver = _mm_cmplt_ps(DAT_142db9eb0, vClamped);
    const __m128 vRoot = _mm_or_ps(_mm_and_ps(_mm_sqrt_ps(vDelta), vOver),
                                   _mm_andnot_ps(vOver, vClamped));
    const __m128 vTerm = _mm_or_ps(_mm_and_ps(vOver, vDelta),
                                   _mm_andnot_ps(vOver, _mm_mul_ps(vClamped, vClamped)));

    __m128 vPoly = _mm_mul_ps(DAT_142dcb5e0, vTerm);
    vPoly = _mm_add_ps(vPoly, DAT_142dcb5f0);
    vPoly = _mm_mul_ps(vPoly, vTerm);
    vPoly = _mm_add_ps(vPoly, DAT_142dcb600);
    vPoly = _mm_mul_ps(vPoly, vTerm);
    vPoly = _mm_add_ps(vPoly, DAT_142dcb610);
    vPoly = _mm_mul_ps(vPoly, vTerm);
    vPoly = _mm_add_ps(vPoly, DAT_142dcb620);
    vPoly = _mm_mul_ps(vPoly, vTerm);

    vPoly = _mm_mul_ps(vPoly, vRoot);
    vPoly = _mm_add_ps(vPoly, vRoot);

    const __m128 vBlended = _mm_or_ps(_mm_and_ps(vOver, _mm_sub_ps(DAT_142db9e30, _mm_add_ps(vPoly, vPoly))),
                                      _mm_andnot_ps(vOver, vPoly));
    const __m128 vResult = _mm_or_ps(_mm_and_ps(vBelow, vClamped),
                                     _mm_andnot_ps(vBelow, vBlended));

    return _mm_xor_ps(vResult, vSign);
}
}   // namespace f4m_14182f830
