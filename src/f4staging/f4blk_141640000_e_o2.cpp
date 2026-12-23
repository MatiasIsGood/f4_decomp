// src/f4staging/f4blk_141640000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <emmintrin.h>
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include "havok_base.h"

// @f4 0x14164e760
namespace f4m_14164e760 {
class hkFinishLoadedObjectFlag
{
public:
    int m_finishing;
};

class hknpShape
{
public:
    hknpShape(hkFinishLoadedObjectFlag flag);
    virtual ~hknpShape();

    unsigned char m_padding08_10[0x08];
    unsigned short m_flags;
    unsigned char m_padding12_30[0x30 - 0x12];
};

class hknpConvexShape : public hknpShape
{
public:
    hknpConvexShape(hkFinishLoadedObjectFlag flag);
};

// src: PC_PDB_2019 0x14164e760
hknpConvexShape::hknpConvexShape(hkFinishLoadedObjectFlag flag)
    : hknpShape(flag)
{
    if (flag.m_finishing)
        m_flags |= 1;
}
}   // namespace f4m_14164e760

// @f4 0x14164e7a0
namespace f4m_14164e7a0 {
extern const __declspec(align(16)) float DAT_142dccd30[20];
extern const __declspec(align(16)) __m128i DAT_142cfd820[2];
struct ConvexVertexArray {
    uint16_t count;
    uint16_t offset;
    const __m128* GetData() const {
        return reinterpret_cast<const __m128*>(reinterpret_cast<const uint8_t*>(this) + offset);
    }
};
struct ConvexShape {
    uint8_t unk00[0x30];
    ConvexVertexArray vertices;
    void FUN_14164e7a0(const __m128& direction, __m128* vertexOut) const;
};
static inline __m128 DotFour(const __m128* block, __m128 direction) {
    __m128 p0 = _mm_mul_ps(direction, block[0]);
    __m128 p1 = _mm_mul_ps(block[1], direction);
    __m128 p2 = _mm_mul_ps(block[2], direction);
    __m128 p3 = _mm_mul_ps(block[3], direction);
    __m128 lo01 = _mm_shuffle_ps(p0, p1, 0x44);
    __m128 hi01 = _mm_shuffle_ps(p0, p1, 0xee);
    __m128 lo23 = _mm_shuffle_ps(p2, p3, 0x44);
    __m128 hi23 = _mm_shuffle_ps(p2, p3, 0xee);
    __m128 y = _mm_shuffle_ps(lo01, lo23, 0xdd);
    __m128 x = _mm_shuffle_ps(lo01, lo23, 0x88);
    __m128 z = _mm_shuffle_ps(hi01, hi23, 0x88);
    return _mm_add_ps(z, _mm_add_ps(y, x));
}
// src: PC_PDB_2019 0x14164e7a0
void ConvexShape::FUN_14164e7a0(const __m128& direction, __m128* vertexOut) const {
    const uint16_t vc = vertices.count;
    const __m128* data = vertices.GetData();
    int remaining = (int)vc - 4;
    __m128 dir = direction;
    const __m128* block = data;
    __m128 best = DotFour(block, dir);
    block += 4;
    const __m128i step = DAT_142cfd820[1];
    __m128i indices = _mm_castps_si128(_mm_load_ps(DAT_142dccd30 + 4));
    __m128i bestIndices = indices;
    for (; remaining > 0; remaining -= 4) {
        indices = _mm_add_epi32(indices, step);
        __m128 dots = DotFour(block, dir);
        block += 4;
        __m128 mask = _mm_cmplt_ps(best, dots);
        best = _mm_or_ps(_mm_and_ps(mask, dots), _mm_andnot_ps(mask, best));
        __m128i imask = _mm_castps_si128(mask);
        bestIndices = _mm_or_si128(_mm_andnot_si128(imask, bestIndices), _mm_and_si128(imask, indices));
    }
    __m128i rotatedIndices = _mm_shuffle_epi32(bestIndices, 0x39);
    __m128 bestCopy = best;
    __m128 rotated = _mm_shuffle_ps(bestCopy, bestCopy, 0x39);
    __m128 cmp = _mm_cmple_ps(bestCopy, rotated);
    __m128 maxv = _mm_max_ps(rotated, bestCopy);
    __m128i im0 = _mm_castps_si128(cmp);
    __m128i index = _mm_or_si128(_mm_and_si128(rotatedIndices, im0), _mm_andnot_si128(im0, bestIndices));
    __m128 maxCopy = maxv;
    __m128 high = _mm_shuffle_ps(maxCopy, maxCopy, 0xaa);
    __m128i im1 = _mm_castps_si128(_mm_cmple_ps(maxCopy, high));
    index = _mm_or_si128(_mm_and_si128(_mm_shuffle_epi32(index, 0xaa), im1), _mm_andnot_si128(im1, index));
    *vertexOut = vertices.GetData()[_mm_cvtsi128_si32(index)];
}
}   // namespace f4m_14164e7a0

