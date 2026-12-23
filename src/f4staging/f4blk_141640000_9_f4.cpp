// src/f4staging/f4blk_141640000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include <new>

// @f4 0x1416498b0
namespace f4m_1416498b0 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int32_t numBytes) = 0;
    virtual void blockFree(void* p, int32_t numBytes) = 0;
    virtual void* bufAlloc(int32_t& reqNumBytesInOut) = 0;
    virtual void bufFree(void* p, int32_t numBytes) = 0;
};

struct hkResult {
    int32_t m_enum;
    hkResult() {}
};

struct hkArrayUtil {
    static hkResult __cdecl _reserve(hkMemoryAllocator& a, void* array, int32_t reqElem, int32_t sizeElem);
};

class hkStringPtr {
public:
    const char* m_stringAndFlag;
    hkStringPtr();
    hkStringPtr(const hkStringPtr& other);
    ~hkStringPtr();
    hkStringPtr& operator=(const hkStringPtr& other);
};

namespace hkTrait {
template <bool B>
struct TraitBool {};
}

template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    __forceinline hkArrayBase() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}

    static __forceinline void destruct(T* p, int32_t n)
    {
        for (int32_t i = n - 1; i >= 0; --i) {
            p[i].~T();
        }
    }

    static __forceinline void copy(T* dst, const T* src, int32_t n)
    {
        for (int32_t i = 0; i < n; ++i) {
            dst[i] = src[i];
        }
    }

    static __forceinline void construct(T* dst, const T* src, int32_t n)
    {
        for (int32_t i = 0; i < n; ++i) {
            new (&dst[i]) T(src[i]);
        }
    }

protected:
    hkArrayBase& copyFromArray(hkMemoryAllocator& a, const hkArrayBase& other, hkTrait::TraitBool<false>);
    hkArrayBase& copyFromArray(hkMemoryAllocator& a, const hkArrayBase& other, hkTrait::TraitBool<true>);
};

class hkaSkeleton {
public:
    struct Partition {
        hkStringPtr m_name;
        int16_t m_startBoneIndex;
        int16_t m_numBones;
    };
};

// src: PC_PDB_2019 0x1416498b0
template <>
hkArrayBase<hkaSkeleton::Partition>&
hkArrayBase<hkaSkeleton::Partition>::copyFromArray(
    hkMemoryAllocator& a,
    const hkArrayBase<hkaSkeleton::Partition>& other,
    hkTrait::TraitBool<false>)
{
    int32_t oldSize = m_size;
    int32_t newSize = other.m_size;
    int32_t common = (newSize > oldSize) ? oldSize : newSize;
    int32_t cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < newSize) {
        int32_t cap2 = 2 * cap;
        int32_t nextCap = (newSize < cap2) ? cap2 : newSize;
        hkArrayUtil::_reserve(a, this, nextCap, sizeof(hkaSkeleton::Partition));
    }
    destruct(m_data + newSize, oldSize - newSize);
    copy(m_data, other.m_data, common);
    construct(m_data + common, other.m_data + common, newSize - common);
    m_size = newSize;
    return *this;
}
}   // namespace f4m_1416498b0

// @f4 0x141649ae0
namespace f4m_141649ae0 {
// Allocator interface used by the array below.
class IMemoryAllocator {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void* Allocate(uint32_t* size);
    virtual void Free(void* data, uint32_t size);
    virtual void* Reallocate(void* data, uint32_t oldSize, uint32_t* size);
};

// Status returned by the array growth helper.
struct ArrayResult {
    ArrayResult() : failed(0) {}
    int32_t failed;
};

struct ArrayStorage {
    void* data;
    int32_t size;
    int32_t capacity;
};

ArrayResult FUN_1414d7140(IMemoryAllocator* allocator, ArrayStorage* array, int32_t capacity, int32_t itemSize);

// Reference-counted string handle; the low bit of the stored pointer is a tag.
// The out-of-line bodies live at the FUN_ addresses below.
struct StringHandle {
    StringHandle(const StringHandle& other) { FUN_1414b0180(other); }
    ~StringHandle() { FUN_1414b01c0(); }
    StringHandle& operator=(const StringHandle& other) { return FUN_1414b0210(other); }

    StringHandle* FUN_1414b0180(const StringHandle& other);
    void FUN_1414b01c0();
    StringHandle& FUN_1414b0210(const StringHandle& other);

