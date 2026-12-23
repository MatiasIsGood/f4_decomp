// src/f4staging/f4blk_141930000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x141934310
namespace f4m_141934310 {
typedef uint8_t hkUint8;
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;
typedef uint64_t hkUint64;
typedef size_t hk_size_t;

class hkString
{
public:
    // hkString::memCpy (identical-code folded; the symbol map names it memSet)
    static void FUN_1416550a0(void* dst, const void* src, int n);
};

class hkVector4f
{
public:
    __m128 m_quad;
};

class hkVariantDataUtil
{
public:
    static void stridedCopy(const void* src, int srcStride, void* dst, int dstStride, int eleSize, int size);
};

template<typename T>
static inline void _stridedCopy(const void* srcIn, int srcStride, void* dstIn, int dstStride, int size)
{
    const hkUint8* src = static_cast<const hkUint8*>(srcIn);
    hkUint8* dst = static_cast<hkUint8*>(dstIn);
    for (int i = 0; i < size; i++)
    {
        *reinterpret_cast<T*>(dst) = *reinterpret_cast<const T*>(src);
        src += srcStride;
        dst += dstStride;
    }
}

// Copies size elements of eleSize bytes between strided buffers: one block copy when both are packed, typed copies
// for aligned 1/2/4/8/16-byte elements, otherwise element by element.
// src: PC_PDB_2019 0x141934310
void hkVariantDataUtil::stridedCopy(const void* src, int srcStride, void* dst, int dstStride, int eleSize, int size)
{
    if (eleSize == srcStride && eleSize == dstStride)
    {
        hkString::FUN_1416550a0(dst, src, eleSize * size);
        return;
    }

    switch (eleSize)
    {
    case 1:
        _stridedCopy<hkUint8>(src, srcStride, dst, dstStride, size);
        return;
    case 2:
        if ((hk_size_t(src) | hk_size_t(dst) | srcStride | dstStride) & 1)
            break;
        _stridedCopy<hkUint16>(src, srcStride, dst, dstStride, size);
        return;
    case 4:
        if ((hk_size_t(src) | hk_size_t(dst) | srcStride | dstStride) & 3)
            break;
        _stridedCopy<hkUint32>(src, srcStride, dst, dstStride, size);
        return;
    case 8:
        if ((hk_size_t(src) | hk_size_t(dst) | srcStride | dstStride) & 7)
            break;
        _stridedCopy<hkUint64>(src, srcStride, dst, dstStride, size);
        return;
    case 16:
        if ((hk_size_t(src) | hk_size_t(dst) | srcStride | dstStride) & 15)
            break;
        _stridedCopy<hkVector4f>(src, srcStride, dst, dstStride, size);
        return;
    default:
        break;
    }

    const hkUint8* srcCur = static_cast<const hkUint8*>(src);
    hkUint8* dstCur = static_cast<hkUint8*>(dst);
    for (int i = 0; i < size; i++)
    {
        hkString::FUN_1416550a0(dstCur, srcCur, eleSize);
        srcCur += srcStride;
        dstCur += dstStride;
    }
}
}   // namespace f4m_141934310

// @f4 0x141934500
namespace f4m_141934500 {
// src: PC_PDB_2019 0x141934500

struct hkClassMember
{
    enum Type
    {
        TYPE_VOID = 0,
        TYPE_BOOL,
        TYPE_CHAR,
        TYPE_INT,
        TYPE_FLOAT,
        TYPE_STRUCT,
        TYPE_ARRAY,
        TYPE_CLASS
    };

    struct TypeProperties
    {
        char m_padding[0x10];
        short m_size;
    };

