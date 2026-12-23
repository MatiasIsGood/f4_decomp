// src/f4staging/f4blk_1417e0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <cstdint>
#include <stdint.h>
#include <new>
#include <windows.h>

// @f4 0x1417e20f0
namespace f4m_1417e20f0 {
template <typename T, typename Allocator>
class hkStorageStringMap;

extern hkContainerHeapAllocator::Allocator DAT_14382a4d0;

class hkRelocationInfo
{
public:
    void addLocal(int fromOffset, int toOffset);

private:
    struct Local
    {
        int m_fromOffset;
        int m_toOffset;

        hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
    };
    struct Global;
    struct Finish;
    struct Import;

    hkArray<Local> m_local;
    hkArray<Global> m_global;
    hkArray<Finish> m_finish;
    hkArray<Import> m_imports;
    hkStorageStringMap<int, hkContainerHeapAllocator>* m_pool;
};

// src: PC_PDB_2019 0x1417e20f0
void hkRelocationInfo::addLocal(int fromOffset, int toOffset)
{
    const Local relocation = { fromOffset, toOffset };
    m_local._pushBack(DAT_14382a4d0, relocation);
}
}   // namespace f4m_1417e20f0

// @f4 0x1417e2170
namespace f4m_1417e2170 {
class hkStringPtr
{
public:
    ~hkStringPtr();

    const char* m_stringAndFlag;
};

namespace hkArrayUtil
{
    template<typename T>
    inline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }
}

template<typename T>
class hkArrayBase
{
public:
    // src: PC_PDB_2019 0x1417e2170
    void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkRelocationInfo
{
public:
    ~hkRelocationInfo();

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
};


template void hkArrayBase<hkRelocationInfo>::clear();
}   // namespace f4m_1417e2170

// @f4 0x1417e21c0
namespace f4m_1417e21c0 {
// src: PC_PDB_2019 0x140060630 (twin 0x1417e21c0)

struct hkMemoryAllocator_1417e21c0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_1417e21c0 {
    uint64_t f;
};

template <typename T>
struct hkArray_1417e21c0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1417e21c0*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1417e21c0<Elem_1417e21c0>;
}   // namespace f4m_1417e21c0

// @f4 0x1417e2220
namespace f4m_1417e2220 {
// src: PC_PDB_2019 0x1417e2220

struct hkContainerHeapAllocator
{
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqSize);
    virtual void bufFree(void* buf, int numBytes);
};

extern hkMemoryAllocator DAT_14382a4d0;

class hkRelocationInfo
{
public:
    ~hkRelocationInfo();

private:
    struct RelocArray
    {
        void* m_data;
        int m_size;
        int m_capacityAndFlags;
    };

    RelocArray m_imports;
    RelocArray m_locals;
    RelocArray m_globals;
    RelocArray m_finishes;
    void* m_nameMap;
};

template <typename T>
class hkArrayBase
{
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T, typename A>
class hkArray : public hkArrayBase<T>
{
public:
    void clearAndDeallocate();
};

template <typename T, typename A>
void hkArray<T, A>::clearAndDeallocate()
{
    T* p = this->m_data;
    for (int i = this->m_size - 1; i >= 0; --i)
        p[i].~T();
    int capacityAndFlags = this->m_capacityAndFlags;
    this->m_size = 0;
    if (capacityAndFlags >= 0)
    {
        hkMemoryAllocator& allocator = DAT_14382a4d0;
        allocator.bufFree(this->m_data, (capacityAndFlags & 0x3FFFFFFF) * (int)sizeof(T));
    }
    this->m_data = 0;
    this->m_capacityAndFlags = (int)0x80000000u;
}

template class hkArray<hkRelocationInfo, hkContainerHeapAllocator>;
}   // namespace f4m_1417e2220

// @f4 0x1417e22a0
namespace f4m_1417e22a0 {
class hkRelocationInfo
{
public:
    struct Import
    {
        int m_fromOffset;
        const char* m_identifier;
    };
};

class hkMemoryAllocator;
extern hkMemoryAllocator DAT_14382a4d0;

struct hkContainerHeapAllocator {};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);
};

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
    Element& expandOne();
};

