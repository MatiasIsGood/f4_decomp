// src/f4staging/f4blk_1425e0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <algorithm>
#include <cstring>
#include <atomic>

// @f4 0x1425e8000
namespace f4m_1425e8000 {
uint64_t* FUN_1425e8000(uint64_t* sourceBegin, uint64_t* sourceEnd, uint64_t* destination)
{
    size_t count = sourceEnd - sourceBegin;
    uint64_t* target = destination - count;
    memmove(target, sourceBegin, count * sizeof(uint64_t));
    return target;
}
}   // namespace f4m_1425e8000

// @f4 0x1425e8060
namespace f4m_1425e8060 {
typedef bool (*SiftCompare_1425e8060)(void* lhs, void* rhs);

void FUN_1425e8060(void** first, void** last, SiftCompare_1425e8060 compare)
{
    void* pivot = last[-1];
    int64_t count = (int64_t)((char*)last - (char*)first - 8) >> 3;
    int64_t child = 2;
    int64_t hole = 0;

    last[-1] = first[0];

    while (child < count)
    {
        if (compare(first[child], first[child - 1]))
            --child;
        first[hole] = first[child];
        hole = child;
        child = child * 2 + 2;
    }

    if (child == count)
    {
        first[hole] = first[count - 1];
        hole = count - 1;
    }

    int64_t parent = (hole - 1) / 2;
    while (hole > 0 && compare(first[parent], pivot))
    {
        first[hole] = first[parent];
        hole = parent;
        parent = (parent - 1) / 2;
    }

    first[hole] = pivot;
}
}   // namespace f4m_1425e8060

// @f4 0x1425e8160
namespace f4m_1425e8160 {
struct HeapItem;

typedef bool (*HeapItemLess)(HeapItem* left, HeapItem* right);

// Heap push step (std::_Push_heap): moves the hole up past parents that order before value, then fills it.
void FUN_1425e8160(HeapItem** first, ptrdiff_t hole, ptrdiff_t top, HeapItem*& value, HeapItemLess less)
{
    for (ptrdiff_t index = (hole - 1) / 2; top < hole && less(first[index], value); index = (hole - 1) / 2)
    {
        first[hole] = first[index];
        hole = index;
    }
    first[hole] = value;
}
}   // namespace f4m_1425e8160

// @f4 0x1425e8210
namespace f4m_1425e8210 {
struct ConfigurationEntry;

typedef bool (*ConfigurationLess)(ConfigurationEntry*, ConfigurationEntry*);

std::pair<ConfigurationEntry**, ConfigurationEntry**> FUN_1425e8400(ConfigurationEntry** ppFirst, ConfigurationEntry** ppLast, ConfigurationLess pfnLess);
void FUN_1425e7bb0(ConfigurationEntry** ppFirst, ConfigurationEntry** ppLast, ConfigurationLess pfnLess, ConfigurationEntry** ppValue);
void FUN_1425e8350(ConfigurationEntry** ppFirst, ConfigurationEntry** ppLast, ConfigurationLess pfnLess);
void MakeConfigurationHeap(ConfigurationEntry** ppFirst, ConfigurationEntry** ppLast, ConfigurationLess pfnLess, __int64* piDiff, ConfigurationEntry** ppValue);

void FUN_1425e8210(ConfigurationEntry** ppFirst, ConfigurationEntry** ppLast, __int64 iIdeal, ConfigurationLess pfnLess)
{
    __int64 iCount;
    for (; 32 < (iCount = ppLast - ppFirst) && 0 < iIdeal;) {
        std::pair<ConfigurationEntry**, ConfigurationEntry**> kMid = FUN_1425e8400(ppFirst, ppLast, pfnLess);
        iIdeal /= 2;
        iIdeal += iIdeal / 2;
        if (kMid.first - ppFirst < ppLast - kMid.second) {
            FUN_1425e8210(ppFirst, kMid.first, iIdeal, pfnLess);
            ppFirst = kMid.second;
        } else {
            FUN_1425e8210(kMid.second, ppLast, iIdeal, pfnLess);
            ppLast = kMid.first;
        }
    }
    if (32 < iCount) {
        if (1 < ppLast - ppFirst)
            MakeConfigurationHeap(ppFirst, ppLast, pfnLess, 0, 0);
        FUN_1425e8350(ppFirst, ppLast, pfnLess);
    } else if (1 < iCount) {
        FUN_1425e7bb0(ppFirst, ppLast, pfnLess, 0);
    }
}
}   // namespace f4m_1425e8210

