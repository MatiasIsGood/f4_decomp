// src/f4staging/f4blk_1415e0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1415e9390
namespace f4m_1415e9390 {
extern uint32_t DAT_14382a4d0;

void FUN_1414d72a0(void* lock, void* array, uint32_t growBy, uint32_t frontCount, uint32_t newCapacity);

struct GrowableArray_1415e9390 {
    void* data;                       
    uint32_t size;                    
    uint32_t capacityBits;            
};

void FUN_1415e9390(GrowableArray_1415e9390* array, uint32_t count, uint32_t atFront)
{
    uint32_t newCapacity;
    if (atFront != 0) {
        newCapacity = count + array->size;
    } else {
        uint32_t needed = count - 1 + array->size;
        needed |= needed >> 16;
        needed |= needed >> 8;
        needed |= needed >> 4;
        needed |= needed >> 2;
        needed |= needed >> 1;
        newCapacity = needed + 1;
    }

    if ((int32_t)newCapacity < (int32_t)(array->capacityBits & 0x3fffffff)) {
        FUN_1414d72a0(reinterpret_cast<void**>(&DAT_14382a4d0), array, 1, 0, newCapacity);
    }
}
}   // namespace f4m_1415e9390

// @f4 0x1415e9400
namespace f4m_1415e9400 {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator DAT_14382a4d0;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};

struct hkArrayUtil
{
    static void _reduce(hkMemoryAllocator& alloc, void* array, int sizeElem, char* backup, int newCapacity);
};

template <class T, class A>
class hkArray
{
public:
    void optimizeCapacity(int numFreeElemsLeft, unsigned int shrinkExact);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

static inline int hkNextPowerOf2(unsigned int v)
{
    v |= v >> 16;
    v |= v >> 8;
    v |= v >> 4;
    v |= v >> 2;
    v |= v >> 1;
    return v + 1;
}

// src: PC_PDB_2019 0x1415e9400
template <>
void hkArray<unsigned short, hkContainerHeapAllocator>::optimizeCapacity(int numFreeElemsLeft, unsigned int shrinkExact)
{
    int newCapacity;
    if (shrinkExact)
        newCapacity = m_size + numFreeElemsLeft;
    else
        newCapacity = hkNextPowerOf2(m_size + numFreeElemsLeft - 1);
    if (newCapacity < (m_capacityAndFlags & 0x3FFFFFFF))
        hkArrayUtil::_reduce(hkContainerHeapAllocator::get(), this, sizeof(unsigned short), 0, newCapacity);
}
}   // namespace f4m_1415e9400

// @f4 0x1415e9470
namespace f4m_1415e9470 {
extern uint32_t DAT_14382a4d0;

void FUN_1414d72a0(void* lock, void* array, uint32_t itemSize, uint32_t unused, uint32_t minCount);

struct GrowableArray_1415e9470
{
    void* data;                      
    uint32_t size;                   
    uint32_t capacityBits;           
};

void FUN_1415e9470(GrowableArray_1415e9470* array, uint32_t extra, uint32_t exact)
{
    uint32_t required;
    if (exact != 0)
    {
        required = extra + array->size;
    }
    else
    {
        uint32_t v = extra - 1 + array->size;
        v |= v >> 16;
        v |= v >> 8;
        v |= v >> 4;
        v |= v >> 2;
        v |= v >> 1;
        required = v + 1;
    }

    uint32_t capacity = array->capacityBits & 0x3fffffff;
    if ((int32_t)required < (int32_t)capacity)
    {
        FUN_1414d72a0(&DAT_14382a4d0, array, 4, 0, required);
    }
}
}   // namespace f4m_1415e9470

// @f4 0x1415e94e0
namespace f4m_1415e94e0 {
extern uint32_t DAT_14382a4d0;

void FUN_1414d72a0(void* lock, void* array, uint32_t itemSize, uint32_t unused, uint32_t minCount);

struct GrowableArray_1415e94e0
{
    void* data;                      
    uint32_t size;                   
    uint32_t capacityBits;           
};

void FUN_1415e94e0(GrowableArray_1415e94e0* array, uint32_t extra, uint32_t exact)
{
    uint32_t required;
    if (exact != 0)
    {
        required = extra + array->size;
    }
    else
    {
        uint32_t v = extra - 1 + array->size;
        v |= v >> 16;
        v |= v >> 8;
        v |= v >> 4;
        v |= v >> 2;
        v |= v >> 1;
        required = v + 1;
    }

    uint32_t capacity = array->capacityBits & 0x3fffffff;
    if ((int32_t)required < (int32_t)capacity)
    {
        FUN_1414d72a0(&DAT_14382a4d0, array, 4, 0, required);
    }
}
}   // namespace f4m_1415e94e0