// src: PC_PDB_2019 0x1417e22a0
template <>
hkRelocationInfo::Import& hkArray<hkRelocationInfo::Import, hkContainerHeapAllocator>::expandOne()
{
    if (m_size == (m_capacityAndFlags & 0x3fffffff))
        hkArrayUtil::_reserveMore(DAT_14382a4d0, this, sizeof(hkRelocationInfo::Import));
    return m_data[m_size++];
}
}   // namespace f4m_1417e22a0

// @f4 0x1417e22f0
namespace f4m_1417e22f0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
};


void FUN_1417e22f0(Object* apArg1)
{
    apArg1->m10->vf6();
}
}   // namespace f4m_1417e22f0

// @f4 0x1417e2300
namespace f4m_1417e2300 {
typedef unsigned __int64 hkUlong;

enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult(hkResultEnum b) : m_enum(b) {}

    bool operator==(hkResultEnum e) const { return m_enum == e; }

    hkResultEnum m_enum;
};

struct hkContainerHeapAllocator;

template<typename KEY>
struct hkMapOperations
{
};

template<typename KEY, typename VAL, typename OPS = hkMapOperations<KEY> >
class hkMapBase
{
public:
    struct Pair
    {
        KEY key;
        VAL val;
    };

    hkResult get(KEY key, VAL* out) const;

    Pair* m_elem;
    int   m_numElems;
    int   m_hashMod;
};

template<typename KEY, typename VAL, typename OPS, typename Allocator>
class hkMap : public hkMapBase<KEY, VAL, OPS>
{
};

template<typename K, typename V, typename Allocator>
class hkPointerMap
{
public:
    // Looks key up; on success stores its value in out.
    // src: PC_PDB_2019 0x1417e2300
    hkResult get(K key, V* out) const
    {
        hkUlong tmp;
        if (m_map.get(hkUlong(key), &tmp) == HK_SUCCESS)
        {
            *out = V(tmp);
            return HK_SUCCESS;
        }
        return HK_FAILURE;
    }

    hkMap<hkUlong, hkUlong, hkMapOperations<hkUlong>, Allocator> m_map;
};

typedef const void* ConstVoidPtr;

template hkResult hkPointerMap<ConstVoidPtr, int, hkContainerHeapAllocator>::get(ConstVoidPtr key, int* out) const;
}   // namespace f4m_1417e2300

// @f4 0x1417e2470
namespace f4m_1417e2470 {
extern uint64_t FUN_1417c8ad0(uint64_t, uint64_t);
extern void FUN_1417c90b0(uint64_t, uint64_t, uint64_t);

uint64_t FUN_1417e2470(uint64_t argument1,uint64_t argument2,uint64_t argument3)
{
  uint64_t value1;

  value1 = FUN_1417c8ad0((uint64_t)(argument1), (uint64_t)(argument3));
  FUN_1417c90b0((uint64_t)(argument1), (uint64_t)(argument2), (uint64_t)(value1));
  return argument2;
}
}   // namespace f4m_1417e2470

// @f4 0x1417e24b0
namespace f4m_1417e24b0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(void*);
};


void* FUN_1417e24b0(Object* apArg1, void* apArg2)
{
    apArg1->m10->vf4(apArg2);
    return apArg2;
}
}   // namespace f4m_1417e24b0

