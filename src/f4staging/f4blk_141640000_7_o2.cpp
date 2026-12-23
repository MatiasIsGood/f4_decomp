// src/f4staging/f4blk_141640000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include "BSScrapArray.h"
#include <stdint.h>

// @f4 0x141647010
namespace f4m_141647010 {
struct HashMap_141647010
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_14162d570(HashMap_141647010* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_141643fb0(HashMap_141647010* map);

void FUN_141647010(HashMap_141647010* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_14162d570(map, map->entries, keyHash, key, value, &result))
        FUN_141643fb0(map);
}
}   // namespace f4m_141647010

// @f4 0x1416470a0
namespace f4m_1416470a0 {
struct HashMap_1416470a0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_14162d710(HashMap_1416470a0* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_141644080(HashMap_1416470a0* map);

void FUN_1416470a0(HashMap_1416470a0* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_14162d710(map, map->entries, keyHash, key, value, &result))
        FUN_141644080(map);
}
}   // namespace f4m_1416470a0

// @f4 0x141647130
namespace f4m_141647130 {
struct HashMap_141647130
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_14162d8b0(HashMap_141647130* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_141644150(HashMap_141647130* map);

void FUN_141647130(HashMap_141647130* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_14162d8b0(map, map->entries, keyHash, key, value, &result))
        FUN_141644150(map);
}
}   // namespace f4m_141647130

// @f4 0x1416471c0
namespace f4m_1416471c0 {
struct HashMap_1416471c0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_14162dab0(HashMap_1416471c0* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_141644230(HashMap_1416471c0* map);

void FUN_1416471c0(HashMap_1416471c0* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_14162dab0(map, map->entries, keyHash, key, value, &result))
        FUN_141644230(map);
}
}   // namespace f4m_1416471c0

// @f4 0x141647250
namespace f4m_141647250 {
struct HashMap_141647250
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_14162dcb0(HashMap_141647250* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_141644300(HashMap_141647250* map);

void FUN_141647250(HashMap_141647250* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_14162dcb0(map, map->entries, keyHash, key, value, &result))
        FUN_141644300(map);
}
}   // namespace f4m_141647250

// @f4 0x141647310
namespace f4m_141647310 {
extern "C" {
bool FUN_141b10ff0(BSTArrayHeapAllocator* alloc, uint32_t count, uint32_t itemSize);
bool FUN_141b11070(BSTArrayHeapAllocator* alloc, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);
bool FUN_141b112d0(void* alloc, uint32_t count, uint32_t itemSize);
bool FUN_141b11360(void* alloc, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);
bool FUN_141b119a0(void* alloc, uint32_t count, uint32_t itemSize, uint32_t localSize);
bool FUN_141b11a60(void* alloc, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize, uint32_t localSize);
void FUN_141b11be0(void* alloc);
void FUN_141b10fc0(void* base);
void FUN_140021bd0(void* ptr);
}

extern "C" void FUN_14163fba0(void* arr, uint32_t startIndex, uint32_t count);
extern "C" void FUN_1414ac270(void* arr, uint32_t startIndex, uint32_t count);

class SmallAlloc_141647310 {
public:
    void* GetData() {
        return local ? static_cast<void*>(localBuf) : heapData;
    }
    uint32_t GetCapacity() const {
        return capacity;
    }
    bool Allocate(uint32_t count, uint32_t itemSize) {
        return FUN_141b119a0(this, count, itemSize, 8u);
    }
    bool Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize) {
        return FUN_141b11a60(this, minCount, frontCount, shiftCount, backCount, itemSize, 8u);
    }

    uint32_t capacity : 31;
    uint32_t local : 1;
    uint32_t unk04;
    union {
        void* heapData;
        uint8_t localBuf[8];
    };
};


struct hkRefObj_141647310 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void removeReferenceLockUnchecked();
    union {
        struct {
            uint16_t memSizeAndFlags;
            uint16_t refCount;
        };
        long memSizeAndRefCount;
    };
    void removeReference() {
        if (refCount != 0) {
            long cur, next;
            do {
                cur = memSizeAndRefCount;
                next = (cur & ~0xffff) | ((cur - 1) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, next, cur) != cur);
            if ((next & 0xffff) == 0) {
                removeReferenceLockUnchecked();
            }
        }
    }
};

