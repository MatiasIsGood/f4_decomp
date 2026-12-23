// src/f4staging/f4blk_1428f0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x1428f50a0
namespace f4m_1428f50a0 {
// Resizes an Umbra array of integers: frees it on a shrink to zero, otherwise reallocates (exact or doubled,
// at least 16) when growing or when shrinking is allowed, optionally keeping the old contents; throws when out of memory.

namespace Umbra
{
class OutOfMemoryException
{
};

class Allocator
{
public:
    virtual ~Allocator();
    virtual void* allocate(size_t size, const char* info);
    virtual void deallocate(void* memory);
};

template <class T> class Array
{
private:
    bool update(int newSize, bool keepContents, bool allowShrink, bool exact);

    template <class V> static const V& max2(const V& a, const V& b)
    {
        return a >= b ? a : b;
    }

    template <class V> static const V& min2(const V& a, const V& b)
    {
        return a <= b ? a : b;
    }

    Allocator* m_allocator;
    T* m_data;
    int m_capacity;
    int m_size;
};

// src: PDB 1.10.155 0x1428f50a0
template <class T> bool Array<T>::update(int newSize, bool keepContents, bool allowShrink, bool exact)
{
    if (newSize == 0 && allowShrink)
    {
        if (m_data)
            m_allocator->deallocate((char*)m_data - 16);
        m_data = 0;
        m_capacity = 0;
        m_size = 0;
        return true;
    }
    if (newSize > m_capacity || (allowShrink && newSize < m_capacity))
    {
        int capacity = exact ? newSize : max2(16, newSize * 2);
        void* memory = m_allocator->allocate(capacity * sizeof(T) + 16, 0);
        if (!memory)
            throw OutOfMemoryException();
        T* data = (T*)((char*)memory + 16);
        *(int*)memory = capacity;
        m_capacity = capacity;
        if (data)
        {
            if (m_data)
            {
                if (keepContents && m_size)
                {
                    int count = min2(m_size, newSize);
                    T* source = m_data;
                    for (int i = 0; i < count; i++)
                        data[i] = source[i];
                }
                if (m_data)
                    m_allocator->deallocate((char*)m_data - 16);
            }
            m_data = data;
        }
    }
    m_size = newSize;
    return true;
}

template bool Array<int>::update(int newSize, bool keepContents, bool allowShrink, bool exact);
}
}   // namespace f4m_1428f50a0

// @f4 0x1428f5200
namespace f4m_1428f5200 {
// Resizes an Umbra array of unsigned integers: frees it on a shrink to zero, otherwise reallocates (exact or doubled,
// at least 16) when growing or when shrinking is allowed, optionally keeping the old contents; throws when out of memory.

namespace Umbra
{
class OutOfMemoryException
{
};

class Allocator
{
public:
    virtual ~Allocator();
    virtual void* allocate(size_t size, const char* info);
    virtual void deallocate(void* memory);
};

template <class T> class Array
{
private:
    bool update(int newSize, bool keepContents, bool allowShrink, bool exact);

    template <class V> static const V& max2(const V& a, const V& b)
    {
        return a >= b ? a : b;
    }

    template <class V> static const V& min2(const V& a, const V& b)
    {
        return a <= b ? a : b;
    }

    Allocator* m_allocator;
    T* m_data;
    int m_capacity;
    int m_size;
};

// src: PDB 1.10.155 0x1428f5200
template <class T> bool Array<T>::update(int newSize, bool keepContents, bool allowShrink, bool exact)
{
    if (newSize == 0 && allowShrink)
    {
        if (m_data)
            m_allocator->deallocate((char*)m_data - 16);
        m_data = 0;
        m_capacity = 0;
        m_size = 0;
        return true;
    }
    if (newSize > m_capacity || (allowShrink && newSize < m_capacity))
    {
        int capacity = exact ? newSize : max2(16, newSize * 2);
        void* memory = m_allocator->allocate(capacity * sizeof(T) + 16, 0);
        if (!memory)
            throw OutOfMemoryException();
        T* data = (T*)((char*)memory + 16);
        *(int*)memory = capacity;
        m_capacity = capacity;
        if (data)
        {
            if (m_data)
            {
                if (keepContents && m_size)
                {
                    int count = min2(m_size, newSize);
                    T* source = m_data;
                    for (int i = 0; i < count; i++)
                        data[i] = source[i];
                }
                if (m_data)
                    m_allocator->deallocate((char*)m_data - 16);
            }
            m_data = data;
        }
    }
    m_size = newSize;
    return true;
}

template bool Array<unsigned int>::update(int newSize, bool keepContents, bool allowShrink, bool exact);
}
}   // namespace f4m_1428f5200

