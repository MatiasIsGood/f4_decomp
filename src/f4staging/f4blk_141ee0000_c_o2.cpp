// src/f4staging/f4blk_141ee0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>
#include <stdint.h>
#include <intrin.h>
#include <new>
#include <xmmintrin.h>
#include <windows.h>

// @f4 0x141eec060
namespace f4m_141eec060 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t DAT_145b02960;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void FUN_141eec060(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(DAT_145b02960));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141eec060

// @f4 0x141eec090
namespace f4m_141eec090 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t DAT_145b02960;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void FUN_141eec090(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(DAT_145b02960));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141eec090

// @f4 0x141eec0c0
namespace f4m_141eec0c0 {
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

void FUN_141eec0c0(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141eec0c0

// @f4 0x141eec130
namespace f4m_141eec130 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_141eea1b0(void* self);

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

hkObj* target_141eec130(hkObj* self, uint32_t flags) {
    FUN_141eea1b0(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0xb8 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141eec130

// @f4 0x141eec190
namespace f4m_141eec190 {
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

void FUN_141eec190(ValueBuffer_141505ed0* buffer, Allocator_141505ed0* allocator)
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
}   // namespace f4m_141eec190

// @f4 0x141eec1f0
namespace f4m_141eec1f0 {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};

class hkbLayer;

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // src: PC_PDB_2019 0x141eec1f0
    void _pushBack(hkMemoryAllocator& alloc, const T& t)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
        m_size++;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template void hkArrayBase<hkbLayer*>::_pushBack(hkMemoryAllocator& alloc, hkbLayer* const& t);
}   // namespace f4m_141eec1f0

// @f4 0x141eec240
namespace f4m_141eec240 {
struct HashSlot_141ee0a60;
struct HashTable_141ee0a60;

struct HashSlot_141eec240
{
    uint32_t value;
};

struct HashTable_141eec240
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void FUN_1414d7140(HashSlot_141ee0a60*,void*,HashTable_141ee0a60*,int,int);

HashSlot_141eec240* FUN_141eec240(HashTable_141eec240* table, HashSlot_141eec240* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        FUN_1414d7140((HashSlot_141ee0a60*)slot, key, (HashTable_141ee0a60*)table, capacity, 8);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_141eec240

// @f4 0x141eec290
namespace f4m_141eec290 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem_141eec290 {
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

// src: PC_PDB_2019 0x141eec290
template <>
hkResult hkArrayBase<Elem_141eec290>::_reserve(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem_141eec290)));
    }
    return hkResult(0);
}
}   // namespace f4m_141eec290

// @f4 0x141eec2e0
namespace f4m_141eec2e0 {
// src: placeholder name FUN_141eec2e0 (the real member is an hkArray method; shape and callee from local disassembly)
class hkMemoryAllocator;
struct hkResult { int res; hkResult(int r) : res(r) {} };
struct hkArrayUtil { static hkResult _reserve(hkMemoryAllocator &allocator, void *array, int numElem, int sizeElem); };
struct hkArrayStub_141eec2e0 {
    void *data; int size; int capacityAndFlags;
    hkResult FUN_141eec2e0(hkMemoryAllocator &allocator, int numElem);
};
hkResult hkArrayStub_141eec2e0::FUN_141eec2e0(hkMemoryAllocator &allocator, int numElem)
{
    if ((capacityAndFlags & 0x3fffffff) < numElem)
        return hkArrayUtil::_reserve(allocator, this, numElem, 8);
    return hkResult(0);
}
}   // namespace f4m_141eec2e0

// @f4 0x141eec330
namespace f4m_141eec330 {
struct HashSlot_141ee0a60;
struct HashTable_141ee0a60;

struct HashSlot_141eec330
{
    uint32_t value;
};

struct HashTable_141eec330
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void FUN_1414d7140(HashSlot_141ee0a60*,void*,HashTable_141ee0a60*,int,int);

HashSlot_141eec330* FUN_141eec330(HashTable_141eec330* table, HashSlot_141eec330* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
        FUN_1414d7140((HashSlot_141ee0a60*)slot, key, (HashTable_141ee0a60*)table, capacity, 0x10);
    else
        slot->value = 0;
    return slot;
}
}   // namespace f4m_141eec330

// @f4 0x141eec380
namespace f4m_141eec380 {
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

class hkbLayer;

// src: PC_PDB_2019 0x141eec380
template <>
void hkArrayBase<hkbLayer*>::_setSize(hkMemoryAllocator& alloc, int n, hkbLayer* const& fill)
{
    const int cap = getCapacity();
    if (cap < n)
    {
        int cap2 = 2 * cap;
        int newSize = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newSize, int(sizeof(hkbLayer*)));
    }
    hkArrayUtil::destruct<hkbLayer*>(m_data + n, m_size - n);
    hkArrayUtil::constructWithCopy<hkbLayer*>(m_data + m_size, n - m_size, fill);
    m_size = n;
}
}   // namespace f4m_141eec380

