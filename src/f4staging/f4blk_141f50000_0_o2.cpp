// src/f4staging/f4blk_141f50000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <new>
#include <emmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <xmmintrin.h>

// @f4 0x141f50020
namespace f4m_141f50020 {
// src: PC_PDB_2019 0x141f50020

struct hkRefObj_141f50020 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void destroy();
    union {
        struct {
            uint16_t refCount;
            uint16_t memSizeAndFlags;
        };
        long combined;
    };

    void addReference() const {
        if (memSizeAndFlags != 0) {
            for (;;) {
                long oldVal = combined;
                long newVal = (oldVal & 0xFFFF0000) | ((oldVal + 1) & 0xFFFF);
                if (_InterlockedCompareExchange(const_cast<long*>(&combined), newVal, oldVal) == oldVal) {
                    break;
                }
            }
        }
    }

    void removeReference() const {
        if (memSizeAndFlags != 0) {
            for (;;) {
                long oldVal = combined;
                long newVal = (oldVal & 0xFFFF0000) | ((oldVal - 1) & 0xFFFF);
                if (_InterlockedCompareExchange(const_cast<long*>(&combined), newVal, oldVal) == oldVal) {
                    if (static_cast<uint16_t>(newVal) == 0) {
                        const_cast<hkRefObj_141f50020*>(this)->destroy();
                    }
                    break;
                }
            }
        }
    }
};

struct hkRefPtr_141f50020 {
    const hkRefObj_141f50020* m_pntr;
    void operator=(const hkRefPtr_141f50020& other) {
        if (other.m_pntr) {
            other.m_pntr->addReference();
        }
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = other.m_pntr;
    }
};

void target_141f50020(hkRefPtr_141f50020* dst, const hkRefPtr_141f50020* src, int32_t num) {
    for (int32_t i = 0; i < num; ++i) {
        dst[i] = src[i];
    }
}
}   // namespace f4m_141f50020

// @f4 0x141f500e0
namespace f4m_141f500e0 {
// src: PC_PDB_2019 0x141f500e0

struct hkRefObj_141f500e0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void destroy();
    union {
        struct {
            uint16_t refCount;
            uint16_t memSizeAndFlags;
        };
        long combined;
    };

    void addReference() const {
        if (memSizeAndFlags != 0) {
            for (;;) {
                long oldVal = combined;
                long newVal = (oldVal & 0xFFFF0000) | ((oldVal + 1) & 0xFFFF);
                if (_InterlockedCompareExchange(const_cast<long*>(&combined), newVal, oldVal) == oldVal) {
                    break;
                }
            }
        }
    }

    void removeReference() const {
        if (memSizeAndFlags != 0) {
            for (;;) {
                long oldVal = combined;
                long newVal = (oldVal & 0xFFFF0000) | ((oldVal - 1) & 0xFFFF);
                if (_InterlockedCompareExchange(const_cast<long*>(&combined), newVal, oldVal) == oldVal) {
                    if (static_cast<uint16_t>(newVal) == 0) {
                        const_cast<hkRefObj_141f500e0*>(this)->destroy();
                    }
                    break;
                }
            }
        }
    }
};

struct hkRefPtr_141f500e0 {
    const hkRefObj_141f500e0* m_pntr;
    void operator=(const hkRefPtr_141f500e0& other) {
        if (other.m_pntr) {
            other.m_pntr->addReference();
        }
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = other.m_pntr;
    }
};

void target_141f500e0(hkRefPtr_141f500e0* dst, const hkRefPtr_141f500e0* src, int32_t num) {
    for (int32_t i = 0; i < num; ++i) {
        dst[i] = src[i];
    }
}
}   // namespace f4m_141f500e0

// @f4 0x141f50200
namespace f4m_141f50200 {
// src: PDB 1.10.155

struct hkTrait {
    template <bool B> struct TraitBool {};
};

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};



template <class T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    __forceinline int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    hkArrayBase<T>& copyFromArray_141f50200(hkMemoryAllocator& alloc, const hkArrayBase<T>& a, hkTrait::TraitBool<true>);
};