// @f4 0x1428f5360
namespace f4m_1428f5360 {
// Resizes an Umbra array of integer pointers: frees it on a shrink to zero, otherwise reallocates (exact or doubled,
// at least 16) when growing or when shrinking is allowed, optionally keeping the old contents; throws when out of memory.

namespace Umbra
{
class OutOfMemoryException
{
};

class Allocator
{
public:
    virtual ~Allocator();
    virtual void* allocate(size_t size, const char* info);
    virtual void deallocate(void* memory);
};

template <class T> class Array
{
private:
    bool update(int newSize, bool keepContents, bool allowShrink, bool exact);

    template <class V> static const V& max2(const V& a, const V& b)
    {
        return a >= b ? a : b;
    }

    template <class V> static const V& min2(const V& a, const V& b)
    {
        return a <= b ? a : b;
    }

    Allocator* m_allocator;
    T* m_data;
    int m_capacity;
    int m_size;
};

// src: PDB 1.10.155 0x1428f5360
template <class T> bool Array<T>::update(int newSize, bool keepContents, bool allowShrink, bool exact)
{
    if (newSize == 0 && allowShrink)
    {
        if (m_data)
            m_allocator->deallocate((char*)m_data - 16);
        m_data = 0;
        m_capacity = 0;
        m_size = 0;
        return true;
    }
    if (newSize > m_capacity || (allowShrink && newSize < m_capacity))
    {
        int capacity = exact ? newSize : max2(16, newSize * 2);
        void* memory = m_allocator->allocate(capacity * sizeof(T) + 16, 0);
        if (!memory)
            throw OutOfMemoryException();
        T* data = (T*)((char*)memory + 16);
        *(int*)memory = capacity;
        m_capacity = capacity;
        if (data)
        {
            if (m_data)
            {
                if (keepContents && m_size)
                {
                    int count = min2(m_size, newSize);
                    T* source = m_data;
                    for (int i = 0; i < count; i++)
                        data[i] = source[i];
                }
                if (m_data)
                    m_allocator->deallocate((char*)m_data - 16);
            }
            m_data = data;
        }
    }
    m_size = newSize;
    return true;
}

template bool Array<int*>::update(int newSize, bool keepContents, bool allowShrink, bool exact);
}
}   // namespace f4m_1428f5360

// @f4 0x1428f54c0
namespace f4m_1428f54c0 {
namespace Umbra
{

// src: reasoned
class ArrayAllocator
{
public:
    virtual ~ArrayAllocator();
    virtual void* allocate(size_t size, const char* info);
    virtual void deallocate(void* memory);
};

// src: reasoned
class OutOfMemoryException
{
public:
    char m_pad;
};

namespace RuntimeTomeGenerator
{

// src: reasoned
struct EmptyTile
{
    unsigned char data[0x30];
};

} // namespace RuntimeTomeGenerator

using RuntimeTomeGenerator::EmptyTile;

class Array;

extern const unsigned char DAT_1436c50d0[];
// Raises the exception without returning to the caller.
__declspec(noreturn) void FUN_142937684(void* exceptionObject, const void* throwInfo);

// Writes the block header and constructs count records behind it.
EmptyTile* FUN_1428e4a70(Array* owner, void* memory, int count);
// Copies count records from source to destination.
void FUN_1428e9150(EmptyTile* destination, const EmptyTile* source, int count);

// Resizable array of 0x30-byte records kept behind a 16-byte block header.
class Array
{
public:
    bool update(int newSize, bool keepContents, bool allowShrink, bool exact);

private:
    template <class V> static const V& max2(const V& a, const V& b)
    {
        return a >= b ? a : b;
    }

