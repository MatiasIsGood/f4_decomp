// src/f4staging/f4blk_1428f0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <stddef.h>
#include <string.h>

// @f4 0x1428f2000
namespace f4m_1428f2000 {
namespace Umbra
{
// src: RTTI
class OutOfMemoryException {};

class Allocator
{
public:
    virtual ~Allocator();
    virtual void* allocate(size_t bytes, const char* info);
    virtual void deallocate(void* memory);
};

class RuntimeTomeGenerator
{
public:
    struct PortalCoordinatePair
    {
        int x;
        int y;
    };

    struct PortalBounds
    {
        PortalBounds& operator=(const PortalBounds& other)
        {
            minCoord = other.minCoord;
            maxCoord = other.maxCoord;
            return *this;
        }

        PortalCoordinatePair minCoord;
        PortalCoordinatePair maxCoord;
    };

    struct ExternalPortal
    {
        ExternalPortal()
        {
            bounds.minCoord.x = 0x7fffffff;
            bounds.minCoord.y = 0x7fffffff;
            bounds.maxCoord.x = -0x7fffffff;
            bounds.maxCoord.y = -0x7fffffff;
        }

        int uiUnknown00;
        int uiUnknown04;
        PortalBounds bounds;
        int uiUnknown18;
    };
};

template <class T>
class Array
{
public:
    bool pushBack(const T& item);

private:
    Allocator* m_allocator;
    T* m_data;
    int m_capacity;
    int m_size;
};
}

void FUN_1428e91c0(Umbra::RuntimeTomeGenerator::ExternalPortal* destination,
                   const Umbra::RuntimeTomeGenerator::ExternalPortal* source, int count);

// src: reasoned (Umbra::Array<T>::pushBack, appending an ExternalPortal element)
template <>
bool Umbra::Array<Umbra::RuntimeTomeGenerator::ExternalPortal>::pushBack(
    const Umbra::RuntimeTomeGenerator::ExternalPortal& item)
{
    typedef Umbra::RuntimeTomeGenerator::ExternalPortal Portal;
    const int newSize = m_size + 1;
    const int oldSize = m_size;
    if (newSize > m_capacity)
    {
        const int doubled = newSize * 2;
        int minimum = 16;
        const int& capacity = minimum >= doubled ? minimum : doubled;
        const int newCapacity = capacity;
        const size_t headerSize = 16;
        char* block = static_cast<char*>(m_allocator->allocate(
            newCapacity * sizeof(Portal) + headerSize, 0));
        if (!block)
            throw Umbra::OutOfMemoryException();

        *reinterpret_cast<int*>(block) = newCapacity;
        Portal* replacement = reinterpret_cast<Portal*>(block + headerSize);
        for (int i = 0; i < newCapacity; ++i)
            new (replacement + i) Portal;

        m_capacity = newCapacity;
        if (replacement)
        {
            if (m_data)
            {
                if (m_size)
                {
                    const int& count = m_size <= newSize ? m_size : newSize;
                    FUN_1428e91c0(replacement, m_data, count);
                }
                if (m_data)
                    m_allocator->deallocate(reinterpret_cast<char*>(m_data) - headerSize);
            }
            m_data = replacement;
        }
    }

    m_size = newSize;
    m_data[oldSize] = item;
    return true;
}
}   // namespace f4m_1428f2000

// @f4 0x1428f2170
namespace f4m_1428f2170 {
struct ValueRecord48_1428f2170
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

struct RecordArray_1428f2170
{
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    int32_t count;
};

bool FUN_1428f57a0(RecordArray_1428f2170* array, int32_t newCount, uint8_t flag, int32_t extra, uint8_t init);

bool FUN_1428f2170(RecordArray_1428f2170* array, const ValueRecord48_1428f2170* value)
{
    int32_t index = array->count;
    FUN_1428f57a0(array, index + 1, 1, 0, 0);
    ValueRecord48_1428f2170* slot = (ValueRecord48_1428f2170*)((char*)0 + 0);
    slot = reinterpret_cast<ValueRecord48_1428f2170*>(array->unk08) + index;
    slot->unk00 = value->unk00;
    slot->unk08 = value->unk08;
    slot->unk10 = value->unk10;
    slot->unk18 = value->unk18;
    slot->unk20 = value->unk20;
    slot->unk28 = value->unk28;
    return true;
}
}   // namespace f4m_1428f2170

