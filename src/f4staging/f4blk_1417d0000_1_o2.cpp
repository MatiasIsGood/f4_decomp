// src/f4staging/f4blk_1417d0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <stdint.h>
#include <new>

// @f4 0x1417d11a0
namespace f4m_1417d11a0 {
// Havok's heap allocator interface.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator;

// Success or failure.  src: modding community (Buffout 4 PDB)
enum hkResultEnum {
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

// src: modding community (Buffout 4 PDB)
struct hkResult {
    hkResult(hkResultEnum value) : m_enum(value) {}

    hkResultEnum m_enum;
};

// Havok's untyped array growth.  src: modding community (Buffout 4 PDB)
struct hkArrayUtil {
    // hkArrayUtil::_reserve  // src: modding community (Buffout 4 PDB)
    static hkResult FUN_1414d7140(hkMemoryAllocator& allocator, void* array, int requestedCapacity, int elementSize);
    // hkArrayUtil::_reserveMore  // src: modding community (Buffout 4 PDB)
    static void FUN_1414d7200(hkMemoryAllocator& allocator, void* array, int elementSize);
};

// The storage of Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    hkResult _reserve(hkMemoryAllocator& allocator, int n);
    T& _expandOne(hkMemoryAllocator& allocator);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// Grows the block to room for at least n items (doubling).  src: modding community (Buffout 4 PDB)
template <>
hkResult hkArrayBase<float>::_reserve(hkMemoryAllocator& allocator, int n)
{
    int capacity = getCapacity();
    if (capacity < n) {
        int doubled = capacity * 2;
        int newCapacity = n < doubled ? doubled : n;
        return hkArrayUtil::FUN_1414d7140(allocator, this, newCapacity, sizeof(float));
    }
    return HK_SUCCESS;
}
}   // namespace f4m_1417d11a0

// @f4 0x1417d11f0
namespace f4m_1417d11f0 {
extern "C" void FUN_1414d7140(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);

struct hkArray16 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

int32_t* FUN_1417d11f0(hkArray16* self, int32_t* res, void* alloc, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int cap2 = cap + cap;
        FUN_1414d7140(res, alloc, self, (numElem < cap2) ? cap2 : numElem, 8);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace f4m_1417d11f0

// @f4 0x1417d1240
namespace f4m_1417d1240 {
extern "C" void FUN_1414d7140(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);

struct hkArray16 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

int32_t* FUN_1417d1240(hkArray16* self, int32_t* res, void* alloc, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int cap2 = cap + cap;
        FUN_1414d7140(res, alloc, self, (numElem < cap2) ? cap2 : numElem, 8);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace f4m_1417d1240

// @f4 0x1417d1290
namespace f4m_1417d1290 {
struct ArrayAllocator;

struct ArrayResult
{
    enum Status { Success, Failure };
    Status status;
};

struct PointerArray
{
    void** entries;
    int32_t size;
    int32_t capacityAndFlags;

    ArrayResult* FUN_1417d1290(ArrayResult* result, ArrayAllocator* allocator, int32_t requestedCapacity);
};

void FUN_1414d7140(ArrayResult* result, ArrayAllocator* allocator, PointerArray* array,
                   int32_t capacity, int32_t elementSize);

ArrayResult* PointerArray::FUN_1417d1290(ArrayResult* result, ArrayAllocator* allocator, int32_t requestedCapacity)
{
    const int32_t capacity = capacityAndFlags & 0x3fffffff;
    if (capacity < requestedCapacity)
    {
        const int32_t doubledCapacity = capacity * 2;
        FUN_1414d7140(result, allocator, this,
            requestedCapacity < doubledCapacity ? doubledCapacity : requestedCapacity, sizeof(void*));
    }
    else
    {
        result->status = ArrayResult::Success;
    }
    return result;
}
}   // namespace f4m_1417d1290

// @f4 0x1417d12e0
namespace f4m_1417d12e0 {
extern "C" void FUN_1414d7140(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);

struct hkArray16 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

int32_t* FUN_1417d12e0(hkArray16* self, int32_t* res, void* alloc, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int cap2 = cap + cap;
        FUN_1414d7140(res, alloc, self, (numElem < cap2) ? cap2 : numElem, 8);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace f4m_1417d12e0

// @f4 0x1417d1330
namespace f4m_1417d1330 {
extern "C" void FUN_1414d7140(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);

struct hkArray16 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

int32_t* FUN_1417d1330(hkArray16* self, int32_t* res, void* alloc, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int cap2 = cap + cap;
        FUN_1414d7140(res, alloc, self, (numElem < cap2) ? cap2 : numElem, 0x18);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace f4m_1417d1330

// @f4 0x1417d1380
namespace f4m_1417d1380 {
struct MemoryAllocator;

// Success (0) or failure result of an operation.
struct OperationResult
{
    int value;

    OperationResult() {}
    explicit OperationResult(int v) : value(v) {}
};

struct DynamicArray;

OperationResult FUN_1414d7140(MemoryAllocator* allocator, DynamicArray* array, int capacity, int elementSize);

// Dynamic array of 8-byte elements; the top two bits of the capacity word are flags.
struct DynamicArray
{
    void* data;
    int size;                // 0x08
    int capacityAndFlags;    // 0x0c

    OperationResult FUN_1417d1380(MemoryAllocator* allocator, int capacity);
};

// Makes room for at least capacity elements, at least doubling when it has to grow.
OperationResult DynamicArray::FUN_1417d1380(MemoryAllocator* allocator, int capacity)
{
    int current = capacityAndFlags & 0x3fffffff;
    if (current < capacity)
    {
        int doubled = current * 2;
        int newCapacity = capacity < doubled ? doubled : capacity;
        return FUN_1414d7140(allocator, this, newCapacity, 8);
    }
    return OperationResult(0);
}
}   // namespace f4m_1417d1380

// @f4 0x1417d13e0
namespace f4m_1417d13e0 {
// Grows an int list to the given length (reserving at least double its capacity when it must grow) and fills the
// new slots with the given value.

struct GrowResult
{
    void* data;
    uint32_t capacity;
};

struct IntList
{
    int32_t* data;                  // 0x00
    int32_t  size;                  // 0x08
    uint32_t capacityAndFlags;      // 0x0c

    void FUN_1417d13e0(void* context, int32_t newSize, const int32_t* value);
};

void FUN_1414d7140(uint32_t* result, void* context, IntList* list, int32_t capacity, int32_t itemSize);

void IntList::FUN_1417d13e0(void* context, int32_t newSize, const int32_t* value)
{
    int32_t capacity = capacityAndFlags & 0x3fffffff;
    if (capacity < newSize)
    {
        uint32_t result;
        int32_t doubled = capacity + capacity;
        FUN_1414d7140(&result, context, this, newSize < doubled ? doubled : newSize, 4);
    }
    int32_t count = newSize - size;
    int32_t* slot = data + size;
    for (int32_t i = 0; i < count; ++i)
        slot[i] = *value;
    size = newSize;
}
}   // namespace f4m_1417d13e0

// @f4 0x1417d1470
namespace f4m_1417d1470 {
// The container the count belongs to: the count is packed with flags at +0xC,
// the live count at +0x8.  src: reasoned name
struct CountedStore {
    char pad00[8];
    uint32_t count;      // +0x08
    uint32_t packed;     // +0x0C (low 30 bits are the capacity)
};

// Reallocates the store's backing block.  src: reasoned name
extern "C" void FUN_1414d7140(uint32_t* context, void* owner, CountedStore* store,
                              uint32_t capacity, uint32_t itemSize);

// Sets the store's count, growing the backing block when needed.
// src: reasoned name
void FUN_1417d1470(CountedStore* self, void* owner, int count)
{
    int capacity = static_cast<int>(self->packed & 0x3FFFFFFF);
    if (capacity < count)
    {
        int doubled = capacity + capacity;
        uint32_t context;
        int target = count < doubled ? doubled : count;
        FUN_1414d7140(&context, owner, self, static_cast<uint32_t>(target), 4);
    }

    self->count = static_cast<uint32_t>(count);
}
}   // namespace f4m_1417d1470

// @f4 0x1417d14d0
namespace f4m_1417d14d0 {
class hkMemoryAllocator;

// Havok's success-or-failure value, returned through memory.  src: Havok SDK naming
struct hkResult {
    hkResult();

    int m_enum;
};

// Grows an array's storage to hold at least the given number of elements of the given size.
hkResult FUN_1414d7140(hkMemoryAllocator& allocator, void* array, int numElements, int elementSize);

// Havok's array storage for float elements: the elements, their count, and the capacity with its flags.
struct hkRealArray {
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & static_cast<int>(CAPACITY_MASK); }

    void FUN_1417d14d0(hkMemoryAllocator& allocator, int newSize, const float& fill);

    float* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// Sets the number of elements, growing the storage when needed (to at least double the capacity) and giving every
// new element the fill value.
void hkRealArray::FUN_1417d14d0(hkMemoryAllocator& allocator, int newSize, const float& fill)
{
    int capacity = getCapacity();
    if (capacity < newSize) {
        int doubled = 2 * capacity;
        int newCapacity = (newSize < doubled) ? doubled : newSize;
        FUN_1414d7140(allocator, this, newCapacity, sizeof(float));
    }

    float* added = m_data + m_size;
    int count = newSize - m_size;
    for (int i = 0; i < count; ++i) {
        added[i] = fill;
    }
    m_size = newSize;
}
}   // namespace f4m_1417d14d0

// @f4 0x1417d15a0
namespace f4m_1417d15a0 {
extern "C" void FUN_1414d7140(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);
struct hkArray8 { uint64_t* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
void FUN_1417d15a0(hkArray8* self, void* alloc, int numElem, const uint64_t& fill) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int32_t res;
        int cap2 = cap + cap;
        FUN_1414d7140(&res, alloc, self, (numElem < cap2) ? cap2 : numElem, 8);
    }
    int oldSize = self->m_size;
    int count = numElem - oldSize;
    uint64_t* dst = &self->m_data[oldSize];
    for (int i = 0; i < count; ++i) {
        dst[i] = fill;
    }
    self->m_size = numElem;
}
}   // namespace f4m_1417d15a0

// @f4 0x1417d1630
namespace f4m_1417d1630 {
extern "C" void FUN_1414d7140(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);
struct hkArray8 { uint64_t* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
void FUN_1417d1630(hkArray8* self, void* alloc, int numElem, const uint64_t& fill) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int32_t res;
        int cap2 = cap + cap;
        FUN_1414d7140(&res, alloc, self, (numElem < cap2) ? cap2 : numElem, 8);
    }
    int oldSize = self->m_size;
    int count = numElem - oldSize;
    uint64_t* dst = &self->m_data[oldSize];
    for (int i = 0; i < count; ++i) {
        dst[i] = fill;
    }
    self->m_size = numElem;
}
}   // namespace f4m_1417d1630

// @f4 0x1417d16c0
namespace f4m_1417d16c0 {
extern "C" void FUN_1414d7140(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);
struct hkArray8 { uint64_t* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
void FUN_1417d16c0(hkArray8* self, void* alloc, int numElem, const uint64_t& fill) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int32_t res;
        int cap2 = cap + cap;
        FUN_1414d7140(&res, alloc, self, (numElem < cap2) ? cap2 : numElem, 8);
    }
    int oldSize = self->m_size;
    int count = numElem - oldSize;
    uint64_t* dst = &self->m_data[oldSize];
    for (int i = 0; i < count; ++i) {
        dst[i] = fill;
    }
    self->m_size = numElem;
}
}   // namespace f4m_1417d16c0

// @f4 0x1417d1750
namespace f4m_1417d1750 {
class hkMemoryAllocator;

struct hkResult1417d1750 {
    int value;
};

struct HavokPointerArray1417d1750 {
    void** data;
    int size;
    int capacityAndFlags;
};

hkResult1417d1750* FUN_1414d7140(hkResult1417d1750* result, hkMemoryAllocator* allocator, HavokPointerArray1417d1750* array,
                      int capacity, int elementSize);

// src: reasoned name from growing the Havok array and setting its logical size.
void ResizeHavokPointerArray_1417d1750(HavokPointerArray1417d1750* array, hkMemoryAllocator* allocator, int size)
{
    const int capacityMask = 0x3fffffff;
    const int capacity = array->capacityAndFlags & capacityMask;
    if (capacity < size) {
        const int doubledCapacity = capacity * 2;
        const int newCapacity = size < doubledCapacity ? doubledCapacity : size;
        hkResult1417d1750 result;
        FUN_1414d7140(&result, allocator, array, newCapacity, sizeof(*array->data));
    }
    array->size = size;
}
}   // namespace f4m_1417d1750

// @f4 0x1417d17b0
namespace f4m_1417d17b0 {
extern "C" void FUN_1414d7140(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);
struct hkArray8 { uint64_t* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
void FUN_1417d17b0(hkArray8* self, void* alloc, int numElem, const uint64_t& fill) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int32_t res;
        int cap2 = cap + cap;
        FUN_1414d7140(&res, alloc, self, (numElem < cap2) ? cap2 : numElem, 8);
    }
    int oldSize = self->m_size;
    int count = numElem - oldSize;
    uint64_t* dst = &self->m_data[oldSize];
    for (int i = 0; i < count; ++i) {
        dst[i] = fill;
    }
    self->m_size = numElem;
}
}   // namespace f4m_1417d17b0

// @f4 0x1417d1840
namespace f4m_1417d1840 {
namespace hkTypeManager
{
    class Type;
    enum SubType
    {
        SUB_TYPE_VOID = 0
    };
}

struct _hkDataObject_MemberHandle;

class hkDataWorldDict : public hkReferencedObject
{
public:
    void* m_tracker;
    hkMemoryAllocator* m_allocator;

    hkMemoryAllocator& getAllocator() const { return *m_allocator; }
};

class hkDataClassDict : public hkReferencedObject
{
public:
    struct MemberInfo
    {
        const char* m_name;
        const void* m_valuePtr;
        hkTypeManager::Type* m_type;
    };

    hkDataWorldDict* m_world;
};

class hkDataObjectImpl : public hkReferencedObject
{
};

union hkDataObjectValueUnion
{
    hkInt64 i;
    double r;
    void* p;
};

void FUN_1417d34b0(hkTypeManager::Type* type, hkDataObjectValueUnion* value, int count, int start);

class hkDataObjectDict : public hkDataObjectImpl
{
public:
    struct MemberData
    {
        MemberData() : m_memberName(0) {}
        const char* m_memberName;
        hkDataObjectValueUnion m_value;
    };

    struct MemberAccess
    {
        const hkDataClassDict::MemberInfo* info;
        int index;
    };

    MemberAccess _writeAccess(const _hkDataObject_MemberHandle* handle, hkTypeManager::SubType subType);

    hkRefPtr<const hkDataClassDict> m_class;
    hkArrayBase<MemberData> m_memberData;
    unsigned int m_createdDuringPatching;
};

// src: PC_PDB_2019 0x1417d1840
hkDataObjectDict::MemberAccess hkDataObjectDict::_writeAccess(const _hkDataObject_MemberHandle* handle, hkTypeManager::SubType subType)
{
    const hkDataClassDict::MemberInfo* minfo = reinterpret_cast<const hkDataClassDict::MemberInfo*>(handle);
    MemberAccess access;
    for (int i = 0; i < m_memberData.getSize(); ++i)
    {
        if (m_memberData[i].m_memberName == minfo->m_name)
        {
            FUN_1417d34b0(minfo->m_type, &m_memberData[i].m_value, 1, 0);
            access.info = minfo;
            access.index = i;
            return access;
        }
    }
    int index = m_memberData.getSize();
    MemberData& d = m_memberData._expandOne(m_class->m_world->getAllocator());
    d.m_memberName = minfo->m_name;
    d.m_value.p = 0;
    access.info = minfo;
    access.index = index;
    return access;
}
}   // namespace f4m_1417d1840

// @f4 0x1417d1930
namespace f4m_1417d1930 {
// src: PC_PDB_2019 0x1417d1930 StructArrayImplementation::Object::accessByName (layouts from disasm)
struct hkDataObject_Value { void* m_impl; void* m_handle; };
struct Member { const char* name; char pad[0x18]; };
struct ClassDecl { char pad0[0x28]; ClassDecl* next; char pad1[0x10]; Member* members; int numMembers; };
struct World { char pad[0x78]; char map[1]; };
struct L3 { char pad[0x10]; World* world; };
struct L2 { char pad[0x10]; L3* l3; };
const char* FUN_141654fb0(const char* s);
const char* FUN_1417c8e30(void* map, const char* key, const char* def);
void FUN_1417c8ee0(void* map, const char* key, const char* val);
struct Obj { char pad[0x10]; struct Impl* m_impl; };
struct Impl { char pad[0x20]; ClassDecl* cls; };
struct ImplA { char pad[0x20]; struct ImplB* b; };
struct ImplB { char pad[0x10]; L3* l3; };
struct ObjA { char pad[0x10]; ImplA* m_impl; };
hkDataObject_Value* FUN_1417d1930(ObjA* self, hkDataObject_Value* ret, const char* nameIn)
{
  World* world = self->m_impl->b->l3->world;
  const char* key;
  if (nameIn) {
    key = FUN_1417c8e30(&world->map, nameIn, 0);
    if (!key) {
      key = FUN_141654fb0(nameIn);
      FUN_1417c8ee0(&world->map, key, key);
    }
  } else {
    key = 0;
  }
  for (ClassDecl* c = (ClassDecl*)self->m_impl->b; c; c = c->next) {
    int idx = 0;
    for (int64_t i = 0; i < c->numMembers; i++) {
      if (c->members[i].name == key) {
        Member* m = (Member*)((char*)c->members + (int64_t)idx * 32);
        if (m) { ret->m_handle = m; ret->m_impl = self; return ret; }
        goto fail;
      }
      idx++;
    }
  }
fail:
  ret->m_impl = 0;
  ret->m_handle = 0;
  return ret;
}
}   // namespace f4m_1417d1930

// @f4 0x1417d1a40
namespace f4m_1417d1a40 {
__int64 FUN_141654fb0(__int64);
__int64 FUN_1417c8e30(__int64, __int64, int, __int64);
__int64 FUN_1417c8ee0(__int64, __int64, __int64);

__int64 FUN_1417d1a40(__int64 obj, __int64 obj2, __int64 value)
{
    __int64 ptr;
    __int64 ptr2;
    __int64 value2;
    __int64 value3;
    __int64 value4;
    __int64 value5;
    __int64 value6;
    __int64 value7;
    __int64 ptr3;
    __int64 value8;
    unsigned int index;
    __int64 index2;
    __int64 cursor;
    __int64 value9;
    ptr = *(__int64*)((char*)obj + 0x10);
    ptr2 = *(__int64*)((char*)ptr + 0x10);
    value2 = *(__int64*)((char*)ptr2 + 0x10);
    if (value != 0) {
        ptr = FUN_1417c8e30(value2 + 120, value, 0, ptr2);
        value3 = ptr;
        if (ptr != 0) goto done;
        value4 = FUN_141654fb0(value);
        value5 = value2 + 120;
        value6 = value4;
        value7 = value4;
        value3 = value4;
        ptr = FUN_1417c8ee0(value5, value7, value6);
        goto done;
    }
    value3 = 0;
    done:
    ptr3 = *(__int64*)((char*)obj + 0x10);
    if (ptr3 != 0) {
        do {
            value8 = *(int*)((char*)ptr3 + 0x48);
            index = 0;
            index2 = 0;
            if (value8 > 0) {
                cursor = *(__int64*)((char*)ptr3 + 0x40);
                do {
                    if (*(__int64*)cursor == value3) goto done2;
                    ++index2;
                    ++index;
                    cursor += 32;
                } while (index2 < value8);
            }
            ptr3 = *(__int64*)((char*)ptr3 + 0x28);
        } while (ptr3 != 0);
    }
    again:
    *(__int64*)obj2 = 0;
    *(__int64*)((char*)obj2 + 8) = 0;
    return obj2;
    done2:
    value9 = ((__int64)(int)index << 5) + *(__int64*)((char*)ptr3 + 0x40);
    if (value9 == 0) goto again;
    *(__int64*)((char*)obj2 + 8) = value9;
    *(__int64*)obj2 = obj;
    return obj2;
}
}   // namespace f4m_1417d1a40

// @f4 0x1417d1b40
namespace f4m_1417d1b40 {
class DispatchInterface1417d1b40_13 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke() = 0;
};
uint64_t FUN_1417d0070(uint64_t, uint64_t, uint32_t);

uint64_t FUN_1417d1b40(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface1417d1b40_13*>(arg1)->Invoke();
    return FUN_1417d0070(arg1, arg2, static_cast<uint32_t>(callResult1));
}
}   // namespace f4m_1417d1b40

// @f4 0x1417d1b70
namespace f4m_1417d1b70 {
struct hkDataWorldDict;

namespace hkTypeManager
{
    struct Type;
}

namespace
{
    struct InternedString
    {
        void* m0;
    };
}

class hkDataClassDict
{
public:
    struct MemberInfo
    {
        InternedString m_name;
        void* m4;
        hkTypeManager::Type* m_type;
        const void* m_valuePtr;
    };

    void addMember(InternedString name, hkTypeManager::Type* type, const void* valuePtr);

private:
    char pad00[16];
    hkDataWorldDict* m_world;
    char pad18[40];
    struct Array
    {
        MemberInfo* m_data;
        int m_size;
        int m_capacityAndFlags;
    } m_memberInfo;
    Array m_hiddenMemberInfo;
};

extern "C" void FUN_1414d7200(void*, void*, int);

// src: PC_PDB_2019 0x1417d1b70
void hkDataClassDict::addMember(InternedString name, hkTypeManager::Type* type, const void* valuePtr)
{
    int capacity = m_memberInfo.m_capacityAndFlags & 0x3fffffff;
    Array* members = &m_memberInfo;
    InternedString memberName = name;
    hkTypeManager::Type* memberType = type;
    const void* memberValue = valuePtr;
    if (members->m_size == capacity)
    {
        void* allocator = *(void**)((char*)m_world + 0x18);
        FUN_1414d7200(allocator, members, 0x20);
    }
    MemberInfo* slot = &members->m_data[members->m_size];
    if (slot)
    {
        slot->m_name = memberName;
        slot->m4 = 0;
        slot->m_type = memberType;
        slot->m_valuePtr = memberValue;
    }
    ++members->m_size;
}
}   // namespace f4m_1417d1b70

// @f4 0x1417d1bf0
namespace f4m_1417d1bf0 {
struct hkDataWorldImpl_1417d1bf0;
struct hkDataTypeInfo_1417d1bf0 { void* pad; void* typeData; };

class hkDataArrayImpl
{
public:
    virtual ~hkDataArrayImpl();
    int pad08;
    int m_refCount;     // 0x0c (inc dword [+0xc])
};
extern "C" hkDataArrayImpl* FUN_1417cbb50(hkDataWorldImpl_1417d1bf0* world, void* type, int a);

struct BaseArr_1417d1bf0
{
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22();
    virtual hkDataArrayImpl* asArray(int i) const;
    void* pad08;
    hkDataArrayImpl** m_data;                 // 0x10
    int m_size, m_cap;
    hkDataWorldImpl_1417d1bf0* m_world;       // 0x20
    hkDataTypeInfo_1417d1bf0* m_type;         // 0x28
};

// src: PC_PDB_2019 0x1417d1bf0
hkDataArrayImpl* BaseArr_1417d1bf0::asArray(int i) const
{
    hkDataArrayImpl* a = m_data[i];
    if (!a)
    {
        void* t = m_type->typeData; a = FUN_1417cbb50(m_world, t, 0);
        a->m_refCount++;
        m_data[i] = a;
    }
    return a;
}
}   // namespace f4m_1417d1bf0

// @f4 0x1417d1c50
namespace f4m_1417d1c50 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long DAT_145b02960;     // hkMemoryRouter TLS index

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
};

class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance() { return *(hkMemoryRouter*)TlsGetValue(DAT_145b02960); }
    hkMemoryAllocator& heap() { return *m_heap; }

    char pad00[0x58];
    hkMemoryAllocator* m_heap;          // 0x58
};

class hkDataRefCounted
{
public:
    hkDataRefCounted() : m_memSizeAndRefCount(0xFFFF0000), pad0c(0) {}
    virtual ~hkDataRefCounted() throw();

