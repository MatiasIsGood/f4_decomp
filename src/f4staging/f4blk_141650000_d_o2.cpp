// src/f4staging/f4blk_141650000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x14165d000
namespace f4m_14165d000 {
struct Object;

struct Object
{
    unsigned short m0; // +0x0
};


Object* FUN_14165d000(Object* apArg1)
{
    apArg1->m0 = 0x7fff;
    return apArg1;
}
}   // namespace f4m_14165d000

// @f4 0x14165d010
namespace f4m_14165d010 {
struct hknpShapeInstanceIdDiscriminant;

// A handle into a free-list array: an index with a discriminant that tells handles of different
// arrays apart.
template <class T, T Value, class D>
struct hkHandle;

struct hknpShapeInstance;

// A free list of shape instances; the index of the first free entry is -1 when none is left.
template <class T, class Handle, int N, class T2>
class hkFreeListArray
{
public:
    unsigned int isFull() const;

private:
    uint8_t Storage[0x10];          // the element storage; not touched here
    int     m_firstFree;            // 0x10
};

template <class T, class Handle, int N, class T2>
unsigned int hkFreeListArray<T, Handle, N, T2>::isFull() const
{
    return m_firstFree == -1;
}

template class hkFreeListArray<hknpShapeInstance,
                               hkHandle<short, 32767, hknpShapeInstanceIdDiscriminant>,
                               8,
                               hknpShapeInstance>;

// src: PC_PDB_2019 0x14165d010
}   // namespace f4m_14165d010

// @f4 0x14165d020
#pragma push_macro("HK_FORCE_INLINE")
namespace f4m_14165d020 {
#define HK_FORCE_INLINE __forceinline

// src: PC_PDB_2019 0x14165d020
// hkFreeListArray<hknpShapeInstance, ...>::release: destroys the instance in the slot, resets it to a default
// instance, marks it empty and links it into the free list.

// src: Havok (hkVector4f)
struct hkVector4f
{
    __m128 m_quad;
};

// src: Havok (hkTransformf)
struct hkTransformf
{
    hkVector4f m_rotation[3];     // 00
    hkVector4f m_translation;     // 30
};

extern __m128 DAT_143828620;   // (1, 0, 0, 0)
extern __m128 DAT_143828630;   // (0, 1, 0, 0)
extern __m128 DAT_143828640;   // (0, 0, 1, 0)
extern __m128 DAT_143828650;   // (0, 0, 0, 1)
extern __m128 DAT_143828480;   // (1, 1, 1, 1)

// hkString::memSet (src: Havok; the address is bound under another name)
void FUN_1416550c0(void* dst, int c, int n) throw();

// src: Havok (hkReferencedObject, reduced: 16-bit reference count in the low half of the word at +8, memory size
// and flags in the high half; a size of 0 marks an object that is never freed)
class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void Unk01();
    virtual void Unk02();
    virtual void deleteThisReferencedObject() const;   // slot 3

