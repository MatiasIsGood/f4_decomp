// src/f4staging/f4blk_141940000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>
#include <new>
#include <intrin.h>

// @f4 0x141940000
namespace f4m_141940000 {
// src: PC_PDB_2019 0x140060630 (twin 0x141940000)

struct hkMemoryAllocator_141940000 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141940000 {
    uint64_t f[2];
};

template <typename T>
struct hkArray_141940000 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141940000*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141940000<Elem_141940000>;
}   // namespace f4m_141940000

// @f4 0x141940090
namespace f4m_141940090 {
extern unsigned char DAT_14382a4d0[];
void FUN_1416dc570(void*);
void FUN_1416dc710(void*, void*);

void FUN_141940090(void* apArg1)
{
    FUN_1416dc710(apArg1, DAT_14382a4d0);
    FUN_1416dc570(apArg1);
}
}   // namespace f4m_141940090

// @f4 0x1419400c0
namespace f4m_1419400c0 {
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

void FUN_1419400c0(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_1419400c0

// @f4 0x141940110
namespace f4m_141940110 {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* memory, int numBytes);
    virtual void* bufAlloc(int& numBytes);
    virtual void bufFree(void* memory, int numBytes);
};

extern hkMemoryAllocator DAT_14382a4d0;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get()
    {
        return DAT_14382a4d0;
    }
};

struct hkResult
{
    int m_enum;
    hkResult& operator=(const hkResult&);
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& allocator, void* array, int numElems, int elemSize);
};

namespace hkResource
{
struct Export
{
    uint64_t m_data;
    uint64_t m_size;
};
}

template <class T>
class hkArrayBase
{
protected:
    enum { CAPACITY_MASK = 0x3fffffff };
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T, class Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    hkArray& operator=(const hkArray& a);
};

// src: PC_PDB_2019 0x141940110
template <>
hkArray<hkResource::Export, hkContainerHeapAllocator>&
hkArray<hkResource::Export, hkContainerHeapAllocator>::operator=(const hkArray& a)
{
    const int otherSize = a.m_size;
    const int minSize = otherSize > m_size ? m_size : otherSize;
    const int capacity = m_capacityAndFlags & CAPACITY_MASK;
    if (capacity < otherSize)
    {
        int newCapacity = otherSize;
        if (newCapacity < capacity * 2)
            newCapacity = capacity * 2;
        hkResult result = hkArrayUtil::_reserve(hkContainerHeapAllocator::get(), this, newCapacity, static_cast<int>(sizeof(hkResource::Export)));
    }

    const hkResource::Export* source = a.m_data;
    hkResource::Export* dest = m_data;
    for (int i = 0; i < minSize; ++i)
        dest[i] = source[i];

    const int count = otherSize - minSize;
    const hkResource::Export* source2 = a.m_data + minSize;
    hkResource::Export* dest2 = m_data + minSize;
    for (int i = 0; i < count; ++i)
    {
        hkResource::Export* p = dest2 + i;
        if (p)
            *p = source2[i];
    }
    m_size = otherSize;
    return *this;
}
}   // namespace f4m_141940110

// @f4 0x141940200
namespace f4m_141940200 {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* memory, int numBytes);
    virtual void* bufAlloc(int& numBytes);
    virtual void bufFree(void* memory, int numBytes);
};

extern hkMemoryAllocator DAT_14382a4d0;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get()
    {
        return DAT_14382a4d0;
    }
};

struct hkResult
{
    int m_enum;
    hkResult& operator=(const hkResult&);
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& allocator, void* array, int numElems, int elemSize);
};

namespace hkResource
{
struct Import
{
    uint64_t m_data;
    uint64_t m_size;
};
}

template <class T>
class hkArrayBase
{
protected:
    enum { CAPACITY_MASK = 0x3fffffff };
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T, class Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    hkArray& operator=(const hkArray& a);
};