// @f4 0x1417e24e0
namespace f4m_1417e24e0 {
// FUN_1417e24e0: appends an 8-byte element to an array, growing the buffer through the container allocator first
// when it is full. Written after the Havok 2014.1.0 SDK headers (hkArray, hkArrayUtil, hkMemoryAllocator); private
// stand-ins until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator DAT_14382a4d0;   // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return DAT_14382a4d0;
}

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the plain-data overload)
struct hkArrayUtil
{
    template <class T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and .inl
template <class T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void FUN_1417e24e0(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void FUN_1414d7200(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::FUN_1417e24e0(const T& t)
{
    if (m_size == getCapacity())
        FUN_1414d7200(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template void hkArray<uint64_t>::FUN_1417e24e0(const uint64_t& t);
}   // namespace f4m_1417e24e0

// @f4 0x1417e2590
namespace f4m_1417e2590 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);

uint64_t FUN_1417e2590(int64_t argument1,uint64_t argument2,uint64_t argument3,int argument4)
{
  if (argument4 == 0) {
    argument3 = (uint64_t)(uint32_t)((int)argument3 + *(int *)(argument1 + 0x18));
  }
  ((Callback3V)(*(uint64_t *)(**(int64_t **)(argument1 + 0x10) + 0x40)))((uint64_t)(*(int64_t **)(argument1 + 0x10)), (uint64_t)(argument2), (uint64_t)(argument3));
  return argument2;
}
}   // namespace f4m_1417e2590

// @f4 0x1417e25c0
namespace f4m_1417e25c0 {
// src: PC_PDB_2019 0x1417e25c0

// The Havok stream writer classes are not part of the shared headers, so the part of them this
// override needs is declared here.

// The engine's own boolean: one byte, handed back through the caller's buffer.
class hkBool
{
public:
    hkBool(bool value) : m_bool(value ? 1 : 0)
    {
    }

    hkBool(const hkBool& other) : m_bool(other.m_bool)
    {
    }

    char m_bool;
};

// The stream writer base: the virtual table and the media type the writer handles. The seek
// support query is slot 7 of that table, at 0x38.
class hkStreamWriter
{
public:
    virtual void Unk_00();
    virtual void Unk_08();
    virtual void Unk_10();
    virtual void Unk_18();
    virtual void Unk_20();
    virtual void Unk_28();
    virtual void Unk_30();

    virtual hkBool seekTellSupported() const;   // 0x38

    unsigned __int64 m_state;     // 0x08
};

// A writer that writes into another writer, used while building a sub-stream.
class hkSubStreamWriter : public hkStreamWriter
{
public:
    virtual hkBool seekTellSupported() const;

    hkStreamWriter* m_pWriter;    // 0x10
};

// The wrapped writer decides whether seeking is possible.
hkBool hkSubStreamWriter::seekTellSupported() const
{
    return m_pWriter->seekTellSupported();
}
}   // namespace f4m_1417e25c0

// @f4 0x1417e25e0
namespace f4m_1417e25e0 {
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

    // Copies tcopy into n elements (the POD path assigns).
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

    // Resizes to n elements, filling new ones with a copy of fill.
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void _setSize(hkMemoryAllocator& alloc, int n, const T& fill)
    {
        _reserve(alloc, n);
        const int numToAdd = n - m_size;
        hkArrayUtil::constructWithCopy<T>(m_data + m_size, numToAdd, fill);
        m_size = n;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};


struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*);
};

// hkContainerHeapAllocator::s_alloc
extern hkContainerHeapAllocator::Allocator DAT_14382a4d0;

inline hkMemoryAllocator& hkContainerHeapAllocator::get(const void*)
{
    return DAT_14382a4d0;
}

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    // src: PC_PDB_2019 0x1417e25e0
    void setSize(int n, const T& fill)
    {
        this->_setSize(Allocator::get(this), n, fill);
    }
};

template void hkArray<char, hkContainerHeapAllocator>::setSize(int n, char const& fill);
}   // namespace f4m_1417e25e0

// @f4 0x1417e2670
namespace f4m_1417e2670 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator DAT_14382a4d0;
struct Alloc_1417e2670 {
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};
struct Elem_1417e2670 {
    uint8_t unk00[32];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    void setSize(int n);
};

// src: PC_PDB_2019 0x1417e2670
template <>
void hkArray<Elem_1417e2670, Alloc_1417e2670>::setSize(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(Alloc_1417e2670::get(), this, newCap, static_cast<int>(sizeof(Elem_1417e2670)));
    }
    m_size = n;
}
}   // namespace f4m_1417e2670

// @f4 0x1417e26d0
namespace f4m_1417e26d0 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator DAT_14382a4d0;
struct Alloc_1417e26d0 {
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};
struct Elem_1417e26d0 {
    uint8_t unk00[8];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    void setSize(int n);
};

