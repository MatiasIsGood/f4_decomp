// src/f4staging/f4blk_1428f0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <float.h>
#include <stddef.h>

// @f4 0x1428f3060
namespace f4m_1428f3060 {
// Resets an Umbra array of empty tiles to a new size without keeping its contents (reallocated to exactly that
// size when it does not fit); throws when out of memory.

struct BoundsRecord;
BoundsRecord* ConstructBoundsRecords(void* array, void* memory, int count);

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

void FUN_1428e9150(RuntimeTomeGenerator::EmptyTile* destination, const RuntimeTomeGenerator::EmptyTile* source, int count);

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
public:
    bool reset(int newSize);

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
        T* data = (T*)ConstructBoundsRecords(this, memory, capacity);
        m_capacity = capacity;
        if (data)
        {
            if (m_data)
            {
                if (keepContents && m_size)
                {
                    FUN_1428e9150(data, m_data, min2(m_size, newSize));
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

// src: PDB 1.10.155 0x1428f3060
template <class T> bool Array<T>::reset(int newSize)
{
    return update(newSize, false, false, true);
}

template bool Array<RuntimeTomeGenerator::EmptyTile>::reset(int newSize);
}
}   // namespace f4m_1428f3060

// @f4 0x1428f3100
namespace f4m_1428f3100 {
// Resets an Umbra array of external portals to a new size without keeping its contents (reallocated to exactly that
// size when it does not fit); throws when out of memory.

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
public:
    bool reset(int newSize);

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

// src: PDB 1.10.155 0x1428f3100
template <class T> bool Array<T>::reset(int newSize)
{
    return update(newSize, false, false, true);
}

template bool Array<RuntimeTomeGenerator::ExternalPortal>::reset(int newSize);
}
}   // namespace f4m_1428f3100

// @f4 0x1428f31e0
namespace f4m_1428f31e0 {
// Resets an Umbra array of generator tiles to a new size without keeping its contents (reallocated to exactly that
// size when it does not fit); throws when out of memory.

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
public:
    bool reset(int newSize);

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

// src: PDB 1.10.155 0x1428f31e0
template <class T> bool Array<T>::reset(int newSize)
{
    return update(newSize, false, false, true);
}

template bool Array<RuntimeTomeGenerator::GeneratorTile>::reset(int newSize);
}
}   // namespace f4m_1428f31e0

// @f4 0x1428f32c0
namespace f4m_1428f32c0 {
namespace Umbra {

class OutOfMemoryException {
};

class Allocator {
public:
    virtual ~Allocator();
    virtual void* allocate(size_t size, const char* info);
    virtual void deallocate(void* ptr);
};

struct Element {
    uint64_t a;
    uint64_t b;
    uint64_t c;
};

// The block header in front of an array allocation.
struct ArrayHeader {
    int count;        // 00
    int unk04;        // 04
    uint64_t unk08;   // 08
};

class ElementArray {
public:
    bool FUN_1428f32c0(int count);

    Allocator* m_allocator;   // 00
    Element* m_data;          // 08
    int m_capacity;           // 10
    int m_size;               // 14
};

// Grows the storage to hold count elements (keeping no contents) and sets the size.
bool ElementArray::FUN_1428f32c0(int count) {
    if (count > m_capacity) {
        ArrayHeader* header = static_cast<ArrayHeader*>(m_allocator->allocate(count * sizeof(Element) + sizeof(ArrayHeader), 0));
        if (!header)
            throw OutOfMemoryException();
        header->count = count;
        m_capacity = count;
        Element* newData = reinterpret_cast<Element*>(header + 1);
        if (newData) {
            if (m_data)
                m_allocator->deallocate(reinterpret_cast<ArrayHeader*>(m_data) - 1);
            m_data = newData;
        }
    }
    m_size = count;
    return true;
}

}
}   // namespace f4m_1428f32c0

// @f4 0x1428f3350
namespace f4m_1428f3350 {
// Resets an Umbra array of k-d tree splits to a new size without keeping its contents (reallocated to exactly that
// size when it does not fit); throws when out of memory.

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
public:
    bool reset(int newSize);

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

// src: PDB 1.10.155 0x1428f3350
template <class T> bool Array<T>::reset(int newSize)
{
    return update(newSize, false, false, true);
}

template bool Array<RuntimeSpatialSubdivision<Allocator>::KDSplit>::reset(int newSize);
}
}   // namespace f4m_1428f3350