// @f4 0x14164e960
#pragma push_macro("g_vectorfConstants")
namespace f4m_14164e960 {
#define g_vectorfConstants DAT_143828450

class hkRefCountedProperties;

class hknpShape : public hkReferencedObject {
protected:
    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    hkReal m_convexRadius;
    hkUlong m_userData;
    hkRefCountedProperties* m_properties;
    hkUint8 m_shapeState[8];
};

class hkcdVertex : public hkVector4f {};

template <class T>
class hkRelArray {
public:
    int getSize() const { return m_size; }
    const T* begin() const { return reinterpret_cast<const T*>(reinterpret_cast<const char*>(this) + m_offset); }

private:
    hkUint16 m_size;
    hkUint16 m_offset;
};

class hknpConvexShape : public hknpShape {
public:
    virtual void calcAabb(const hkTransformf& transform, hkAabb& aabb) const;
    void calcAabbNoRadius(const hkTransformf& transform, hkAabb& aabb) const;

private:
    hkRelArray<hkcdVertex> m_vertices;
};

__forceinline void hknpConvexShape::calcAabbNoRadius(const hkTransformf& transform, hkAabb& aabb) const
{
    hkAabb bounds;
    bounds.setEmpty();
    const hkcdVertex* vertices = m_vertices.begin();
    const hkRotationf& rotation = transform.getRotation();
    for (int i = 0; i < m_vertices.getSize(); i += 4) {
        const hkVector4f columnX = rotation.getColumn<0>();
        const hkVector4f columnY = rotation.getColumn<1>();
        const hkVector4f columnZ = rotation.getColumn<2>();
        const hkVector4f vertex0 = vertices[0];
        const hkVector4f vertex1 = vertices[1];
        const hkVector4f vertex2 = vertices[2];
        const hkVector4f vertex3 = vertices[3];
        vertices += 4;

        hkVector4f a, b, c, d;
        hkVector4f ax, bx, cx, dx;
        ax.setMul(columnX, vertex0.getComponent<0>());
        bx.setMul(columnX, vertex1.getComponent<0>());
        cx.setMul(columnX, vertex2.getComponent<0>());
        dx.setMul(columnX, vertex3.getComponent<0>());
        a.setMul(columnY, vertex0.getComponent<1>());
        b.setMul(columnY, vertex1.getComponent<1>());
        c.setMul(columnY, vertex2.getComponent<1>());
        d.setMul(columnY, vertex3.getComponent<1>());
        a.add(ax);
        b.add(bx);
        c.add(cx);
        d.add(dx);
        a.addMul(columnZ, vertex0.getComponent<2>());
        b.addMul(columnZ, vertex1.getComponent<2>());
        c.addMul(columnZ, vertex2.getComponent<2>());
        d.addMul(columnZ, vertex3.getComponent<2>());
        bounds.includePoint(a);
        bounds.includePoint(b);
        bounds.includePoint(c);
        bounds.includePoint(d);
    }
    const hkVector4f translation = transform.getTranslation();
    aabb.m_min.setAdd(bounds.m_min, translation);
    aabb.m_max.setAdd(bounds.m_max, translation);
}

// src: PC_PDB_2019 0x14164e960
void hknpConvexShape::calcAabb(const hkTransformf& transform, hkAabb& aabb) const
{
    calcAabbNoRadius(transform, aabb);
    hkSimdFloat32 radius;
    radius.setFromFloat(m_convexRadius);
    aabb.expandBy(radius);
}
}   // namespace f4m_14164e960
#pragma pop_macro("g_vectorfConstants")

// @f4 0x14164eb10
namespace f4m_14164eb10 {
// Havok convex-shape types. The shared headers do not declare them.
// src: PC_PDB_2019 0x14164eb10

class hkcdVertex
{
public:
    float m_position[4]; // 0x00
};

template <typename T>
class hkRelArray
{
public:
    unsigned short getSize() const { return m_size; }

    unsigned short m_size;  // 0x00
    unsigned short m_flags; // 0x02
    int m_pad;              // 0x04
    T* m_data;              // 0x08
};

class hknpShape
{
public:
    virtual ~hknpShape();

private:
    void* m_shapeData[5]; // 0x08
};

class hknpConvexShape : public hknpShape
{
public:
    virtual int calcSize() const;

private:
    hkRelArray<hkcdVertex> m_vertices; // 0x30
};

int hknpConvexShape::calcSize() const
{
    int size = (m_vertices.getSize() >> 2) * 64;
    size = (size + 0xf) & 0xfffffff0;
    return (size + (int)sizeof(hknpConvexShape)) & 0xfffffff0;
}
}   // namespace f4m_14164eb10

// @f4 0x14164eb30
namespace f4m_14164eb30 {
// src: PC_PDB_2019 0x14164eb30
class hknpConvexShape {
public:
    virtual int getNumberOfSupportVertices() const;
};

int hknpConvexShape::getNumberOfSupportVertices() const
{
    return *reinterpret_cast<const unsigned short*>(reinterpret_cast<const char*>(this) + 0x30);
}
}   // namespace f4m_14164eb30