// src: PC_PDB_2019 0x1417e26d0
template <>
void hkArray<Elem_1417e26d0, Alloc_1417e26d0>::setSize(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(Alloc_1417e26d0::get(), this, newCap, static_cast<int>(sizeof(Elem_1417e26d0)));
    }
    m_size = n;
}
}   // namespace f4m_1417e26d0

// @f4 0x1417e2730
namespace f4m_1417e2730 {
struct hkResult { hkResult() {} int res; };
class hkMemoryAllocator;
struct hkArrayUtil
{
    static hkResult _reserve(hkMemoryAllocator& alloc, void* arr, int n, int elemSize);

    template <typename T>
    static void construct(T* t, int n)
    {
        for (int i = 0; i < n; ++i)
            new (t + i) T;
    }
};
extern hkMemoryAllocator DAT_14382a4d0;

void FUN_1416550c0(void* dest, int value, int count) throw();     // hkString::memSet

struct hkPackfileSectionHeader
{
    hkPackfileSectionHeader() throw() { FUN_1416550c0(m_sectionTag, 0, 8); }

    char m_sectionTag[0x40];
};

template <typename T>
struct hkArray
{
    void reserve(int n)
    {
        int capacity = m_capacityAndFlags & 0x3fffffff;
        if (capacity < n)
        {
            int grown = capacity * 2;
            if (n < grown)
                n = grown;
            hkArrayUtil::_reserve(DAT_14382a4d0, this, n, sizeof(T));
        }
    }

    void FUN_1417e2730(int size);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: PC_PDB_2019 0x1417e2730
template <>
void hkArray<hkPackfileSectionHeader>::FUN_1417e2730(int size)
{
    reserve(size);
    hkArrayUtil::construct(m_data + m_size, size - m_size);
    m_size = size;
}
}   // namespace f4m_1417e2730

// @f4 0x1417e27d0
namespace f4m_1417e27d0 {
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
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // (Havok declares these HK_FORCE_INLINE.)
    template<typename T>
    static __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }

