// src/f4staging/f4blk_1426f0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include <stddef.h>
#include <intrin.h>
#include <new>
#include "BSScrapArray.h"

// @f4 0x1426fc330
namespace f4m_1426fc330 {
struct Entry {
    void* key;
    void* field_08;
    void* value;
};

struct Table {
    uint32_t field_00;
    uint32_t capacity;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* allocator;
    Entry* entries;
};

extern void FUN_141b10830(uint32_t* hash, void* key, int flags);
extern Entry* FUN_141b13f70(void* allocator, size_t bytes, int alignment);
extern void FUN_141b14580(void* allocator, void* memory);
extern void FUN_1426fc530(Table* table, Entry* entries, uint32_t hash, Entry* entry);

// Grows a hash table's entry array and reinserts the old entries.
void FUN_1426fc330(Table* table) {
    uint32_t oldCount = table->capacity;
    Entry* oldEntries = table->entries;
    uint32_t newCount = oldCount != 0 ? oldCount * 2 : 8;
    Entry* fresh = FUN_141b13f70(table->allocator, newCount * sizeof(Entry), 16);
    table->capacity = newCount;
    table->field_08 = newCount;
    table->entries = fresh;
    table->field_0c = newCount;
    if (fresh != 0 && newCount != 0) {
        Entry* entry = fresh;
        uint32_t remaining = newCount;
        do {
            entry->value = 0;
            ++entry;
            --remaining;
        } while (remaining != 0);
    }
    if (oldEntries != 0) {
        Entry* entry = oldEntries;
        uint32_t remaining = oldCount;
        while (remaining != 0) {
            --remaining;
            if (entry->value != 0) {
                uint32_t hash;
                FUN_141b10830(&hash, entry->key, 0);
                FUN_1426fc530(table, table->entries, hash, entry);
            }
            ++entry;
        }
        FUN_141b14580(table->allocator, oldEntries);
    }
}
}   // namespace f4m_1426fc330

// @f4 0x1426fc410
namespace f4m_1426fc410 {
struct ScrapHeap;

void* FUN_141b13f70(ScrapHeap* heap, size_t size, uint32_t alignment);

// One 24-byte slot of the table; next is null while the slot is free.
struct ScrapEntry
{
    uint64_t key;
    uint64_t value;
    ScrapEntry* next;  // 0x10
};

// Scatter table whose slots live on a scrap heap.
struct ScrapHashMap
{
    uint32_t unk00;
    uint32_t capacity;    // 0x04
    uint32_t freeCount;   // 0x08
    uint32_t freeIndex;   // 0x0c
    void* sentinel;       // 0x10
    ScrapHeap* heap;      // 0x18
    ScrapEntry* entries;  // 0x20

    void FUN_1426fc410(uint32_t minCapacity);
};

// Allocates room for at least minCapacity entries (rounded up to a power of two) when the table has none yet.
void ScrapHashMap::FUN_1426fc410(uint32_t minCapacity)
{
    if (minCapacity && !entries && !capacity)
    {
        uint32_t size = 1;
        uint32_t shifts = 31;
        while (size < minCapacity && shifts--)
            size += size;
        entries = static_cast<ScrapEntry*>(FUN_141b13f70(heap, size * sizeof(ScrapEntry), 16));
        if (entries)
        {
            capacity = size;
            freeCount = size;
            freeIndex = size;
            ScrapEntry* entry = entries;
            for (uint32_t remaining = size; remaining; --remaining)
            {
                entry->next = 0;
                ++entry;
            }
        }
    }
}
}   // namespace f4m_1426fc410

// @f4 0x1426fc4e0
namespace f4m_1426fc4e0 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void FUN_1426fc4e0(uint32_t count);
};

void FUN_141b10f40(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::FUN_1426fc4e0(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    FUN_141b10f40(this, functor, oldCapacity, count, 8);
}
}   // namespace f4m_1426fc4e0

