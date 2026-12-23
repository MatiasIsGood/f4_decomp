// src/f4staging/f4blk_141610000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include <intrin.h>
#include "MemoryManager.h"

// @f4 0x141618050
namespace f4m_141618050 {
struct BSFixedString
{
    uint64_t unknown000;
    ~BSFixedString();
};

struct Object
{
    uint8_t unknown000[0x8];
    BSFixedString* entries;
    uint8_t unknown010[0x8];
    uint32_t count;
};

void FUN_141b114b0(Object* object);

void FUN_141618050(Object* object, bool flag)
{
    BSFixedString* entries = object->entries;
    if (entries != NULL)
    {
        uint32_t count = object->count;
        if (count != 0)
        {
            BSFixedString* current = entries + 1;
            uint64_t remaining = count;
            do
            {
                current->~BSFixedString();
                current += 2;
            } while (--remaining != 0);
        }
        if (flag)
            FUN_141b114b0(object);
        object->count = 0;
    }
}
}   // namespace f4m_141618050

// @f4 0x1416180c0
namespace f4m_1416180c0 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void FUN_141b114b0(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void FUN_1416180c0(bool enable);
};

void NiCamera::FUN_1416180c0(bool enable)
{
    if (unk08) {
        if (enable) {
            FUN_141b114b0(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_1416180c0

// @f4 0x1416180f0
namespace f4m_1416180f0 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void FUN_141b114b0(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void FUN_1416180f0(bool enable);
};

void NiCamera::FUN_1416180f0(bool enable)
{
    if (unk08) {
        if (enable) {
            FUN_141b114b0(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_1416180f0

// @f4 0x141618120
namespace f4m_141618120 {
void FUN_141616cf0(uint64_t);
void FUN_141b114b0(uint64_t);

void FUN_141618120(int64_t argument1,char argument2)



{

  int64_t value1;

  uint64_t value2;

  

  value1 = *(int64_t *)(argument1 + 8);

  if (value1 != 0) {

    if (*(uint32_t *)(argument1 + 0x18) != 0) {

      value2 = (uint64_t)*(uint32_t *)(argument1 + 0x18);

      do {

        FUN_141616cf0((uint64_t)(value1));

        value1 = value1 + 0x70;

        value2 = value2 - 1;

      } while (value2 != 0);

    }

    if (argument2 != '\0') {

      FUN_141b114b0((uint64_t)(argument1));

    }

    *(uint32_t *)(argument1 + 0x18) = 0;

  }

  return;

}
}   // namespace f4m_141618120

// @f4 0x141618190
namespace f4m_141618190 {
// An array element carries its reference count at +0 and is destroyed by a
// plain (non-virtual) routine.  src: reasoned from the call site
class RefCountedElement {
public:
    volatile long refCount;   // +0x00
};

// Array header: block at +0, capacity at +8, element count at +0x10.
struct ElementArray : BSTArrayHeapAllocator, BSTArrayBase {};

void FUN_141610550(RefCountedElement* element);
extern void FUN_141b0f450(unsigned char* heap, int* state);
extern void FUN_141b0f2e0(unsigned char* heap, void* block, void* flags);
extern unsigned char DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141618190(ElementArray* self, bool freeMemory)
{
    RefCountedElement** items = static_cast<RefCountedElement**>(self->data);
    if (items != nullptr) {
        uint32_t count = self->size;
        if (count != 0) {
            uint64_t i = count;
            do {
                RefCountedElement* element = *items;
                if (element != nullptr) {
                    if (_InterlockedDecrement(&element->refCount) == 0) {
                        FUN_141610550(element);
                        if (DAT_1438cce00 != 2) {
                            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                        }
                        FUN_141b0f2e0(&DAT_1438cc980, element, nullptr);
                    }
                }
                ++items;
            } while (--i != 0);
        }
        if (freeMemory) {
            self->Deallocate();
        }
        self->size = 0;
    }
}
}   // namespace f4m_141618190

// @f4 0x141618290
namespace f4m_141618290 {
// Stand-in for the object being set up: a link and a payload pointer after the two leading
// dwords.
struct ChainTarget
{
    uint32_t unk00;
    uint32_t unk04;
    void* unk08;
    void* unk10;
};

void FUN_141b41d70(ChainTarget* target, void* key);

// Stores the key, links the target and copies the value the caller points at.
void FUN_141618290(ChainTarget* target, void* payload, void* key, void** link)
{
    if (target == 0)
        return;
    FUN_141b41d70(target, key);
    target->unk08 = *link;
    target->unk10 = payload;
}
}   // namespace f4m_141618290

// @f4 0x141618330
namespace f4m_141618330 {
// The object being built: an interned string followed by two pointers.
// src: reasoned name
struct Record {
    void* name;    // +0x00 (BSFixedString)
    void* value;   // +0x08
    void* owner;   // +0x10
};

// Copies an interned string into the destination.  src: BSFixedString copy ctor
extern "C" void FUN_141b41d70(void* self, const void* source);

// Builds the record when there is room for it.  src: reasoned name
void FUN_141618330(Record* self, void* owner, const void* name, void** value)
{
    if (self == NULL)
        return;

    FUN_141b41d70(self, name);

    void* stored = *value;
    self->owner = owner;
    self->value = stored;
}
}   // namespace f4m_141618330

// @f4 0x1416183d0
namespace f4m_1416183d0 {
uint64_t FUN_141b41d70(uint64_t, uint64_t);

void FUN_1416183d0(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    if (!(arg1 == 0)) {
        FUN_141b41d70(arg1, arg3);
        FUN_141b41d70(arg1 + 0x8, arg4);
        *reinterpret_cast<uint64_t*>(arg1 + 0x10) = arg2;
    }
}
}   // namespace f4m_1416183d0

// @f4 0x141618420
namespace f4m_141618420 {
struct Result1;

struct Member8_Result1
{
	char data[0x8];
};

struct Result1
{
	void** pVtable;
	Member8_Result1 k8;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern void* DAT_142dbea98[];
void FUN_141b0f450(void*, void*);
void FUN_1414a5bd0(void*);

Result1* FUN_141618420()
{
	if (DAT_1438cce00 != 2)
	{
	FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	}
	Result1* r1 = static_cast<Result1*>(DAT_1438cc980.Allocate(0x10, 0, false));
	if (r1)
	{
	r1->pVtable = DAT_142dbea98;
	FUN_1414a5bd0(&r1->k8);
	return r1;
	}
	return r1;
}
}   // namespace f4m_141618420

// @f4 0x141618490
namespace f4m_141618490 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_141618490(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_141618490

// @f4 0x1416184d0
namespace f4m_1416184d0 {
struct MemoryManager;
struct HeapAllocator;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

void FUN_1416184d0(HeapAllocator*, void* memory)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, memory, false);
}
}   // namespace f4m_1416184d0

// @f4 0x141618510
namespace f4m_141618510 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_141618510(void* allocator, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_141618510

// @f4 0x141618550
namespace f4m_141618550 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_141618550(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_141618550

// @f4 0x1416185a0
#pragma push_macro("BSAnimationDBData_DESTRUCTOR_DECLARED")
namespace f4m_1416185a0 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef BSAnimationDBData_DESTRUCTOR_DECLARED
#define BSAnimationDBData_DESTRUCTOR_DECLARED
class BSAnimationDBData {
public:
    virtual ~BSAnimationDBData();
};
#endif

void FUN_1416185a0(void*, BSAnimationDBData* product)
{
    delete product;
}
}   // namespace f4m_1416185a0
#pragma pop_macro("BSAnimationDBData_DESTRUCTOR_DECLARED")

// @f4 0x1416185c0
namespace f4m_1416185c0 {
struct Self1416185c0 {
    void* f0;
    void* f1;
    void* value;
};

void FUN_1416185c0(Self1416185c0* self)
{
    self->value = nullptr;
}
}   // namespace f4m_1416185c0

// @f4 0x1416185d0
namespace f4m_1416185d0 {
void FUN_141b41e60(void*);

class TESObjectREFR {
public:
    void FUN_1416185d0();
};

void TESObjectREFR::FUN_1416185d0()
{
    *reinterpret_cast<void**>(reinterpret_cast<char*>(this) + 0x10) = nullptr;
    FUN_141b41e60(this);
}
}   // namespace f4m_1416185d0

// @f4 0x1416185e0
namespace f4m_1416185e0 {
void FUN_141b41e60(void*);

class TESObjectREFR {
public:
    void FUN_1416185e0();
};

void TESObjectREFR::FUN_1416185e0()
{
    *reinterpret_cast<void**>(reinterpret_cast<char*>(this) + 0x10) = nullptr;
    FUN_141b41e60(this);
}
}   // namespace f4m_1416185e0

// @f4 0x1416185f0
namespace f4m_1416185f0 {
void FUN_141b41e60(void*);

class TESObjectREFR {
public:
    void FUN_1416185f0();
};

void TESObjectREFR::FUN_1416185f0()
{
    *reinterpret_cast<void**>(reinterpret_cast<char*>(this) + 0x10) = nullptr;
    FUN_141b41e60(this);
}
}   // namespace f4m_1416185f0

// @f4 0x141618600
namespace f4m_141618600 {
void FUN_141b41e60(void*);

class TESObjectREFR {
public:
    void FUN_141618600();
};

void TESObjectREFR::FUN_141618600()
{
    *reinterpret_cast<void**>(reinterpret_cast<char*>(this) + 0x10) = nullptr;
    FUN_141b41e60(this);
}
}   // namespace f4m_141618600

// @f4 0x141618610
namespace f4m_141618610 {
class ScrapHeap;
class BSScrapArrayAllocator {
protected:
    ScrapHeap* allocator;
    void* data;
    uint32_t capacity;
};

class BSFixedString;
extern void FUN_141b41e60(BSFixedString* string);

class BSFixedString {
    const char* text;
public:
    ~BSFixedString() { FUN_141b41e60(this); }
};

template <class First, class Second>
struct BSTTuple {
    First first;
    Second second;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned int aiStartIndex, unsigned int aiCount);
};

template <>
// src: PC_PDB_2019 0x141618610
void BSTArray<BSTTuple<float, BSFixedString>, BSScrapArrayAllocator>::DestructItems(
    unsigned int aiStartIndex, unsigned int aiCount)
{
    typedef BSTTuple<float, BSFixedString> Item;
    Item* first = static_cast<Item*>(data) + aiStartIndex;
    for (unsigned int i = 0; i < aiCount; ++i)
        first[i].~Item();
}
}   // namespace f4m_141618610

// @f4 0x141618670
namespace f4m_141618670 {
void FUN_141616cf0(void* element);

struct Element112_141618670
{
    uint8_t unk00[0x70];
};

struct ElementOwner_141618670
{
    void* unk00;
    Element112_141618670* elements;
};

void FUN_141618670(ElementOwner_141618670* owner, uint32_t index, uint32_t count)
{
    Element112_141618670* element = &owner->elements[index];
    for (uint32_t i = 0; i < count; ++i)
    {
        FUN_141616cf0(element);
        ++element;
    }
}
}   // namespace f4m_141618670

// @f4 0x1416186b0
namespace f4m_1416186b0 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);

// A reference-counted object whose class is not identified yet; the count is its first field.
struct Unknown1401e7e60Object_1416186b0 {
    long refCount;
};

void FUN_141610550(Unknown1401e7e60Object_1416186b0* object);

// A buffer of references to Unknown1401e7e60Object_1416186b0.
struct Unknown1401ed170Buffer_1416186b0 {
    Unknown1401e7e60Object_1416186b0** entries;
};

void FUN_1416186b0(Unknown1401ed170Buffer_1416186b0* buffer, uint32_t index, uint32_t count)
{
    Unknown1401e7e60Object_1416186b0** entry = buffer->entries + index;
    for (uint32_t i = 0; i < count; ++i, ++entry) {
        Unknown1401e7e60Object_1416186b0* object = *entry;
        if (object && _InterlockedDecrement(&object->refCount) == 0) {
            FUN_141610550(object);
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(object, false);
        }
    }
}
}   // namespace f4m_1416186b0

// @f4 0x141618890
namespace f4m_141618890 {
struct HashNode
{
    void* key;
    uint8_t unknown008[8];
    HashNode* next;
};

struct HashTable
{
    uint8_t unknown000[4];
    uint32_t capacity;
    uint8_t unknown008[8];
    HashNode* sentinel;
};

struct KeyReference
{
    void* pointer;
};

HashNode* FUN_141618890(HashTable* table, HashNode* buckets, uint32_t hash, KeyReference* key)
{
    HashNode* found = NULL;
    if (buckets != NULL)
    {
        uint32_t bucket = (table->capacity - 1) & hash;
        HashNode* node = &buckets[bucket];
        if (node != NULL && node->next != NULL)
        {
            void* target = key->pointer;
            do
            {
                if (node->key == target)
                {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node != NULL && node != table->sentinel);
        }
    }
    return found;
}
}   // namespace f4m_141618890

// @f4 0x1416188f0
namespace f4m_1416188f0 {
struct HashNode
{
    void* key;
    uint8_t unknown008[8];
    HashNode* next;
};

struct HashTable
{
    uint8_t unknown000[4];
    uint32_t capacity;
    uint8_t unknown008[8];
    HashNode* sentinel;
};

struct KeyReference
{
    void* pointer;
};

HashNode* FUN_1416188f0(HashTable* table, HashNode* buckets, uint32_t hash, KeyReference* key)
{
    HashNode* found = NULL;
    if (buckets != NULL)
    {
        uint32_t bucket = (table->capacity - 1) & hash;
        HashNode* node = &buckets[bucket];
        if (node != NULL && node->next != NULL)
        {
            void* target = key->pointer;
            do
            {
                if (node->key == target)
                {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node != NULL && node != table->sentinel);
        }
    }
    return found;
}
}   // namespace f4m_1416188f0

// @f4 0x141618950
namespace f4m_141618950 {
struct HashNode
{
    void* key;
    uint8_t unknown008[8];
    HashNode* next;
};

struct HashTable
{
    uint8_t unknown000[4];
    uint32_t capacity;
    uint8_t unknown008[8];
    HashNode* sentinel;
};

struct KeyReference
{
    void* pointer;
};

HashNode* FUN_141618950(HashTable* table, HashNode* buckets, uint32_t hash, KeyReference* key)
{
    HashNode* found = NULL;
    if (buckets != NULL)
    {
        uint32_t bucket = (table->capacity - 1) & hash;
        HashNode* node = &buckets[bucket];
        if (node != NULL && node->next != NULL)
        {
            void* target = key->pointer;
            do
            {
                if (node->key == target)
                {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node != NULL && node != table->sentinel);
        }
    }
    return found;
}
}   // namespace f4m_141618950

// @f4 0x1416189b0
namespace f4m_1416189b0 {
struct RegistryEntry
{
    const void* key;
    void* value;
    RegistryEntry* next;
};

struct RegistryBuckets
{
    uint32_t freeCount;
    uint32_t capacity;
    uint32_t probeHint;
    RegistryEntry* sentinel;
};

RegistryEntry* FUN_1416189b0(const RegistryBuckets* table, RegistryEntry* entries,
                             uint32_t hash, const void* const& key)
{
    RegistryEntry* match = 0;
    if (entries)
    {
        size_t mask = table->capacity - 1;
        RegistryEntry* entry = entries + (mask & static_cast<size_t>(hash));
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == key)
                {
                    match = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return match;
}
}   // namespace f4m_1416189b0

// @f4 0x141618a10
namespace f4m_141618a10 {
struct HashNode
{
    void* key;
    uint8_t unknown008[8];
    HashNode* next;
};

struct HashTable
{
    uint8_t unknown000[4];
    uint32_t capacity;
    uint8_t unknown008[8];
    HashNode* sentinel;
};

struct KeyReference
{
    void* pointer;
};

HashNode* FUN_141618a10(HashTable* table, HashNode* buckets, uint32_t hash, KeyReference* key)
{
    HashNode* found = NULL;
    if (buckets != NULL)
    {
        uint32_t bucket = (table->capacity - 1) & hash;
        HashNode* node = &buckets[bucket];
        if (node != NULL && node->next != NULL)
        {
            void* target = key->pointer;
            do
            {
                if (node->key == target)
                {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node != NULL && node != table->sentinel);
        }
    }
    return found;
}
}   // namespace f4m_141618a10

// @f4 0x141618a70
namespace f4m_141618a70 {
struct HashNode
{
    void* key;
    uint8_t unknown008[8];
    HashNode* next;
};

struct HashTable
{
    uint8_t unknown000[4];
    uint32_t capacity;
    uint8_t unknown008[8];
    HashNode* sentinel;
};

struct KeyReference
{
    void* pointer;
};

HashNode* FUN_141618a70(HashTable* table, HashNode* buckets, uint32_t hash, KeyReference* key)
{
    HashNode* found = NULL;
    if (buckets != NULL)
    {
        uint32_t bucket = (table->capacity - 1) & hash;
        HashNode* node = &buckets[bucket];
        if (node != NULL && node->next != NULL)
        {
            void* target = key->pointer;
            do
            {
                if (node->key == target)
                {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node != NULL && node != table->sentinel);
        }
    }
    return found;
}
}   // namespace f4m_141618a70

// @f4 0x141618ad0
namespace f4m_141618ad0 {
void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

struct HashEntry_141618ad0
{
    uint64_t key;
    uint64_t value;
    HashEntry_141618ad0* next;
};

struct HashMap_141618ad0
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashEntry_141618ad0* sentinel;
    uint64_t unk18;
    HashEntry_141618ad0* entries;
};

bool FUN_141618ad0(HashMap_141618ad0* map, const uint64_t* key, uint64_t* value)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    HashEntry_141618ad0* found = nullptr;
    if (map->entries) {
        HashEntry_141618ad0* entry = &map->entries[hash & (map->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != map->sentinel);
        }
    }
    bool result = found != nullptr;
    if (result) {
        *value = found->value;
    }
    return result;
}
}   // namespace f4m_141618ad0

// @f4 0x141618b70
namespace f4m_141618b70 {
void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

struct HashEntry_141618b70
{
    uint64_t key;
    uint64_t value;
    HashEntry_141618b70* next;
};

struct HashMap_141618b70
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashEntry_141618b70* sentinel;
    uint64_t unk18;
    HashEntry_141618b70* entries;
};

bool FUN_141618b70(HashMap_141618b70* map, const uint64_t* key, uint64_t* value)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    HashEntry_141618b70* found = nullptr;
    if (map->entries) {
        HashEntry_141618b70* entry = &map->entries[hash & (map->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != map->sentinel);
        }
    }
    bool result = found != nullptr;
    if (result) {
        *value = found->value;
    }
    return result;
}
}   // namespace f4m_141618b70

// @f4 0x141618c10
namespace f4m_141618c10 {
void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

struct HashEntry_141618c10
{
    uint64_t key;
    uint64_t value;
    HashEntry_141618c10* next;
};

struct HashMap_141618c10
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashEntry_141618c10* sentinel;
    uint64_t unk18;
    HashEntry_141618c10* entries;
};

bool FUN_141618c10(HashMap_141618c10* map, const uint64_t* key, uint64_t* value)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    HashEntry_141618c10* found = nullptr;
    if (map->entries) {
        HashEntry_141618c10* entry = &map->entries[hash & (map->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != map->sentinel);
        }
    }
    bool result = found != nullptr;
    if (result) {
        *value = found->value;
    }
    return result;
}
}   // namespace f4m_141618c10

// @f4 0x141618cb0
namespace f4m_141618cb0 {
// BSCRC32::GenerateCRC  // src: PDB 1.10.155
void FUN_141b10830(uint32_t* outHash, const void* data, int seed);

// src: PDB 1.10.155
struct BSFixedString {
    const char* pData;
};

// src: PDB 1.10.155
struct ClipGeneratorData;

// src: PDB 1.10.155
struct ScatterEntry {
    BSFixedString Key;
    const ClipGeneratorData* Value;
    ScatterEntry* pNext;
};

// src: PDB 1.10.155
struct ScatterTable {
    char gap0;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    ScatterEntry* pTerminator;
    char gap18[8];
    ScatterEntry* pTable;
};

// BSTScatterTableBase<BSFixedString, ClipGeneratorData const*>::GetAtImpl  // src: PDB 1.10.155
bool FUN_141618cb0(ScatterTable* table, const BSFixedString* key, const ClipGeneratorData** value)
{
    uint32_t hash;
    FUN_141b10830(&hash, key->pData, 0);

    ScatterEntry* pTable = table->pTable;
    ScatterEntry* found = nullptr;
    if (pTable != nullptr)
    {
        ScatterEntry* entry = &pTable[hash & (table->uiSize - 1)];
        if (entry != nullptr && entry->pNext != nullptr)
        {
            const char* keyData = key->pData;
            do
            {
                if (entry->Key.pData == keyData)
                {
                    found = entry;
                    goto done;
                }
                entry = entry->pNext;
            } while (entry != nullptr && entry != table->pTerminator);
        }
    }

done:
    bool result = (found != nullptr);
    if (result)
        *value = found->Value;
    return result;
}
}   // namespace f4m_141618cb0

// @f4 0x141618d50
namespace f4m_141618d50 {
// The object whose value is copied out.  src: reasoned name
struct SourceRecord {
    char pad00[0x08];
    uint32_t value;    // +0x08
    uint8_t flag;      // +0x0c
};

// The destination of the copy.  src: reasoned name
struct TargetRecord {
    uint32_t value;   // +0x00
    uint8_t flag;     // +0x04
};

void FUN_141b41ed0(void* a, void* b);

// Copies the source record into the target.  src: reasoned name
void FUN_141618d50(void* unused, SourceRecord** source, void* arg3, TargetRecord* target)
{
    if (*source == NULL)
        return;

    FUN_141b41ed0(arg3, *source);

    uint32_t* value = (uint32_t*)((char*)*source + 8);
    if (value == (uint32_t*)target)
        return;

    target->value = value[0];
    target->flag = ((uint8_t*)value)[4];
}
}   // namespace f4m_141618d50

// @f4 0x141618da0
namespace f4m_141618da0 {
struct MapNode {
    uint64_t key;
    void* value;
    MapNode* next;
};

struct MapHeader {
    uint32_t unk00;
    uint32_t bucketCount;
    uint64_t unk08;
    MapNode* endSentinel;
    uint64_t unk18;
    MapNode* buckets;
};

void FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);
void FUN_141b41ed0(void* out, void* value);

bool FUN_141618da0(MapHeader* self, uint64_t* keyPtr, void* out)
{
    uint32_t hash;
    FUN_141b10830(&hash, *keyPtr, 0);

    MapNode* found = nullptr;
    MapNode* buckets = self->buckets;
    if (buckets) {
        MapNode* node = &buckets[(size_t)(self->bucketCount - 1u) & hash];
        if (node && node->next) {
            do {
                if (node->key == *keyPtr) {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node && node != self->endSentinel);
        }
    }

    bool result = (found != nullptr);
    if (result)
        FUN_141b41ed0(out, &found->value);
    return result;
}
}   // namespace f4m_141618da0

// @f4 0x141618e40
namespace f4m_141618e40 {
extern char DAT_145b02ce0;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_141618e40() const;
};

const void* BGSProcedureRangeExecState::FUN_141618e40() const
{
    return &DAT_145b02ce0;
}
}   // namespace f4m_141618e40

// @f4 0x141618e50
namespace f4m_141618e50 {
// The same machine code as BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase<BSFixedString,IBSTCreator<IProcedure>*,256,BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage>>,256>>::GetNewEntry(BSTScatterTableEntry<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage>*) (0x140011ca0); the declarations below are named after that copy's types.

// BSTScatterTableEntry<BSFixedString, IBSTCreator<IProcedure>*>: one slot of the hash table.
struct BSFixedStringIBSTCreatorIProcedureEntry {
    void* key;
    void* value;
    BSFixedStringIBSTCreatorIProcedureEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values IBSTCreator<IProcedure>*: the counts of a hash table.
struct BSFixedStringIBSTCreatorIProcedureEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringIBSTCreatorIProcedureEntry* FUN_141618e50(BSFixedStringIBSTCreatorIProcedureEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringIBSTCreatorIProcedureEntry* BSFixedStringIBSTCreatorIProcedureEntryKernel::FUN_141618e50(BSFixedStringIBSTCreatorIProcedureEntry* entries)
{
    BSFixedStringIBSTCreatorIProcedureEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_141618e50

// @f4 0x141618eb0
namespace f4m_141618eb0 {
// BSTScatterTableEntry<BSFixedString, BoundAnimationData*>: one slot of the hash table.
struct BSFixedStringBoundAnimationDataEntry {
    void* key;
    void* value;
    BSFixedStringBoundAnimationDataEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values BoundAnimationData*: the counts of a hash table.
struct BSFixedStringBoundAnimationDataEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringBoundAnimationDataEntry* GetNewEntry(BSFixedStringBoundAnimationDataEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringBoundAnimationDataEntry* BSFixedStringBoundAnimationDataEntryKernel::GetNewEntry(BSFixedStringBoundAnimationDataEntry* entries)
{
    BSFixedStringBoundAnimationDataEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_141618eb0

// @f4 0x141618f10
namespace f4m_141618f10 {
// BSTScatterTableEntry<BSFixedString, LoadedGraphData*>: one slot of the hash table.
struct BSFixedStringLoadedGraphDataEntry {
    void* key;
    void* value;
    BSFixedStringLoadedGraphDataEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values LoadedGraphData*: the counts of a hash table.
struct BSFixedStringLoadedGraphDataEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringLoadedGraphDataEntry* GetNewEntry(BSFixedStringLoadedGraphDataEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringLoadedGraphDataEntry* BSFixedStringLoadedGraphDataEntryKernel::GetNewEntry(BSFixedStringLoadedGraphDataEntry* entries)
{
    BSFixedStringLoadedGraphDataEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_141618f10

// @f4 0x141618f70
namespace f4m_141618f70 {
// BSTScatterTableEntry<BSFixedString, ClipGeneratorData*>: one slot of the hash table.
struct BSFixedStringClipGeneratorDataEntry {
    void* key;
    void* value;
    BSFixedStringClipGeneratorDataEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values ClipGeneratorData*: the counts of a hash table.
struct BSFixedStringClipGeneratorDataEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringClipGeneratorDataEntry* GetNewEntry(BSFixedStringClipGeneratorDataEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringClipGeneratorDataEntry* BSFixedStringClipGeneratorDataEntryKernel::GetNewEntry(BSFixedStringClipGeneratorDataEntry* entries)
{
    BSFixedStringClipGeneratorDataEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_141618f70

// @f4 0x141618fd0
namespace f4m_141618fd0 {
// The same machine code as BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase<BSFixedString,IBSTCreator<IProcedure>*,256,BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage>>,256>>::GetNewEntry(BSTScatterTableEntry<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage>*) (0x140011ca0); the declarations below are named after that copy's types.

// BSTScatterTableEntry<BSFixedString, IBSTCreator<IProcedure>*>: one slot of the hash table.
struct BSFixedStringIBSTCreatorIProcedureEntry {
    void* key;
    void* value;
    BSFixedStringIBSTCreatorIProcedureEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values IBSTCreator<IProcedure>*: the counts of a hash table.
struct BSFixedStringIBSTCreatorIProcedureEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringIBSTCreatorIProcedureEntry* FUN_141618fd0(BSFixedStringIBSTCreatorIProcedureEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringIBSTCreatorIProcedureEntry* BSFixedStringIBSTCreatorIProcedureEntryKernel::FUN_141618fd0(BSFixedStringIBSTCreatorIProcedureEntry* entries)
{
    BSFixedStringIBSTCreatorIProcedureEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_141618fd0