// @f4 0x1428f33e0
namespace f4m_1428f33e0 {
// Resets an Umbra array of k-d tree nodes to a new size without keeping its contents (reallocated to exactly that
// size when it does not fit); throws when out of memory.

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
public:
    bool reset(int newSize);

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

// src: PDB 1.10.155 0x1428f33e0
template <class T> bool Array<T>::reset(int newSize)
{
    return update(newSize, false, false, true);
}

template bool Array<RuntimeSpatialSubdivision<Allocator>::Node>::reset(int newSize);
}
}   // namespace f4m_1428f33e0

// @f4 0x1428f3470
namespace f4m_1428f3470 {
// Resets an Umbra array of data offsets to a new size without keeping its contents (reallocated to exactly that
// size when it does not fit); throws when out of memory.

namespace Umbra
{
class DataPtr
{
public:
    DataPtr();

    unsigned int m_offset;
};

inline DataPtr::DataPtr() : m_offset(0)
{
}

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
public:
    bool reset(int newSize);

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

// src: PDB 1.10.155 0x1428f3470
template <class T> bool Array<T>::reset(int newSize)
{
    return update(newSize, false, false, true);
}

template bool Array<DataPtr>::reset(int newSize);
}
}   // namespace f4m_1428f3470

// @f4 0x1428f3530
namespace f4m_1428f3530 {
// Resets an Umbra array of portals to a new size without keeping its contents (reallocated to exactly that
// size when it does not fit); throws when out of memory.

namespace Umbra
{
class Portal
{
public:
    Portal();

    int a;
    int b;
    int c;
    int d;
};

inline Portal::Portal() : a(0), b(0), c(0), d(0)
{
}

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

template <class T> class Array
{
public:
    bool reset(int newSize);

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

// src: PDB 1.10.155 0x1428f3530
template <class T> bool Array<T>::reset(int newSize)
{
    return update(newSize, false, false, true);
}

template bool Array<Portal>::reset(int newSize);
}
}   // namespace f4m_1428f3530

// @f4 0x1428f35f0
namespace f4m_1428f35f0 {
// Grows an Umbra array of integers to a new size, keeping its contents (capacity doubled, at least 16);
// throws when out of memory.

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
public:
    bool resize(int newSize);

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

// src: PDB 1.10.155 0x1428f35f0
template <class T> bool Array<T>::resize(int newSize)
{
    return update(newSize, true, false, false);
}

template bool Array<int>::resize(int newSize);
}
}   // namespace f4m_1428f35f0

// @f4 0x1428f36f0
namespace f4m_1428f36f0 {
// Grows an Umbra array of unsigned integers to a new size, keeping its contents (capacity doubled, at least 16);
// throws when out of memory.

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
public:
    bool resize(int newSize);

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

// src: PDB 1.10.155 0x1428f36f0
template <class T> bool Array<T>::resize(int newSize)
{
    return update(newSize, true, false, false);
}

template bool Array<unsigned int>::resize(int newSize);
}
}   // namespace f4m_1428f36f0

// @f4 0x1428f37f0
namespace f4m_1428f37f0 {
// Grows an Umbra array of integer pointers to a new size, keeping its contents (capacity doubled, at least 16);
// throws when out of memory.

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
public:
    bool resize(int newSize);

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

// src: PDB 1.10.155 0x1428f37f0
template <class T> bool Array<T>::resize(int newSize)
{
    return update(newSize, true, false, false);
}

template bool Array<int*>::resize(int newSize);
}
}   // namespace f4m_1428f37f0

// @f4 0x1428f38f0
namespace f4m_1428f38f0 {
// Grows an Umbra array of k-d tree nodes to a new size, keeping its contents (capacity doubled, at least 16);
// throws when out of memory.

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
public:
    bool resize(int newSize);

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

// src: PDB 1.10.155 0x1428f38f0
template <class T> bool Array<T>::resize(int newSize)
{
    return update(newSize, true, false, false);
}

template bool Array<RuntimeSpatialSubdivision<Allocator>::Node>::resize(int newSize);
}
}   // namespace f4m_1428f38f0

// @f4 0x1428f39f0
namespace f4m_1428f39f0 {
// Grows an Umbra array of portals to a new size, keeping its contents (capacity doubled, at least 16);
// throws when out of memory.

namespace Umbra
{
class Portal
{
public:
    Portal();

