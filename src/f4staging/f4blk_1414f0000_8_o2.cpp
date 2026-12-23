// src/f4staging/f4blk_1414f0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <windows.h>

// @f4 0x1414f88c0
namespace f4m_1414f88c0 {
class hknpHeightFieldShape {
public:
  char shapeHeader[96];
  struct Bounds {
    hkVector4f m_min, m_max;
  } m_aabb;
  hkVector4f m_floatToIntScale, m_intToFloatScale;
  int m_intSizeX, m_intSizeZ;
};

namespace {
struct StackEntry {
  hkVector4f m_min, m_max;
  int m_level, m_x, m_z, m_child;
};
namespace hknpHeightFieldShapeUtils {
__forceinline void rayCastFindStartCell(StackEntry &startOut,
                                        const hkVector4f &from,
                                        const hkVector4f &to, int sizeX,
                                        int sizeZ, float minHeight,
                                        float maxHeight) {
  int x1 = hkMath::clamp(int(from(0)), 0, sizeX - 1);
  int z1 = hkMath::clamp(int(from(2)), 0, sizeZ - 1);
  int x2 = hkMath::clamp(int(to(0)), 0, sizeX - 1);
  int z2 = hkMath::clamp(int(to(2)), 0, sizeZ - 1);
  unsigned leadingEqualBitsX = hkMath::countLeadingZeros(x1 ^ x2);
  unsigned leadingEqualBitsZ = hkMath::countLeadingZeros(z1 ^ z2);
  int level = 32 - hkMath::min2(leadingEqualBitsX, leadingEqualBitsZ);
  x1 >>= level;
  z1 >>= level;
  int gridSize = 1 << level;
  startOut.m_level = level;
  startOut.m_x = x1;
  startOut.m_z = z1;
  startOut.m_min.set(float(x1 * gridSize), minHeight, float(z1 * gridSize),
                     0.f);
  startOut.m_max.set(float((x1 + 1) * gridSize), maxHeight,
                     float((z1 + 1) * gridSize), 0.f);
}
} // namespace hknpHeightFieldShapeUtils
template <int flipX, int flipZ> class QuadTreeWalker {
  StackEntry m_stack[48];
  int m_stackSize;
  const hknpHeightFieldShape *m_shape;
  hkVector4f m_query[2];
  const hknpHeightFieldShape *m_heightField;

public:
  QuadTreeWalker(const hknpHeightFieldShape *__restrict shape,
                 const hkVector4f &posA, const hkVector4f &posB);
};
template <>
// src: PC_PDB_2019 0x1414f88c0
QuadTreeWalker<0, 1>::QuadTreeWalker(
    const hknpHeightFieldShape *__restrict shape, const hkVector4f &posA,
    const hkVector4f &posB)
    : m_heightField(shape) {
  hkVector4f lo, hi;
  m_shape = shape;
  lo.setMul(m_shape->m_aabb.m_min, shape->m_floatToIntScale);
  hi.setMul(m_shape->m_aabb.m_max, shape->m_floatToIntScale);
  hknpHeightFieldShapeUtils::rayCastFindStartCell(
      m_stack[0], posA, posB, m_shape->m_intSizeX, m_shape->m_intSizeZ,
      lo.getComponent<1>().getReal(), hi.getComponent<1>().getReal());
  m_stack[0].m_child = 0;
  m_stackSize = 1;
}
} // namespace
}   // namespace f4m_1414f88c0

// @f4 0x1414f8ea0
namespace f4m_1414f8ea0 {
struct Object_1414f8ea0
{
    void* vtable;                 
    uint8_t unk08;                
    uint8_t unk09;                
    uint16_t allocSize;           
    uint8_t unk0c[0x24];          
    uint8_t unk30[0x80];          
    uint8_t unkB0[0x40];          
};

struct Allocator_1414f8ea0
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* block, unsigned int size);
};

extern uint32_t DAT_145b02960;

void FUN_14005e9e0(void* member);
void FUN_14005e780(void* member);
void FUN_1414d8570(Object_1414f8ea0* object);

Object_1414f8ea0* FUN_1414f8ea0(Object_1414f8ea0* object, unsigned int deleteFlags)
{
    FUN_14005e9e0(&object->unkB0);
    FUN_14005e780(&object->unk30);
    FUN_1414d8570(object);
    if (deleteFlags & 1)
    {
        unsigned int size = 0xf0;
        if (object->allocSize != 0xffff)
            size = object->allocSize;
        Allocator_1414f8ea0* allocator = *(Allocator_1414f8ea0**)((uint8_t*)TlsGetValue(DAT_145b02960) + 0x58);
        allocator->unk10(object, size);
    }
    return object;
}
}   // namespace f4m_1414f8ea0

// @f4 0x1414f8f20
namespace f4m_1414f8f20 {
// addr: 0x1414f8f70
// src: reasoned name -- Havok array expand-by-one for a 16-byte element type

class hkMemoryAllocator;

// Grows the array storage when it is full.
void FUN_1414d7200(hkMemoryAllocator& allocator, void* array, int elementSize);

struct hkVector4f1414f8f70 {
    float x;
    float y;
    float z;
    float w;
};

struct hkArrayBase1414f8f70 {
    hkVector4f1414f8f70* m_data;
    int m_size;
    int m_capacityAndFlags;
};

hkVector4f1414f8f70& FUN_1414f8f20(hkArrayBase1414f8f70* array, hkMemoryAllocator& allocator)
{
    if (array->m_size == (array->m_capacityAndFlags & 0x3fffffff)) {
        FUN_1414d7200(allocator, array, sizeof(hkVector4f1414f8f70));
    }
    return array->m_data[array->m_size++];
}
}   // namespace f4m_1414f8f20

// @f4 0x1414f8f70
namespace f4m_1414f8f70 {
// addr: 0x1414f8f70
// src: reasoned name -- Havok array expand-by-one for a 16-byte element type

class hkMemoryAllocator;

// Grows the array storage when it is full.
void FUN_1414d7200(hkMemoryAllocator& allocator, void* array, int elementSize);

struct hkVector4f1414f8f70 {
    float x;
    float y;
    float z;
    float w;
};

struct hkArrayBase1414f8f70 {
    hkVector4f1414f8f70* m_data;
    int m_size;
    int m_capacityAndFlags;
};

hkVector4f1414f8f70& FUN_1414f8f70(hkArrayBase1414f8f70* array, hkMemoryAllocator& allocator)
{
    if (array->m_size == (array->m_capacityAndFlags & 0x3fffffff)) {
        FUN_1414d7200(allocator, array, sizeof(hkVector4f1414f8f70));
    }
    return array->m_data[array->m_size++];
}
}   // namespace f4m_1414f8f70

// @f4 0x1414f8fc0
namespace f4m_1414f8fc0 {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};


template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // src: PC_PDB_2019 0x1414f8fc0
    void _pushBack(hkMemoryAllocator& alloc, const T& t)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
        m_size++;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template void hkArrayBase<unsigned int>::_pushBack(hkMemoryAllocator& alloc, unsigned int const& t);
}   // namespace f4m_1414f8fc0
