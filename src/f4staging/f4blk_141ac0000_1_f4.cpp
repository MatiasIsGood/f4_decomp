// src/f4staging/f4blk_141ac0000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <new>

// @f4 0x141ac1c30
namespace f4m_141ac1c30 {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int) = 0;
    virtual void blockFree(void*, int) = 0;
    virtual void* bufAlloc(int&) = 0;
    virtual void bufFree(void*, int) = 0;
};
struct hkContainerHeapAllocator
{
    struct Allocator;
    static __forceinline hkMemoryAllocator& get(const void*);
};
extern hkContainerHeapAllocator::Allocator DAT_14382a4d0;
__forceinline hkMemoryAllocator& hkContainerHeapAllocator::get(const void*)
{
    return *reinterpret_cast<hkMemoryAllocator*>(&DAT_14382a4d0);
}

class hkBool
{
public:
    unsigned char m_bool;
    __forceinline hkBool() {}
    __forceinline hkBool(bool value) : m_bool(value) {}
    __forceinline hkBool(const hkBool& other) : m_bool(other.m_bool) {}
    __forceinline void operator=(bool value) { m_bool = value; }
    __forceinline void operator=(const hkBool& other) { m_bool = other.m_bool; }
    __forceinline operator bool() const { return m_bool != 0; }
};

enum hkResultEnum { HK_SUCCESS, HK_FAILURE };

struct hkResult
{
    __forceinline hkResult() {}
    __forceinline hkResult(hkResultEnum result) : m_enum(result) {}
    int m_enum;
};

namespace hkTrait
{
    template<bool Value> struct TraitBool {};
}

template<class T> struct hkIsPodType
{
    typedef hkTrait::TraitBool<false> type;
};
template<> struct hkIsPodType<short>
{
    typedef hkTrait::TraitBool<true> type;
};
class hkMatrix4f;
template<> struct hkIsPodType<hkMatrix4f>
{
    typedef hkTrait::TraitBool<true> type;
};

struct hkArrayUtil
{
    static hkResult _reserve(hkMemoryAllocator&, void*, int, int);
    static void _reserveMore(hkMemoryAllocator&, void*, int);
    template<class T> static __forceinline void destruct(T*, int, hkTrait::TraitBool<true>) {}
    template<class T> static __forceinline void construct(T*, int, hkTrait::TraitBool<true>) {}
    template<class T> static __forceinline void destruct(T* data, int count, hkTrait::TraitBool<false>)
    {
        for (int index = count - 1; index >= 0; --index)
            data[index].~T();
    }
    template<class T> static __forceinline void construct(T* data, int count, hkTrait::TraitBool<false>)
    {
        for (int index = 0; index < count; ++index)
            new (data + index) T;
    }
    template<class T> static __forceinline void constructWithArray(T* destination, int count, const T* source, hkTrait::TraitBool<false>)
    {
        for (int index = 0; index < count; ++index)
            new (destination + index) T(source[index]);
    }
};

class __declspec(novtable) hkBaseObject
{
public:
    __forceinline virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__();
};
class hkClass;

class __declspec(novtable) hkReferencedObject : public hkBaseObject
{
public:
    __forceinline virtual ~hkReferencedObject() {}
    virtual const hkClass* getClassType() const;
protected:
    virtual void deleteThisReferencedObject() const;
public:
    union
    {
        mutable long m_memSizeAndRefCount;
        struct
        {
            unsigned short m_referenceCount;
            unsigned short m_memSizeAndFlags;
        };
    };

    static void removeReferences(const hkReferencedObject* const*, int, int);
    __forceinline hkReferencedObject() : m_memSizeAndRefCount(0xffff0001) {}

    __forceinline void addReference() const
    {
        if (m_memSizeAndFlags != 0)
        {
            for (;;)
            {
                unsigned int previous = static_cast<unsigned int>(m_memSizeAndRefCount);
                unsigned int updated = (previous & 0xffff0000u) | ((previous + 1) & 0xffffu);
                if (_InterlockedCompareExchange(&m_memSizeAndRefCount, updated, previous) == static_cast<long>(previous))
                    break;
            }
        }
    }