// @f4 0x1425e8350
namespace f4m_1425e8350 {
struct SortItem;

typedef bool (*ItemLess)(SortItem* left, SortItem* right);

void FUN_1425e8060(SortItem** first, SortItem** last, ItemLess less, SortItem** valueType);

// std::_Sort_heap: repeatedly pops the largest item to the end of the shrinking heap.
void FUN_1425e8350(SortItem** first, SortItem** last, ItemLess less)
{
    for (; 1 < last - first; --last)
        FUN_1425e8060(first, last, less, 0);
}
}   // namespace f4m_1425e8350

// @f4 0x1425e83c0
namespace f4m_1425e83c0 {
struct NonscalarPtrIteratorTag {};
struct WrappedAllocator {};

void* FUN_1425e85f0(void* first, void* last, void* dest, WrappedAllocator* allocator, void* category, NonscalarPtrIteratorTag tag);

// A std::vector instantiation (element type not recoverable from the copy).
class Vector_1425e83c0
{
public:
    void* Ucopy(void* first, void* last, void* dest);
};

// src: reasoned name (std::vector::_Ucopy: uninitialized copy of [first, last) to dest with the vector's allocator)
void* Vector_1425e83c0::Ucopy(void* first, void* last, void* dest)
{
    WrappedAllocator allocator;
    return FUN_1425e85f0(first, last, dest, &allocator, 0, NonscalarPtrIteratorTag());
}
}   // namespace f4m_1425e83c0

// @f4 0x1425e8400
namespace f4m_1425e8400 {
struct ConfigurationEntry;

typedef bool (*ConfigurationLess)(ConfigurationEntry*, ConfigurationEntry*);

void FUN_1425e7ee0(ConfigurationEntry** ppFirst, ConfigurationEntry** ppMid, ConfigurationEntry** ppLast, ConfigurationLess pfnLess);

std::pair<ConfigurationEntry**, ConfigurationEntry**> FUN_1425e8400(ConfigurationEntry** ppFirst, ConfigurationEntry** ppLast, ConfigurationLess pfnLess)
{
    ConfigurationEntry** ppMid = ppFirst + (ppLast - ppFirst) / 2;
    FUN_1425e7ee0(ppFirst, ppMid, ppLast - 1, pfnLess);
    ConfigurationEntry** ppPfirst = ppMid;
    ConfigurationEntry** ppPlast = ppPfirst + 1;
    while (ppFirst < ppPfirst && !pfnLess(*(ppPfirst - 1), *ppPfirst) && !pfnLess(*ppPfirst, *(ppPfirst - 1)))
        --ppPfirst;
    while (ppPlast < ppLast && !pfnLess(*ppPlast, *ppPfirst) && !pfnLess(*ppPfirst, *ppPlast))
        ++ppPlast;
    ConfigurationEntry** ppGfirst = ppPlast;
    ConfigurationEntry** ppGlast = ppPfirst;
    for (;;) {
        for (; ppGfirst < ppLast; ++ppGfirst) {
            if (pfnLess(*ppPfirst, *ppGfirst))
                ;
            else if (pfnLess(*ppGfirst, *ppPfirst))
                break;
            else
                std::iter_swap(ppPlast++, ppGfirst);
        }
        for (; ppFirst < ppGlast; --ppGlast) {
            if (pfnLess(*(ppGlast - 1), *ppPfirst))
                ;
            else if (pfnLess(*ppPfirst, *(ppGlast - 1)))
                break;
            else
                std::iter_swap(--ppPfirst, ppGlast - 1);
        }
        if (ppGlast == ppFirst && ppGfirst == ppLast)
            return std::pair<ConfigurationEntry**, ConfigurationEntry**>(ppPfirst, ppPlast);
        if (ppGlast == ppFirst) {
            if (ppPlast != ppGfirst)
                std::iter_swap(ppPfirst, ppPlast);
            ++ppPlast;
            std::iter_swap(ppPfirst++, ppGfirst++);
        } else if (ppGfirst == ppLast) {
            if (--ppGlast != --ppPfirst)
                std::iter_swap(ppGlast, ppPfirst);
            std::iter_swap(ppPfirst, --ppPlast);
        } else {
            std::iter_swap(ppGfirst++, --ppGlast);
        }
    }
}
}   // namespace f4m_1425e8400