    void* operator new(size_t nbytes)
    {
        return hkMemoryRouter::getInstance().heap().blockAlloc((int)nbytes);
    }

    void* operator new(size_t, void* p) { return p; }

    uint32_t m_memSizeAndRefCount;      // 0x08
    uint32_t pad0c;
};

class ArrayOfTuplesImplementation
{
public:
    class View : public hkDataRefCounted
    {
    public:
        View(ArrayOfTuplesImplementation* i, uint32_t idx) : impl(i), index(idx) {}
        virtual ~View();
        virtual void Dummy10();
        virtual void Dummy18();
        virtual void Dummy20();
        virtual void Dummy28();
        virtual void Dummy30();
        virtual void Dummy38();
        virtual void Dummy40();
        virtual void Dummy48();
        virtual void Dummy50();
        virtual void Dummy58();

        ArrayOfTuplesImplementation* impl;  // 0x10
        uint32_t index;                     // 0x18
    };

    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual View* FUN_1417d1c50(uint32_t n);    // slot 23

    char pad08[0x18];
    uint32_t stride;                    // 0x20
};

ArrayOfTuplesImplementation::View* ArrayOfTuplesImplementation::FUN_1417d1c50(uint32_t n)
{
    void* memory = hkDataRefCounted::operator new(sizeof(View));
    if (memory)
        return new (memory) View(this, stride * n);
    return (View*)memory;
}
}   // namespace f4m_1417d1c50

// @f4 0x1417d1cc0
namespace f4m_1417d1cc0 {
extern "C" int FUN_1417d0b20(void* self);

struct FUN_1417d1cc0_Struct {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
    uint32_t unk18;
    uint32_t unk1c;
};

extern "C" void FUN_1417d1cc0(FUN_1417d1cc0_Struct* self)
{
    int index = FUN_1417d0b20(self->unk10);
    uint8_t* base = reinterpret_cast<uint8_t*>(self->unk10);
    uint8_t* table = *reinterpret_cast<uint8_t**>(base + 0x10);
    void* entry = *reinterpret_cast<void**>(table + (static_cast<int64_t>(index) * 2) * 8 + 8);
    uint32_t arg = self->unk18;
    void** vtable = *reinterpret_cast<void***>(entry);
    typedef void (*Func)(void*, uint32_t);
    Func func = reinterpret_cast<Func>(vtable[0x17]);
    func(entry, arg);
}
}   // namespace f4m_1417d1cc0

// @f4 0x1417d1d00
namespace f4m_1417d1d00 {
extern "C" int FUN_141935b60(void* self);
extern "C" void* (__stdcall *DAT_142c175d0)(uint32_t);
extern "C" uint32_t DAT_145b02960;
extern "C" uint8_t DAT_142dc8918[];

struct Cls_1417d1d00 {
    uint8_t unk00[0x10];
    void* unk10;
    uint8_t unk18[8];
    void* unk20;
    void* unk28;
};

struct Tls_1417d1d00 {
    uint8_t unk00[0x58];
    void* unk58;
};

struct Alloc_1417d1d00 {
    void** vtbl;
    uint32_t unk08;
    uint32_t unk0c;
    void* unk10;
    void* unk18;
    uint32_t unk20;
};

extern "C" void* FUN_1417d1d00(Cls_1417d1d00* self, int count)
{
    void* owner = self->unk28;
    int stride = FUN_141935b60(owner);
    void* tls = DAT_142c175d0(DAT_145b02960);
    Tls_1417d1d00* t = static_cast<Tls_1417d1d00*>(tls);
    void* obj = t->unk58;
    void** vtbl = *reinterpret_cast<void***>(obj);
    Alloc_1417d1d00* mem = static_cast<Alloc_1417d1d00*>(
        reinterpret_cast<void*(*)(void*, uint32_t)>(vtbl[1])(obj, 0x28));
    if (mem != nullptr) {
        int total = stride * count;
        void* end = reinterpret_cast<uint8_t*>(self->unk10) + static_cast<int64_t>(total) * 4;
        void* src = self->unk20;
        mem->unk08 = 0xffff0000U;
        mem->unk0c = 0;
        mem->vtbl = reinterpret_cast<void**>(DAT_142dc8918);
        mem->unk10 = src;
        mem->unk18 = end;
        mem->unk20 = static_cast<uint32_t>(stride);
        return mem;
    }
    return nullptr;
}
}   // namespace f4m_1417d1d00

// @f4 0x1417d1da0
namespace f4m_1417d1da0 {
class Target_1417d1da0 {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void* Slot23(int index);
};

struct Owner_1417d1da0 {
    char unk00[0x18];
    Target_1417d1da0* target;  // 18
};

struct View_1417d1da0 {
    void* unk00;            // 00
    void* unk08;            // 08
    Owner_1417d1da0* owner; // 10
    int base;               // 18
};

// src: reasoned; slot 23 of the owner's target with the index offset by this view's base. Name unknown.
void* FUN_1417d1da0(const View_1417d1da0* view, int index)
{
    return view->owner->target->Slot23(index + view->base);
}
}   // namespace f4m_1417d1da0

// @f4 0x1417d1dc0
namespace f4m_1417d1dc0 {
class hkDataArrayImpl
{
public:
    virtual hkDataArrayImpl* asArray(int index) const;
};

// src: PC_PDB_2019 0x1417d1dc0
hkDataArrayImpl* hkDataArrayImpl::asArray(int index) const
{
    return NULL;
}
}   // namespace f4m_1417d1dc0

// @f4 0x1417d1dd0
namespace f4m_1417d1dd0 {
struct SearchResult_1417d1dd0 {
    uint64_t unk00;    
    int32_t index;     
};

struct Entry_1417d1dd0 {
    uint64_t unk00;    
    void* unk08;       
};

struct Container_1417d1dd0 {
    uint64_t unk00;    
    uint64_t unk08;    
    uint64_t unk10;    
    Entry_1417d1dd0* entries;  
};

void FUN_1417d0df0(Container_1417d1dd0* self, SearchResult_1417d1dd0* result, void* arg, uint32_t count);

void* FUN_1417d1dd0(Container_1417d1dd0* self, void* arg)
{
    SearchResult_1417d1dd0 result;
    FUN_1417d0df0(self, &result, arg, 8);
    return self->entries[result.index].unk08;
}
}   // namespace f4m_1417d1dd0

// @f4 0x1417d1e10
namespace f4m_1417d1e10 {
struct Value {
    Value(const Value& other);