// @f4 0x14164eb40
namespace f4m_14164eb40 {
class hkcdVertex
{
};

class hkRelArray
{
public:
    unsigned char m_flags;
    unsigned char m_capacityFlags;
    unsigned short m_relativeOffset;
    unsigned int m_size;

    hkcdVertex const* vertices() const
    {
        return (hkcdVertex const*)((char const*)this + m_relativeOffset);
    }
};

// src: PC_PDB_2019 0x14164eb40
class hknpConvexShape
{
public:
    virtual hkcdVertex const* getSupportVertices(hkcdVertex* vertexBuffer, int bufferSize) const;

    void* m_field0;
    void* m_field1;
    void* m_field2;
    void* m_field3;
    void* m_field4;
    hkRelArray m_vertices;
};

hkcdVertex const* hknpConvexShape::getSupportVertices(hkcdVertex* vertexBuffer, int bufferSize) const
{
    return m_vertices.vertices();
}
}   // namespace f4m_14164eb40

// @f4 0x14164eb60
namespace f4m_14164eb60 {
// src: PC_PDB_2019 0x14164eb60
class hkVector4f
{
public:
    __m128 m_quad;
    void operator=(const hkVector4f& v) { m_quad = v.m_quad; }
};
class hkcdVertex : public hkVector4f {};

template <class T> class hkRelArray
{
public:
    unsigned short m_size;
    unsigned short m_offset;
    const T* begin() const { return (const T*)((const char*)this + m_offset); }
    const T& operator[](int i) const { return begin()[i]; }
};

class hknpShape
{
public:
    virtual ~hknpShape();
    virtual void V1(); virtual void V2(); virtual void V3(); virtual void V4(); virtual void V5();
    virtual void V6(); virtual void V7(); virtual void V8(); virtual void V9(); virtual void V10();
    virtual void V11(); virtual void V12();
    virtual int getFaceInfo(int faceId, hkVector4f& planeOut, int& minAngleOut) const; // slot 13 (+0x68)
};

class hknpConvexShape : public hknpShape
{
public:
    virtual int getFaceVertices(int faceId, hkVector4f& planeOut, hkcdVertex* const verticesOut) const;
    char pad08[0x28];
    hkRelArray<hkcdVertex> m_vertices; // +0x30
};

int hknpConvexShape::getFaceVertices(int faceId, hkVector4f& planeOut, hkcdVertex* const verticesOut) const
{
    int dummy;
    getFaceInfo(faceId, planeOut, dummy);
    const hkcdVertex* vertices = m_vertices.begin();
    verticesOut[0] = vertices[(faceId >> 24) & 0xff];
    verticesOut[1] = vertices[(faceId >> 16) & 0xff];
    verticesOut[2] = vertices[(faceId >> 8) & 0xff];
    verticesOut[3] = vertices[faceId & 0xff];
    return 4;
}
}   // namespace f4m_14164eb60

// @f4 0x14164ec00
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_14164ec00 {
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatHalf DAT_142db9eb0

class hkRefCountedProperties;

class hknpShape : public hkReferencedObject
{
    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    hkReal m_convexRadius;
    hkUlong m_userData;
    hkRefCountedProperties* m_properties;
    hkUint8 m_shapeState[8];
};

template <class T>
class hkRelArray
{
public:
    const T* begin() const
    {
        return reinterpret_cast<const T*>(reinterpret_cast<const char*>(this) + m_offset);
    }

private:
    hkUint16 m_size;
    hkUint16 m_offset;
};

class hkcdVertex : public hkVector4f
{
};

class hknpConvexShape : public hknpShape
{
public:
    virtual void getFaceInfo(int faceId, hkVector4f& planeOut, int& minHalfAngleOut) const;

protected:
    hkRelArray<hkcdVertex> m_vertices;
};

// src: PC_PDB_2019 0x14164ec00
void hknpConvexShape::getFaceInfo(int faceId, hkVector4f& planeOut, int& minHalfAngleOut) const
{
    const hkcdVertex* vertices = m_vertices.begin();
    const hkLong packedIndices = faceId;
    const hkLong aIndex = (packedIndices >> 24) & 0xff;
    const hkLong bIndex = (packedIndices >> 16) & 0xff;
    const hkLong cIndex = (packedIndices >> 8) & 0xff;
    const hkLong dIndex = packedIndices & 0xff;
    const hkVector4f a = vertices[aIndex];
    const hkVector4f points[] = {
        a, vertices[bIndex], vertices[cIndex], vertices[dIndex]
    };

    hkVector4f diagonalAC, diagonalBD;
    diagonalAC.setSub(points[2], points[0]);
    diagonalBD.setSub(points[3], points[1]);
    planeOut.setCross(diagonalAC, diagonalBD);
    planeOut.normalizeIfNotZero<3>();
    planeOut.setPlaneConstant(a);
    minHalfAngleOut = 0;
}
}   // namespace f4m_14164ec00
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