    static TypeProperties const& getClassMemberTypeProperties(Type type);
};

struct hkStridedBasicArray
{
    hkClassMember::Type m_type;
    int m_tupleSize;
    void* m_data;
    int m_size;
    int m_stride;
};

struct hkResult
{
    int m_enum;
    int m_pad;
    hkResult() : m_enum(0), m_pad(0) {}
    hkResult(hkResult const& other) : m_enum(other.m_enum), m_pad(other.m_pad) {}
};

class hkMemoryAllocator
{
};

extern "C" char DAT_14382a4c8[];

struct AllocVTable
{
    void* m_entries[4];
    void (*m_deallocate)(void* self, void* block, int size);
};

struct AllocHeader
{
    AllocVTable* m_vtable;
};

struct hkArrayUtil
{
    static hkResult _reserve(hkMemoryAllocator& allocator, void* buffer, int count, int elemSize);
};

struct TempBuffer
{
    void* m_data;
    int m_size;
    int m_capacity;
};

struct hkVariantDataUtil
{
    static void convertArray(hkStridedBasicArray const& src, hkStridedBasicArray const& dst);
    static void convertTypeToTypeArray(hkClassMember::Type srcType, void const* srcData,
                                       hkClassMember::Type dstType, void* dstData, int count);
    static void stridedCopy(void const* src, int srcStride, void* dst, int dstStride, int elemSize, int count);
};

void hkVariantDataUtil::convertArray(hkStridedBasicArray const& src, hkStridedBasicArray const& dst)
{
    if (src.m_size <= 0)
        return;

    if (src.m_type == dst.m_type && src.m_tupleSize == dst.m_tupleSize)
    {
        hkClassMember::TypeProperties const& props = hkClassMember::getClassMemberTypeProperties(src.m_type);
        stridedCopy(src.m_data, src.m_stride, dst.m_data, dst.m_stride,
                    props.m_size * src.m_tupleSize, src.m_size);
        return;
    }

    hkClassMember::TypeProperties const& srcProps = hkClassMember::getClassMemberTypeProperties(src.m_type);
    hkClassMember::TypeProperties const& dstProps = hkClassMember::getClassMemberTypeProperties(dst.m_type);
    int srcElemSize = srcProps.m_size * src.m_tupleSize;
    int dstElemSize = dstProps.m_size * dst.m_tupleSize;

    if (srcElemSize == src.m_stride && dstElemSize == dst.m_stride)
    {
        convertTypeToTypeArray(src.m_type, src.m_data, dst.m_type, dst.m_data,
                               src.m_tupleSize * src.m_size);
        return;
    }

    TempBuffer buffer;
    uintptr_t zero = 0;
    buffer.m_data = reinterpret_cast<void*>(zero);
    buffer.m_size = static_cast<int>(zero);
    buffer.m_capacity = -2147483647 - 1;

    if (srcElemSize == src.m_stride)
    {
        int n = dstElemSize * src.m_size;
        int reserveCount = n < 0 ? static_cast<int>(zero) : n;
        if (0 < n)
            hkArrayUtil::_reserve(*reinterpret_cast<hkMemoryAllocator*>(DAT_14382a4c8), &buffer, reserveCount, 1);
        buffer.m_size = n;
        convertTypeToTypeArray(src.m_type, src.m_data, dst.m_type, buffer.m_data,
                               src.m_tupleSize * src.m_size);
        stridedCopy(buffer.m_data, dstElemSize, dst.m_data, dst.m_stride, dstElemSize, src.m_size);
    }
    else
    {
        int n = srcElemSize * src.m_size;
        int reserveCount = n < 0 ? static_cast<int>(zero) : n;
        if (0 < n)
            hkArrayUtil::_reserve(*reinterpret_cast<hkMemoryAllocator*>(DAT_14382a4c8), &buffer, reserveCount, 1);
        buffer.m_size = n;
        stridedCopy(src.m_data, src.m_stride, buffer.m_data, srcElemSize, srcElemSize, src.m_size);
        convertTypeToTypeArray(src.m_type, buffer.m_data, dst.m_type, dst.m_data,
                               src.m_tupleSize * src.m_size);
    }

    int capacity = buffer.m_capacity;
    buffer.m_size = static_cast<int>(zero);
    if (capacity >= 0)
    {
        AllocHeader* alloc = reinterpret_cast<AllocHeader*>(DAT_14382a4c8);
        alloc->m_vtable->m_deallocate(alloc, buffer.m_data, capacity & 0x3fffffff);
    }
}
}   // namespace f4m_141934500