    uint64_t data[2];
};

class Source {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v0a();
    virtual void v0b();
    virtual void v0c();
    virtual void v0d();
    virtual void v0e();
    virtual void v0f();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual Value GetValue(uint32_t key);
};

struct SourceEntry {
    uint64_t unk00;
    Source* source;
};

struct SourceList {
    int32_t FUN_1417d0b20(void* id);

    uint8_t unk00[0x10];
    SourceEntry* entries;
};

struct SourceRef {
    Value FUN_1417d1e10(void* id);

    uint8_t unk00[0x10];
    SourceList* list;
    uint32_t key;
};

// Reads the value from the source registered for id.
Value SourceRef::FUN_1417d1e10(void* id) {
    int32_t index = list->FUN_1417d0b20(id);
    return list->entries[index].source->GetValue(key);
}
}   // namespace f4m_1417d1e10

// @f4 0x1417d1e60
namespace f4m_1417d1e60 {
// src: reasoned; a 4-byte entry whose first 16 bits are returned
struct Entry_1417d1e60 {
    unsigned short id;    // 00
    unsigned short unk02; // 02
};

struct Table_1417d1e60 {
    char unk00[0x20];
    Entry_1417d1e60* entries;  // 20
};

// src: reasoned; writes entry i's id to *result and returns result. Name unknown.
unsigned short* FUN_1417d1e60(const Table_1417d1e60* table, unsigned short* result, int i)
{
    *result = table->entries[i].id;
    return result;
}
}   // namespace f4m_1417d1e60

// @f4 0x1417d1e80
namespace f4m_1417d1e80 {
// hkDataArrayImpl::asHalf, from the PDB 1.10.155 symbol.

class hkHalf
{
public:
    hkHalf() {}
    uint16_t m_value;
};

class hkDataArrayImpl
{
public:
    hkHalf* asHalf(hkHalf* dst);
};

hkHalf* hkDataArrayImpl::asHalf(hkHalf* dst)
{
    hkHalf value;
    *dst = value;
    return dst;
}
}   // namespace f4m_1417d1e80

// @f4 0x1417d1e90
namespace f4m_1417d1e90 {
uint32_t FUN_1417d1e90(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    const uint8_t value2 = *reinterpret_cast<const uint8_t*>(value1 + static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(static_cast<uint32_t>(arg2)))));
    return static_cast<uint32_t>(value2);
}
}   // namespace f4m_1417d1e90