template <>
hkArrayBase<signed char>& hkArrayBase<signed char>::copyFromArray_141f50200(hkMemoryAllocator& alloc, const hkArrayBase<signed char>& a, hkTrait::TraitBool<true>) {
    int oldCap = getCapacity();
    if (oldCap < a.m_size) {
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            alloc.bufFree(m_data, oldCap * static_cast<int>(sizeof(signed char)));
        }
        int numBytes = a.m_size * static_cast<int>(sizeof(signed char));
        m_data = static_cast<signed char*>(alloc.bufAlloc(numBytes));
        m_capacityAndFlags = numBytes / static_cast<int>(sizeof(signed char));
    }
    int n = a.m_size;
    m_size = n;
    signed char* dst = m_data;
    const signed char* src = a.m_data;
    for (int i = 0; i < n; ++i) {
        dst[i] = src[i];
    }
    return *this;
}
}   // namespace f4m_141f50200

// @f4 0x141f502a0
namespace f4m_141f502a0 {
// src: PC_PDB_2019 0x141f502a0

struct hkMemoryAllocator_141f502a0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void* bufAlloc(int32_t& reqNumBytesInOut);
    virtual void blockFree(void* p, int32_t numBytes);
};

struct hkArrayBase_141f502a0 {
    void** m_data;
    int32_t m_size;
    uint32_t m_capacityAndFlags;
};

hkArrayBase_141f502a0* target_141f502a0(hkArrayBase_141f502a0* self, hkMemoryAllocator_141f502a0& alloc, const hkArrayBase_141f502a0& other) {
    uint32_t capFlags = self->m_capacityAndFlags;
    int32_t cap = static_cast<int32_t>(capFlags & 0x3FFFFFFFu);
    if (cap < other.m_size) {
        if (static_cast<int32_t>(capFlags) >= 0) {
            alloc.blockFree(self->m_data, cap * 8);
        }
        int32_t req = other.m_size * 8;
        self->m_data = static_cast<void**>(alloc.bufAlloc(req));
        self->m_capacityAndFlags = static_cast<uint32_t>(req / 8);
    }
    int32_t n = other.m_size;
    self->m_size = n;
    void** dst = self->m_data;
    void* const* src = other.m_data;
    for (int32_t i = 0; i < n; ++i) {
        dst[i] = src[i];
    }
    return self;
}
}   // namespace f4m_141f502a0

// @f4 0x141f50360
namespace f4m_141f50360 {
// src: PC_PDB_2019 0x141f50360

struct hkMemoryAllocator_141f50360 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void* bufAlloc(int32_t& reqNumBytesInOut);
    virtual void blockFree(void* p, int32_t numBytes);
};

struct hkArrayBase_141f50360 {
    void** m_data;
    int32_t m_size;
    uint32_t m_capacityAndFlags;
};

hkArrayBase_141f50360* target_141f50360(hkArrayBase_141f50360* self, hkMemoryAllocator_141f50360& alloc, const hkArrayBase_141f50360& other) {
    uint32_t capFlags = self->m_capacityAndFlags;
    int32_t cap = static_cast<int32_t>(capFlags & 0x3FFFFFFFu);
    if (cap < other.m_size) {
        if (static_cast<int32_t>(capFlags) >= 0) {
            alloc.blockFree(self->m_data, cap * 8);
        }
        int32_t req = other.m_size * 8;
        self->m_data = static_cast<void**>(alloc.bufAlloc(req));
        self->m_capacityAndFlags = static_cast<uint32_t>(req / 8);
    }
    int32_t n = other.m_size;
    self->m_size = n;
    void** dst = self->m_data;
    void* const* src = other.m_data;
    for (int32_t i = 0; i < n; ++i) {
        dst[i] = src[i];
    }
    return self;
}
}   // namespace f4m_141f50360

// @f4 0x141f50550
namespace f4m_141f50550 {
struct hkResult_141f50550 {
    int32_t m_enum;
};

struct hkReferencedObject_141f50550 {
    virtual void dtor() = 0;
    virtual void f08() = 0;
    virtual void f10() = 0;
    virtual void deleteThis() const = 0;
    union {
        long m_refCountAndSize;
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
    };
};

struct hkRefPtr_141f50550 {
    const hkReferencedObject_141f50550* m_pntr;