    template<typename T>
    static __forceinline void construct(T* t, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T();
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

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

    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void _clearAndDeallocate(hkMemoryAllocator& alloc)
    {
        clear();
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        {
            alloc.bufFree(m_data, getCapacity() * static_cast<int>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    // Resizes to n elements, destroying removed ones and default-constructing new ones.
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void _setSize(hkMemoryAllocator& alloc, int n)
    {
        _reserve(alloc, n);
        hkArrayUtil::destruct(m_data + n, m_size - n);
        hkArrayUtil::construct(m_data + m_size, n - m_size);
        m_size = n;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*);
};

// hkContainerHeapAllocator::s_alloc
extern hkContainerHeapAllocator::Allocator DAT_14382a4d0;

inline hkMemoryAllocator& hkContainerHeapAllocator::get(const void*)
{
    return DAT_14382a4d0;
}

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    // src: PC_PDB_2019 0x1417e27d0
    void setSize(int n)
    {
        this->_setSize(Allocator::get(this), n);
    }

    hkArray()
    {
        this->m_data = 0;
        this->m_size = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }

    ~hkArray()
    {
        this->_clearAndDeallocate(Allocator::get(this));
    }
};

template<typename V>
class hkStringMap;

class hkRelocationInfo
{
public:
    struct Local
    {
        unsigned int m_fromOffset;
        unsigned int m_toOffset;
    };

    struct Global
    {
        unsigned int m_fromOffset;
        void*        m_toAddress;
    };

    struct Finish
    {
        unsigned int m_fromOffset;
        const char*  m_className;
    };

    struct Import
    {
        unsigned int m_fromOffset;
        const char*  m_identifier;
    };

    hkRelocationInfo() : m_pool(0) {}
    ~hkRelocationInfo();

    hkArray<Local, hkContainerHeapAllocator>  m_local;
    hkArray<Global, hkContainerHeapAllocator> m_global;
    hkArray<Finish, hkContainerHeapAllocator> m_finish;
    hkArray<Import, hkContainerHeapAllocator> m_imports;
    hkStringMap<int>*                         m_pool;
};

template void hkArray<hkRelocationInfo, hkContainerHeapAllocator>::setSize(int n);
}   // namespace f4m_1417e27d0

// @f4 0x1417e28e0
namespace f4m_1417e28e0 {
void FUN_1417e28e0(uint64_t *argument1,uint64_t *argument2)
{
  uint32_t value1;
  uint64_t value2;

  value2 = *argument1;
  *argument1 = *argument2;
  *argument2 = value2;
  value1 = *(uint32_t *)(argument1 + 1);
  *(uint32_t *)(argument1 + 1) = *(uint32_t *)(argument2 + 1);
  *(uint32_t *)(argument2 + 1) = value1;
  value1 = *(uint32_t *)((int64_t)argument1 + 0xc);
  *(uint32_t *)((int64_t)argument1 + 0xc) = *(uint32_t *)((int64_t)argument2 + 0xc);
  *(uint32_t *)((int64_t)argument2 + 0xc) = value1;
  return;
}
}   // namespace f4m_1417e28e0

// @f4 0x1417e2910
namespace f4m_1417e2910 {
void FUN_1417e2910(uint64_t *argument1,uint64_t *argument2)
{
  uint32_t value1;
  uint64_t value2;

  value2 = *argument1;
  *argument1 = *argument2;
  *argument2 = value2;
  value1 = *(uint32_t *)(argument1 + 1);
  *(uint32_t *)(argument1 + 1) = *(uint32_t *)(argument2 + 1);
  *(uint32_t *)(argument2 + 1) = value1;
  value1 = *(uint32_t *)((int64_t)argument1 + 0xc);
  *(uint32_t *)((int64_t)argument1 + 0xc) = *(uint32_t *)((int64_t)argument2 + 0xc);
  *(uint32_t *)((int64_t)argument2 + 0xc) = value1;
  return;
}
}   // namespace f4m_1417e2910

// @f4 0x1417e2940
namespace f4m_1417e2940 {
void FUN_1417e2940(uint64_t *argument1,uint64_t *argument2)
{
  uint32_t value1;
  uint64_t value2;

  value2 = *argument1;
  *argument1 = *argument2;
  *argument2 = value2;
  value1 = *(uint32_t *)(argument1 + 1);
  *(uint32_t *)(argument1 + 1) = *(uint32_t *)(argument2 + 1);
  *(uint32_t *)(argument2 + 1) = value1;
  value1 = *(uint32_t *)((int64_t)argument1 + 0xc);
  *(uint32_t *)((int64_t)argument1 + 0xc) = *(uint32_t *)((int64_t)argument2 + 0xc);
  *(uint32_t *)((int64_t)argument2 + 0xc) = value1;
  return;
}
}   // namespace f4m_1417e2940

// @f4 0x1417e2970
namespace f4m_1417e2970 {
// src: PC_PDB_2019 0x1417e2970

// The Havok stream writer classes are not part of the shared headers, so the part of them this
// override needs is declared here.

// The stream writer base: the virtual table and the media type the writer handles. The position
// query is slot 9 of that table, at 0x48.
class hkStreamWriter
{
public:
    virtual void Unk_00();
    virtual void Unk_08();
    virtual void Unk_10();
    virtual void Unk_18();
    virtual void Unk_20();
    virtual void Unk_28();
    virtual void Unk_30();
    virtual void Unk_38();
    virtual void Unk_40();

    virtual int tell() const;     // 0x48

    unsigned __int64 m_state;     // 0x08
};

// A writer that writes into another writer, used while building a sub-stream: the position it
// reports is relative to where the sub-stream started.
class hkSubStreamWriter : public hkStreamWriter
{
public:
    virtual int tell() const;

    hkStreamWriter* m_pWriter;    // 0x10
    int m_startOffset;            // 0x18
};

// The wrapped writer's position, shifted back to the start of the sub-stream.
int hkSubStreamWriter::tell() const
{
    return m_pWriter->tell() - m_startOffset;
}
}   // namespace f4m_1417e2970

// @f4 0x1417e2990
namespace f4m_1417e2990 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
};


void FUN_1417e2990(Object* apArg1)
{
    apArg1->m10->vf5();
}
}   // namespace f4m_1417e2990