// @f4 0x1419347d0
namespace f4m_1419347d0 {
// src: PC_PDB_2019 0x1419347d0 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

class hkStreamWriter
{
public:
    hkStreamWriter() : unk08((uint32_t)0xffff0001) {}
    virtual ~hkStreamWriter();

    uint32_t unk08;   // 08
    uint8_t pad0C[0x4];
};

class hkOffsetOnlyStreamWriter : public hkStreamWriter
{
public:
    hkOffsetOnlyStreamWriter();

    int m_offset;   // 10
    int m_eofOffset;   // 14
};

hkOffsetOnlyStreamWriter::hkOffsetOnlyStreamWriter()
    : m_offset(0), m_eofOffset(0)
{
}
}   // namespace f4m_1419347d0

// @f4 0x141934800
namespace f4m_141934800 {
unsigned char* FUN_141934800(const void* context, unsigned char* value)
{
    *value = 0x1u;
    return value;
}
}   // namespace f4m_141934800

// @f4 0x141934810
namespace f4m_141934810 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

class hkStreamWriter
{
public:
    virtual void unknown000();
    uint8_t unknown008[8];
};

class hkOffsetOnlyStreamWriter : public hkStreamWriter
{
public:
    int m_offset;
    int m_eofOffset;

    virtual int write(const void* source, int count);
};

int FUN_141934810(hkOffsetOnlyStreamWriter* const object, const void* source, int count)
{
    int eofOffset = object->m_eofOffset;
    object->m_offset += count;
    if (object->m_offset > eofOffset)
        eofOffset = object->m_offset;
    object->m_eofOffset = eofOffset;
    return count;
}
}   // namespace f4m_141934810

// @f4 0x141934830
namespace f4m_141934830 {
unsigned char* FUN_141934830(const void* context, unsigned char* value)
{
    *value = 0x1u;
    return value;
}
}   // namespace f4m_141934830

// @f4 0x141934840
namespace f4m_141934840 {
struct Gauge_141934840
{
    uint64_t unk00;
    uint64_t unk08;
    int32_t current;
    int32_t maximum;
};

int32_t* FUN_141934840(Gauge_141934840* gauge, int32_t* out, int32_t value, uint32_t mode)
{
    switch (mode)
    {
    case 0:
        gauge->current = value;
        break;
    case 1:
        gauge->current += value;
        break;
    case 2:
        gauge->current = gauge->maximum - value;
        break;
    }
    int32_t max = gauge->maximum;
    *out = 0;
    if (gauge->current > max)
        max = gauge->current;
    gauge->maximum = max;
    return out;
}
}   // namespace f4m_141934840

// @f4 0x141934890
namespace f4m_141934890 {
// src: PC_PDB_2019 0x141934890  virtual int hkOffsetOnlyStreamWriter::tell() const
struct FUN_141934890
{
    uint8_t pad0[0x10];   // 0x00
    int value;                // 0x10
    int get() const;
};

int FUN_141934890::get() const
{
    return value;
}
}   // namespace f4m_141934890

// @f4 0x1419348a0
namespace f4m_1419348a0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long DAT_145b02960;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void FUN_1419348a0(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_1419348a0

// @f4 0x1419348f0
namespace f4m_1419348f0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void* DAT_142c4a7c0;

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_1419348f0(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x18 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_1419348f0

// @f4 0x141934c70
namespace f4m_141934c70 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void FUN_141934c70(void)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
                     ((Callback2V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x18));
  return;
}
}   // namespace f4m_141934c70

// @f4 0x141934ca0
namespace f4m_141934ca0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(uintptr_t)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> DAT_145b02960;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *DAT_145b02960.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    uint32_t m_refObjLocalStore;
};

void FUN_141934ca0(void* p)
{
    if (p)
    {
        hkMemoryRouter& router = hkMemoryRouter::getInstance();
        router.heap().blockFree(p, 0x18);
    }
}
}   // namespace f4m_141934ca0

// @f4 0x141934ce0
namespace f4m_141934ce0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long DAT_145b02960;     // hkMemoryRouter::s_memoryRouter (TLS index)

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);     // 0x10
};