    template <class V> static const V& min2(const V& a, const V& b)
    {
        return a <= b ? a : b;
    }

    ArrayAllocator* m_allocator; // 0x00
    EmptyTile* m_data;           // 0x08
    int m_capacity;              // 0x10
    int m_size;                  // 0x14
};

// src: reasoned
bool Array::update(int newSize, bool keepContents, bool allowShrink, bool exact)
{
    if (newSize == 0 && allowShrink)
    {
        if (m_data != 0)
            m_allocator->deallocate((char*)m_data - 16);
        m_data = 0;
        m_capacity = 0;
        m_size = 0;
        return true;
    }

    if (newSize > m_capacity || (allowShrink && newSize < m_capacity))
    {
        OutOfMemoryException exception;

        int capacity = exact ? newSize : max2(16, newSize * 2);

        void* memory = m_allocator->allocate(capacity * sizeof(EmptyTile) + 16, 0);
        if (memory == 0)
        {
            exception = OutOfMemoryException();
            FUN_142937684(&exception, DAT_1436c50d0);
        }

        EmptyTile* data = FUN_1428e4a70(this, memory, capacity);
        m_capacity = capacity;

        if (data != 0)
        {
            if (m_data != 0)
            {
                if (keepContents && m_size != 0)
                    FUN_1428e9150(data, m_data, min2(m_size, newSize));
                if (m_data != 0)
                    m_allocator->deallocate((char*)m_data - 16);
            }
            m_data = data;
        }
    }

    m_size = newSize;
    return true;
}

} // namespace Umbra
}   // namespace f4m_1428f54c0

// @f4 0x1428f5610
namespace f4m_1428f5610 {
// Resizes an Umbra array of external portals: frees it on a shrink to zero, otherwise reallocates (exact or doubled,
// at least 16) when growing or when shrinking is allowed, optionally keeping the old contents; throws when out of memory.

namespace Umbra
{
class RuntimeTomeGenerator
{
public:
    struct EmptyTile
    {
        int x[12];
    };
    struct ExternalPortal
    {
        ExternalPortal() : minX(0x7fffffff), minY(0x7fffffff), maxX(-0x7fffffff), maxY(-0x7fffffff) {}

        int tile;
        int target;
        int minX;
        int minY;
        int maxX;
        int maxY;
        int flags;
    };
    struct GeneratorTile
    {
        GeneratorTile() : tome(0), x(0), y(0), index(-1), minLevel(63), maxLevel(63), result(0), extra(0) {}

        void* tome;
        int x;
        int y;
        int index;
        int minLevel;
        int maxLevel;
        void* result;
        void* extra;
    };
};

void FUN_1428e91c0(RuntimeTomeGenerator::ExternalPortal* destination, const RuntimeTomeGenerator::ExternalPortal* source, int count);

class OutOfMemoryException
{
};

class Allocator
{
public:
    virtual ~Allocator();
    virtual void* allocate(size_t size, const char* info);
    virtual void deallocate(void* memory);
};

template <class T> class Array
{
private:
    bool update(int newSize, bool keepContents, bool allowShrink, bool exact);

    template <class V> static const V& max2(const V& a, const V& b)
    {
        return a >= b ? a : b;
    }

    template <class V> static const V& min2(const V& a, const V& b)
    {
        return a <= b ? a : b;
    }

    Allocator* m_allocator;
    T* m_data;
    int m_capacity;
    int m_size;
};

// src: PDB 1.10.155 0x1428f5610
template <class T> bool Array<T>::update(int newSize, bool keepContents, bool allowShrink, bool exact)
{
    if (newSize == 0 && allowShrink)
    {
        if (m_data)
            m_allocator->deallocate((char*)m_data - 16);
        m_data = 0;
        m_capacity = 0;
        m_size = 0;
        return true;
    }
    if (newSize > m_capacity || (allowShrink && newSize < m_capacity))
    {
        int capacity = exact ? newSize : max2(16, newSize * 2);
        void* memory = m_allocator->allocate(capacity * sizeof(T) + 16, 0);
        if (!memory)
            throw OutOfMemoryException();
        *(int*)memory = capacity;
        T* data = (T*)((char*)memory + 16);
        for (int i = 0; i < capacity; i++)
            new (&data[i]) T();
        m_capacity = capacity;
        if (data)
        {
            if (m_data)
            {
                if (keepContents && m_size)
                {
                    FUN_1428e91c0(data, m_data, min2(m_size, newSize));
                }
                if (m_data)
                    m_allocator->deallocate((char*)m_data - 16);
            }
            m_data = data;
        }
    }
    m_size = newSize;
    return true;
}

template bool Array<RuntimeTomeGenerator::ExternalPortal>::update(int newSize, bool keepContents, bool allowShrink, bool exact);
}
}   // namespace f4m_1428f5610