// @f4 0x1417e29a0
namespace f4m_1417e29a0 {
// src: PC_PDB_2019 0x1417e29a0

struct hkEnum_int {
    int m_storage;
};

struct hkStreamReader {
    void* vtable;
};

hkEnum_int* hkTagfileReader_detectFormat(hkEnum_int* result, hkStreamReader* stream)
{
    char buf[16];

    void** vtable = (void**)stream->vtable;
    if (((int(*)(hkStreamReader*, char*, int))vtable[7])(stream, buf, 16) != 16)
    {
        result->m_storage = 0;
        return result;
    }
    unsigned int dword0 = *(unsigned int*)(buf);
    unsigned int dword1 = *(unsigned int*)(buf + 4);
    int isBinary = 0;
    if (dword0 == 0xCAB00D1E)
    {
        if (dword1 == 0xD011FACE)
        {
            isBinary = 1;
        }
    }
    if (!isBinary)
    {
        unsigned int streama;
        ((unsigned char*)&streama)[0] = ((unsigned char*)&dword0)[3];
        ((unsigned char*)&streama)[1] = ((unsigned char*)&dword0)[2];
        ((unsigned char*)&streama)[2] = ((unsigned char*)&dword0)[1];
        ((unsigned char*)&streama)[3] = ((unsigned char*)&dword0)[0];
        if (streama == 0xCAB00D1E)
        {
            unsigned int streamb;
            ((unsigned char*)&streamb)[0] = ((unsigned char*)&dword1)[3];
            ((unsigned char*)&streamb)[1] = ((unsigned char*)&dword1)[2];
            ((unsigned char*)&streamb)[2] = ((unsigned char*)&dword1)[1];
            ((unsigned char*)&streamb)[3] = ((unsigned char*)&dword1)[0];
            if (streamb == 0xD011FACE)
            {
                isBinary = 1;
            }
        }
    }
    if (isBinary)
    {
        result->m_storage = 2;
        return result;
    }
    result->m_storage = 1;
    return result;
}
}   // namespace f4m_1417e29a0

// @f4 0x1417e2b20
namespace f4m_1417e2b20 {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
};

extern unsigned char DAT_142dc9c30[];

Object* FUN_1417e2b20(Object* apArg1)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m0 = DAT_142dc9c30;
    return apArg1;
}
}   // namespace f4m_1417e2b20

// @f4 0x1417e2b40
namespace f4m_1417e2b40 {
struct WorkItem_1417e2b40
{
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
    uint64_t unk58;               
    uint64_t unk60;               
    uint64_t unk68;               
    uint64_t unk70;               
    uint64_t unk78;               
};

void FUN_1417e3910(WorkItem_1417e2b40* item, void* a, void* b);
void FUN_1417e76e0(WorkItem_1417e2b40* item, void* value);
void FUN_1417e4020(WorkItem_1417e2b40* item);

void* FUN_1417e2b40(void* unused, void* value, void* a, void* b)
{
    WorkItem_1417e2b40 item;
    FUN_1417e3910(&item, a, b);
    FUN_1417e76e0(&item, value);
    FUN_1417e4020(&item);
    return value;
}
}   // namespace f4m_1417e2b40

// @f4 0x1417e2b90
namespace f4m_1417e2b90 {
extern void FUN_1417e3910(uint64_t, uint64_t, uint64_t);
extern void FUN_1417e4020(uint64_t);
extern void FUN_1417e6990(uint64_t, uint64_t, uint64_t);

uint64_t FUN_1417e2b90(uint64_t argument1,uint64_t argument2,uint64_t argument3,uint64_t argument4)
{
  uint8_t buffer88 [128];

  FUN_1417e3910((uint64_t)(buffer88), (uint64_t)(argument3), (uint64_t)(0));
  FUN_1417e6990((uint64_t)(buffer88), (uint64_t)(argument2), (uint64_t)(argument4));
  FUN_1417e4020((uint64_t)(buffer88));
  return argument2;
}
}   // namespace f4m_1417e2b90

