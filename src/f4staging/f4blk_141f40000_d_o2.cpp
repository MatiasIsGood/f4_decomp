// src/f4staging/f4blk_141f40000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <intrin.h>
#include <cstdint>
#include "hkPlanarPrelude.h"

// @f4 0x141f4d090
namespace f4m_141f4d090 {
struct hkMemoryAllocator_141f4d090 {
    virtual void f00();
    virtual void f08();
    virtual void f10();
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern "C" {
    extern char DAT_14382a4d0[];
}

struct hkArray_141f4d090 {
    void** m_data;
    int m_size;
    int m_capacityAndFlags;

    hkArray_141f4d090& operator=(const hkArray_141f4d090& a);
};

// src: PC_PDB_2019 0x141f4d090
hkArray_141f4d090& hkArray_141f4d090::operator=(const hkArray_141f4d090& a) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < a.m_size) {
        if (m_capacityAndFlags >= 0) {
            ((hkMemoryAllocator_141f4d090*)DAT_14382a4d0)->bufFree(m_data, cap * (int)sizeof(void*));
        }
        int req = a.m_size * (int)sizeof(void*);
        m_data = (void**)((hkMemoryAllocator_141f4d090*)DAT_14382a4d0)->bufAlloc(req);
        m_capacityAndFlags = req / (int)sizeof(void*);
    }
    int n = a.m_size;
    m_size = n;
    void** dst = m_data;
    void** src = a.m_data;
    for (int i = 0; i < n; ++i) {
        dst[i] = src[i];
    }
    return *this;
}
}   // namespace f4m_141f4d090

// @f4 0x141f4d140
namespace f4m_141f4d140 {
struct hkMemoryAllocator_141f4d140 {
    virtual void f00();
    virtual void f08();
    virtual void f10();
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern "C" {
    extern char DAT_14382a4d0[];
}

struct hkArray_141f4d140 {
    void** m_data;
    int m_size;
    int m_capacityAndFlags;

    hkArray_141f4d140& operator=(const hkArray_141f4d140& a);
};

// src: PC_PDB_2019 0x141f4d140
hkArray_141f4d140& hkArray_141f4d140::operator=(const hkArray_141f4d140& a) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < a.m_size) {
        if (m_capacityAndFlags >= 0) {
            ((hkMemoryAllocator_141f4d140*)DAT_14382a4d0)->bufFree(m_data, cap * (int)sizeof(void*));
        }
        int req = a.m_size * (int)sizeof(void*);
        m_data = (void**)((hkMemoryAllocator_141f4d140*)DAT_14382a4d0)->bufAlloc(req);
        m_capacityAndFlags = req / (int)sizeof(void*);
    }
    int n = a.m_size;
    m_size = n;
    void** dst = m_data;
    void** src = a.m_data;
    for (int i = 0; i < n; ++i) {
        dst[i] = src[i];
    }
    return *this;
}
}   // namespace f4m_141f4d140

// @f4 0x141f4d330
namespace f4m_141f4d330 {
class hkMemoryAllocator;
extern "C" hkMemoryAllocator DAT_14382a4d0;

struct hkResult {
    enum Result {
        HK_SUCCESS = 0,
        HK_FAILURE = 1
    };
    Result m_enum;
    hkResult() {}
    hkResult(Result r) : m_enum(r) {}
};

struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElems, int sizeElem);

    template <typename T>
    static __forceinline void constructWithArray(T* t, int n, const T* tcopy) {
        for (int i = 0; i < n; ++i) {
            ::new (static_cast<void*>(t + i)) T(tcopy[i]);
        }
    }

    template <typename T>
    static __forceinline void destruct(T* t, int n) {
        for (int i = n - 1; i >= 0; --i) {
            static_cast<T*>(t)[i].~T();
        }
    }
};