// @f4 0x1417d1ea0
namespace f4m_1417d1ea0 {
struct View_1417d1ea0 {
    char unk00[0x18];
    int kind;           // 18
    int unk1c;          // 1c
    int* small;         // 20
    void* unk28;        // 28
    long long* large;   // 30
};

// src: reasoned; element i of the 32-bit table (kind 0, widened) or the 64-bit table (kind 1), else 0. Name unknown.
long long FUN_1417d1ea0(const View_1417d1ea0* view, int i)
{
    switch (view->kind) {
    case 0:
        return view->small[i];
    case 1:
        return view->large[i];
    }
    return 0;
}
}   // namespace f4m_1417d1ea0

// @f4 0x1417d1ed0
namespace f4m_1417d1ed0 {
// src: reasoned; the object the view forwards to
class Target_1417d1ed0 {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void* Slot19(int index);
};

struct Owner_1417d1ed0 {
    char unk00[0x18];
    Target_1417d1ed0* target;  // 18
};

struct View_1417d1ed0 {
    void* unk00;          // 00
    void* unk08;          // 08
    Owner_1417d1ed0* owner;      // 10
    int base;             // 18
};

// src: reasoned; slot 19 of the owner target with the index offset by this view base. Name unknown.
void* FUN_1417d1ed0(const View_1417d1ed0* view, int index)
{
    return view->owner->target->Slot19(index + view->base);
}
}   // namespace f4m_1417d1ed0

