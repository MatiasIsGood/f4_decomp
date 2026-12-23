// src/f4staging/f4blk_141650000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x141657790
namespace f4m_141657790 {
// addr: 0x1416dd8e0
// src: reasoned from disassembly

class Allocator_1416dd8e0 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern Allocator_1416dd8e0 DAT_14382a4d0;

struct ByteBuffer_1416dd8e0 {
    void* data;
    uint32_t field08;
    int32_t count;
};

void FUN_141657790(ByteBuffer_1416dd8e0* buffer)
{
    int32_t count = buffer->count;
    buffer->field08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff);
        Allocator_1416dd8e0* allocator = &DAT_14382a4d0;
        allocator->unk20(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_141657790

// @f4 0x1416577f0
namespace f4m_1416577f0 {
struct hkReferencedObject {
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };
};

struct hkRefPtr_1416577f0 {
    hkReferencedObject* m_pntr;
    ~hkRefPtr_1416577f0();
};

hkRefPtr_1416577f0::~hkRefPtr_1416577f0() {
    hkReferencedObject* ptr = m_pntr;
    if (ptr && ptr->m_memSizeAndFlags != 0) {
        long oldVal;
        long newVal;
        do {
            oldVal = ptr->m_memSizeAndRefCount;
            newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
        } while (_InterlockedCompareExchange(&ptr->m_memSizeAndRefCount, newVal, oldVal) != oldVal);
        if ((uint16_t)newVal == 0) {
            ptr->deleteObj();
        }
    }
    m_pntr = nullptr;
}
}   // namespace f4m_1416577f0

// @f4 0x141657850
namespace f4m_141657850 {
struct hkReferencedObject {
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };
};

struct hkRefPtr_141657850 {
    hkReferencedObject* m_pntr;
    ~hkRefPtr_141657850();
};

hkRefPtr_141657850::~hkRefPtr_141657850() {
    hkReferencedObject* ptr = m_pntr;
    if (ptr && ptr->m_memSizeAndFlags != 0) {
        long oldVal;
        long newVal;
        do {
            oldVal = ptr->m_memSizeAndRefCount;
            newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
        } while (_InterlockedCompareExchange(&ptr->m_memSizeAndRefCount, newVal, oldVal) != oldVal);
        if ((uint16_t)newVal == 0) {
            ptr->deleteObj();
        }
    }
    m_pntr = nullptr;
}
}   // namespace f4m_141657850

// @f4 0x1416578c0
namespace f4m_1416578c0 {
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();

    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };

    void addReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal + 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        }
    }

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                const_cast<hkReferencedObject*>(this)->deleteObj();
            }
        }
    }
};

class Obj_1416578c0 : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void operator=(T* e);
};

// src: PC_PDB_2019 0x1416578c0
template <>
void hkRefPtr<Obj_1416578c0>::operator=(Obj_1416578c0* e) {
    if (e) {
        e->addReference();
    }
    if (m_pntr) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace f4m_1416578c0

// @f4 0x1416579a0
namespace f4m_1416579a0 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem_1416579a0 {
    uint8_t unk00[1];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    void _setSize(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x1416579a0
template <>
void hkArrayBase<Elem_1416579a0>::_setSize(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem_1416579a0)));
    }
    m_size = n;
}
}   // namespace f4m_1416579a0

// @f4 0x141657a30
namespace f4m_141657a30 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern uint64_t FUN_141655e10(void);

void FUN_141657a30(uint64_t argument1,uint64_t argument2,uint64_t argument3,uint64_t argument4,uint32_t * argument5)
{
  uint32_t value1;
  int64_t value2;

  value1 = (uint32_t)FUN_141655e10();
  *argument5 = value1;
  value2 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
                     ((Callback2V)(*(uint64_t *)(**(int64_t **)(value2 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value2 + 0x58)), (uint64_t)(*argument5));
  return;
}
}   // namespace f4m_141657a30