// @f4 0x1428f21f0
namespace f4m_1428f21f0 {
// Appends one element to an Umbra array of heap blocks, growing it (doubled, at least 16) when full;
// throws when out of memory.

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
public:
    bool pushBack(const T& element);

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

// src: PDB 1.10.155 0x1428f21f0
template <class T> bool Array<T>::pushBack(const T& element)
{
    int index = m_size;
    update(m_size + 1, true, false, false);
    m_data[index] = element;
    return true;
}

template bool Array<RuntimeStructBuilder::HeapBlock>::pushBack(const RuntimeStructBuilder::HeapBlock& element);
}
}   // namespace f4m_1428f21f0

// @f4 0x1428f2310
namespace f4m_1428f2310 {
// Appends one element to an Umbra array of k-d tree splits, growing it (doubled, at least 16) when full;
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
    bool pushBack(const T& element);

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

// src: PDB 1.10.155 0x1428f2310
template <class T> bool Array<T>::pushBack(const T& element)
{
    int index = m_size;
    update(m_size + 1, true, false, false);
    m_data[index] = element;
    return true;
}

template bool Array<RuntimeSpatialSubdivision<Allocator>::KDSplit>::pushBack(const RuntimeSpatialSubdivision<Allocator>::KDSplit& element);
}
}   // namespace f4m_1428f2310

// @f4 0x1428f2430
namespace f4m_1428f2430 {
namespace Umbra
{
class OutOfMemoryException
{
};

class Allocator
{
public:
    virtual ~Allocator();
    virtual void* allocate(size_t bytes, const char* info);
    virtual void deallocate(void* allocation);
};

class Portal
{
public:
    Portal()
        : m_unk00(0)
        , m_unk04(0)
        , m_unk08(0)
        , m_unk0C(0)
    {
    }

    uint32_t m_unk00;
    uint32_t m_unk04;
    uint32_t m_unk08;
    uint32_t m_unk0C;
};

template <class T>
inline const T& min(const T& a, const T& b)
{
    return a <= b ? a : b;
}

template <class T>
inline const T& max(const T& a, const T& b)
{
    return a <= b ? b : a;
}

class Base
{
protected:
    template <class T>
    T* newArray(void* mem, int count)
    {
        const size_t headerSize = 16;
        *reinterpret_cast<int*>(mem) = count;
        T* ptr = reinterpret_cast<T*>(reinterpret_cast<char*>(mem) + headerSize);
        // Q14: Guarding the signed count in a ptrdiff_t local before the != 0 countdown loop keeps
        // the signed jle entry check and dec/jne back-edge while matching the rbx/rdi/rbp/r12 assignment.
        ptrdiff_t remaining = count;
        if (remaining > 0)
        {
            for (T* slot = ptr; remaining != 0; --remaining, ++slot)
                new (slot) T;
        }
        return ptr;
    }

    template <class T>
    void deleteArray(T* ptr)
    {
        const size_t headerSize = 16;
        if (ptr)
            m_allocator->deallocate(reinterpret_cast<char*>(ptr) - headerSize);
    }