// @f4 0x1425e85f0
namespace f4m_1425e85f0 {
// addr: 0x1425e85f0
// src: Fallout copy helper

void* FUN_1425e85f0(const uint64_t* begin, const uint64_t* end, uint64_t* output)
{
    try {
        if (begin != end) {
            do {
                if (output != nullptr) {
                    *output = *begin;
                }
                output++;
                begin++;
            } while (begin != end);
        }
    } catch (...) {
        throw;
    }
    return output;
}
}   // namespace f4m_1425e85f0

// @f4 0x1425e8630
namespace f4m_1425e8630 {
struct NonscalarPtrIteratorTag {};

void* FUN_1425e85f0(void* first, void* last, void* dest, void* allocator, void* category, NonscalarPtrIteratorTag tag);

// src: reasoned name (std::_Uninitialized_copy: forwards to the range copy with its iterator-category arguments)
void* UninitializedCopy_1425e8630(void* first, void* last, void* dest, void* allocator)
{
    return FUN_1425e85f0(first, last, dest, allocator, 0, NonscalarPtrIteratorTag());
}
}   // namespace f4m_1425e8630

// @f4 0x1425e8650
namespace f4m_1425e8650 {
struct NonscalarPtrIteratorTag {};

void* FUN_1425e85f0(void* first, void* last, void* dest, void* allocator, void* category, NonscalarPtrIteratorTag tag);

// src: reasoned name (std::_Uninitialized_copy: forwards to the range copy with its iterator-category arguments)
void* UninitializedCopy_1425e8650(void* first, void* last, void* dest, void* allocator)
{
    return FUN_1425e85f0(first, last, dest, allocator, 0, NonscalarPtrIteratorTag());
}
}   // namespace f4m_1425e8650

// @f4 0x1425e8800
namespace f4m_1425e8800 {
void FUN_1425e7cb0(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64);

void FUN_1425e8800(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3)
{
	FUN_1425e7cb0(auiArg0, auiArg1, auiArg2, auiArg3, 0);
}
}   // namespace f4m_1425e8800

// @f4 0x1425e8820
namespace f4m_1425e8820 {
void FUN_1425e7d40(void* first, void* last, void* extra, uint64_t flags, uint64_t options);

void FUN_1425e8820(uint8_t* first, uint8_t* last, void* extra)
{
    int64_t count = (last - first) & ~7;
    if (count > 8)
        FUN_1425e7d40(first, last, extra, 0, 0);
}
}   // namespace f4m_1425e8820

// @f4 0x1425e88a0
namespace f4m_1425e88a0 {
// src: PDB 1.10.155

extern "C" void* DAT_14257ab30;
extern "C" void* DAT_14257a1b0;

struct Allocator_1425e88a0 {
    uint8_t unk00[0x10];
    Allocator_1425e88a0() {}
};
Allocator_1425e88a0* FUN_1425a7e60(Allocator_1425e88a0* dst, void* a1, void* a2);
void FUN_1425a7e40(Allocator_1425e88a0* dst, const Allocator_1425e88a0* src);

namespace bnet {
namespace _impl {
struct __declspec(novtable) PoolBase_1425e88a0 {
    virtual ~PoolBase_1425e88a0();
};
template <int ElemSz, int Count>
class FixedPool : public PoolBase_1425e88a0 {
public:
    virtual ~FixedPool();
    Allocator_1425e88a0 alloc;
    uint8_t storage[ElemSz * Count];
    void* freePtrs[Count];
    uint32_t usedCount;
    uint32_t freeCount;

    __forceinline FixedPool(const Allocator_1425e88a0& a)
    {
        FUN_1425a7e40(&alloc, &a);
        usedCount = 0;
        freeCount = 0;
        void** dst = freePtrs;
        uint8_t* p = storage;
        for (size_t i = Count; i != 0; --i) {
            *dst = p;
            p += ElemSz;
            ++dst;
        }
    }
};
}
struct __declspec(novtable) ConfigPoolBase_1425e88a0 {
    virtual ~ConfigPoolBase_1425e88a0();
};
class ConfigurationEntryBoolean;
template <class EntryT, class ValT>
class ConfigurationEntryPool : public ConfigPoolBase_1425e88a0 {
public:
    virtual ~ConfigurationEntryPool();
    _impl::FixedPool<0x98, 50> pool;

