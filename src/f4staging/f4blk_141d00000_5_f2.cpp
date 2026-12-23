// src/f4staging/f4blk_141d00000_5_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <math.h>
#include <new>

// @f4 0x141d05210
namespace f4m_141d05210 {
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3() {}
    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
    NiPoint3 &operator=(const NiPoint3 &p) {
        x = p.x;
        y = p.y;
        z = p.z;
        return *this;
    }
    NiPoint3 operator+(const NiPoint3 &p) const { return NiPoint3(x + p.x, y + p.y, z + p.z); }
    NiPoint3 operator*(float f) const { return NiPoint3(x * f, y * f, z * f); }
    NiPoint3 &operator*=(float f) {
        x *= f;
        y *= f;
        z *= f;
        return *this;
    }
    float Length() const { return sqrtf(x * x + y * y + z * z); }
    float Unitize() {
        float fLength = Length();
        if (fLength > 1e-6f) {
            float fRecip = 1.0f / fLength;
            x *= fRecip;
            y *= fRecip;
            z *= fRecip;
        } else {
            x = 0.0f;
            y = 0.0f;
            z = 0.0f;
            fLength = 0.0f;
        }
        return fLength;
    }
};

extern const void *DAT_142c49db8[], *DAT_142c496c8[];
extern bool FUN_141b10f40(BSTArrayBase *self, void *arFunctor, unsigned int auiAllocSize, unsigned int auiNewAllocSize,
                          unsigned int auiElemSize);

template <class T> class BSScrapArray : public BSScrapArrayAllocator {
    BSTArrayBase elements;
    struct Functor {
        const void **vtable;
        BSScrapArrayAllocator *allocator;
    };

public:
    unsigned size() const { return elements.size; }
    T &operator[](unsigned i) { return static_cast<T *>(data)[i]; }
    T *begin() {
        T *p = 0;
        if (elements.size)
            p = static_cast<T *>(data);
        return p;
    }
    T *end() {
        if (!elements.size)
            return 0;
        return static_cast<T *>(data) + elements.size;
    }
    void reserve(unsigned count) {
        Functor f = {DAT_142c49db8, this};
        FUN_141b10f40(&elements, &f, capacity, count, sizeof(T));
    }
    void setSize(unsigned count) {
        if (elements.size != count && count > capacity) {
            bool resized;
            if (capacity == 0)
                resized = Allocate(count, sizeof(T));
            else
                resized = Reallocate(count, elements.size, 0, 0, sizeof(T));
            if (!resized)
                return;
        }
        elements.size = count;
    }
    template <class U> unsigned append(U value, bool checkIndex) {
        Functor f = {DAT_142c49db8, this};
        unsigned index = elements.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(f), capacity,
                                                   sizeof(T));
        f.vtable = DAT_142c496c8;
        if (!checkIndex || index != ~0u)
            new (static_cast<T *>(data) + index) T(static_cast<T>(value));
        return index;
    }
};

class BSShapeConstructor {
public:
    virtual ~BSShapeConstructor();
};

class BSSphereConstructor : public BSShapeConstructor {
public:
    void CreateVertexArray(BSScrapArray<NiPoint3> &arVertexArray);
    float fRadius;
    unsigned int uiIterations;
};

// src: PC_PDB_2019 0x141d05210
void BSSphereConstructor::CreateVertexArray(BSScrapArray<NiPoint3> &arVertexArray)
{
    const float f = 1.0f / sqrtf(2.0f);
    const float nf = -f;
    unsigned iterations = uiIterations;
    if (!iterations) {
        if (fRadius >= 64.0f)
            iterations = 3;
        else
            iterations = fRadius >= 4.0f ? 2 : 1;
    }
    arVertexArray.reserve(24 << (2 * iterations));
    arVertexArray.setSize(24);
    arVertexArray[0] = NiPoint3(0.0f, 0.0f, 1.0f);
    arVertexArray[1] = NiPoint3(f, nf, 0.0f);
    arVertexArray[2] = NiPoint3(f, f, 0.0f);
    arVertexArray[3] = NiPoint3(0.0f, 0.0f, 1.0f);
    arVertexArray[4] = NiPoint3(f, f, 0.0f);
    arVertexArray[5] = NiPoint3(nf, f, 0.0f);
    arVertexArray[6] = NiPoint3(0.0f, 0.0f, 1.0f);
    arVertexArray[7] = NiPoint3(nf, f, 0.0f);
    arVertexArray[8] = NiPoint3(nf, nf, 0.0f);
    arVertexArray[9] = NiPoint3(0.0f, 0.0f, 1.0f);
    arVertexArray[10] = NiPoint3(nf, nf, 0.0f);
    arVertexArray[11] = NiPoint3(f, nf, 0.0f);
    arVertexArray[12] = NiPoint3(0.0f, 0.0f, -1.0f);
    arVertexArray[13] = NiPoint3(f, f, 0.0f);
    arVertexArray[14] = NiPoint3(f, nf, 0.0f);
    arVertexArray[15] = NiPoint3(0.0f, 0.0f, -1.0f);
    arVertexArray[16] = NiPoint3(nf, f, 0.0f);
    arVertexArray[17] = NiPoint3(f, f, 0.0f);
    arVertexArray[18] = NiPoint3(0.0f, 0.0f, -1.0f);
    arVertexArray[19] = NiPoint3(nf, nf, 0.0f);
    arVertexArray[20] = NiPoint3(nf, f, 0.0f);
    arVertexArray[21] = NiPoint3(0.0f, 0.0f, -1.0f);
    arVertexArray[22] = NiPoint3(f, nf, 0.0f);
    arVertexArray[23] = NiPoint3(nf, nf, 0.0f);
    for (unsigned i = 0; i < iterations; ++i) {
        const unsigned count = arVertexArray.size();
        for (unsigned j = 0; j < count; j += 3) {
            NiPoint3 v0 = arVertexArray[j];
            NiPoint3 v1 = arVertexArray[j + 1];
            NiPoint3 v2 = arVertexArray[j + 2];
            NiPoint3 m01 = (v0 + v1) * 0.5f;
            NiPoint3 m12 = (v1 + v2) * 0.5f;
            NiPoint3 m20 = (v2 + v0) * 0.5f;
            m01.Unitize();
            m12.Unitize();
            m20.Unitize();
            arVertexArray.append(v0, true);
            arVertexArray.append(m01, true);
            arVertexArray.append(m20, true);
            arVertexArray.append(m01, true);
            arVertexArray.append(v1, true);
            arVertexArray.append(m12, true);
            arVertexArray.append(m12, true);
            arVertexArray.append(v2, true);
            arVertexArray.append(m20, true);
            arVertexArray[j] = m01;
            arVertexArray[j + 1] = m12;
            arVertexArray[j + 2] = m20;
        }
    }
    for (NiPoint3 *p = arVertexArray.begin(), *e = arVertexArray.end(); p != e; ++p)
        *p *= fRadius;
}
}   // namespace f4m_141d05210