class hkBaseObject {
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject {
public:
    virtual ~hkReferencedObject() {}
    virtual const void* getClassType() const { return 0; }
    virtual void calcContentStatistics() const {}
    virtual void deleteThisReferencedObject() const {}

    union {
        struct {
            mutable uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        mutable volatile uint32_t m_memSizeAndRefCount;
    };

    void addReference() const {
        if (m_memSizeAndFlags == 0) return;
        uint32_t oldVal, newVal;
        do {
            oldVal = m_memSizeAndRefCount;
            newVal = (oldVal & 0xffff0000) | ((oldVal + 1) & 0xffff);
        } while ((uint32_t)_InterlockedCompareExchange((long*)&m_memSizeAndRefCount, (long)newVal, (long)oldVal) != oldVal);
    }

    void removeReference() const {
        if (m_memSizeAndFlags == 0) return;
        uint32_t oldVal, newVal;
        do {
            oldVal = m_memSizeAndRefCount;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while ((uint32_t)_InterlockedCompareExchange((long*)&m_memSizeAndRefCount, (long)newVal, (long)oldVal) != oldVal);
        if ((newVal & 0xffff) == 0) {
            deleteThisReferencedObject();
        }
    }
};

class hkbCustomIdSelector : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;

    __forceinline hkRefPtr() : m_pntr(0) {}
    __forceinline hkRefPtr(T* ptr) : m_pntr(ptr) {
        if (m_pntr) m_pntr->addReference();
    }
    __forceinline hkRefPtr(const hkRefPtr& other) {
        if (other.m_pntr) {
            other.m_pntr->addReference();
        }
        m_pntr = other.m_pntr;
    }
    __forceinline ~hkRefPtr() {
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = 0;
    }

    __forceinline hkRefPtr& operator=(const hkRefPtr& other) {
        if (other.m_pntr) {
            other.m_pntr->addReference();
        }
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = other.m_pntr;
        return *this;
    }

    T* get() const { return m_pntr; }
    operator T*() const { return m_pntr; }
    T* operator->() const { return m_pntr; }
    T& operator*() const { return *m_pntr; }
};

struct hkContainerHeapAllocator {};

template <typename T>
class hkArrayBase {
public:
    enum {
        CAPACITY_MASK = 0x3fffffff
    };

    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    int getSize() const { return m_size; }
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    __forceinline hkResult _reserve(hkMemoryAllocator& alloc, int n) {
        const int capacity = getCapacity();
        if (capacity < n) {
            int newCapacity = 2 * capacity;
            int newSize = n < newCapacity ? newCapacity : n;
            return hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
        return hkResult(hkResult::HK_SUCCESS);
    }

    static __forceinline void copy(T* dst, const T* src, int n) {
        for (int i = 0; i < n; ++i) {
            dst[i] = src[i];
        }
    }

    __forceinline hkArrayBase& copyFromArray(hkMemoryAllocator& allocator, const hkArrayBase& src) {
        const int oldSize = m_size;
        const int newSize = src.getSize();
        const int copiedSize = newSize > oldSize ? oldSize : newSize;

        _reserve(allocator, newSize);
        hkArrayUtil::destruct(m_data + newSize, oldSize - newSize);
        copy(m_data, src.m_data, copiedSize);
        hkArrayUtil::constructWithArray(m_data + copiedSize, newSize - copiedSize, src.m_data + copiedSize);
        m_size = newSize;
        return *this;
    }
};

template <typename T, typename Allocator = hkContainerHeapAllocator>
class hkArray : public hkArrayBase<T> {
public:
    hkArray& operator=(const hkArray& a);
};

// src: PC_PDB_2019 0x141f4d330
template <>
hkArray<hkRefPtr<hkbCustomIdSelector>, hkContainerHeapAllocator>&
hkArray<hkRefPtr<hkbCustomIdSelector>, hkContainerHeapAllocator>::operator=(
    const hkArray<hkRefPtr<hkbCustomIdSelector>, hkContainerHeapAllocator>& a)
{
    this->copyFromArray(DAT_14382a4d0, a);
    return *this;
}
}   // namespace f4m_141f4d330

// @f4 0x141f4d540
namespace f4m_141f4d540 {
// Array copy-assignment for a vector of counted references.  // src: PC_PDB_2019 0x141f4d540
// src: Havok Content Tools 2012.1.0

typedef volatile long LockedLong;

struct hkResult {
    int m_enum;
    hkResult() : m_enum(0) {}
    hkResult(const hkResult& other) : m_enum(other.m_enum) {}
};

class hkMemoryAllocator {
public:
    unsigned char m_reserved[8];
};

struct hkContainerHeapAllocator {
    unsigned char m_reserved[1];
};

extern "C" hkMemoryAllocator DAT_14382a4d0;

struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& allocator, void* array, int numElements, int itemSize);
};

union hkRefCountBits {
    uint32_t m_raw;
    struct {
        uint16_t m_lo;
        uint16_t m_hi;
    } m_words;
    struct {
        unsigned m_count : 16;
        unsigned m_flags : 16;
    } m_bits;
};

class hkbModifier {
public:
    virtual void slot0() = 0;
    virtual void slot1() = 0;
    virtual void slot2() = 0;
    virtual void releaseObject() = 0;
    hkRefCountBits m_refCount;
};

inline void addRefInline(hkbModifier* obj)
{
    if (obj == nullptr || obj->m_refCount.m_words.m_hi == 0)
        return;
    for (;;) {
        const uint32_t oldValue = obj->m_refCount.m_raw;
        hkRefCountBits next;
        next.m_raw = oldValue;
        ++next.m_bits.m_count;
        const uint32_t newValue = next.m_raw;
        if ((uint32_t)_InterlockedCompareExchange(
                (LockedLong*)&obj->m_refCount.m_raw, (long)newValue, (long)oldValue) == oldValue)
            return;
    }
}

inline void removeRefInline(hkbModifier* obj)
{
    if (obj == nullptr || obj->m_refCount.m_words.m_hi == 0)
        return;
    uint32_t newValue;
    for (;;) {
        const uint32_t oldValue = obj->m_refCount.m_raw;
        hkRefCountBits next;
        next.m_raw = oldValue;
        --next.m_bits.m_count;
        newValue = next.m_raw;
        if ((uint32_t)_InterlockedCompareExchange(
                (LockedLong*)&obj->m_refCount.m_raw, (long)newValue, (long)oldValue) == oldValue)
            break;
    }
    if ((uint16_t)newValue == 0)
        obj->releaseObject();
}

template <class T>
class hkRefPtr {
public:
    T* m_ptr;
    hkRefPtr& operator=(const hkRefPtr& other);
};

template <class T>
inline hkRefPtr<T>& hkRefPtr<T>::operator=(const hkRefPtr& other)
{
    hkbModifier* const newObj = other.m_ptr;
    if (newObj != nullptr && newObj->m_refCount.m_words.m_hi != 0) {
        for (;;) {
            const uint32_t oldValue = newObj->m_refCount.m_raw;
            hkRefCountBits next;
            next.m_raw = oldValue;
            ++next.m_bits.m_count;
            const uint32_t newValue = next.m_raw;
            if ((uint32_t)_InterlockedCompareExchange(
                    (LockedLong*)&newObj->m_refCount.m_raw, (long)newValue, (long)oldValue) == oldValue)
                break;
        }
    }
    hkbModifier* const oldObj = m_ptr;
    if (oldObj != nullptr && oldObj->m_refCount.m_words.m_hi != 0) {
        uint32_t newValue;
        for (;;) {
            const uint32_t oldValue = oldObj->m_refCount.m_raw;
            hkRefCountBits next;
            next.m_raw = oldValue;
            --next.m_bits.m_count;
            newValue = next.m_raw;
            if ((uint32_t)_InterlockedCompareExchange(
                    (LockedLong*)&oldObj->m_refCount.m_raw, (long)newValue, (long)oldValue) == oldValue)
                break;
        }
        if ((uint16_t)newValue == 0)
            oldObj->releaseObject();
    }
    m_ptr = other.m_ptr;
    return *this;
}

template <class T, class A>
class hkArray {
public:
    T* m_data;
    int m_size;
    int m_capacity;
    hkArray& operator=(const hkArray& a);
};

hkArray<hkRefPtr<hkbModifier>, hkContainerHeapAllocator>&
hkArray<hkRefPtr<hkbModifier>, hkContainerHeapAllocator>::operator=(const hkArray& a)
{
    const int srcSize = a.m_size;
    const int oldSize = m_size;
    const int common = srcSize > oldSize ? oldSize : srcSize;
    int capacity = m_capacity & 0x3fffffff;
    if (capacity < srcSize) {
        int requested = srcSize;
        if (requested < capacity + capacity)
            requested = capacity + capacity;
        hkArrayUtil::_reserve(DAT_14382a4d0, this, requested, (int)sizeof(T));
    }

    hkRefPtr<hkbModifier>* const base = m_data + srcSize;
    const int toDestroy = oldSize - srcSize;
    for (int k = toDestroy - 1; k >= 0; --k) {
        hkRefPtr<hkbModifier>* const slot = &base[k];
        removeRefInline(slot->m_ptr);
        slot->m_ptr = nullptr;
    }

    const hkRefPtr<hkbModifier>* const src = a.m_data;
    hkRefPtr<hkbModifier>* const dst = m_data;
    for (int i = 0; i < common; ++i)
        dst[i] = src[i];

    const hkRefPtr<hkbModifier>* const newSrc = a.m_data + common;
    hkRefPtr<hkbModifier>* const newDst = m_data + common;
    const int extra = srcSize - common;
    for (int i = 0; i < extra; ++i) {
        hkRefPtr<hkbModifier>* const target = newDst + i;
        if (target == nullptr)
            continue;
        hkbModifier* const newObj = newSrc[i].m_ptr;
        if (newObj != nullptr && newObj->m_refCount.m_words.m_hi != 0)
            addRefInline(newObj);
        target->m_ptr = newSrc[i].m_ptr;
    }

    m_size = srcSize;
    return *this;
}
}   // namespace f4m_141f4d540