    ConfigurationEntryPool();
};
}

template <>
bnet::ConfigurationEntryPool<bnet::ConfigurationEntryBoolean, bool>::ConfigurationEntryPool()
    : pool(*FUN_1425a7e60(&Allocator_1425e88a0(), &DAT_14257a1b0, &DAT_14257ab30))
{
}
}   // namespace f4m_1425e88a0

// @f4 0x1425e8940
namespace f4m_1425e8940 {
// src: PDB 1.10.155

extern "C" void* DAT_14257ab30;
extern "C" void* DAT_14257a1b0;

struct Allocator_1425e8940 {
    uint8_t unk00[0x10];
    Allocator_1425e8940() {}
};
Allocator_1425e8940* FUN_1425a7e60(Allocator_1425e8940* dst, void* a1, void* a2);
void FUN_1425a7e40(Allocator_1425e8940* dst, const Allocator_1425e8940* src);

namespace bnet {
namespace _impl {
struct __declspec(novtable) PoolBase_1425e8940 {
    virtual ~PoolBase_1425e8940();
};
template <int ElemSz, int Count>
class FixedPool : public PoolBase_1425e8940 {
public:
    virtual ~FixedPool();
    Allocator_1425e8940 alloc;
    uint8_t storage[ElemSz * Count];
    void* freePtrs[Count];
    uint32_t usedCount;
    uint32_t freeCount;

    __forceinline FixedPool(const Allocator_1425e8940& a)
    {
        FUN_1425a7e40(&alloc, &a);
        usedCount = 0;
        freeCount = 0;
        void** dst = freePtrs;
        uint8_t* p = storage;
        for (size_t i = Count; i != 0; --i) {
            *dst = p;
            p += ElemSz;
            ++dst;
        }
    }
};
}
struct __declspec(novtable) ConfigPoolBase_1425e8940 {
    virtual ~ConfigPoolBase_1425e8940();
};
class ConfigurationEntryFloat;
template <class EntryT, class ValT>
class ConfigurationEntryPool : public ConfigPoolBase_1425e8940 {
public:
    virtual ~ConfigurationEntryPool();
    _impl::FixedPool<0x98, 50> pool;

    ConfigurationEntryPool();
};
}

template <>
bnet::ConfigurationEntryPool<bnet::ConfigurationEntryFloat, float>::ConfigurationEntryPool()
    : pool(*FUN_1425a7e60(&Allocator_1425e8940(), &DAT_14257a1b0, &DAT_14257ab30))
{
}
}   // namespace f4m_1425e8940

// @f4 0x1425e89e0
namespace f4m_1425e89e0 {
// src: PDB 1.10.155

extern "C" void* DAT_14257ab30;
extern "C" void* DAT_14257a1b0;

struct Allocator_1425e89e0 {
    uint8_t unk00[0x10];
    Allocator_1425e89e0() {}
};
Allocator_1425e89e0* FUN_1425a7e60(Allocator_1425e89e0* dst, void* a1, void* a2);
void FUN_1425a7e40(Allocator_1425e89e0* dst, const Allocator_1425e89e0* src);

namespace bnet {
namespace _impl {
struct __declspec(novtable) PoolBase_1425e89e0 {
    virtual ~PoolBase_1425e89e0();
};
template <int ElemSz, int Count>
class FixedPool : public PoolBase_1425e89e0 {
public:
    virtual ~FixedPool();
    Allocator_1425e89e0 alloc;
    uint8_t storage[ElemSz * Count];
    void* freePtrs[Count];
    uint32_t usedCount;
    uint32_t freeCount;

    __forceinline FixedPool(const Allocator_1425e89e0& a)
    {
        FUN_1425a7e40(&alloc, &a);
        usedCount = 0;
        freeCount = 0;
        void** dst = freePtrs;
        uint8_t* p = storage;
        for (size_t i = Count; i != 0; --i) {
            *dst = p;
            p += ElemSz;
            ++dst;
        }
    }
};
}
struct __declspec(novtable) ConfigPoolBase_1425e89e0 {
    virtual ~ConfigPoolBase_1425e89e0();
};
class ConfigurationEntryInteger;
template <class EntryT, class ValT>
class ConfigurationEntryPool : public ConfigPoolBase_1425e89e0 {
public:
    virtual ~ConfigurationEntryPool();
    _impl::FixedPool<0x98, 50> pool;

