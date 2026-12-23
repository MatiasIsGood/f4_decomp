// src/f4staging/f4blk_141cd0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <math.h>

// @f4 0x141cdbdd0
namespace f4m_141cdbdd0 {
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];
extern const unsigned* DAT_145c0a2f0;
extern const float DAT_14384e8a0;

struct ScrapFunctor {
    const void* const* vtable;
    void* allocator;
};

class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
};

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    T& operator[](uint32_t i) { return static_cast<T*>(data)[i]; }
    __forceinline void Add(const T& value) {
        ScrapFunctor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            T* slot = &static_cast<T*>(data)[index];
            if (slot)
                *slot = value;
        }
    }
    __forceinline void AddLast(const T& value) {
        ScrapFunctor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), capacity, sizeof(T));
        if (index != 0xffffffff) {
            T* slot = &static_cast<T*>(data)[index];
            if (slot)
                *slot = value;
        }
    }
};

class NiMatrix3 {
public:
    float m_pEntry[3][4];
};

extern const NiMatrix3 DAT_143848810;

class NiPoint3 {
public:
    float x, y, z;
    NiPoint3() {}
    NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
    NiPoint3 operator+(const NiPoint3& pt) const { return NiPoint3(x + pt.x, y + pt.y, z + pt.z); }
    NiPoint3 operator-(const NiPoint3& pt) const { return NiPoint3(x - pt.x, y - pt.y, z - pt.z); }
    NiPoint3 operator*(float f) const { return NiPoint3(x * f, y * f, z * f); }
    NiPoint3& operator+=(const NiPoint3& pt) {
        x += pt.x;
        y += pt.y;
        z += pt.z;
        return *this;
    }
    NiPoint3& operator-=(const NiPoint3& pt) {
        x -= pt.x;
        y -= pt.y;
        z -= pt.z;
        return *this;
    }
    NiPoint3 operator*(const NiMatrix3& mat) const {
        return NiPoint3(x * mat.m_pEntry[0][0] + y * mat.m_pEntry[1][0] + z * mat.m_pEntry[2][0],
                        x * mat.m_pEntry[0][1] + y * mat.m_pEntry[1][1] + z * mat.m_pEntry[2][1],
                        x * mat.m_pEntry[0][2] + y * mat.m_pEntry[1][2] + z * mat.m_pEntry[2][2]);
    }
    float InverseLength() const {
        union { float value; unsigned bits; } length;
        length.value = x * x + y * y + z * z;
        if (length.bits == 0)
            return 0.0f;
        short exponent = static_cast<short>((length.bits >> 23) - 127);
        unsigned mantissa = length.bits & 0x7fffff;
        if (exponent & 1)
            mantissa |= 0x800000;
        unsigned index = mantissa >> 16;
        int half = exponent >> 1;
        unsigned rootExponent = static_cast<unsigned>((half + 127) << 23);
        length.bits = DAT_145c0a2f0[index] | rootExponent;
        return 1.0f / length.value;
    }
    void Unitize() {
        float scale = InverseLength();
        x *= scale;
        y *= scale;
        z *= scale;
    }
};

namespace BSProceduralGeometry {
namespace BendableSpline {

// src: PC_PDB_2019 0x141cdbdd0
void AddSegment(BSScrapArray<NiPoint3>& arVerts, BSScrapArray<NiPoint3>& arNorms, BSScrapArray<unsigned short>& arTriIndices,
                unsigned short ausNumSlices, float afRadius, float afHeight, const NiPoint3& arStartPos, const NiPoint3& arEndPos,
                const NiMatrix3& arOrientation)
{
    unsigned short usRing = ausNumSlices + 1;
    NiPoint3 center = (arStartPos + arEndPos) * 0.5f;
    unsigned short usStartVert = arVerts.size;
    float fStep = DAT_14384e8a0 / ausNumSlices;
    float fHalfHeight = afHeight * 0.5f;
    unsigned short usPrevRing;
    if (arVerts.size == 0) {
        usPrevRing = 0;
        for (unsigned short i = 0; i < ausNumSlices; ++i) {
            float fAngle = i * fStep;
            float fX = sinf(fAngle) * afRadius;
            float fY = cosf(fAngle) * afRadius;
            arVerts.Add(NiPoint3(fX, fY, fHalfHeight));
        }
        arVerts.AddLast(arVerts[0]);
    } else {
        usPrevRing = usStartVert - usRing;
        usRing = usStartVert;
    }
    NiPoint3 endVert;
    for (unsigned short i = 0; i < ausNumSlices; ++i) {
        float fAngle = i * fStep;
        float fX = sinf(fAngle) * afRadius;
        float fY = cosf(fAngle) * afRadius;
        arVerts.Add(NiPoint3(fX, fY, -fHalfHeight));
        if (i == 0) {
            endVert.x = fX;
            endVert.y = fY;
            endVert.z = -fHalfHeight;
        }
    }
    arVerts.AddLast(endVert);
    for (unsigned short i = 0; i < ausNumSlices; ++i) {
        unsigned short usTop = usRing + i;
        unsigned short usBottom = usPrevRing + i;
        arTriIndices.Add(usTop);
        arTriIndices.Add(usBottom);
        arTriIndices.Add(usTop + 1);
        arTriIndices.Add(usBottom + 1);
        arTriIndices.Add(usTop + 1);
        arTriIndices.Add(usBottom);
    }
    if (&arOrientation != &DAT_143848810) {
        for (unsigned short i = usStartVert; i < arVerts.size; ++i)
            arVerts[i] = arVerts[i] * arOrientation;
    }
    for (unsigned short i = usStartVert; i < arVerts.size; ++i) {
        arVerts[i] += center;
        NiPoint3 normal = arVerts[i];
        if (i > ausNumSlices)
            normal -= arEndPos;
        else
            normal -= arStartPos;
        normal.Unitize();
        arNorms.Add(normal);
    }
}

}
}
}   // namespace f4m_141cdbdd0