// @f4 0x1417d1ef0
namespace f4m_1417d1ef0 {
// src: PC_PDB_2019 (hkDataArrayImpl), 16 bytes
class hkDataArrayImpl {
public:
    virtual __int64 asInt64(int index) const;
};

// The base data array holds no typed values.
// src: PC_PDB_2019 0x1417d1ef0
__int64 hkDataArrayImpl::asInt64(int index) const
{
    return 0;
}
}   // namespace f4m_1417d1ef0

// @f4 0x1417d1f00
namespace f4m_1417d1f00 {
uint32_t FUN_1417d1f00(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    const uint8_t value2 = *reinterpret_cast<const uint8_t*>(value1 + static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(static_cast<uint32_t>(arg2)))));
    return static_cast<uint32_t>(value2);
}
}   // namespace f4m_1417d1f00

// @f4 0x1417d1f10
namespace f4m_1417d1f10 {
class Target_1417d1f10 {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void* Slot19(int index);
};

struct Entry_1417d1f10 {
    void* unk00;            // 00
    Target_1417d1f10* target;      // 08
};

struct Inner_1417d1f10 {
    void* unk00;              // 00
    void* unk08;              // 08
    Entry_1417d1f10* entries;        // 10
};

int FUN_1417d0b20(void* inner);

struct View_1417d1f10 {
    void* unk00;           // 00
    void* unk08;           // 08
    Inner_1417d1f10* inner;       // 10
    int index;             // 18
};

// src: reasoned; slot 19 of the current entry target (FUN_1417d0b20 picks it) with this view index. Name unknown.
void* FUN_1417d1f10(const View_1417d1f10* view)
{
    int current = FUN_1417d0b20(view->inner);
    return view->inner->entries[current].target->Slot19(view->index);
}
}   // namespace f4m_1417d1f10

