// src/f4staging/f4blk_141320000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x141325020
namespace f4m_141325020 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_141325020(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_141325020

// @f4 0x141325080
namespace f4m_141325080 {
void FUN_141b41e60(char*);
void FUN_1426fd350(char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void FUN_141325080(char* p0)
{
    *reinterpret_cast<char**>((p0 + 0x20)) = 0;
    FUN_1426fd350((p0 + 0x8));
    FUN_141b41e60(p0);
}
}   // namespace f4m_141325080

// @f4 0x1413250b0
namespace f4m_1413250b0 {
void FUN_141b41e60(char*);
void FUN_1426f0960(char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void FUN_1413250b0(char* p0)
{
    *reinterpret_cast<char**>((p0 + 0x18)) = 0;
    FUN_1426f0960((p0 + 0x8));
    FUN_141b41e60(p0);
}
}   // namespace f4m_1413250b0

// @f4 0x141325190
namespace f4m_141325190 {
// BSScript::BoundScript::SimpleValue (24 bytes)
struct BSScript_BoundScript_SimpleValue {
    // BSScript::BoundScript::SimpleValue::~SimpleValue  // src: modding community (Buffout 4 PDB)
    void FUN_1426fd350();

    uint8_t bytes[24];
};
class ScrapHeap;

// BSTArray<BSScript::BoundScript::SimpleValue, BSScrapArrayAllocator>
struct BSScript_BoundScript_SimpleValueArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void DestructItems(uint32_t start, uint32_t count);  // BSTArray::DestructItems  // src: modding community (Buffout 4 PDB)
};

// Runs the destructor of count items from start (the block stays).
void BSScript_BoundScript_SimpleValueArrayScrap::DestructItems(uint32_t start, uint32_t count)
{
    BSScript_BoundScript_SimpleValue* item = &static_cast<BSScript_BoundScript_SimpleValue*>(data)[start];
    for (uint32_t i = 0; i < count; i++) {
        item->FUN_1426fd350();
        ++item;
    }
}
}   // namespace f4m_141325190

// @f4 0x141325260
namespace f4m_141325260 {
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

HashNode* FUN_141325260(HashTable* table, HashNode* buckets, uint32_t hash, KeyReference* key)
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
}   // namespace f4m_141325260

// @f4 0x1413252c0
namespace f4m_1413252c0 {
struct HashMapEntry
{
    void* key;
    uint8_t unknown008[0x20];
    HashMapEntry* next;
};

struct HashMap
{
    uint8_t unknown000[0x4];
    uint32_t count;
    uint8_t unknown008[0x8];
    HashMapEntry* endMarker;
};

struct KeyReference
{
    void* pointer;
};

HashMapEntry* FUN_1413252c0(HashMap* map, HashMapEntry* buckets, uint32_t hash, KeyReference* key)
{
    HashMapEntry* result = NULL;
    if (buckets != NULL)
    {
        uint32_t mask = map->count - 1;
        HashMapEntry* entry = &buckets[mask & hash];
        if (entry != NULL && entry->next != NULL)
        {
            void* target = key->pointer;
            do
            {
                if (entry->key == target)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            }
            while (entry != NULL && entry != map->endMarker);
        }
    }
    return result;
}
}   // namespace f4m_1413252c0

// @f4 0x141325320
namespace f4m_141325320 {
void FUN_141b10830(uint32_t *hash, const void *key, uint32_t unk);

struct HashEntry {
    const void *key;    
    uint64_t value;     
    HashEntry *next;    
};

struct HashTable {
    uint32_t unk000;      
    uint32_t mask;        
    uint32_t unk008;      
    uint32_t unk00c;      
    HashEntry *end;       
    uint64_t unk018;      
    HashEntry *buckets;   
};

bool FUN_141325320(HashTable *table, const void **key, uint32_t *out)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);

    HashEntry *found = 0;
    HashEntry *buckets = table->buckets;
    if (buckets) {
        uint64_t index = (table->mask - 1) & (uint64_t)hash;
        HashEntry *entry = &buckets[index];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry)
                    break;
            } while (entry != table->end);
        }
    }

    bool result = found != 0;
    if (result)
        *out = *(uint32_t *)((uint8_t *)found + 8);

    return result;
}
}   // namespace f4m_141325320