// @f4 0x141f4d750
namespace f4m_141f4d750 {
// src: placeholder name FUN_141f4d750 (the real member is an hkArray<char> assignment; shape from local disassembly)
struct hkMemoryAllocatorStub {
    virtual void v0(); virtual void v1(); virtual void v2();
    virtual void *bufAlloc(int &numBytesInOut);
    virtual void bufFree(void *p, int numBytes);
};
struct hkContainerHeapAllocatorStub : hkMemoryAllocatorStub { };
extern hkContainerHeapAllocatorStub DAT_14382a4d0;
struct hkArrayStub_141f4d750 {
    char *data; int size; int capacityAndFlags;
    hkArrayStub_141f4d750 &FUN_141f4d750(const hkArrayStub_141f4d750 &other);
};
hkArrayStub_141f4d750 &hkArrayStub_141f4d750::FUN_141f4d750(const hkArrayStub_141f4d750 &other)
{
    if ((capacityAndFlags & 0x3fffffff) < other.size) {
        if (capacityAndFlags >= 0)
            static_cast<hkMemoryAllocatorStub &>(DAT_14382a4d0).bufFree(data, capacityAndFlags & 0x3fffffff);
        int bytes = other.size;
        data = (char *)static_cast<hkMemoryAllocatorStub &>(DAT_14382a4d0).bufAlloc(bytes);
        capacityAndFlags = bytes;
    }
    int n = other.size;
    size = n;
    char *dst = data;
    const char *src = other.data;
    for (int i = 0; i < n; i++)
        dst[i] = src[i];
    return *this;
}
}   // namespace f4m_141f4d750