    HK_FORCE_INLINE void removeReference() const
    {
        if (m_memSizeAndFlags != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_countAndSize;
                newValue = ((oldValue - 1) ^ oldValue) & 0xffff ^ oldValue;
            } while (_InterlockedCompareExchange(&m_countAndSize, newValue, oldValue) != oldValue);
            if ((short)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    union
    {
        mutable volatile long m_countAndSize;   // 08
        struct
        {
            short m_referenceCount;             // 08
            unsigned short m_memSizeAndFlags;   // 0a
        };
    };
};

// src: Havok (hkRefPtr<T>)
template <class T>
class hkRefPtr
{
public:
    HK_FORCE_INLINE ~hkRefPtr()
    {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }

    T* m_pntr;
};

class hknpShape : public hkReferencedObject
{
};

// src: Havok (hkHandle)
template <typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkHandle
{
    TYPE value() const { return m_value; }

    TYPE m_value;
};

struct hknpShapeInstanceIdDiscriminant
{
};

typedef hkHandle<short, 32767, hknpShapeInstanceIdDiscriminant> hknpShapeInstanceId;

// src: Havok (hknpShapeInstance, reduced)
struct hknpShapeInstance
{
    HK_FORCE_INLINE hknpShapeInstance()
    {
        _mm_storeu_ps((float*)&m_transform.m_rotation[0], DAT_143828620);
        _mm_storeu_ps((float*)&m_transform.m_rotation[1], DAT_143828630);
        _mm_storeu_ps((float*)&m_transform.m_rotation[2], DAT_143828640);
        _mm_storeu_ps((float*)&m_transform.m_translation, DAT_143828650);
        _mm_storeu_ps((float*)&m_scale, DAT_143828480);
        m_shape.m_pntr = 0;
        m_shapeTag = -1;
        m_transform.m_rotation[0].m_quad.m128_i32[3] = 0x3f000040;
        FUN_1416550c0(m_padding, 0, sizeof(m_padding));
    }

    static void* operator new(size_t, void* p) { return p; }
    static void operator delete(void*, void*) {}

    static HK_FORCE_INLINE void setEmpty(hknpShapeInstance& element, unsigned int next)
    {
        new (&element) hknpShapeInstance();
        element.m_padding[4] = 0xff;
        *(unsigned int*)element.m_padding = next;
    }

    hkTransformf m_transform;               // 00
    hkVector4f m_scale;                         // 40
    hkRefPtr<const hknpShape> m_shape;      // 50
    int m_shapeTag;                         // 58
    unsigned char m_padding[30];            // 5c
};

// src: Havok (hkFreeListArrayElement<T>)
template <typename T>
struct hkFreeListArrayElement
{
    T m_element;
};

// src: Havok (hkArray<T>, reduced)
template <typename T>
struct hkArray
{
    T& operator[](int i) { return m_data[i]; }

    T* m_data;                 // 00
    int m_size;                // 08
    int m_capacityAndFlags;    // 0c
};

// src: Havok (hkFreeListArray)
template <typename T, typename INDEX, int GROWTH, typename OPS>
struct hkFreeListArray
{
    void release(INDEX index);

    hkArray<hkFreeListArrayElement<T> > m_elements;    // 00
    int m_firstFree;                                    // 10
};

template <typename T, typename INDEX, int GROWTH, typename OPS>
void hkFreeListArray<T, INDEX, GROWTH, OPS>::release(INDEX index)
{
    T& element = m_elements[index.value()].m_element;
    element.~T();
    OPS::setEmpty(element, m_firstFree);
    m_firstFree = index.value();
}

template struct hkFreeListArray<hknpShapeInstance, hknpShapeInstanceId, 8, hknpShapeInstance>;
}   // namespace f4m_14165d020
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x14165d110
namespace f4m_14165d110 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    __m128 m10; // +0x10
    __m128 m20; // +0x20
    __m128 m30; // +0x30
    float m40; // +0x40
    uint8_t pad44[0x4];
    int m48; // +0x48
    unsigned short m4c; // +0x4c
    uint8_t pad4e[0x2];
    int m50; // +0x50
    int m54; // +0x54
    void* m58; // +0x58
    int m60; // +0x60
    unsigned short m64; // +0x64
    uint8_t pad66[0x2];
    int m68; // +0x68
    int m6c; // +0x6c
    void* m70; // +0x70
    int m78; // +0x78
    int m7c; // +0x7c
    unsigned char m80; // +0x80
};

struct Object2
{
    __m128 m0; // +0x0
    __m128 m10; // +0x10
    float m20; // +0x20
    uint8_t pad24[0x4];
    int m28; // +0x28
    unsigned short m2c; // +0x2c
    uint8_t pad2e[0x2];
    int m30; // +0x30
    int m34; // +0x34
    void* m38; // +0x38
    int m40; // +0x40
    unsigned short m44; // +0x44
    uint8_t pad46[0x2];
    int m48; // +0x48
    int m4c; // +0x4c
    void* m50; // +0x50
    int m58; // +0x58
    int m5c; // +0x5c
};



void FUN_14165d110(Object* apArg1, Object2* apArg2)
{
    if (apArg1->m40 > apArg2->m20)
    {
        apArg1->m20 = apArg2->m0;
        apArg1->m30 = apArg2->m10;
        (*(int*)&apArg1->m40) = (*(int*)&apArg2->m20);
        apArg1->m48 = apArg2->m28;
        apArg1->m4c = apArg2->m2c;
        apArg1->m50 = apArg2->m30;
        apArg1->m54 = apArg2->m34;
        apArg1->m58 = apArg2->m38;
        apArg1->m60 = apArg2->m40;
        apArg1->m64 = apArg2->m44;
        apArg1->m68 = apArg2->m48;
        apArg1->m6c = apArg2->m4c;
        apArg1->m70 = apArg2->m50;
        apArg1->m78 = apArg2->m58;
        apArg1->m7c = apArg2->m5c;
        (&apArg1->m80)[0] = 1;
        apArg1->m10 = _mm_setzero_ps();
    }
}
}   // namespace f4m_14165d110

// @f4 0x14165d190
namespace f4m_14165d190 {
// One Newton-Raphson step refining an approximate reciprocal of four floats.
__m128 FUN_14165d190(const __m128* values)
{
    const __m128 estimate = _mm_rcp_ps(*values);
    const __m128 product = _mm_mul_ps(*values, estimate);
    return _mm_mul_ps(_mm_sub_ps(_mm_set1_ps(2.0f), product), estimate);
}
}   // namespace f4m_14165d190