// src: PC_PDB_2019 0x141940200
template <>
hkArray<hkResource::Import, hkContainerHeapAllocator>&
hkArray<hkResource::Import, hkContainerHeapAllocator>::operator=(const hkArray& a)
{
    const int otherSize = a.m_size;
    const int minSize = otherSize > m_size ? m_size : otherSize;
    const int capacity = m_capacityAndFlags & CAPACITY_MASK;
    if (capacity < otherSize)
    {
        int newCapacity = otherSize;
        if (newCapacity < capacity * 2)
            newCapacity = capacity * 2;
        hkResult result = hkArrayUtil::_reserve(hkContainerHeapAllocator::get(), this, newCapacity, static_cast<int>(sizeof(hkResource::Import)));
    }

    const hkResource::Import* source = a.m_data;
    hkResource::Import* dest = m_data;
    for (int i = 0; i < minSize; ++i)
        dest[i] = source[i];

    const int count = otherSize - minSize;
    const hkResource::Import* source2 = a.m_data + minSize;
    hkResource::Import* dest2 = m_data + minSize;
    for (int i = 0; i < count; ++i)
    {
        hkResource::Import* p = dest2 + i;
        if (p)
            *p = source2[i];
    }
    m_size = otherSize;
    return *this;
}
}   // namespace f4m_141940200

// @f4 0x141940320
namespace f4m_141940320 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_14193f2e0(void* self);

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

hkObj* target_141940320(hkObj* self, uint32_t flags) {
    FUN_14193f2e0(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0xa8 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141940320

// @f4 0x141940380
namespace f4m_141940380 {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x141940380)

struct hkMemoryAllocator_141940380 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem_141940380 {
    uint64_t f[2];
};

template <typename T>
struct hkArrayBase_141940380 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator_141940380& a) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            a.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase_141940380<Elem_141940380>;
}   // namespace f4m_141940380

// @f4 0x1419403e0
namespace f4m_1419403e0 {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x1419403e0)

struct hkMemoryAllocator_1419403e0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem_1419403e0 {
    uint64_t f[2];
};

template <typename T>
struct hkArrayBase_1419403e0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator_1419403e0& a) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            a.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase_1419403e0<Elem_1419403e0>;
}   // namespace f4m_1419403e0

// @f4 0x141940440
namespace f4m_141940440 {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x141940440)

struct hkMemoryAllocator_141940440 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem_141940440 {
    uint64_t f[2];
};

template <typename T>
struct hkArrayBase_141940440 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator_141940440& a) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            a.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase_141940440<Elem_141940440>;
}   // namespace f4m_141940440

// @f4 0x1419404a0
namespace f4m_1419404a0 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem_1419404a0 {
    uint8_t unk00[16];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    hkResult _reserve(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x1419404a0
template <>
hkResult hkArrayBase<Elem_1419404a0>::_reserve(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem_1419404a0)));
    }
    return hkResult(0);
}
}   // namespace f4m_1419404a0

// @f4 0x1419404f0
namespace f4m_1419404f0 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem_1419404f0 {
    uint8_t unk00[16];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    hkResult _reserve(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x1419404f0
template <>
hkResult hkArrayBase<Elem_1419404f0>::_reserve(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem_1419404f0)));
    }
    return hkResult(0);
}
}   // namespace f4m_1419404f0

// @f4 0x141940590
namespace f4m_141940590 {
// src: PC_PDB_2019 0x140060630 (twin 0x141940590)

struct hkMemoryAllocator_141940590 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141940590 {
    uint64_t f[2];
};

template <typename T>
struct hkArray_141940590 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141940590*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141940590<Elem_141940590>;
}   // namespace f4m_141940590

// @f4 0x1419405f0
namespace f4m_1419405f0 {
// src: PC_PDB_2019 0x140060630 (twin 0x1419405f0)

struct hkMemoryAllocator_1419405f0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_1419405f0 {
    uint64_t f[2];
};

template <typename T>
struct hkArray_1419405f0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1419405f0*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1419405f0<Elem_1419405f0>;
}   // namespace f4m_1419405f0