// @f4 0x141eec410
namespace f4m_141eec410 {
// src: PDB 1.10.155
struct hkMemoryAllocator;

// src: PDB 1.10.155
struct hkResult {
    uint32_t code;
};

extern "C" {
// hkArrayUtil::_reserve  // src: PDB 1.10.155
void FUN_1414d7140(hkResult* result, void* allocator, void** ppData, uint32_t capacity, uint32_t itemSize);
}

// src: PDB 1.10.155
struct hkArrayBase_hkbLayerGenerator_LayerInternalState {
    void* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// hkArrayBase<hkbLayerGenerator::LayerInternalState>::_setSize  // src: PC_PDB_2019 0x141eec410
void FUN_141eec410(hkArrayBase_hkbLayerGenerator_LayerInternalState* thisPtr, hkMemoryAllocator& alloc, int n)
{
    int capacity = thisPtr->m_capacityAndFlags & 0x3FFFFFFF;
    if (capacity < n) {
        int doubled = capacity * 2;
        int newCapacity = n;
        if (n < doubled)
            newCapacity = doubled;
        hkResult result;
        FUN_1414d7140(&result, &alloc, &thisPtr->m_data, newCapacity, 16);
    }
    thisPtr->m_size = n;
}
}   // namespace f4m_141eec410

// @f4 0x141eec4a0
namespace f4m_141eec4a0 {
// src: PC_PDB_2019 0x140060630 (twin 0x141eec4a0)

struct hkMemoryAllocator_141eec4a0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141eec4a0 {
    uint64_t f;
};

template <typename T>
struct hkArray_141eec4a0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141eec4a0*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141eec4a0<Elem_141eec4a0>;
}   // namespace f4m_141eec4a0

// @f4 0x141eec510
namespace f4m_141eec510 {
// FUN_141eec510: appends an 8-byte element to an array, growing the buffer through the container allocator first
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

    void FUN_141eec510(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void FUN_1414d7200(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::FUN_141eec510(const T& t)
{
    if (m_size == getCapacity())
        FUN_1414d7200(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template void hkArray<uint64_t>::FUN_141eec510(const uint64_t& t);
}   // namespace f4m_141eec510

// @f4 0x141eec570
namespace f4m_141eec570 {
class hkMemoryAllocator;
extern hkMemoryAllocator DAT_14382a4d0;

class hkContainerHeapAllocator;

enum hkResultEnum
{
    HK_SUCCESS
};

struct hkResult
{
    hkResult(hkResultEnum result) : m_enum(result) {}
    hkResultEnum m_enum;
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& allocator, void* array, int capacity, int elementSize);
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
    hkResult reserveExactly(int size);
};

class hkbLayer;

// src: PC_PDB_2019 0x141eec570
template <>
hkResult hkArray<hkbLayer*, hkContainerHeapAllocator>::reserveExactly(int size)
{
    const int capacityMask = 0x3fffffff;
    if ((m_capacityAndFlags & capacityMask) < size)
        return hkArrayUtil::_reserve(DAT_14382a4d0, this, size, sizeof(hkbLayer*));
    return HK_SUCCESS;
}
}   // namespace f4m_141eec570

// @f4 0x141eec5c0
namespace f4m_141eec5c0 {
class hkMemoryAllocator;
extern hkMemoryAllocator DAT_14382a4d0;

class hkContainerHeapAllocator;

enum hkResultEnum
{
    HK_SUCCESS
};

struct hkResult
{
    hkResult(hkResultEnum result) : m_enum(result) {}
    hkResultEnum m_enum;
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& allocator, void* array, int capacity, int elementSize);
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
    hkResult reserveExactly(int size);
};

class hkbLayerGenerator { public: struct LayerInternalState; };

// src: PC_PDB_2019 0x141eec5c0
template <>
hkResult hkArray<hkbLayerGenerator::LayerInternalState, hkContainerHeapAllocator>::reserveExactly(int size)
{
    const int capacityMask = 0x3fffffff;
    const int elementSize = 16;
    if ((m_capacityAndFlags & capacityMask) < size)
        return hkArrayUtil::_reserve(DAT_14382a4d0, this, size, elementSize);
    return HK_SUCCESS;
}
}   // namespace f4m_141eec5c0

// @f4 0x141eec610
namespace f4m_141eec610 {
struct hkResult
{
    hkResult() {}
    int m_enum;
};

class hkMemoryAllocator;
class hkbLayer;
struct hkContainerHeapAllocator {};

extern hkMemoryAllocator DAT_14382a4d0;

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int capacity, int sizeElem);
};

template <class T, class Allocator>
struct hkArray
{
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }

    void _setSize(int n)
    {
        int cap = getCapacity();
        if (cap < n)
        {
            int cap2 = 2 * cap;
            int newCap = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(DAT_14382a4d0, this, newCap, sizeof(T));
        }
    }

    void setSize(int size, const T& fill);

    T* m_data;                  // 0x00
    int m_size;                 // 0x08
    int m_capacityAndFlags;     // 0x0c
};

// src: PC_PDB_2019 0x141eec610
template <class T, class Allocator>
void hkArray<T, Allocator>::setSize(int size, const T& fill)
{
    _setSize(size);
    int old = m_size;
    int diff = size - old;
    T* p = m_data + old;
    for (int i = 0; i < diff; ++i)
        p[i] = fill;
    m_size = size;
}

template void hkArray<hkbLayer*, hkContainerHeapAllocator>::setSize(int, hkbLayer* const&);
}   // namespace f4m_141eec610

// @f4 0x141eec6b0
namespace f4m_141eec6b0 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator DAT_14382a4d0;
struct Alloc_141eec6b0 {
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};
struct Elem_141eec6b0 {
    uint8_t unk00[16];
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

// src: PC_PDB_2019 0x141eec6b0
template <>
void hkArray<Elem_141eec6b0, Alloc_141eec6b0>::setSize(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(Alloc_141eec6b0::get(), this, newCap, static_cast<int>(sizeof(Elem_141eec6b0)));
    }
    m_size = n;
}
}   // namespace f4m_141eec6b0

// @f4 0x141eec710
#pragma push_macro("HK_FORCE_INLINE")
namespace f4m_141eec710 {
// Havok's forced inlining.  src: modding community (Havok headers)
#define HK_FORCE_INLINE __forceinline

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's allocator interface.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator {
public:
    // Slot order: src: reasoned (blockAlloc is slot 1)
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* block, int numBytes);
};
// hkContainerHeapAllocator::s_alloc  // src: reasoned (the allocator hkArray grows through)
extern hkMemoryAllocator DAT_14382a4d0;
// The allocator Havok containers use.  src: modding community (Buffout 4 PDB)
struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};
// The result of a Havok operation.  src: modding community (Buffout 4 PDB)
enum hkResultEnum { HK_SUCCESS = 0, HK_FAILURE = 1 };
struct hkResult {
    hkResult(hkResultEnum b) : m_enum(b) {}
    hkResultEnum m_enum;
};
// Havok's untyped array helpers.  src: modding community (Buffout 4 PDB)
struct hkArrayUtil {
    // src: PC_PDB_2019 (bound name)
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
    // src: PC_PDB_2019 (bound name)
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};
// The thread-local slot of the thread's memory router.  src: reasoned
extern unsigned long DAT_145b02960;
// The allocators of one thread.  src: modding community (Buffout 4 PDB)
class hkMemoryRouter {
public:
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(DAT_145b02960)); }
    hkMemoryAllocator& heap() { return *m_heap; }
    // The stack, temp and solver allocators before the heap.  src: reasoned
    uint8_t pad00[0x58];
    hkMemoryAllocator* m_heap;
};

// The base of Havok's reference-counted objects.  src: modding community (Buffout 4 PDB)
class hkReferencedObject {
public:
    // Slot order: src: reasoned (deleteThisReferencedObject is slot 3)
    virtual ~hkReferencedObject();
    // A new object holds one reference and has no size of its own until the heap gives one.  src: reasoned
    HK_FORCE_INLINE hkReferencedObject() : m_memSizeAndRefCount(0xffff0001) {}
    virtual void* getClassType();
    virtual void* __first_virtual_table_function__();
    virtual void deleteThisReferencedObject();