    __forceinline hkRefPtr_141f50550(const hkRefPtr_141f50550& rp) {
        const hkReferencedObject_141f50550* p = rp.m_pntr;
        if (p && p->m_memSizeAndFlags != 0) {
            long oldVal;
            long nextVal;
            do {
                oldVal = p->m_refCountAndSize;
                nextVal = oldVal ^ (((oldVal + 1) ^ oldVal) & 0xFFFF);
            } while (_InterlockedCompareExchange((long*)&p->m_refCountAndSize, nextVal, oldVal) != oldVal);
        }
        m_pntr = rp.m_pntr;
    }

    __forceinline ~hkRefPtr_141f50550() {
        const hkReferencedObject_141f50550* p = m_pntr;
        if (p && p->m_memSizeAndFlags != 0) {
            long oldVal;
            long nextVal;
            do {
                oldVal = p->m_refCountAndSize;
                nextVal = oldVal ^ (((oldVal - 1) ^ oldVal) & 0xFFFF);
            } while (_InterlockedCompareExchange((long*)&p->m_refCountAndSize, nextVal, oldVal) != oldVal);
            if ((int16_t)nextVal == 0) {
                p->deleteThis();
            }
        }
        m_pntr = 0;
    }

    __forceinline void operator=(const hkRefPtr_141f50550& rp) {
        const hkReferencedObject_141f50550* p = rp.m_pntr;
        if (p && p->m_memSizeAndFlags != 0) {
            long oldVal;
            long nextVal;
            do {
                oldVal = p->m_refCountAndSize;
                nextVal = oldVal ^ (((oldVal + 1) ^ oldVal) & 0xFFFF);
            } while (_InterlockedCompareExchange((long*)&p->m_refCountAndSize, nextVal, oldVal) != oldVal);
        }
        const hkReferencedObject_141f50550* old = m_pntr;
        if (old && old->m_memSizeAndFlags != 0) {
            long oldVal;
            long nextVal;
            do {
                oldVal = old->m_refCountAndSize;
                nextVal = oldVal ^ (((oldVal - 1) ^ oldVal) & 0xFFFF);
            } while (_InterlockedCompareExchange((long*)&old->m_refCountAndSize, nextVal, oldVal) != oldVal);
            if ((int16_t)nextVal == 0) {
                old->deleteThis();
            }
        }
        m_pntr = rp.m_pntr;
    }
};

struct hkMemoryAllocator_141f50550 {
    void* vtbl;
};

extern "C" void FUN_1414d7140(hkResult_141f50550* outRes, hkMemoryAllocator_141f50550& alloc, void* arr, int32_t numElem, int32_t sizeElem);

struct hkArrayBase_141f50550 {
    hkRefPtr_141f50550* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    hkArrayBase_141f50550& copyFromArray(hkMemoryAllocator_141f50550& alloc, const hkArrayBase_141f50550& other);
};

// src: PC_PDB_2019 0x141f50550
hkArrayBase_141f50550& hkArrayBase_141f50550::copyFromArray(hkMemoryAllocator_141f50550& alloc, const hkArrayBase_141f50550& other) {
    int32_t oldSize = m_size;
    int32_t newSize = other.m_size;
    int32_t minSize = (newSize > oldSize) ? oldSize : newSize;
    int32_t cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < newSize) {
        int32_t doubled = cap + cap;
        int32_t req = (newSize < doubled) ? doubled : newSize;
        hkResult_141f50550 res;
        FUN_1414d7140(&res, alloc, this, req, (int32_t)sizeof(hkRefPtr_141f50550));
    }
    hkRefPtr_141f50550* destroyBase = m_data + newSize;
    for (int32_t i = oldSize - newSize - 1; i >= 0; --i) {
        destroyBase[i].~hkRefPtr_141f50550();
    }
    const hkRefPtr_141f50550* srcAssign = other.m_data;
    hkRefPtr_141f50550* dstAssign = m_data;
    for (int32_t i = 0; i < minSize; ++i) {
        dstAssign[i] = srcAssign[i];
    }
    const hkRefPtr_141f50550* src = other.m_data + minSize;
    hkRefPtr_141f50550* dst = m_data + minSize;
    int32_t extra = newSize - minSize;
    for (int32_t i = 0; i < extra; ++i) {
        new (dst + i) hkRefPtr_141f50550(src[i]);
    }
    m_size = newSize;
    return *this;
}
}   // namespace f4m_141f50550

