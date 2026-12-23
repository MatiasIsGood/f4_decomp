// src/f4staging/f4blk_1417f0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <cstdint>
#include "havok_base.h"
#include <string.h>

// @f4 0x1417f2020
namespace f4m_1417f2020 {
struct Object;
struct Allocator;
struct Entry;

struct Allocator {
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void deallocate(void* ptr, unsigned int bytes);
};

struct Entry {
    virtual void release(int);
    uint16_t m8;
    uint8_t pada[0x2];
    int mc;
};

struct Object {
    uint8_t pad0[0x10];
    void* m10;
    int m18;
    int m1c;
    uint8_t pad20[0x8];
    void* m28;
    int m30;
    int m34;
    void* m38;
    int m40;
    int m44;
    uint8_t m48;
};

extern "C" unsigned char DAT_14382a4d0[];
extern "C" void FUN_1417c8910(void*) throw();
extern "C" void FUN_1417f2a10(Object*, void*) throw();

void FUN_1417f2020(Object* apArg1)
{
    FUN_1417c8910((uint8_t*)apArg1 + 0x48);
    int value2 = apArg1->m44;
    apArg1->m40 = 0;
    if (value2 >= 0)
        ((Allocator*)DAT_14382a4d0)->deallocate(apArg1->m38, (value2 & 0x3fffffff) * 8);
    apArg1->m38 = 0;
    (&apArg1->m44)[0] = 0x80000000;

    int count = apArg1->m30;
    void** entries = (void**)apArg1->m28;
    for (int64_t index = (int64_t)(count - 1); index >= 0; --index)
    {
        Entry* entry = (Entry*)entries[index];
        if (entry)
        {
            entry->m8 += 0xffff;
            if (--entry->mc == 0)
                entry->release(1);
        }
    }

    int value12 = apArg1->m34;
    apArg1->m30 = 0;
    if (value12 >= 0)
        ((Allocator*)DAT_14382a4d0)->deallocate(apArg1->m28, (value12 & 0x3fffffff) * 8);
    apArg1->m28 = 0;
    (&apArg1->m34)[0] = 0x80000000;

    int value14 = apArg1->m1c;
    apArg1->m18 = 0;
    if (value14 >= 0)
        ((Allocator*)DAT_14382a4d0)->deallocate(apArg1->m10, (value14 & 0x3fffffff) * 16);
    apArg1->m10 = 0;
    apArg1->m1c = 0x80000000;

    FUN_1417f2a10(apArg1, DAT_14382a4d0);
}
}   // namespace f4m_1417f2020

// @f4 0x1417f2150
namespace f4m_1417f2150 {
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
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
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

void* FUN_1417f2150()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x10);
}
}   // namespace f4m_1417f2150

// @f4 0x1417f2190
namespace f4m_1417f2190 {
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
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
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

void* FUN_1417f2190()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x10);
}
}   // namespace f4m_1417f2190

// @f4 0x1417f21e0
namespace f4m_1417f21e0 {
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

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, uint64_t __formal)
    {
        if (p)
        {
            hkMemoryRouter& memoryRouter = hkMemoryRouter::getInstance();
            memoryRouter.heap().blockFree(p, 0x10);
        }
    }
    virtual ~hkReferencedObject() {}
};

void FUN_1417f21e0(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace f4m_1417f21e0

// @f4 0x1417f2230
namespace f4m_1417f2230 {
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

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, uint64_t __formal)
    {
        if (p)
        {
            hkMemoryRouter& memoryRouter = hkMemoryRouter::getInstance();
            memoryRouter.heap().blockFree(p, 0x10);
        }
    }
    virtual ~hkReferencedObject() {}
};

void FUN_1417f2230(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace f4m_1417f2230

// @f4 0x1417f2270
namespace f4m_1417f2270 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void FUN_1417f2270(int64_t argument1)
{
  int64_t value1;

  if (argument1 != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(8));
  }
  return;
}
}   // namespace f4m_1417f2270

// @f4 0x1417f22f0
namespace f4m_1417f22f0 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

int64_t FUN_1417f22f0(int64_t argument1,uint64_t argument2)
{
  int64_t value1;

  if (((argument2 & 1) != 0) && (argument1 != 0)) {
    value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(8));
  }
  return argument1;
}
}   // namespace f4m_1417f22f0

// @f4 0x1417f2370
namespace f4m_1417f2370 {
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

void FUN_1417f2370(ValueBuffer_141505ed0* buffer, Allocator_141505ed0* allocator)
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
}   // namespace f4m_1417f2370