// @f4 0x1413253c0
namespace f4m_1413253c0 {
struct EntryKey
{
    const char* name;
};

struct ScriptEntryValue
{
    uint32_t kind;
    void* payload;
    void* inputType;
    void* outputType;
};

struct ScriptEntry
{
    EntryKey key;
    ScriptEntryValue value;
    ScriptEntry* next;
};

void FUN_141b10830(uint32_t* hash, const char* text, uint32_t seed);
void FUN_141323f50(ScriptEntryValue* destination, const ScriptEntryValue* source);

struct ScriptEntryTable
{
    uint32_t freeCount;
    uint32_t capacity;
    uint32_t freeIndex;
    uint32_t reserved;
    ScriptEntry* chainEnd;
    void* allocator;
    ScriptEntry* entries;

    const ScriptEntry* Find(const EntryKey& key, uint32_t hash) const
    {
        const ScriptEntry* found = 0;
        ScriptEntry* buckets = entries;
        if (buckets)
        {
            const ScriptEntry* entry = buckets + (hash & (capacity - 1));
            if (entry && entry->next)
            {
                do
                {
                    if (entry->key.name == key.name)
                    {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != chainEnd);
            }
        }
        return found;
    }
};

bool FUN_1413253c0(const ScriptEntryTable* table, const EntryKey& key, ScriptEntryValue& value)
{
    uint32_t hash;
    FUN_141b10830(&hash, key.name, 0);
    const ScriptEntry* entry = table->Find(key, hash);
    bool found = entry ? true : false;
    if (found)
        FUN_141323f50(&value, &entry->value);
    return found;
}
}   // namespace f4m_1413253c0

// @f4 0x141325460
namespace f4m_141325460 {
class BSFixedString;
void FUN_141b41d40(BSFixedString* str, const char* text);
BSFixedString* FUN_141b41ed0(BSFixedString* str, const BSFixedString* other);

// Interned engine string handle.  src: modding community
class BSFixedString
{
public:
    const char* data;  // 00
};

extern uint32_t DAT_1458d4178;  // initialization guard bits
extern BSFixedString DAT_1458d4170;
extern char DAT_142c4bb83[];
void DAT_142b57d10();
int FUN_142936bcc(void (*function)());

void FUN_141320820(void* owner, BSFixedString* name);

class NamedEntry141325460
{
public:
    BSFixedString* GetName(BSFixedString* out);