// @f4 0x141f4d7f0
namespace f4m_141f4d7f0 {
// src: placeholder name FUN_141f4d7f0 (the real member is an hkArray<char> assignment; shape from local disassembly)
struct hkMemoryAllocatorStub {
    virtual void v0(); virtual void v1(); virtual void v2();
    virtual void *bufAlloc(int &numBytesInOut);
    virtual void bufFree(void *p, int numBytes);
};
struct hkContainerHeapAllocatorStub : hkMemoryAllocatorStub { };
extern hkContainerHeapAllocatorStub DAT_14382a4d0;
struct hkArrayStub_141f4d7f0 {
    char *data; int size; int capacityAndFlags;
    hkArrayStub_141f4d7f0 &FUN_141f4d7f0(const hkArrayStub_141f4d7f0 &other);
};
hkArrayStub_141f4d7f0 &hkArrayStub_141f4d7f0::FUN_141f4d7f0(const hkArrayStub_141f4d7f0 &other)
{
    if ((capacityAndFlags & 0x3fffffff) < other.size) {
        if (capacityAndFlags >= 0)
            static_cast<hkMemoryAllocatorStub &>(DAT_14382a4d0).bufFree(data, capacityAndFlags & 0x3fffffff);
        int bytes = other.size;
        data = (char *)static_cast<hkMemoryAllocatorStub &>(DAT_14382a4d0).bufAlloc(bytes);
        capacityAndFlags = bytes;
    }
    int n = other.size;
    size = n;
    char *dst = data;
    const char *src = other.data;
    for (int i = 0; i < n; i++)
        dst[i] = src[i];
    return *this;
}
}   // namespace f4m_141f4d7f0