// @f4 0x1417f23d0
namespace f4m_1417f23d0 {
struct Entry
{
    uint64_t value;
};

struct Array
{
    Entry* entries;
    int32_t count;
    int32_t capacityAndFlags;
};

void FUN_1414d7200(void* allocator, void* array, int entrySize);

Entry* FUN_1417f23d0(Array* array, void* allocator)
{
    if (array->count == (array->capacityAndFlags & 0x3fffffff))
        FUN_1414d7200(allocator, array, sizeof(Entry));
    Entry* entry = array->entries + array->count;
    if (entry != nullptr)
        entry->value = 0;
    return array->entries + array->count++;
}
}   // namespace f4m_1417f23d0

// @f4 0x1417f2430
namespace f4m_1417f2430 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    int mc; // +0xc
};

struct Object2
{
    void* m0; // +0x0
};

struct Object3
{
    void* m0; // +0x0
};

void FUN_1414d7200(void*, Object*, int);

void FUN_1417f2430(Object* apArg1, void* apArg2, Object2* apArg3)
{
    if (apArg1->m8 == (apArg1->mc & 0x3fffffff))
    {
        FUN_1414d7200(apArg2, apArg1, 8);
    }
    if (((uint8_t*)apArg1->m0 + (__int64)apArg1->m8 * 8) != 0)
    {
        Object3* sub = (Object3*)((uint8_t*)apArg1->m0 + (__int64)apArg1->m8 * 8);
        sub->m0 = apArg3->m0;
    }
    ++apArg1->m8;
}
}   // namespace f4m_1417f2430

// @f4 0x1417f2490
namespace f4m_1417f2490 {
struct HashSlot_1417f2490
{
    uint32_t value;
};

struct HashTable_1417f2490
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

void FUN_1414d7140(HashSlot_1417f2490* slot, void* key, HashTable_1417f2490* table, int capacity, int mode);

HashSlot_1417f2490* FUN_1417f2490(HashTable_1417f2490* table, HashSlot_1417f2490* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        FUN_1414d7140(slot, key, table, capacity, 0x20);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_1417f2490

// @f4 0x1417f24e0
namespace f4m_1417f24e0 {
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
    // src: PC_PDB_2019 0x1417f24e0
    void _setSize(hkMemoryAllocator& alloc, int n)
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

class hkDataClass;

class hkTypeManager
{
public:
    struct Type;
};

struct hkDataClass_MemberInfo
{
    hkDataClass_MemberInfo() : m_name(0), m_owner(0), m_type(0), m_valuePtr(0) {}

    const char*          m_name;
    const hkDataClass*   m_owner;
    hkTypeManager::Type* m_type;
    const void*          m_valuePtr;
};

template void hkArrayBase<hkDataClass_MemberInfo>::_setSize(hkMemoryAllocator& alloc, int n);
}   // namespace f4m_1417f24e0

// @f4 0x1417f2980
namespace f4m_1417f2980 {
void FUN_1417f2980(int64_t *argument1)
{
  int value1;
  int64_t value2;
  int64_t value3;

  value1 = *(int *)((int64_t)argument1 + 0xc) + 1;
  value3 = (int64_t)value1;
  if (0 < value1) {
    value2 = 0;
    do {
      *(uint64_t *)(value2 + *argument1) = 0xffffffffffffffff;
      value3 = value3 + -1;
      value2 = value2 + 0x18;
    } while (value3 != 0);
  }
  *(uint32_t *)(argument1 + 1) = *(uint32_t *)(argument1 + 1) & 0x80000000;
  return;
}
}   // namespace f4m_1417f2980

// @f4 0x1417f29b0
namespace f4m_1417f29b0 {
// src: PC_PDB_2019 0x140060630 (twin 0x1417f29b0)

struct hkMemoryAllocator_1417f29b0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_1417f29b0 {
    uint64_t f;
};

template <typename T>
struct hkArray_1417f29b0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1417f29b0*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1417f29b0<Elem_1417f29b0>;
}   // namespace f4m_1417f29b0

// @f4 0x1417f2a10
namespace f4m_1417f2a10 {
struct Object;
struct Entry;

struct Object
{
    uint64_t unknown000;
    uint32_t unknown008;
    int unknown00c;
};

struct Entry
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(uint64_t, int);
};

void FUN_1417f2980();

void FUN_1417f2a10(Object* object, Entry* entry)
{
    FUN_1417f2980();
    if ((object->unknown008 & 0x80000000) == 0)
    {
        entry->unknown010(object->unknown000, (object->unknown00c + 1) * 0x18);
    }
    object->unknown00c = 0xffffffff;
    object->unknown000 = 0;
    object->unknown008 = 0;
}
}   // namespace f4m_1417f2a10

// @f4 0x1417f2aa0
namespace f4m_1417f2aa0 {
// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and hkArray.inl,
// Common/Base/Container/Array/hkArrayUtil.h,
// Common/Base/Container/hkContainerAllocators.h
// src: PC_PDB_2019 0x1417f2aa0 (the real name: class hkDataObject & hkArray<class hkDataObject,struct hkContainerHeapAllocator>::FUN_1417f2aa0(void)); 0x1414d7200 (hkArrayUtil::_reserveMore)

class hkDataObjectImpl;

// src: Havok 2014.1.0 SDK, Common/Serialize/Data/hkDataObject.h and hkDataObject.inl (the null constructor)
class hkDataObject
{
public:
    hkDataObject() : m_impl(0) {}