    void* vtable;        // 00
    void* owner;         // 08
    BSFixedString name;  // 10
};

// src: reasoned name (returns the entry's name, resolving it from the owner while it is still empty)
BSFixedString* NamedEntry141325460::GetName(BSFixedString* out)
{
    if (!(DAT_1458d4178 & 1)) {
        DAT_1458d4178 |= 1;
        FUN_141b41d40(&DAT_1458d4170, DAT_142c4bb83);
        FUN_142936bcc(DAT_142b57d10);
    }
    if (name.data == DAT_1458d4170.data)
        FUN_141320820(owner, &name);
    return FUN_141b41ed0(out, &name);
}
}   // namespace f4m_141325460

// @f4 0x1413254e0
namespace f4m_1413254e0 {
// A script string: one handle to a reference-counted character buffer. // src: CommonLibF4
class BSFixedString
{
public:
	const char* _data;
};

extern BSFixedString DAT_1458d4170;        // the shared empty script string
extern const unsigned char DAT_142c4bb83[];// the "" literal the shared empty string is built from
extern unsigned DAT_1458d4178;             // one-time-initialization guard of the shared empty string

// The captured lambda that formats the error message on first use. // src: PDB 1.10.155
struct ErrorFormatFunctor;

void FUN_141320710(ErrorFormatFunctor* apFunctor, BSFixedString* apValue); // lambda operator()
void FUN_141b41d40(BSFixedString* apString, const unsigned char* apSource);// BSFixedString::BSFixedString
void FUN_141b41ed0(BSFixedString* apTarget, const BSFixedString* arSource); // BSFixedString::operator=
void FUN_142936bcc(void (*apCallback)(void));                              // atexit
void FUN_142b57d10();                                                      // dynamic atexit destructor for 'empty'

// A script error message formatted on first use and cached afterwards. // src: PDB 1.10.155
struct CachedErrorMessageImpl
{
	void* vfptr;                 // +0x00 ICachedErrorMessage's vtable
	ErrorFormatFunctor* Functor; // +0x08 the formatting lambda
	BSFixedString sCachedValue;  // +0x10 cached text
};

// CachedErrorMessageImpl::GetErrorMsg // src: PDB 1.10.155
// Formats the message into the cache the first time it is requested, then copies it out.
void FUN_1413254e0(CachedErrorMessageImpl* apError, BSFixedString* arMessage)
{
	if ((DAT_1458d4178 & 1) == 0)
	{
		DAT_1458d4178 |= 1;
		FUN_141b41d40(&DAT_1458d4170, DAT_142c4bb83);
		FUN_142936bcc(FUN_142b57d10);
	}

	if (apError->sCachedValue._data == DAT_1458d4170._data)
		FUN_141320710(apError->Functor, &apError->sCachedValue);

	return FUN_141b41ed0(arMessage, &apError->sCachedValue);
}
}   // namespace f4m_1413254e0

// @f4 0x141325560
namespace f4m_141325560 {
struct StringHandle {
    uint64_t field_0;
};

struct MessageObject {
    void* vtable;
    void* owner;
    StringHandle name;
};

extern uint32_t DAT_1458d4178;
extern StringHandle DAT_1458d4170;
extern char DAT_142c4bb83;
extern void DAT_142b57d10();

void FUN_141b41d40(StringHandle* handle, const char* text);
void FUN_142936bcc(void (*function)());
void FUN_141320d40(void* owner, StringHandle* name);
void* FUN_141b41ed0(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* FUN_141325560(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        FUN_141b41d40(&DAT_1458d4170, &DAT_142c4bb83);
        FUN_142936bcc(DAT_142b57d10);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        FUN_141320d40(object->owner, &object->name);
    }
    return FUN_141b41ed0(destination, &object->name);
}
}   // namespace f4m_141325560

// @f4 0x1413255e0
namespace f4m_1413255e0 {
struct StringHandle {
    uint64_t field_0;
};

struct MessageObject {
    void* vtable;
    void* owner;
    StringHandle name;
};

extern uint32_t DAT_1458d4178;
extern StringHandle DAT_1458d4170;
extern char DAT_142c4bb83;
extern void DAT_142b57d10();

void FUN_141b41d40(StringHandle* handle, const char* text);
void FUN_142936bcc(void (*function)());
void FUN_141320e50(void* owner, StringHandle* name);
void* FUN_141b41ed0(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* FUN_1413255e0(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        FUN_141b41d40(&DAT_1458d4170, &DAT_142c4bb83);
        FUN_142936bcc(DAT_142b57d10);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        FUN_141320e50(object->owner, &object->name);
    }
    return FUN_141b41ed0(destination, &object->name);
}
}   // namespace f4m_1413255e0

// @f4 0x141325660
namespace f4m_141325660 {
struct StringHandle {
    uint64_t field_0;
};

struct MessageObject {
    void* vtable;
    void* owner;
    StringHandle name;
};

extern uint32_t DAT_1458d4178;
extern StringHandle DAT_1458d4170;
extern char DAT_142c4bb83;
extern void DAT_142b57d10();

void FUN_141b41d40(StringHandle* handle, const char* text);
void FUN_142936bcc(void (*function)());
void FUN_141320610(void* owner, StringHandle* name);
void* FUN_141b41ed0(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* FUN_141325660(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        FUN_141b41d40(&DAT_1458d4170, &DAT_142c4bb83);
        FUN_142936bcc(DAT_142b57d10);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        FUN_141320610(object->owner, &object->name);
    }
    return FUN_141b41ed0(destination, &object->name);
}
}   // namespace f4m_141325660

// @f4 0x1413256e0
namespace f4m_1413256e0 {
struct StringHandle {
    uint64_t field_0;
};

struct MessageObject {
    void* vtable;
    void* owner;
    StringHandle name;
};

extern uint32_t DAT_1458d4178;
extern StringHandle DAT_1458d4170;
extern char DAT_142c4bb83;
extern void DAT_142b57d10();

void FUN_141b41d40(StringHandle* handle, const char* text);
void FUN_142936bcc(void (*function)());
void FUN_141320c20(void* owner, StringHandle* name);
void* FUN_141b41ed0(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* FUN_1413256e0(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        FUN_141b41d40(&DAT_1458d4170, &DAT_142c4bb83);
        FUN_142936bcc(DAT_142b57d10);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        FUN_141320c20(object->owner, &object->name);
    }
    return FUN_141b41ed0(destination, &object->name);
}
}   // namespace f4m_1413256e0

// @f4 0x141325760
namespace f4m_141325760 {
// Virtual slot 1 of CachedErrorMessageImpl<lambda> in BSScript::Internal.
// The shared message text is built once and cached in a process-wide slot;
// an exit callback releases it.  // src: RTTI (owner in the claim)

extern "C" {
    void FUN_141b41d40(void* self, const char* text);
    void FUN_142936bcc(void (__cdecl* function)(void));
    void FUN_141320940(void* owner, void* string);
    void FUN_141b41ed0(void* target, void* string);
    extern uint32_t DAT_1458d4178;
    extern void* DAT_1458d4170;
    extern char DAT_142b57d10;
}

struct CachedErrorMessageImpl {
    void* vtable;      // +0x00
    void* owner;       // +0x08
    void* message;     // +0x10
};

void FUN_141325760(CachedErrorMessageImpl* self, void* target)
{
    uint32_t flags = DAT_1458d4178;
    if ((flags & 1) == 0) {
        DAT_1458d4178 = flags | 1;
        FUN_141b41d40(&DAT_1458d4170, "");
        FUN_142936bcc(reinterpret_cast<void (__cdecl*)(void)>(&DAT_142b57d10));
    }
    if (self->message == DAT_1458d4170)
        FUN_141320940(self->owner, &self->message);
    FUN_141b41ed0(target, &self->message);
}
}   // namespace f4m_141325760

// @f4 0x1413257e0
namespace f4m_1413257e0 {
struct StringHandle {
    uint64_t field_0;
};

struct MessageObject {
    void* vtable;
    void* owner;
    StringHandle name;
};

extern uint32_t DAT_1458d4178;
extern StringHandle DAT_1458d4170;
extern char DAT_142c4bb83;
extern void DAT_142b57d10();

void FUN_141b41d40(StringHandle* handle, const char* text);
void FUN_142936bcc(void (*function)());
void FUN_141321000(void* owner, StringHandle* name);
void* FUN_141b41ed0(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* FUN_1413257e0(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        FUN_141b41d40(&DAT_1458d4170, &DAT_142c4bb83);
        FUN_142936bcc(DAT_142b57d10);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        FUN_141321000(object->owner, &object->name);
    }
    return FUN_141b41ed0(destination, &object->name);
}
}   // namespace f4m_1413257e0

// @f4 0x141325860
namespace f4m_141325860 {
struct HashEntry
{
    char field_0[0x18];
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
};

// Finds an unused entry by scanning the table backwards from its free cursor; returns it, or null when none are free.
HashEntry* FUN_141325860(HashTable* table, HashEntry* entries)
{
    HashEntry* found = 0;
    uint32_t count = table->freeCount;
    if (count != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeCursor = (table->freeCursor - 1) & mask;
            HashEntry* entry = &entries[table->freeCursor];
            if (!entry->next)
                found = entry;
        } while (!found);
        table->freeCount = count - 1;
    }
    return found;
}
}   // namespace f4m_141325860