class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance() { return *(hkMemoryRouter*)TlsGetValue(DAT_145b02960); }
    hkMemoryAllocator& heap() { return *m_heap; }

    char pad00[0x58];
    hkMemoryAllocator* m_heap;          // 0x58
};

struct hkContainerHeapAllocator {};
struct hkStringMapOperations {};

template <class Operations, class Allocator>
class hkCachedHashMap
{
public:
    ~hkCachedHashMap() throw();
    void* m_elem;
    int m_numElems;
    int m_hashMod;
    void* m_extra;
};

template <class V, class Allocator>
class hkStringMap : public hkCachedHashMap<hkStringMapOperations, Allocator>
{
};

template <class V, class Allocator>
class hkStorageStringMap : public hkStringMap<V, Allocator>
{
public:
    ~hkStorageStringMap() throw() { clear(); }
    void clear();

    void operator delete(void* p, size_t nbytes)
    {
        if (p)
            hkMemoryRouter::getInstance().heap().blockFree(p, (int)nbytes);
    }

    void* FUN_141934ce0(uint32_t flags);
};

template <class V, class Allocator>
void* hkStorageStringMap<V, Allocator>::FUN_141934ce0(uint32_t flags)
{
    this->~hkStorageStringMap();
    if (flags & 1)
        operator delete(this, sizeof(*this));
    return this;
}

// src: PC_PDB_2019 0x141934ce0
template void* hkStorageStringMap<int, hkContainerHeapAllocator>::FUN_141934ce0(uint32_t);
}   // namespace f4m_141934ce0

// @f4 0x141934d40
namespace f4m_141934d40 {
// Havok's array base: storage, size and capacity with a "do not deallocate" flag; the allocator is passed
// to every operation that allocates or frees.

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);

    template <class T>
    void _bufFree(T* p, int numElements) { bufFree(p, numElements * int(sizeof(T))); }
};

struct hkArrayUtil
{
    // Destroys n elements, last first.
    template <class T>
    static __forceinline void destruct(T* ptr, int numElements)
    {
        for (int i = numElements - 1; i >= 0; --i)
            ptr[i].~T();
    }

    // Copy-constructs n plain-data elements from one value.
    template <class T>
    static __forceinline void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }

    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

template <class T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void _clearAndDeallocate(hkMemoryAllocator& alloc);
    void _pushBack(hkMemoryAllocator& alloc, const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T>
__forceinline void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        alloc._bufFree<T>(m_data, getCapacity());
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}

template <class T>
__forceinline void hkArrayBase<T>::_pushBack(hkMemoryAllocator& alloc, const T& t)
{
    if (m_size == getCapacity())
        hkArrayUtil::_reserveMore(alloc, this, int(sizeof(T)));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

class hkRelocationInfo
{
public:
    struct Import
    {
    public:
        void* unk00;
        void* unk08;
    };
};

// src: PC_PDB_2019 0x141934d40
template <>
void hkArrayBase<hkRelocationInfo::Import>::_pushBack(hkMemoryAllocator& alloc, hkRelocationInfo::Import const& t)
{
    if (m_size == getCapacity())
        hkArrayUtil::_reserveMore(alloc, this, int(sizeof(hkRelocationInfo::Import)));
    hkArrayUtil::constructWithCopy<hkRelocationInfo::Import>(m_data + m_size, 1, t);
    m_size++;
}
}   // namespace f4m_141934d40

// @f4 0x141934da0
namespace f4m_141934da0 {
// Havok's array base: storage, size and capacity with a "do not deallocate" flag; the allocator is passed
// to every operation that allocates or frees.

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);

    template <class T>
    void _bufFree(T* p, int numElements) { bufFree(p, numElements * int(sizeof(T))); }

    // Allocates room for at least numInOut elements and returns how many fit.
    template <class T>
    T* _bufAlloc(int& numInOut)
    {
        int numBytes = numInOut * int(sizeof(T));
        T* p = static_cast<T*>(bufAlloc(numBytes));
        numInOut = numBytes / int(sizeof(T));
        return p;
    }
};

namespace hkTrait
{
template <bool B>
struct TraitBool
{
    enum
    {
        result = B
    };
};
}

struct hkResult
{
    enum hkResultEnum
    {
        HK_SUCCESS,
        HK_FAILURE
    };

