// src/f4staging/f4blk_141f50000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <new>

// @f4 0x141f5f610
namespace f4m_141f5f610 {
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
    virtual ~hkBaseObject();
    virtual void __first_virtual_table_function__();
};
class hkClass;

class __declspec(novtable) hkReferencedObject : public hkBaseObject
{
public:
    virtual ~hkReferencedObject();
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

class __declspec(novtable) hkMeshVertexBuffer : public hkReferencedObject
{
public:
    __forceinline hkMeshVertexBuffer() {}
    virtual hkMeshVertexBuffer* clone() = 0;
};

class hkMemoryMeshVertexBuffer : public hkMeshVertexBuffer
{
public:
    virtual hkMeshVertexBuffer* clone();
};

struct hkVertexFormat
{
    struct Element
    {
        unsigned char m_usage;
        unsigned char m_subUsage;
        unsigned char m_dataType;
        unsigned char m_numValues;
        unsigned short m_flags;
        unsigned short m_alignment;
    };
    Element m_elements[32];
    int m_numElements;
    hkVertexFormat();
    void operator=(const hkVertexFormat&);
};

class hkMultipleVertexBuffer : public hkMeshVertexBuffer
{
public:
    struct LockedElement
    {
        unsigned char m_vertexBufferIndex;
        unsigned char m_elementIndex;
        unsigned char m_lockFlags;
        unsigned char m_dataType;
        unsigned char m_numValues;
        unsigned char m_stride;
        hkBool m_isLocked;
    };
    struct ElementInfo
    {
        unsigned char m_vertexBufferIndex;
        unsigned char m_elementIndex;
    };
    struct VertexBufferInfo
    {
        hkRefPtr<hkMeshVertexBuffer> m_vertexBuffer;
        void* m_lockedVertices;
        hkBool m_isLocked;
        VertexBufferInfo& operator=(const VertexBufferInfo&);
    };
    hkVertexFormat m_vertexFormat;
    hkArray<LockedElement> m_lockedElements;
    hkRefPtr<hkMemoryMeshVertexBuffer> m_lockedBuffer;
    hkArray<ElementInfo> m_elementInfos;
    hkArray<VertexBufferInfo> m_vertexBufferInfos;
    int m_numVertices;
    hkBool m_isLocked;
    unsigned int m_updateCount;
    hkBool m_writeLock;
    hkBool m_isSharable;
    hkBool m_constructionComplete;

    hkMultipleVertexBuffer(const hkMultipleVertexBuffer& rhs);
    virtual ~hkMultipleVertexBuffer();
    virtual const hkClass* getClassType() const;
    virtual hkMeshVertexBuffer* clone();
};

// src: PC_PDB_2019 0x141f5f610
hkMultipleVertexBuffer::hkMultipleVertexBuffer(const hkMultipleVertexBuffer& rhs)
    : m_isLocked(0)
{
    m_numVertices = rhs.m_numVertices;
    m_vertexFormat = rhs.m_vertexFormat;
    m_elementInfos = rhs.m_elementInfos;
    m_vertexBufferInfos = rhs.m_vertexBufferInfos;
    const int vertexBufferCount = m_vertexBufferInfos.getSize();
    for (int index = 0; index < vertexBufferCount; ++index)
    {
        VertexBufferInfo& info = m_vertexBufferInfos[index];
        hkMeshVertexBuffer* buffer = info.m_vertexBuffer->clone();
        info.m_vertexBuffer = buffer;
        buffer->removeReference();
    }
    m_lockedElements.setSize(m_vertexFormat.m_numElements);
    m_constructionComplete = 0;
}
}   // namespace f4m_141f5f610

// @f4 0x141f5fa20
namespace f4m_141f5fa20 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long DAT_145b02960;     // hkMemoryRouter::s_memoryRouter (TLS index)

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
};

class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance() { return *(hkMemoryRouter*)TlsGetValue(DAT_145b02960); }
    hkMemoryAllocator& heap() { return *m_heap; }

    char pad00[0x58];
    hkMemoryAllocator* m_heap;          // 0x58
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();

    void addReference()
    {
        if (m_memSizeAndFlags)
        {
            long expected;
            long updated;
            do
            {
                expected = m_refAndSize;
                updated = (((expected + 1) ^ expected) & 0xffff) ^ expected;
            } while (_InterlockedCompareExchange(&m_refAndSize, updated, expected) != expected);
        }
    }

    union
    {
        volatile long m_refAndSize;
        struct
        {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
    };
};

class hkMeshVertexBuffer : public hkReferencedObject
{
public:
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual hkMeshVertexBuffer* clone();
};

class hkMultipleVertexBuffer : public hkMeshVertexBuffer
{
public:
    hkMultipleVertexBuffer(const hkMultipleVertexBuffer& other);
    void completeConstruction();
    virtual hkMeshVertexBuffer* clone();

    static void* operator new(size_t size) { return hkMemoryRouter::getInstance().heap().blockAlloc((int)size); }
    static void operator delete(void*) {}

    char pad[0x15d - 0x10];
    bool m_isSharable;                  // 0x15d
    char pad2[2];
};

// src: PC_PDB_2019 0x141f5fa20
hkMeshVertexBuffer* hkMultipleVertexBuffer::clone()
{
    if (!m_isSharable)
    {
        hkMultipleVertexBuffer* copy = new hkMultipleVertexBuffer(*this);
        copy->completeConstruction();
        return copy;
    }
    addReference();
    return this;
}
}   // namespace f4m_141f5fa20