    hkDataObjectImpl* m_impl;
};

class hkMemoryAllocator;

namespace hkTrait
{
    struct TypeIsClass
    {
    };
}

struct hkArrayUtil
{
    static void _reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);

    template <typename T>
    static void construct(T* t, int n, hkTrait::TypeIsClass)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T;
        }
    }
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
    hkArrayUtil::construct(m_data + m_size, 1, hkTrait::TypeIsClass());
    return m_data[m_size++];
}

extern hkMemoryAllocator DAT_14382a4d0;

struct hkContainerHeapAllocator
{
    hkMemoryAllocator& get(const void*) { return DAT_14382a4d0; }
};

template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    typedef Allocator AllocatorType;

    T& FUN_1417f2aa0();
};

// hkArray<T, Allocator>::expandOne (src: PC_PDB_2019 0x1417f2aa0); f4check binds no target at this address under the map's name, so the function keeps its placeholder.
template <typename T, typename Allocator>
T& hkArray<T, Allocator>::FUN_1417f2aa0()
{
    return hkArrayBase<T>::_expandOne(AllocatorType().get(this));
}

template hkDataObject& hkArray<hkDataObject, hkContainerHeapAllocator>::FUN_1417f2aa0();
}   // namespace f4m_1417f2aa0

// @f4 0x1417f2b60
namespace f4m_1417f2b60 {
// The key a map stores: 16 bytes, always taken by value.
class MapKey
{
public:
    unsigned char Data[16];
};

// The shared object the map inserts through (the shared symbols do not name it).
class MapGlobal
{
public:
    unsigned char Data[8];
};

extern MapGlobal DAT_14382a4d0;

// The storage every map type shares; the insert does the actual work.
class MapBase
{
public:
    void FUN_1417f2b90(MapGlobal& global, MapKey key, int value);
};

// A map of one key type.
class Map : public MapBase
{
public:
    void FUN_1417f2b60(MapKey key, int value);
};

// src: PC_PDB_2019 0x1417f2b60

// src: PC_PDB_2019 0x1417f2b60
void Map::FUN_1417f2b60(MapKey key, int value)
{
    FUN_1417f2b90(DAT_14382a4d0, key, value);
}
}   // namespace f4m_1417f2b60

// @f4 0x1417f2b90
namespace f4m_1417f2b90 {
typedef uint32_t hkUint32;
typedef uint64_t hkUlong;
typedef int hkBool32;

class Dummy;

// hkMapBase::resizeTable returns an hkResult through a hidden pointer; only its slot address is modelled here.
struct ResultSlot1417f2b90
{
    hkUint32 m_enum;
};

extern "C" void FUN_1417f3570(void* self, ResultSlot1417f2b90* pResult, hkMemoryAllocator& alloc, int newcap);

struct hkDataObject_Handle
{
    void* p0;
    void* p1;
};

template<typename KEY>
struct hkMapOperations;

template<>
struct hkMapOperations<hkDataObject_Handle>
{
    static hkUint32 hash(const hkDataObject_Handle& key, hkUint32 mod)
    {
        return hkUint32(hkUlong(key.p0) >> 4) * 2654435761U & mod;
    }

    static void invalidate(hkDataObject_Handle& key)
    {
        key.p0 = reinterpret_cast<void*>(hkUlong(-1));
    }

    static hkBool32 isValid(const hkDataObject_Handle& key)
    {
        return key.p0 != reinterpret_cast<void*>(hkUlong(-1));
    }