    __forceinline void removeReference() const
    {
        if (m_memSizeAndFlags != 0)
        {
            unsigned int updated;
            for (;;)
            {
                unsigned int previous = static_cast<unsigned int>(m_memSizeAndRefCount);
                updated = (previous & 0xffff0000u) | ((previous - 1) & 0xffffu);
                if (_InterlockedCompareExchange(&m_memSizeAndRefCount, updated, previous) == static_cast<long>(previous))
                    break;
            }
            if ((updated & 0xffffu) == 0)
                deleteThisReferencedObject();
        }
    }

};

template<class T>
class hkRefPtr
{
public:
    T* m_ptr;
    __forceinline hkRefPtr() : m_ptr(0) {}
    __forceinline hkRefPtr(const hkRefPtr& other)
    {
        if (other.m_ptr) other.m_ptr->addReference();
        m_ptr = other.m_ptr;
    }
    __forceinline ~hkRefPtr()
    {
        if (m_ptr) m_ptr->removeReference();
        m_ptr = 0;
    }
    __forceinline T* operator->() const { return m_ptr; }
    __forceinline T* val() const { return m_ptr; }

    __forceinline void operator=(const hkRefPtr& other)
    {
        if (other.m_ptr) other.m_ptr->addReference();
        if (m_ptr) m_ptr->removeReference();
        m_ptr = other.m_ptr;
    }
    __forceinline void operator=(T* pointer)
    {
        if (pointer) pointer->addReference();
        if (m_ptr) m_ptr->removeReference();
        m_ptr = pointer;
    }
};

template<class T>
class hkArrayBase
{
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    __forceinline hkArrayBase(T* data, int size, int capacity) : m_data(data), m_size(size), m_capacityAndFlags(capacity) {}

    __forceinline hkResult _reserve(hkMemoryAllocator& allocator, int capacity)
    {
        int currentCapacity = m_capacityAndFlags & 0x3fffffff;
        if (currentCapacity < capacity)
        {
            int newCapacity = capacity < currentCapacity * 2 ? currentCapacity * 2 : capacity;
            return hkArrayUtil::_reserve(allocator, this, newCapacity, sizeof(T));
        }
        return HK_SUCCESS;
    }

    __forceinline hkResult _reserveExactly(hkMemoryAllocator& allocator, int capacity)
    {
        if ((m_capacityAndFlags & 0x3fffffff) < capacity)
            return hkArrayUtil::_reserve(allocator, this, capacity, sizeof(T));
        return HK_SUCCESS;
    }

    __forceinline void setSizeUnchecked(int size)
    {
        typedef typename hkIsPodType<T>::type Trait;
        hkArrayUtil::destruct(m_data + size, m_size - size, Trait());
        hkArrayUtil::construct(m_data + m_size, size - m_size, Trait());
        m_size = size;
    }

    __forceinline void _setSize(hkMemoryAllocator& allocator, int size)
    {
        _reserve(allocator, size);
        setSizeUnchecked(size);
    }

    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size, typename hkIsPodType<T>::type());
        m_size = 0;
    }

    __forceinline int indexOf(const T& value, int startIndex = 0, int endIndex = -1) const
    {
        if (endIndex < 0) endIndex = m_size;
        for (int index = startIndex; index < endIndex; ++index)
            if (m_data[index] == value) return index;
        return -1;
    }
    void _append(hkMemoryAllocator&, const T*, int);

    __forceinline T* begin() { return m_data; }
    __forceinline const T* begin() const { return m_data; }
    __forceinline int getSize() const { return m_size; }
    __forceinline T& operator[](int index) { return m_data[index]; }
    __forceinline const T& operator[](int index) const { return m_data[index]; }

    static __forceinline void copy(T* destination, const T* source, int count)
    {
        for (int index = 0; index < count; ++index)
            destination[index] = source[index];
    }

