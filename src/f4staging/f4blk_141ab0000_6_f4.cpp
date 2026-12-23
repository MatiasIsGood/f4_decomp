// src/f4staging/f4blk_141ab0000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <emmintrin.h>
#include <new>

// @f4 0x141ab6390
namespace f4m_141ab6390 {
class hkxMaterial {
public:
  enum TextureType { Unknown };
  struct TextureStage {
    hkRefVariant m_texture;
    hkEnum<TextureType, int> m_usageHint;
    int m_tcoordChannel;
    bool operator<(const TextureStage &other) const {
      return m_usageHint < other.m_usageHint ||
             (m_usageHint == other.m_usageHint &&
              m_tcoordChannel < other.m_tcoordChannel);
    }
  };
};
class _texStageLessFn {
public:
  bool operator()(const hkxMaterial::TextureStage &a, const hkxMaterial::TextureStage &b) const {
    return a < b;
  }
};
namespace hkAlgorithm {
template<class T, class Less>
// src: PC_PDB_2019 0x141ab6390
void insertionSort(T *pArr, int size, Less cmpLess) {
  for (int i = 0; i < size; ++i) {
    T key = pArr[i];
    int j = i;
    while (j > 0 && cmpLess(key, pArr[j - 1])) {
      pArr[j] = pArr[j - 1];
      --j;
    }
    pArr[j] = key;
  }
}
template void insertionSort(hkxMaterial::TextureStage *, int, _texStageLessFn);
}
}   // namespace f4m_141ab6390

// @f4 0x141ab6980
namespace f4m_141ab6980 {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int) = 0;
    virtual void blockFree(void*, int) = 0;
    virtual void* bufAlloc(int&) = 0;
    virtual void bufFree(void*, int) = 0;
};

struct hkAllocatorStorage;
extern hkAllocatorStorage DAT_14382a4d0;

__forceinline hkMemoryAllocator& ContainerHeapAllocator()
{
    return *reinterpret_cast<hkMemoryAllocator*>(&DAT_14382a4d0);
}
extern const __m128 DAT_143828620;
extern const __m128 DAT_143828630;
extern const __m128 DAT_143828640;
extern const __m128 DAT_143828650;

struct hkResult
{
    hkResult();
    int m_enum;
};

class hkMatrix4f;

template<class T> struct hkArrayElementOperations
{
    static __forceinline void construct(T* data, int count)
    {
        for (int i = 0; i < count; ++i)
            new (data + i) T;
    }
    static __forceinline void destruct(T* data, int count)
    {
        for (int i = count - 1; i >= 0; --i)
            data[i].~T();
    }
};

template<> struct hkArrayElementOperations<short>
{
    static __forceinline void construct(short*, int) {}
    static __forceinline void destruct(short*, int) {}
};
template<> struct hkArrayElementOperations<hkMatrix4f>
{
    static __forceinline void construct(hkMatrix4f*, int) {}
    static __forceinline void destruct(hkMatrix4f*, int) {}
};

struct hkArrayUtil
{
    static hkResult _reserve(hkMemoryAllocator&, void*, int, int);

    template<class T> static __forceinline void construct(T* data, int count)
    {
        hkArrayElementOperations<T>::construct(data, count);
    }

    template<class T> static __forceinline void destruct(T* data, int count)
    {
        hkArrayElementOperations<T>::destruct(data, count);
    }
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    unsigned int m_memSizeAndRefCount;
    __forceinline hkReferencedObject() : m_memSizeAndRefCount(0xffff0001) {}
};

struct hkContainerHeapAllocator {};

template<class T>
class hkArrayBase
{
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    __forceinline hkArrayBase(T* data, int size, int capacity)
        : m_data(data), m_size(size), m_capacityAndFlags(capacity) {}

    __forceinline void reserve(hkMemoryAllocator& allocator, int size)
    {
        if ((m_capacityAndFlags & 0x3fffffff) < size)
            hkArrayUtil::_reserve(allocator, this, size, sizeof(T));
    }

    __forceinline void setSize(hkMemoryAllocator& allocator, int size)
    {
        reserve(allocator, size);
        setSizeUnchecked(size);
    }

    __forceinline void setSizeUnchecked(int size)
    {
        hkArrayUtil::destruct(m_data + size, m_size - size);
        hkArrayUtil::construct(m_data + m_size, size - m_size);
        m_size = size;
    }

    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    __forceinline T* begin() { return m_data; }
    __forceinline const T* begin() const { return m_data; }
    __forceinline int getSize() const { return m_size; }
    __forceinline T& operator[](int index) { return m_data[index]; }
    __forceinline const T& operator[](int index) const { return m_data[index]; }

    void _append(hkMemoryAllocator&, const T*, int);

    inline void copyFromArray(hkMemoryAllocator& allocator, const hkArrayBase<T>& other)
    {
        clear();
        _append(allocator, other.m_data, other.m_size);
    }
};

