// src/f4staging/f4blk_1414d0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <new>
#include <stdint.h>

// @f4 0x1414d7140
namespace f4m_1414d7140 {
enum hkResultEnum { HK_SUCCESS = 0, HK_FAILURE = 1 };

struct hkResult {
    hkResult(hkResultEnum e) : m_enum(e) {}
    hkResultEnum m_enum;
};

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
    virtual void* bufRealloc(void* pold, int oldNumBytes, int& reqNumBytesInOut);
};

template <typename T>
class hkArray {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkArrayUtil {
public:
    static hkResult _reserve(hkMemoryAllocator& mem, void* array, int numElem, int sizeElem);
};

// src: PC_PDB_2019 0x1414d7140
hkResult hkArrayUtil::_reserve(hkMemoryAllocator& mem, void* array, int numElem, int sizeElem) {
    hkArray<char>* self = static_cast<hkArray<char>*>(array);
    int reqNumBytes = numElem * sizeElem;
    void* p;
    if ((self->m_capacityAndFlags & hkArray<char>::DONT_DEALLOCATE_FLAG) == 0) {
        p = mem.bufRealloc(self->m_data, (self->m_capacityAndFlags & hkArray<char>::CAPACITY_MASK) * sizeElem, reqNumBytes);
    } else {
        p = mem.bufAlloc(reqNumBytes);
        if (p)
            memcpy(p, self->m_data, self->m_size * sizeElem);
    }
    self->m_data = static_cast<char*>(p);
    self->m_capacityAndFlags = p ? reqNumBytes / sizeElem : 0;
    return p ? HK_SUCCESS : HK_FAILURE;
}
}   // namespace f4m_1414d7140

// @f4 0x1414d7200
namespace f4m_1414d7200 {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
    virtual void* bufRealloc(void* pOld, int oldNumBytes, int& reqNumBytesInOut);
};

template <typename T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getSize() const { return m_size; }
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkString
{
public:
    static void memCpy(void* dst, const void* src, int nbytes) { memcpy(dst, src, nbytes); }
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& mem, void* array, int sizeElem);
};

// src: PC_PDB_2019 0x1414d7200
void hkArrayUtil::_reserveMore(hkMemoryAllocator& mem, void* array, int sizeElem)
{
    hkArray<char>* arr = static_cast<hkArray<char>*>(array);
    int reqNumBytes = (arr->getSize() ? arr->getSize() * 2 : 1) * sizeElem;
    if ((arr->m_capacityAndFlags & hkArray<char>::DONT_DEALLOCATE_FLAG) == 0)
    {
        arr->m_data = static_cast<char*>(mem.bufRealloc(arr->m_data, arr->getCapacity() * sizeElem, reqNumBytes));
    }
    else
    {
        char* p = static_cast<char*>(mem.bufAlloc(reqNumBytes));
        hkString::memCpy(p, arr->m_data, arr->getSize() * sizeElem);
        arr->m_data = p;
    }
    arr->m_capacityAndFlags = reqNumBytes / sizeElem;
}
}   // namespace f4m_1414d7200

// @f4 0x1414d72a0
namespace f4m_1414d72a0 {
struct hkMemoryAllocator
{
    virtual ~hkMemoryAllocator();
    virtual void* AllocateMemoryBlock(int numBytes);
    virtual void ReleaseBlock(void* p, int numBytes);
    virtual void* AllocateBufferWithSize(int& reqNumBytesInOut);
    virtual void ReturnMemory(void* p, int numBytes);
    virtual void* BufRealloc(void* p, int oldNumBytes, int& reqNumBytesInOut);
};

struct hkArrayVoid
{
    void* m_data;
    int m_iElementCount;
    int m_iCapacityState;
};

extern "C" void* __cdecl memcpy(void*, const void*, size_t);

// Reallocates an hkArrayVoid buffer to requestedCapacity, reusing inplaceMem when provided, otherwise calling BufRealloc on the allocator.
// src: New Vegas hkArrayUtil reallocation reference.
void __cdecl FUN_1414d72a0(hkMemoryAllocator& alloc, void* array, int aiElementSize, void* apInPlaceMemory,
                          int requestedCapacity)
{
    hkArrayVoid& arr = *static_cast<hkArrayVoid*>(array);
    if (apInPlaceMemory && arr.m_iElementCount < requestedCapacity)
    {
        memcpy(apInPlaceMemory, arr.m_data, arr.m_iElementCount * aiElementSize);
        alloc.ReturnMemory(arr.m_data, (arr.m_iCapacityState & 0x3fffffff) * aiElementSize);
        arr.m_iCapacityState = requestedCapacity | 0x80000000;
        arr.m_data = apInPlaceMemory;
    }
    else
    {
        int iRequestedBytes = requestedCapacity * aiElementSize;
        arr.m_data = alloc.BufRealloc(arr.m_data, arr.m_iCapacityState * aiElementSize, iRequestedBytes);
        arr.m_iCapacityState = iRequestedBytes / aiElementSize;
    }
}
}   // namespace f4m_1414d72a0