// @f4 0x141940650
namespace f4m_141940650 {
// src: PC_PDB_2019 0x140060630 (twin 0x141940650)

struct hkMemoryAllocator_141940650 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141940650 {
    uint64_t f[2];
};

template <typename T>
struct hkArray_141940650 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141940650*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141940650<Elem_141940650>;
}   // namespace f4m_141940650

// @f4 0x141940710
namespace f4m_141940710 {
class hkMemoryAllocator { public: virtual void v0(); };

struct hkResult { int r; hkResult() : r(0) {} ~hkResult() throw() {} };
struct hkArrayUtil { static hkResult _reserve(hkMemoryAllocator& a, void* arr, int n, int sz); };

namespace hkTrait { template <int B> struct TraitBool {}; }

namespace hkResource {
struct Export
{
    const char* m_name;
    void* m_data;
};
}

template <class T> struct hkArrayBase
{
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    hkArrayBase& copyFromArray(hkMemoryAllocator& alloc, const hkArrayBase& a, hkTrait::TraitBool<0>);
    static void copyArray(hkResource::Export* dst, const hkResource::Export* src, int n)
    {
        for (int i = 0; i < n; i++)
            dst[i] = src[i];
    }
    static void constructArray(hkResource::Export* dst, const hkResource::Export* src, int n)
    {
        for (int i = 0; i < n; i++)
            new (dst + i) hkResource::Export(src[i]);
    }

};

// src: PC_PDB_2019 0x141940710
template <>
hkArrayBase<hkResource::Export>& hkArrayBase<hkResource::Export>::copyFromArray(hkMemoryAllocator& alloc, const hkArrayBase<hkResource::Export>& a, hkTrait::TraitBool<0>)
{
    int n = a.m_size;
    int common = n > m_size ? m_size : n;
    int cap = getCapacity();
    if (cap < n)
    {
        int grown = cap * 2;
        hkResult r = hkArrayUtil::_reserve(alloc, this, n < grown ? grown : n, sizeof(hkResource::Export));
    }
    copyArray(m_data, a.m_data, common);
    constructArray(m_data + common, a.m_data + common, n - common);
    m_size = n;
    return *this;
}
}   // namespace f4m_141940710

// @f4 0x141940800
namespace f4m_141940800 {
class hkMemoryAllocator { public: virtual void v0(); };

struct hkResult { int r; hkResult() : r(0) {} ~hkResult() throw() {} };
struct hkArrayUtil { static hkResult _reserve(hkMemoryAllocator& a, void* arr, int n, int sz); };

namespace hkTrait { template <int B> struct TraitBool {}; }

namespace hkResource {
struct Import
{
    const char* m_identifier;
    void* m_location;
};
}

template <class T> struct hkArrayBase
{
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    hkArrayBase& copyFromArray(hkMemoryAllocator& alloc, const hkArrayBase& a, hkTrait::TraitBool<0>);
};

// src: PC_PDB_2019 0x141940800
template <>
hkArrayBase<hkResource::Import>& hkArrayBase<hkResource::Import>::copyFromArray(hkMemoryAllocator& alloc, const hkArrayBase<hkResource::Import>& a, hkTrait::TraitBool<0>)
{
    typedef hkResource::Import T;
    const int n = a.m_size;
    const int common = n > m_size ? m_size : n;
    const int cap = getCapacity();
    if (cap < n)
    {
        int cap2 = cap * 2;
        hkArrayUtil::_reserve(alloc, this, n < cap2 ? cap2 : n, sizeof(T));
    }
    const T* src = a.m_data;
    T* dst = m_data;
    for (int i = 0; i < common; ++i)
        dst[i] = src[i];
    const T* srcTail = a.m_data + common;
    T* tail = m_data + common;
    const int rest = n - common;
    for (int i = 0; i < rest; ++i)
        new (&tail[i]) T(srcTail[i]);
    m_size = n;
    return *this;
}
}   // namespace f4m_141940800