    hkResult(hkResultEnum e) : m_enum(e) {}

    hkResultEnum m_enum;
};

struct hkArrayUtil
{
    // Destroys n elements, last first.
    template <class T>
    static __forceinline void destruct(T* ptr, int numElements)
    {
        for (int i = numElements - 1; i >= 0; --i)
            ptr[i].~T();
    }

    // Copy-constructs n plain-data elements from one value.
    template <class T>
    static __forceinline void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }

    // Copies n plain-data elements.
    template <class T>
    static __forceinline void copy(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
            dst[i] = src[i];
    }

    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
};

template <class T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void _clearAndDeallocate(hkMemoryAllocator& alloc);
    void _pushBack(hkMemoryAllocator& alloc, const T& t);
    void _setSize(hkMemoryAllocator& alloc, int n, const T& fill);

protected:
    hkArrayBase& copyFromArray(hkMemoryAllocator& alloc, const hkArrayBase& a, hkTrait::TraitBool<true>);

public:

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T>
__forceinline void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        alloc._bufFree<T>(m_data, getCapacity());
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}

template <class T>
__forceinline void hkArrayBase<T>::_pushBack(hkMemoryAllocator& alloc, const T& t)
{
    if (m_size == getCapacity())
        hkArrayUtil::_reserveMore(alloc, this, int(sizeof(T)));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template <class T>
__forceinline void hkArrayBase<T>::_setSize(hkMemoryAllocator& alloc, int n, const T& fill)
{
    const int cap = getCapacity();
    if (cap < n)
    {
        int cap2 = 2 * cap;
        int newSize = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newSize, int(sizeof(T)));
    }
    hkArrayUtil::destruct<T>(m_data + n, m_size - n);
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, n - m_size, fill);
    m_size = n;
}

// The container heap allocator's shared instance.
extern hkMemoryAllocator DAT_14382a4d0;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};

template <class T, class Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    void pushBack(const T& t);
    void clearAndDeallocate();
    T* expandBy(int n);
};

template <class T, class Allocator>
__forceinline void hkArray<T, Allocator>::pushBack(const T& t)
{
    this->_pushBack(Allocator::get(), t);
}

template <class T, class Allocator>
__forceinline void hkArray<T, Allocator>::clearAndDeallocate()
{
    this->_clearAndDeallocate(Allocator::get());
}

template <class T, class Allocator>
__forceinline T* hkArray<T, Allocator>::expandBy(int n)
{
    const int oldSize = this->m_size;
    const int newSize = oldSize + n;
    const int cap = this->getCapacity();
    if (cap < newSize)
    {
        int cap2 = 2 * cap;
        hkArrayUtil::_reserve(Allocator::get(), this, (newSize < cap2) ? cap2 : newSize, int(sizeof(T)));
    }
    this->m_size += n;
    return this->m_data + oldSize;
}

class hkRelocationInfo
{
public:
    struct Import
    {
    public:
        void* unk00;
        void* unk08;
    };
};

// src: PC_PDB_2019 0x141934da0
template <>
void hkArray<hkRelocationInfo::Import, hkContainerHeapAllocator>::pushBack(hkRelocationInfo::Import const& t)
{
    this->_pushBack(hkContainerHeapAllocator::get(), t);
}
}   // namespace f4m_141934da0

// @f4 0x141934e00
namespace f4m_141934e00 {
// src: PC_PDB_2019 0x141934e00 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

class hkReferencedObject
{
public:
    hkReferencedObject() : unk08((uint32_t)0xffff0001) {}
    virtual ~hkReferencedObject();

    uint32_t unk08;   // 08
    uint8_t pad0C[0x4];
};

struct hkPointerMap_void_const_void_hkContainerHeapAllo_3f5
{
    hkPointerMap_void_const_void_hkContainerHeapAllo_3f5() : unk00(0), unk08(0), unk0C((uint32_t)0xffffffff) {}

    uint64_t unk00;   // 00
    uint32_t unk08;   // 08
    uint32_t unk0C;   // 0C
};

struct hkPointerMap_hkClass_const_int_hkContainerHeapAl_e676
{
    hkPointerMap_hkClass_const_int_hkContainerHeapAl_e676() : unk00(0), unk08(0), unk0C((uint32_t)0xffffffff) {}