// @f4 0x1426fc530
namespace f4m_1426fc530 {
struct ScatterEntry
{
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* FUN_1426fbb10(ScatterTable* table, ScatterEntry* entries);
extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool FUN_1426fc530(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = FUN_1426fbb10(table, entries);
            uint32_t residentHash;
            FUN_141b10830(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_1426fc530

// @f4 0x1426fc680
namespace f4m_1426fc680 {
struct HashMap_1426fc680
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_1426f9a50(HashMap_1426fc680* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_1426fc330(HashMap_1426fc680* map);

void FUN_1426fc680(HashMap_1426fc680* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_1426f9a50(map, map->entries, keyHash, key, value, &result))
        FUN_1426fc330(map);
}
}   // namespace f4m_1426fc680

// @f4 0x1426fc710
namespace f4m_1426fc710 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern char DAT_1438cc980[];
void __fastcall FUN_141b0f450(char*, uint32_t*);
void __fastcall FUN_141b0f2e0(void*, void*, bool);
void __fastcall FUN_14054afd0(void*);
bool __fastcall FUN_141b10ff0(void*, uint32_t, uint32_t);
bool __fastcall FUN_141b11070(void*, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
void __fastcall FUN_14054e9a0(void*, uint32_t, uint32_t);
}

struct RefObj {
    volatile long refCount;
};

struct SmartPtr {
    RefObj* ptr;
    __forceinline SmartPtr() : ptr(0) {}
    __forceinline ~SmartPtr() {
        RefObj* p = ptr;
        if (p) {
            if (_InterlockedDecrement(&p->refCount) == 0) {
                FUN_14054afd0(p);
                if (DAT_1438cce00 != 2) {
                    FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
                }
                FUN_141b0f2e0(DAT_1438cc980, p, false);
            }
        }
    }
};

struct SmartPtrHeapAlloc {
    SmartPtr* data;
    uint32_t capacity;
    uint32_t pad;
};

struct SmartPtrArray : public SmartPtrHeapAlloc {
    uint32_t size;

    __forceinline void ConstructItems(uint32_t start, uint32_t count) {
        SmartPtr* p = &data[start];
        if (count != 0) {
            size_t i = count;
            do {
                new (p) SmartPtr();
                ++p;
            } while (--i);
        }
    }

    __forceinline void Clear() {
        if (data) {
            SmartPtr* p = data;
            uint32_t count = size;
            if (count != 0) {
                size_t i = count;
                do {
                    p->~SmartPtr();
                    ++p;
                } while (--i);
            }
            size = 0;
        }
    }

    // src: PC_PDB_2019 0x1426fc710
    bool FUN_1426fc710(uint32_t newSize);
};

bool SmartPtrArray::FUN_1426fc710(uint32_t newSize) {
    bool ok = true;
    if (newSize == 0) {
        Clear();
    } else if (newSize == size) {
        ok = true;
    } else if (newSize > capacity) {
        if (capacity == 0) {
            ok = FUN_141b10ff0(this, newSize, sizeof(SmartPtr));
        } else {
            ok = FUN_141b11070(this, newSize, size, 0, 0, sizeof(SmartPtr));
        }
        if (ok) {
            ConstructItems(size, newSize - size);
        }
    } else if (newSize < size) {
        FUN_14054e9a0(this, newSize, size - newSize);
    } else {
        ConstructItems(size, newSize - size);
    }
    if (ok) {
        size = newSize;
    }
    return ok;
}
}   // namespace f4m_1426fc710

// @f4 0x1426fc980
namespace f4m_1426fc980 {
// src: PC_PDB_2019 0x1426fc980

class BSBitWriter {
public:
    uint64_t* m_buf;
    uint64_t m_bitOffset;

    void Write(uint64_t aBits, uint64_t aCount);
};

void BSBitWriter::Write(uint64_t aBits, uint64_t aCount) {
    uint64_t offset = m_bitOffset;
    uint64_t newOffset = offset + aCount;
    uint64_t mask = (1ULL << aCount) - 1;
    aBits &= mask;

    *m_buf = (*m_buf & ~(mask << offset)) | (aBits << offset);
    if (newOffset > 64) {
        uint64_t rem = 64 - m_bitOffset;
        m_buf[1] = (m_buf[1] & ~(mask >> rem)) | (aBits >> rem);
    }

    m_bitOffset = newOffset & 63;
    m_buf += newOffset >> 6;
}
}   // namespace f4m_1426fc980

// @f4 0x1426fca10
namespace f4m_1426fca10 {
// src: PC_PDB_2019 0x1426fca10
// BSBitWriter::ZeroToAlignment
class BSBitWriter
{
public:
    void ZeroToAlignment(uint64_t auiBitAlign);

private:
    uint64_t* m_puiData;     // +0x00: current qword in the output buffer
    uint64_t m_uiBitOffset;  // +0x08: bit position inside that qword
};

void BSBitWriter::ZeroToAlignment(uint64_t auiBitAlign)
{
    uint64_t uiBitOffset = m_uiBitOffset;
    uint64_t uiRemainder = (auiBitAlign - 1) & uiBitOffset;
    if (!uiRemainder)
        return;

    uint64_t uiBitCount = auiBitAlign - uiRemainder;
    uint64_t uiNewOffset = uiBitOffset + uiBitCount;
    uint64_t uiMask = (static_cast<uint64_t>(1) << uiBitCount) - 1;
    uint64_t uiZero = 0;

    m_puiData[0] = (m_puiData[0] & ~(uiMask << uiBitOffset)) | (uiZero << uiBitOffset);
    if (uiNewOffset > 64)
    {
        uint64_t uiShift = 64 - m_uiBitOffset;
        m_puiData[1] = (m_puiData[1] & ~(uiMask >> uiShift)) | (uiZero >> uiShift);
    }

    m_uiBitOffset = uiNewOffset & 0x3F;
    m_puiData += uiNewOffset >> 6;
}
}   // namespace f4m_1426fca10

// @f4 0x1426fcb40
namespace f4m_1426fcb40 {
// src: PC_PDB_2019 0x1426fcb40
// BSScript::TypeInfo::TypeInfo(const BSTSmartPointer<ObjectTypeInfo>&, bool): stores the object type
// pointer (tagged with the array bit) or, without a type, the raw object / object-array type code.

namespace BSScript
{
	class ObjectTypeInfo;

	template <class T>
	class BSTSmartPointer
	{
	public:
		T* get() const { return pPtr; }
		T* pPtr;
	};

	class TypeInfo
	{
	public:
		enum RawType
		{
			kObject = 1,
			kObjectArray = 11
		};

		union Data
		{
			RawType eRawType;
			ObjectTypeInfo* pComplexTypeInfo;
			uintptr_t uiRawValue;
		};

		TypeInfo* FUN_1426fcb40(const BSTSmartPointer<ObjectTypeInfo>& arObjTypeInfo, bool abIsArray);

		Data kData;
	};

	TypeInfo* TypeInfo::FUN_1426fcb40(const BSTSmartPointer<ObjectTypeInfo>& arObjTypeInfo, bool abIsArray)
	{
		if (arObjTypeInfo.get())
		{
			uintptr_t uiValue = reinterpret_cast<uintptr_t>(arObjTypeInfo.get());
			if (abIsArray)
				uiValue |= 1;
			kData.uiRawValue = uiValue;
		}
		else
		{
			Data kType;
			kType.eRawType = abIsArray ? kObjectArray : kObject;
			kData = kType;
		}
		return this;
	}
}
}   // namespace f4m_1426fcb40

// @f4 0x1426fcb80
namespace f4m_1426fcb80 {
uint64_t FUN_1426fcb80(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    if (!(arg2 == 0)) {
        if (!(static_cast<uint8_t>(arg3) == 0)) {
            *reinterpret_cast<uint64_t*>(arg1) = (arg2 | 1);
            return arg1;
        }
        *reinterpret_cast<uint64_t*>(arg1) = arg2;
        return arg1;
    }
    *reinterpret_cast<uint32_t*>(arg1) = (static_cast<uint8_t>(arg3) != 0) ? 11 : 1;
    return arg1;
}
}   // namespace f4m_1426fcb80

// @f4 0x1426fcbc0
namespace f4m_1426fcbc0 {
// Sets a tag/handle: bit 0 of an existing non-zero handle is set when asked,
// otherwise a small default code is stored. Returns the destination.
uint64_t* FUN_1426fcbc0(uint64_t* out, uint64_t* handle, bool setBit)
{
    if (*handle) {
        uint64_t value = *handle;
        if (setBit) {
            value |= 1;
        }
        *out = value;
    } else {
        union {
            uint32_t code;
            uint64_t value;
        } temp;
        temp.code = setBit ? 0x11 : 7;
        *out = temp.value;
    }
    return out;
}
}   // namespace f4m_1426fcbc0

// @f4 0x1426fcc00
namespace f4m_1426fcc00 {
uint64_t FUN_1426fcc00(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    if (!(arg2 == 0)) {
        if (!(static_cast<uint8_t>(arg3) == 0)) {
            *reinterpret_cast<uint64_t*>(arg1) = (arg2 | 1);
            return arg1;
        }
        *reinterpret_cast<uint64_t*>(arg1) = arg2;
        return arg1;
    }
    *reinterpret_cast<uint32_t*>(arg1) = (static_cast<uint8_t>(arg3) != 0) ? 0x11 : 7;
    return arg1;
}
}   // namespace f4m_1426fcc00

// @f4 0x1426fcc40
namespace f4m_1426fcc40 {
namespace BSScript
{
class ObjectTypeInfo;
class IComplexType;

class TypeInfo
{
public:
    enum RawType : unsigned int
    {
        kNone,
        kObject,
        kString,
        kInt,
        kFloat,
        kBool,
        kVar,
        kStruct,
        kObjectArray = 11,
        kStructArray = 17,
        kArrayEnd
    };

    ObjectTypeInfo* GetObjectTypeInfo() const;

private:
    bool IsArray() const
    {
        return (rawType >= kObjectArray && rawType <= kStructArray) ||
               (rawType >= kArrayEnd && (bits & 1) != 0);
    }

    IComplexType* QComplexTypePtr() const;

    union
    {
        RawType rawType;
        uintptr_t bits;
        IComplexType* complexType;
    };
};

class IComplexType
{
public:
    virtual ~IComplexType();
    virtual TypeInfo::RawType GetRawType() const = 0;
};

class ObjectTypeInfo : public IComplexType
{};

inline IComplexType* TypeInfo::QComplexTypePtr() const
{
    if (rawType < kArrayEnd)
        return nullptr;
    if (IsArray())
        return reinterpret_cast<IComplexType*>(bits & ~uintptr_t(1));
    return complexType;
}

// src: PC_PDB_2019 0x1426fcc40
ObjectTypeInfo* TypeInfo::GetObjectTypeInfo() const
{
    if (IsArray())
        return nullptr;
    IComplexType* type = QComplexTypePtr();
    if (type && type->GetRawType() == kObject)
        return static_cast<ObjectTypeInfo*>(type);
    return nullptr;
}
} // namespace BSScript
}   // namespace f4m_1426fcc40

// @f4 0x1426fcca0
namespace f4m_1426fcca0 {
class IComplexType
{
public:
    virtual ~IComplexType();
    virtual uint32_t GetType() const;
};

class StructTypeInfo;

// Script type id: a raw type below 0x12, otherwise a complex type pointer whose low bit marks an array.
class TypeInfo
{
public:
    union
    {
        uint64_t raw;
        uint32_t rawType;
        IComplexType* complexType;
    };

    bool IsArrayRawType() const { return rawType - 11 <= 6; }
    bool IsArrayRawTypeRange() const { return rawType >= 11 && rawType <= 17; }
    bool IsComplex() const { return rawType >= 0x12; }

    StructTypeInfo* FUN_1426fcca0() const;
};

// Returns the struct type described by this type, or null when it is not a single struct.
StructTypeInfo* TypeInfo::FUN_1426fcca0() const
{
    if (!IsArrayRawType() && IsComplex())
    {
        uint64_t value = raw;
        if (!(raw & 1))
        {
            // Strip the array flag from the complex type pointer.
            if (IsArrayRawTypeRange() || (value & 1))
                value &= ~static_cast<uint64_t>(1);
            IComplexType* type = reinterpret_cast<IComplexType*>(value);
            if (type && type->GetType() == 7)
                return reinterpret_cast<StructTypeInfo*>(type);
        }
    }
    return 0;
}
}   // namespace f4m_1426fcca0

// @f4 0x1426fcd00
namespace f4m_1426fcd00 {
struct Castable_1426fcd00
{
    virtual void unk00();
    virtual uint32_t unk08();
};

struct TaggedValue_1426fcd00
{
    uint64_t value;                      
};

Castable_1426fcd00* FUN_1426fcd00(TaggedValue_1426fcd00* obj)
{
    uint32_t type = (uint32_t)obj->value;

    if ((type >= 0xb && type <= 0x11) || (type >= 0x12 && (type & 1) != 0))
    {
        if (type >= 0x12)
        {
            uint64_t ptr;
            if ((type >= 0xb && type <= 0x11) || (obj->value & 1) != 0)
                ptr = obj->value & ~(uint64_t)1;
            else
                ptr = obj->value;

            if (ptr != 0)
            {
                if (((Castable_1426fcd00*)ptr)->unk08() == 1)
                    return (Castable_1426fcd00*)ptr;
            }
        }
    }
    return 0;
}
}   // namespace f4m_1426fcd00

// @f4 0x1426fcd60
namespace f4m_1426fcd60 {
typedef int64_t code_t(...);

int64_t * FUN_1426fcd60(uint64_t * __restrict a1)
{
  int64_t *pl3;
  int i2;
  uint32_t u1;

  u1 = (int32_t)*a1;
  if (((u1 - 0xb <= 6) || ((u1 >= 0x12 && ((u1 & 1) != 0)))) && (u1 >= 0x12)) {
    if (((unsigned int)((unsigned int)*a1) - 0xb <= 6) || (pl3 = (int64_t *)*a1, 0 != ((uint64_t)pl3 & 1))) {
      pl3 = (int64_t *)(*a1 & 0xfffffffffffffffe);
    }
    if ((int64_t *)0x0 != pl3) {
      i2 = (unsigned int)((**(code_t **)(*pl3 + 8))(pl3));
      if (i2 == 7) {
        return pl3;
      }
    }
  }
  return (int64_t *)0x0;
}
}   // namespace f4m_1426fcd60

// @f4 0x1426fcdc0
namespace f4m_1426fcdc0 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_14307a888[];
}

void FUN_1426fcdc0(void* self)
{
    *(void**)self = DAT_14307a888;
}
}   // namespace f4m_1426fcdc0

// @f4 0x1426fcdd0
namespace f4m_1426fcdd0 {
// src: REASONED exchanges the selected fields after reading both values.
void ExchangeQwordFieldsAt0And0_1426fcdd0(uint64_t* a, uint64_t* b) {
    const uint64_t first = a[0];
    const uint64_t second = b[0];
    b[0] = first;
    a[0] = second;
}
}   // namespace f4m_1426fcdd0

// @f4 0x1426fcde0
namespace f4m_1426fcde0 {
// Returns the object it is handed unchanged.
void* FUN_1426fcde0(void* object)
{
    return object;
}
}   // namespace f4m_1426fcde0

// @f4 0x1426fcdf0
namespace f4m_1426fcdf0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_14307a888[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_1426fcdf0(void** self, uint32_t flags) {
    *self = DAT_14307a888;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1426fcdf0

// @f4 0x1426fce40
namespace f4m_1426fce40 {
class Value_1426fce40 {
public:
    virtual void Unk00();
    virtual int32_t GetType();  // slot 1
};

// The value when it has type 1, otherwise null.
Value_1426fce40* FUN_1426fce40(Value_1426fce40* value)
{
    if (value && value->GetType() == 1) {
        return value;
    }
    return 0;
}
}   // namespace f4m_1426fce40

// @f4 0x1426fce70
namespace f4m_1426fce70 {
class Value_1426fce70 {
public:
    virtual void Unk00();
    virtual int32_t GetType();  // slot 1
};

// The value when it has type 7, otherwise null.
Value_1426fce70* FUN_1426fce70(Value_1426fce70* value)
{
    if (value && value->GetType() == 7) {
        return value;
    }
    return 0;
}
}   // namespace f4m_1426fce70

// @f4 0x1426fcec0
namespace f4m_1426fcec0 {
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    void DestructItems(uint32_t index, uint32_t count)
    {
        T* items = static_cast<T*>(this->data) + index;
        for (uint32_t i = 0; i < count; ++i) {
            items[i].~T();
        }
    }

    void Clear(bool freeMemory)
    {
        if (this->data) {
            DestructItems(0, size);
            if (freeMemory) {
                this->Deallocate();
            }
            size = 0;
        }
    }

    void ConstructDefaultItems(uint32_t index, uint32_t count)
    {
        T* items = static_cast<T*>(this->data) + index;
        for (uint32_t i = 0; i < count; ++i) {
            new (&items[i]) T();
        }
    }

    bool SetSize(uint32_t newSize)
    {
        bool result = true;
        if (newSize == 0) {
            Clear(false);
        } else if (newSize != size) {
            if (newSize > this->capacity) {
                if (this->capacity == 0) {
                    result = this->Allocate(newSize, sizeof(T));
                } else {
                    result = this->Reallocate(newSize, size, 0, 0, sizeof(T));
                }
                if (!result) {
                    return false;
                }
                ConstructDefaultItems(size, newSize - size);
            } else if (newSize < size) {
                DestructItems(newSize, size - newSize);
            } else {
                ConstructDefaultItems(size, newSize - size);
            }
        }
        size = newSize;
        return result;
    }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

namespace BSScript
{
    class Variable
    {
    public:
        ~Variable() { Cleanup(); }

    private:
        void Cleanup();

        uint64_t varType;  // 00
        uint64_t value;    // 08
    };

    bool ZeroFunctionArguments(BSScrapArray<Variable>& args);
}

// src: PC_PDB_2019 0x1426fcec0
bool BSScript::ZeroFunctionArguments(BSScrapArray<Variable>& args)
{
    return args.SetSize(0);
}
}   // namespace f4m_1426fcec0

// @f4 0x1426fcf30
namespace f4m_1426fcf30 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_142d92450[];
}

void FUN_1426fcf30(void* self)
{
    *(void**)self = DAT_142d92450;
}
}   // namespace f4m_1426fcf30

// @f4 0x1426fcf50
namespace f4m_1426fcf50 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_142d92470[];
}