// @f4 0x1417e2d20
namespace f4m_1417e2d20 {
// src: PC_PDB_2019 0x14159bb20 (twin 0x1417e2d20)

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;

struct StackAlloc_1417e2d20 {
    uint64_t f0[2];
    int maxSize;
    int f14;
    char* cur;
    char* end;
};

extern "C" void* FUN_141506f20(StackAlloc_1417e2d20* self, int size);

void* FUN_1417e2d20(int n, const char*) {
    StackAlloc_1417e2d20* s = reinterpret_cast<StackAlloc_1417e2d20*>(TlsGetValue(DAT_145b02960));
    int sz = (n * 8 + 0x7f) & ~0x7f;
    char* p = s->cur;
    char* next = p + sz;
    if (sz <= s->maxSize && next <= s->end) {
        s->cur = next;
        return p;
    }
    return FUN_141506f20(s, sz);
}
}   // namespace f4m_1417e2d20

// @f4 0x1417e2d70
namespace f4m_1417e2d70 {
// Havok's per-thread LIFO (stack) allocator, the first member of the memory router.  src: reasoned
struct hkLifoAllocator_1417e2d70 {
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

void* FUN_1417e2d70(int count)
{
    hkLifoAllocator_1417e2d70* stack = (hkLifoAllocator_1417e2d70*)TlsGetValue(DAT_145b02960);
    return stack->fastBlockAlloc(count * 32);
}
}   // namespace f4m_1417e2d70

// @f4 0x1417e2dc0
namespace f4m_1417e2dc0 {
// src: PC_PDB_2019 0x14159bc10 (twin 0x1417e2dc0)

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;

struct StackAlloc_1417e2dc0 {
    uint64_t f0[2];
    int maxSize;
    int f14;
    char* cur;
    char* end;
    void* base;
};

extern "C" void FUN_141507190(StackAlloc_1417e2dc0* self, void* ptr, int size);

void FUN_1417e2dc0(void* ptr, int n) {
    int sz = (n * 8 + 0x7f) & ~0x7f;
    StackAlloc_1417e2dc0* s = reinterpret_cast<StackAlloc_1417e2dc0*>(TlsGetValue(DAT_145b02960));
    int aligned = (sz + 0xf) & ~0xf;
    if (sz <= s->maxSize && (static_cast<char*>(ptr) + aligned) == s->cur && s->base != ptr) {
        s->cur = static_cast<char*>(ptr);
        return;
    }
    FUN_141507190(s, ptr, aligned);
}
}   // namespace f4m_1417e2dc0

// @f4 0x1417e2e30
namespace f4m_1417e2e30 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long DAT_145b02960;  // hkMemoryRouter::s_memoryRouter (the TLS slot)

void FUN_141507190(void* allocator, void* p, int numBytes);  // hkLifoAllocator::slowBlockFree

struct hkLifoAllocator {
    void* vtable;              // 00
    void* m_impl;              // 08
    int m_slabSize;            // 10
    char unk14[4];
    void* m_cur;               // 18
    void* m_end;               // 20
    void* m_firstNonLifoEnd;   // 28

    void fastBlockFree(void* p, int numBytesIn)
    {
        int numBytes = (numBytesIn + 15) & ~15;
        if (numBytesIn <= m_slabSize && (char*)p + numBytes == m_cur && m_firstNonLifoEnd != p) {
            m_cur = p;
        } else {
            FUN_141507190(this, p, numBytes);
        }
    }
};

struct Element_1417e2e30 {
    char bytes[0x20];
};

// src: PC_PDB_2019 0x1417e2e30 (hkDeallocateStack<hkDataClass_MemberInfo>)
// Frees a stack (LIFO) allocation of n elements: pops it when it is the top block, otherwise the slow path.
void FUN_1417e2e30(Element_1417e2e30* ptr, int n)
{
    int numBytes = (n * (int)sizeof(Element_1417e2e30) + 127) & ~127;
    ((hkLifoAllocator*)TlsGetValue(DAT_145b02960))->fastBlockFree(ptr, numBytes);
}
}   // namespace f4m_1417e2e30