// @f4 0x1413258b0
namespace f4m_1413258b0 {
namespace GameScript {
namespace ObjectBindPolicy {
// src: PC_PDB_2019 (GameScript::ObjectBindPolicy::QueuedObject)
struct QueuedObject;
}
}

// src: PC_PDB_2019 (BSTSmallSharedArray<T>): a count and either one inline element or a shared buffer.
template <class T>
class BSTSmallSharedArray
{
public:
    uint32_t uiSize;
    T*       pBuffer;
    void*    pInline[2];
};

// src: PC_PDB_2019 (BSTScatterTableDefaultKVStorage)
struct BSTScatterTableDefaultKVStorage
{
};

// src: PC_PDB_2019 (BSTScatterTableEntry<K, V, Storage>)
template <class K, class V, class Storage>
struct BSTScatterTableEntry
{
    K                     key;
    V                     value;
    BSTScatterTableEntry* pNext;
};

// src: PC_PDB_2019 (BSTScatterTableDefaultHashPolicy<K>)
template <class K>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: PC_PDB_2019 (BSTScatterTableHeapAllocator<Entry>)
template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

// src: PC_PDB_2019 (BSTScatterTableTraits<...>)
template <class K, class V, class Storage, class HashPolicy, class Allocator, int N>
struct BSTScatterTableTraits
{
    typedef BSTScatterTableEntry<K, V, Storage> Entry;
    typedef HashPolicy HashPolicyType;
};

// src: PC_PDB_2019 (BSTScatterTableKernel<Traits>)
template <class Traits>
class BSTScatterTableKernel : public Traits, public Traits::HashPolicyType
{
public:
    typedef typename Traits::Entry Entry;

    Entry* GetNewEntry(Entry* apTable);