    // Havok objects come from the thread's heap.  src: reasoned
    void* operator new(size_t numBytes) { return hkMemoryRouter::getInstance().heap().blockAlloc((int)numBytes); }

    // Adds one reference (the count is the low 16 bits; objects with no size are static and never counted).
    // src: reasoned
    HK_FORCE_INLINE void addReference()
    {
        if (m_memSize != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, newValue, oldValue) != oldValue);
        }
    }
    // Drops one reference.  src: reasoned
    HK_FORCE_INLINE void removeReference()
    {
        if (m_memSize != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((newValue & 0xFFFF) == 0) {
                deleteThisReferencedObject();
            }
        }
    }

    union {
        long m_memSizeAndRefCount;
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSize;
        };
    };
};

// A counted reference to a Havok object.  src: modding community (Buffout 4 PDB)
template <class T>
class hkRefPtr {
public:
    hkRefPtr() : m_pntr(0) {}
    HK_FORCE_INLINE hkRefPtr(T* e)
    {
        if (e)
            e->addReference();
        m_pntr = e;
    }
    HK_FORCE_INLINE hkRefPtr(const hkRefPtr& rp)
    {
        if (rp.m_pntr)
            rp.m_pntr->addReference();
        m_pntr = rp.m_pntr;
    }
    HK_FORCE_INLINE hkRefPtr& operator=(T* e)
    {
        if (e)
            e->addReference();
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = e;
        return *this;
    }
    HK_FORCE_INLINE hkRefPtr& operator=(const hkRefPtr& rp)
    {
        if (rp.m_pntr)
            rp.m_pntr->addReference();
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = rp.m_pntr;
        return *this;
    }
    HK_FORCE_INLINE void setAndDontIncrementRefCount(T* e)
    {
        if (m_pntr && m_pntr != e)
            m_pntr->removeReference();
        m_pntr = e;
    }
    T* val() const { return m_pntr; }
    T* operator->() const { return m_pntr; }
    operator T*() const { return m_pntr; }
    T* m_pntr;
};

class hkbVariableBindingSet : public hkReferencedObject {
};
// An object whose properties can be bound to behavior variables.  src: modding community (Buffout 4 PDB)
class hkbBindable : public hkReferencedObject {
public:
    hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;  // +10
    uint8_t m_cachedBindables[0x10];                       // +18
    bool m_areBindablesCached;                             // +28
    bool m_hasEnableChanges;                               // +29
};
// A node of a behavior graph.  src: modding community (Buffout 4 PDB)
// The kinds of behavior nodes.  src: modding community (Havok headers)
enum hkbNodeType {
    HKB_NODE_TYPE_INVALID = 0,
    HKB_NODE_TYPE_FIRST_GENERATOR = 1,
    HKB_NODE_TYPE_BEHAVIOR_GRAPH = HKB_NODE_TYPE_FIRST_GENERATOR,
    // src: reasoned (the value the constructor passes)
    HKB_NODE_TYPE_LOOK_AT_MODIFIER = 0x50
};
class hkbNode : public hkbBindable {
public:
    // src: PC_PDB_2019 (bound name)
    hkbNode(hkbNodeType nodeType);
protected:
    // src: PC_PDB_2019 (bound name)
    hkbNode(const hkbNode& other);
public:
    uint64_t m_userData;    // +30
    const char* m_name;     // +38
    uint8_t pad40[0x10];
};
// A node that changes the pose or the character.  src: modding community (Buffout 4 PDB)
class hkbModifier : public hkbNode {
protected:
    hkbModifier(const hkbModifier& other) : hkbNode(other), m_enable(other.m_enable) {}
    HK_FORCE_INLINE hkbModifier(hkbNodeType nodeType) : hkbNode(nodeType), m_enable(true) {}
public:
    bool m_enable;          // +50
};
// A list of bones.  src: modding community (Buffout 4 PDB)
class hkbBoneIndexArray : public hkbBindable {
public:
    // src: PC_PDB_2019 (bound name)
    hkbBoneIndexArray(const hkbBoneIndexArray& other);
    uint8_t m_boneIndices[0x10];
};
// Havok's four-float vector.  src: modding community (Buffout 4 PDB)
class hkVector4f {
public:
    HK_FORCE_INLINE hkVector4f() {}
    HK_FORCE_INLINE hkVector4f(const hkVector4f& v) { m_quad = v.m_quad; }
    HK_FORCE_INLINE hkVector4f(float x, float y, float z, float w) : m_quad(_mm_setr_ps(x, y, z, w)) {}
    HK_FORCE_INLINE void operator=(const hkVector4f& v) { m_quad = v.m_quad; }
    __m128 m_quad;
};
// Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T, class Allocator = hkContainerHeapAllocator>
class hkArray {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };
    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    int getSize() const { return m_size; }
    T& operator[](int i) { return m_data[i]; }
    const T& operator[](int i) const { return m_data[i]; }
    HK_FORCE_INLINE void reserve(int n)
    {
        if (getCapacity() < n)
            hkArrayUtil::_reserve(Allocator::get(), &m_data, n, sizeof(T));
    }
    HK_FORCE_INLINE void pushBack(const T& t)
    {
        if (m_size == getCapacity())
            hkArrayUtil::_reserveMore(Allocator::get(), &m_data, sizeof(T));
        m_data[m_size++] = t;
    }
    // Assigns the overlapping elements and copy-constructs the rest.  src: reasoned
    HK_FORCE_INLINE hkArray& operator=(const hkArray& a)
    {
        const int n = a.m_size;
        const int numAssigned = n > m_size ? m_size : n;
        if (getCapacity() < n) {
            int capacity = 2 * getCapacity();
            hkArrayUtil::_reserve(Allocator::get(), &m_data, n < capacity ? capacity : n, sizeof(T));
        }
        copy(m_data, a.m_data, numAssigned);
        copyConstruct(m_data + numAssigned, a.m_data + numAssigned, n - numAssigned);
        m_size = n;
        return *this;
    }
    static HK_FORCE_INLINE void copy(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
            dst[i] = src[i];
    }
    static HK_FORCE_INLINE void copyConstruct(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
            new (dst + i) T(src[i]);
    }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