// @f4 0x141f4d890
namespace f4m_141f4d890 {
// src: PC_PDB_2019 0x14165cd30 (twin 0x141f4d890)

struct hkRefObj_141f4d890 {
    void* vftable;
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_refAndFlags;
    };

    void addReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal, newVal;
            do {
                oldVal = m_refAndFlags;
                newVal = (((oldVal + 1) ^ oldVal) & 0xFFFF) ^ oldVal;
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_refAndFlags), newVal, oldVal) != oldVal);
        }
    }

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal, newVal;
            do {
                oldVal = m_refAndFlags;
                newVal = (((oldVal - 1) ^ oldVal) & 0xFFFF) ^ oldVal;
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_refAndFlags), newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                typedef void (*DtorFn)(const hkRefObj_141f4d890*);
                reinterpret_cast<DtorFn*>(vftable)[3](this);
            }
        }
    }
};

struct hkRefPtr_141f4d890 {
    const hkRefObj_141f4d890* m_pntr;

    void FUN_141f4d890(const hkRefPtr_141f4d890& rp) {
        if (rp.m_pntr) {
            rp.m_pntr->addReference();
        }
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = rp.m_pntr;
    }
};

void call_141f4d890(hkRefPtr_141f4d890* a, const hkRefPtr_141f4d890& b) {
    a->FUN_141f4d890(b);
}
}   // namespace f4m_141f4d890

// @f4 0x141f4d930
namespace f4m_141f4d930 {
// src: PC_PDB_2019 0x14165cd30 (twin 0x141f4d930)

struct hkRefObj_141f4d930 {
    void* vftable;
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_refAndFlags;
    };

    void addReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal, newVal;
            do {
                oldVal = m_refAndFlags;
                newVal = (((oldVal + 1) ^ oldVal) & 0xFFFF) ^ oldVal;
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_refAndFlags), newVal, oldVal) != oldVal);
        }
    }

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal, newVal;
            do {
                oldVal = m_refAndFlags;
                newVal = (((oldVal - 1) ^ oldVal) & 0xFFFF) ^ oldVal;
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_refAndFlags), newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                typedef void (*DtorFn)(const hkRefObj_141f4d930*);
                reinterpret_cast<DtorFn*>(vftable)[3](this);
            }
        }
    }
};