    uint32_t uiSize;       // 04
    uint32_t uiFree;       // 08
    uint32_t uiLastFree;   // 0c
    Entry*   pTerminator;  // 10
};

// src: PC_PDB_2019 0x1413258b0
template <class Traits>
typename BSTScatterTableKernel<Traits>::Entry* BSTScatterTableKernel<Traits>::GetNewEntry(Entry* apTable)
{
    Entry* pEntry = 0;
    if (uiFree > 0)
    {
        const uint32_t uiMask = uiSize - 1;
        do
        {
            Entry* pCandidate = &apTable[uiLastFree = (uiLastFree - 1) & uiMask];
            if (!pCandidate->pNext)
                pEntry = pCandidate;
        } while (!pEntry);
        --uiFree;
    }
    return pEntry;
}

typedef BSTSmallSharedArray<GameScript::ObjectBindPolicy::QueuedObject> QueuedObjectArray;
template class BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, QueuedObjectArray, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<unsigned __int64>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, QueuedObjectArray, BSTScatterTableDefaultKVStorage> >, 8> >;
}   // namespace f4m_1413258b0

// @f4 0x141325910
namespace f4m_141325910 {
// FUN_141325910: the first entry in [a_begin, a_end) whose pointer at +0x20 is set (a_end when none is).
// src: reasoned (name unknown); the skip test as a call keeps the loop top-tested (chaosen3)
struct Entry_141325910 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    void*    value;  // 20
};

// An entry is skipped while it is inside the range and its pointer is empty.
static bool IsEmpty_141325910(const Entry_141325910* a_it, const Entry_141325910* a_end)
{
    return a_it < a_end && a_it->value == 0;
}

Entry_141325910* FUN_141325910(Entry_141325910* a_begin, Entry_141325910* a_end)
{
    while (IsEmpty_141325910(a_begin, a_end)) {
        ++a_begin;
    }
    return a_begin;
}
}   // namespace f4m_141325910

// @f4 0x141325930
namespace f4m_141325930 {
// FUN_141325930: the first entry in [a_begin, a_end) whose pointer at +0x28 is set (a_end when none is).
// src: reasoned (name unknown); the skip test as a call keeps the loop top-tested (chaosen3)
struct Entry_141325930 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    void*    value;  // 28
};

// An entry is skipped while it is inside the range and its pointer is empty.
static bool IsEmpty_141325930(const Entry_141325930* a_it, const Entry_141325930* a_end)
{
    return a_it < a_end && a_it->value == 0;
}

Entry_141325930* FUN_141325930(Entry_141325930* a_begin, Entry_141325930* a_end)
{
    while (IsEmpty_141325930(a_begin, a_end)) {
        ++a_begin;
    }
    return a_begin;
}
}   // namespace f4m_141325930

// @f4 0x141325950
namespace f4m_141325950 {
// src: PC_PDB_2019 0x141325950
// Game/Script/BGSGameScriptObjectBindPolicy.cpp

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, kKey, 0);
        return uiHash;
    }
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key kKey;
    Value kValue;
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

// src: modding community (layout)
template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }
    template <class V>
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, rValue); }
    entry_type* GetEntry(const key_type& kKey) const { return FindImpl(kKey); }

protected:
    entry_type* FindImpl(const key_type& kKey, unsigned int uiHash) const
    {
        entry_type* pFound = 0;
        if (pEntries)
        {
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool QContainsKeyImpl(const key_type& kKey) const;

    template <class V>
    bool GetValueImpl(const key_type& kKey, V& rValue) const
    {
        entry_type* pEntry = FindImpl(kKey, typename Traits::hash_policy()(kKey));
        if (pEntry)
        {
            rValue = pEntry->kValue;
            return true;
        }
        return false;
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
inline bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const key_type& kKey) const
{
    unsigned int uiHash = typename Traits::hash_policy()(kKey);
    entry_type* pFound = 0;
    if (pEntries)
    {
        entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->kKey == kKey)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
                if (!pEntry)
                    break;
            } while (pEntry != pSentinel);
        }
    }
    return pFound ? true : false;
}

struct BSTDefaultScatterTable;

// The scatter table sits at +8: MSVC gives the second empty base a byte, padded to the table's alignment.
template <class Key, class Value, class Table>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                    BSTScatterTableDefaultHashPolicy<Key>,
                                                                    BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                    8> >
{
};

class BSFixedString
{
public:
    bool operator==(const BSFixedString& kOther) const { return pData == kOther.pData; }

    void* pData;  // BSStringPool::Entry*
};

template <>
struct BSTScatterTableDefaultHashPolicy<BSFixedString>
{
    unsigned int operator()(const BSFixedString& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)kKey.pData, 0);
        return uiHash;
    }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
};

template <class T, class RefManager>
class BSTSmartPointer
{
public:
    T* pPtr;
};

struct BSTSmartPointerIntrusiveRefCount;

namespace BSScript
{
    class ObjectTypeInfo;

    class IComplexType
    {
    public:
        virtual ~IComplexType();

        unsigned int uiRefCount;
    };