// How a generator's bones are split between partitions.  src: modding community (Buffout 4 PDB)
class hkbGeneratorPartitionInfo {
public:
    // src: PC_PDB_2019 (bound name)
    hkbGeneratorPartitionInfo();
    uint8_t pad00[0x28];
};
// A node that makes a pose.  src: modding community (Buffout 4 PDB)
class hkbGenerator : public hkbNode {
protected:
    hkbGenerator(const hkbGenerator& other) : hkbNode(other), m_syncInfo(0) {}
    HK_FORCE_INLINE hkbGenerator(hkbNodeType nodeType) : hkbNode(nodeType), m_syncInfo(0) {}
public:
    hkbGeneratorPartitionInfo m_partitionInfo;  // +50
    void* m_syncInfo;                           // +78
    uint64_t pad80;
};
// Havok's one-byte boolean.  src: modding community (Buffout 4 PDB)
class hkBool {
public:
    HK_FORCE_INLINE hkBool() {}
    HK_FORCE_INLINE hkBool(bool b) { m_bool = static_cast<char>(b); }
    HK_FORCE_INLINE operator bool() const { return m_bool != 0; }
    char m_bool;
};
// Havok's enum stored in a smaller integer.  src: modding community (Havok headers)
template <typename ENUM, typename STORAGE>
class hkEnum {
public:
    HK_FORCE_INLINE hkEnum() {}
    HK_FORCE_INLINE hkEnum(ENUM e) { m_storage = static_cast<STORAGE>(e); }
    STORAGE m_storage;
};
// hkVector4f zero constant (g_vectorfConstants[HK_QUADREAL_0])  // src: reasoned (four zeros)
extern const hkVector4f DAT_143828470;

// Turns the head and neck toward a target.  src: PC_PDB_2019 (class name, field names and types of 0x141eec710)
class hkbLookAtModifier : public hkbModifier {
public:
    hkbLookAtModifier();

    hkVector4f m_targetWS;                 // +60
    hkVector4f m_headForwardLS;            // +70
    hkVector4f m_neckForwardLS;            // +80
    hkVector4f m_neckRightLS;              // +90
    hkVector4f m_eyePositionHS;            // +A0
    float m_newTargetGain;                 // +B0
    float m_onGain;                        // +B4
    float m_offGain;                       // +B8
    float m_limitAngleDegrees;             // +BC
    float m_limitAngleLeft;                // +C0
    float m_limitAngleRight;               // +C4
    float m_limitAngleUp;                  // +C8
    float m_limitAngleDown;                // +CC
    short m_headIndex;                     // +D0
    short m_neckIndex;                     // +D2
    hkBool m_isOn;                         // +D4
    hkBool m_individualLimitsOn;           // +D5
    hkBool m_isTargetInsideLimitCone;      // +D6
    hkVector4f m_lookAtLastTargetWS;       // +E0
    float m_lookAtWeight;                  // +F0
};

