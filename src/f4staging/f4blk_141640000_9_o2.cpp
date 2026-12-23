// src/f4staging/f4blk_141640000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <xmmintrin.h>

// @f4 0x1416490a0
namespace f4m_1416490a0 {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

// A 48-byte array element; its fields are not used here.
struct hkArrayElement1416490a0 {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
};

extern hkMemoryAllocator DAT_14382a4d0; // container heap allocator

template <typename T>
struct hkArray {
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };

    void _clearAndDeallocate(hkMemoryAllocator& alloc)
    {
        m_size = 0;
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0) {
            alloc.bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(T));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: reasoned name (hkArray::clearAndDeallocate with the container heap, 48-byte element)
void hkArray_ClearAndDeallocate_1416490a0(hkArray<hkArrayElement1416490a0>* array)
{
    array->_clearAndDeallocate(DAT_14382a4d0);
}
}   // namespace f4m_1416490a0

// @f4 0x141649100
namespace f4m_141649100 {
class hkMemoryAllocator_141649100
{
public:
	virtual void Unknown00();
	virtual void Unknown08();
	virtual void Unknown10();
	virtual void Unknown18();
	virtual void Free(void* p, uint32_t numBytes);     // 0x20
};

extern hkMemoryAllocator_141649100 DAT_14382a4d0;

struct Element_141649100
{
	void* value;
};

void FUN_1414b01c0(Element_141649100* element) throw();

struct hkArray_141649100
{
	enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };

	Element_141649100* m_data;      // 0x00
	int m_size;                     // 0x08
	int m_capacityAndFlags;         // 0x0c

	void FUN_141649100();
};

void hkArray_141649100::FUN_141649100()
{
	Element_141649100* data = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		FUN_1414b01c0(&data[i]);
	int flags = m_capacityAndFlags;
	m_size = 0;
	if (flags >= 0)
	{
		hkMemoryAllocator_141649100& allocator = DAT_14382a4d0;
		allocator.Free(m_data, (flags & CAPACITY_MASK) * sizeof(Element_141649100));
	}
	m_data = 0;
	m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace f4m_141649100

// @f4 0x141649290
namespace f4m_141649290 {
// Copies count floats from source to destination.
void FUN_141649290(float* destination, const float* source, int count)
{
    for (int i = 0; i < count; ++i)
        destination[i] = source[i];
}
}   // namespace f4m_141649290

// @f4 0x141649330
namespace f4m_141649330 {
class Shared_141649330
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void Destroy();

    union
    {
        volatile long state;    // 0x08
        struct
        {
            uint16_t count;
            uint16_t extra;
        };
    };

    void AddRef() throw()
    {
        if (extra)
        {
            long old, desired;
            do
            {
                old = state;
                desired = old ^ (((old + 1) ^ old) & 0xffff);
            } while (_InterlockedCompareExchange(&state, desired, old) != old);
        }
    }

    void Release() throw()
    {
        if (extra)
        {
            long old, desired;
            do
            {
                old = state;
                desired = old ^ (((old - 1) ^ old) & 0xffff);
            } while (_InterlockedCompareExchange(&state, desired, old) != old);
            if ((desired & 0xffff) == 0)
                Destroy();
        }
    }
};

struct Entry_141649330
{
    Shared_141649330* ptr;
    uint16_t value;

    Entry_141649330& operator=(const Entry_141649330& other) throw()
    {
        Shared_141649330* p = other.ptr;
        if (p)
            p->AddRef();
        Shared_141649330* old = ptr;
        if (old)
            old->Release();
        ptr = other.ptr;
        value = other.value;
        return *this;
    }
};

void FUN_141649330(Entry_141649330* dst, Entry_141649330* src, int count)
{
    for (int i = 0; i < count; ++i)
        dst[i] = src[i];
}
}   // namespace f4m_141649330

// @f4 0x141649400
namespace f4m_141649400 {
// Copy the reference member.
void FUN_1414b0210(void** destination, void* const* source);

// A 16-byte element: a reference member, then two 16-bit values.
struct Element141649400 {
    Element141649400& operator=(const Element141649400& other)
    {
        FUN_1414b0210(&reference, &other.reference);
        first = other.first;
        second = other.second;
        return *this;
    }