// @f4 0x1428f57a0
namespace f4m_1428f57a0 {
// Resizes an Umbra array of generator tiles: frees it on a shrink to zero, otherwise reallocates (exact or doubled,
// at least 16) when growing or when shrinking is allowed, optionally keeping the old contents; throws when out of memory.

namespace Umbra
{
class RuntimeTomeGenerator
{
public:
    struct EmptyTile
    {
        int x[12];
    };
    struct ExternalPortal
    {
        ExternalPortal() : minX(0x7fffffff), minY(0x7fffffff), maxX(-0x7fffffff), maxY(-0x7fffffff) {}

        int tile;
        int target;
        int minX;
        int minY;
        int maxX;
        int maxY;
        int flags;
    };
    struct GeneratorTile
    {
        GeneratorTile() : tome(0), x(0), y(0), index(-1), minLevel(63), maxLevel(63), result(0), extra(0) {}

        void* tome;
        int x;
        int y;
        int index;
        int minLevel;
        int maxLevel;
        void* result;
        void* extra;
    };
};

void FUN_1428e9210(RuntimeTomeGenerator::GeneratorTile* destination, const RuntimeTomeGenerator::GeneratorTile* source, int count);

class OutOfMemoryException
{
};

class Allocator
{
public:
    virtual ~Allocator();
    virtual void* allocate(size_t size, const char* info);
    virtual void deallocate(void* memory);
};

template <class T> class Array
{
private:
    bool update(int newSize, bool keepContents, bool allowShrink, bool exact);

    template <class V> static const V& max2(const V& a, const V& b)
    {
        return a >= b ? a : b;
    }

    template <class V> static const V& min2(const V& a, const V& b)
    {
        return a <= b ? a : b;
    }

    Allocator* m_allocator;
    T* m_data;
    int m_capacity;
    int m_size;
};

// src: PDB 1.10.155 0x1428f57a0
template <class T> bool Array<T>::update(int newSize, bool keepContents, bool allowShrink, bool exact)
{
    if (newSize == 0 && allowShrink)
    {
        if (m_data)
            m_allocator->deallocate((char*)m_data - 16);
        m_data = 0;
        m_capacity = 0;
        m_size = 0;
        return true;
    }
    if (newSize > m_capacity || (allowShrink && newSize < m_capacity))
    {
        int capacity = exact ? newSize : max2(16, newSize * 2);
        void* memory = m_allocator->allocate(capacity * sizeof(T) + 16, 0);
        if (!memory)
            throw OutOfMemoryException();
        *(int*)memory = capacity;
        T* data = (T*)((char*)memory + 16);
        for (int i = 0; i < capacity; i++)
            new (&data[i]) T();
        m_capacity = capacity;
        if (data)
        {
            if (m_data)
            {
                if (keepContents && m_size)
                {
                    FUN_1428e9210(data, m_data, min2(m_size, newSize));
                }
                if (m_data)
                    m_allocator->deallocate((char*)m_data - 16);
            }
            m_data = data;
        }
    }
    m_size = newSize;
    return true;
}

template bool Array<RuntimeTomeGenerator::GeneratorTile>::update(int newSize, bool keepContents, bool allowShrink, bool exact);
}
}   // namespace f4m_1428f57a0

