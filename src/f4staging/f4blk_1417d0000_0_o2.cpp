// src/f4staging/f4blk_1417d0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include "hkPlanarPrelude.h"

// @f4 0x1417d02c0
namespace f4m_1417d02c0 {
typedef void* Element;
struct Allocator {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array {
    Element* data;
    int count;
    int capacity;
    void FUN_1417d02c0(Allocator& allocator);
};
// src: New Vegas Havok array clear/deallocate reference; concrete original type unknown.
void Array::FUN_1417d02c0(Allocator& allocator) {
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace f4m_1417d02c0

// @f4 0x1417d0320
namespace f4m_1417d0320 {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

// A Havok array of pointer-sized elements.
struct hkPointerArray1417d0320 {
    enum {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = (int)0x80000000
    };

    void* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate(hkMemoryAllocator& alloc);
};

// src: reasoned name (Havok hkArrayBase::_clearAndDeallocate)
void hkPointerArray1417d0320::clearAndDeallocate(hkMemoryAllocator& alloc)
{
    m_size = 0;
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        alloc.bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * (int)sizeof(void*));
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace f4m_1417d0320

// @f4 0x1417d0380
namespace f4m_1417d0380 {
typedef void* Element;
struct Allocator {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array {
    Element* data;
    int count;
    int capacity;
    void FUN_1417d0380(Allocator& allocator);
};
// src: New Vegas Havok array clear/deallocate reference; concrete original type unknown.
void Array::FUN_1417d0380(Allocator& allocator) {
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace f4m_1417d0380

// @f4 0x1417d03e0
namespace f4m_1417d03e0 {
typedef void* Element;
struct Allocator {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array {
    Element* data;
    int count;
    int capacity;
    void FUN_1417d03e0(Allocator& allocator);
};
// src: New Vegas Havok array clear/deallocate reference; concrete original type unknown.
void Array::FUN_1417d03e0(Allocator& allocator) {
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace f4m_1417d03e0

// @f4 0x1417d0440
namespace f4m_1417d0440 {
typedef void* Element;
struct Allocator {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array {
    Element* data;
    int count;
    int capacity;
    void FUN_1417d0440(Allocator& allocator);
};
// src: New Vegas Havok array clear/deallocate reference; concrete original type unknown.
void Array::FUN_1417d0440(Allocator& allocator) {
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace f4m_1417d0440

// @f4 0x1417d04a0
namespace f4m_1417d04a0 {
struct Element { void* agent; void* collidable; };
struct Allocator {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array {
    Element* data;
    int count;
    int capacity;
    void FUN_1417d04a0(Allocator& allocator);
};
// src: New Vegas Havok array clear/deallocate reference; concrete original type unknown.
void Array::FUN_1417d04a0(Allocator& allocator) {
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace f4m_1417d04a0

// @f4 0x1417d0500
namespace f4m_1417d0500 {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

// A 24-byte array element; its fields are not used here.
struct hkArrayElement1417d0500 {
    void* first;
    void* second;
    void* third;
};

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

// src: reasoned name (hkArray::_clearAndDeallocate for a 24-byte element)
void hkArray_ClearAndDeallocate_1417d0500(hkArray<hkArrayElement1417d0500>* array, hkMemoryAllocator& alloc)
{
    array->_clearAndDeallocate(alloc);
}
}   // namespace f4m_1417d0500

// @f4 0x1417d0550
namespace f4m_1417d0550 {
struct Element { void* agent; void* collidable; };
struct Allocator {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array {
    Element* data;
    int count;
    int capacity;
    void FUN_1417d0550(Allocator& allocator);
};
// src: New Vegas Havok array clear/deallocate reference; concrete original type unknown.
void Array::FUN_1417d0550(Allocator& allocator) {
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace f4m_1417d0550

// @f4 0x1417d05b0
namespace f4m_1417d05b0 {
struct Element { void* agent; void* collidable; };
struct Allocator {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array {
    Element* data;
    int count;
    int capacity;
    void FUN_1417d05b0(Allocator& allocator);
};
// src: New Vegas Havok array clear/deallocate reference; concrete original type unknown.
void Array::FUN_1417d05b0(Allocator& allocator) {
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace f4m_1417d05b0

// @f4 0x1417d0610
namespace f4m_1417d0610 {
struct Element { const char* name; int type; const char* valueClass; int flags; };
struct Allocator {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array {
    Element* data;
    int count;
    int capacity;
    void FUN_1417d0610(Allocator& allocator);
};
// src: New Vegas Havok array clear/deallocate reference; concrete original type unknown.
void Array::FUN_1417d0610(Allocator& allocator) {
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace f4m_1417d0610

// @f4 0x1417d0670
namespace f4m_1417d0670 {
struct Element { void* agent; void* collidable; };
struct Allocator {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array {
    Element* data;
    int count;
    int capacity;
    void FUN_1417d0670(Allocator& allocator);
};
// src: New Vegas Havok array clear/deallocate reference; concrete original type unknown.
void Array::FUN_1417d0670(Allocator& allocator) {
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace f4m_1417d0670

// @f4 0x1417d06d0
namespace f4m_1417d06d0 {
struct Element { void* agent; void* collidable; };
struct Allocator {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array {
    Element* data;
    int count;
    int capacity;
    void FUN_1417d06d0(Allocator& allocator);
};
// src: New Vegas Havok array clear/deallocate reference; concrete original type unknown.
void Array::FUN_1417d06d0(Allocator& allocator) {
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace f4m_1417d06d0

// @f4 0x1417d0730
namespace f4m_1417d0730 {
struct Element { const char* name; int type; const char* valueClass; int flags; };
struct Allocator {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array {
    Element* data;
    int count;
    int capacity;
    void FUN_1417d0730(Allocator& allocator);
};
// src: New Vegas Havok array clear/deallocate reference; concrete original type unknown.
void Array::FUN_1417d0730(Allocator& allocator) {
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace f4m_1417d0730

// @f4 0x1417d0790
namespace f4m_1417d0790 {
typedef void* Element;
struct Allocator {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array {
    Element* data;
    int count;
    int capacity;
    void FUN_1417d0790(Allocator& allocator);
};
// src: New Vegas Havok array clear/deallocate reference; concrete original type unknown.
void Array::FUN_1417d0790(Allocator& allocator) {
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace f4m_1417d0790

// @f4 0x1417d07f0
namespace f4m_1417d07f0 {
struct PodArray;

// The stateless allocator of a POD array.
struct ArrayAllocator {
    void FUN_1414d7140(void* heap, PodArray* array, int32_t capacity, int32_t elementSize);
};

struct PodArray {
    void** FUN_1417d07f0(void* heap, int32_t count);

    void** data;
    int32_t size;
    uint32_t capacityAndFlags;
};

// Makes room for count more elements (at least doubling) and returns the first new one.
void** PodArray::FUN_1417d07f0(void* heap, int32_t count) {
    int32_t oldSize = size;
    int32_t capacity = capacityAndFlags & 0x3FFFFFFF;
    int32_t needed = oldSize + count;
    if (capacity < needed) {
        int32_t doubled = capacity * 2;
        ArrayAllocator allocator;
        allocator.FUN_1414d7140(heap, this, needed < doubled ? doubled : needed, 8);
    }
    size += count;
    return data + oldSize;
}
}   // namespace f4m_1417d07f0

// @f4 0x1417d0860
namespace f4m_1417d0860 {
struct Entry
{
    uint64_t unknown000;
    uint8_t unknown008[8];
};

struct Array
{
    Entry* entries;
    int32_t count;
    int32_t capacity;
};

void FUN_1414d7200(void* source, Array* array, int entrySize);

Entry* FUN_1417d0860(Array* array, void* source)
{
    if (array->count == (array->capacity & 0x3fffffff))
        FUN_1414d7200(source, array, sizeof(Entry));
    Entry* entry = array->entries + array->count;
    if (entry != nullptr)
        entry->unknown000 = 0;
    return array->entries + array->count++;
}
}   // namespace f4m_1417d0860

// @f4 0x1417d08c0
namespace f4m_1417d08c0 {
struct ArrayAllocator;
struct ArrayEntry
{
    void* object;
    uint64_t metadata;

    ArrayEntry() : object(0) {}
};

struct EntryArray
{
    ArrayEntry* entries;
    int32_t count;
    int32_t capacityAndFlags;

    ArrayEntry* FUN_1417d08c0(ArrayAllocator* allocator);
};

void FUN_1414d7200(ArrayAllocator* allocator, EntryArray* array, int32_t entrySize);

ArrayEntry* EntryArray::FUN_1417d08c0(ArrayAllocator* allocator)
{
    if (count == (capacityAndFlags & 0x3fffffff))
        FUN_1414d7200(allocator, this, sizeof(ArrayEntry));

    new (&entries[count]) ArrayEntry;
    return &entries[count++];
}
}   // namespace f4m_1417d08c0

// @f4 0x1417d0920
namespace f4m_1417d0920 {
struct Entry
{
    uint8_t data[0x10];
};

struct Array
{
    Entry* entries;
    int32_t count;
    int32_t capacity;
};

void FUN_1414d7200(void* source, Array* array, int entrySize);

Entry* FUN_1417d0920(Array* array, void* source)
{
    if (array->count == (array->capacity & 0x3fffffff))
        FUN_1414d7200(source, array, sizeof(Entry));
    return array->entries + array->count++;
}
}   // namespace f4m_1417d0920

// @f4 0x1417d0970
namespace f4m_1417d0970 {
struct Element { void* object; void* context; };
struct Allocator;
struct Array;
void FUN_1414d7200(Allocator& allocator, Array* array, int elementSize);
struct Array
{
    Element* data;
    int count;
    int capacity;
    Element& FUN_1417d0970(Allocator& allocator);
};

// src: New Vegas Havok array expansion reference.
Element& Array::FUN_1417d0970(Allocator& allocator)
{
    if (count == (capacity & 0x3fffffff))
        FUN_1414d7200(allocator, this, sizeof(Element));
    return data[count++];
}
}   // namespace f4m_1417d0970

// @f4 0x1417d0b20
namespace f4m_1417d0b20 {
struct Elem_1417d0b20
{
    void* key;
    void* value;
};

class Container_1417d0b20
{
public:
    virtual void d0();
    virtual void d1();
    virtual void d2();
    virtual void d3();
    virtual void d4();
    virtual int GetNext();          // 0x28

    int Find(void* const* item) const
    {
        for (int i = 0; i < count; ++i)
        {
            if (entries[i].key == *item)
                return i;
        }
        return -1;
    }

    int FUN_1417d0070(void* const* item, int index) throw();
    int FUN_1417d0b20(void* const* item);

    char pad08[8];
    Elem_1417d0b20* entries;        // 0x10
    int count;                      // 0x18
};

int Container_1417d0b20::FUN_1417d0b20(void* const* item)
{
    int index = Find(item);
    if (index != -1)
        return index;
    return FUN_1417d0070(item, GetNext());
}
}   // namespace f4m_1417d0b20

// @f4 0x1417d0c10
namespace f4m_1417d0c10 {
namespace
{
struct InternedString
{
    const char* m_str;
};
}

class hkDataObjectImpl
{
public:
    virtual ~hkDataObjectImpl() {}
    int32_t m_memSizeAndFlags;
    int32_t m_refCount;
};

class hkDataClassDict
{
public:
    struct Member
    {
        InternedString m_name;
        uint64_t m_unk08;
        uint64_t m_unk10;
        const void* m_defaultValue;
    };

    const Member* findMember(InternedString name) const
    {
        for (const hkDataClassDict* cls = this; cls; cls = cls->m_parent)
        {
            for (int i = 0; i < cls->m_membersCount; ++i)
            {
                if (cls->m_members[i].m_name.m_str == name.m_str)
                {
                    return &cls->m_members[i];
                }
            }
        }
        return 0;
    }

    uint64_t m_unk00;
    uint64_t m_unk08;
    uint64_t m_unk10;
    uint64_t m_unk18;
    uint64_t m_unk20;
    const hkDataClassDict* m_parent;
    uint64_t m_unk30;
    uint64_t m_unk38;
    const Member* m_members;
    int32_t m_membersCount;
};

// src: PC_PDB_2019 0x1417d0c10
class hkDataObjectDict : public hkDataObjectImpl
{
public:
    struct MemberData
    {
        InternedString m_name;
        uint64_t m_unk08;
    };

    unsigned int _hasMember(InternedString name) const;

    const hkDataClassDict* m_class;
    const MemberData* m_memberData;
    int32_t m_memberDataCount;
    int32_t m_memberDataCapacity;
    uint32_t m_createdDuringPatching;
};

unsigned int hkDataObjectDict::_hasMember(InternedString name) const
{
    for (int i = 0; i < m_memberDataCount; ++i)
    {
        if (m_memberData[i].m_name.m_str == name.m_str)
        {
            return 1;
        }
    }
    if (m_class)
    {
        const hkDataClassDict::Member* m = m_class->findMember(name);
        if (m)
        {
            return m->m_defaultValue != 0;
        }
    }
    return 0;
}
}   // namespace f4m_1417d0c10

// @f4 0x1417d0c90
namespace f4m_1417d0c90 {
// src: New Vegas reference; FO4 target uses its address-specific name.
typedef void* Element;
template<class T> inline void ConstructWithCopy(T* destination, int count, const T& value) {
 for(int i=0; i<count; ++i) destination[i]=value;
}
struct Allocator;
extern void FUN_1414d7200(Allocator&, void*, int);
struct Array {
 Element* data; int count; int capacity;
 void FUN_1417d0c90(Allocator& allocator, const Element& value);
};
void Array::FUN_1417d0c90(Allocator& allocator, const Element& value) {
 if(count==(capacity&0x3fffffff)) FUN_1414d7200(allocator,this,sizeof(Element));
 ConstructWithCopy(data+count,1,value);
 ++count;
}
}   // namespace f4m_1417d0c90

// @f4 0x1417d0ce0
namespace f4m_1417d0ce0 {
// src: New Vegas reference; FO4 target uses its address-specific name.
typedef void* Element;
template<class T> inline void ConstructWithCopy(T* destination, int count, const T& value) {
 for(int i=0; i<count; ++i) destination[i]=value;
}
struct Allocator;
extern void FUN_1414d7200(Allocator&, void*, int);
struct Array {
 Element* data; int count; int capacity;
 void FUN_1417d0ce0(Allocator& allocator, const Element& value);
};
void Array::FUN_1417d0ce0(Allocator& allocator, const Element& value) {
 if(count==(capacity&0x3fffffff)) FUN_1414d7200(allocator,this,sizeof(Element));
 ConstructWithCopy(data+count,1,value);
 ++count;
}
}   // namespace f4m_1417d0ce0

// @f4 0x1417d0d30
namespace f4m_1417d0d30 {
// src: New Vegas reference; FO4 target uses its address-specific name.
typedef void* Element;
template<class T> inline void ConstructWithCopy(T* destination, int count, const T& value) {
 for(int i=0; i<count; ++i) destination[i]=value;
}
struct Allocator;
extern void FUN_1414d7200(Allocator&, void*, int);
struct Array {
 Element* data; int count; int capacity;
 void FUN_1417d0d30(Allocator& allocator, const Element& value);
};
void Array::FUN_1417d0d30(Allocator& allocator, const Element& value) {
 if(count==(capacity&0x3fffffff)) FUN_1414d7200(allocator,this,sizeof(Element));
 ConstructWithCopy(data+count,1,value);
 ++count;
}
}   // namespace f4m_1417d0d30

// @f4 0x1417d0d80
namespace f4m_1417d0d80 {
struct Item32 {
    uint64_t a;
    uint64_t b;
    uint64_t c;
    uint64_t d;
};

struct ItemArray {
    Item32* data;
    int32_t size;
    uint32_t capacityAndFlags;

    void FUN_1417d0d80(void* context, const Item32* item);
};

void FUN_1414d7200(void* context, ItemArray* array, uint32_t elementSize);

void ItemArray::FUN_1417d0d80(void* context, const Item32* item)
{
    if (size == (int32_t)(capacityAndFlags & 0x3fffffff))
        FUN_1414d7200(context, this, 0x20);
    Item32* slot = data + size;
    if (slot) {
        slot->a = item->a;
        slot->b = item->b;
        slot->c = item->c;
        slot->d = item->d;
    }
    ++size;
}
}   // namespace f4m_1417d0d80

// @f4 0x1417d0df0
namespace f4m_1417d0df0 {
class hkTypeManager {
public:
  enum SubType {
    TYPE_BYTE = 2,
    TYPE_REAL = 3,
    TYPE_INT = 4,
    TYPE_CSTRING = 5,
    TYPE_CLASS = 6,
    TYPE_POINTER = 7,
    TYPE_ARRAY = 8,
    TYPE_TUPLE = 9
  };
  struct Type {
    SubType m_subType;
    const Type *m_parent;
  };
};
struct _hkDataObject_MemberHandle {
  const char *name;
  void *owner;
  const hkTypeManager::Type *type;
  const void *defaultValue;
};
class hkDataRefCounted {
public:
  virtual ~hkDataRefCounted();
  unsigned short m_externalCount, m_memSize;
  int m_count;
};
class hkDataObject {
public:
  hkDataRefCounted *m_impl;
  hkDataObject(hkDataRefCounted *impl) : m_impl(impl) {
    if (m_impl) {
      ++m_impl->m_externalCount;
      ++m_impl->m_count;
    }
  }
  ~hkDataObject() {
    if (m_impl) {
      --m_impl->m_externalCount;
      if (!--m_impl->m_count)
        delete m_impl;
    }
  }
};
class hkDataClassImpl;
class hkDataWorld;
struct hkDataClass_MemberInfo;
struct hkStridedBasicArray;
class hkDataClass {
public:
  struct Cinfo;
  hkDataClassImpl *m_impl;
};
class hkDataArrayImpl : public hkDataRefCounted {
public:
  virtual hkTypeManager::Type *getType() const = 0;
  virtual void clear() = 0;
  virtual void reserve(int) = 0;
  virtual void setSize(int) = 0;
  virtual int getSize() const = 0;
  virtual hkDataClassImpl *getClass() const = 0;
  virtual hkDataWorld *getWorld() const = 0;
  virtual hkResult asStridedBasicArray(hkStridedBasicArray &) = 0;
  virtual int getUnderlyingIntegerSize() const;
  virtual hkDataArrayImpl *swizzleObjectMember(const char *) const;
  virtual const float *asVec(int) const;
  virtual void setVec(int, const float *);
  virtual const char *asString(int) const;
  virtual void setString(int, const char *);
  virtual float asReal(int) const;
  virtual void setReal(int, float);
};
class hkDataWorld : public hkReferencedObject {
public:
  enum DataWorldType { WORLD_DICT };
  virtual hkDataClassImpl *newClass(const hkDataClass::Cinfo &) = 0;
  virtual hkDataRefCounted *newObject(const hkDataClass &, bool) const = 0;
  virtual hkDataArrayImpl *newArray(hkDataObject &,
                                    const _hkDataObject_MemberHandle *,
                                    const hkDataClass_MemberInfo &) const = 0;
  virtual hkEnum<DataWorldType, int> getType() const = 0;
  virtual hkDataObject getContents() const = 0;
  virtual void findAllClasses(
      hkArray<hkDataClassImpl *, hkContainerTempAllocator> &) const = 0;
  virtual hkDataClassImpl *findClass(const char *) const = 0;
};
class hkDataWorldDict : public hkDataWorld {
public:
  void *m_tracker;
  hkMemoryAllocator *m_allocator;
};
class hkDataClassDict {
public:
  hkDataRefCounted m_base;
  hkDataWorldDict *m_world;
  hkDataWorldDict *getWorld() const { return m_world; }
};
extern hkDataArrayImpl *FUN_1417cbb50(hkDataWorldDict *,
                                      const hkTypeManager::Type *, int);
extern int FUN_141935b60(const hkTypeManager::Type *);
extern const char *FUN_141935b80(const hkTypeManager::Type *);
extern char *FUN_141654fb0(const char *);

class hkDataObjectDict {
public:
  struct MemberData {
    const char *m_name;
    union {
      hkDataArrayImpl *array;
      hkDataRefCounted *object;
      hkInt64 integer;
      float real;
      char *string;
    } m_value;
    MemberData() : m_name(0) {}
  };
  struct MemberAccess {
    const _hkDataObject_MemberHandle *handle;
    int index;
  };
  hkDataRefCounted m_base;
  hkDataClassDict *m_class;
  hkArrayBase<MemberData> m_memberData;
  unsigned m_createdDuringPatching;
  MemberAccess _readAccess(const _hkDataObject_MemberHandle *,
                           hkTypeManager::SubType);
};
// src: PC_PDB_2019 0x1417d0df0
hkDataObjectDict::MemberAccess
hkDataObjectDict::_readAccess(const _hkDataObject_MemberHandle *handle,
                              hkTypeManager::SubType subType) {
  int index = -1;
  for (int i = 0; i < m_memberData.getSize(); ++i)
    if (m_memberData[i].m_name == handle->name)
      index = i;
  if (index == -1) {
    index = m_memberData.getSize();
    MemberData &member =
        m_memberData._expandOne(*m_class->getWorld()->m_allocator);
    member.m_name = handle->name;
    const hkTypeManager::Type *type = handle->type;
    if (type->m_subType == hkTypeManager::TYPE_ARRAY) {
      member.m_value.array =
          FUN_1417cbb50(m_class->getWorld(), type->m_parent, 0u);
      ++member.m_value.array->m_count;
    } else if (type->m_subType == hkTypeManager::TYPE_TUPLE) {
      const hkTypeManager::Type *element = type->m_parent;
      member.m_value.array = FUN_1417cbb50(m_class->getWorld(), element, 0);
      member.m_value.array->setSize(FUN_141935b60(type));
      ++member.m_value.array->m_count;
      if (handle->defaultValue &&
          element->m_subType == hkTypeManager::TYPE_REAL) {
        int size = FUN_141935b60(type);
        const float *values = static_cast<const float *>(handle->defaultValue);
        for (int i = 0; i < size; ++i)
          member.m_value.array->setReal(i, values[i]);
      }
    } else if (type->m_subType == hkTypeManager::TYPE_POINTER)
      member.m_value.object = 0;
    else if (type->m_subType == hkTypeManager::TYPE_CLASS) {
      hkDataClass dataClass = {
          m_class->getWorld()->findClass(FUN_141935b80(type))};
      hkDataObject object(m_class->getWorld()->newObject(dataClass, true));
      member.m_value.object = object.m_impl;
      ++member.m_value.object->m_count;
    } else if (handle->defaultValue) {
      if (type->m_subType == hkTypeManager::TYPE_BYTE ||
          type->m_subType == hkTypeManager::TYPE_INT)
        member.m_value.integer =
            *static_cast<const hkInt64 *>(handle->defaultValue);
      else if (type->m_subType == hkTypeManager::TYPE_REAL)
        member.m_value.real = *static_cast<const float *>(handle->defaultValue);
      else if (type->m_subType == hkTypeManager::TYPE_CSTRING)
        member.m_value.string =
            FUN_141654fb0(static_cast<const char *>(handle->defaultValue));
    } else
      member.m_value.object = 0;
  }
  MemberAccess result = {handle, index};
  return result;
}
}   // namespace f4m_1417d0df0