// @f4 0x141f50750
namespace f4m_141f50750 {
struct hkResult_141f50750 {
    int32_t m_enum;
};

struct hkReferencedObject_141f50750 {
    virtual void dtor() = 0;
    virtual void f08() = 0;
    virtual void f10() = 0;
    virtual void deleteThis() const = 0;
    union {
        long m_refCountAndSize;
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
    };
};

struct hkRefPtr_141f50750 {
    const hkReferencedObject_141f50750* m_pntr;

    __forceinline hkRefPtr_141f50750(const hkRefPtr_141f50750& rp) {
        const hkReferencedObject_141f50750* p = rp.m_pntr;
        if (p && p->m_memSizeAndFlags != 0) {
            long oldVal;
            long nextVal;
            do {
                oldVal = p->m_refCountAndSize;
                nextVal = oldVal ^ (((oldVal + 1) ^ oldVal) & 0xFFFF);
            } while (_InterlockedCompareExchange((long*)&p->m_refCountAndSize, nextVal, oldVal) != oldVal);
        }
        m_pntr = rp.m_pntr;
    }

    __forceinline ~hkRefPtr_141f50750() {
        const hkReferencedObject_141f50750* p = m_pntr;
        if (p && p->m_memSizeAndFlags != 0) {
            long oldVal;
            long nextVal;
            do {
                oldVal = p->m_refCountAndSize;
                nextVal = oldVal ^ (((oldVal - 1) ^ oldVal) & 0xFFFF);
            } while (_InterlockedCompareExchange((long*)&p->m_refCountAndSize, nextVal, oldVal) != oldVal);
            if ((int16_t)nextVal == 0) {
                p->deleteThis();
            }
        }
        m_pntr = 0;
    }

    __forceinline void operator=(const hkRefPtr_141f50750& rp) {
        const hkReferencedObject_141f50750* p = rp.m_pntr;
        if (p && p->m_memSizeAndFlags != 0) {
            long oldVal;
            long nextVal;
            do {
                oldVal = p->m_refCountAndSize;
                nextVal = oldVal ^ (((oldVal + 1) ^ oldVal) & 0xFFFF);
            } while (_InterlockedCompareExchange((long*)&p->m_refCountAndSize, nextVal, oldVal) != oldVal);
        }
        const hkReferencedObject_141f50750* old = m_pntr;
        if (old && old->m_memSizeAndFlags != 0) {
            long oldVal;
            long nextVal;
            do {
                oldVal = old->m_refCountAndSize;
                nextVal = oldVal ^ (((oldVal - 1) ^ oldVal) & 0xFFFF);
            } while (_InterlockedCompareExchange((long*)&old->m_refCountAndSize, nextVal, oldVal) != oldVal);
            if ((int16_t)nextVal == 0) {
                old->deleteThis();
            }
        }
        m_pntr = rp.m_pntr;
    }
};

struct hkMemoryAllocator_141f50750 {
    void* vtbl;
};

extern "C" void FUN_1414d7140(hkResult_141f50750* outRes, hkMemoryAllocator_141f50750& alloc, void* arr, int32_t numElem, int32_t sizeElem);

struct hkArrayBase_141f50750 {
    hkRefPtr_141f50750* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    hkArrayBase_141f50750& copyFromArray(hkMemoryAllocator_141f50750& alloc, const hkArrayBase_141f50750& other);
};

// src: PC_PDB_2019 0x141f50750
hkArrayBase_141f50750& hkArrayBase_141f50750::copyFromArray(hkMemoryAllocator_141f50750& alloc, const hkArrayBase_141f50750& other) {
    int32_t oldSize = m_size;
    int32_t newSize = other.m_size;
    int32_t minSize = (newSize > oldSize) ? oldSize : newSize;
    int32_t cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < newSize) {
        int32_t doubled = cap + cap;
        int32_t req = (newSize < doubled) ? doubled : newSize;
        hkResult_141f50750 res;
        FUN_1414d7140(&res, alloc, this, req, (int32_t)sizeof(hkRefPtr_141f50750));
    }
    hkRefPtr_141f50750* destroyBase = m_data + newSize;
    for (int32_t i = oldSize - newSize - 1; i >= 0; --i) {
        destroyBase[i].~hkRefPtr_141f50750();
    }
    const hkRefPtr_141f50750* srcAssign = other.m_data;
    hkRefPtr_141f50750* dstAssign = m_data;
    for (int32_t i = 0; i < minSize; ++i) {
        dstAssign[i] = srcAssign[i];
    }
    const hkRefPtr_141f50750* src = other.m_data + minSize;
    hkRefPtr_141f50750* dst = m_data + minSize;
    int32_t extra = newSize - minSize;
    for (int32_t i = 0; i < extra; ++i) {
        new (dst + i) hkRefPtr_141f50750(src[i]);
    }
    m_size = newSize;
    return *this;
}
}   // namespace f4m_141f50750