    ConfigurationEntryPool();
};
}

template <>
bnet::ConfigurationEntryPool<bnet::ConfigurationEntryInteger, int>::ConfigurationEntryPool()
    : pool(*FUN_1425a7e60(&Allocator_1425e89e0(), &DAT_14257a1b0, &DAT_14257ab30))
{
}
}   // namespace f4m_1425e89e0

// @f4 0x1425e8a80
namespace f4m_1425e8a80 {
// src: PDB 1.10.155

extern "C" void* DAT_14257ab30;
extern "C" void* DAT_14257a1b0;

struct Allocator_1425e8a80 {
    uint8_t unk00[0x10];
    Allocator_1425e8a80() {}
};
Allocator_1425e8a80* FUN_1425a7e60(Allocator_1425e8a80* dst, void* a1, void* a2);
void FUN_1425a7e40(Allocator_1425e8a80* dst, const Allocator_1425e8a80* src);

namespace bnet {
namespace _impl {
struct __declspec(novtable) PoolBase_1425e8a80 {
    virtual ~PoolBase_1425e8a80();
};
template <int ElemSz, int Count>
class FixedPool : public PoolBase_1425e8a80 {
public:
    virtual ~FixedPool();
    Allocator_1425e8a80 alloc;
    uint8_t storage[ElemSz * Count];
    void* freePtrs[Count];
    uint32_t usedCount;
    uint32_t freeCount;

    __forceinline FixedPool(const Allocator_1425e8a80& a)
    {
        FUN_1425a7e40(&alloc, &a);
        usedCount = 0;
        freeCount = 0;
        void** dst = freePtrs;
        uint8_t* p = storage;
        for (size_t i = Count; i != 0; --i) {
            *dst = p;
            p += ElemSz;
            ++dst;
        }
    }
};
}
struct __declspec(novtable) ConfigPoolBase_1425e8a80 {
    virtual ~ConfigPoolBase_1425e8a80();
};
class ConfigurationEntryLong;
template <class EntryT, class ValT>
class ConfigurationEntryPool : public ConfigPoolBase_1425e8a80 {
public:
    virtual ~ConfigurationEntryPool();
    _impl::FixedPool<0x98, 50> pool;

    ConfigurationEntryPool();
};
}

template <>
bnet::ConfigurationEntryPool<bnet::ConfigurationEntryLong, long long>::ConfigurationEntryPool()
    : pool(*FUN_1425a7e60(&Allocator_1425e8a80(), &DAT_14257a1b0, &DAT_14257ab30))
{
}
}   // namespace f4m_1425e8a80

// @f4 0x1425e8b20
namespace f4m_1425e8b20 {
// src: PDB 1.10.155

extern "C" void* DAT_14257ab30;
extern "C" void* DAT_14257a1b0;

struct Allocator_1425e8b20 {
    uint8_t unk00[0x10];
    Allocator_1425e8b20() {}
};
Allocator_1425e8b20* FUN_1425a7e60(Allocator_1425e8b20* dst, void* a1, void* a2);
void FUN_1425a7e40(Allocator_1425e8b20* dst, const Allocator_1425e8b20* src);

namespace bnet {
namespace _impl {
struct __declspec(novtable) PoolBase_1425e8b20 {
    virtual ~PoolBase_1425e8b20();
};
template <int ElemSz, int Count>
class FixedPool : public PoolBase_1425e8b20 {
public:
    virtual ~FixedPool();
    Allocator_1425e8b20 alloc;
    uint8_t storage[ElemSz * Count];
    void* freePtrs[Count];
    uint32_t usedCount;
    uint32_t freeCount;

    __forceinline FixedPool(const Allocator_1425e8b20& a)
    {
        FUN_1425a7e40(&alloc, &a);
        usedCount = 0;
        freeCount = 0;
        void** dst = freePtrs;
        uint8_t* p = storage;
        for (size_t i = Count; i != 0; --i) {
            *dst = p;
            p += ElemSz;
            ++dst;
        }
    }
};
}
struct __declspec(novtable) ConfigPoolBase_1425e8b20 {
    virtual ~ConfigPoolBase_1425e8b20();
};
class ConfigurationEntryString;
template <class EntryT, class ValT>
class ConfigurationEntryPool : public ConfigPoolBase_1425e8b20 {
public:
    virtual ~ConfigurationEntryPool();
    _impl::FixedPool<0x1b0, 50> pool;