// @f4 0x1414d7350
namespace f4m_1414d7350 {
struct TargetStruct
{
    uint32_t unk00;
    uint32_t unk04;
    int32_t unk08;
    uint32_t unk0c;
};

extern "C" TargetStruct* FUN_1414d7350(TargetStruct* self)
{
    self->unk00 = 0;
    self->unk04 = 0;
    self->unk08 = 0;
    self->unk0c = static_cast<int32_t>(0x80000000);

    return self;
}
}   // namespace f4m_1414d7350

// @f4 0x1414d7370
namespace f4m_1414d7370 {
struct Object;
struct Arg1;

struct Object
{
	unsigned __int64 u0;
	unsigned int u8;
	unsigned int uc;
};

struct Arg1
{
	unsigned __int64 u0;
	unsigned int u8;
};

extern char DAT_14382a4d0[];
void FUN_1414d7e30(Object*, void*, unsigned __int64, unsigned int);

Object* FUN_1414d7370(Object* apThis, Arg1* apArg1)
{
	apThis->uc = 0x80000000;
	apThis->u0 = 0;
	apThis->u8 = 0;
	FUN_1414d7e30(apThis, DAT_14382a4d0, apArg1->u0, apArg1->u8);
	return apThis;
}
}   // namespace f4m_1414d7370

// @f4 0x1414d73b0
namespace f4m_1414d73b0 {
// Same code as 0x1400d9fc0 (matched). Original name unknown.
void* FUN_1414d73b0(void* value)
{
    return value;
}
}   // namespace f4m_1414d73b0

// @f4 0x1414d73c0
namespace f4m_1414d73c0 {
// Container heap allocator singleton (hkContainerHeapAllocator::s_alloc). Its vtable's
// fifth entry frees a block. // src: PDB 1.10.155
struct AllocatorVTable {
    void (*unk00)();
    void (*unk08)();
    void (*unk10)();
    void (*unk18)();
    void (*bufFree)(void* allocator, void* block, uint32_t byteCount);
};

struct HeapAllocator {
    AllocatorVTable* vtable;
};

extern HeapAllocator DAT_14382a4d0; // hkContainerHeapAllocator::s_alloc // src: PDB 1.10.155

// Polymorphic root of the Havok object hierarchy. // src: PDB 1.10.155
struct hkBaseObject {
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}  // dummy that fixes the vtable layout // src: PDB 1.10.155
};

// Reference-counted Havok base object. m_memSizeAndRefCount packs the allocation
// size in its high word and the reference count in its low word; a zero size
// disables reference counting. // src: CommonLibF4, PDB 1.10.155
struct hkReferencedObject : hkBaseObject {
    virtual const void* GetClassType() const { return nullptr; }
    virtual void DeleteThisReferencedObject() const {}
    union {
        volatile long m_memSizeAndRefCount;
        struct {
            uint16_t m_refCount;
            uint16_t m_memSize;
        };
    };
};

// One property slot: a referenced object plus its key and flags. // src: PDB 1.10.155
struct PropertyEntry {
    hkReferencedObject* m_object;  // 0x00 (hkRefPtr<hkReferencedObject>::m_pntr)
    uint16_t m_key;                // 0x08
    uint16_t m_flags;              // 0x0a
};