// @f4 0x1428f5930
namespace f4m_1428f5930 {
// Resizes an Umbra array of heap blocks: frees it on a shrink to zero, otherwise reallocates (exact or doubled,
// at least 16) when growing or when shrinking is allowed, optionally keeping the old contents; throws when out of memory.

namespace Umbra
{
class RuntimeStructBuilder
{
public:
    struct HeapBlock
    {
        void* memory;
        int size;
        int used;
        void* next;
    };
};

void FUN_1428e9260(RuntimeStructBuilder::HeapBlock* destination, const RuntimeStructBuilder::HeapBlock* source, int count);

class OutOfMemoryException
{
};

class Allocator
{
public:
    virtual ~Allocator();
    virtual void* allocate(size_t size, const char* info);
    virtual void deallocate(void* memory);
};

template <class T> class Array
{
private:
    bool update(int newSize, bool keepContents, bool allowShrink, bool exact);

    template <class V> static const V& max2(const V& a, const V& b)
    {
        return a >= b ? a : b;
    }

    template <class V> static const V& min2(const V& a, const V& b)
    {
        return a <= b ? a : b;
    }

    Allocator* m_allocator;
    T* m_data;
    int m_capacity;
    int m_size;
};

// src: PDB 1.10.155 0x1428f5930
template <class T> bool Array<T>::update(int newSize, bool keepContents, bool allowShrink, bool exact)
{
    if (newSize == 0 && allowShrink)
    {
        if (m_data)
            m_allocator->deallocate((char*)m_data - 16);
        m_data = 0;
        m_capacity = 0;
        m_size = 0;
        return true;
    }
    if (newSize > m_capacity || (allowShrink && newSize < m_capacity))
    {
        int capacity = exact ? newSize : max2(16, newSize * 2);
        void* memory = m_allocator->allocate(capacity * sizeof(T) + 16, 0);
        if (!memory)
            throw OutOfMemoryException();
        T* data = (T*)((char*)memory + 16);
        *(int*)memory = capacity;
        m_capacity = capacity;
        if (data)
        {
            if (m_data)
            {
                if (keepContents && m_size)
                {
                    FUN_1428e9260(data, m_data, min2(m_size, newSize));
                }
                if (m_data)
                    m_allocator->deallocate((char*)m_data - 16);
            }
            m_data = data;
        }
    }
    m_size = newSize;
    return true;
}

template bool Array<RuntimeStructBuilder::HeapBlock>::update(int newSize, bool keepContents, bool allowShrink, bool exact);
}
}   // namespace f4m_1428f5930

// @f4 0x1428f5a70
namespace f4m_1428f5a70 {
// Resizes an Umbra array of k-d tree splits: frees it on a shrink to zero, otherwise reallocates (exact or doubled,
// at least 16) when growing or when shrinking is allowed, optionally keeping the old contents; throws when out of memory.

namespace Umbra
{
class Allocator;

template <class A> class RuntimeSpatialSubdivision
{
public:
    struct KDSplit
    {
        int axis;
        float position;
    };
    struct Node
    {
        unsigned int left;
        unsigned int right;
    };
};

class OutOfMemoryException
{
};

class Allocator
{
public:
    virtual ~Allocator();
    virtual void* allocate(size_t size, const char* info);
    virtual void deallocate(void* memory);
};

template <class T> class Array
{
private:
    bool update(int newSize, bool keepContents, bool allowShrink, bool exact);

    template <class V> static const V& max2(const V& a, const V& b)
    {
        return a >= b ? a : b;
    }

    template <class V> static const V& min2(const V& a, const V& b)
    {
        return a <= b ? a : b;
    }

    Allocator* m_allocator;
    T* m_data;
    int m_capacity;
    int m_size;
};

// src: PDB 1.10.155 0x1428f5a70
template <class T> bool Array<T>::update(int newSize, bool keepContents, bool allowShrink, bool exact)
{
    if (newSize == 0 && allowShrink)
    {
        if (m_data)
            m_allocator->deallocate((char*)m_data - 16);
        m_data = 0;
        m_capacity = 0;
        m_size = 0;
        return true;
    }
    if (newSize > m_capacity || (allowShrink && newSize < m_capacity))
    {
        int capacity = exact ? newSize : max2(16, newSize * 2);
        void* memory = m_allocator->allocate(capacity * sizeof(T) + 16, 0);
        if (!memory)
            throw OutOfMemoryException();
        T* data = (T*)((char*)memory + 16);
        *(int*)memory = capacity;
        m_capacity = capacity;
        if (data)
        {
            if (m_data)
            {
                if (keepContents && m_size)
                {
                    int count = min2(m_size, newSize);
                    T* source = m_data;
                    for (int i = 0; i < count; i++)
                        data[i] = source[i];
                }
                if (m_data)
                    m_allocator->deallocate((char*)m_data - 16);
            }
            m_data = data;
        }
    }
    m_size = newSize;
    return true;
}

template bool Array<RuntimeSpatialSubdivision<Allocator>::KDSplit>::update(int newSize, bool keepContents, bool allowShrink, bool exact);
}
}   // namespace f4m_1428f5a70