struct hkRefPtr_141f4d930 {
    const hkRefObj_141f4d930* m_pntr;

    void FUN_141f4d930(const hkRefPtr_141f4d930& rp) {
        if (rp.m_pntr) {
            rp.m_pntr->addReference();
        }
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = rp.m_pntr;
    }
};

void call_141f4d930(hkRefPtr_141f4d930* a, const hkRefPtr_141f4d930& b) {
    a->FUN_141f4d930(b);
}
}   // namespace f4m_141f4d930

// @f4 0x141f4d9d0
namespace f4m_141f4d9d0 {
// A behavior object whose properties can be bound to variables: its binding set, the cached bindable children and
// two state flags. Assignment copies the reference-counted base and every member.

// The container heap allocator's static instance (hkContainerHeapAllocator::s_alloc) is not in the symbol map, so the
// arrays reach it through its placeholder. The allocator only decides where memory comes from; the arrays are the
// SDK's hkArray.
extern hkContainerHeapAllocator::Allocator DAT_14382a4d0;

struct ContainerHeap
{
    hkMemoryAllocator& get(const void*) { return DAT_14382a4d0; }
};

class hkbVariableBindingSet : public hkReferencedObject
{
};

class hkbBindable : public hkReferencedObject
{
public:
    hkbBindable& operator=(const hkbBindable& other);

    hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;
    hkArray<hkbBindable*, ContainerHeap> m_cachedBindables;
    hkBool m_areBindablesCached;
    hkBool m_hasEnableChanged;
};

// src: PC_PDB_2019 0x141f4d9d0
hkbBindable& hkbBindable::operator=(const hkbBindable& other)
{
    hkReferencedObject::operator=(other);
    m_variableBindingSet = other.m_variableBindingSet;
    m_cachedBindables = other.m_cachedBindables;
    m_areBindablesCached = other.m_areBindablesCached;
    m_hasEnableChanged = other.m_hasEnableChanged;
    return *this;
}
}   // namespace f4m_141f4d9d0