struct PropertyArray {
    PropertyEntry* m_data;         // 0x00
    int m_size;                    // 0x08
    int m_capacityAndFlags;        // 0x0c
};

struct hkRefCountedProperties {
    PropertyArray m_entries;
};

// Releases every property object in reverse order, then frees the entry array.
// src: PDB 1.10.155 (hkRefCountedProperties::~hkRefCountedProperties)
void FUN_1414d73c0(hkRefCountedProperties* properties)
{
    PropertyEntry* entries = properties->m_entries.m_data;
    int last = properties->m_entries.m_size - 1;
    __int64 index = last;
    if (last >= 0)
    {
        PropertyEntry* entry = &entries[index];
        do
        {
            hkReferencedObject* object = entry->m_object;
            if (object != nullptr && object->m_memSize != 0)
            {
                long previous;
                long updated;
                do
                {
                    previous = object->m_memSizeAndRefCount;
                    updated = previous ^ (((previous - 1) ^ previous) & 0xffff);
                } while (_InterlockedCompareExchange(&object->m_memSizeAndRefCount, updated, previous) != previous);
                if ((uint16_t)updated == 0)
                {
                    object->DeleteThisReferencedObject();
                }
            }
            entry->m_object = nullptr;
            --entry;
            --index;
        } while (index >= 0);
    }

    int capacity = properties->m_entries.m_capacityAndFlags;
    properties->m_entries.m_size = 0;
    if (capacity >= 0)
    {
        DAT_14382a4d0.vtable->bufFree(&DAT_14382a4d0, properties->m_entries.m_data,
                                      16 * (capacity & 0x3fffffff));
    }
    properties->m_entries.m_data = nullptr;
    properties->m_entries.m_capacityAndFlags = (int)0x80000000;
}
}   // namespace f4m_1414d73c0

// @f4 0x1414d7490
namespace f4m_1414d7490 {
// hkRefCountedProperties::removeProperty
// src: PC_PDB_2019 0x1414d7490

class hkRefCountedProperties {
public:
    typedef hkUint16 PropertyKey;

    struct Entry {
        hkRefPtr<hkReferencedObject> m_object;  // 00
        hkUint16 m_key;                         // 08
        hkUint16 m_flags;                       // 0A
    };

    void removeProperty(PropertyKey key);

    hkArray<Entry> m_entries;  // 00
};

void hkRefCountedProperties::removeProperty(PropertyKey key)
{
    for (int i = m_entries.getSize() - 1; i >= 0; --i) {
        if (m_entries[i].m_key == key) {
            m_entries.removeAt(i);
            return;
        }
    }
}
}   // namespace f4m_1414d7490

// @f4 0x1414d75a0
namespace f4m_1414d75a0 {
typedef uint64_t code_t(...);


void FUN_1416ddfb0(uint32_t a1,uint64_t a2,uint64_t a3,uint32_t a4);
uint64_t * FUN_1416de070(uint64_t *a1,int64_t a2,int a3);
void FUN_1416de130(uint64_t *a1);
int64_t FUN_14174d030(int64_t, uint64_t);
int64_t FUN_14174d0b0(int64_t a1,uint16_t a2);

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};
static inline void HkAddReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal + 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
    }
}
static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void FUN_1414d75a0(int64_t *a1,short a2,int64_t a3)
{

  int64_t l2;
  int64_t *pl3;
  int i4;
  uint64_t u5;
  int64_t l6;
  int64_t l7;


  uint8_t s238 [32];
  uint8_t s218 [512];
  
  i4 = (int)a1[1] + -1;
  l6 = (int64_t)i4;
  if (i4 >= 0) {
    l7 = l6 << 4;
    do {
      l2 = *a1;
      if (*(short *)(l2 + 8 + l7) == a2) {
        if ((a3 != 0)) {
          HkAddReference((void *)a3);
        }
        pl3 = *(int64_t **)(l2 + l7);
        if ((pl3 != (int64_t *)0x0)) {
          HkRemoveReference((void *)pl3);
        }
        *(int64_t *)(l2 + l7) = a3;
      }
      l7 = l7 + -0x10;
      l6 = l6 + -1;
    } while (l6 >= 0);
  }
  FUN_1416de070((uint64_t *)(s238),(int64_t)(s218),0x200);
  u5 = FUN_14174d030((int64_t)(s238),(uint64_t)("Failed to locate key "));
  u5 = FUN_14174d0b0(u5,a2);
  FUN_14174d030(u5,(uint64_t)(" among the existing properties!"));
  FUN_1416ddfb0(0x1d11daed,(uint64_t)(s218),(uint64_t)("Types\\Properties\\hkRefCountedProperties.cpp"),0x70);
                    
  FUN_1416de130((uint64_t *)(s238));
}
}   // namespace f4m_1414d75a0

