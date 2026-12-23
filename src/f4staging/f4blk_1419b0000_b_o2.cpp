// src/f4staging/f4blk_1419b0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <windows.h>

// @f4 0x1419bba80
namespace f4m_1419bba80 {
namespace hkTrait
{
template <int Value>
struct TraitBool {};
}

class hkArrayUtil
{
public:
    template <class T>
    static void constructWithArray(T* t, int n, const T* tcopy, hkTrait::TraitBool<1>);
};

// src: PC_PDB_2019 0x1419bba80
template <>
void hkArrayUtil::constructWithArray<float>(
    float* t, int n, const float* tcopy, hkTrait::TraitBool<1>)
{
    for (int i = 0; i < n; ++i)
        t[i] = tcopy[i];
}
}   // namespace f4m_1419bba80

// @f4 0x1419bbbc0
namespace f4m_1419bbbc0 {
// Havok's per-thread LIFO (stack) allocator, the first member of the memory router.  src: reasoned
struct hkLifoAllocator_1419bbbc0 {
    void* vtable;      // src: reasoned
    void* m_impl;      // src: reasoned
    int m_slabSize;    // src: reasoned
    char* m_cur;       // src: reasoned
    char* m_end;       // src: reasoned

    void* FUN_141506f20(int numBytes);  // slowBlockAlloc  src: reasoned

    void* fastBlockAlloc(int numBytesIn) {
        int numBytes = (numBytesIn + 127) & ~127;
        void* result = m_cur;
        char* nextPtr = m_cur + numBytes;
        if (numBytes <= m_slabSize && nextPtr <= m_end) {
            m_cur = nextPtr;
            return result;
        }
        return FUN_141506f20(numBytes);
    }
};

extern DWORD DAT_145b02960;  // TLS slot of the memory router  src: reasoned

struct hkLocalPointerMap_1419bbbc0 {
    char pad[0x10];
    void* m_storage;
    int m_sizeInBytes;

    void* init(void* buf, int bytes);   // src: reasoned
    hkLocalPointerMap_1419bbbc0* FUN_1419bbbc0(int numKeys);
};
int FUN_1416dc970(int numKeys);
void FUN_1416dca00(void* self, void* buf, int bytes);

hkLocalPointerMap_1419bbbc0* hkLocalPointerMap_1419bbbc0::FUN_1419bbbc0(int numKeys)
{
    int bytes = FUN_1416dc970(numKeys);
    m_sizeInBytes = bytes;
    hkLifoAllocator_1419bbbc0* stack = (hkLifoAllocator_1419bbbc0*)TlsGetValue(DAT_145b02960);
    m_storage = stack->fastBlockAlloc(bytes);
    FUN_1416dca00(this, m_storage, m_sizeInBytes);
    return this;
}
}   // namespace f4m_1419bbbc0

// @f4 0x1419bbce0
namespace f4m_1419bbce0 {
// src: PDB 1.10.155


struct hkResult {
    int m_enum;
    hkResult(int e) : m_enum(e) {}
};

class hkMemoryAllocator;

struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};

template <class T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    __forceinline int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    __forceinline void _reserve(hkMemoryAllocator& alloc, int n) {
        int cap = getCapacity();
        if (cap < n) {
            int cap2 = 2 * cap;
            int req = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, req, sizeof(T));
        }
    }
    void _append_1419bbce0(hkMemoryAllocator& alloc, const T* t, int numtoinsert);
};

template <>
void hkArrayBase<float>::_append_1419bbce0(hkMemoryAllocator& alloc, const float* t, int numtoinsert) {
    int newSize = m_size + numtoinsert;
    if (newSize > getCapacity()) {
        _reserve(alloc, newSize);
    }
    float* dst = m_data + m_size;
    for (int i = 0; i < numtoinsert; ++i) {
        dst[i] = t[i];
    }
    m_size = newSize;
}
}   // namespace f4m_1419bbce0

// @f4 0x1419bbdd0
namespace f4m_1419bbdd0 {
enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    template<typename T>
    static void copy(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            dst[i] = src[i];
        }
    }
};

class hkbGenerator;

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    // src: PC_PDB_2019 0x1419bbdd0
    void _append(hkMemoryAllocator& alloc, const T* a, int numtoinsert)
    {
        const int newsize = m_size + numtoinsert;
        if (newsize > getCapacity())
        {
            _reserve(alloc, newsize);
        }
        hkArrayUtil::copy<T>(m_data + m_size, a, numtoinsert);
        m_size = newsize;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template void hkArrayBase<hkbGenerator*>::_append(hkMemoryAllocator& alloc, hkbGenerator* const* a, int numtoinsert);
}   // namespace f4m_1419bbdd0

// @f4 0x1419bbe70
namespace f4m_1419bbe70 {
enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    template<typename T>
    static void copy(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            dst[i] = src[i];
        }
    }
};

class hkbGeneratorSyncInfo;

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    // src: PC_PDB_2019 0x1419bbe70
    void _append(hkMemoryAllocator& alloc, const T* a, int numtoinsert)
    {
        const int newsize = m_size + numtoinsert;
        if (newsize > getCapacity())
        {
            _reserve(alloc, newsize);
        }
        hkArrayUtil::copy<T>(m_data + m_size, a, numtoinsert);
        m_size = newsize;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template void hkArrayBase<hkbGeneratorSyncInfo*>::_append(hkMemoryAllocator& alloc, hkbGeneratorSyncInfo* const* a, int numtoinsert);
}   // namespace f4m_1419bbe70

// @f4 0x1419bbf10
namespace f4m_1419bbf10 {
struct HashSlot_1419b2cd0;
struct HashTable_1419b2cd0;

struct HashSlot_1419bbf10
{
    uint32_t value;
};

struct HashTable_1419bbf10
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void FUN_1414d7140(HashSlot_1419b2cd0*,void*,HashTable_1419b2cd0*,int,int);

HashSlot_1419bbf10* FUN_1419bbf10(HashTable_1419bbf10* table, HashSlot_1419bbf10* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        FUN_1414d7140((HashSlot_1419b2cd0*)slot, key, (HashTable_1419b2cd0*)table, capacity, 8);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_1419bbf10

// @f4 0x1419bbf60
namespace f4m_1419bbf60 {
struct HashSlot_1419b2cd0;
struct HashTable_1419b2cd0;

struct HashSlot_1419bbf60
{
    uint32_t value;
};

struct HashTable_1419bbf60
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void FUN_1414d7140(HashSlot_1419b2cd0*,void*,HashTable_1419b2cd0*,int,int);

HashSlot_1419bbf60* FUN_1419bbf60(HashTable_1419bbf60* table, HashSlot_1419bbf60* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        FUN_1414d7140((HashSlot_1419b2cd0*)slot, key, (HashTable_1419b2cd0*)table, capacity, 8);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_1419bbf60
