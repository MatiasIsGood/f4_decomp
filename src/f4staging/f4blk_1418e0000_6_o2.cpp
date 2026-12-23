// src/f4staging/f4blk_1418e0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>
#include <emmintrin.h>
#include <xmmintrin.h>

// @f4 0x1418e65f0
namespace f4m_1418e65f0 {
class hkTaskScheduler {
public:
    struct TaskInfo {
        uint8_t pad[0x18];
    };
};

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);

    template <typename TYPE>
    TYPE* _bufAlloc(int& reqNumInOut) {
        int n = reqNumInOut * int(sizeof(TYPE));
        void* p = bufAlloc(n);
        reqNumInOut = n / int(sizeof(TYPE));
        return static_cast<TYPE*>(p);
    }
};

// src: PC_PDB_2019 0x1418e65f0
template hkTaskScheduler::TaskInfo* hkMemoryAllocator::_bufAlloc<hkTaskScheduler::TaskInfo>(int& reqNumInOut);
}   // namespace f4m_1418e65f0

// @f4 0x1418e66b0
namespace f4m_1418e66b0 {
// src: PC_PDB_2019 0x14159bb20 (twin 0x1418e66b0)

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;

struct StackAlloc_1418e66b0 {
    uint64_t f0[2];
    int maxSize;
    int f14;
    char* cur;
    char* end;
};

extern "C" void* FUN_141506f20(StackAlloc_1418e66b0* self, int size);

void* FUN_1418e66b0(int n, const char*) {
    StackAlloc_1418e66b0* s = reinterpret_cast<StackAlloc_1418e66b0*>(TlsGetValue(DAT_145b02960));
    int sz = (n * 8 + 0x7f) & ~0x7f;
    char* p = s->cur;
    char* next = p + sz;
    if (sz <= s->maxSize && next <= s->end) {
        s->cur = next;
        return p;
    }
    return FUN_141506f20(s, sz);
}
}   // namespace f4m_1418e66b0

// @f4 0x1418e6700
namespace f4m_1418e6700 {
// src: PC_PDB_2019 0x14159bc10 (twin 0x1418e6700)

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;

struct StackAlloc_1418e6700 {
    uint64_t f0[2];
    int maxSize;
    int f14;
    char* cur;
    char* end;
    void* base;
};

extern "C" void FUN_141507190(StackAlloc_1418e6700* self, void* ptr, int size);

void FUN_1418e6700(void* ptr, int n) {
    int sz = (n * 8 + 0x7f) & ~0x7f;
    StackAlloc_1418e6700* s = reinterpret_cast<StackAlloc_1418e6700*>(TlsGetValue(DAT_145b02960));
    int aligned = (sz + 0xf) & ~0xf;
    if (sz <= s->maxSize && (static_cast<char*>(ptr) + aligned) == s->cur && s->base != ptr) {
        s->cur = static_cast<char*>(ptr);
        return;
    }
    FUN_141507190(s, ptr, aligned);
}
}   // namespace f4m_1418e6700

// @f4 0x1418e6790
namespace f4m_1418e6790 {
// src: PC_PDB_2019 0x1418e6790

class hkBool {
    char m_bool;
public:
    __forceinline hkBool() {}
    __forceinline hkBool(bool b) : m_bool(static_cast<char>(b)) {}
    __forceinline operator bool() const { return m_bool != 0; }
};

template <typename TYPE, uint32_t INVALID_VALUE, typename DISCRIMINANT>
struct hkHandle {
    TYPE m_value;
    __forceinline hkHandle() {}
    __forceinline hkHandle& operator=(hkHandle other) {
        m_value = other.m_value;
        return *this;
    }
};

struct __declspec(align(16)) hkVector4f {
    __m128 m_quad;
};

namespace hkTaskGraph { struct TaskIdDiscriminant {}; }
class hkTaskScheduler { public: struct TaskDepth { hkHandle<uint16_t, 65535, hkTaskGraph::TaskIdDiscriminant> m_taskId; int m_depth; }; };
typedef bool (*CmpFn)(const hkTaskScheduler::TaskDepth&, const hkTaskScheduler::TaskDepth&);

namespace hkAlgorithm {

template <typename T>
class less {
public:
    __forceinline int operator()(const T& a, const T& b) const {
        return (a < b);
    }
};

template <typename T, typename L>
void quickSortRecursive(T* pArr, int d, int h, L cmpLess);

template <>
void quickSortRecursive<hkTaskScheduler::TaskDepth, CmpFn>(hkTaskScheduler::TaskDepth* pArr, int d, int h, CmpFn cmpLess) {
    int i, j;
    __declspec(align(16)) hkTaskScheduler::TaskDepth str;

begin:
    i = h;
    j = d;

    str = pArr[(d + h) >> 1];

    do {
        while (cmpLess(pArr[j], str)) {
            j++;
        }
        while (cmpLess(str, pArr[i])) {
            i--;
        }
        if (i >= j) {
            if (i != j) {
                hkTaskScheduler::TaskDepth zal;
                zal = pArr[i];
                pArr[i] = pArr[j];
                pArr[j] = zal;
            }
            i--;
            j++;
        }
    } while (j <= i);

    if (d < i) {
        quickSortRecursive(pArr, d, i, cmpLess);
    }
    if (j < h) {
        d = j;
        goto begin;
    }
}

} // namespace hkAlgorithm
}   // namespace f4m_1418e6790