// @f4 0x1414d7700
namespace f4m_1414d7700 {
// Havok 2014.1 hkRefCountedProperties.h
class hkRefCountedProperties
{
public:
	typedef hkUint16 PropertyKey;

	struct Entry
	{
		hkRefPtr<hkReferencedObject> m_object;
		PropertyKey m_key;
		hkUint16 m_flags;
	};

	hkReferencedObject* accessProperty(PropertyKey propertyKey) const;
	__forceinline int getNumKeys() const { return m_entries.getSize(); }
	__forceinline PropertyKey getKey(int idx) const { return m_entries[idx].m_key; }

protected:
	hkArray<Entry> m_entries;
};

// src: PC_PDB_2019 0x1414d7700
hkReferencedObject* hkRefCountedProperties::accessProperty(PropertyKey propertyKey) const
{
	hkReferencedObject* result = 0;
	const Entry* entries = m_entries.begin();
	for (int k = getNumKeys() - 1; k >= 0; k--)
	{
		if (getKey(k) == propertyKey)
		{
			result = entries[k].m_object;
			break;
		}
	}
	return result;
}
}   // namespace f4m_1414d7700

// @f4 0x1414d7750
namespace f4m_1414d7750 {
// Havok 2014.1 hkRefCountedProperties.h, only what this function uses.
class hkRefCountedProperties
{
	public:

		typedef hkUint16 PropertyKey;

		struct Entry
		{
			public:

				enum
				{
					INVALID_PROPERTY_KEY	= (PropertyKey)-1,
				};

				Entry()
				:	m_object(0)
				,	m_key(INVALID_PROPERTY_KEY)
				,	m_flags(0)
				{}

				__forceinline PropertyKey getKey() const			{ return m_key; }
				__forceinline void setKey(PropertyKey newKey)		{ m_key = newKey; }

			public:

				hkRefPtr<hkReferencedObject> m_object;
				PropertyKey m_key;
				hkUint16 m_flags;
		};

	protected:

		enum ReferenceCountHandling
		{
			REFERENCE_COUNT_INCREMENT,
			REFERENCE_COUNT_IGNORE,
		};

		void addPropertyInternal(PropertyKey propertyKey, hkReferencedObject* propertyObject, ReferenceCountHandling referenceHandling);

	protected:

		hkArray<Entry> m_entries;
};

// Replaces the object under a key, or appends a new entry for it.
// src: PC_PDB_2019 0x1414d7750
void hkRefCountedProperties::addPropertyInternal(PropertyKey propertyKey, hkReferencedObject* propertyObject, ReferenceCountHandling referenceHandling)
{
	for (int i = m_entries.getSize() - 1; i >= 0; i--)
	{
		Entry& entry = m_entries[i];
		if ( entry.getKey() == propertyKey )
		{
			if ( referenceHandling == REFERENCE_COUNT_INCREMENT )
			{
				entry.m_object = propertyObject;
			}
			else
			{
				entry.m_object = hkRefNew<hkReferencedObject>(propertyObject);
			}
			return;
		}
	}

	Entry& entry = m_entries.expandOne();
	entry.setKey(propertyKey);
	if ( referenceHandling == REFERENCE_COUNT_INCREMENT )
	{
		entry.m_object = propertyObject;
	}
	else
	{
		entry.m_object.setAndDontIncrementRefCount(propertyObject);
	}
}
}   // namespace f4m_1414d7750