// Sets the default look-at: head and neck forward along +Y, neck right along +X, limits of 45 degrees.
// src: PC_PDB_2019 0x141eec710
hkbLookAtModifier::hkbLookAtModifier() :
    hkbModifier(HKB_NODE_TYPE_LOOK_AT_MODIFIER), m_targetWS(DAT_143828470), m_headForwardLS(0.0f, 1.0f, 0.0f, 0.0f),
    m_neckForwardLS(0.0f, 1.0f, 0.0f, 0.0f), m_neckRightLS(1.0f, 0.0f, 0.0f, 0.0f), m_eyePositionHS(0.0f, 0.0f, 0.0f, 0.0f),
    m_newTargetGain(0.2f), m_onGain(0.05f), m_offGain(0.05f), m_limitAngleDegrees(45.0f), m_limitAngleLeft(90.0f),
    m_limitAngleRight(-90.0f), m_limitAngleUp(30.0f), m_limitAngleDown(-30.0f), m_headIndex(-1), m_neckIndex(-1),
    m_isOn(true), m_individualLimitsOn(false), m_isTargetInsideLimitCone(false), m_lookAtLastTargetWS(DAT_143828470),
    m_lookAtWeight(0.0f)
{
}
}   // namespace f4m_141eec710
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x141eec800
namespace f4m_141eec800 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x50];
    unsigned char m50; // +0x50
    uint8_t pad51[0xf];
    unsigned char m60; // +0x60
};

struct Object2
{
    void* m0; // +0x0
    uint8_t pad8[0x48];
    unsigned char m50; // +0x50
    uint8_t pad51[0xf];
    unsigned char m60; // +0x60
    uint8_t pad61[0x75];
    unsigned char md6; // +0xd6
    uint8_t padd7[0x9];
    __m128 me0; // +0xe0
    int mf0; // +0xf0
};


extern __m128 DAT_143828470;
extern unsigned char DAT_142def588[];
extern unsigned char DAT_142e9f9c8[];
void FUN_1416550a0(void*, void*, int);
void FUN_1418bb5a0(void*, void*);

void* FUN_141eec800(Object2* apArg1, Object* apArg2)
{
    FUN_1418bb5a0(apArg1, apArg2);
    apArg1->m0 = DAT_142def588;
    apArg1->m50 = apArg2->m50;
    apArg1->m0 = DAT_142e9f9c8;
    (&apArg1->md6)[0] = 0;
    apArg1->me0 = DAT_143828470;
    (&apArg1->mf0)[0] = 0;
    FUN_1416550a0(&apArg1->m60, &apArg2->m60, 0x76);
    return apArg1;
}
}   // namespace f4m_141eec800

// @f4 0x141eec880
namespace f4m_141eec880 {
// Havok behavior types. The shared headers do not declare them.
// src: PC_PDB_2019 0x141eec880

class hkVector4f
{
public:
    void setZero() { m_quad = _mm_setzero_ps(); }

    __m128 m_quad; // 0x00
};

class hkBool
{
public:
    hkBool() : m_bool(0) {}
    hkBool(bool b) : m_bool(b ? 1 : 0) {}
    hkBool& operator=(bool b)
    {
        m_bool = b ? 1 : 0;
        return *this;
    }

