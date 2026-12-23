// src/f4staging/f4blk_1414e0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <windows.h>
#include <cstdint>
#include <intrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x1414e3020
namespace f4m_1414e3020 {
// hknpSparseCompactMap<unsigned short>: maps a 16-bit primary key to an index and
// carries a secondary key alongside every value.
// src: PC_PDB_2019 0x1414e3020

template <typename T>
class hkArray
{
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}
};

template <typename T>
class hknpSparseCompactMap
{
public:
    unsigned int m_secondaryKeyMask;      // 0x00
    unsigned int m_sencondaryKeyBits;     // 0x04
    hkArray<T> m_primaryKeyToIndex;       // 0x08
    hkArray<T> m_valueAndSecondaryKeys;   // 0x18

    hknpSparseCompactMap();
};

hknpSparseCompactMap<unsigned short>::hknpSparseCompactMap()
{
    m_secondaryKeyMask = 0xffffffff;
    m_sencondaryKeyBits = 0;
}
}   // namespace f4m_1414e3020

// @f4 0x1414e3050
namespace f4m_1414e3050 {
// src: PC_PDB_2019 0x1414e3050

// The Havok in-place array and the string built on it are not part of the shared headers, so
// the part of them this constructor needs is declared here.

// The allocator the array would use once it grows past the in-place storage.
class hkContainerTempAllocator
{
};

// An array whose first N elements live inside the object itself. The top bit of the capacity
// word says the storage is still the in-place one.
template <class T, int N, class Alloc>
class hkInplaceArray
{
public:
    hkInplaceArray(int aSize, const T& aFill)
    {
        m_capacityAndFlags = (int)(N | 0x80000000u);
        m_size = aSize;
        m_data = m_localStore;
        for (int i = 0; i < aSize; ++i)
            m_localStore[i] = aFill;
    }

    T* m_data;                  // 0x00
    int m_size;                 // 0x08
    int m_capacityAndFlags;     // 0x0c
    T m_localStore[N];          // 0x10
};

// A string that keeps short contents in the object and moves to the heap once it outgrows it.
class hkStringBuf
{
public:
    hkStringBuf();

    hkInplaceArray<char, 128, hkContainerTempAllocator> m_string;   // 0x00
};

// An empty string: a single terminator in the in-place buffer.
hkStringBuf::hkStringBuf()
    : m_string(1, 0)
{
}
}   // namespace f4m_1414e3050