// @f4 0x141940940
namespace f4m_141940940 {
// Accessor for the callback object (RTTI: bnet::Callback<bnet_std::void_t,
// bnet::HttpResponseInfo>, virtual slot 3): returns the pointer held at offset 0x18.
class Unk142596440 {
public:
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* FUN_141940940();
};

void* Unk142596440::FUN_141940940() {
    return unk18;
}
}   // namespace f4m_141940940

// @f4 0x141940950
namespace f4m_141940950 {
struct Entry
{
    uint64_t value;
    uint8_t unknown008[0x8];
};

struct Container
{
    Entry* entries;
    uint8_t unknown008[0x4];
    int32_t count;
};

int64_t FUN_141940950(Container* object, int32_t startIndex)
{
    int64_t count = object->count;
    int32_t nextIndex = startIndex + 1;
    int64_t index = nextIndex;
    if (index <= count)
    {
        Entry* entry = object->entries + index;
        do
        {
            if (entry->value != -1)
                break;
            ++index;
            ++nextIndex;
            ++entry;
        } while (index <= count);
    }
    return nextIndex;
}
}   // namespace f4m_141940950

// @f4 0x141940990
namespace f4m_141940990 {
// src: PC_PDB_2019 0x141940990  int hkArrayBase<hkResource::Import>::FUN_141940990() const
struct hkArrayBase
{
    void** vtbl;              // 0x00
    int size;                 // 0x08
    int FUN_141940990() const;
};

int hkArrayBase::FUN_141940990() const
{
    return size;
}
}   // namespace f4m_141940990

// @f4 0x1419409a0
namespace f4m_1419409a0 {
// src: PC_PDB_2019 0x1419409a0  int hkArrayBase<hkResource::Export>::FUN_1419409a0() const
struct hkArrayBase
{
    void** vtbl;              // 0x00
    int size;                 // 0x08
    int FUN_1419409a0() const;
};

int hkArrayBase::FUN_1419409a0() const
{
    return size;
}
}   // namespace f4m_1419409a0

// @f4 0x1419409b0
namespace f4m_1419409b0 {
// src: PC_PDB_2019 0x1419409b0  int hkStringMap<hkTypeInfo const*,hkContainerHeapAllocator>::FUN_1419409b0() const
struct hkArrayBase
{
    void** vtbl;              // 0x00
    int size;                 // 0x08
    int FUN_1419409b0() const;
};

int hkArrayBase::FUN_1419409b0() const
{
    return size;
}
}   // namespace f4m_1419409b0

// @f4 0x1419409c0
namespace f4m_1419409c0 {
// src: PC_PDB_2019 0x1419409c0  int hkStringMap<hkTypeInfo const*,hkContainerHeapAllocator>::FUN_1419409c0() const
struct hkArrayBase
{
    void** vtbl;              // 0x00
    int size;                 // 0x08
    int FUN_1419409c0() const;
};

int hkArrayBase::FUN_1419409c0() const
{
    return size;
}
}   // namespace f4m_1419409c0

// @f4 0x1419409d0
namespace f4m_1419409d0 {
struct Table_1419409d0
{
    void** entries;   
};

void* FUN_1419409d0(Table_1419409d0* table, int index)
{
    return table->entries[index * 2 + 1];
}
}   // namespace f4m_1419409d0

// @f4 0x1419409e0
namespace f4m_1419409e0 {
void FUN_1416dc990();

void FUN_1419409e0(void)
{
    FUN_1416dc990();
    return;
}
}   // namespace f4m_1419409e0

// @f4 0x1419409f0
namespace f4m_1419409f0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0xc];
    int mc; // +0xc
};