    char m_bool; // 0x00
};

class hkbContext
{
};

class hkbModifier
{
public:
    virtual ~hkbModifier();

private:
    char m_modifierData[0x58]; // 0x08
};

class hkbLookAtModifier : public hkbModifier
{
public:
    virtual void activate(const hkbContext& context);

private:
    hkVector4f m_targetWS;            // 0x60
    hkVector4f m_headForwardLS;       // 0x70
    hkVector4f m_neckForwardLS;       // 0x80
    hkVector4f m_neckRightLS;         // 0x90
    hkVector4f m_eyePositionHS;       // 0xa0
    float m_newTargetGain;            // 0xb0
    float m_onGain;                   // 0xb4
    float m_offGain;                  // 0xb8
    float m_limitAngleDegrees;        // 0xbc
    float m_limitAngleLeft;           // 0xc0
    float m_limitAngleRight;          // 0xc4
    float m_limitAngleUp;             // 0xc8
    float m_limitAngleDown;           // 0xcc
    short m_headIndex;                // 0xd0
    short m_neckIndex;                // 0xd2
    hkBool m_isOn;                    // 0xd4
    hkBool m_individualLimitsOn;      // 0xd5
    hkBool m_isTargetInsideLimitCone; // 0xd6
    hkVector4f m_lookAtLastTargetWS;  // 0xe0
    float m_lookAtWeight;             // 0xf0
};

void hkbLookAtModifier::activate(const hkbContext& context)
{
    m_lookAtWeight = 0.0f;
    m_lookAtLastTargetWS.m_quad = _mm_setzero_ps();
    m_isTargetInsideLimitCone = false;
}
}   // namespace f4m_141eec880

// @f4 0x141eec8b0
namespace f4m_141eec8b0 {
struct Object_141eec8b0
{
    uint8_t unk00[0x10];       
    void* unk10;               
    uint8_t unk18[0xb8];       
    int16_t headIndex;         
    int16_t neckIndex;         
};

extern char DAT_142ddcb28[];
extern char DAT_142dde4f0[];
extern char DAT_142e9fab8;

void* FUN_1419b65e0(void* object, const char* name);
void FUN_1414b01e0(void* target, void* data);

bool FUN_141eec8b0(Object_141eec8b0* object, void* unused, void* target)
{
    void* lookup = object->unk10;

    bool head = (object->headIndex >= 0) ||
                (lookup != 0 && FUN_1419b65e0(lookup, DAT_142ddcb28) != 0);

    bool neck = (object->neckIndex >= 0) ||
                (lookup != 0 && FUN_1419b65e0(lookup, DAT_142dde4f0) != 0);

    if (head + neck < 2)
    {
        FUN_1414b01e0(target, &DAT_142e9fab8);
        return false;
    }
    return true;
}
}   // namespace f4m_141eec8b0

// @f4 0x141eec960
namespace f4m_141eec960 {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void FUN_141eec800(uint64_t, uint64_t);

void FUN_141eec960(uint64_t argument1)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
  value1 = ((Callback2R)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x100));
  if (value1 == 0) {
    return;
  }
  FUN_141eec800((uint64_t)(value1), (uint64_t)(argument1));
  return;
}
}   // namespace f4m_141eec960

// @f4 0x141eec9b0
namespace f4m_141eec9b0 {
extern uint32_t DAT_145b02f18;
extern uint8_t DAT_142c630d0;

void FUN_141fd1c90(void* first, void* second, void* third, float factor);

struct ProfileEntry_141eec9b0 {
    const void* name;                     
    uint32_t time;                        
    uint32_t unk0c;                       
};

struct ProfileBuffer_141eec9b0 {
    uint64_t unk00;                       
    ProfileEntry_141eec9b0* cursor;       
    uint64_t unk10;                       
    ProfileEntry_141eec9b0* end;          
};

static inline void PushProfile_141eec9b0(ProfileBuffer_141eec9b0* buffer, const void* name)
{
    ProfileEntry_141eec9b0* cursor = buffer->cursor;
    if (cursor < buffer->end) {
        cursor->name = name;
        cursor->time = (uint32_t)__rdtsc();
        buffer->cursor = cursor + 1;
    }
}

struct Inner_141eec9b0 {
    uint8_t unk00[0x20];                  
    void* unk20;                          
};

struct Middle_141eec9b0 {
    uint8_t unk00[0x78];                  
    Inner_141eec9b0* unk78;               
};

struct Outer_141eec9b0 {
    Middle_141eec9b0* unk00;              
};

void FUN_141eec9b0(void* first, Outer_141eec9b0* second, void* third)
{
    ProfileBuffer_141eec9b0* buffer = (ProfileBuffer_141eec9b0*)TlsGetValue(DAT_145b02f18);
    PushProfile_141eec9b0(buffer, "TtLookAtModifier");

    FUN_141fd1c90(first, second->unk00->unk78->unk20, third, 0.0f);

    buffer = (ProfileBuffer_141eec9b0*)TlsGetValue(DAT_145b02f18);
    PushProfile_141eec9b0(buffer, &DAT_142c630d0);
}
}   // namespace f4m_141eec9b0