struct Elem_141647310 {
    hkRefObj_141647310* ptr;
    ~Elem_141647310() {
        if (ptr) {
            ptr->removeReference();
        }
    }
};

class BSTArraySetSize_141647310 : public SmallAlloc_141647310, public BSTArrayBase {
public:

    bool SetSize(uint32_t newSize);
};

// src: PC_PDB_2019 0x141647310
bool BSTArraySetSize_141647310::SetSize(uint32_t newSize) {
    bool ok = true;
    if (newSize == 0) {
        if (GetData()) {
            uint32_t count = size;
            Elem_141647310* p = static_cast<Elem_141647310*>(GetData());
            for (uint32_t i = 0; i < count; ++i) {
                p->~Elem_141647310();
                ++p;
            }
            size = 0;
        }
    } else if (newSize == size) {
        ok = true;
    } else if (newSize > GetCapacity()) {
        if (GetCapacity() == 0) {
            ok = Allocate(newSize, sizeof(Elem_141647310));
        } else {
            ok = Reallocate(newSize, size, 0, 0, sizeof(Elem_141647310));
        }
        if (ok) {
            FUN_14163fba0(this, size, newSize - size);
        }
    } else if (newSize < size) {
        FUN_1414ac270(this, newSize, size - newSize);
    } else {
        FUN_14163fba0(this, size, newSize - size);
    }
    if (ok) {
        size = newSize;
    }
    return ok;
}
}   // namespace f4m_141647310

// @f4 0x141647460
namespace f4m_141647460 {
// src: reasoned name. BSTArray<T, BSScrapArrayAllocator>::resize for a 0xfc-byte element type (the allocator layout
// {scrap heap, data, capacity} and its functor come from RTTI): grows the block when needed (first allocation or
// reallocation keeping the current items), default-constructs any added items and sets the new size.

class ScrapHeap;

struct Item0FC;

struct Item0FCScrapArray : BSScrapArrayAllocator
{
    bool resize(uint32_t newSize);
    void FUN_14163fd10(uint32_t index, uint32_t count);   // default-constructs items [index, index + count)

    uint32_t size;       // 18
};

bool Item0FCScrapArray::resize(uint32_t newSize)
{
    bool ok = true;
    if (newSize == 0) {
        if (data)
            size = 0;
    } else if (newSize == size) {
        ok = true;
    } else if (newSize > capacity) {
        if (capacity == 0)
            ok = Allocate(newSize, 0xfc);
        else
            ok = Reallocate(newSize, size, 0, 0, 0xfc);
        if (ok)
            FUN_14163fd10(size, newSize - size);
    } else if (newSize >= size) {
        FUN_14163fd10(size, newSize - size);
    }
    if (ok)
        size = newSize;
    return ok;
}
}   // namespace f4m_141647460

// @f4 0x141647640
namespace f4m_141647640 {
struct Inner
{
    uint8_t unknown000[8];
    uint32_t value;
};

struct Object
{
    uint8_t unknown000[8];
    Inner inner;
};

void FUN_141b41ed0(Inner* inner);

void FUN_141647640(Object* object, const Inner* source)
{
    Inner* nested = &object->inner;
    FUN_141b41ed0(nested);
    nested->value = source->value;
}
}   // namespace f4m_141647640