struct Object2
{
    unsigned char m0; // +0x0
};


Object2* FUN_1419409f0(Object* apArg1, Object2* apArg2, int apArg3)
{
    apArg2->m0 = (apArg3 <= apArg1->mc);
    return apArg2;
}
}   // namespace f4m_1419409f0

// @f4 0x141940b70
namespace f4m_141940b70 {
struct Obj_141940b70
{
    void* FUN_141940b70();
};

void* Obj_141940b70::FUN_141940b70()
{
    return 0;
}
}   // namespace f4m_141940b70

// @f4 0x141940d00
namespace f4m_141940d00 {
// src: PC_PDB_2019 0x141940d00

struct hkContainerHeapAllocator
{
};

class hkResource
{
public:
    struct Import
    {
    };

    struct Export
    {
    };

    virtual void getClassName() const;

    char data[8];
};

template <class T>
class hkArrayBase
{
    const T* m_data;
    unsigned int m_size;
};

template <class T, class A>
class hkArray : hkArrayBase<T>
{
};

struct hkVariant
{
    unsigned char data[16];
};

template <class T>
struct hkRefPtr
{
    T* m_p;
};

class hkClassNameRegistry
{
};

class hkTypeInfoRegistry
{
};

class hkObjectResource : public hkResource
{
public:
    virtual void getImportsExports(hkArray<hkResource::Import, hkContainerHeapAllocator>& impOut, hkArray<hkResource::Export, hkContainerHeapAllocator>& expOut) const;

    hkVariant m_topLevelObject;
    hkRefPtr<hkClassNameRegistry const> m_classRegistry;
    hkRefPtr<hkTypeInfoRegistry const> m_typeRegistry;
};

static_assert(sizeof(hkResource) == 16, "hkResource size");
static_assert(sizeof(hkArray<hkResource::Import, hkContainerHeapAllocator>) == 16, "hkArray Import size");
static_assert(sizeof(hkArray<hkResource::Export, hkContainerHeapAllocator>) == 16, "hkArray Export size");
static_assert(sizeof(hkVariant) == 16, "hkVariant size");
static_assert(sizeof(hkRefPtr<hkClassNameRegistry const>) == 8, "hkRefPtr size");
static_assert(offsetof(hkObjectResource, m_topLevelObject) == 16, "m_topLevelObject offset");
static_assert(offsetof(hkObjectResource, m_classRegistry) == 32, "m_classRegistry offset");
static_assert(offsetof(hkObjectResource, m_typeRegistry) == 40, "m_typeRegistry offset");
static_assert(sizeof(hkObjectResource) == 48, "hkObjectResource size");

void hkObjectResource::getImportsExports(hkArray<hkResource::Import, hkContainerHeapAllocator>& impOut, hkArray<hkResource::Export, hkContainerHeapAllocator>& expOut) const
{
}
}   // namespace f4m_141940d00

// @f4 0x141940d10
namespace f4m_141940d10 {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint64_t FUN_1414ff3b0(uint64_t);
extern uint64_t FUN_1414ff470(uint64_t, uint64_t, uint64_t);

uint64_t FUN_141940d10(int64_t argument1,int64_t argument2)
{
  int64_t *value1;
  uint64_t value2;
  uint64_t value3;
  char *value4;
  uint8_t buffer10 [8];

  if (argument2 != 0) {
    value1 = *(int64_t **)(argument1 + 0x20);
    value2 = FUN_1414ff3b0((uint64_t)(*(uint64_t *)(argument1 + 0x18)));
    value2 = ((Callback2R)(*(uint64_t *)(*value1 + 0x28)))((uint64_t)(value1), (uint64_t)(value2));
    value3 = ((Callback2R)(*(uint64_t *)(*value1 + 0x28)))((uint64_t)(value1), (uint64_t)(argument2));
    value4 = (char *)FUN_1414ff470((uint64_t)(value3), (uint64_t)(buffer10), (uint64_t)(value2));
    if (*value4 == '\0') {
      return 0;
    }
  }
  return *(uint64_t *)(argument1 + 0x10);
}
}   // namespace f4m_141940d10