// @f4 0x141f50950
namespace f4m_141f50950 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator DAT_14382a4c8;
extern hkMemoryAllocator DAT_14382a4d0;   // hkContainerHeapAllocator::s_alloc
class hkBool { public: char m_bool; };
namespace hkTrait { template <bool B> struct TraitBool {}; }
template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    int getSize() const { return m_size; }
    static void copy(T* dst, const T* src, int n) {
        for (int i = 0; i < n; ++i)
            dst[i] = src[i];
    }
protected:
    hkArrayBase<T>& copyFromArray(hkMemoryAllocator& alloc, const hkArrayBase<T>& a, hkTrait::TraitBool<true>);
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: PC_PDB_2019 0x141f50950
template <>
hkArrayBase<hkBool>& hkArrayBase<hkBool>::copyFromArray(hkMemoryAllocator& alloc, const hkArrayBase<hkBool>& a, hkTrait::TraitBool<true>) {
    if (getCapacity() < a.getSize()) {
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
            alloc.bufFree(m_data, getCapacity() * sizeof(hkBool));
        int n = a.getSize() * sizeof(hkBool);
        m_data = static_cast<hkBool*>(alloc.bufAlloc(n));
        m_capacityAndFlags = n / sizeof(hkBool);
    }
    m_size = a.getSize();
    copy(m_data, a.m_data, m_size);
    return *this;
}
}   // namespace f4m_141f50950

// @f4 0x141f509f0
namespace f4m_141f509f0 {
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

// src: PC_PDB_2019 0x141f509f0
template <>
hkArrayBase<bool>& hkArrayBase<bool>::copyFromArray(hkMemoryAllocator& alloc, const hkArrayBase& a, hkTrait::TraitBool<true>)
{
    if (getCapacity() < a.m_size)
    {
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
            alloc._bufFree<bool>(m_data, getCapacity());
        int n = a.m_size;
        m_data = alloc._bufAlloc<bool>(n);
        m_capacityAndFlags = n;
    }
    m_size = a.m_size;
    hkArrayUtil::copy<bool>(m_data, a.m_data, m_size);
    return *this;
}
}   // namespace f4m_141f509f0

// @f4 0x141f50b40
namespace f4m_141f50b40 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x48];
    unsigned char m50; // +0x50
    uint8_t pad51[0xf];
    __m128 m60; // +0x60
    int m70; // +0x70
    uint8_t pad74[0xc];
    __m128 m80; // +0x80
    int m90; // +0x90
};


extern __m128 DAT_143828470;
extern unsigned char DAT_142ea3198[];
void FUN_1418bb520(void*, int);

void* FUN_141f50b40(Object* apArg1)
{
    FUN_1418bb520(apArg1, 0x67);
    apArg1->m50 = 1;
    apArg1->m0 = DAT_142ea3198;
    apArg1->m60 = DAT_143828470;
    (&apArg1->m70)[0] = 0x411ccccd;
    apArg1->m80 = DAT_143828470;
    (&apArg1->m90)[0] = 0;
    return apArg1;
}
}   // namespace f4m_141f50b40

// @f4 0x141f50ba0
namespace f4m_141f50ba0 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

class hkbContext;

class hkbGravityModifier
{
public:
    virtual void activate(const hkbContext& context);

    uint8_t unknown008[0x58];
    __m128 unknown060;
    uint8_t unknown070[0x10];
    __m128 unknown080;
    uint32_t unknown090;
};

void FUN_141f50ba0(hkbGravityModifier* object, const hkbContext& context)
{
    __m128 value = object->unknown060;
    object->unknown090 = 0;
    object->unknown080 = value;
}
}   // namespace f4m_141f50ba0