// @f4 0x141647700
namespace f4m_141647700 {
struct SettingsRecord;

struct SettingsRecordArray
{
    void* allocator;
    SettingsRecord* records;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t count;
};

void FUN_14162a0a0(const SettingsRecordArray* source, SettingsRecordArray* destination);

struct Settings
{
    uint8_t enabled;
    uint8_t mode;
    uint8_t quality;
    uint32_t options;
    uint8_t filter;
    SettingsRecordArray primaryRecords;
    SettingsRecordArray secondaryRecords;
};

struct SettingsObject
{
    virtual ~SettingsObject();
    Settings settings;
    void FUN_141647700(const Settings& source);
};

void SettingsObject::FUN_141647700(const Settings& source)
{
    settings.enabled = source.enabled;
    settings.mode = source.mode;
    settings.quality = source.quality;
    settings.options = source.options;
    settings.filter = source.filter;
    FUN_14162a0a0(&source.primaryRecords, &settings.primaryRecords);
    return FUN_14162a0a0(&source.secondaryRecords, &settings.secondaryRecords);
}
}   // namespace f4m_141647700

// @f4 0x141647760
namespace f4m_141647760 {
// Copies the shared base part of the record.  src: reasoned name
extern "C" void FUN_141b41ed0(void* aDestination, const void* aSource);

// The record body: an 8-byte base followed by three 16-bit fields.
// src: reasoned name
struct RecordBody
{
    char m_base[0x08];           // +0x00
    unsigned short m_usField08;  // +0x08
    unsigned short m_usField0A;  // +0x0A
    unsigned short m_usField0C;  // +0x0C
};

// The destination record: an 8-byte pad then the body.
// src: reasoned name
struct RecordDestination
{
    char pad0[0x08];
    RecordBody m_body;  // +0x08
};

// Copies the record body into the destination.
// src: reasoned name
void FUN_141647760(RecordDestination* self, const RecordBody* src)
{
    RecordBody* body = &self->m_body;
    FUN_141b41ed0(body, src);
    body->m_usField08 = src->m_usField08;
    body->m_usField0A = src->m_usField0A;
    body->m_usField0C = src->m_usField0C;
}
}   // namespace f4m_141647760

// @f4 0x1416477c0
namespace f4m_1416477c0 {
struct Object
{
    uint8_t unknown000[8];
    uint64_t field008;
    uint32_t field010;
    uint16_t field014;
    uint16_t field016;
    uint16_t field018;
    uint16_t field01a;
};

struct Container
{
    uint8_t unknown000[8];
    Object object;
};

void FUN_141b41ed0(Object* object);

void FUN_1416477c0(Container* container, const Object* source)
{
    Object* target = &container->object;
    FUN_141b41ed0(target);
    target->field008 = source->field008;
    target->field010 = source->field010;
    target->field014 = source->field014;
    target->field016 = source->field016;
    target->field018 = source->field018;
    target->field01a = source->field01a;
}
}   // namespace f4m_1416477c0

// @f4 0x141647990
namespace f4m_141647990 {
struct Inner
{
    uint8_t unknown000[8];
    uint32_t value;
};

struct Object
{
    uint8_t unknown000[8];
    Inner inner;
};

void FUN_141b41ed0(Inner* inner);

void FUN_141647990(Object* object, const Inner* source)
{
    Inner* nested = &object->inner;
    FUN_141b41ed0(nested);
    nested->value = source->value;
}
}   // namespace f4m_141647990

// @f4 0x141647a50
namespace f4m_141647a50 {
struct Arg1;
struct Object;

struct Member10_Arg1
{
	char data[0x20];
};

struct Member30_Arg1
{
	char data[0x8];
};

struct Arg1
{
	unsigned char u0;
	unsigned char u1;
	unsigned char u2;
	char pad03[0x1];
	unsigned int u4;
	unsigned char u8;
	char pad09[0x7];
	Member10_Arg1 k10;
	Member30_Arg1 k30;
};

struct Member18_Object
{
	char data[0x20];
};

struct Member38_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x8];
	unsigned char u8;
	unsigned char u9;
	unsigned char ua;
	char pad0b[0x1];
	unsigned int uc;
	unsigned char u10;
	char pad11[0x7];
	Member18_Object k18;
	Member38_Object k38;
};

void FUN_14162a0a0(void*, void*);