// @f4 0x1414d79a0
namespace f4m_1414d79a0 {
// src: reasoned (Havok hkReferencedObject: the low 16 bits of the word count references, the high 16 bits hold the
// memory size, 0 for objects that are not reference counted)
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void unk08();
    virtual void unk10();
    virtual void deleteThisReferencedObject();

    void addReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
        }
    }

    void removeReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((uint16_t)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    union {
        volatile long memSizeAndRefCount;
        struct {
            uint16_t refCount;
            uint16_t memSize;
        };
    };
};

// An hkRefPtr<T> (one reference-counted Havok object pointer).  src: reasoned
struct hkRefPtr_1414d79a0 {
    // Takes a reference.
    hkRefPtr_1414d79a0(const hkRefPtr_1414d79a0& other)
    {
        if (other.object)
            other.object->addReference();
        object = other.object;
    }
    hkReferencedObject* object;
};

// A reference-counted object with two 16-bit values.  src: reasoned
struct hkRefPtrWithValues_1414d79a0 {
    // Takes a reference, copies the values.
    hkRefPtrWithValues_1414d79a0(const hkRefPtrWithValues_1414d79a0& other) : object(other.object), first(other.first), second(other.second) {}
    hkRefPtr_1414d79a0 object;
    uint16_t first;
    uint16_t second;
};

// src: reasoned name (copy-constructs count elements in place, as hkArrayUtil does)
void CopyConstructHavokReferences_1414d79a0(hkRefPtrWithValues_1414d79a0* destination, int count, const hkRefPtrWithValues_1414d79a0* source)
{
    for (int i = 0; i < count; i++)
        new (&destination[i]) hkRefPtrWithValues_1414d79a0(source[i]);
}
}   // namespace f4m_1414d79a0

// @f4 0x1414d7a20
namespace f4m_1414d7a20 {
struct HavokClass;
struct StatisticsCollector;

struct HavokObject
{
    virtual ~HavokObject();
    virtual const HavokClass* GetClassType() const;
    virtual void CalculateContentStatistics(StatisticsCollector*) const;
    virtual void DeleteThisReferencedObject() const;

    union ReferenceState
    {
        long word;
        volatile long atomic;
        struct
        {
            uint16_t count;
            uint16_t allocationSize;
        } halves;
        struct
        {
            unsigned long count : 16;
            unsigned long allocationSize : 16;
        } bits;
    } state;

    void RemoveReference()
    {
        if (state.halves.allocationSize)
        {
            long previous;
            uint32_t next;
            do
            {
                previous = state.atomic;
                ReferenceState updated;
                updated.word = previous;
                --updated.bits.count;
                next = updated.word;
            }
            while (_InterlockedCompareExchange(&state.atomic, next, previous) != previous);

            if (!static_cast<uint16_t>(next))
                DeleteThisReferencedObject();
        }
    }
};

struct PhysicsEntry
{
    HavokObject* object;
    uint64_t attributes;
};

void FUN_1414d7a20(PhysicsEntry* entries, int32_t count)
{
    ptrdiff_t index = count - 1;
    if (index >= 0)
    {
        PhysicsEntry* entry = entries + index;
        do
        {
            if (entry->object)
                entry->object->RemoveReference();
            entry->object = 0;
            --entry;
        }
        while (--index >= 0);
    }
}
}   // namespace f4m_1414d7a20

// @f4 0x1414d7c00
namespace f4m_1414d7c00 {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern hkMemoryAllocator DAT_14382a4d0;

inline hkMemoryAllocator& getAllocator()
{
    return DAT_14382a4d0;
}

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void unknown08();
    virtual void unknown10();
    virtual void deleteThisReferencedObject();

    void removeReference()
    {
        if (m_memSize != 0)
        {
            unsigned int newValue;
            long oldValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue - 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((unsigned short)newValue == 0)
            {
                deleteThisReferencedObject();
            }
        }
    }