// @f4 0x141940da0
namespace f4m_141940da0 {
// An object resource: the vtable, then the two object pointers it can give away.
struct hkObjectResource {
    void** m_vtable;
    void* unk08;
    void* m_topLevelObject;   // 10
    void* m_secondaryObject;  // 18
};

// Calls the virtual function in slot 7 (taking the contents pointer); when it returns something, forgets both
// cached object pointers. Returns the pointer from the virtual call.
void* FUN_141940da0(hkObjectResource* self) {
    void* result = ((void* (*)(hkObjectResource*))self->m_vtable[7])(self);
    if (result) {
        self->m_topLevelObject = 0;
        self->m_secondaryObject = 0;
    }
    return result;
}
}   // namespace f4m_141940da0

// @f4 0x141940dd0
namespace f4m_141940dd0 {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
};

void FUN_1414ff3b0(void*);

void FUN_141940dd0(Object* apArg1)
{
    FUN_1414ff3b0(apArg1->m18);
}
}   // namespace f4m_141940dd0

// @f4 0x141940de0
namespace f4m_141940de0 {
struct Object;

struct Object
{
    uint8_t pad0[0x20];
    void* m20; // +0x20
};



struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    int32_t m8; // +0x8
};

static inline void HkAddReference(void* p)
{
    HkReferencedObject* o;
    o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        unsigned long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal + 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
    }
}

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o;
    o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word;
        word = (long*)&o->m8;
        unsigned long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = ((oldVal - 1) & 0xffff) | (oldVal & 0xffff0000);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void FUN_141940de0(Object* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        HkAddReference(apArg2);
    }
    if (apArg1->m20)
    {
        auto t1 = apArg1->m20;
        HkRemoveReference(t1);
    }
    apArg1->m20 = apArg2;
}
}   // namespace f4m_141940de0

// @f4 0x141940e70
namespace f4m_141940e70 {
struct Object;

struct Object
{
    uint8_t pad0[0x28];
    void* m28;
};

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    int m8;
};

static inline void HkAddReference(void* p)
{
    HkReferencedObject* o;
    o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal + 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
    }
}

static inline void HkRemoveReference(void* __restrict p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void FUN_141940e70(Object* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        HkAddReference(apArg2);
    }
    if (apArg1->m28)
    {
        HkRemoveReference(apArg1->m28);
    }
    apArg1->m28 = apArg2;
}
}   // namespace f4m_141940e70

// @f4 0x141940f00
namespace f4m_141940f00 {
class hkBool
{
public:
	hkBool();
	hkBool(bool b);
	hkBool(const hkBool& b);
	operator bool() const { return m_bool != 0; }
	bool m_bool;
};

class hkClass
{
public:
	hkBool isSuperClass(const hkClass& klass) const;
};

class hkClassNameRegistry
{
public:
	virtual void slot0();
	virtual void slot1();
	virtual void slot2();
	virtual void slot3();
	virtual void slot4();
	virtual const hkClass* getClassByName(const char* name) const;
};

// src: PC_PDB_2019 0x141940f00
bool baseOrSameClass(const char* typeName, const char* topLevelClassName, const hkClassNameRegistry& classReg)
{
	const hkClass* topLevelClass = classReg.getClassByName(topLevelClassName);
	const hkClass* typeClass = classReg.getClassByName(typeName);
	return typeClass->isSuperClass(*topLevelClass);
}
}   // namespace f4m_141940f00

// @f4 0x141940f70
namespace f4m_141940f70 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void FUN_141940f70(uint64_t argument1,uint32_t argument2)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
                     ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(argument2));
  return;
}
}   // namespace f4m_141940f70