// @f4 0x141f50bc0
namespace f4m_141f50bc0 {
struct Object_141f50bc0
{
    uint8_t unk00[0x90];   
    float value;           
};

void FUN_141f50bc0(Object_141f50bc0* object, float unused, float delta)
{
    object->value += delta;
}
}   // namespace f4m_141f50bc0

// @f4 0x141f50be0
namespace f4m_141f50be0 {
// src: PC_PDB_2019 0x141f50be0
// hkbGravityModifier::modify

class hkbContext
{
public:
	const hkVector4f& getWorldUpWS() const;
};

class hkbGeneratorOutput
{
public:
	struct TrackHeader
	{
		int16_t m_capacity;
		int16_t m_numData;
		int16_t m_dataOffset;
		int16_t m_elementSizeBytes;
		float m_onFraction;
		int8_t m_flags;
		int8_t m_type;
	};

	struct TrackMasterHeader
	{
		int32_t m_numBytes;
		int32_t m_numTracks;
		int8_t m_unused[8];
	};

	struct Tracks
	{
		TrackMasterHeader m_masterHeader;
		TrackHeader m_trackHeaders[1];
	};

	struct WorldFromModel
	{
		hkVector4f m_translation;
		hkQuaternionf m_rotation;
	};

	WorldFromModel& accessWorldFromModel()
	{
		return *reinterpret_cast<WorldFromModel*>(reinterpret_cast<char*>(m_tracks) + m_tracks->m_trackHeaders[0].m_dataOffset);
	}

	Tracks* m_tracks;
	bool m_deleteTracks;
};

class hkbModifier
{
public:
	virtual ~hkbModifier();

	void* m_memSizeAndFlags;
	void* m_variableBindingSet;
	void* m_cachedBindables[3];
	void* m_name;
	void* m_userData;
	void* m_id;
	void* m_enable;
	void* m_padModifier;
	void* m_reserved;
};

class hkbGravityModifier : public hkbModifier
{
public:
	virtual void modify(const hkbContext& context, hkbGeneratorOutput& inOut);

	hkVector4f m_initialVelocityInMS;
	float m_gravityConstant;
	hkVector4f m_currentVelocityInMS;
	float m_secondsElapsed;
};

void hkbGravityModifier::modify(const hkbContext& context, hkbGeneratorOutput& inOut)
{
	if (!(m_secondsElapsed <= 0.0f))
	{
		const hkVector4f& up = context.getWorldUpWS();

		const hkSimdFloat32 scale = -(m_gravityConstant * m_secondsElapsed);
		hkVector4f velocityDueToGravityInWS;
		velocityDueToGravityInWS.setMul(scale, up);

		hkVector4f velocityDueToGravity;
		velocityDueToGravity.setRotatedInverseDir(inOut.accessWorldFromModel().m_rotation, velocityDueToGravityInWS);
		m_currentVelocityInMS.add(velocityDueToGravity);

		hkVector4f currentVelocityInWS;
		currentVelocityInWS.setRotatedDir(inOut.accessWorldFromModel().m_rotation, m_currentVelocityInMS);

		hkSimdFloat32 elapsed;
		elapsed.setFromFloat(m_secondsElapsed);
		inOut.accessWorldFromModel().m_translation.addMul(elapsed, currentVelocityInWS);

		m_secondsElapsed = 0.0f;
	}
}
}   // namespace f4m_141f50be0

// @f4 0x141f50cc0
namespace f4m_141f50cc0 {
// src: PC_PDB_2019 141f50cc0 hkbGravityModifier::hkbGravityModifier
class hkFinishLoadedObjectFlag { public: int m_finishing; };
class hkbNode {
public:
  virtual ~hkbNode();
  char pad[0x3b];
  char m_flagByte; // 0x43
  char pad2[0xc];
  hkbNode(hkFinishLoadedObjectFlag f);
};
class hkbModifier : public hkbNode {
public:
  virtual ~hkbModifier();
  char m_enable; // 0x50
  hkbModifier(hkFinishLoadedObjectFlag f) : hkbNode(f) { }
};
class hkbGravityModifier : public hkbModifier {
public:
  virtual ~hkbGravityModifier();
  hkbGravityModifier(hkFinishLoadedObjectFlag f);
};
hkbGravityModifier::hkbGravityModifier(hkFinishLoadedObjectFlag f)
  : hkbModifier(f)
{
  if (f.m_finishing) m_flagByte = 0x67;
}
}   // namespace f4m_141f50cc0