    int a;
    int b;
    int c;
    int d;
};

inline Portal::Portal() : a(0), b(0), c(0), d(0)
{
}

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

template <class T> class Array
{
public:
    bool resize(int newSize);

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

// src: PDB 1.10.155 0x1428f39f0
template <class T> bool Array<T>::resize(int newSize)
{
    return update(newSize, true, false, false);
}

template bool Array<Portal>::resize(int newSize);
}
}   // namespace f4m_1428f39f0

// @f4 0x1428f3b10
namespace f4m_1428f3b10 {
namespace Umbra
{

struct AABB
{
    float minCoord[3];
    float maxCoord[3];
};

struct SplitTileEntry
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    AABB bounds;
};

struct RuntimeTomeGenerator
{
    // src: reasoned name (Umbra::RuntimeTomeGenerator split-plane selection on an axis, ordered between resize and store)
    bool selectSplit(const int* indices, int count, const AABB& bounds, int axis, float& bestSplit, bool& separated);

private:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    SplitTileEntry** items;
};

}

// src: reasoned name (Umbra::RuntimeTomeGenerator split-plane selection on an axis, ordered between resize and store)
bool Umbra::RuntimeTomeGenerator::selectSplit(const int* indices, int count, const AABB& bounds, int axis, float& bestSplit, bool& separated)
{
    separated = true;

    float center[3];
    center[0] = (bounds.maxCoord[0] + bounds.minCoord[0]) * 0.5f;
    center[1] = (bounds.maxCoord[1] + bounds.minCoord[1]) * 0.5f;
    center[2] = (bounds.maxCoord[2] + bounds.minCoord[2]) * 0.5f;

    float split = center[axis];
    bestSplit = split;

    // Test whether the bounds center cleanly separates all items along this axis.
    bool ok = false;
    {
        int left = 0;
        int right = 0;
        int i = 0; // Q14: explicit pre-branch init + pointer walk matches 32-bit loop counter and avoids widening
        bool straddles = false;
        if (count > 0)
        {
            SplitTileEntry** localItems = items; // Q14: caching items inside the guard loads from rcx rather than rsi
            const int* p = indices;
            do
            {
                SplitTileEntry* item = localItems[*p];
                if (item->bounds.maxCoord[axis] <= split)
                    ++left;
                else if (item->bounds.minCoord[axis] >= split)
                    ++right;
                else
                {
                    straddles = true;
                    break;
                }
                ++i;
                ++p;
            } while (i < count);
        }
        if (!straddles && left != 0 && right != 0)
            ok = true;
    }

    if (!ok)
    {
        separated = false;
        bool found = false;
        int bestDiff = 0x7fffffff;

        // Fall back to trying each item's max coordinate as a clean split plane, picking the most balanced one.
        for (int i = 0; i < count; ++i)
        {
            float candidateSplit = items[indices[i]]->bounds.maxCoord[axis];
            int left = 0;
            int right = 0;
            int j = 0; // Q14: explicit pre-branch init + pointer walk preserves the inner count guard and r8d/rcx regalloc
            bool straddles = false;
            if (count > 0)
            {
                const int* p = indices;
                do
                {
                    SplitTileEntry* item = items[*p];
                    if (item->bounds.maxCoord[axis] <= candidateSplit)
                        ++left;
                    else if (item->bounds.minCoord[axis] >= candidateSplit)
                        ++right;
                    else
                    {
                        straddles = true;
                        break;
                    }
                    ++j;
                    ++p;
                } while (j < count);
            }
            if (!straddles && left != 0 && right != 0)
            {
                int diff = 2 * left - count;
                if (diff < 0)
                    diff = -diff;
                if (left > 0 && left < count && diff < bestDiff)
                {
                    bestSplit = candidateSplit;
                    found = true;
                    bestDiff = diff;
                }
            }
        }

        if (!found)
            return false;
    }

    return true;
}
}   // namespace f4m_1428f3b10