    Allocator* m_allocator;
};
}

void FUN_1428e9330(Umbra::Portal* destination, const Umbra::Portal* source, int count);

namespace Umbra
{
template <class T>
class Array : public Base
{
public:
    bool pushBack(const T& elem);

private:
    bool update(int newSize, bool copy, bool shrink, bool exact)
    {
        if (newSize == 0 && shrink)
        {
            deleteArray(m_data);
            m_data = 0;
            m_capacity = 0;
            m_size = 0;
            return true;
        }
        if (newSize > m_capacity || (shrink && newSize < m_capacity))
        {
            int newCap;
            if (exact)
            {
                newCap = newSize;
            }
            else
            {
                int dblCap = newSize * 2;
                int minCap = 16;
                newCap = max(dblCap, minCap);
            }
            const size_t headerSize = 16;
            void* mem = m_allocator->allocate(newCap * sizeof(T) + headerSize, 0);
            if (!mem)
                throw OutOfMemoryException();
            T* newData = newArray<T>(mem, newCap);
            m_capacity = newCap;
            if (newData)
            {
                if (m_data)
                {
                    if (copy && m_size)
                        FUN_1428e9330(newData, m_data, min(m_size, newSize));
                    deleteArray(m_data);
                }
                m_data = newData;
            }
        }
        m_size = newSize;
        return true;
    }

    T* m_data;
    int m_capacity;
    int m_size;
};

// src: reasoned (alphabetical sibling of Umbra::Array<Portal>::reset/resize/update at 0x1428f3530/0x1428f39f0/0x1428f5eb0)
template <>
bool Array<Portal>::pushBack(const Portal& elem)
{
    int oldSize = m_size;
    if (update(m_size + 1, true, false, false))
    {
        m_data[oldSize] = elem;
        return true;
    }
    return false;
}
}
}   // namespace f4m_1428f2430

// @f4 0x1428f25e0
namespace f4m_1428f25e0 {
namespace Umbra
{

class OutOfMemoryException // src: PDB 1.10.155
{
};

class MemoryAllocator // src: reasoned (Umbra::Allocator)
{
public:
    virtual ~MemoryAllocator();
    virtual void* allocate(unsigned __int64 size, unsigned int alignment);
    virtual void deallocate(void* memory);
};

// Umbra::Hash<int, int>  // src: PDB 1.10.155
class Hash
{
public:
    struct Entry
    {
        int next;          // 0x00
        unsigned int hash; // 0x04
        int value;         // 0x08
    };

    MemoryAllocator* m_allocator; // 0x00
    int* m_buckets;               // 0x08
    Entry* m_entries;             // 0x10
    int m_numUsed;                // 0x18
    int m_numSlots;               // 0x1c