// @f4 0x1428f5bd0
namespace f4m_1428f5bd0 {
// Resizes an Umbra array of k-d tree nodes: frees it on a shrink to zero, otherwise reallocates (exact or doubled,
// at least 16) when growing or when shrinking is allowed, optionally keeping the old contents; throws when out of memory.

namespace Umbra
{
class Allocator;

template <class A> class RuntimeSpatialSubdivision
{
public:
    struct KDSplit
    {
        int axis;
        float position;
    };
    struct Node
    {
        unsigned int left;
        unsigned int right;
    };
};

class OutOfMemoryException
{
};

class Allocator
{
public:
    virtual ~Allocator();
    virtual void* allocate(size_t size, const char* info);
    virtual void deallocate(void* memory);
};

template <class T> class Array
{
private:
    bool update(int newSize, bool keepContents, bool allowShrink, bool exact);

    template <class V> static const V& max2(const V& a, const V& b)
    {
        return a >= b ? a : b;
    }

    template <class V> static const V& min2(const V& a, const V& b)
    {
        return a <= b ? a : b;
    }

    Allocator* m_allocator;
    T* m_data;
    int m_capacity;
    int m_size;
};

// src: PDB 1.10.155 0x1428f5bd0
template <class T> bool Array<T>::update(int newSize, bool keepContents, bool allowShrink, bool exact)
{
    if (newSize == 0 && allowShrink)
    {
        if (m_data)
            m_allocator->deallocate((char*)m_data - 16);
        m_data = 0;
        m_capacity = 0;
        m_size = 0;
        return true;
    }
    if (newSize > m_capacity || (allowShrink && newSize < m_capacity))
    {
        int capacity = exact ? newSize : max2(16, newSize * 2);
        void* memory = m_allocator->allocate(capacity * sizeof(T) + 16, 0);
        if (!memory)
            throw OutOfMemoryException();
        T* data = (T*)((char*)memory + 16);
        *(int*)memory = capacity;
        m_capacity = capacity;
        if (data)
        {
            if (m_data)
            {
                if (keepContents && m_size)
                {
                    int count = min2(m_size, newSize);
                    T* source = m_data;
                    for (int i = 0; i < count; i++)
                        data[i] = source[i];
                }
                if (m_data)
                    m_allocator->deallocate((char*)m_data - 16);
            }
            m_data = data;
        }
    }
    m_size = newSize;
    return true;
}

template bool Array<RuntimeSpatialSubdivision<Allocator>::Node>::update(int newSize, bool keepContents, bool allowShrink, bool exact);
}
}   // namespace f4m_1428f5bd0

// @f4 0x1428f5d30
namespace f4m_1428f5d30 {
// Resizes an Umbra array of data offsets: frees it on a shrink to zero, otherwise reallocates (exact or doubled,
// at least 16) when growing or when shrinking is allowed, optionally keeping the old contents; throws when out of memory.

namespace Umbra
{
class DataPtr
{
public:
    DataPtr() : m_offset(0) {}