// @f4 0x1428f3cc0
namespace f4m_1428f3cc0 {
namespace Umbra {
class ArrayAllocator {
public:
  virtual ~ArrayAllocator();
  virtual void *allocate(size_t bytes, const char *name) = 0;
  virtual void deallocate(void *storage) = 0;
};

template <class T> class Array {
public:
  ArrayAllocator *allocator;
  T *data;
  int capacity, count;
  const T &operator[](int index) const { return data[index]; }
};

template <class Owner> class RuntimeSpatialSubdivision {
public:
  struct Node {
    unsigned kind : 2;
    unsigned index : 30;
    unsigned payload;
  };
  struct KDSplit {
    unsigned axis : 2;
    unsigned offset : 30;
    float plane;
  };
  Owner *context;
  Array<Node> nodes;
  Array<KDSplit> splits;
  const KDSplit &split(int index) const { return splits[nodes[index].index]; }
};

struct Vector3 {
  float coords[3];
  Vector3(float x, float y, float z) {
    coords[0] = x;
    coords[1] = y;
    coords[2] = z;
  }
  Vector3(const Vector3 &v) {
    coords[0] = v.coords[0];
    coords[1] = v.coords[1];
    coords[2] = v.coords[2];
  }
  float operator[](int i) const { return coords[i]; }
  float &operator[](int i) { return coords[i]; }
};

struct AABB {
  Vector3 low, high;
  AABB() : low(FLT_MAX, FLT_MAX, FLT_MAX), high(-FLT_MAX, -FLT_MAX, -FLT_MAX) {}
  const Vector3 center() const {
    return Vector3((high.coords[0] + low.coords[0]) * 0.5f,
                   (high.coords[1] + low.coords[1]) * 0.5f,
                   (high.coords[2] + low.coords[2]) * 0.5f);
  }
};

struct QueueEntry {
  int index;
  AABB bounds;
  QueueEntry() {}
  QueueEntry &operator=(const QueueEntry &rhs) {
    index = rhs.index;
    bounds = rhs.bounds;
    return *this;
  }
  QueueEntry(int node, const AABB &box) : index(node), bounds(box) {}
};

struct AllocationHeader {
  int count;
  char alignment[12];
};

class OutOfMemoryException {};
extern ArrayAllocator *FUN_1428e39d0();

class NodeQueue;
NodeQueue *FUN_1428e4f30(NodeQueue *, ArrayAllocator *, int);
class NodeQueue {
public:
  ArrayAllocator *allocator;
  QueueEntry *data;
  int head, tail, count, capacity;