    void* reference;  // 00
    uint16_t first;   // 08
    uint16_t second;  // 0A
    char pad0c[4];
};

// Copy `count` elements from `source` to `destination` (hkArrayUtil-style element copy).
void FUN_141649400(Element141649400* destination, const Element141649400* source, int32_t count)
{
    for (int32_t i = 0; i < count; ++i)
    {
        destination[i] = source[i];
    }
}
}   // namespace f4m_141649400

// @f4 0x1416494b0
namespace f4m_1416494b0 {
struct Element_1416494b0
{
    char data[8];
};

void FUN_1414b0210(Element_1416494b0* dst, const Element_1416494b0* src);

void FUN_1416494b0(Element_1416494b0* dst, const Element_1416494b0* src, int count)
{
    for (int i = 0; i < count; ++i)
        FUN_1414b0210(&dst[i], &src[i]);
}
}   // namespace f4m_1416494b0

// @f4 0x141649500
namespace f4m_141649500 {
struct Payload_141649500
{
    char data[8];
};

void FUN_1414b0210(Payload_141649500* dst, const Payload_141649500* src);

struct Element_141649500
{
    Payload_141649500 payload;      // 0x00
    uint8_t flag;                   // 0x08
    char pad09[7];

    Element_141649500& operator=(const Element_141649500& other)
    {
        if (this != &other)
        {
            FUN_1414b0210(&payload, &other.payload);
            flag = other.flag;
        }
        return *this;
    }
};

void FUN_141649500(Element_141649500* dst, const Element_141649500* src, int count)
{
    for (int i = 0; i < count; ++i)
        dst[i] = src[i];
}
}   // namespace f4m_141649500

// @f4 0x141649570
namespace f4m_141649570 {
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

// src: PC_PDB_2019 0x141649570
template <>
hkArrayBase<short>& hkArrayBase<short>::copyFromArray(hkMemoryAllocator& alloc, const hkArrayBase& a, hkTrait::TraitBool<true>)
{
    if (getCapacity() < a.m_size)
    {
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
            alloc._bufFree<short>(m_data, getCapacity());
        int n = a.m_size;
        m_data = alloc._bufAlloc<short>(n);
        m_capacityAndFlags = n;
    }
    m_size = a.m_size;
    hkArrayUtil::copy<short>(m_data, a.m_data, m_size);
    return *this;
}
}   // namespace f4m_141649570

// @f4 0x141649620
namespace f4m_141649620 {
class Allocator {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void* Allocate(int32_t* size);
    virtual void Free(void* data, uint32_t size);
};

struct IntArray {
    float* data;
    int32_t size;
    int32_t capacity;
};

IntArray* FUN_141649620(IntArray* self, Allocator* allocator, const IntArray* source)
{
    int32_t capacity = self->capacity;
    if ((capacity & 0x3fffffff) < source->size) {
        if (capacity >= 0)
            allocator->Free(self->data, (capacity & 0x3fffffff) * 4);
        int32_t bytes = source->size * 4;
        self->data = (float*)allocator->Allocate(&bytes);
        self->capacity = bytes / 4;
    }
    int32_t n = source->size;
    self->size = n;
    float* from = source->data;
    float* dest = self->data;
    for (int32_t i = 0; i < n; ++i)
        dest[i] = from[i];
    return self;
}
}   // namespace f4m_141649620

// @f4 0x141649720
namespace f4m_141649720 {
class hkMemoryAllocator {};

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

class hkReferencedObject {
public:
    virtual ~hkReferencedObject() {}
    virtual void calcContentStatistics(void*, void*) const {}
    virtual void pad2() {}
    virtual void deleteThis() const = 0;

    union RefCountWord {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        volatile long m_word;
    };
    mutable RefCountWord m_refCount;

    __forceinline void addReference() const
    {
        if (m_refCount.m_memSizeAndFlags != 0) {
            long cur, next;
            do {
                cur = m_refCount.m_word;
                next = (((cur + 1) ^ cur) & 0xffff) ^ cur;
            } while (_InterlockedCompareExchange(&m_refCount.m_word, next, cur) != cur);
        }
    }