protected:
    __forceinline hkArrayBase& copyFromArray(hkMemoryAllocator& allocator,
        const hkArrayBase& other, hkTrait::TraitBool<true>)
    {
        clear();
        _append(allocator, other.m_data, other.m_size);
        return *this;
    }

    __forceinline hkArrayBase& copyFromArray(hkMemoryAllocator& allocator, const hkArrayBase& other, hkTrait::TraitBool<false> trait)
    {
        int newSize = other.m_size;
        int oldSize = m_size;
        int commonSize = newSize;
        if (commonSize > oldSize) commonSize = oldSize;
        if ((m_capacityAndFlags & 0x3fffffff) < newSize)
            _reserve(allocator, newSize);
        hkArrayUtil::destruct(m_data + newSize, oldSize - newSize, trait);
        copy(m_data, other.m_data, commonSize);
        hkArrayUtil::constructWithArray(m_data + commonSize, newSize - commonSize, other.m_data + commonSize, trait);
        m_size = newSize;
        return *this;
    }
};


template<class T, class Allocator = hkContainerHeapAllocator>
class hkArray : public hkArrayBase<T>
{
public:
    __forceinline hkArray() : hkArrayBase<T>(0, 0, 0x80000000) {}
    __forceinline void pushBack(const T& value)
    {
        if (this->m_size == (this->m_capacityAndFlags & 0x3fffffff))
            hkArrayUtil::_reserveMore(Allocator::get(this), this, sizeof(T));
        this->m_data[this->m_size++] = value;
    }
    __forceinline hkResult reserve(int size)
    {
        return hkArrayBase<T>::_reserve(Allocator::get(this), size);
    }
    __forceinline hkResult reserveExactly(int size)
    {
        return hkArrayBase<T>::_reserveExactly(Allocator::get(this), size);
    }
    __forceinline void setSize(int size)
    {
        hkArrayBase<T>::_setSize(Allocator::get(this), size);
    }
    __forceinline hkArray& operator=(const hkArray& other)
    {
        this->copyFromArray(Allocator::get(this), other, typename hkIsPodType<T>::type());
        return *this;
    }
    __forceinline ~hkArray()
    {
        this->clear();
        if (this->m_capacityAndFlags >= 0)
            Allocator::get(this).bufFree(this->m_data,
                (this->m_capacityAndFlags & 0x3fffffff) * sizeof(T));
        this->m_data = 0;
        this->m_capacityAndFlags = 0x80000000;
    }

};


extern unsigned long DAT_145b02960;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);

class hkLifoAllocator : public hkMemoryAllocator
{
public:
    virtual void* blockAlloc(int);
    virtual void blockFree(void*, int);
    __forceinline void* fastBlockAlloc(int size)
    {
        char* memory = static_cast<char*>(m_cur);
        char* next = memory + size;
        if (size <= m_slabSize && next <= m_end)
        {
            m_cur = next;
            return memory;
        }
        return allocateFromNewSlab(size);
    }
    __forceinline void fastBlockFree(void* memory, int size)
    {
        int alignedSize = (size + 15) & ~15;
        if (size <= m_slabSize && static_cast<char*>(memory) + alignedSize == m_cur && m_firstNonLifoEnd != memory)
            m_cur = memory;
        else
            slowBlockFree(memory, alignedSize);
    }
    virtual void* bufAlloc(int&);
    virtual void bufFree(void*, int);
protected:
    void* allocateFromNewSlab(int);
    void slowBlockFree(void*, int);
public:
    class Implementation;
    Implementation* m_impl;
    int m_slabSize;
    void* m_cur;
    void* m_end;
    void* m_firstNonLifoEnd;
    void* m_cachedEmptySlab;
    hkMemoryAllocator* m_slabAllocator;
    hkMemoryAllocator* m_largeAllocator;
    hkMemoryAllocator* m_internalAllocator;
};
static_assert(sizeof(hkLifoAllocator) == 80, "stack allocator size");
class hkMemoryRouter
{
public:
    hkLifoAllocator m_stack;
    hkMemoryAllocator* m_temp;
    hkMemoryAllocator* m_heap;
    hkMemoryAllocator* m_debug;
    hkMemoryAllocator* m_solver;
    void* m_userData;
    unsigned int m_refObjLocalStore;
    static __forceinline hkMemoryRouter& getInstance()
    {
        return *static_cast<hkMemoryRouter*>(TlsGetValue(DAT_145b02960));
    }
    __forceinline hkMemoryAllocator& heap() { return *m_heap; }
    static void easyFree(hkMemoryAllocator&, void*);
};
static_assert(sizeof(hkMemoryRouter) == 128, "memory router size");