// @f4 0x1418e6ab0
namespace f4m_1418e6ab0 {
// src: PC_PDB_2019 0x140060630 (twin 0x1418e6ab0)

struct hkMemoryAllocator_1418e6ab0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_1418e6ab0 {
    uint64_t f;
};

template <typename T>
struct hkArray_1418e6ab0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1418e6ab0*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1418e6ab0<Elem_1418e6ab0>;
}   // namespace f4m_1418e6ab0

// @f4 0x1418e6c40
namespace f4m_1418e6c40 {
// addr: 0x141505ed0
// src: reasoned name

class Allocator_141505ed0 {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

struct ValueBuffer_141505ed0 {
    void* data;
    uint32_t unk08;
    int32_t count;
};

void FUN_1418e6c40(ValueBuffer_141505ed0* buffer, Allocator_141505ed0* allocator)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_1418e6c40

// @f4 0x1418e6ca0
namespace f4m_1418e6ca0 {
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

template <class TYPE, TYPE INVALID_VALUE, class DISCRIMINANT>
struct hkHandle
{
    TYPE m_value;
};

class hkTaskGraph
{
public:
    struct TaskIdDiscriminant
    {
    };
};

// src: PC_PDB_2019 0x1418e6ca0
template <>
void hkArrayBase<hkHandle<unsigned short, 0xFFFFu, hkTaskGraph::TaskIdDiscriminant>>::_pushBack(hkMemoryAllocator& alloc, hkHandle<unsigned short, 0xFFFFu, hkTaskGraph::TaskIdDiscriminant> const& t)
{
    if (m_size == getCapacity())
        hkArrayUtil::_reserveMore(alloc, this, int(sizeof(hkHandle<unsigned short, 0xFFFFu, hkTaskGraph::TaskIdDiscriminant>)));
    hkArrayUtil::constructWithCopy<hkHandle<unsigned short, 0xFFFFu, hkTaskGraph::TaskIdDiscriminant>>(m_data + m_size, 1, t);
    m_size++;
}
}   // namespace f4m_1418e6ca0

// @f4 0x1418e6cf0
namespace f4m_1418e6cf0 {
struct HashSlot;
struct HashTable;

struct HashSlot_1418e6cf0
{
    uint32_t value;
};

struct HashTable_1418e6cf0
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void FUN_1414d7140(HashSlot*,void*,HashTable*,int,int);

HashSlot_1418e6cf0* FUN_1418e6cf0(HashTable_1418e6cf0* table, HashSlot_1418e6cf0* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        FUN_1414d7140((HashSlot*)slot, key, (HashTable*)table, capacity, 2);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_1418e6cf0

// @f4 0x1418e6d40
namespace f4m_1418e6d40 {
struct HashSlot;
struct HashTable;

struct HashSlot_1418e6d40
{
    uint32_t value;
};

struct HashTable_1418e6d40
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void FUN_1414d7140(HashSlot*,void*,HashTable*,int,int);

HashSlot_1418e6d40* FUN_1418e6d40(HashTable_1418e6d40* table, HashSlot_1418e6d40* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        FUN_1414d7140((HashSlot*)slot, key, (HashTable*)table, capacity, 8);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_1418e6d40

// @f4 0x1418e6d90
namespace f4m_1418e6d90 {
struct HashSlot;
struct HashTable;

struct HashSlot_1418e6d90
{
    uint32_t value;
};

struct HashTable_1418e6d90
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void FUN_1414d7140(HashSlot*, void*, HashTable*, int, int);

HashSlot_1418e6d90* FUN_1418e6d90(HashTable_1418e6d90* table, HashSlot_1418e6d90* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        FUN_1414d7140(reinterpret_cast<HashSlot*>(slot), key, reinterpret_cast<HashTable*>(table), capacity, 0x18);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_1418e6d90

// @f4 0x1418e6df0
namespace f4m_1418e6df0 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem_1418e6df0 {
    uint8_t unk00[2];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    void _setSize(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x1418e6df0
template <>
void hkArrayBase<Elem_1418e6df0>::_setSize(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem_1418e6df0)));
    }
    m_size = n;
}
}   // namespace f4m_1418e6df0

// @f4 0x1418e6e50
namespace f4m_1418e6e50 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem_1418e6e50 {
    uint8_t unk00[8];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    void _setSize(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x1418e6e50
template <>
void hkArrayBase<Elem_1418e6e50>::_setSize(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem_1418e6e50)));
    }
    m_size = n;
}
}   // namespace f4m_1418e6e50

// @f4 0x1418e6eb0
namespace f4m_1418e6eb0 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem_1418e6eb0 {
    uint8_t unk00[24];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    void _setSize(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x1418e6eb0
template <>
void hkArrayBase<Elem_1418e6eb0>::_setSize(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem_1418e6eb0)));
    }
    m_size = n;
}
}   // namespace f4m_1418e6eb0

// @f4 0x1418e6f30
namespace f4m_1418e6f30 {
// src: PC_PDB_2019 0x140060630 (twin 0x1418e6f30)

struct hkMemoryAllocator_1418e6f30 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_1418e6f30 {
    uint64_t f;
};

template <typename T>
struct hkArray_1418e6f30 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1418e6f30*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1418e6f30<Elem_1418e6f30>;
}   // namespace f4m_1418e6f30

// @f4 0x1418e6ff0
namespace f4m_1418e6ff0 {
struct Entry_1418e6ff0 { unsigned char unknown[4]; int key; };

bool FUN_1418e6ff0(const Entry_1418e6ff0* left, const Entry_1418e6ff0* right)
{
    return left->key < right->key;
}
}   // namespace f4m_1418e6ff0