void FUN_1426fcf50(void* self)
{
    *(void**)self = DAT_142d92470;
}
}   // namespace f4m_1426fcf50

// @f4 0x1426fcf70
namespace f4m_1426fcf70 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_142d92490[];
}

void FUN_1426fcf70(void* self)
{
    *(void**)self = DAT_142d92490;
}
}   // namespace f4m_1426fcf70

// @f4 0x1426fcf90
namespace f4m_1426fcf90 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_14307a8a0[];
}

void FUN_1426fcf90(void* self)
{
    *(void**)self = DAT_14307a8a0;
}
}   // namespace f4m_1426fcf90

// @f4 0x1426fcfb0
namespace f4m_1426fcfb0 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_14307a8b8[];
}

void FUN_1426fcfb0(void* self)
{
    *(void**)self = DAT_14307a8b8;
}
}   // namespace f4m_1426fcfb0

// @f4 0x1426fcfd0
namespace f4m_1426fcfd0 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_14307a990[];
}

void FUN_1426fcfd0(void* self)
{
    *(void**)self = DAT_14307a990;
}
}   // namespace f4m_1426fcfd0

// @f4 0x1426fcff0
namespace f4m_1426fcff0 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_14307a9c8[];
}

void FUN_1426fcff0(void* self)
{
    *(void**)self = DAT_14307a9c8;
}
}   // namespace f4m_1426fcff0