    void* data;
};

template <class T>
void DestroyRange(T* items, int32_t count)
{
    for (int32_t i = count - 1; i >= 0; --i) {
        items[i].~T();
    }
}

template <class T>
void AssignRange(T* dst, const T* src, int32_t count)
{
    for (int32_t i = 0; i < count; ++i) {
        dst[i] = src[i];
    }
}

template <class T>
void CopyConstructRange(T* dst, const T* src, int32_t count)
{
    for (int32_t i = 0; i < count; ++i) {
        new (&dst[i]) T(src[i]);
    }
}

// Array whose capacity carries flags in its top bits.
template <class T>
struct FlaggedArray {
    int32_t GetCapacity() const { return storage.capacity & 0x3FFFFFFF; }
    T* GetData() const { return static_cast<T*>(storage.data); }

    void Reserve(IMemoryAllocator* allocator, int32_t count)
    {
        int32_t current = GetCapacity();
        if (current < count) {
            int32_t grown = current * 2;
            FUN_1414d7140(allocator, &storage, count < grown ? grown : count, sizeof(T));
        }
    }

    ArrayStorage storage;
};

struct StringHandleArray : FlaggedArray<StringHandle> {
    StringHandleArray& FUN_141649ae0(IMemoryAllocator* allocator, const StringHandleArray& other);
};

StringHandleArray& StringHandleArray::FUN_141649ae0(IMemoryAllocator* allocator, const StringHandleArray& other)
{
    int32_t newSize = other.storage.size;
    int32_t oldSize = storage.size;
    int32_t common = newSize > oldSize ? oldSize : newSize;
    Reserve(allocator, newSize);
    StringHandle* tail = GetData() + newSize;
    DestroyRange(tail, oldSize - newSize);
    AssignRange(GetData(), other.GetData(), common);
    const StringHandle* src = other.GetData() + common;
    StringHandle* dst = GetData() + common;
    CopyConstructRange(dst, src, newSize - common);
    storage.size = newSize;
    return *this;
}
}   // namespace f4m_141649ae0

// @f4 0x141649bf0
namespace f4m_141649bf0 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int32_t numBytes) = 0;
    virtual void blockFree(void* p, int32_t numBytes) = 0;
    virtual void* bufAlloc(int32_t& reqNumBytesInOut) = 0;
    virtual void bufFree(void* p, int32_t numBytes) = 0;
};

struct hkResult {
    int32_t m_enum;
    hkResult() {}
};

struct hkArrayUtil {
    static hkResult __cdecl _reserve(hkMemoryAllocator& a, void* array, int32_t reqElem, int32_t sizeElem);
};

class hkStringPtr {
public:
    const char* m_stringAndFlag;
    hkStringPtr();
    hkStringPtr(const hkStringPtr& other);
    ~hkStringPtr();
    hkStringPtr& operator=(const hkStringPtr& other);
};

namespace hkTrait {
template <bool B>
struct TraitBool {};
}

template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    __forceinline hkArrayBase() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}

    static __forceinline void destruct(T* p, int32_t n)
    {
        for (int32_t i = n - 1; i >= 0; --i) {
            p[i].~T();
        }
    }

    static __forceinline void copy(T* dst, const T* src, int32_t n)
    {
        for (int32_t i = 0; i < n; ++i) {
            dst[i] = src[i];
        }
    }

    static __forceinline void construct(T* dst, const T* src, int32_t n)
    {
        for (int32_t i = 0; i < n; ++i) {
            new (&dst[i]) T(src[i]);
        }
    }

protected:
    hkArrayBase& copyFromArray(hkMemoryAllocator& a, const hkArrayBase& other, hkTrait::TraitBool<false>);
    hkArrayBase& copyFromArray(hkMemoryAllocator& a, const hkArrayBase& other, hkTrait::TraitBool<true>);
};

class hkaBone {
public:
    hkStringPtr m_name;
    uint8_t m_lockTranslation;
    __forceinline hkaBone(const hkaBone& other) { *this = other; }
    __forceinline hkaBone& operator=(const hkaBone& other)
    {
        if (this != &other) {
            m_name = other.m_name;
            m_lockTranslation = other.m_lockTranslation;
        }
        return *this;
    }
};

// src: PC_PDB_2019 0x141649bf0
template <>
hkArrayBase<hkaBone>&
hkArrayBase<hkaBone>::copyFromArray(
    hkMemoryAllocator& a,
    const hkArrayBase<hkaBone>& other,
    hkTrait::TraitBool<false>)
{
    int32_t oldSize = m_size;
    int32_t newSize = other.m_size;
    int32_t common = (newSize > oldSize) ? oldSize : newSize;
    int32_t cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < newSize) {
        int32_t cap2 = 2 * cap;
        int32_t nextCap = (newSize < cap2) ? cap2 : newSize;
        hkArrayUtil::_reserve(a, this, nextCap, sizeof(hkaBone));
    }
    destruct(m_data + newSize, oldSize - newSize);
    copy(m_data, other.m_data, common);
    construct(m_data + common, other.m_data + common, newSize - common);
    m_size = newSize;
    return *this;
}
}   // namespace f4m_141649bf0