// @f4 0x14165d1b0
namespace f4m_14165d1b0 {
extern __m128 DAT_142db9ea0;
extern __m128 DAT_142db9eb0;

__m128 FUN_14165d1b0(const __m128& r)
{
    __m128 e = _mm_rsqrt_ps(r);
    __m128 he = _mm_mul_ps(r, e);
    he = _mm_mul_ps(he, e);
    __m128 ree = _mm_sub_ps(DAT_142db9ea0, he);
    __m128 scaledE = _mm_mul_ps(DAT_142db9eb0, e);
    return _mm_mul_ps(ree, scaledE);
}
}   // namespace f4m_14165d1b0

// @f4 0x14165d1e0
namespace f4m_14165d1e0 {
// Quad of four floats the engine's math helpers work on.
typedef __m128 hkQuad;

namespace hkMath
{
hkQuad quadFabs(const hkQuad& q);
}

// src: PC_PDB_2019 0x14165d1e0
hkQuad hkMath::quadFabs(const hkQuad& q)
{
    __m128i i = _mm_castps_si128(q);
    i = _mm_slli_epi32(i, 1);
    i = _mm_srli_epi32(i, 1);
    return _mm_castsi128_ps(i);
}
}   // namespace f4m_14165d1e0

// @f4 0x14165d200
namespace f4m_14165d200 {
int FUN_14165d200(int apArg1, int apArg2)
{
    return (apArg1 > apArg2 ? apArg1 : apArg2);
}
}   // namespace f4m_14165d200

// @f4 0x14165d210
namespace f4m_14165d210 {
__m128* FUN_14165d210(__m128* out, const __m128* points)
{
    __m128 diff = _mm_sub_ps(points[1], points[0]);
    __m128 squared = _mm_mul_ps(_mm_shuffle_ps(diff, diff, 0xc9), diff);

    __m128 y = _mm_shuffle_ps(squared, squared, 0x55);
    __m128 x = _mm_shuffle_ps(squared, squared, 0);
    __m128 z = _mm_shuffle_ps(squared, squared, 0xaa);

    __m128 sum = _mm_add_ps(y, x);
    sum = _mm_add_ps(sum, z);

    *out = sum;
    return out;
}
}   // namespace f4m_14165d210

// @f4 0x14165dd70
namespace f4m_14165dd70 {
struct Manager_14165dd70
{
    uint8_t unk00[0x68];
    void* child;
};

struct Child_14165dd70
{
    uint8_t unk00[0x58];
    void* state;
};

extern "C" void FUN_141696e10(void* first, void* second);
void FUN_14165bf20(void* state, uint8_t mode);

void FUN_14165dd70(Manager_14165dd70* manager)
{
    Child_14165dd70* child = (Child_14165dd70*)manager->child;
    FUN_141696e10((uint8_t*)child + 0x48, (uint8_t*)child->state + 0x38);
    Child_14165dd70* again = (Child_14165dd70*)manager->child;
    return FUN_14165bf20((uint8_t*)again->state + 0x48, 3);
}
}   // namespace f4m_14165dd70

// @f4 0x14165ddb0
namespace f4m_14165ddb0 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

struct hknpShapeSignals
{
    uint8_t unknown000[0x48];
};

struct hknpShapeSignalsHolder
{
    uint8_t unknown000[0x48];
    hknpShapeSignals unknown048;
};

struct hknpExternMeshShapeData
{
    uint8_t unknown000[0x58];
    hknpShapeSignalsHolder* unknown058;
};

struct hknpExternMeshShape
{
    uint8_t unknown000[0x68];
    hknpExternMeshShapeData* unknown068;
};

hknpShapeSignals* FUN_14165ddb0(hknpExternMeshShape* object)
{
    hknpExternMeshShapeData* data = object->unknown068;
    hknpShapeSignalsHolder* holder = data->unknown058;
    if (holder != NULL)
        return &holder->unknown048;
    return NULL;
}
}   // namespace f4m_14165ddb0