    class StructTypeInfo : public IComplexType
    {
    public:
        struct StructVar;
        enum LinkValidState
        {
        };

        unsigned int GetVariableIndex(const BSFixedString& asName) const;

        BSFixedString sName;
        BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> pContainingObjTypeInfo;
        BSTArray<StructVar, BSTArrayHeapAllocator> VariablesA;
        BSTHashMap<BSFixedString, unsigned int, BSTDefaultScatterTable> VarNameIndexMap;
        LinkValidState eLinkedValid;
    };
}

unsigned int BSScript::StructTypeInfo::GetVariableIndex(const BSFixedString& asName) const
{
    unsigned int uiIndex = 0xFFFFFFFF;
    VarNameIndexMap.GetValue(asName, uiIndex);
    return uiIndex;
}
}   // namespace f4m_141325950

// @f4 0x141325aa0
namespace f4m_141325aa0 {
// FUN_141325aa0: passes a count to the BSTArrayBase operation FUN_141b10d50 for an array of 16-byte items, with a functor
// that lets it grow or free the array's BSScrapArrayAllocator block.
// src: reasoned (the shape of a BSTArray member; BSTArrayBase and BSTArrayAllocatorFunctor from the shared header)

uint32_t FUN_141b10d50(BSTArrayBase* a_base, BSTArrayBase::IAllocatorFunctor& a_allocator, uint32_t a_count, uint32_t a_itemSize);

struct Array_141325aa0 {
    void FUN_141325aa0(uint32_t a_count);

    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;  // 18
};

void Array_141325aa0::FUN_141325aa0(uint32_t a_count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    FUN_141b10d50(&base, functor, a_count, 16);
}
}   // namespace f4m_141325aa0

// @f4 0x141325b20
namespace f4m_141325b20 {
// BSTArray<char*, BSTArrayHeapAllocator>
struct CharPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Moves count items from srcIndex to destIndex inside the block.
void FUN_141325b20(CharPtrArray* array, uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    array->MoveItems(array->data, destIndex, srcIndex, count, sizeof(char*));
}
}   // namespace f4m_141325b20

// @f4 0x141325b50
namespace f4m_141325b50 {
// Does nothing (an empty override or callback).
void FUN_141325b50()
{
}
}   // namespace f4m_141325b50

// @f4 0x141325b60
namespace f4m_141325b60 {
// Does nothing (an empty override or callback).
void FUN_141325b60()
{
}
}   // namespace f4m_141325b60

// @f4 0x141325b70
namespace f4m_141325b70 {
struct UnkObject {
    uint16_t unk00;
    int16_t unk02;
};

int FUN_141325b70(UnkObject* self) {
    return self->unk02;
}
}   // namespace f4m_141325b70

// @f4 0x141325b80
namespace f4m_141325b80 {
struct Object
{
    uint64_t unknown000;
    uint64_t unknown008;
};

bool FUN_141325b80(Object* object)
{
    if (object->unknown000 == 0 && object->unknown008 == 0)
        return false;
    return true;
}
}   // namespace f4m_141325b80

// @f4 0x141325ba0
namespace f4m_141325ba0 {
void* FUN_141325ba0(void* value)
{
    return value;
}
}   // namespace f4m_141325ba0

// @f4 0x141325bb0
namespace f4m_141325bb0 {
void* FUN_141325bb0(void* value)
{
    return value;
}
}   // namespace f4m_141325bb0

// @f4 0x141325bc0
namespace f4m_141325bc0 {
void* FUN_141325bc0(void* value)
{
    return value;
}
}   // namespace f4m_141325bc0

// @f4 0x141325bd0
namespace f4m_141325bd0 {
void* FUN_141325bd0(void* value)
{
    return value;
}
}   // namespace f4m_141325bd0

// @f4 0x141325be0
namespace f4m_141325be0 {
void* FUN_141325be0(void* value)
{
    return value;
}
}   // namespace f4m_141325be0

// @f4 0x141325bf0
namespace f4m_141325bf0 {
void* FUN_141325bf0(void* value)
{
    return value;
}
}   // namespace f4m_141325bf0

// @f4 0x141325c00
namespace f4m_141325c00 {
void* FUN_141325c00(void* value)
{
    return value;
}
}   // namespace f4m_141325c00

// @f4 0x141325c10
namespace f4m_141325c10 {
void* FUN_141325c10(void* value)
{
    return value;
}
}   // namespace f4m_141325c10

// @f4 0x141325c20
namespace f4m_141325c20 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
};

void* FUN_141325c20(UnkObject* self) {
    return &self->unk10;
}
}   // namespace f4m_141325c20