    ConfigurationEntryPool();
};
}

template <>
bnet::ConfigurationEntryPool<bnet::ConfigurationEntryString, const char*>::ConfigurationEntryPool()
    : pool(*FUN_1425a7e60(&Allocator_1425e8b20(), &DAT_14257a1b0, &DAT_14257ab30))
{
}
}   // namespace f4m_1425e8b20

// @f4 0x1425e8c30
namespace f4m_1425e8c30 {
extern "C" {
extern const unsigned char DAT_14304b938[];
void FUN_1425a7e40(void* allocator, void* source);
}

struct PoolAllocator {
    unsigned char storage[0x10];
};

struct PoolEntry {
    unsigned char storage[0x98];
};

struct FixedPool {
    const void* vftable;
    PoolAllocator allocator;
    PoolEntry entries[50];
    PoolEntry* freeList[50];
    PoolEntry* firstFree;

    FixedPool(PoolAllocator& source);
};

// bnet::_impl::FixedPool<152,50>::FixedPool<152,50>  // src: PDB 1.10.155
FixedPool::FixedPool(PoolAllocator& source)
{
    try {
        vftable = DAT_14304b938;
        FUN_1425a7e40(&allocator, &source);
        std::memset(&firstFree, 0, sizeof(firstFree));
        PoolEntry** link = freeList;
        PoolEntry* entry = entries;
        __int64 count = 50;
        do {
            *link = entry;
            ++entry;
            ++link;
        } while (--count != 0);
    } catch (...) {
        firstFree = nullptr;
        throw;
    }
}
}   // namespace f4m_1425e8c30

// @f4 0x1425e8ca0
namespace f4m_1425e8ca0 {
// src: PC_PDB_2019 0x1425e8ca0
struct FixedVectorBase
{
	void* volatile m_p0;
	void* volatile m_p1;
	void* m_p2;

	FixedVectorBase() : m_p0(0), m_p1(0), m_p2(0) {}
	~FixedVectorBase();
};

struct FixedVectorImpl2_1425e8ca0 : FixedVectorBase
{
	void* m_p3;
	unsigned char m_b0;

	FixedVectorImpl2_1425e8ca0();
};

void FUN_1425e9d50(void* apThis);

FixedVectorImpl2_1425e8ca0::FixedVectorImpl2_1425e8ca0()
{
	m_p3 = 0;
	m_b0 = 0;
	m_p1 = m_p0;
	FUN_1425e9d50(this);
}
}   // namespace f4m_1425e8ca0

// @f4 0x1425e8ce0
namespace f4m_1425e8ce0 {
// src: PC_PDB_2019 0x1425e8ce0
struct FixedVectorBase
{
	void* volatile m_p0;
	void* volatile m_p1;
	void* m_p2;

	FixedVectorBase() : m_p0(0), m_p1(0), m_p2(0) {}
	~FixedVectorBase();
};

struct FixedVectorImpl2_1425e8ce0 : FixedVectorBase
{
	void* m_p3;
	unsigned char m_b0;

	FixedVectorImpl2_1425e8ce0();
};

void FUN_1425e9d50(void* apThis);

FixedVectorImpl2_1425e8ce0::FixedVectorImpl2_1425e8ce0()
{
	m_p3 = 0;
	m_b0 = 0;
	m_p1 = m_p0;
	FUN_1425e9d50(this);
}
}   // namespace f4m_1425e8ce0

// @f4 0x1425e8d60
namespace f4m_1425e8d60 {
// The bnet library's allocation hook.
extern void* (*DAT_1465a34b8)(size_t aSize);

namespace FUN_1425ddfa0
{
// The platform lock a SharedMutex wraps; its constructor is out of line.
struct MutexState
{
    MutexState();

    uint8_t storage[0x28];
};
}

namespace bnet
{

class ConfigurationEntry;

namespace _impl
{

class RefCount
{
public:
    RefCount() { m_count = 1; }
    virtual ~RefCount();