// @f4 0x14165ddd0
namespace f4m_14165ddd0 {
extern const unsigned DAT_142dbe8c0[];
struct hknpShapeKeyMask : hkBaseObject {
  virtual void setShapeKeyEnabled(unsigned, bool);
  virtual bool commitChanges();
  virtual bool isShapeKeyEnabled(unsigned) const;
};
struct hknpShapeKeyPath {
  unsigned m_key;
  int m_size;
  unsigned appended(unsigned key, unsigned char bits) const {
    return (m_key & DAT_142dbe8c0[m_size]) |
           (((key + 1) << (hkUlong(32) - (m_size + bits))) - 1);
  }
};
class __declspec(align(16)) hknpShape : public hkReferencedObject {
public:
  unsigned short m_flags;
  unsigned char m_numShapeKeyBits, m_dispatchType;
  float m_convexRadius;
  hkUint64 m_userData;
  class hkRefCountedProperties *m_properties;
  struct GetShapeKeysConfig {
    hknpShapeKeyPath m_parentShapeKeyPath;
    const hknpShapeKeyMask *m_mask;
    int m_levelOfDetail;
  };
};
class hknpCompositeShape : public hknpShape {
  char m_edgeWeldingMap[40];
  unsigned m_shapeTagCodecInfo;
};
class hknpExternMeshShapeGeometry : public hkReferencedObject {
public:
  virtual int getNumTriangles() const = 0;
};
namespace hkcdStaticTree {
struct Codec3Axis6 {
  hkUint8 m_xyz[3];
  hkUint8 m_hiData;
  hkUint16 m_loData;
  bool isInternal() const { return (m_hiData & 0x80) != 0; }
  unsigned getData() const { return (m_hiData << 16) | m_loData; }
};
struct DefaultTreeStorage6 {
  hkArray<Codec3Axis6> m_nodes;
  hkAabb m_domain;
  int getNextLeafIndex(int node) const {
    for (int i = node + 1; i < m_nodes.getSize(); ++i)
      if (!m_nodes[i].isInternal())
        return i;
    return -1;
  }
  int findLeaf(unsigned key) const {
    int i = 0;
    for (; i < m_nodes.getSize(); ++i)
      if (!m_nodes[i].isInternal() && m_nodes[i].getData() == key)
        break;
    return i;
  }
};
} // namespace hkcdStaticTree
struct hkcdSimdTree : hkBaseObject {
  struct Node;
  hkArray<Node> m_nodes;
};
struct hknpExternMeshShapeData : hkReferencedObject {
  hkcdStaticTree::DefaultTreeStorage6 m_aabbTree;
  hkcdSimdTree m_simdTree;
  struct hknpExternMeshShapeBuildContext *m_buildContext;
};
class hknpExternMeshShape : public hknpCompositeShape {
  const hknpExternMeshShapeGeometry *m_geometry;
  const hknpExternMeshShapeData *m_boundingVolumeData;

public:
  virtual int getShapeKeys(unsigned *, int, unsigned,
                           const GetShapeKeysConfig &) const;
};

// src: PC_PDB_2019 0x14165ddd0
int hknpExternMeshShape::getShapeKeys(unsigned *shapeKeysOut, int capacity,
                                      unsigned previousKey,
                                      const GetShapeKeysConfig &config) const {
  const hknpExternMeshShapeData *data = m_boundingVolumeData;
  if (data->m_buildContext) {
    const int numTriangles = m_geometry->getNumTriangles();
    if (!numTriangles)
      return 0;
    int numKeys = 0;
    int currentTriangle;
    if (previousKey != ~0u)
      currentTriangle = (previousKey >> (hkUlong(32) - m_numShapeKeyBits)) + 1;
    else
      currentTriangle = 0;
    for (; currentTriangle < numTriangles && numKeys < capacity;
         ++currentTriangle) {
      if (!config.m_mask || config.m_mask->isShapeKeyEnabled(
                                ((unsigned(currentTriangle) + 1)
                                 << (hkUlong(32) - m_numShapeKeyBits)) -
                                1))
        shapeKeysOut[numKeys++] = config.m_parentShapeKeyPath.appended(
            currentTriangle, m_numShapeKeyBits);
    }
    return numKeys;
  }
  int numKeysInBuffer = 0;
  const hkcdStaticTree::DefaultTreeStorage6 &tree = data->m_aabbTree;
  int leafNodeIndex;
  if (previousKey == ~0u)
    leafNodeIndex = tree.getNextLeafIndex(-1);
  else {
    const unsigned previousLeafNodeKey =
        previousKey >> (hkUlong(32) - m_numShapeKeyBits);
    leafNodeIndex = tree.getNextLeafIndex(tree.findLeaf(previousLeafNodeKey));
  }
  while (leafNodeIndex >= 0) {
    const unsigned leafNodeKey = tree.m_nodes[leafNodeIndex].getData();
    if (!config.m_mask ||
        config.m_mask->isShapeKeyEnabled(
            ((leafNodeKey + 1) << (hkUlong(32) - m_numShapeKeyBits)) - 1)) {
      *shapeKeysOut =
          config.m_parentShapeKeyPath.appended(leafNodeKey, m_numShapeKeyBits);
      if (++numKeysInBuffer == capacity)
        return capacity;
      ++shapeKeysOut;
    }
    leafNodeIndex = tree.getNextLeafIndex(leafNodeIndex);
  }
  return numKeysInBuffer;
}
}   // namespace f4m_14165ddd0