// @f4 0x141325c30
namespace f4m_141325c30 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
};
int FUN_141325c30(const UnknownRecord* record)
{
    return record->unk28;
}
}   // namespace f4m_141325c30

// @f4 0x141325c40
namespace f4m_141325c40 {
// src: reasoned - returns a 32-byte record address after a 24-byte prefix.
unsigned char* GetRecord32Address(unsigned char* base, unsigned int index)
{
    return base + (static_cast<unsigned __int64>(index) * 32 + 24);
}
}   // namespace f4m_141325c40

// @f4 0x141325c50
namespace f4m_141325c50 {
struct Record_141325c50
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    unsigned int unk0c;
    unsigned int unk10;
};
unsigned int FUN_141325c50(const Record_141325c50* record)
{
    return record->unk10 >> 0x3u;
}
}   // namespace f4m_141325c50

// @f4 0x141325c60
namespace f4m_141325c60 {
void* FUN_141325c60(void* rcx)
{
    if (*(uint32_t*)rcx > 1) {
        return *(void**)((uintptr_t)rcx + 8);
    } else {
        return (void*)((uintptr_t)rcx + 8);
    }
}
}   // namespace f4m_141325c60

// @f4 0x141325c70
namespace f4m_141325c70 {
void* FUN_141325c70(void* rcx)
{
    if (*(uint32_t*)rcx > 1) {
        return *(void**)((uintptr_t)rcx + 8);
    } else {
        return (void*)((uintptr_t)rcx + 8);
    }
}
}   // namespace f4m_141325c70

// @f4 0x141325c80
namespace f4m_141325c80 {
struct RefCounted_141325c80
{
    virtual void Release(int flags) = 0;

    long refCount;              
};

struct Holder_141325c80
{
    uint8_t unk00[0x10];        
    RefCounted_141325c80* object; 
};

void FUN_141325c80(Holder_141325c80* holder, RefCounted_141325c80** slot)
{
    RefCounted_141325c80* incoming = holder->object;
    RefCounted_141325c80* previous = *slot;

    if (incoming != previous)
    {
        if (incoming != 0)
            _InterlockedIncrement(&incoming->refCount);

        *slot = incoming;

        if (previous != 0 && _InterlockedDecrement(&previous->refCount) == 0)
            previous->Release(1);
    }
}
}   // namespace f4m_141325c80

// @f4 0x141325cb0
namespace f4m_141325cb0 {
// Returns the address of a global object. Name unknown.
extern char DAT_14380e1f8;

void* FUN_141325cb0()
{
    return &DAT_14380e1f8;
}
}   // namespace f4m_141325cb0

// @f4 0x141325cc0
namespace f4m_141325cc0 {
extern char DAT_14380e1f4;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_141325cc0() const;
};

const void* BGSProcedureRangeExecState::FUN_141325cc0() const
{
    return &DAT_14380e1f4;
}
}   // namespace f4m_141325cc0