    bool rehash(unsigned __int64 size);
};

} // namespace Umbra

bool Umbra::Hash::rehash(unsigned __int64 size) // src: PDB 1.10.155
{
    if (size == 0)
    {
        size = 2 * m_numSlots;
        if (size < 4)
            size = 4;
    }

    Umbra::Hash::Entry* newEntries = 0;
    int* newBuckets = 0;
    try
    {
        Umbra::MemoryAllocator* allocator = m_allocator;
        int* memory = (int*)allocator->allocate(12 * size + 16, 0);
        if (!memory)
            throw Umbra::OutOfMemoryException();
        *memory = (int)size;
        newEntries = (Umbra::Hash::Entry*)(memory + 4);

        memory = (int*)m_allocator->allocate(4 * size + 16, 0);
        if (!memory)
            throw Umbra::OutOfMemoryException();
        *memory = (int)size;
        newBuckets = memory + 4;

        size_t entryBytes = 12 * size;
        memset(newEntries, 0, entryBytes);
        memset(newBuckets, 0, 4 * size);

        for (int i = 0; i < (int)size; ++i)
        {
            newEntries[i].next = -1;
            newBuckets[i] = -1;
        }

        int copied = 0;
        if (m_numSlots != 0)
        {
            for (int slot = 0; slot < m_numSlots; ++slot)
            {
                int index = m_buckets[slot];
                if (index != -1)
                {
                    unsigned int mask = (unsigned int)size - 1;
                    do
                    {
                        unsigned int hash = m_entries[index].hash;
                        unsigned int bucket = (hash + (hash >> 10) + (hash >> 20) + (hash >> 5)) & mask;
                        newEntries[copied].hash = hash;
                        newEntries[copied].value = m_entries[index].value;
                        newEntries[copied].next = newBuckets[bucket];
                        newBuckets[bucket] = copied;
                        ++copied;
                        index = m_entries[index].next;
                    } while (index != -1);
                }
            }

            if (m_buckets)
            {
                Umbra::MemoryAllocator* allocator = m_allocator;
                int* const oldBuckets = m_buckets - 4;
                allocator->deallocate(oldBuckets);
            }
            if (m_entries)
            {
                Umbra::MemoryAllocator* allocator = m_allocator;
                int* const oldEntries = (int*)m_entries - 4;
                allocator->deallocate(oldEntries);
            }
        }

        for (int i = copied; i < (int)size; ++i)
            newEntries[i].next = i + 1;
        ((Umbra::Hash::Entry*)((unsigned char*)newEntries + entryBytes))[-1].next = -1;

        m_numUsed = copied;
        m_buckets = newBuckets;
        m_entries = newEntries;
        m_numSlots = (int)size;
    }
    catch (Umbra::OutOfMemoryException)
    {
        // Q14: Keep the allocator and allocation header in separate locals as above.
        if (newBuckets)
        {
            Umbra::MemoryAllocator& allocator = *m_allocator;
            int* const& bucketHeader = newBuckets - 4;
            allocator.deallocate(bucketHeader);
        }
        if (newEntries)
        {
            Umbra::MemoryAllocator& allocator = *m_allocator;
            int* const& entryHeader = (int*)newEntries - 4;
            allocator.deallocate(entryHeader);
        }
        throw;
    }

    return true;
}
}   // namespace f4m_1428f25e0

// @f4 0x1428f28c0
namespace f4m_1428f28c0 {
namespace Umbra {
class Allocator;
}
class Umbra::Allocator {
public:
  virtual ~Allocator();
  virtual void *allocate(size_t, const char *) = 0;
  virtual void deallocate(void *) = 0;
};
namespace Umbra {
class OutOfMemoryException {};
template <class T> static T *allocateArray(Allocator *allocator, size_t count) {
  char *storage =
      static_cast<char *>(allocator->allocate(sizeof(T) * count + 16, 0));
  if (!storage)
    throw OutOfMemoryException();
  *reinterpret_cast<int *>(storage) = static_cast<int>(count);
  return reinterpret_cast<T *>(storage + 16);
}
template <class Key, class Value> class Hash {
  struct Entry {
    int next;
    Key key;
    Value value;
  };
  Allocator *m_allocator;
  int *m_hash;
  Entry *m_table;
  int m_firstFree;
  int m_size;
  template <class T> static void freeArray(Allocator *allocator, T *array) {
    char *base = reinterpret_cast<char *>(array) - 16;
    int count = *reinterpret_cast<int *>(base);
    for (int i = count; i > 0; --i)
      array[i - 1].~T();
    allocator->deallocate(base);
  }
  bool rehash(size_t);
};

// src: PC_PDB_2019 0x1428f28c0
template <> bool Hash<unsigned, int>::rehash(size_t newSize) {
  if (!newSize) {
    newSize = 2 * m_size;
    if (newSize < 4)
      newSize = 4;
  }
  Entry *table = 0;
  int *hash = 0;
  try {
    table = allocateArray<Entry>(m_allocator, newSize);
    hash = allocateArray<int>(m_allocator, newSize);
  } catch (OutOfMemoryException) {
    if (hash)
      freeArray(m_allocator, hash);
    if (table)
      freeArray(m_allocator, table);
    throw;
  }
  memset(table, 0, sizeof(Entry) * newSize);
  memset(hash, 0, sizeof(int) * newSize);
  for (int i = 0; i < static_cast<int>(newSize); ++i) {
    table[i].next = -1;
    hash[i] = -1;
  }
  int count = 0;
  if (m_size) {
    for (int i = 0; i < m_size; ++i) {
      for (int old = m_hash[i]; old != -1; old = m_table[old].next) {
        unsigned key = m_table[old].key;
        unsigned bucket = (key + (key >> 10) + (key >> 20) + (key >> 5)) &
                          (static_cast<unsigned>(newSize) - 1);
        table[count].key = m_table[old].key;
        table[count].value = m_table[old].value;
        table[count].next = hash[bucket];
        hash[bucket] = count++;
      }
    }
    if (m_hash)
      freeArray(m_allocator, m_hash);
    if (m_table)
      freeArray(m_allocator, m_table);
  }
  for (int i = count; i < static_cast<int>(newSize); ++i)
    table[i].next = i + 1;
  table[newSize - 1].next = -1;
  m_firstFree = count;
  m_hash = hash;
  m_table = table;
  m_size = static_cast<int>(newSize);
  return true;
}
} // namespace Umbra
}   // namespace f4m_1428f28c0