    union
    {
        volatile long m_memSizeAndRefCount;
        struct
        {
            unsigned short m_refCount;
            unsigned short m_memSize;
        };
    };
};

struct Entry
{
    hkReferencedObject* object;
    unsigned long long value;
};

struct EntryArray
{
    Entry* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void FUN_1414d7c00(EntryArray* array)
{
    Entry* data = array->m_data;
    for (long long i = array->m_size - 1; i >= 0; --i)
    {
        hkReferencedObject* object = data[i].object;
        if (object)
        {
            object->removeReference();
        }
        data[i].object = 0;
    }
    array->m_size = 0;
    if (array->m_capacityAndFlags >= 0)
    {
        getAllocator().bufFree(array->m_data, (array->m_capacityAndFlags & 0x3fffffff) * 16);
    }
    array->m_data = 0;
    array->m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_1414d7c00

// @f4 0x1414d7ce0
namespace f4m_1414d7ce0 {
class hkClass;

class hkReferencedObject1414d7ce0 {
public:
    virtual ~hkReferencedObject1414d7ce0();
    virtual void ReservedVirtual();
    virtual const hkClass* GetClassType() const;
    virtual void DeleteThisReferencedObject();

    struct ReferenceFields1414d7ce0 {
        uint16_t referenceCount;
        uint16_t memorySizeAndFlags;
    };

    union ReferenceState {
        ReferenceFields1414d7ce0 fields;
        volatile long packed;
    } reference;
};

// src: reasoned name from decrementing the packed Havok reference count and clearing the slot.
void ResetHavokReferenceSlot_1414d7ce0(hkReferencedObject1414d7ce0*& slot)
{
    const uint32_t referenceCountMask = 0xffff;
    hkReferencedObject1414d7ce0* object = slot;
    if (object && object->reference.fields.memorySizeAndFlags != 0) {
        long previous;
        long next;
        do {
            previous = object->reference.packed;
            const uint32_t bits = static_cast<uint32_t>(previous);
            next = static_cast<long>(bits ^ ((bits ^ (bits - 1)) & referenceCountMask));
        } while (_InterlockedCompareExchange(&object->reference.packed, next, previous) != previous);
        if ((next & referenceCountMask) == 0) {
            object->DeleteThisReferencedObject();
        }
    }
    slot = nullptr;
}
}   // namespace f4m_1414d7ce0

// @f4 0x1414d7d40
namespace f4m_1414d7d40 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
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
extern hkThreadLocalData<hkMemoryRouter*> DAT_145b02960;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *DAT_145b02960.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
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

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void FUN_1414d7d40(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x10);
    }
}
}   // namespace f4m_1414d7d40

// @f4 0x1414d7da0
namespace f4m_1414d7da0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long DAT_145b02960;     // hkMemoryRouter::s_memoryRouter (TLS index)

// src: Havok SDK (hkMemoryAllocator virtual order)
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);     // 0x10
};

class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance() { return *(hkMemoryRouter*)TlsGetValue(DAT_145b02960); }
    hkMemoryAllocator& heap() { return *m_heap; }

    char pad00[0x58];
    hkMemoryAllocator* m_heap;          // 0x58
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void Slot1();
    virtual void Slot2();
    virtual void deleteThisReferencedObject();   // 0x18

    void removeReference()
    {
        if (m_memSizeAndFlags)
        {
            long expected;
            long updated;
            do
            {
                expected = m_refAndSize;
                updated = (((expected - 1) ^ expected) & 0xffff) ^ expected;
            } while (_InterlockedCompareExchange(&m_refAndSize, updated, expected) != expected);
            if ((updated & 0xffff) == 0)
                deleteThisReferencedObject();
        }
    }

    union
    {
        volatile long m_refAndSize;
        struct
        {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
    };
};

namespace hkRefCountedProperties
{
struct Entry
{
    hkReferencedObject* m_object;
    unsigned short m_key;
    unsigned short m_flags;

    ~Entry() throw()
    {
        if (m_object)
            m_object->removeReference();
        m_object = 0;
    }