// @f4 0x1417d1f50
namespace f4m_1417d1f50 {
struct View_1417d1f50 {
    char unk00[0x18];
    int kind;           // 18
    int unk1c;          // 1c
    int* small;         // 20
    void* unk28;        // 28
    long long* large;   // 30
};

// src: reasoned; element i as 32 bits from the 32-bit table (kind 0) or the 64-bit table (kind 1), else 0. Name unknown.
int FUN_1417d1f50(const View_1417d1f50* view, int i)
{
    switch (view->kind) {
    case 0:
        return view->small[i];
    case 1:
        return (int)view->large[i];
    }
    return 0;
}
}   // namespace f4m_1417d1f50

// @f4 0x1417d1f80
namespace f4m_1417d1f80 {
// src: reasoned; the object the view forwards to
class Target_1417d1f80 {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void* Slot17(int index);
};

struct Owner_1417d1f80 {
    char unk00[0x18];
    Target_1417d1f80* target;  // 18
};

struct View_1417d1f80 {
    void* unk00;          // 00
    void* unk08;          // 08
    Owner_1417d1f80* owner;      // 10
    int base;             // 18
};

// src: reasoned; slot 17 of the owner target with the index offset by this view base. Name unknown.
void* FUN_1417d1f80(const View_1417d1f80* view, int index)
{
    return view->owner->target->Slot17(index + view->base);
}
}   // namespace f4m_1417d1f80