// @f4 0x141657b00
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141657b00 {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hknpConvexPolytopeShape
{
    struct Face
    {
        unsigned short m_firstIndex;
        unsigned char m_numIndices;
        unsigned char m_minHalfAngle;
    };
};

namespace hknpConvexPolytopeShapeUtils
{
    int findBestFaceFromSingleVertex(
        const hknpConvexPolytopeShape::Face* faceInfo,
        int numFaces,
        const unsigned char* indices,
        const hkVector4f* vertices,
        const hkVector4f* planes,
        int vertIndex,
        const hkVector4f& normal,
        int fallbackFaceId);
}

// src: PC_PDB_2019 0x141657b00
int hknpConvexPolytopeShapeUtils::findBestFaceFromSingleVertex(
    const hknpConvexPolytopeShape::Face* faceInfo,
    int numFaces,
    const unsigned char* indices,
    const hkVector4f* vertices,
    const hkVector4f* planes,
    int vertIndex,
    const hkVector4f& normal,
    int fallbackFaceId)
{
    hkSimdFloat32 bestFaceDot = hkSimdFloat32::getConstant<HK_QUADREAL_0>();
    hkSimdFloat32 bestEdgeDot = hkSimdFloat32::getConstant<HK_QUADREAL_1>();
    int bestFaceId = fallbackFaceId;

    for (int i = 0; i < numFaces; ++i)
    {
        const int numIndices = faceInfo[i].m_numIndices;
        int prevIdx = numIndices - 1;
        for (int j = 0; j < numIndices; prevIdx = j++)
        {
            hkVector4f edge;
            if (indices[prevIdx] == vertIndex)
            {
                edge.setSub(vertices[indices[prevIdx]], vertices[indices[j]]);
            }
            else if (indices[j] == vertIndex)
            {
                edge.setSub(vertices[indices[j]], vertices[indices[prevIdx]]);
            }
            else
            {
                continue;
            }

            edge.normalize<3, HK_ACC_FULL, HK_SQRT_SET_ZERO>();
            hkSimdFloat32 edgeDot = edge.dot<3>(normal);

            if (edgeDot.isEqual(bestEdgeDot))
            {
                hkSimdFloat32 faceDot = normal.dot<3>(planes[i]);
                if (faceDot.isGreater(bestFaceDot))
                {
                    bestFaceDot = faceDot;
                    bestFaceId = i;
                }
            }
            else if (edgeDot.isLess(bestEdgeDot))
            {
                bestEdgeDot = edgeDot;
                bestFaceDot = normal.dot<3>(planes[i]);
                bestFaceId = i;
            }
        }
        indices += numIndices;
    }

    return bestFaceId;
}
}   // namespace f4m_141657b00
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141657cd0
namespace f4m_141657cd0 {
class hknpConvexPolytopeShape
{
public:
    struct Face {
        hkUint16 m_firstIndex;
        hkUint8 m_numIndices;
        hkUint8 m_minHalfAngle;
    };
};

namespace hknpConvexPolytopeShapeUtils
{
// src: PC_PDB_2019 0x141657cd0
int findBestFaceFromTwoVertices(const hknpConvexPolytopeShape::Face* faces, int numFaces,
                                const hkUint8* indices, const hkVector4f* vertices, const hkVector4f* planes,
                                int vertexA, int vertexB, const hkVector4f& direction, int fallbackFace)
{
    int matchingFaces[2];
    int numMatchingFaces = 0;
    for (int faceIndex = 0; faceIndex < numFaces; ++faceIndex) {
        bool containsA = false;
        bool containsB = false;
        for (int i = 0; i < faces[faceIndex].m_numIndices; ++i) {
            const int vertex = *indices;
            if (vertex == vertexA) {
                containsA = true;
            }
            if (vertex == vertexB) {
                containsB = true;
            }
            ++indices;
        }
        if (containsA && containsB) {
            matchingFaces[numMatchingFaces++] = faceIndex;
            if (numMatchingFaces == 2) {
                break;
            }
        }
    }

    if (numMatchingFaces == 0) {
        return fallbackFace;
    }
    if (numMatchingFaces == 2 && planes[matchingFaces[1]].dot<3>(direction) > planes[matchingFaces[0]].dot<3>(direction)) {
        return matchingFaces[1];
    }
    return matchingFaces[0];
}
} // namespace hknpConvexPolytopeShapeUtils
}   // namespace f4m_141657cd0