// @f4 0x1428f2ba0
namespace f4m_1428f2ba0 {
struct BlockAllocator {
    virtual bool Allocate(uint32_t, uint32_t) = 0;
    virtual bool Reallocate(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t) = 0;
    virtual void Deallocate(void* block) = 0;
};
struct BlockHolder {
    BlockAllocator* allocator;
    void* block;
    uint64_t field10;
    void FUN_1428f2ba0();
};
void BlockHolder::FUN_1428f2ba0() {
    if (block) allocator->Deallocate((char*)block - 0x10);
    memset(&block, 0, sizeof(void*) + sizeof(uint64_t));
}
}   // namespace f4m_1428f2ba0

// @f4 0x1428f2bd0
namespace f4m_1428f2bd0 {
// The managed block carries a 0x10-byte header before the data pointer handed out to callers.
struct IReleaseFunctor {
    virtual void allocate() = 0;
    virtual void reallocate() = 0;
    virtual void release(char* block) = 0;   // vtable slot +0x10
};

struct OwnedBlock {
    IReleaseFunctor* functor;   // +0x00
    char* data;                 // +0x08
    void* tail;                 // +0x10
};

// FUN_1428f2bd0: release the owned block if present, then clear both bookkeeping fields.
void FUN_1428f2bd0(OwnedBlock* self)
{
    if (self->data) {
        self->functor->release(self->data - 0x10);
    }
    memset(static_cast<char*>(static_cast<void*>(self)) + 8, 0, 16);
}
}   // namespace f4m_1428f2bd0

// @f4 0x1428f2c00
namespace f4m_1428f2c00 {
class BufferAllocator
{
public:
    virtual ~BufferAllocator();
    virtual void* Allocate(unsigned __int64 size);
    virtual void Free(void* block);
};

// A buffer whose block starts with a 0x10-byte header in front of the data pointer.
struct AllocatorBuffer
{
    BufferAllocator* allocator;
    char* data;
    unsigned __int64 size;
};

// src: reasoned name (frees the buffer block through its allocator and clears it)
void* AllocatorBuffer_Release_1428f2c00(AllocatorBuffer* buffer)
{
    if (buffer->data)
        buffer->allocator->Free(buffer->data - 0x10);
    buffer->data = 0;
    buffer->size = 0;
    return 0;
}
}   // namespace f4m_1428f2c00

// @f4 0x1428f2c30
namespace f4m_1428f2c30 {
class BufferAllocator
{
public:
    virtual ~BufferAllocator();
    virtual void* Allocate(unsigned __int64 size);
    virtual void Free(void* block);
};

// A buffer whose block starts with a 0x10-byte header in front of the data pointer.
struct AllocatorBuffer
{
    BufferAllocator* allocator;
    char* data;
    unsigned __int64 size;
};

// src: reasoned name (frees the buffer block through its allocator and clears it)
void* AllocatorBuffer_Release_1428f2c30(AllocatorBuffer* buffer)
{
    if (buffer->data)
        buffer->allocator->Free(buffer->data - 0x10);
    buffer->data = 0;
    buffer->size = 0;
    return 0;
}
}   // namespace f4m_1428f2c30