    void operator delete(void* p, size_t nbytes)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, (int)nbytes);
    }

    void* FUN_1414d7da0(uint32_t flags);
};

void* Entry::FUN_1414d7da0(uint32_t flags)
{
    this->~Entry();
    if (flags & 1)
        operator delete(this, sizeof(*this));
    return this;
}
}
}   // namespace f4m_1414d7da0

// @f4 0x1414d7f10
namespace f4m_1414d7f10 {
// FUN_1414d7f10: empties an array of 16-byte entries that each hold a reference-counted object pointer, releasing each
// reference from the last entry to the first, and gives the buffer back to the given allocator unless the array does
// not own it.
// Written after the Havok 2014.1.0 SDK headers (hkArrayBase, hkArrayUtil, hkRefPtr, hkReferencedObject,
// hkMemoryAllocator), whose HK_FORCE_INLINE is __forceinline on this compiler; private stand-ins of those classes until
// include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

// src: Havok 2014.1.0 SDK, Common/Base/Object/hkBaseObject.h
class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

// src: Havok 2014.1.0 SDK, Common/Base/Object/hkReferencedObject.h and .inl
class hkClass;

class hkReferencedObject : public hkBaseObject
{
public:
    virtual const hkClass* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }

    void removeReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            long* addr = reinterpret_cast<long*>(const_cast<uint32_t*>(&m_memSizeAndRefCount));
            uint32_t oldVal, newVal;
            do
            {
                oldVal = *addr;
                newVal = (oldVal & 0xFFFF0000) | (((oldVal & 0xFFFF) - 1) & 0xFFFF);
            } while (_InterlockedCompareExchange(addr, newVal, oldVal) != (long)oldVal);

            if ((newVal & 0xFFFF) == 0)
                deleteThisReferencedObject();
        }
    }

    uint32_t m_memSizeAndRefCount;
};

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkRefPtr.h and .inl
template <class TYPE>
class hkRefPtr
{
public:
    __forceinline ~hkRefPtr()
    {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }

    TYPE* m_pntr;
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the class-type overload)
struct hkArrayUtil
{
    template <class T>
    static __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
            static_cast<T*>(t)[i].~T();
    }
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and .inl
template <class T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = (int)0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void FUN_1414d7f10(hkMemoryAllocator& alloc);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T>
void hkArrayBase<T>::FUN_1414d7f10(hkMemoryAllocator& alloc)
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
    {
        int numBytes = getCapacity() * sizeof(T);
        alloc.bufFree(m_data, numBytes);
    }
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}

struct Entry
{
    hkRefPtr<hkReferencedObject> object;
    uint8_t unknown008[0x8];
};

template void hkArrayBase<Entry>::FUN_1414d7f10(hkMemoryAllocator& alloc);
}   // namespace f4m_1414d7f10

// @f4 0x1414d7fe0
namespace f4m_1414d7fe0 {
typedef unsigned short hkUint16;

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

    // Default-constructs n elements (the non-POD path).
    template<typename T>
    static void construct(T* t, int n)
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
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // Appends one default-constructed element and returns it.
    // src: PC_PDB_2019 0x1414d7fe0
    T& _expandOne(hkMemoryAllocator& alloc)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        hkArrayUtil::construct(m_data + m_size, 1);
        return m_data[m_size++];
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkReferencedObject;

template<typename T>
class hkRefPtr
{
public:
    hkRefPtr() : m_pntr(0) {}

    T* m_pntr;
};

class hkRefCountedProperties
{
public:
    enum
    {
        INVALID_PROPERTY_KEY = 0xffff
    };

    struct Entry
    {
        Entry() : m_key(INVALID_PROPERTY_KEY), m_flags(0) {}

        hkRefPtr<hkReferencedObject> m_object;
        hkUint16                     m_key;
        hkUint16                     m_flags;
    };
};

template hkRefCountedProperties::Entry& hkArrayBase<hkRefCountedProperties::Entry>::_expandOne(hkMemoryAllocator& alloc);
}   // namespace f4m_1414d7fe0