// @f4 0x1415e9550
namespace f4m_1415e9550 {
class hkMemoryAllocator;
extern hkMemoryAllocator DAT_14382a4d0;

struct hkContainerHeapAllocator
{
};

class hkArrayUtil
{
public:
    static void _reduce(hkMemoryAllocator& allocator, void* array, int elementSize, char* destructor, int newCapacity);
};

namespace hkcdStaticTree
{
    struct Codec3Axis5
    {
        unsigned char m_data[5];
    };
}

template <class Element>
class hkArrayBase
{
protected:
    Element* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class Element, class Allocator>
class hkArray : public hkArrayBase<Element>
{
public:
    void optimizeCapacity(int numFreeElemsLeft, unsigned int shrinkExact);
};

// src: PC_PDB_2019 0x1415e9550
template <>
void hkArray<hkcdStaticTree::Codec3Axis5, hkContainerHeapAllocator>::optimizeCapacity(int numFreeElemsLeft, unsigned int shrinkExact)
{
    int newCapacity;
    if (shrinkExact)
    {
        newCapacity = m_size + numFreeElemsLeft;
    }
    else
    {
        unsigned int n = m_size + numFreeElemsLeft - 1;
        n |= n >> 16;
        n |= n >> 8;
        n |= n >> 4;
        n |= n >> 2;
        n |= n >> 1;
        newCapacity = n + 1;
    }
    if (newCapacity < (m_capacityAndFlags & 0x3fffffff))
    {
        hkArrayUtil::_reduce(DAT_14382a4d0, this, sizeof(hkcdStaticTree::Codec3Axis5), 0, newCapacity);
    }
}
}   // namespace f4m_1415e9550

// @f4 0x1415e95c0
namespace f4m_1415e95c0 {
extern uint32_t DAT_14382a4d0;

void FUN_1414d72a0(void* lock, void* array, uint32_t itemSize, uint32_t unused, uint32_t minCount);

struct GrowableArray_1415e95c0
{
    void* data;                      
    uint32_t size;                   
    uint32_t capacityBits;           
};

void FUN_1415e95c0(GrowableArray_1415e95c0* array, uint32_t extra, uint32_t exact)
{
    uint32_t required;
    if (exact != 0)
    {
        required = extra + array->size;
    }
    else
    {
        uint32_t v = extra - 1 + array->size;
        v |= v >> 16;
        v |= v >> 8;
        v |= v >> 4;
        v |= v >> 2;
        v |= v >> 1;
        required = v + 1;
    }

    uint32_t capacity = array->capacityBits & 0x3fffffff;
    if ((int32_t)required < (int32_t)capacity)
    {
        FUN_1414d72a0(&DAT_14382a4d0, array, 4, 0, required);
    }
}
}   // namespace f4m_1415e95c0

// @f4 0x1415e9630
namespace f4m_1415e9630 {
extern uint32_t DAT_14382a4d0;

void FUN_1414d72a0(void* lock, void* owner, uint32_t itemSize, uint32_t unused, uint32_t newCapacity);

struct HashTable_1415e9630
{
    void* entries;          
    uint32_t count;         
    uint32_t capacityBits;  
};

void FUN_1415e9630(HashTable_1415e9630* table, uint32_t additional, uint32_t isExact)
{
    uint32_t newCapacity;
    if (isExact)
    {
        newCapacity = additional + table->count;
    }
    else
    {
        uint32_t v = additional - 1 + table->count;
        v |= v >> 16;
        v |= v >> 8;
        v |= v >> 4;
        v |= v >> 2;
        v |= v >> 1;
        newCapacity = v + 1;
    }

    if ((int32_t)newCapacity < (int32_t)(table->capacityBits & 0x3fffffff))
    {
        FUN_1414d72a0(&DAT_14382a4d0, table, 8, 0, newCapacity);
    }
}
}   // namespace f4m_1415e9630

// @f4 0x1415e96a0
namespace f4m_1415e96a0 {
extern uint32_t DAT_14382a4d0;

void FUN_1414d72a0(void* lock, void* array, uint32_t itemSize, uint32_t unused, uint32_t minCount);

struct GrowableArray_1415e96a0
{
    void* data;                      
    uint32_t size;                   
    uint32_t capacityBits;           
};

void FUN_1415e96a0(GrowableArray_1415e96a0* array, uint32_t extra, uint32_t exact)
{
    uint32_t required;
    if (exact != 0)
    {
        required = extra + array->size;
    }
    else
    {
        uint32_t v = extra - 1 + array->size;
        v |= v >> 16;
        v |= v >> 8;
        v |= v >> 4;
        v |= v >> 2;
        v |= v >> 1;
        required = v + 1;
    }

    uint32_t capacity = array->capacityBits & 0x3fffffff;
    if ((int32_t)required < (int32_t)capacity)
    {
        FUN_1414d72a0(&DAT_14382a4d0, array, 4, 0, required);
    }
}
}   // namespace f4m_1415e96a0

// @f4 0x1415e9710
namespace f4m_1415e9710 {
// src: PC_PDB_2019 0x1415e9710

class MemoryAllocator {
public:
    char m_pad[8];
};

extern MemoryAllocator DAT_14382a4d0;
extern void FUN_1414d72a0(MemoryAllocator& allocator, void* array, int elementSize, char* context,
    int newCapacity);

class UInt64Array {
public:
    unsigned long long* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void FUN_1415e9710(UInt64Array* self, int numFreeElemsLeft, unsigned int shrinkExact) {
    int newCapacity;
    if (shrinkExact) {
        newCapacity = numFreeElemsLeft + self->m_size;
    } else {
        unsigned int value = static_cast<unsigned int>(numFreeElemsLeft - 1 + self->m_size);
        value |= value >> 16;
        value |= value >> 8;
        value |= value >> 4;
        value |= value >> 2;
        value |= value >> 1;
        newCapacity = static_cast<int>(value + 1);
    }
    if (newCapacity < (self->m_capacityAndFlags & 0x3fffffff)) {
        FUN_1414d72a0(DAT_14382a4d0, self, static_cast<int>(sizeof(unsigned long long)), 0,
            newCapacity);
    }
}
}   // namespace f4m_1415e9710

// @f4 0x1415e98b0
namespace f4m_1415e98b0 {
namespace hkcdStaticTree {
struct Codec3Axis4 {
  unsigned char m_bounds[3], m_data;
};
struct Codec3Axis5;
template <class Codec> struct DynamicStorage {
  hkArray<Codec> m_nodes;
};
class DynamicStorage5 : public DynamicStorage<Codec3Axis5> {};
class DynamicStorage4 : public DynamicStorage<Codec3Axis4> {};
template <class Storage> class Tree : public Storage {
public:
  hkAabb m_domain;
  void getNodeAabb(int node, hkAabb &aabb) const;
  int findLeafByValue(int value) const {
    for (int i = 0; i < this->m_nodes.getSize(); ++i) {
      unsigned char data = this->m_nodes[i].m_data;
      if (!(data & 1) && value == int(data >> 1))
        return i;
    }
    return -1;
  }
};
} // namespace hkcdStaticTree

struct hkcdStaticMeshTreeBase
    : hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5> {
  struct CodecParameters {
    hkVector4f offset, scale;
    void load(const float *p) {
      offset.load<4, HK_IO_NATIVE_ALIGNED>(p);
      scale.load<3, HK_IO_NATIVE_ALIGNED>(p + 3);
      scale.zeroComponent<3>();
    }
  };
  struct Primitive {
    enum Type { INVALID, TRIANGLE, QUAD, CUSTOM };
    unsigned char m_indices[4];
    Type getType() const {
      const int d = m_indices[3], c = m_indices[2], b = m_indices[1];
      if (d == c) {
        if (c == b)
          return CUSTOM;
        return TRIANGLE;
      }
      if (m_indices[0] == 0xde && b == 0xad && c == 0xde && d == b)
        return INVALID;
      return QUAD;
    }
  };
  struct Section : hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4> {
    float m_codecParms[6];
    unsigned m_firstPackedVertex;
    struct SharedVertices {
      unsigned m_data;
    } m_sharedVertices;
    struct Primitives {
      unsigned m_data;
    } m_primitives;
    struct DataRuns {
      unsigned m_data;
    } m_dataRuns;
    unsigned char m_numPackedVertices, m_numSharedIndices;
    unsigned short m_leafIndex;
    unsigned char m_page, m_flags, m_layerData, m_unusedData;
  };
  int m_numPrimitiveKeys, m_bitsPerKey;
  unsigned m_maxKeyValue;
  hkArray<Section> m_sections;
  hkArray<Primitive> m_primitives;
  hkArray<unsigned short> m_sharedVerticesIndex;
};

struct hknpCompressedMeshShapeTree : hkcdStaticMeshTreeBase {
  hkArray<unsigned> m_packedVertices;
  hkArray<hkUint64> m_sharedVertices;
  hkArray<unsigned> m_primitiveDataRuns;
};

namespace hknpCompressedMeshShapeInternals {
struct Decoder {
  hkcdStaticMeshTreeBase::CodecParameters m_sharedParms, m_packedParms;
  const hknpCompressedMeshShapeTree *m_mesh;
  const hkcdStaticMeshTreeBase::Section *m_section;
  const hkcdStaticMeshTreeBase::Primitive *m_primitives;
  const unsigned *m_packedVertices;
  const hkUint64 *m_sharedVertices;
  const unsigned short *m_sharedVerticesIndex;
  const unsigned *m_primitiveDataRuns;
  int m_firstSharedIndex, m_sectionIndex, m_nodeSectionIndex;
  __forceinline void getPrimitiveAabb(int primitiveIndex, hkAabb &aabb) const {
    if (m_primitives[primitiveIndex].getType() ==
        hkcdStaticMeshTreeBase::Primitive::CUSTOM)
      m_section->getNodeAabb(m_primitives[primitiveIndex].m_indices[1], aabb);
    else
      m_section->getNodeAabb(m_section->findLeafByValue(primitiveIndex), aabb);
  }
  __forceinline void setSection(unsigned index) {
    if (index == m_sectionIndex && m_nodeSectionIndex == index)
      return;
    m_section = m_mesh->m_sections.begin() + index;
    m_sectionIndex = m_nodeSectionIndex = index;
    m_packedVertices =
        m_mesh->m_packedVertices.begin() + m_section->m_firstPackedVertex;
    m_sharedVertices =
        m_mesh->m_sharedVertices.begin() + (m_section->m_page << 16);
    m_sharedVerticesIndex = m_mesh->m_sharedVerticesIndex.begin() +
                            (hkUlong(m_section->m_sharedVertices.m_data) >> 8);
    m_primitiveDataRuns = m_mesh->m_primitiveDataRuns.begin() +
                          (hkUlong(m_section->m_dataRuns.m_data) >> 8);
    m_firstSharedIndex = m_section->m_sharedVertices.m_data & 255;
    m_primitives = m_mesh->m_primitives.begin() +
                   (hkUlong(m_section->m_primitives.m_data) >> 8);
    const float *parms = m_section->m_codecParms;
    m_packedParms.load(parms);
    m_sharedVerticesIndex =
        m_sharedVerticesIndex - int(m_section->m_sharedVertices.m_data & 255);
  }
};
struct BaseUnaryQuery {
  Decoder m_decoder;
  int prepareSimdTreeLeaf(unsigned key, hkAabb *aabb);
};

// src: PC_PDB_2019 0x1415e98b0
int BaseUnaryQuery::prepareSimdTreeLeaf(unsigned key, hkAabb *aabb) {
  const int primitiveIndex = (key >> 1) & 127;
  m_decoder.setSection(key >> 8);
  if (aabb) {
    const hkcdStaticMeshTreeBase::Primitive &primitive =
        m_decoder.m_primitives[primitiveIndex];
    if (primitive.getType() == hkcdStaticMeshTreeBase::Primitive::CUSTOM) {
      m_decoder.getPrimitiveAabb(primitiveIndex, *aabb);
    } else {
      aabb->setEmpty();
    }
  }
  return primitiveIndex;
}
} // namespace hknpCompressedMeshShapeInternals
}   // namespace f4m_1415e98b0