    static hkBool32 equal(const hkDataObject_Handle& key0, const hkDataObject_Handle& key1)
    {
        return key0.p0 == key1.p0 && key0.p1 == key1.p1;
    }
};

// hkMapBase<KEY, VAL, OPS> (the shared header's type, spelled with a unit-local name so this unit defines only
// the target).  src: Havok hkMapBase
template<typename KEY, typename VAL, typename OPS = hkMapOperations<KEY> >
class MapBase1417f2b90
{
public:
    struct Entry1417f2b90
    {
        KEY key;
        VAL val;
    };

    typedef class Dummy* Iterator;

    enum
    {
        NUM_ELEMS_MASK = 0x7FFFFFFF
    };

public:
    // The slot of key, inserting it with value def when absent.
    // src: PC_PDB_2019 0x1417f2b90
    Iterator findOrInsertKey(hkMemoryAllocator& alloc, KEY key, VAL def)
    {
        {
            int numElems = m_numElems & static_cast<int>(NUM_ELEMS_MASK);
            if ((numElems + numElems) > m_hashMod)
            {
                ResultSlot1417f2b90 result;
                FUN_1417f3570(this, &result, alloc, m_hashMod + m_hashMod + 2);
            }
        }

        hkUint32 i;
        for (i = OPS::hash(key, m_hashMod); true; i = (i + 1) & m_hashMod)
        {
            if (OPS::equal(m_elem[i].key, key))
            {
                return reinterpret_cast<Iterator>(hkUlong(i));
            }
            if (!OPS::isValid(m_elem[i].key))
            {
                break;
            }
        }

        m_elem[i].key = key;
        m_elem[i].val = def;
        m_numElems++;
        return reinterpret_cast<Iterator>(hkUlong(i));
    }

    Entry1417f2b90* m_elem;
    int   m_numElems;
    int   m_hashMod;
};

template MapBase1417f2b90<hkDataObject_Handle, int, hkMapOperations<hkDataObject_Handle> >::Iterator
MapBase1417f2b90<hkDataObject_Handle, int, hkMapOperations<hkDataObject_Handle> >::findOrInsertKey(
    hkMemoryAllocator& alloc, hkDataObject_Handle key, int def);
}   // namespace f4m_1417f2b90

// @f4 0x1417f2c60
namespace f4m_1417f2c60 {
// src: PC_PDB_2019 0x1417f2c60

struct hkResult
{
    enum Enum
    {
        HK_SUCCESS = 0,
        HK_FAILURE = 1
    };

    Enum m_enum;

    __forceinline hkResult() {}
    __forceinline hkResult(Enum e) : m_enum(e) {}
    __forceinline hkResult(const hkResult& other) : m_enum(other.m_enum) {}
};

struct hkDataObject_Handle
{
    void* p0;
    void* p1;
};

namespace
{
    struct HandleOps {};
}

extern "C" int FUN_1417f2b00(const void* thiz, hkDataObject_Handle key);

template <typename Key, typename Value, typename Ops>
class hkMapBase
{
public:
    struct Pair
    {
        Key key;
        Value val;
    };

    Pair* m_elem;
    int m_numElems;
    int m_hashMod;

    hkResult get(Key key, Value* out) const;
};

template <typename Key, typename Value, typename Ops>
hkResult hkMapBase<Key, Value, Ops>::get(Key key, Value* out) const
{
    int it = FUN_1417f2b00(this, key);
    if (it <= m_hashMod)
    {
        *out = m_elem[it].val;
        return hkResult(hkResult::HK_SUCCESS);
    }
    return hkResult(hkResult::HK_FAILURE);
}

template hkResult hkMapBase<hkDataObject_Handle, int, HandleOps>::get(hkDataObject_Handle key, int* out) const;
}   // namespace f4m_1417f2c60

// @f4 0x1417f2df0
namespace f4m_1417f2df0 {
struct hkDataObject_Handle {
    uint64_t low;
    uint64_t high;
};

struct Provider {
    virtual ~Provider() {}
    virtual hkDataObject_Handle getHandle() const;
};

extern int FUN_1417f2eb0(void* map, hkDataObject_Handle key, int defaultValue);

int FUN_1417f2df0(void* map, Provider* const* provider)
{
    hkDataObject_Handle key = {};
    const hkDataObject_Handle* selected;
    if (*provider) {
        selected = &(*provider)->getHandle();
    } else {
        hkDataObject_Handle empty(key);
        selected = &empty;
    }
    return FUN_1417f2eb0(map, *selected, -1);
}
}   // namespace f4m_1417f2df0