// @f4 0x141f4db10
namespace f4m_141f4db10 {
typedef void (*Callback1V)(void *);
extern void FUN_141f4ef30(void);
struct __declspec(align(16)) Pair32 { uint64_t first; uint64_t second; uint64_t third; uint64_t fourth; };

int64_t FUN_141f4db10(int64_t argument1,int64_t argument2)
{
  uint32_t value1;
  int64_t value2;
  int64_t *value3;
  uint32_t value5;

  FUN_141f4ef30();
  value2 = *(int64_t *)(argument2 + 0x100);
  if ((value2 != 0) && (*(short *)(value2 + 10) != 0)) {
    do {
      value1 = *(uint32_t *)(value2 + 8);
    } while (_InterlockedCompareExchange((long *)((uint32_t *)(value2 + 8)), (long)((value1 + 1 ^ value1) & 0xffff ^ value1), (long)(value1)) != (long)(value1));
  }
  value3 = *(int64_t **)(argument1 + 0x100);
  if ((value3 != (int64_t *)0x0) && (*(short *)((int64_t)value3 + 10) != 0)) {
    do {
      value1 = *(uint32_t *)(value3 + 1);
      value5 = (value1 - 1 ^ value1) & 0xffff ^ value1;
    } while (_InterlockedCompareExchange((long *)((uint32_t *)(value3 + 1)), (long)(value5), (long)(value1)) != (long)(value1));
    if ((short)value5 == 0) {
      ((Callback1V)(*(uint64_t *)(*value3 + 0x18)))(value3);
    }
  }
  *(uint64_t *)(argument1 + 0x100) = *(uint64_t *)(argument2 + 0x100);
  *(uint8_t *)(argument1 + 0x108) = *(uint8_t *)(argument2 + 0x108);
  *(Pair32 *)(argument1 + 0x110) = *(Pair32 *)(argument2 + 0x110);
  *(uint8_t *)(argument1 + 0x130) = *(uint8_t *)(argument2 + 0x130);
  *(uint16_t *)(argument1 + 0x132) = *(uint16_t *)(argument2 + 0x132);
  *(uint32_t *)(argument1 + 0x134) = *(uint32_t *)(argument2 + 0x134);
  *(uint8_t *)(argument1 + 0x138) = *(uint8_t *)(argument2 + 0x138);
  *(uint16_t *)(argument1 + 0x13a) = *(uint16_t *)(argument2 + 0x13a);
  *(uint32_t *)(argument1 + 0x13c) = *(uint32_t *)(argument2 + 0x13c);
  *(uint8_t *)(argument1 + 0x140) = *(uint8_t *)(argument2 + 0x140);
  *(uint16_t *)(argument1 + 0x142) = *(uint16_t *)(argument2 + 0x142);
  *(uint32_t *)(argument1 + 0x144) = *(uint32_t *)(argument2 + 0x144);
  *(uint8_t *)(argument1 + 0x148) = *(uint8_t *)(argument2 + 0x148);
  *(uint16_t *)(argument1 + 0x14a) = *(uint16_t *)(argument2 + 0x14a);
  *(uint32_t *)(argument1 + 0x14c) = *(uint32_t *)(argument2 + 0x14c);
  *(uint8_t *)(argument1 + 0x150) = *(uint8_t *)(argument2 + 0x150);
  *(uint16_t *)(argument1 + 0x152) = *(uint16_t *)(argument2 + 0x152);
  *(uint32_t *)(argument1 + 0x154) = *(uint32_t *)(argument2 + 0x154);
  *(uint8_t *)(argument1 + 0x158) = *(uint8_t *)(argument2 + 0x158);
  *(uint16_t *)(argument1 + 0x15a) = *(uint16_t *)(argument2 + 0x15a);
  *(uint32_t *)(argument1 + 0x15c) = *(uint32_t *)(argument2 + 0x15c);
  *(uint8_t *)(argument1 + 0x160) = *(uint8_t *)(argument2 + 0x160);
  *(uint16_t *)(argument1 + 0x162) = *(uint16_t *)(argument2 + 0x162);
  *(uint32_t *)(argument1 + 0x164) = *(uint32_t *)(argument2 + 0x164);
  *(uint8_t *)(argument1 + 0x168) = *(uint8_t *)(argument2 + 0x168);
  *(uint16_t *)(argument1 + 0x16a) = *(uint16_t *)(argument2 + 0x16a);
  *(uint32_t *)(argument1 + 0x16c) = *(uint32_t *)(argument2 + 0x16c);
  *(uint8_t *)(argument1 + 0x170) = *(uint8_t *)(argument2 + 0x170);
  return argument1;
}
}   // namespace f4m_141f4db10

// @f4 0x141f4dd20
namespace f4m_141f4dd20 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x88];
    void* m88; // +0x88
    unsigned char m90; // +0x90
    unsigned char m91; // +0x91
    unsigned char m92; // +0x92
};

struct Object2
{
    uint8_t pad0[0x88];
    void* m88; // +0x88
    unsigned char m90; // +0x90
    unsigned char m91; // +0x91
    unsigned char m92; // +0x92
};

void FUN_141f4f110(void*, void*);

void* FUN_141f4dd20(Object2* apArg1, Object* apArg2)
{
    FUN_141f4f110(apArg1, apArg2);
    apArg1->m88 = apArg2->m88;
    apArg1->m90 = apArg2->m90;
    apArg1->m91 = apArg2->m91;
    apArg1->m92 = apArg2->m92;
    return apArg1;
}
}   // namespace f4m_141f4dd20