// @f4 0x141f50d00
namespace f4m_141f50d00 {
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

void FUN_141f50d00(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141f50d00

// @f4 0x141f50d50
namespace f4m_141f50d50 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_14171ccb0(void* self);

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

hkObj* target_141f50d50(hkObj* self, uint32_t flags) {
    FUN_14171ccb0(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0xa0 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141f50d50

// @f4 0x141f50db0
namespace f4m_141f50db0 {
class hkbBlendingTransitionEffectInternalState : public hkReferencedObject
{
public:
    hkbBlendingTransitionEffectInternalState() {}
    virtual ~hkbBlendingTransitionEffectInternalState() {}

    hkVector4f m_fromPos;
    hkQuaternionf m_fromRot;
    hkVector4f m_toPos;
    hkQuaternionf m_toRot;
    hkVector4f m_lastPos;
    hkQuaternionf m_lastRot;
    hkArray<hkQsTransformf, hkContainerHeapAllocator> m_characterPoseAtBeginningOfTransition;
    float m_timeRemaining;
    float m_timeInTransition;
    signed char m_toGeneratorSelfTranstitionMode;
    hkBool m_initializeCharacterPose;
    hkBool m_alignThisFrame;
    hkBool m_alignmentFinished;
    uint32_t m_pad8c;
};

class hkbBlendingTransitionEffect
{
public:
    virtual hkReferencedObject* createInternalState();
};

// src: PC_PDB_2019 0x141f50db0
hkReferencedObject* hkbBlendingTransitionEffect::createInternalState()
{
    return new hkbBlendingTransitionEffectInternalState();
}
}   // namespace f4m_141f50db0

// @f4 0x141f50e10
namespace f4m_141f50e10 {
// Havok types; include/ does not define them.  // src: PDB 1.10.155
struct hkQsTransformf
{
    __m128 m_translation;
    __m128 m_rotation;
    __m128 m_scale;
};

struct hkReferencedObject
{
    void* m_vtable;
    unsigned int m_memSizeAndRefCount;
};

struct AllocatorVtable
{
    void* m_reserved0;
    void* m_reserved1;
    void* m_reserved2;
    void* (*bufAlloc)(void* allocator, int* sizeInOut);
    void (*bufFree)(void* allocator, void* address, int sizeInBytes);
};

struct hkContainerHeapAllocator
{
    AllocatorVtable* m_vtable;
};

extern "C" hkContainerHeapAllocator DAT_14382a4d0;

struct hkbBlendingTransitionEffect
{
    char m_base[0xc0];
    __m128 m_vectors[6];
    hkQsTransformf* m_characterPoseAtBeginningOfTransition;
    int m_poseSize;
    int m_poseCapacityAndFlags;
    float m_timeRemaining;
    float m_timeInTransition;
    char m_toGeneratorSelfTranstitionMode;
    char m_initializeCharacterPose;
    char m_alignThisFrame;
    char m_alignmentFinished;
};

struct hkbBlendingTransitionEffectInternalState : hkReferencedObject
{
    __m128 m_vectors[6];
    hkQsTransformf* m_characterPoseAtBeginningOfTransition;
    int m_poseSize;
    int m_poseCapacityAndFlags;
    float m_timeRemaining;
    float m_timeInTransition;
    char m_toGeneratorSelfTranstitionMode;
    char m_initializeCharacterPose;
    char m_alignThisFrame;
    char m_alignmentFinished;
};

// hkbBlendingTransitionEffect::getInternalState  // src: PC_PDB_2019 0x141f50e10
void FUN_141f50e10(hkbBlendingTransitionEffect* thisPtr,
                   hkReferencedObject& internalStateOut)
{
    hkbBlendingTransitionEffectInternalState& out =
        static_cast<hkbBlendingTransitionEffectInternalState&>(internalStateOut);

    for (int i = 0; i < 6; ++i)
        out.m_vectors[i] = thisPtr->m_vectors[i];

    int capacityAndFlags = out.m_poseCapacityAndFlags;
    int capacity = capacityAndFlags & 0x3fffffff;
    if (capacity < thisPtr->m_poseSize)
    {
        if (capacityAndFlags >= 0)
            DAT_14382a4d0.m_vtable->bufFree(&DAT_14382a4d0,
                                             out.m_characterPoseAtBeginningOfTransition,
                                             capacity * 48);
        int byteSize = thisPtr->m_poseSize * 48;
        out.m_characterPoseAtBeginningOfTransition =
            (hkQsTransformf*)DAT_14382a4d0.m_vtable->bufAlloc(&DAT_14382a4d0, &byteSize);
        out.m_poseCapacityAndFlags = byteSize / 48;
    }

    int count = thisPtr->m_poseSize;
    out.m_poseSize = count;
    hkQsTransformf* destination = out.m_characterPoseAtBeginningOfTransition;
    hkQsTransformf* source = thisPtr->m_characterPoseAtBeginningOfTransition;
    __int64 remaining = count;
    __int64 index = 0;
    if (count > 0)
    {
        do
        {
            destination[index].m_translation = source[index].m_translation;
            destination[index].m_rotation = source[index].m_rotation;
            destination[index].m_scale = source[index].m_scale;
            ++index;
        }
        while (--remaining);
    }

    out.m_timeRemaining = thisPtr->m_timeRemaining;
    out.m_timeInTransition = thisPtr->m_timeInTransition;
    out.m_toGeneratorSelfTranstitionMode = thisPtr->m_toGeneratorSelfTranstitionMode;
    out.m_initializeCharacterPose = thisPtr->m_initializeCharacterPose;
    out.m_alignThisFrame = thisPtr->m_alignThisFrame;
    out.m_alignmentFinished = thisPtr->m_alignmentFinished;
}
}   // namespace f4m_141f50e10

// @f4 0x141f50f90
namespace f4m_141f50f90 {
struct hkbBlendingTransitionEffectInternalState {
  char m_head[0x10];
  hkVector4f m_fromPos;
  hkQuaternionf m_fromRot;
  hkVector4f m_toPos;
  hkQuaternionf m_toRot;
  hkVector4f m_lastPos;
  hkQuaternionf m_lastRot;
  hkArray<hkQsTransformf> m_characterPoseAtBeginningOfTransition;
  float m_timeRemaining;
  float m_timeInTransition;
  hkBool m_applySelfTransition;
  hkBool m_initializeCharacterPose;
  hkBool m_alignThisFrame;
  hkBool m_alignmentFinished;
};

class hkbBlendingTransitionEffect {
public:
  void setInternalState(const hkbBlendingTransitionEffectInternalState &state);
  char m_pad[0xc0];
  hkVector4f m_fromPos;
  hkQuaternionf m_fromRot;
  hkVector4f m_toPos;
  hkQuaternionf m_toRot;
  hkVector4f m_lastPos;
  hkQuaternionf m_lastRot;
  hkArray<hkQsTransformf> m_characterPoseAtBeginningOfTransition;
  float m_timeRemaining;
  float m_timeInTransition;
  hkBool m_applySelfTransition;
  hkBool m_initializeCharacterPose;
  hkBool m_alignThisFrame;
  hkBool m_alignmentFinished;
};

// src: PC_PDB_2019 0x141f50f90
void hkbBlendingTransitionEffect::setInternalState(
    const hkbBlendingTransitionEffectInternalState &state) {
  m_fromPos = state.m_fromPos;
  m_fromRot = state.m_fromRot;
  m_toPos = state.m_toPos;
  m_toRot = state.m_toRot;
  m_lastPos = state.m_lastPos;
  m_lastRot = state.m_lastRot;
  m_characterPoseAtBeginningOfTransition = state.m_characterPoseAtBeginningOfTransition;
  m_timeRemaining = state.m_timeRemaining;
  m_timeInTransition = state.m_timeInTransition;
  m_applySelfTransition = state.m_applySelfTransition;
  m_initializeCharacterPose = state.m_initializeCharacterPose;
  m_alignThisFrame = state.m_alignThisFrame;
  m_alignmentFinished = state.m_alignmentFinished;
}
}   // namespace f4m_141f50f90