void FUN_141647a50(Object* apThis, Arg1* apArg1)
{
	apThis->u8 = (unsigned char)apArg1->u0;
	apThis->u9 = (unsigned char)apArg1->u1;
	apThis->ua = (unsigned char)apArg1->u2;
	apThis->uc = apArg1->u4;
	apThis->u10 = (unsigned char)apArg1->u8;
	FUN_14162a0a0(&apArg1->k10, &apThis->k18);
	FUN_14162a0a0(&apArg1->k30, &apThis->k38);
}
}   // namespace f4m_141647a50

// @f4 0x141647ab0
namespace f4m_141647ab0 {
struct NameHandle_141647ab0 {
    const char* data;
};

struct Settings_141647ab0 {
    NameHandle_141647ab0 name;      // 0x00
    uint16_t first;                 // 0x08
    uint16_t second;                // 0x0a
    uint16_t third;                 // 0x0c
};

struct Owner_141647ab0 {
    char pad00[8];
    Settings_141647ab0 settings;    // 0x08
};

NameHandle_141647ab0* FUN_141b41ed0(NameHandle_141647ab0* dst, const NameHandle_141647ab0* src) throw();

void FUN_141647ab0(Owner_141647ab0* self, const Settings_141647ab0* src)
{
    Settings_141647ab0* dst = &self->settings;
    FUN_141b41ed0(&dst->name, &src->name);
    dst->first = src->first;
    dst->second = src->second;
    dst->third = src->third;
}
}   // namespace f4m_141647ab0

// @f4 0x141647b10
namespace f4m_141647b10 {
struct Object
{
    uint8_t unknown000[8];
    uint64_t field008;
    uint32_t field010;
    uint16_t field014;
    uint16_t field016;
    uint16_t field018;
    uint16_t field01a;
};

struct Container
{
    uint8_t unknown000[8];
    Object object;
};

void FUN_141b41ed0(Object* object);

void FUN_141647b10(Container* container, const Object* source)
{
    Object* target = &container->object;
    FUN_141b41ed0(target);
    target->field008 = source->field008;
    target->field010 = source->field010;
    target->field014 = source->field014;
    target->field016 = source->field016;
    target->field018 = source->field018;
    target->field01a = source->field01a;
}
}   // namespace f4m_141647b10

// @f4 0x141647ce0
namespace f4m_141647ce0 {
class hkbNode;
namespace BShkbUtils {
class GraphTraverser;
}
uint64_t FUN_141647ce0(int64_t a1,uint8_t *a2);
namespace BShkbUtils {
class GraphTraverser {
public:
    hkbNode * Next();
};
}

bool FUN_140551010(uint8_t *, uint8_t *, uint8_t *);
void FUN_1416351a0(uint8_t *);
void FUN_141635740(uint8_t *);
uint8_t FUN_141705c30(uint8_t *, int, uint8_t *);

uint64_t FUN_141b41d40(uint8_t *, char *);
void FUN_141b41e60(uint8_t *);

uint64_t FUN_141647ce0(int64_t a1,uint8_t *a2)
{
    uint32_t v1;
    int64_t *v2;
    int64_t *v3;
    int64_t v4;
    uint8_t *v5;
    uint8_t *v6;
    char *v7;
    int64_t v8;
    uint64_t v9;
    uint8_t home_8[8];
    uint8_t s78[0x70];

    if ((((*(uint32_t *)(a1 + 0x10) & 1) == 0) || (*(int64_t *)(a1 + 8) == 0)) || (v8 = *(int64_t *)(*(int64_t *)(a1 + 8) + 0x80), v8 == 0)) {
        FUN_141705c30(s78,*(uint32_t *)(a1 + 0x10),a2);
        v6 = ((uint8_t *)(((BShkbUtils::GraphTraverser *)(s78))->Next()));
        while (v6 != (uint8_t *)0x0) {
            if ((v6[0x43] == (uint8_t)0x13) && ((char *)(*(uint64_t *)(v6 + 0x38) & 0xfffffffffffffffe) != (char *)0x0)) {
                v5 = (uint8_t *) FUN_141b41d40(home_8, (char *)(*(uint64_t *)(v6 + 0x38) & 0xfffffffffffffffe));
                FUN_140551010((uint8_t *)(*(int64_t *)(a1 + 0x18) + 8),v5,v5);
                FUN_141b41e60(home_8);
            }
            v6 = ((uint8_t *)(((BShkbUtils::GraphTraverser *)(s78))->Next()));
        }
        FUN_1416351a0(s78 + 0x40);
        FUN_141635740 ((uint8_t *)s78);
    }
    else {
        v2 = *(int64_t **)(v8 + 0xe0);
        v1 = *(uint32_t *)(v2 + 1);
        if (v1 != 0) {
            v9 = (uint64_t)v1;
            v8 = 0;
            do {
                v3 = *(int64_t **)(v8 + *v2);
                if (((v3 != (int64_t *)0x0) && (v4 = *v3, v4 != 0)) && ((*(char *)(v4 + 0x43) == '\x13' && (v7 = (char *)(*(uint64_t *)(v4 + 0x38) & 0xfffffffffffffffe), v7 != (char *)0x0)))) {
                    v5 = (uint8_t *)FUN_141b41d40(home_8,v7);
                    FUN_140551010((uint8_t *)(*(int64_t *)(a1 + 0x18) + 8),v5,v5);
                    FUN_141b41e60(home_8);
                }
                v8 = v8 + 8;
                v9 = v9 - 1;
            } while (v9 != 0);
        }
    }
    return 1;
}
}   // namespace f4m_141647ce0