// @f4 0x141325cd0
namespace f4m_141325cd0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_141325cd0(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_141325cd0

// @f4 0x141325ce0
namespace f4m_141325ce0 {
unsigned short FUN_141325ce0(const unsigned short* value)
{
    return *value;
}
}   // namespace f4m_141325ce0

// @f4 0x141325cf0
namespace f4m_141325cf0 {
// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* FUN_141325cf0(char* p0)
{
    *reinterpret_cast<char**>(p0) = 0;
    *reinterpret_cast<uint32_t*>(p0) = 0x7;
    return p0;
}
}   // namespace f4m_141325cf0

// @f4 0x141325d10
namespace f4m_141325d10 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_141325d10(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_141325d10

// @f4 0x141325d20
namespace f4m_141325d20 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_141325d20(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_141325d20

// @f4 0x141325d30
namespace f4m_141325d30 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_141325d30(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_141325d30

// @f4 0x141325d40
namespace f4m_141325d40 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_141325d40(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_141325d40

// @f4 0x141325d50
namespace f4m_141325d50 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_141325d50(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_141325d50

// @f4 0x141325d60
namespace f4m_141325d60 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_141325d60(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_141325d60

// @f4 0x141325d70
namespace f4m_141325d70 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_141325d70(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_141325d70

// @f4 0x141325d80
namespace f4m_141325d80 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_141325d80(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_141325d80

// @f4 0x141325d90
namespace f4m_141325d90 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint8_t unk20;
};

void* FUN_141325d90(UnkObject* self) {
    return &self->unk20;
}
}   // namespace f4m_141325d90

// @f4 0x141325da0
namespace f4m_141325da0 {
// FUN_141325da0: grows a scatter table keyed by 64-bit values: allocates twice as many entries (8 for an empty table)
// from the table's allocator, marks them all free, re-inserts every entry in use from the old block, then returns
// the old block to the allocator. The table is a private stand-in of BSTScatterTable (field names after CommonLibF4
// BSTHashMap.h) until include/ has the type.

void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);  // the engine's hash of a 64-bit key

inline uint32_t HashKey(const uint64_t& key)
{
    uint32_t hash;
    FUN_141b10830(&hash, key, 0);
    return hash;
}

class TableAllocator;

void* FUN_141b13f70(TableAllocator* allocator, uint64_t size, uint32_t alignment);   // allocates a block
void FUN_141b14580(TableAllocator* allocator, void* block);                          // frees a block

class ScatterTable
{
public:
    struct Pair
    {
        uint64_t key;
        uint8_t unknown008[0x10];
    };

    struct Entry
    {
        Pair pair;
        Entry* next;
    };

    bool FUN_141326190(Entry* table, uint32_t hash, const Pair& pair);   // inserts into a table with room
    void FUN_141325da0();

    unsigned char unknown000[4];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    Entry* sentinel;  // ends every chain
    TableAllocator* allocator;
    Entry* entries;
};

void ScatterTable::FUN_141325da0()
{
    uint32_t oldCapacity = capacity;
    Entry* oldEntries = entries;
    uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;
    Entry* newEntries = static_cast<Entry*>(FUN_141b13f70(allocator, newCapacity * sizeof(Entry), 0x10));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    freeIndex = newCapacity;
    if (newEntries)
    {
        Entry* entry = newEntries;
        for (uint32_t count = newCapacity; count; --count)
        {
            entry->next = 0;
            ++entry;
        }
    }
    if (oldEntries)
    {
        Entry* entry = oldEntries;
        while (oldCapacity--)
        {
            if (entry->next)
                FUN_141326190(entries, HashKey(entry->pair.key), entry->pair);
            ++entry;
        }
        FUN_141b14580(allocator, oldEntries);
    }
}
}   // namespace f4m_141325da0

// @f4 0x141325e70
namespace f4m_141325e70 {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void FUN_141b0f450(void* heap, void* initState);
void* FUN_141b0efd0(void* heap, size_t size, unsigned int alignment, bool aligned);
void FUN_141b0f2e0(void* heap, void* memory, bool aligned);
void FUN_141b10830(unsigned int* hash, unsigned __int64 key, unsigned int seed);

struct Entry_FUN_141325e70
{
    unsigned __int64 key;
    void* value[4];
    Entry_FUN_141325e70* next;
};

struct Table_FUN_141325e70
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_FUN_141325e70* entries;
};

void FUN_141326330(Table_FUN_141325e70* table, Entry_FUN_141325e70* entries, unsigned int hash, Entry_FUN_141325e70* source);

void FUN_141325e70(Table_FUN_141325e70* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_FUN_141325e70* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    Entry_FUN_141325e70* entries = (Entry_FUN_141325e70*)FUN_141b0efd0(&DAT_1438cc980, (size_t)newCapacity * sizeof(Entry_FUN_141325e70), 0, false);
    table->capacity = newCapacity;
    table->freeCount = newCapacity;
    table->entries = entries;
    table->freeIndex = newCapacity;

    if (entries)
    {
        for (unsigned int n = newCapacity; n; --n)
        {
            entries->next = 0;
            ++entries;
        }
    }

    if (oldEntries)
    {
        Entry_FUN_141325e70* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                FUN_141b10830(&hash, e->key, 0);
                FUN_141326330(table, table->entries, hash, e);
            }
            ++e;
        }
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_141325e70

// @f4 0x141325f80
namespace f4m_141325f80 {
class MemoryManager;

struct ReferencedResourceStorag141325f80 {
    volatile long referenceCount;
};

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

void FUN_14271b7e0(ReferencedResourceStorag141325f80* resource);
void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* storage, bool aligned);

// src: reasoned name from destroying and freeing the resource after its last reference.
void ReleaseReferencedResourceStorage_141325f80(ReferencedResourceStorag141325f80* resource)
{
    if (resource && _InterlockedDecrement(&resource->referenceCount) == 0) {
        FUN_14271b7e0(resource);
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, resource, false);
    }
}
}   // namespace f4m_141325f80

// @f4 0x141325ff0
namespace f4m_141325ff0 {
void FUN_141325ff0(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 8);
        array->elements.size -= count;
    }
}
}   // namespace f4m_141325ff0