// @f4 0x141d05bf0
namespace f4m_141d05bf0 {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
};
class NiColorA;
extern const void *DAT_142c49db8[], *DAT_142c496c8[];
extern bool FUN_141b10f40(BSTArrayBase *, void *, unsigned, unsigned, unsigned);
template <class T> class BSScrapArray : public BSScrapArrayAllocator {
  BSTArrayBase elements;
  struct Functor {
    const void **vtable;
    BSScrapArrayAllocator *allocator;
  };

public:
  void reserve(unsigned count) {
    Functor f = {DAT_142c49db8, this};
    FUN_141b10f40(&elements, &f, capacity, count, sizeof(T));
  }
  template <class U> unsigned append(U value, bool checkIndex) {
    Functor f = {DAT_142c49db8, this};
    unsigned index = elements.AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(f), capacity,
        sizeof(T));
    f.vtable = DAT_142c496c8;
    if (!checkIndex || index != ~0u)
      new (static_cast<T *>(data) + index) T(static_cast<T>(value));
    return index;
  }
};
extern const float DAT_14384f608;
class BSCylinderConstructor {
public:
  virtual bool CreateTriangleData(BSScrapArray<NiPoint3> &,
                                  BSScrapArray<NiColorA> &,
                                  BSScrapArray<unsigned short> &);
  float fTopRadius, fBottomRadius, fHeight;
  unsigned uiSlices;
  bool bTube;
};
// src: PC_PDB_2019 0x141d05bf0
bool BSCylinderConstructor::CreateTriangleData(
    BSScrapArray<NiPoint3> &arVertexArray, BSScrapArray<NiColorA> &arColorArray,
    BSScrapArray<unsigned short> &arIndicesArray) {
  float halfHeight = 0.5f * fHeight;
  float increment = DAT_14384f608 / uiSlices;
  arVertexArray.reserve(2 * (uiSlices + 1));
  arIndicesArray.reserve(6 * (uiSlices + 1));
  for (unsigned i = 0; i < uiSlices; ++i) {
    float angle = i * increment;
    float s = sinf(angle);
    float c = cosf(angle);
    arVertexArray.append(NiPoint3(fBottomRadius * s, fBottomRadius * c, -halfHeight), true);
    arVertexArray.append(NiPoint3(fTopRadius * s, fTopRadius * c, halfHeight), true);
  }
  unsigned bottomCenter = ~0u, topCenter = ~0u;
  if (fBottomRadius > 0.f && !bTube)
    bottomCenter = arVertexArray.append(NiPoint3(0, 0, -halfHeight), true);
  if (fTopRadius > 0.f && !bTube)
    topCenter = arVertexArray.append(NiPoint3(0, 0, halfHeight), true);
  for (unsigned i = 0; i < uiSlices; ++i) {
    unsigned bottom = i << 1;
    unsigned top = 2 * i + 1;
    unsigned nextBottom = 0, nextTop = 1;
    if (i < uiSlices - 1) {
      nextBottom = bottom + 2;
      nextTop = top + 2;
    }
    arIndicesArray.append(bottom, false);
    arIndicesArray.append(top, false);
    arIndicesArray.append(nextBottom, false);
    arIndicesArray.append(nextTop, false);
    arIndicesArray.append(nextBottom, false);
    arIndicesArray.append(top, false);
    if (bottomCenter != ~0u) {
      arIndicesArray.append(nextBottom, false);
      arIndicesArray.append(bottomCenter, false);
      arIndicesArray.append(bottom, false);
    }
    if (topCenter != ~0u) {
      arIndicesArray.append(top, false);
      arIndicesArray.append(topCenter, false);
      arIndicesArray.append(nextTop, false);
    }
  }
  return true;
}
}   // namespace f4m_141d05bf0