    uint64_t unk00;   // 00
    uint32_t unk08;   // 08
    uint32_t unk0C;   // 0C
};

struct hkArray_void_hkContainerHeapAllocator
{
    hkArray_void_hkContainerHeapAllocator() : unk00(0), unk08(0), unk0C((uint32_t)0x80000000) {}

    uint64_t unk00;   // 00
    uint32_t unk08;   // 08
    uint32_t unk0C;   // 0C
};

namespace hkPlatformObjectWriter {
class Cache : public hkReferencedObject
{
public:
    Cache();

    hkPointerMap_void_const_void_hkContainerHeapAllo_3f5 m_platformClassFromHostClass;   // 10 hkPointerMap<void const *,void *,hkContainerHeapAllocator>
    hkPointerMap_hkClass_const_int_hkContainerHeapAl_e676 m_platformClassComputed;   // 20 hkPointerMap<hkClass const *,int,hkContainerHeapAllocator>
    hkArray_void_hkContainerHeapAllocator m_allocations;   // 30 hkArray<void *,hkContainerHeapAllocator>
};
}


hkPlatformObjectWriter::Cache::Cache()
    : m_platformClassFromHostClass(), m_platformClassComputed(), m_allocations()
{
}
}   // namespace f4m_141934e00

// @f4 0x141934f30
namespace f4m_141934f30 {
// Havok 2014.1: hkObjectCopier.h
class hkObjectCopier
{
	public:
		enum ObjectCopierFlagBits
		{
			FLAG_NONE = 0,
			FLAG_APPLY_DEFAULT_IF_SERIALIZE_IGNORED = 1,
			FLAG_RESPECT_SERIALIZE_IGNORED = 2
		};
		typedef hkFlags<ObjectCopierFlagBits, hkUint32> ObjectCopierFlags;
};

class hkTypeInfoRegistry;

// Havok 2014.1: hkDeepCopier.h
namespace hkDeepCopier
{
	typedef hkPointerMap<const void*, void*> CopyFromOriginal;

	void* __cdecl deepCopy( const void* dataIn, const hkClass& klassIn, CopyFromOriginal* copyFromOriginal,
		hkVtableClassRegistry* vtableClassRegistry = 0, hkTypeInfoRegistry* loadedObjectRegistry = 0,
		hkObjectCopier::ObjectCopierFlags flags = hkObjectCopier::FLAG_NONE );
}

// Havok 2014.1: hkStructureLayout.h
class hkStructureLayout
{
	public:
		void computeMemberOffsetsInplace( hkClass& klass, hkPointerMap<const hkClass*, int>& classesDone, hkBool32 recurse = true ) const;
};

// hkClass reflection data for hkClass itself (hkClassClass)
extern "C" const hkClass DAT_145b07d70;

// Havok 2014.1: hkPlatformObjectWriter.h
class hkPlatformObjectWriter
{
	public:
		class Cache : public hkReferencedObject
		{
			public:
				virtual ~Cache();

				hkClass* get( const hkClass* klass, const hkStructureLayout& layout );

				hkPointerMap<const void*, void*> m_platformClassFromHostClass;
				hkPointerMap<const hkClass*, int> m_platformClassComputed;
				hkArray<void*> m_allocations;
		};
};

// src: PC_PDB_2019 0x141934f30
hkClass* hkPlatformObjectWriter::Cache::get( const hkClass* klass, const hkStructureLayout& layout )
{
	void* platformClass;
	if ( m_platformClassFromHostClass.get( klass, &platformClass ) == HK_SUCCESS )
	{
		return static_cast<hkClass*>( platformClass );
	}
	hkClass* k = static_cast<hkClass*>( hkDeepCopier::deepCopy( klass, DAT_145b07d70, &m_platformClassFromHostClass ) );
	m_allocations.pushBack( k );
	layout.computeMemberOffsetsInplace( *k, m_platformClassComputed, true );
	return k;
}
}   // namespace f4m_141934f30