// @f4 0x1428f2c60
namespace f4m_1428f2c60 {
class BufferAllocator
{
public:
    virtual ~BufferAllocator();
    virtual void* Allocate(unsigned __int64 size);
    virtual void Free(void* block);
};

// A buffer whose block starts with a 0x10-byte header in front of the data pointer.
struct AllocatorBuffer
{
    BufferAllocator* allocator;
    char* data;
    unsigned __int64 size;
};

// src: reasoned name (frees the buffer block through its allocator and clears it)
void* AllocatorBuffer_Release_1428f2c60(AllocatorBuffer* buffer)
{
    if (buffer->data)
        buffer->allocator->Free(buffer->data - 0x10);
    buffer->data = 0;
    buffer->size = 0;
    return 0;
}
}   // namespace f4m_1428f2c60

// @f4 0x1428f2c90
namespace f4m_1428f2c90 {
class BufferAllocator
{
public:
    virtual ~BufferAllocator();
    virtual void* Allocate(unsigned __int64 size);
    virtual void Free(void* block);
};

// A buffer whose block starts with a 0x10-byte header in front of the data pointer.
struct AllocatorBuffer
{
    BufferAllocator* allocator;
    char* data;
    unsigned __int64 size;
};

// src: reasoned name (frees the buffer block through its allocator and clears it)
void* AllocatorBuffer_Release_1428f2c90(AllocatorBuffer* buffer)
{
    if (buffer->data)
        buffer->allocator->Free(buffer->data - 0x10);
    buffer->data = 0;
    buffer->size = 0;
    return 0;
}
}   // namespace f4m_1428f2c90

// @f4 0x1428f2cc0
namespace f4m_1428f2cc0 {
class BufferAllocator
{
public:
    virtual ~BufferAllocator();
    virtual void* Allocate(unsigned __int64 size);
    virtual void Free(void* block);
};

// A buffer whose block starts with a 0x10-byte header in front of the data pointer.
struct AllocatorBuffer
{
    BufferAllocator* allocator;
    char* data;
    unsigned __int64 size;
};

// src: reasoned name (frees the buffer block through its allocator and clears it)
void* AllocatorBuffer_Release_1428f2cc0(AllocatorBuffer* buffer)
{
    if (buffer->data)
        buffer->allocator->Free(buffer->data - 0x10);
    buffer->data = 0;
    buffer->size = 0;
    return 0;
}
}   // namespace f4m_1428f2cc0

// @f4 0x1428f2cf0
namespace f4m_1428f2cf0 {
class BufferAllocator
{
public:
    virtual ~BufferAllocator();
    virtual void* Allocate(unsigned __int64 size);
    virtual void Free(void* block);
};

// A buffer whose block starts with a 0x10-byte header in front of the data pointer.
struct AllocatorBuffer
{
    BufferAllocator* allocator;
    char* data;
    unsigned __int64 size;
};

// src: reasoned name (frees the buffer block through its allocator and clears it)
void* AllocatorBuffer_Release_1428f2cf0(AllocatorBuffer* buffer)
{
    if (buffer->data)
        buffer->allocator->Free(buffer->data - 0x10);
    buffer->data = 0;
    buffer->size = 0;
    return 0;
}
}   // namespace f4m_1428f2cf0

// @f4 0x1428f2d20
namespace f4m_1428f2d20 {
class BufferAllocator
{
public:
    virtual ~BufferAllocator();
    virtual void* Allocate(unsigned __int64 size);
    virtual void Free(void* block);
};

// A buffer whose block starts with a 0x10-byte header in front of the data pointer.
struct AllocatorBuffer
{
    BufferAllocator* allocator;
    char* data;
    unsigned __int64 size;
};

// src: reasoned name (frees the buffer block through its allocator and clears it)
void* AllocatorBuffer_Release_1428f2d20(AllocatorBuffer* buffer)
{
    if (buffer->data)
        buffer->allocator->Free(buffer->data - 0x10);
    buffer->data = 0;
    buffer->size = 0;
    return 0;
}
}   // namespace f4m_1428f2d20