class hkStringPtr
{
public:
    const char* m_stringAndFlag;
    hkStringPtr();
    hkStringPtr& operator=(const char*);
    ~hkStringPtr();
};

extern void* FUN_1416550a0(void*, const void*, int);

template<class T> __forceinline void hkDeallocateStack(T* memory, int count)
{
    int bytes = (count * static_cast<int>(sizeof(T)) + 127) & ~127;
    hkLifoAllocator& stack = hkMemoryRouter::getInstance().m_stack;
    stack.fastBlockFree(memory, bytes);
}

template<class T> class hkLocalArray : public hkArray<T>
{
public:
    T* m_localMemory;
    int m_initialCapacity;
    __forceinline hkLocalArray(int capacity)
    {
        m_initialCapacity = capacity;
        if (capacity != 0)
        {
            hkLifoAllocator& stack = hkMemoryRouter::getInstance().m_stack;
            this->m_data = static_cast<T*>(stack.fastBlockAlloc(
                (capacity * static_cast<int>(sizeof(T)) + 127) & ~127));
        }
        else
            this->m_data = 0;
        this->m_capacityAndFlags = capacity | 0x80000000;
        m_localMemory = this->m_data;
    }
    __forceinline ~hkLocalArray()
    {
        if (m_localMemory == this->m_data)
            this->m_size = 0;
        hkDeallocateStack(m_localMemory, m_initialCapacity);
    }
};
static_assert(sizeof(hkLocalArray<void*>) == 32, "local array size");

template<class T, class Storage> class hkEnum
{
public:
    Storage m_storage;
};
class hkVector4f
{
public:
    __m128 m_quad;
    __forceinline hkVector4f() {}
    __forceinline hkVector4f(const hkVector4f& other) : m_quad(other.m_quad) {}
    __forceinline void operator=(const hkVector4f& other) { m_quad = other.m_quad; }
};
class hkMatrix4f
{
public:
    hkVector4f m_col0, m_col1, m_col2, m_col3;
};
class hkMeshBoneIndexMapping;
struct hkIndexedTransformSetCinfo
{
    const hkMatrix4f* m_inverseMatrices;
    const hkMatrix4f* m_matrices;
    const short* m_matricesOrder;
    const hkStringPtr* m_matricesNames;
    int m_numMatrices;
    hkBool m_allTransformsAreAffine;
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
    hkBool m_allMatricesAreAffine;
    hkIndexedTransformSet(const hkIndexedTransformSetCinfo&);
    virtual ~hkIndexedTransformSet();
    static __forceinline void* operator new(size_t size)
    {
        return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(size));
    }
};
static_assert(sizeof(hkIndexedTransformSet) == 104, "transform set size");
class __declspec(novtable) hkMeshBody : public hkReferencedObject
{
public:
    virtual ~hkMeshBody();
};
class hkMeshSystem : public hkReferencedObject {};
class __declspec(novtable) hkMeshVertexBuffer : public hkReferencedObject
{
public:
    virtual hkMeshVertexBuffer* clone() = 0;
};
class hkMeshMaterial;
struct hkMeshSection
{
    enum PrimitiveType { PRIMITIVE_TYPE_UNKNOWN };
    enum MeshSectionIndexType { INDEX_TYPE_NONE };
    hkEnum<PrimitiveType, unsigned char> m_primitiveType;
    int m_numPrimitives;
    int m_numIndices;
    int m_vertexStartIndex;
    int m_transformIndex;
    hkEnum<MeshSectionIndexType, unsigned char> m_indexType;
    const void* m_indices;
    hkMeshVertexBuffer* m_vertexBuffer;
    hkMeshMaterial* m_material;
    hkMeshBoneIndexMapping* m_boneMatrixMap;
    int m_sectionIndex;
};
static_assert(sizeof(hkMeshSection) == 64, "section size");
class __declspec(novtable) hkMeshShape : public hkReferencedObject
{
public:
    enum AccessFlags { ACCESS_INDICES = 1, ACCESS_VERTEX_BUFFER = 2 };
    virtual int getNumSections() const = 0;
    virtual void lockSection(int, unsigned char, hkMeshSection&) const = 0;
    virtual void unlockSection(const hkMeshSection&) const = 0;
};
struct hkVertexFormat
{
    enum ComponentType { TYPE_NONE };
    enum ComponentUsage { USAGE_NONE };
    struct Element
    {
        hkEnum<ComponentType, unsigned char> m_dataType;
        unsigned char m_numValues;
        hkEnum<ComponentUsage, unsigned char> m_usage;
        unsigned char m_subUsage;
        unsigned char m_flags;
        unsigned char m_pad[3];
    };
    Element m_elements[32];
    int m_numElements;
    hkVertexFormat();
};
static_assert(sizeof(hkVertexFormat) == 260, "vertex format size");
class hkMemoryMeshBody : public hkMeshBody
{
public:
    hkMatrix4f m_transform;
    hkRefPtr<hkIndexedTransformSet> m_transformSet;
    hkRefPtr<const hkMeshShape> m_shape;
    hkArray<hkMeshVertexBuffer*> m_vertexBuffers;
    hkStringPtr m_name;
    hkMemoryMeshBody(hkMeshSystem* meshSystem, const hkMeshShape* shape,
        const hkMatrix4f& transform, hkIndexedTransformSetCinfo* transformSet);
    virtual ~hkMemoryMeshBody();
};
static_assert(sizeof(hkMemoryMeshBody) == 128, "mesh body size");