// @f4 0x1417f2eb0
namespace f4m_1417f2eb0 {
struct hkDataObject_Handle
{
    void* p0;
    void* p1;
};

namespace
{
struct HandleOps
{
    static unsigned hash(const hkDataObject_Handle& key, unsigned mod)
    {
        return (((unsigned)((unsigned __int64)key.p0 >> 4)) * 0x9e3779b1u) & mod;
    }
    static bool isEmpty(const hkDataObject_Handle& key) { return key.p0 == (void*)-1; }
    static bool equal(const hkDataObject_Handle& a, const hkDataObject_Handle& b)
    {
        return a.p0 == b.p0 && a.p1 == b.p1;
    }
};
}

template <typename K, typename V, typename Ops>
class hkMapBase
{
public:
    struct Pair
    {
        K key;
        V value;
    };

    V getWithDefault(K key, V def) const;

    Pair* m_elem;           // 0x00
    int m_numElems;         // 0x08
    int m_hashMod;          // 0x0c
};

// src: PC_PDB_2019 0x1417f2eb0
template <>
int hkMapBase<hkDataObject_Handle, int, HandleOps>::getWithDefault(hkDataObject_Handle key, int def) const
{
    if (m_hashMod > 0)
    {
        unsigned i = HandleOps::hash(key, m_hashMod);
        while (!HandleOps::isEmpty(m_elem[i].key))
        {
            if (HandleOps::equal(m_elem[i].key, key))
                return m_elem[i].value;
            i = (i + 1) & m_hashMod;
        }
    }
    return def;
}
}   // namespace f4m_1417f2eb0

// @f4 0x1417f2f40
namespace f4m_1417f2f40 {
// src: PC_PDB_2019 0x1417f2f40

struct __declspec(align(16)) hkDataObject_Handle
{
    void* p0;
    void* p1;
};

extern int FUN_1417f2b00(const void* self, const hkDataObject_Handle* key);

// A user copy constructor is what makes MSVC return hkBool through the caller's buffer, as the game does.
class hkBool
{
public:
    hkBool(bool b) : m_bool(b) {}
    hkBool(const hkBool& b) : m_bool(b.m_bool) {}

    unsigned char m_bool;
};

struct hkMapBase
{
    struct Pair
    {
        hkDataObject_Handle key;
        int value;
    };

    Pair* m_elem;
    int m_numElems;
    int m_hashMod;

    hkBool hasKey(hkDataObject_Handle key) const;
};

hkBool hkMapBase::hasKey(hkDataObject_Handle key) const
{
    hkDataObject_Handle kKey;
    memcpy(&kKey, &key, sizeof(kKey));
    return hkBool(FUN_1417f2b00(this, &kKey) <= m_hashMod);
}
}   // namespace f4m_1417f2f40

// @f4 0x1417f2f90
namespace f4m_1417f2f90 {
// src: PC_PDB_2019 0x1417f2f90
// Initializes an hkMapBase<hkDataObject_Handle, int, HandleOps> buffer and marks all keys invalid (-1).

struct HandleMapPair
{
    uint64_t key0;
    uint64_t key1;
    int value;
    int pad14;
};

struct HandleMap
{
    HandleMapPair* m_elem;
    int m_numElems;
    int m_hashMod;

    void FUN_1417f2f90(void* ptr, int sizeInBytes);
};

void HandleMap::FUN_1417f2f90(void* ptr, int sizeInBytes)
{
    int maxElems = static_cast<int>(static_cast<unsigned int>(sizeInBytes) / sizeof(HandleMapPair));
    m_numElems = static_cast<int>(0x80000000u);
    m_elem = static_cast<HandleMapPair*>(ptr);
    m_hashMod = maxElems - 1;
    for (int i = 0; i < maxElems; ++i)
    {
        m_elem[i].key0 = static_cast<uint64_t>(-1);
    }
}
}   // namespace f4m_1417f2f90

// @f4 0x1417f2ff0
namespace f4m_1417f2ff0 {
// The key a map stores: 16 bytes, always taken by value.
class MapKey
{
public:
    unsigned char Data[16];
};

// The shared object the map inserts through (the shared symbols do not name it).
class MapGlobal
{
public:
    unsigned char Data[8];
};

extern MapGlobal DAT_14382a4d0;

// The storage every map type shares; the insert does the actual work.
class MapBase
{
public:
    void FUN_1417f3020(MapGlobal& global, MapKey key, int value);
};

// A map of one key type.
class Map : public MapBase
{
public:
    void FUN_1417f2ff0(MapKey key, int value);
};

// src: PC_PDB_2019 0x1417f2ff0

// src: PC_PDB_2019 0x1417f2ff0
void Map::FUN_1417f2ff0(MapKey key, int value)
{
    FUN_1417f3020(DAT_14382a4d0, key, value);
}
}   // namespace f4m_1417f2ff0