template<class T, class Allocator = hkContainerHeapAllocator>
class hkArray : public hkArrayBase<T>
{
public:
    __forceinline hkArray() : hkArrayBase<T>(0, 0, 0x80000000) {}

    __forceinline void setSize(int size)
    {
        hkArrayBase<T>::setSize(ContainerHeapAllocator(), size);
    }

    __forceinline void reserve(int size)
    {
        hkArrayBase<T>::reserve(ContainerHeapAllocator(), size);
    }

    __forceinline hkArray& operator=(const hkArray& other)
    {
        this->copyFromArray(ContainerHeapAllocator(), other);
        return *this;
    }

    __forceinline ~hkArray()
    {
        this->clear();
        if (this->m_capacityAndFlags >= 0)
            ContainerHeapAllocator().bufFree(this->m_data,
                (this->m_capacityAndFlags & 0x3fffffff) * sizeof(T));
        this->m_data = 0;
        this->m_capacityAndFlags = 0x80000000;
    }
};

class hkStringPtr
{
public:
    const char* m_string;
    hkStringPtr();
    ~hkStringPtr();
    hkStringPtr& operator=(const hkStringPtr&);
};

class hkMatrix4f
{
public:
    __m128 m_col0;
    __m128 m_col1;
    __m128 m_col2;
    __m128 m_col3;

    __forceinline void setIdentity()
    {
        m_col0 = DAT_143828620;
        m_col1 = DAT_143828630;
        m_col2 = DAT_143828640;
        m_col3 = DAT_143828650;
    }
};

struct hkMeshBoneIndexMapping
{
    hkArray<short> m_mapping;
};

struct hkIndexedTransformSetCinfo
{
    const hkMatrix4f* m_inverseMatrices;
    const hkMatrix4f* m_matrices;
    const short* m_matricesOrder;
    const hkStringPtr* m_matricesNames;
    int m_numMatrices;
    unsigned char m_allTransformsAreAffine;
    const hkMeshBoneIndexMapping* m_indexMappings;
    int m_numIndexMappings;
};

class hkIndexedTransformSet : public hkReferencedObject
{
public:
    hkArray<hkMatrix4f> m_matrices;
    hkArray<hkMatrix4f> m_inverseMatrices;
    hkArray<short> m_matricesOrder;
    hkArray<hkStringPtr> m_matricesNames;
    hkArray<hkMeshBoneIndexMapping> m_indexMappings;
    unsigned char m_allMatricesAreAffine;
    hkIndexedTransformSet(const hkIndexedTransformSetCinfo& info);
    virtual ~hkIndexedTransformSet();
};

namespace hkString
{
    __forceinline void memCpy16(void* destination, const void* source, int quads)
    {
        const __m128* input = static_cast<const __m128*>(source);
        __m128* output = static_cast<__m128*>(destination);
        while (quads)
        {
            __m128 value = *input;
            *output = value;
            ++input;
            ++output;
            --quads;
        }
    }
}

void FUN_1416550a0(void* destination, const void* source, int bytes);

// src: PC_PDB_2019 0x141ab6980
hkIndexedTransformSet::hkIndexedTransformSet(const hkIndexedTransformSetCinfo& info)
{
    int numMatrices = info.m_numMatrices;
    m_matrices.reserve(numMatrices);
    m_matrices.setSizeUnchecked(numMatrices);
    if (!info.m_matrices)
    {
        for (int index = 0; index < numMatrices; ++index)
            m_matrices[index].setIdentity();
    }
    else
        hkString::memCpy16(m_matrices.begin(), info.m_matrices, static_cast<int>(numMatrices * sizeof(hkMatrix4f) / 16));

    if (info.m_inverseMatrices)
    {
        m_inverseMatrices.reserve(numMatrices);
        m_inverseMatrices.setSizeUnchecked(numMatrices);
        hkString::memCpy16(m_inverseMatrices.begin(), info.m_inverseMatrices,
            static_cast<int>(numMatrices * sizeof(hkMatrix4f) / 16));
    }
    m_allMatricesAreAffine = info.m_allTransformsAreAffine;

    if (info.m_matricesOrder)
    {
        m_matricesOrder.reserve(numMatrices);
        m_matricesOrder.setSizeUnchecked(numMatrices);
        FUN_1416550a0(m_matricesOrder.begin(), info.m_matricesOrder, numMatrices * 2);
    }
    if (info.m_matricesNames)
    {
        m_matricesNames.reserve(numMatrices);
        m_matricesNames.setSizeUnchecked(numMatrices);
        for (int index = 0; index < numMatrices; ++index)
            m_matricesNames[index] = info.m_matricesNames[index];
    }
    if (info.m_indexMappings)
    {
        m_indexMappings.reserve(info.m_numIndexMappings);
        m_indexMappings.setSizeUnchecked(info.m_numIndexMappings);
        for (int index = 0; index < info.m_numIndexMappings; ++index)
        {
            m_indexMappings[index] = info.m_indexMappings[index];
        }
    }
}
}   // namespace f4m_141ab6980