    __forceinline void removeReference() const
    {
        if (m_refCount.m_memSizeAndFlags != 0) {
            long cur, next;
            do {
                cur = m_refCount.m_word;
                next = (((cur - 1) ^ cur) & 0xffff) ^ cur;
            } while (_InterlockedCompareExchange(&m_refCount.m_word, next, cur) != cur);
            if (static_cast<uint16_t>(next) == 0) {
                deleteThis();
            }
        }
    }
};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;

    __forceinline hkRefPtr(const hkRefPtr& rp)
    {
        if (rp.m_pntr) {
            rp.m_pntr->addReference();
        }
        m_pntr = rp.m_pntr;
    }

    __forceinline ~hkRefPtr()
    {
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = 0;
    }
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
};

class hkaSkeleton {
public:
    struct LocalFrameOnBone {
        hkRefPtr<hkReferencedObject> m_localFrame;
        int16_t m_boneIndex;
        LocalFrameOnBone& operator=(const LocalFrameOnBone& other);
    };
};

// src: PC_PDB_2019 0x141649720
template <>
hkArrayBase<hkaSkeleton::LocalFrameOnBone>&
hkArrayBase<hkaSkeleton::LocalFrameOnBone>::copyFromArray(
    hkMemoryAllocator& a,
    const hkArrayBase<hkaSkeleton::LocalFrameOnBone>& other,
    hkTrait::TraitBool<false>)
{
    int32_t oldSize = m_size;
    int32_t newSize = other.m_size;
    int32_t common = (newSize > oldSize) ? oldSize : newSize;
    int32_t cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < newSize) {
        int32_t cap2 = 2 * cap;
        int32_t nextCap = (newSize < cap2) ? cap2 : newSize;
        hkArrayUtil::_reserve(a, this, nextCap, sizeof(hkaSkeleton::LocalFrameOnBone));
    }
    destruct(m_data + newSize, oldSize - newSize);
    copy(m_data, other.m_data, common);
    construct(m_data + common, other.m_data + common, newSize - common);
    m_size = newSize;
    return *this;
}
}   // namespace f4m_141649720

// @f4 0x141649a10
namespace f4m_141649a10 {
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

struct hkVector4f {
    __m128 m_quad;
    __forceinline hkVector4f& operator=(const hkVector4f& o) { m_quad = o.m_quad; return *this; }
};

class __declspec(align(16)) hkQsTransformf {
public:
    hkVector4f m_translation;
    hkVector4f m_rotation;
    hkVector4f m_scale;
    __forceinline hkQsTransformf& operator=(const hkQsTransformf& o) {
        m_translation = o.m_translation;
        m_rotation = o.m_rotation;
        m_scale = o.m_scale;
        return *this;
    }
};



template <class T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    __forceinline int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    hkArrayBase<T>& copyFromArray_141649a10(hkMemoryAllocator& alloc, const hkArrayBase<T>& a, hkTrait::TraitBool<true>);
};

template <>
hkArrayBase<hkQsTransformf>& hkArrayBase<hkQsTransformf>::copyFromArray_141649a10(hkMemoryAllocator& alloc, const hkArrayBase<hkQsTransformf>& a, hkTrait::TraitBool<true>) {
    int oldCap = getCapacity();
    if (oldCap < a.m_size) {
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            alloc.bufFree(m_data, oldCap * static_cast<int>(sizeof(hkQsTransformf)));
        }
        int numBytes = a.m_size * static_cast<int>(sizeof(hkQsTransformf));
        m_data = static_cast<hkQsTransformf*>(alloc.bufAlloc(numBytes));
        m_capacityAndFlags = numBytes / static_cast<int>(sizeof(hkQsTransformf));
    }
    int n = a.m_size;
    m_size = n;
    hkQsTransformf* dst = m_data;
    const hkQsTransformf* src = a.m_data;
    for (int i = 0; i < n; ++i) {
        dst[i] = src[i];
    }
    return *this;
}
}   // namespace f4m_141649a10