// src: PC_PDB_2019 0x141ac1c30
hkMemoryMeshBody::hkMemoryMeshBody(hkMeshSystem* meshSystem, const hkMeshShape* shape,
    const hkMatrix4f& transform, hkIndexedTransformSetCinfo* transformSet)
{
    m_name = "";
    if (transformSet)
    {
        m_transformSet = new hkIndexedTransformSet(*transformSet);
        m_transformSet->removeReference();
    }
    if (shape)
    {
        const int numSections = shape->getNumSections();
        hkLocalArray<hkMeshVertexBuffer*> buffers(numSections);
        hkLocalArray<hkMeshVertexBuffer*> uniqueBuffers(numSections);
        hkLocalArray<hkMeshVertexBuffer*> dynamicBuffers(numSections);
        for (int index = 0; index < numSections; ++index)
        {
            hkMeshSection section;
            shape->lockSection(index, hkMeshShape::ACCESS_VERTEX_BUFFER, section);
            section.m_vertexBuffer->addReference();
            buffers.pushBack(section.m_vertexBuffer);
            shape->unlockSection(section);
        }
        for (int index = 0; index < numSections; ++index)
        {
            hkMeshVertexBuffer* buffer = buffers[index];
            if (uniqueBuffers.indexOf(buffer) < 0)
                uniqueBuffers.pushBack(buffer);
        }
        const int numUniqueBuffers = uniqueBuffers.getSize();
        dynamicBuffers.setSize(numUniqueBuffers);
        hkVertexFormat dstFormat;
        for (int index = 0; index < numUniqueBuffers; ++index)
            dynamicBuffers[index] = uniqueBuffers[index]->clone();
        m_vertexBuffers.setSize(numSections);
        for (int index = 0; index < numSections; ++index)
        {
            hkMeshVertexBuffer* buffer = dynamicBuffers[uniqueBuffers.indexOf(buffers[index])];
            buffer->addReference();
            m_vertexBuffers[index] = buffer;
        }
        hkReferencedObject::removeReferences(reinterpret_cast<const hkReferencedObject* const*>(buffers.begin()), buffers.getSize(), sizeof(hkMeshVertexBuffer*));
        hkReferencedObject::removeReferences(reinterpret_cast<const hkReferencedObject* const*>(dynamicBuffers.begin()), dynamicBuffers.getSize(), sizeof(hkMeshVertexBuffer*));
    }
    m_transform = transform;
    m_shape = shape;
}
}   // namespace f4m_141ac1c30