// @f4 0x1414e3070
namespace f4m_1414e3070 {
class Object_1414e3070 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern Object_1414e3070 DAT_14382a4c8;

struct ByteBuffer_1414e3070 {
    void* data;
    uint32_t field08;
    int32_t count;
};

void FUN_1414e3070(ByteBuffer_1414e3070* buffer)
{
    int32_t count = buffer->count;
    buffer->field08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff);
        Object_1414e3070* allocator = &DAT_14382a4c8;
        allocator->unk20(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_1414e3070

// @f4 0x1414e30d0
namespace f4m_1414e30d0 {
// The heap every array's block comes from: an object with a virtual free entry.
class Object_1414e30d0 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern uint32_t DAT_14382a4d0;

// An array of pointers: its block, the number in use, and the capacity with its flag bits.
struct PointerArray_1414e30d0 {
    void** data;
    uint32_t size;
    int32_t capacityAndFlags;
};

// Empties the array, frees its block when the array owns it, and marks it as owning nothing.
void FUN_1414e30d0(PointerArray_1414e30d0* array)
{
    int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(capacityAndFlags & 0x3fffffff) * sizeof(void*);
        Object_1414e30d0* allocator = reinterpret_cast<Object_1414e30d0*>(&DAT_14382a4d0);
        allocator->unk20(array->data, bytes);
    }
    array->data = 0;
    array->capacityAndFlags = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_1414e30d0

// @f4 0x1414e3140
namespace f4m_1414e3140 {
// addr: 0x1416dd8e0
// src: reasoned from disassembly

class Allocator_1416dd8e0 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern Allocator_1416dd8e0 DAT_14382a4c8;

struct ByteBuffer_1416dd8e0 {
    void* data;
    uint32_t field08;
    int32_t count;
};

void FUN_1414e3140(ByteBuffer_1416dd8e0* buffer)
{
    int32_t count = buffer->count;
    buffer->field08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff);
        Allocator_1416dd8e0* allocator = &DAT_14382a4c8;
        allocator->unk20(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_1414e3140

// @f4 0x1414e31a0
namespace f4m_1414e31a0 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator DAT_14382a4c8;   // hkContainerTempAllocator::s_alloc
struct hkContainerTempAllocator { static hkMemoryAllocator& get() { return DAT_14382a4c8; } };
template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    ~hkArray() {
        this->m_size = 0;
        releaseMemory();
    }
    void releaseMemory() {
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(this->m_data, this->getCapacity() * sizeof(T));
        this->m_data = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
};
template <typename T, int N, typename Allocator>
class hkInplaceArray : public hkArray<T, Allocator> {
public:
    ~hkInplaceArray() {}
    T m_storage[N];
};
class hkStringBuf {
public:
    ~hkStringBuf();
    hkInplaceArray<char, 128, hkContainerTempAllocator> m_string;
};

// src: PC_PDB_2019 0x1414e31a0
hkStringBuf::~hkStringBuf() {
}
}   // namespace f4m_1414e31a0

// @f4 0x1414e3200
namespace f4m_1414e3200 {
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

void FUN_1414e3200(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_1414e3200

// @f4 0x1414e3270
namespace f4m_1414e3270 {
struct Object_1414e3270
{
    uint64_t unk00;
    uint16_t unk08;
    uint16_t allocSize;   
    uint8_t unk0c[0x24];
    uint64_t unk30;
};

struct Allocator_1414e3270
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* ptr, uint32_t size);
};

struct TlsBlock_1414e3270
{
    uint8_t unk00[0x58];
    Allocator_1414e3270* allocator;   
};

extern uint32_t DAT_145b02960;

void FUN_14005e780(void* member);
void FUN_1414d8570(Object_1414e3270* object);

Object_1414e3270* FUN_1414e3270(Object_1414e3270* object, unsigned int deleteFlags)
{
    FUN_14005e780(&object->unk30);
    FUN_1414d8570(object);

    if (deleteFlags & 1)
    {
        uint32_t size = 0x60;
        if (object->allocSize != 0xffff)
            size = object->allocSize;

        TlsBlock_1414e3270* tls = (TlsBlock_1414e3270*)TlsGetValue(DAT_145b02960);
        tls->allocator->unk10(object, size);
    }

    return object;
}
}   // namespace f4m_1414e3270

// @f4 0x1414e32e0
namespace f4m_1414e32e0 {
class Object_1414e32e0 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

struct ValueBuffer_1414e32e0 {
    void* data;
    uint32_t unk08;
    int32_t count;
};

void FUN_1414e32e0(ValueBuffer_1414e32e0* buffer, Object_1414e32e0* allocator)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        allocator->unk20(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_1414e32e0

// @f4 0x1414e3340
namespace f4m_1414e3340 {
// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and hkArray.inl,
// Common/Base/Container/Array/hkArrayUtil.h
// src: PC_PDB_2019 0x1414e3340 (struct hknpSparseCompactMapUtil::Entry & hkArrayBase<struct hknpSparseCompactMapUtil::Entry>::_expandOne(class hkMemoryAllocator &)); 0x1414d7200 (hkArrayUtil::_reserveMore)

class hknpSparseCompactMapUtil
{
public:
    struct Entry
    {
        uint8_t unknown000[0x8];
    };
};

class hkMemoryAllocator;

struct hkArrayUtil
{
    static void _reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);
};

template <typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = int(0x3FFFFFFF) };

    int getCapacity() const { return (m_capacityAndFlags & static_cast<int>(CAPACITY_MASK)); }
    T& _expandOne(hkMemoryAllocator& alloc);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T>
T& hkArrayBase<T>::_expandOne(hkMemoryAllocator& alloc)
{
    if (m_size == getCapacity())
    {
        hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
    }
    return m_data[m_size++];
}

template hknpSparseCompactMapUtil::Entry& hkArrayBase<hknpSparseCompactMapUtil::Entry>::_expandOne(hkMemoryAllocator& alloc);
}   // namespace f4m_1414e3340

// @f4 0x1414e3390
namespace f4m_1414e3390 {
struct HashSlot_1414e1450;
struct HashTable_1414e1450;

struct HashSlot_1414e3390
{
    uint32_t value;
};

struct HashTable_1414e3390
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void FUN_1414d7140(HashSlot_1414e1450*,void*,HashTable_1414e1450*,int,int);

HashSlot_1414e3390* FUN_1414e3390(HashTable_1414e3390* table, HashSlot_1414e3390* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        FUN_1414d7140((HashSlot_1414e1450*)slot, key, (HashTable_1414e1450*)table, capacity, 2);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_1414e3390

// @f4 0x1414e33e0
namespace f4m_1414e33e0 {
struct HashSlot_1414e1450;
struct HashTable_1414e1450;

struct HashSlot_1414e33e0
{
    uint32_t value;
};

struct HashTable_1414e33e0
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void FUN_1414d7140(HashSlot_1414e1450*,void*,HashTable_1414e1450*,int,int);

HashSlot_1414e33e0* FUN_1414e33e0(HashTable_1414e33e0* table, HashSlot_1414e33e0* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        FUN_1414d7140((HashSlot_1414e1450*)slot, key, (HashTable_1414e1450*)table, capacity, 8);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_1414e33e0

// @f4 0x1414e3430
namespace f4m_1414e3430 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem_1414e3430 {
    uint8_t unk00[1];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    void _setSize(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x1414e3430
template <>
void hkArrayBase<Elem_1414e3430>::_setSize(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem_1414e3430)));
    }
    m_size = n;
}
}   // namespace f4m_1414e3430

// @f4 0x1414e3700
namespace f4m_1414e3700 {
// addr: 0x1416dd8e0
// src: reasoned from disassembly

class Allocator_1416dd8e0 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern Allocator_1416dd8e0 DAT_14382a4c8;

struct ByteBuffer_1416dd8e0 {
    void* data;
    uint32_t field08;
    int32_t count;
};

void FUN_1414e3700(ByteBuffer_1416dd8e0* buffer)
{
    int32_t count = buffer->count;
    buffer->field08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff);
        Allocator_1416dd8e0* allocator = &DAT_14382a4c8;
        allocator->unk20(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_1414e3700

// @f4 0x1414e3760
namespace f4m_1414e3760 {
// src: PC_PDB_2019 0x140060630 (twin 0x1414e3760)

struct hkMemoryAllocator_1414e3760 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_1414e3760 {
    uint64_t f;
};

template <typename T>
struct hkArray_1414e3760 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1414e3760*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1414e3760<Elem_1414e3760>;
}   // namespace f4m_1414e3760

// @f4 0x1414e37c0
namespace f4m_1414e37c0 {
struct QwordArray_1414e37c0 {
    uint64_t* data;     
    int32_t size;       
    uint32_t flags;     
};

extern uint32_t DAT_14382a4d0;

void FUN_1414d7200(void* lockBase, QwordArray_1414e37c0* array, uint32_t itemSize);

uint64_t* FUN_1414e37c0(QwordArray_1414e37c0* array)
{
    if (array->size == (int32_t)(array->flags & 0x3fffffff))
        FUN_1414d7200(&DAT_14382a4d0, array, 8);

    uint64_t* slot = &array->data[array->size];
    array->size++;
    return slot;
}
}   // namespace f4m_1414e37c0

// @f4 0x1414e3840
namespace f4m_1414e3840 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator DAT_14382a4d0;
struct Alloc_1414e3840 {
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};
struct Elem_1414e3840 {
    uint8_t unk00[2];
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
    hkResult reserve(int n);
};

// src: PC_PDB_2019 0x1414e3840
template <>
hkResult hkArray<Elem_1414e3840, Alloc_1414e3840>::reserve(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(Alloc_1414e3840::get(), this, newCap, static_cast<int>(sizeof(Elem_1414e3840)));
    }
    return hkResult(0);
}
}   // namespace f4m_1414e3840

// @f4 0x1414e38a0
namespace f4m_1414e38a0 {
struct HashSlot_1414e1450;
struct HashTable_1414e1450;

struct HashSlot
{
    uint32_t value;
};

struct HashTable
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
extern uint32_t DAT_14382a4d0;
void FUN_1414d7140(HashSlot_1414e1450*,void*,HashTable_1414e1450*,int,int);

HashSlot* FUN_1414e38a0(HashTable* table, HashSlot* slot, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        FUN_1414d7140((HashSlot_1414e1450*)slot, &DAT_14382a4d0, (HashTable_1414e1450*)table, capacity, 8);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_1414e38a0

// @f4 0x1414e3900
namespace f4m_1414e3900 {
struct Object;

struct Object
{
    void* m0;
    int m8;
    int mc;
};

extern unsigned char DAT_14382a4c8[];
void FUN_1414d7140(void*, void*, Object*, int, int);

void FUN_1414e3900(Object* apArg1, int apArg2)
{
    int tmp;
    int newSize = apArg2 + 1;
    int capacity = apArg1->mc & 0x3fffffff;
    if (capacity < newSize)
    {
        int doubled = capacity + capacity;
        FUN_1414d7140(&tmp, DAT_14382a4c8, apArg1, (newSize < doubled ? doubled : newSize), 1);
    }
    (&apArg1->m8)[0] = newSize;
    void* data = apArg1->m0;
    ((unsigned char*)data)[(__int64)apArg2] = 0;
}
}   // namespace f4m_1414e3900

// @f4 0x1414e3970
namespace f4m_1414e3970 {
// The static member hkContainerTempAllocator::s_alloc, declared as a placeholder global because the checker binds only placeholders.

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and hkArray.inl,
// Common/Base/Container/Array/hkArrayUtil.h,
// Common/Base/Types/hkBaseTypes.h,
// Common/Base/Container/hkContainerAllocators.h
// src: PC_PDB_2019 0x1414e3970 (void hkArray<char,struct hkContainerTempAllocator>::setSize(int)); 0x1414d7140 (hkArrayUtil::_reserve)

class hkMemoryAllocator;

enum hkResultEnum
{
    HK_SUCCESS = 0,
};

struct hkResult
{
    hkResult() {}
    hkResult(hkResultEnum b) { m_enum = b; }

    hkResultEnum m_enum;
};

struct hkArrayUtil
{
    static hkResult _reserve(hkMemoryAllocator& a, void* array, int reqElem, int sizeElem);
};

template <typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = int(0x3FFFFFFF) };

    int getCapacity() const { return (m_capacityAndFlags & static_cast<int>(CAPACITY_MASK)); }
    hkResult _reserve(hkMemoryAllocator& alloc, int n)
    {
    const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            return hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    
        return HK_SUCCESS;
    }
    void _setSize(hkMemoryAllocator& alloc, int n);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T>
void hkArrayBase<T>::_setSize(hkMemoryAllocator& alloc, int n)
{
    _reserve(alloc, n);
    m_size = n;
}

extern hkMemoryAllocator DAT_14382a4c8;

struct hkContainerTempAllocator
{
    hkMemoryAllocator& get(const void*) { return DAT_14382a4c8; }
};

template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    typedef Allocator AllocatorType;

    void setSize(int n);
};

template <typename T, typename Allocator>
void hkArray<T, Allocator>::setSize(int n)
{
    hkArrayBase<T>::_setSize(AllocatorType().get(this), n);
}

template void hkArray<char, hkContainerTempAllocator>::setSize(int n);
}   // namespace f4m_1414e3970

// @f4 0x1414e3ae0
namespace f4m_1414e3ae0 {
extern __m128 DAT_143828480;

struct ConfigState_1414e3ae0
{
    uint32_t kind;              
    uint32_t unk04;             
    uint32_t unk08;             
    uint32_t unk0c;             
    __m128 data;                
    uint32_t first;             
    uint32_t second;            
    uint32_t third;             
    uint32_t fourth;            
    float factor;               

    void initTail(__m128 values)
    {
        first = 2;
        second = 2;
        fourth = 0;
        data = values;
        factor = -1.0f;
        third = 2;
    }
};

ConfigState_1414e3ae0* FUN_1414e3ae0(ConfigState_1414e3ae0* object)
{
    object->kind = 3;
    object->initTail(DAT_143828480);
    return object;
}
}   // namespace f4m_1414e3ae0

// @f4 0x1414e3d50
namespace f4m_1414e3d50 {
extern const hkSimdFloat32 DAT_143828480;  // HK_QUADREAL_1

class hknpMinMaxQuadTree
{
public:
    struct MinMaxLevel
    {
        hkArray<hkUint32> m_minMaxData;
        hkUint16 m_xResolution;
        hkUint16 m_zResolution;
    };

    void init(int xResolution, int zResolution, const hkSimdFloat32& minHeight, const hkSimdFloat32& maxHeight);
    __forceinline void setMinMax(int x, int z, const hkSimdFloat32& minHeight, const hkSimdFloat32& maxHeight);
    void updateRegion(int minX, int minZ, int maxX, int maxZ, float* minHeight, float* maxHeight);

    hkArray<MinMaxLevel> m_levels;
    hkVector4f m_heightOffset;
    float m_heightScale;
    float m_inverseHeightScale;
};

class hknpHeightFieldShape
{
public:
    void buildMinMaxTree();

private:
    void FUN_1414e8520(int x, int z, int level, int stride, hkSimdFloat32& minHeight, hkSimdFloat32& maxHeight) const;

    unsigned char m_compositeShapeStorage[0x60];
    hkAabb m_aabb;
    hkVector4f m_inverseScale;
    hkVector4f m_scale;
    int m_xResolution;
    int m_zResolution;
    int m_xKeyBits;
    int m_zKeyBits;
    hknpMinMaxQuadTree m_minMaxTree;
    int m_minMaxTreeCoarseness;
};

__forceinline void hknpMinMaxQuadTree::setMinMax(
    int x, int z, const hkSimdFloat32& minHeight, const hkSimdFloat32& maxHeight)
{
    MinMaxLevel& level = m_levels[0];
    const int index = 4 * (x / 2 * level.m_zResolution + z / 2);
    const int child = (x & 1) + 2 * (z & 1);
    const hkSimdFloat32 inverseScale = hkSimdFloat32::fromFloat(m_inverseHeightScale);
    const hkSimdFloat32 offset = m_heightOffset.getComponent<0>();
    const hkSimdFloat32 relativeMin = minHeight - offset;
    const hkSimdFloat32 relativeMax = maxHeight - offset;
    const hkSimdFloat32 scaledMin = relativeMin * inverseScale - DAT_143828480;
    const hkSimdFloat32 scaledMax = relativeMax * inverseScale + DAT_143828480;
    hkUint16 quantizedMin;
    hkUint16 quantizedMax;
    scaledMin.storeSaturateUint16(&quantizedMin);
    scaledMax.storeSaturateUint16(&quantizedMax);

    switch (child) {
    case 0:
        level.m_minMaxData[index] = (level.m_minMaxData[index] & 0xffff0000u) | quantizedMin;
        level.m_minMaxData[index + 2] = (level.m_minMaxData[index + 2] & 0xffff0000u) | quantizedMax;
        break;
    case 1:
        level.m_minMaxData[index] = (level.m_minMaxData[index] & 0xffffu) | (hkUint32(quantizedMin) << 16);
        level.m_minMaxData[index + 2] = (level.m_minMaxData[index + 2] & 0xffffu) | (hkUint32(quantizedMax) << 16);
        break;
    case 2:
        level.m_minMaxData[index + 1] = (level.m_minMaxData[index + 1] & 0xffffu) | (hkUint32(quantizedMin) << 16);
        level.m_minMaxData[index + 3] = (level.m_minMaxData[index + 3] & 0xffffu) | (hkUint32(quantizedMax) << 16);
        break;
    case 3:
        level.m_minMaxData[index + 1] = (level.m_minMaxData[index + 1] & 0xffff0000u) | quantizedMin;
        level.m_minMaxData[index + 3] = (level.m_minMaxData[index + 3] & 0xffff0000u) | quantizedMax;
        break;
    }
}

// src: PC_PDB_2019 0x1414e3d50
void hknpHeightFieldShape::buildMinMaxTree()
{
    const int coarseness = m_minMaxTreeCoarseness;
    const int stride = 1 << coarseness;
    int xResolution = (m_xResolution - 1 + stride) / stride;
    int zResolution = (m_zResolution - 1 + stride) / stride;
    if (xResolution & 1) {
        ++xResolution;
    }
    if (zResolution & 1) {
        ++zResolution;
    }

    struct HeightRange
    {
        hkSimdFloat32 m_max;
        hkSimdFloat32 m_min;
    } heights;
    m_minMaxTreeCoarseness = 0xffff;
    FUN_1414e8520(0, 0, -1, 1, heights.m_min, heights.m_max);
    m_minMaxTreeCoarseness = coarseness;
    m_minMaxTree.init(xResolution, zResolution, heights.m_min, heights.m_max);

    for (int x = 0; x < xResolution; ++x) {
        for (int z = 0; z < zResolution; ++z) {
            FUN_1414e8520(x, z, m_minMaxTreeCoarseness, stride, heights.m_min, heights.m_max);
            m_minMaxTree.setMinMax(x, z, heights.m_min, heights.m_max);
        }
    }

    float minY;
    float maxY;
    m_minMaxTree.updateRegion(0, 0, m_minMaxTree.m_levels[0].m_xResolution - 1,
        m_minMaxTree.m_levels[0].m_zResolution - 1, &minY, &maxY);
    m_aabb.m_min.set(0.0f, minY, 0.0f, 0.0f);
    m_aabb.m_max.set(float(m_xResolution), maxY, float(m_zResolution), 0.0f);
    m_aabb.m_min.mul(m_scale);
    m_aabb.m_max.mul(m_scale);
}
}   // namespace f4m_1414e3d50