    static void* operator new(size_t, void* apMemory) { return apMemory; }
    static void operator delete(void*, void*) {}

private:
    std::atomic<int32_t> m_count;
};

class SharedMutex : public RefCount
{
public:
    SharedMutex() {}
    virtual ~SharedMutex();

private:
    FUN_1425ddfa0::MutexState m_state;
};

// The observers registered with an observable; short lists live in the local buffer.
template <class Observer>
struct ObserverList
{
    ObserverList() : m_begin(0), m_end(0), m_heapEnd(0), m_count(0) {}
    ~ObserverList();

    Observer** m_begin;
    Observer** m_end;
    Observer** m_heapEnd;
    size_t m_count;
    Observer* m_local[10];
};

template <class Subject>
class OneToManyObservable
{
public:
    OneToManyObservable();
    virtual ~OneToManyObservable();

private:
    ObserverList<void> m_observers;
    SharedMutex* m_mutex;
};

// src: RTTI (class name from the vtable this constructor installs)
// Starts with no observers and a fresh lock for the observer list.
template <>
OneToManyObservable<ConfigurationEntry>::OneToManyObservable()
    : m_mutex(new (DAT_1465a34b8(sizeof(SharedMutex))) SharedMutex())
{
}

}
}
}   // namespace f4m_1425e8d60

// @f4 0x1425e8f00
namespace f4m_1425e8f00 {
// Default constructor of bnet's configuration store: five ConfigurationEntryPool members (their constructors are
// from the shared symbol map) after a loaded flag and four cleared fields.
// src: reasoned name (Configuration_1425e8f00)
namespace bnet {
class ConfigurationEntryInteger; class ConfigurationEntryLong; class ConfigurationEntryFloat;
class ConfigurationEntryBoolean; class ConfigurationEntryString;
template <class Entry, class Value> class ConfigurationEntryPool {
public:
    ConfigurationEntryPool();
    ~ConfigurationEntryPool();
    char data[0x1f68];
};
}
struct Configuration_1425e8f00 {
    bool loaded;
    __int64 a, b, c, d;
    char unset[0x140];
    bnet::ConfigurationEntryPool<bnet::ConfigurationEntryInteger, int> ints;
    bnet::ConfigurationEntryPool<bnet::ConfigurationEntryLong, __int64> longs;
    bnet::ConfigurationEntryPool<bnet::ConfigurationEntryFloat, float> floats;
    bnet::ConfigurationEntryPool<bnet::ConfigurationEntryBoolean, bool> bools;
    bnet::ConfigurationEntryPool<bnet::ConfigurationEntryString, const char*> strings;
    Configuration_1425e8f00();
};

Configuration_1425e8f00::Configuration_1425e8f00() : loaded(false), a(0), b(0), c(0), d(0)
{
}
}   // namespace f4m_1425e8f00

// @f4 0x1425e8f80
namespace f4m_1425e8f80 {
namespace bnet {

class ConfigurationEntryBase_FUN_1425e8d60
{
public:
    ConfigurationEntryBase_FUN_1425e8d60() throw();
    virtual ~ConfigurationEntryBase_FUN_1425e8d60();

    char pad08[0x78];
};

class ConfigurationEntry : public ConfigurationEntryBase_FUN_1425e8d60
{
public:
    ConfigurationEntry(uint64_t first, uint64_t second) throw();
    virtual ~ConfigurationEntry();

    uint64_t first;     // 0x80
    uint64_t second;    // 0x88
};

ConfigurationEntry::ConfigurationEntry(uint64_t first, uint64_t second) throw()
    : first(first), second(second)
{
}

}
}   // namespace f4m_1425e8f80

// @f4 0x1425e8fd0
namespace f4m_1425e8fd0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[120u];
    void* m80; // +0x80
    void* m88; // +0x88
    uint8_t m90; // +0x90
};

extern unsigned char DAT_14304b758[];
void FUN_1425e8d60(void*, void*, unsigned char, void*);

void* FUN_1425e8fd0(Object* apArg1, void* apArg2, unsigned char apArg3, void* apArg4)
{
    FUN_1425e8d60(apArg1, apArg2, apArg3, apArg4);
    apArg1->m80 = apArg2;
    apArg1->m88 = apArg4;
    apArg1->m0 = DAT_14304b758;
    apArg1->m90 = apArg3;
    return apArg1;
}
}   // namespace f4m_1425e8fd0