// @f4 0x141647e40
namespace f4m_141647e40 {
class hkDataAllocator
{
public:
    virtual void Unknown00();
    virtual void Unknown08();
    virtual void Unknown10();
    virtual void Unknown18();
    virtual void Free(void* p, uint32_t count);     // 0x20
};

template <class T>
struct hkArray_141647e40
{
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    void FUN_141647e40(hkDataAllocator& alloc)
    {
        m_size = 0;
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
            alloc.Free(m_data, getCapacity() * sizeof(T));
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }
    T* m_data;                          // 0x00
    int m_size;                         // 0x08
    int m_capacityAndFlags;             // 0x0C
};

template struct hkArray_141647e40<int>;
}   // namespace f4m_141647e40

// @f4 0x141647ea0
namespace f4m_141647ea0 {
// The allocator that owns the array's block; slot 4 frees a block of a given byte size.
struct ArrayBlockAllocator
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* block, uint32_t bytes);
};

// An array of pointers whose block comes from an external allocator.
// The top bit of capacity marks "no block owned"; the low 30 bits are the element count.
struct ExternalPointerArray
{
    void** data;        // 00
    uint32_t size;      // 08
    uint32_t capacity;  // 0C

    void FUN_141647ea0(ArrayBlockAllocator& allocator);
};

// Empty the array and give its block back to `allocator`.
void ExternalPointerArray::FUN_141647ea0(ArrayBlockAllocator& allocator)
{
    size = 0;
    if (static_cast<int32_t>(capacity) >= 0)
    {
        allocator.Free(data, (capacity & 0x3fffffff) * sizeof(void*));
    }
    data = NULL;
    capacity = 0x80000000;
}
}   // namespace f4m_141647ea0

// @f4 0x141647f00
namespace f4m_141647f00 {
// FUN_141647f00: empties an array of 16-byte entries that each hold a reference-counted object pointer, releasing each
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

    void FUN_141647f00(hkMemoryAllocator& alloc);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T>
void hkArrayBase<T>::FUN_141647f00(hkMemoryAllocator& alloc)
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

template void hkArrayBase<Entry>::FUN_141647f00(hkMemoryAllocator& alloc);
}   // namespace f4m_141647f00

// @f4 0x141647fd0
namespace f4m_141647fd0 {
class hkStringPtr
{
public:
	void* m_ptr;

	~hkStringPtr();
};

namespace hkaSkeleton
{
	struct Partition
	{
		hkStringPtr m_name;
		unsigned __int64 m_rest;
	};
}

class hkMemoryAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void _clearAndDeallocate(hkMemoryAllocator& alloc);
};

template <typename T>
void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template class hkArrayBase<hkaSkeleton::Partition>;
}   // namespace f4m_141647fd0