// @f4 0x1428f2d50
namespace f4m_1428f2d50 {
class BufferAllocator
{
public:
    virtual ~BufferAllocator();
    virtual void* Allocate(unsigned __int64 size);
    virtual void Free(void* block);
};

// A buffer whose block starts with a 0x10-byte header in front of the data pointer.
struct AllocatorBuffer
{
    BufferAllocator* allocator;
    char* data;
    unsigned __int64 size;
};

// src: reasoned name (frees the buffer block through its allocator and clears it)
void* AllocatorBuffer_Release_1428f2d50(AllocatorBuffer* buffer)
{
    if (buffer->data)
        buffer->allocator->Free(buffer->data - 0x10);
    buffer->data = 0;
    buffer->size = 0;
    return 0;
}
}   // namespace f4m_1428f2d50

// @f4 0x1428f2d80
namespace f4m_1428f2d80 {
class BufferAllocator
{
public:
    virtual ~BufferAllocator();
    virtual void* Allocate(unsigned __int64 size);
    virtual void Free(void* block);
};

// A buffer whose block starts with a 0x10-byte header in front of the data pointer.
struct AllocatorBuffer
{
    BufferAllocator* allocator;
    char* data;
    unsigned __int64 size;
};

// src: reasoned name (frees the buffer block through its allocator and clears it)
void* AllocatorBuffer_Release_1428f2d80(AllocatorBuffer* buffer)
{
    if (buffer->data)
        buffer->allocator->Free(buffer->data - 0x10);
    buffer->data = 0;
    buffer->size = 0;
    return 0;
}
}   // namespace f4m_1428f2d80

// @f4 0x1428f2dd0
namespace f4m_1428f2dd0 {
struct Allocator
{
    virtual ~Allocator();
    virtual void* Allocate(size_t size, uint32_t flags);
};

struct Page
{
    uint8_t* base;
    uint8_t* cursor;
    uint32_t capacity;

    uint32_t Remaining() const
    {
        return capacity - static_cast<uint32_t>(cursor - base);
    }
};

struct Pages
{
    uint64_t allocationState;
    Page* data;
    uint32_t capacity;
    int32_t count;

    bool FUN_1428f21f0(const Page& page);
};

struct Arena
{
    Allocator* allocator;
    uint8_t arenaState[0x84];
    bool available;
    bool fixedCapacity;
    Pages pages;

    bool FUN_1428f2dd0(size_t required, size_t growth);
};

static inline uint8_t* AllocatePage(Allocator* allocator, size_t size)
{
    uint8_t* raw = static_cast<uint8_t*>(allocator->Allocate(size + 0x14, 0));
    if (!raw)
        return 0;
    uintptr_t alignedAddress = (reinterpret_cast<uintptr_t>(raw) + 0x13) & ~uintptr_t(0xf);
    uint8_t* aligned = reinterpret_cast<uint8_t*>(alignedAddress);
    reinterpret_cast<uint32_t*>(aligned)[-1] = static_cast<uint32_t>(aligned - raw);
    return aligned;
}

bool Arena::FUN_1428f2dd0(size_t required, size_t growth)
{
    if (!pages.count || pages.data[pages.count - 1].Remaining() < required)
    {
        if (fixedCapacity)
            return false;
        if (required <= growth)
            required += growth;

        Page page;
        page.base = AllocatePage(allocator, required);
        if (!page.base)
            return false;
        page.cursor = page.base;
        page.capacity = static_cast<uint32_t>(required);
        if (!pages.FUN_1428f21f0(page))
            return false;
    }

    available = true;
    return true;
}
}   // namespace f4m_1428f2dd0