// @f4 0x141eeca70
namespace f4m_141eeca70 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x8];
    Object2* m8; // +0x8
    uint8_t pad10[0x8];
    void* m18; // +0x18
};

struct Object2
{
    const char* m0; // +0x0
    int m8; // +0x8
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
};

struct Object3
{
    Object4* m0; // +0x0
};

struct Object4
{
    uint8_t pad0[0x78];
    Object5* m78; // +0x78
};

struct Object5
{
    uint8_t pad0[0x20];
    void* m20; // +0x20
};


extern int DAT_145b02f18;
void* FUN_141fd1c90(void*, void*, void*, float);
extern "C" __declspec(dllimport) Object* __stdcall TlsGetValue(int);

void FUN_141eeca70(void* apArg1, Object3* apArg2, void* apArg3, float apArg4)
{
    Object* result = (Object*)TlsGetValue(DAT_145b02f18);
    if ((void*)result->m8 < (void*)result->m18)
    {
        Object2* value2 = result->m8;
        result->m8->m0 = "TtLookAtModifier";
        value2->m8 = (int)__rdtsc();
        result->m8 = (Object2*)&value2->m10;
    }
    FUN_141fd1c90(apArg1, apArg2->m0->m78->m20, apArg3, apArg4);
    Object* result3 = (Object*)TlsGetValue(DAT_145b02f18);
    if ((void*)result3->m8 < (void*)result3->m18)
    {
        Object2* value5 = result3->m8;
        result3->m8->m0 = "Et";
        value5->m8 = (int)__rdtsc();
        result3->m8 = (Object2*)&value5->m10;
    }
}
}   // namespace f4m_141eeca70

// @f4 0x141eecb40
namespace f4m_141eecb40 {
// src: PC_PDB_2019 0x141eecb40

// Passed by value to constructors of Havok objects that are being read from a
// file, so that they can tell loading from ordinary construction.
class hkFinishLoadedObjectFlag
{
public:
    int m_finishing;
};

// Tells the behavior graph which kind of node this is.
enum hkbNodeType : unsigned char
{
    HKB_NODE_TYPE_LOOK_AT_MODIFIER = 0x50
};

class hkStringPtr
{
public:
    hkStringPtr(hkFinishLoadedObjectFlag flag);

    void* m_data;
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void getClassType();

    unsigned int m_referenceCount;    // 0x08
    unsigned int m_memSizeAndFlags;   // 0x0c
};

class hkbBindable : public hkReferencedObject
{
public:
    void* m_variableBindingSet;        // 0x10
    void* m_bindingData;               // 0x18
    int m_numBindings;                 // 0x20
    int m_bindingCapacityAndFlags;     // 0x24
    bool m_areBindingsFinalized;       // 0x28
};

class hkbNode : public hkbBindable
{
public:
    hkbNode(hkFinishLoadedObjectFlag flag);

    unsigned __int64 m_userData;       // 0x30
    hkStringPtr m_name;                // 0x38
    unsigned short m_id;               // 0x40
    signed char m_cloneState;          // 0x42
    hkbNodeType m_type;                // 0x43
    void* m_nodeInfo;                  // 0x48
};

class hkbModifier : public hkbNode
{
public:
    hkbModifier(hkFinishLoadedObjectFlag flag) : hkbNode(flag) {}
};

class hkbLookAtModifier : public hkbModifier
{
public:
    hkbLookAtModifier(hkFinishLoadedObjectFlag flag);
};

hkbLookAtModifier::hkbLookAtModifier(hkFinishLoadedObjectFlag flag)
    : hkbModifier(flag)
{
    // A loaded modifier has to be tagged with its type again.
    if (flag.m_finishing)
        m_type = HKB_NODE_TYPE_LOOK_AT_MODIFIER;
}
}   // namespace f4m_141eecb40

// @f4 0x141eecb80
namespace f4m_141eecb80 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t DAT_145b02960;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void FUN_141eecb80(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(DAT_145b02960));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141eecb80

// @f4 0x141eecbb0
namespace f4m_141eecbb0 {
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

void FUN_141eecbb0(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141eecbb0

// @f4 0x141eecc00
namespace f4m_141eecc00 {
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

hkObj* target_141eecc00(hkObj* self, uint32_t flags) {
    FUN_14171ccb0(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x100 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141eecc00