  NodeQueue(ArrayAllocator *owner, int size) {
    FUN_1428e4f30(this, owner, size);
  }
  ~NodeQueue() {
    if (data) {
      ArrayAllocator *owner = allocator;
      AllocationHeader *header = reinterpret_cast<AllocationHeader *>(data) - 1;
      for (int i = 0; i < header->count; ++i)
        data[i].~QueueEntry();
      owner->deallocate(header);
    }
  }
  void push(const QueueEntry &entry) {
    data[tail++] = entry;
    ++count;
    if (tail == capacity)
      tail = 0;
  }
  const QueueEntry &pop() {
    const QueueEntry &entry = data[head++];
    --count;
    if (head == capacity)
      head = 0;
    return entry;
  }
};

// @f4-second-body 0x1428e4f30
NodeQueue *FUN_1428e4f30(NodeQueue *queue, ArrayAllocator *owner, int size) {
  queue->allocator = owner;
  if (!queue->allocator)
    queue->allocator = FUN_1428e39d0();
  queue->head = 0;
  queue->tail = 0;
  queue->count = 0;
  queue->capacity = size;
  AllocationHeader *header =
      static_cast<AllocationHeader *>(queue->allocator->allocate(
          sizeof(AllocationHeader) + sizeof(QueueEntry) * size, 0));
  if (!header)
    throw OutOfMemoryException();
  header->count = size;
  QueueEntry *entries = reinterpret_cast<QueueEntry *>(header + 1);
  for (int i = 0; i < size; ++i)
    new (entries + i) QueueEntry;
  queue->data = entries;
  return queue;
}
} // namespace Umbra

using namespace Umbra;

template <class T> static inline const T &larger(const T &a, const T &b) {
  return a >= b ? a : b;
}
template <class T> static inline const T &smaller(const T &a, const T &b) {
  return a <= b ? a : b;
}

// @f4-second-body 0x1428f1d80
bool FUN_1428f1d80(Array<int> *cells, const int &value) {
  int old = cells->count;
  int size = cells->count + 1;
  if (size > cells->capacity) {
    int capacity = larger(16, 2 * size);
    AllocationHeader *header =
        static_cast<AllocationHeader *>(cells->allocator->allocate(
            sizeof(AllocationHeader) + sizeof(int) * capacity, 0));
    if (!header)
      throw OutOfMemoryException();
    header->count = capacity;
    int *data = reinterpret_cast<int *>(header + 1);
    cells->capacity = capacity;
    if (data) {
      if (cells->data) {
        if (cells->count) {
          const int *src = cells->data;
          int n = smaller(cells->count, size);
          for (int i = 0; i < n; ++i)
            data[i] = src[i];
        }
        if (cells->data)
          cells->allocator->deallocate(
              reinterpret_cast<AllocationHeader *>(cells->data) - 1);
      }
      cells->data = data;
    }
  }
  cells->count = size;
  cells->data[old] = value;
  return true;
}
typedef RuntimeSpatialSubdivision<ArrayAllocator> Tree;

extern void FUN_1428ed610(const Tree *, int, int &, int &);
extern void FUN_1428e20b0(unsigned *, const unsigned *, int);

// Leaf tags set both bits in the packed split axis array.
static inline void writeLeaf(unsigned *words, int index) {
  int bit = index * 2;
  int offset = bit >> 5;
  unsigned shifted = 3u << (bit & 31);
  unsigned &word = words[offset];
  unsigned clear = ~shifted;
  word &= clear;
  word |= shifted;
}
static inline void writeAxis(unsigned *words, int index, unsigned axis) {
  int bit = index * 2;
  int offset = bit >> 5;
  int shift = bit & 31;
  words[offset] = (words[offset] & ~(3u << shift)) | (axis << shift);
}

// Serialize nodes in breadth-first order and build the lookup table after the
// axis words.
bool FUN_1428f3cc0(const Tree *tree, int &nodeCount, unsigned *words,
                   float *planes, Array<int> *cells, const AABB &bounds) {
  int index = 0;
  int nodes = 0, splits = 0;
  switch (tree->nodes[0].kind) {
  case 0:
    nodes = splits = 1;
    FUN_1428ed610(tree, 1, nodes, splits);
    FUN_1428ed610(tree, tree->split(0).offset + 1, nodes, splits);
    break;
  case 1:
    nodes = 1;
    FUN_1428ed610(tree, 1, nodes, splits);
    FUN_1428ed610(tree, (tree->nodes[0].index >> 2) + 1, nodes, splits);
    break;
  case 2:
    nodes = 1;
    break;
  }
  NodeQueue queue(tree->context, (nodes + 1) / 2);
  if (!queue.data)
    return false;
  queue.push(QueueEntry(0, bounds));
  while (queue.count) {
    QueueEntry entry = queue.pop();
    if (tree->nodes[entry.index].kind == 2) {
      if (cells)
        FUN_1428f1d80(cells, int(tree->nodes[entry.index].payload));
      writeLeaf(words, index);
      *planes++ = 0.0f;
    } else if (tree->nodes[entry.index].kind == 1) {
      if (cells)
        FUN_1428f1d80(cells, int(tree->nodes[entry.index].payload));
      int axis = tree->nodes[entry.index].index & 3;
      writeAxis(words, index, axis);
      int left = entry.index + 1;
      int right = entry.index + 1 + (tree->nodes[entry.index].index >> 2);
      AABB a = entry.bounds, b = entry.bounds;
      a.high[axis] = entry.bounds.center()[axis];
      b.low[axis] = entry.bounds.center()[axis];
      queue.push(QueueEntry(left, a));
      queue.push(QueueEntry(right, b));
      *planes++ = entry.bounds.center()[axis];
    } else if (tree->nodes[entry.index].kind == 0) {
      if (cells)
        FUN_1428f1d80(cells, int(tree->nodes[entry.index].payload));
      int axis = tree->splits[tree->nodes[entry.index].index].axis;
      writeAxis(words, index, axis);
      int left = entry.index + 1;
      int right =
          entry.index + 1 + tree->splits[tree->nodes[entry.index].index].offset;
      AABB a = entry.bounds, b = entry.bounds;
      float plane = tree->splits[tree->nodes[entry.index].index].plane;
      a.high[axis] = plane;
      b.low[axis] = plane;
      queue.push(QueueEntry(left, a));
      queue.push(QueueEntry(right, b));
      *planes++ = tree->splits[tree->nodes[entry.index].index].plane;
    }
    ++index;
  }
  nodeCount = index;
  FUN_1428e20b0(words + ((nodes * 2 + 31) >> 5), words, nodes);
  return true;
}
}   // namespace f4m_1428f3cc0