// @f4 0x1428f2ea0
namespace f4m_1428f2ea0 {
namespace Umbra {

class Allocator_1428f2ea0 {
public:
    virtual ~Allocator_1428f2ea0();
    virtual void* allocate(size_t auiSize, const char* apInfo = 0);
};

template <class T>
class Array {
public:
    bool pushBack(const T& arItem);
    unsigned char pad00[0x18];
};

class RuntimeStructBuilder {
public:
    struct HeapBlock {
        char* pBase;
        char* pCurrent;
        uint32_t uiSize;
    };


    unsigned char pad00[0x8d];
    bool bHasHeap;
    unsigned char pad8e[0x2];
    Array<HeapBlock> kHeaps;
};

static inline char* allocAligned16(Allocator_1428f2ea0* apAllocator, size_t auiSize)
{
    char* pRaw = static_cast<char*>(apAllocator->allocate(auiSize + 0x14));
    if (!pRaw)
        return 0;
    char* pAligned = reinterpret_cast<char*>((reinterpret_cast<uintptr_t>(pRaw) + 0x13) & ~static_cast<uintptr_t>(0xf));
    reinterpret_cast<uint32_t*>(pAligned)[-1] = static_cast<uint32_t>(pAligned - pRaw);
    return pAligned;
}

}

// src: PC_PDB_2019 0x1428f2ea0
bool FUN_1428f2ea0(Umbra::RuntimeStructBuilder* apBuilder, Umbra::Allocator_1428f2ea0* apAllocator, size_t auiSize)
{
    if (auiSize < 0x40)
        return false;
    size_t uiHeapSize = auiSize - 0x40;
    Umbra::RuntimeStructBuilder::HeapBlock kBlock;
    kBlock.pBase = Umbra::allocAligned16(apAllocator, uiHeapSize);
    if (!kBlock.pBase)
        return false;
    kBlock.pCurrent = kBlock.pBase;
    kBlock.uiSize = static_cast<uint32_t>(uiHeapSize);
    if (!apBuilder->kHeaps.pushBack(kBlock))
        return false;
    apBuilder->bHasHeap = true;
    return true;
}
}   // namespace f4m_1428f2ea0

// @f4 0x1428f2f40
namespace f4m_1428f2f40 {
// Resets an Umbra array of integers to a new size without keeping its contents (reallocated to exactly that
// size when it does not fit); throws when out of memory.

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

// src: PDB 1.10.155 0x1428f2f40
template <class T> bool Array<T>::reset(int newSize)
{
    return update(newSize, false, false, true);
}

template bool Array<int>::reset(int newSize);
}
}   // namespace f4m_1428f2f40

// @f4 0x1428f2fd0
namespace f4m_1428f2fd0 {
class Allocator {
public:
    virtual void Unk00();
    virtual void* Allocate(size_t size, uint32_t flags);
    virtual void Free(void* memory);
};

struct CountedHeader {
    int32_t count;
    int32_t unk04;
    uint64_t unk08;
};

struct IntBuffer {
    bool FUN_1428f2fd0(int32_t count);

    Allocator* allocator;
    int32_t* data;
    int32_t capacity;
    int32_t size;
};

namespace Umbra {
class OutOfMemoryException {
};
}

// Grows the buffer to hold count values and sets the size.
bool IntBuffer::FUN_1428f2fd0(int32_t count) {
    if (count > capacity) {
        CountedHeader* header = static_cast<CountedHeader*>(allocator->Allocate(count * sizeof(int32_t) + sizeof(CountedHeader), 0));
        if (!header) {
            throw Umbra::OutOfMemoryException();
        }
        header->count = count;
        capacity = count;
        int32_t* values = reinterpret_cast<int32_t*>(header + 1);
        if (values) {
            if (data) {
                allocator->Free(reinterpret_cast<CountedHeader*>(data) - 1);
            }
            data = values;
        }
    }
    size = count;
    return true;
}
}   // namespace f4m_1428f2fd0