// @f4 0x1417e2ea0
namespace f4m_1417e2ea0 {
class hkStreamReader;

class hkIArchive
{
public:
    virtual ~hkIArchive();

    // src: PC_PDB_2019 0x1419413e0
    void readArrayGeneric(void* buf, int elemSize, int numElems);

    unsigned char read8u()
    {
        unsigned char value;
        readArrayGeneric(&value, 1, 1);
        return value;
    }

    uint32_t memSizeAndFlags;
    hkStreamReader* streamReader;
    bool byteSwap;
};

// src: reasoned name
class BinaryTagfileReader
{
public:
    int FUN_1417e2ea0();

    void* unk00;
    hkIArchive stream;
};

// Reads a variable-length signed integer: bit 0 of the first byte is the sign,
// the top bit of each byte says another byte follows.
int BinaryTagfileReader::FUN_1417e2ea0()
{
    unsigned char b = stream.read8u();
    int negative = b & 1;
    int value = (unsigned int)(b & ~0x80) >> 1;
    int shift = 6;
    while (b & 0x80)
    {
        b = stream.read8u();
        value |= (b & ~0x80) << shift;
        shift += 7;
    }
    if (negative)
    {
        value = -value;
    }
    return value;
}
}   // namespace f4m_1417e2ea0

// @f4 0x1417e2f40
namespace f4m_1417e2f40 {
// src: PC_PDB_2019 0x1419413e0
class hkIArchive
{
public:
    void readArrayGeneric(void* buf, int elemSize, int numElems);

    uint64_t unk00;  // src: reasoned name
};

// Reader that owns an archive and decodes zig-zag style variable-length integers.
// src: reasoned name
struct UnkVarIntReader
{
    uint64_t   unk00;    // src: reasoned name
    hkIArchive archive;  // src: reasoned name

    int ReadVarInt();
};

// Reads a signed variable-length integer: bit 0 of the first byte is the sign, bit 7 of each
// byte says another byte follows, and the remaining bits hold the magnitude (6 bits, then 7 per byte).
// src: reasoned name
int UnkVarIntReader::ReadVarInt()
{
    uint8_t byte;
    archive.readArrayGeneric(&byte, 1, 1);
    uint32_t value = (byte & ~0x80u) >> 1;
    int negative = byte & 1;
    int shift = 6;
    while (byte & 0x80)
    {
        archive.readArrayGeneric(&byte, 1, 1);
        value |= (byte & ~0x80u) << shift;
        shift += 7;
    }
    return negative ? -(int)value : (int)value;
}
}   // namespace f4m_1417e2f40

// @f4 0x1417e2fe0
namespace f4m_1417e2fe0 {
// `anonymous namespace'::Reader::readInt<hkLegacyType::Type>
// src: PC_PDB_2019 0x1417e2fe0
namespace hkLegacyType { enum Type { TYPE_VOID = 0 }; }

class hkIArchive
{
public:
    void readArrayGeneric(void* buf, int elemSize, int arraySize);
};

struct Reader_1417e2fe0
{
    void* m_pad;
    hkIArchive m_archive; // +0x08

    template <class T> T FUN_1417e2fe0();
};

template <class T> T Reader_1417e2fe0::FUN_1417e2fe0()
{
    unsigned char b;
    m_archive.readArrayGeneric(&b, 1, 1);
    int neg = b & 1;
    unsigned int value = (b >> 1) & ~0x40u;
    int shift = 6;
    while (b & 0x80)
    {
        m_archive.readArrayGeneric(&b, 1, 1);
        value |= (b & ~0x80) << shift;
        shift += 7;
    }
    return (T)(neg ? 0 - value : value);
}

template hkLegacyType::Type Reader_1417e2fe0::FUN_1417e2fe0<hkLegacyType::Type>();
}   // namespace f4m_1417e2fe0