    unsigned int m_offset;
};

class OutOfMemoryException
{
};

class Allocator
{
public:
    virtual ~Allocator();
    virtual void* allocate(size_t size, const char* info);
    virtual void deallocate(void* memory);
};

template <class T> class Array
{
private:
    bool update(int newSize, bool keepContents, bool allowShrink, bool exact);

    template <class V> static const V& max2(const V& a, const V& b)
    {
        return a >= b ? a : b;
    }

    template <class V> static const V& min2(const V& a, const V& b)
    {
        return a <= b ? a : b;
    }

    Allocator* m_allocator;
    T* m_data;
    int m_capacity;
    int m_size;
};

// src: PDB 1.10.155 0x1428f5d30
template <class T> bool Array<T>::update(int newSize, bool keepContents, bool allowShrink, bool exact)
{
    if (newSize == 0 && allowShrink)
    {
        if (m_data)
            m_allocator->deallocate((char*)m_data - 16);
        m_data = 0;
        m_capacity = 0;
        m_size = 0;
        return true;
    }
    if (newSize > m_capacity || (allowShrink && newSize < m_capacity))
    {
        int capacity = exact ? newSize : max2(16, newSize * 2);
        void* memory = m_allocator->allocate(capacity * sizeof(T) + 16, 0);
        if (!memory)
            throw OutOfMemoryException();
        *(int*)memory = capacity;
        T* data = (T*)((char*)memory + 16);
        for (int i = 0; i < capacity; i++)
            new (&data[i]) T();
        m_capacity = capacity;
        if (data)
        {
            if (m_data)
            {
                if (keepContents && m_size)
                {
                    int count = min2(m_size, newSize);
                    T* source = m_data;
                    for (int i = 0; i < count; i++)
                        data[i] = source[i];
                }
                if (m_data)
                    m_allocator->deallocate((char*)m_data - 16);
            }
            m_data = data;
        }
    }
    m_size = newSize;
    return true;
}

template bool Array<DataPtr>::update(int newSize, bool keepContents, bool allowShrink, bool exact);
}
}   // namespace f4m_1428f5d30

// @f4 0x1428f5eb0
namespace f4m_1428f5eb0 {
// Resizes an Umbra array of portals (four-integer cells) (kept contents copied by the copy helper): frees it on a shrink to zero,
// otherwise reallocates (exact or doubled, at least 16) when growing or when shrinking is allowed; throws when out of memory.

namespace Umbra
{
class Portal
{
public:
    Portal() : a(0), b(0), c(0), d(0) {}

    int a;
    int b;
    int c;
    int d;
};

void FUN_1428e9330(Portal* destination, const Portal* source, int count);

class OutOfMemoryException
{
};

class Allocator
{
public:
    virtual ~Allocator();
    virtual void* allocate(size_t size, const char* info);
    virtual void deallocate(void* memory);
};

template <class T> inline const T& max2(const T& a, const T& b)
{
    return a >= b ? a : b;
}

template <class T> inline const T& min2(const T& a, const T& b)
{
    return a <= b ? a : b;
}

template <class T> class Array
{
private:
    bool update(int newSize, bool keepContents, bool allowShrink, bool exact);

    Allocator* m_allocator;
    T* m_data;
    int m_capacity;
    int m_size;
};

// src: PDB 1.10.155 0x1428f5eb0 (Umbra::Array<Umbra::Portal>::update; layout from CK recipe umb-resize12_360b)
template <class T> bool Array<T>::update(int newSize, bool keepContents, bool allowShrink, bool exact)
{
    if (newSize == 0 && allowShrink)
    {
        if (m_data)
            m_allocator->deallocate((char*)m_data - 16);
        m_data = 0;
        m_capacity = 0;
        m_size = 0;
        return true;
    }
    if (newSize > m_capacity || (allowShrink && newSize < m_capacity))
    {
        int capacity = exact ? newSize : max2(16, newSize * 2);
        void* memory = m_allocator->allocate(capacity * sizeof(T) + 16, 0);
        if (!memory)
            throw OutOfMemoryException();
        *(int*)memory = capacity;
        T* data = (T*)((char*)memory + 16);
        for (int i = 0; i < capacity; i++)
            new (&data[i]) T();
        m_capacity = capacity;
        if (data)
        {
            if (m_data)
            {
                if (keepContents && m_size)
                {
                    FUN_1428e9330(data, m_data, min2(m_size, newSize));
                }
                if (m_data)
                    m_allocator->deallocate((char*)m_data - 16);
            }
            m_data = data;
        }
    }
    m_size = newSize;
    return true;
}

template bool Array<Portal>::update(int newSize, bool keepContents, bool allowShrink, bool exact);
}
}   // namespace f4m_1428f5eb0