// @f4 0x1417d1fa0
namespace f4m_1417d1fa0 {
// src: PC_PDB_2019 (hkDataArrayImpl), 16 bytes
class hkDataArrayImpl {
public:
    virtual int asInt(int index) const;
};

// The base data array holds no typed values.
// src: PC_PDB_2019 0x1417d1fa0
int hkDataArrayImpl::asInt(int index) const
{
    return 0;
}
}   // namespace f4m_1417d1fa0

// @f4 0x1417d1fb0
namespace f4m_1417d1fb0 {
class hkTypeManager
{
public:
    enum SubType
    {
        SUB_TYPE_VOID = 1,
        SUB_TYPE_BYTE = 2,
        SUB_TYPE_REAL = 3,
        SUB_TYPE_INT = 4
    };

    struct Type
    {
        SubType m_subType;
    };
};

struct _hkDataObject_MemberHandle
{
    const char* m_name;
    const char* m_description;
    const hkTypeManager::Type* m_type;
    const void* m_defaultValue;
};

class hkDataRefCounted
{
public:
    virtual ~hkDataRefCounted();

protected:
    hkUint16 m_externalCount;
    hkUint16 m_memSize;
    int m_count;
};

class hkDataClassDict;

class hkDataObjectImpl : public hkDataRefCounted
{
public:
    virtual hkInt64 asInt(const _hkDataObject_MemberHandle* handle) = 0;
};

class hkDataObjectDict : public hkDataObjectImpl
{
public:
    virtual hkInt64 asInt(const _hkDataObject_MemberHandle* handle);

    struct MemberAccess
    {
        const _hkDataObject_MemberHandle* m_member;
        int m_index;
    };

    MemberAccess _readAccess(const _hkDataObject_MemberHandle* handle, hkTypeManager::SubType type);

private:
    struct MemberValue
    {
        const char* m_name;
        union
        {
            hkInt64 m_int;
            hkReal m_real;
            const void* m_ptr;
        };
    };

    hkDataClassDict* m_class;
    hkArrayBase<MemberValue> m_members;
};

// src: PC_PDB_2019 0x1417d1fb0
hkInt64 hkDataObjectDict::asInt(const _hkDataObject_MemberHandle* handle)
{
    const MemberAccess access = _readAccess(handle, hkTypeManager::SUB_TYPE_VOID);
    const hkInt64& integer = m_members[access.m_index].m_int;
    switch (access.m_member->m_type->m_subType) {
    case hkTypeManager::SUB_TYPE_BYTE:
    case hkTypeManager::SUB_TYPE_INT:
        return integer;
    default:
        return 0;
    }
}
}   // namespace f4m_1417d1fb0
