// src/f4staging/f4blk_1412d0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x1412d20a0
namespace f4m_1412d20a0 {
struct Base_1412d20a0 { char b[8]; };
void FUN_141b41d70(Base_1412d20a0* self, void* name) throw();

struct Obj_1412d20a0 : Base_1412d20a0 {
    long* ref;
    void* extra;
};

void FUN_1412d20a0(Obj_1412d20a0* self, void* extra, void* name, long** src) {
    if (self) {
        FUN_141b41d70(self, name);
        self->ref = *src;
        if (*src)
            _InterlockedIncrement(*src);
        self->extra = extra;
    }
}
}   // namespace f4m_1412d20a0

// @f4 0x1412d20f0
namespace f4m_1412d20f0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_1412d20f0(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1412d20f0

// @f4 0x1412d2130
namespace f4m_1412d2130 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_1412d2130(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1412d2130

// @f4 0x1412d2170
namespace f4m_1412d2170 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_1412d2170(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1412d2170

// @f4 0x1412d21f0
namespace f4m_1412d21f0 {
void FUN_1412d1420(char*, uint32_t);
void FUN_141b41e60(void* member);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_1412d21f0(char* arg0)
{
    *reinterpret_cast<char**>((arg0 + 0x10)) = 0;
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x8));
    if (value1 != 0) {
        long value2 = _InterlockedDecrement(reinterpret_cast<long*>(value1));
        if (value2 == 0) {
            FUN_1412d1420(value1, 1);
        }
    }
    FUN_141b41e60(arg0);
}
}   // namespace f4m_1412d21f0

// @f4 0x1412d2230
namespace f4m_1412d2230 {
struct BSFixedString { ~BSFixedString(); void* data; };
struct KeyedString_1412d2230 { void* key; BSFixedString value; };
struct KeyedStringArray_1412d2230 { KeyedString_1412d2230* data; void DestroyRange(uint32_t index, uint32_t count); };
void KeyedStringArray_1412d2230::DestroyRange(uint32_t index, uint32_t count) { KeyedString_1412d2230* p = data + index; for (uint32_t i = 0; i < count; i++) p[i].~KeyedString_1412d2230(); }
}   // namespace f4m_1412d2230

// @f4 0x1412d2270
namespace f4m_1412d2270 {
class MemoryManager {
public:
    void FUN_141b0f2e0(void*, bool) throw();
    void FUN_141b0f450(int*) throw();
};
extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;

struct BSIntrusiveRefCounted { long refCount; };
struct BSTSmartPointerIntrusiveRefCount {};
template<class T, class Policy>
class BSTSmartPointer {
    T* ptr;
public:
    ~BSTSmartPointer() throw() {
        T* object = ptr;
        if (object) {
            if (_InterlockedDecrement(&object->refCount) == 0)
                delete object;
        }
    }
};

namespace BSScript {
class IVirtualMachine : public BSIntrusiveRefCounted {
public:
    virtual ~IVirtualMachine() throw();
};
}
namespace GameScript { namespace Internal {
class LatentAnimationCallback : public BSIntrusiveRefCounted {
public:
    unsigned uiRemainingEvents;
    unsigned uiStackID;
    BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> pVM;
    static void operator delete(void* memory) throw() {
        if (DAT_1438cce00 != 2)
            DAT_1438cc980.FUN_141b0f450(&DAT_1438cce00);
        DAT_1438cc980.FUN_141b0f2e0(memory, false);
    }
};
} }

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
};
typedef BSTSmartPointer<GameScript::Internal::LatentAnimationCallback, BSTSmartPointerIntrusiveRefCount> CallbackPtr;

template<>
// src: PC_PDB_2019 0x1412d2270
void BSTArray<CallbackPtr, BSTArrayHeapAllocator>::DestructItems(unsigned aiStartIndex, unsigned aiCount) {
    CallbackPtr* next = static_cast<CallbackPtr*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        next->~CallbackPtr();
}
}   // namespace f4m_1412d2270

// @f4 0x1412d2430
namespace f4m_1412d2430 {
struct Table_1412d2430
{
    char pad000[0x20];
    void* entries;                  // 0x20
};

struct Owner_1412d2430
{
    char pad000[8];
    Table_1412d2430 table;          // 0x08
};

extern void FUN_141b107a0(uint32_t* result, uint32_t key, uint32_t seed);
extern void* FUN_1412ce290(Table_1412d2430* table, void* entries, uint32_t hash, const uint32_t* key, void* out);

void* FUN_1412d2430(Owner_1412d2430* self, const uint32_t* key, void* out)
{
    Table_1412d2430* table = &self->table;
    uint32_t hash;
    FUN_141b107a0(&hash, *key, 0);
    return FUN_1412ce290(table, table->entries, hash, key, out);
}
}   // namespace f4m_1412d2430

// @f4 0x1412d24a0
namespace f4m_1412d24a0 {
struct HashTable;

void FUN_141b10830(uint32_t& hash, void* key, uint32_t seed);  // CalculateCRC32_64 (src: F4SE 0.6.23 GameUtilities.cpp)
bool FUN_1412ce3a0(HashTable* table, void* entries, uint32_t hash, void* const& key, void*& value);

struct HashTable
{
    bool Lookup(void* const& key, void*& value)
    {
        uint32_t hash;
        FUN_141b10830(hash, key, 0);
        return FUN_1412ce3a0(this, entries, hash, key, value);
    }

    uint8_t unknown000[0x20];
    void* entries;
};

struct TableOwner
{
    uint8_t unknown000[0x8];
    HashTable table;
};

// Looks a key up in the owner's table and returns whether it was found.
bool FUN_1412d24a0(TableOwner* owner, void* const& key, void*& value)
{
    return owner->table.Lookup(key, value);
}
}   // namespace f4m_1412d24a0

// @f4 0x1412d2500
namespace f4m_1412d2500 {
struct TableEntry {
    uint32_t key;
    uint32_t pad04;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* FUN_1412d2500(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::FUN_1412d2500(TableEntry* table, uint32_t hash, const uint32_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint32_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace f4m_1412d2500

// @f4 0x1412d2560
namespace f4m_1412d2560 {
struct TableEntry {
    uint64_t key;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* FUN_1412d2560(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::FUN_1412d2560(TableEntry* table, uint32_t hash, const uint64_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace f4m_1412d2560

// @f4 0x1412d25c0
namespace f4m_1412d25c0 {
struct TableEntry {
    uint64_t key;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* FUN_1412d25c0(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::FUN_1412d25c0(TableEntry* table, uint32_t hash, const uint64_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace f4m_1412d25c0

// @f4 0x1412d2620
namespace f4m_1412d2620 {
// FUN_1412d2620: hashes a 32-bit key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void FUN_141b107a0(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);  // hashes a 32-bit key

struct Table_1412d2620
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void FUN_1412ce290(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* a_value);
	void FUN_1412d2620(const uint32_t& a_key, void* a_value);
};

void Table_1412d2620::FUN_1412d2620(const uint32_t& a_key, void* a_value)
{
	Table_1412d2620* t = this;
	uint32_t hash;
	FUN_141b107a0(&hash, a_key, 0);
	t->FUN_1412ce290(t->entries, hash, a_key, a_value);
}
}   // namespace f4m_1412d2620

// @f4 0x1412d2670
namespace f4m_1412d2670 {
struct HashEntry {
    uint64_t key;
    uint64_t value;
    HashEntry* next;
};

struct HashTable {
    uint32_t field_00;
    uint32_t capacity;
    uint64_t field_08;
    HashEntry* sentinel;
    uint64_t field_18;
    HashEntry* entries;
};

void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);
void FUN_1412d0630(void* destination, void* source);

// Looks up a key in a chained hash table and copies the found value to the destination.
bool FUN_1412d2670(HashTable* table, uint64_t* key, void* destination)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);

    HashEntry* found = 0;
    if (table->entries) {
        HashEntry* entry = &table->entries[hash & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }

    bool result = found != 0;
    if (result)
        FUN_1412d0630(destination, &found->value);
    return result;
}
}   // namespace f4m_1412d2670

// @f4 0x1412d2710
namespace f4m_1412d2710 {
struct Obj_1412d2710;

void FUN_141b10830(uint32_t* out, uint64_t key, uint32_t flag);

struct Table_1412ce3a0 {
    void FUN_1412ce3a0(void* bucket, uint32_t hash, void* key, void* extra);
};

struct Obj_1412d2710 {
    char pad[0x20];
    void* bucket;
    void FUN_1412d2710(uint64_t* key, void* extra);
};

void FUN_1412ce3a0(Obj_1412d2710* self, void* bucket, uint32_t hash, uint64_t* key, void* extra);

void Obj_1412d2710::FUN_1412d2710(uint64_t* key, void* extra)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    FUN_1412ce3a0(this, bucket, hash, key, extra);
}
}   // namespace f4m_1412d2710

// @f4 0x1412d2770
namespace f4m_1412d2770 {
void FUN_141b41d40(char**, char*);
void FUN_142936bcc(char*);
void FUN_141b41e70(char*, char*);
void FUN_141b41ed0(char*, char*);
extern char DAT_142b57d10[];
extern char DAT_142c4bb83[];
extern char* DAT_1458d4170;
extern uint32_t DAT_1458d4178;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_1412d2770(char* arg0, char* arg1)
{
    uint32_t value1 = DAT_1458d4178;
    if ((value1 & 1) == 0) {
        uint32_t value2 = value1 | 1;
        DAT_1458d4178 = value2;
        FUN_141b41d40(&DAT_1458d4170, DAT_142c4bb83);
        FUN_142936bcc(DAT_142b57d10);
    }
    char* value6 = DAT_1458d4170;
    char* value7 = *reinterpret_cast<char**>((arg0 + 0x10));
    if (value7 == value6) {
        char* value8 = *reinterpret_cast<char**>((arg0 + 0x8));
        FUN_141b41e70((arg0 + 0x10), value8);
    }
    FUN_141b41ed0(arg1, (arg0 + 0x10));
}
}   // namespace f4m_1412d2770

// @f4 0x1412d27f0
namespace f4m_1412d27f0 {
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
void FUN_1412cc220(void* owner, StringHandle* name);
void* FUN_141b41ed0(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* FUN_1412d27f0(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        FUN_141b41d40(&DAT_1458d4170, &DAT_142c4bb83);
        FUN_142936bcc(DAT_142b57d10);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        FUN_1412cc220(object->owner, &object->name);
    }
    return FUN_141b41ed0(destination, &object->name);
}
}   // namespace f4m_1412d27f0

// @f4 0x1412d2870
namespace f4m_1412d2870 {
struct BSFixedString_1412d2870 {
    const char* data;
    bool operator==(const BSFixedString_1412d2870& rhs) const { return data == rhs.data; }
};

extern "C" {
    extern uint32_t DAT_1458d4178;
    extern BSFixedString_1412d2870 DAT_1458d4170;
    extern const char DAT_142c4bb83[];
    extern const char DAT_142d8e0e8[];
    void FUN_142b57d10();
    int atexit(void (*fn)());
    BSFixedString_1412d2870* FUN_141b41d40(BSFixedString_1412d2870* self, const char* s);
    void FUN_140550b00(void* buf, const char* fmt, const char* arg);
    BSFixedString_1412d2870* FUN_141b41e70(BSFixedString_1412d2870* self, const char* s);
    BSFixedString_1412d2870* FUN_141b41ed0(BSFixedString_1412d2870* self, const BSFixedString_1412d2870& rhs);
}

struct BSStringT_1412d2870 {
    char buf[0x400];
    const char* pData;
    uint32_t size;
    BSStringT_1412d2870() : pData(0), size(0) {}
    const char* CStr() const { return pData ? pData : DAT_142c4bb83; }
};

struct CachedErrorMessageImpl_1412d2870 {
    void* vtbl;
    const char** pStr;
    BSFixedString_1412d2870 cachedMsg;

    // Formats and caches the error message string on first query.
    // src: PC_PDB_2019 0x1412d2870
    void GetErrorMsg(BSFixedString_1412d2870* arMessage) const;
};

void CachedErrorMessageImpl_1412d2870::GetErrorMsg(BSFixedString_1412d2870* arMessage) const {
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        FUN_141b41d40(&DAT_1458d4170, DAT_142c4bb83);
        atexit(FUN_142b57d10);
    }
    if (cachedMsg == DAT_1458d4170) {
        const char* s = *pStr;
        {
            BSStringT_1412d2870 b;
            FUN_140550b00(&b, DAT_142d8e0e8, s);
            const char* c = b.CStr();
            FUN_141b41e70(const_cast<BSFixedString_1412d2870*>(&cachedMsg), c);
        }
    }
    FUN_141b41ed0(arMessage, cachedMsg);
}
}   // namespace f4m_1412d2870

// @f4 0x1412d2940
namespace f4m_1412d2940 {
// BSTScatterTableEntry<uint, BSTSmartPointer<GameScript::Internal::AnimationCallbacks,BSTSmartPointerIntrusiveRefCount>>: one slot of the hash table.
struct UintBSTSmartPointerGameScript_Internal_AnimationCallbacksBSTSmartPointerIntrusiveRefCountEntry {
    uint32_t key;
    void* value;
    UintBSTSmartPointerGameScript_Internal_AnimationCallbacksBSTSmartPointerIntrusiveRefCountEntry* next;
};

// BSTScatterTableKernel for keys uint and values BSTSmartPointer<GameScript::Internal::AnimationCallbacks,BSTSmartPointerIntrusiveRefCount>: the counts of a hash table.
struct UintBSTSmartPointerGameScript_Internal_AnimationCallbacksBSTSmartPointerIntrusiveRefCountEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintBSTSmartPointerGameScript_Internal_AnimationCallbacksBSTSmartPointerIntrusiveRefCountEntry* GetNewEntry(UintBSTSmartPointerGameScript_Internal_AnimationCallbacksBSTSmartPointerIntrusiveRefCountEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintBSTSmartPointerGameScript_Internal_AnimationCallbacksBSTSmartPointerIntrusiveRefCountEntry* UintBSTSmartPointerGameScript_Internal_AnimationCallbacksBSTSmartPointerIntrusiveRefCountEntryKernel::GetNewEntry(UintBSTSmartPointerGameScript_Internal_AnimationCallbacksBSTSmartPointerIntrusiveRefCountEntry* entries)
{
    UintBSTSmartPointerGameScript_Internal_AnimationCallbacksBSTSmartPointerIntrusiveRefCountEntry* entry = nullptr;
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
}   // namespace f4m_1412d2940

// @f4 0x1412d29a0
namespace f4m_1412d29a0 {
// BSTScatterTableEntry<BSScript::Object*, BSTSmartPointer<GameScript::Internal::AnimationEventCallback,BSTSmartPointerIntrusiveRefCount>>: one slot of the hash table.
struct BSScript_ObjectBSTSmartPointerGameScript_Internal_AnimationEventCallbackBSTSmartPointerIntrusiveRefCountEntry {
    void* key;
    void* value;
    BSScript_ObjectBSTSmartPointerGameScript_Internal_AnimationEventCallbackBSTSmartPointerIntrusiveRefCountEntry* next;
};

// BSTScatterTableKernel for keys BSScript::Object* and values BSTSmartPointer<GameScript::Internal::AnimationEventCallback,BSTSmartPointerIntrusiveRefCount>: the counts of a hash table.
struct BSScript_ObjectBSTSmartPointerGameScript_Internal_AnimationEventCallbackBSTSmartPointerIntrusiveRefCountEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSScript_ObjectBSTSmartPointerGameScript_Internal_AnimationEventCallbackBSTSmartPointerIntrusiveRefCountEntry* GetNewEntry(BSScript_ObjectBSTSmartPointerGameScript_Internal_AnimationEventCallbackBSTSmartPointerIntrusiveRefCountEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSScript_ObjectBSTSmartPointerGameScript_Internal_AnimationEventCallbackBSTSmartPointerIntrusiveRefCountEntry* BSScript_ObjectBSTSmartPointerGameScript_Internal_AnimationEventCallbackBSTSmartPointerIntrusiveRefCountEntryKernel::GetNewEntry(BSScript_ObjectBSTSmartPointerGameScript_Internal_AnimationEventCallbackBSTSmartPointerIntrusiveRefCountEntry* entries)
{
    BSScript_ObjectBSTSmartPointerGameScript_Internal_AnimationEventCallbackBSTSmartPointerIntrusiveRefCountEntry* entry = nullptr;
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
}   // namespace f4m_1412d29a0

// @f4 0x1412d2a00
namespace f4m_1412d2a00 {
// BSTScatterTableEntry<BSFixedString, BSTSmartPointer<GameScript::Internal::CallbackList,BSTSmartPointerIntrusiveRefCount>>: one slot of the hash table.
struct BSFixedStringBSTSmartPointerGameScript_Internal_CallbackListBSTSmartPointerIntrusiveRefCountEntry {
    void* key;
    void* value;
    BSFixedStringBSTSmartPointerGameScript_Internal_CallbackListBSTSmartPointerIntrusiveRefCountEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values BSTSmartPointer<GameScript::Internal::CallbackList,BSTSmartPointerIntrusiveRefCount>: the counts of a hash table.
struct BSFixedStringBSTSmartPointerGameScript_Internal_CallbackListBSTSmartPointerIntrusiveRefCountEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringBSTSmartPointerGameScript_Internal_CallbackListBSTSmartPointerIntrusiveRefCountEntry* GetNewEntry(BSFixedStringBSTSmartPointerGameScript_Internal_CallbackListBSTSmartPointerIntrusiveRefCountEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringBSTSmartPointerGameScript_Internal_CallbackListBSTSmartPointerIntrusiveRefCountEntry* BSFixedStringBSTSmartPointerGameScript_Internal_CallbackListBSTSmartPointerIntrusiveRefCountEntryKernel::GetNewEntry(BSFixedStringBSTSmartPointerGameScript_Internal_CallbackListBSTSmartPointerIntrusiveRefCountEntry* entries)
{
    BSFixedStringBSTSmartPointerGameScript_Internal_CallbackListBSTSmartPointerIntrusiveRefCountEntry* entry = nullptr;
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
}   // namespace f4m_1412d2a00

// @f4 0x1412d2b60
namespace f4m_1412d2b60 {
void FUN_141b10830(uint32_t* result, uint64_t value, uint32_t seed);

uint32_t FUN_1412d2b60(void* unused, const uint64_t* value)
{
    uint32_t hash;
    FUN_141b10830(&hash, *value, 0);
    return hash;
}
}   // namespace f4m_1412d2b60

// @f4 0x1412d2cd0
namespace f4m_1412d2cd0 {
// Does nothing (an empty override or callback).
void FUN_1412d2cd0()
{
}
}   // namespace f4m_1412d2cd0

// @f4 0x1412d2ce0
namespace f4m_1412d2ce0 {
// Does nothing (an empty override or callback).
void FUN_1412d2ce0()
{
}
}   // namespace f4m_1412d2ce0

// @f4 0x1412d2cf0
namespace f4m_1412d2cf0 {
// Does nothing (an empty override or callback).
void FUN_1412d2cf0()
{
}
}   // namespace f4m_1412d2cf0

// @f4 0x1412d2d00
namespace f4m_1412d2d00 {
void* FUN_1412d2d00(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x100);
}
}   // namespace f4m_1412d2d00

// @f4 0x1412d2d10
namespace f4m_1412d2d10 {
struct Self1412d2d10 {
    void* f00; void* f08; void* f10; void* f18; void* f20;
    void* f28; void* f30;
    unsigned int value;
};

// src: reasoned — true when the dword field at 0x38 is zero
bool FUN_1412d2d10(Self1412d2d10* self)
{
    return !self->value;
}
}   // namespace f4m_1412d2d10

// @f4 0x1412d2d20
namespace f4m_1412d2d20 {
// An object with two 32-bit values at +0x1C and +0x20.
struct Counter_1412d2d20
{
	void* unk00;   // 00
	void* unk08;   // 08
	void* unk10;   // 10
	int unk18;     // 18
	int m_used;    // 1C
	int m_total;   // 20

	bool FUN_1412d2d20() const;
};

// True when the two values are equal.
bool Counter_1412d2d20::FUN_1412d2d20() const
{
	return m_used - m_total == 0;
}
}   // namespace f4m_1412d2d20

// @f4 0x1412d2d30
namespace f4m_1412d2d30 {
// Reasoned: whether nothing is pending (0x20) and the two counters (0x34, 0x38) agree.
struct FUN_1412d2d30_Object
{
    bool FUN_1412d2d30() const;

    uint8_t  unk00[0x20];
    uint32_t pending; // 0x20
    uint8_t  unk24[0x10];
    int32_t  issued;  // 0x34
    int32_t  done;    // 0x38
};

bool FUN_1412d2d30_Object::FUN_1412d2d30() const
{
    if (pending == 0 && issued - done == 0)
        return true;
    return false;
}
}   // namespace f4m_1412d2d30

// @f4 0x1412d2d50
namespace f4m_1412d2d50 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_1412d2d50(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1412d2d50

// @f4 0x1412d2d60
namespace f4m_1412d2d60 {
// The object whose state word at 0x0C this reads (src: reasoned name).
struct UnkObject_1412d2d60
{
    uint8_t unknown00[0x0C];
    uint32_t state0C;
};

uint32_t FUN_1412d2d60(UnkObject_1412d2d60* object)
{
    return object->state0C;
}
}   // namespace f4m_1412d2d60

// @f4 0x1412d2d70
namespace f4m_1412d2d70 {
extern void* DAT_145adc8f8;

void* FUN_1412d2d70()
{
    return DAT_145adc8f8;
}
}   // namespace f4m_1412d2d70

// @f4 0x1412d2d80
namespace f4m_1412d2d80 {
extern void* DAT_145adc8f8;

void* FUN_1412d2d80()
{
    return DAT_145adc8f8;
}
}   // namespace f4m_1412d2d80

// @f4 0x1412d2d90
namespace f4m_1412d2d90 {
extern char DAT_145adc8f8;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_1412d2d90() const;
};

const void* BGSProcedureRangeExecState::FUN_1412d2d90() const
{
    return &DAT_145adc8f8;
}
}   // namespace f4m_1412d2d90

// @f4 0x1412d2da0
namespace f4m_1412d2da0 {
void* FUN_1412d2da0(void* value)
{
    return value;
}
}   // namespace f4m_1412d2da0

// @f4 0x1412d2db0
namespace f4m_1412d2db0 {
void* FUN_1412d2db0(void* value)
{
    return value;
}
}   // namespace f4m_1412d2db0

// @f4 0x1412d2dc0
namespace f4m_1412d2dc0 {
void* FUN_1412d2dc0(void* value)
{
    return value;
}
}   // namespace f4m_1412d2dc0

// @f4 0x1412d2dd0
namespace f4m_1412d2dd0 {
void* FUN_1412d2dd0(void* value)
{
    return value;
}
}   // namespace f4m_1412d2dd0

// @f4 0x1412d2de0
namespace f4m_1412d2de0 {
void* FUN_1412d2de0(void* value)
{
    return value;
}
}   // namespace f4m_1412d2de0

// @f4 0x1412d2df0
namespace f4m_1412d2df0 {
void* FUN_1412d2df0(void* value)
{
    return value;
}
}   // namespace f4m_1412d2df0

// @f4 0x1412d2e00
namespace f4m_1412d2e00 {
struct Obj {
    char m_pad_0x0[0xc];
    int m_a;
    int m_b;
};
int FUN_1412d2e00(Obj* self) { return self->m_a - self->m_b; }
}   // namespace f4m_1412d2e00

// @f4 0x1412d2e10
namespace f4m_1412d2e10 {
struct Obj {
    char m_pad_0x0[0xc];
    int m_a;
    int m_b;
};
int FUN_1412d2e10(Obj* self) { return self->m_a - self->m_b; }
}   // namespace f4m_1412d2e10

// @f4 0x1412d2e20
namespace f4m_1412d2e20 {
struct ObjectWithCounts {
  void *unk00;
  uint32_t unk08;
  uint32_t value0c;
  uint32_t value10;
};

int FUN_1412d2e20(const ObjectWithCounts *object) {
  return object->value0c - object->value10;
}
}   // namespace f4m_1412d2e20

// @f4 0x1412d2e30
namespace f4m_1412d2e30 {
// Stand-in view of the object whose dword at 0x38 this reads.
struct ObjectFields38
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    int32_t value38;
};

// Reads the value at 0x38.
int32_t FUN_1412d2e30(const ObjectFields38* holder)
{
    return holder->value38;
}
}   // namespace f4m_1412d2e30

// @f4 0x1412d2e40
namespace f4m_1412d2e40 {
struct Record_1412d2e40
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
};
unsigned int FUN_1412d2e40(const Record_1412d2e40* record)
{
    return record->unk04 - record->unk08;
}
}   // namespace f4m_1412d2e40

// @f4 0x1412d2e50
namespace f4m_1412d2e50 {
struct Record_1412d2e50
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
};
unsigned int FUN_1412d2e50(const Record_1412d2e50* record)
{
    return record->unk04 - record->unk08;
}
}   // namespace f4m_1412d2e50

// @f4 0x1412d2e60
namespace f4m_1412d2e60 {
struct Record_1412d2e60
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
};
unsigned int FUN_1412d2e60(const Record_1412d2e60* record)
{
    return record->unk04 - record->unk08;
}
}   // namespace f4m_1412d2e60

// @f4 0x1412d2e70
namespace f4m_1412d2e70 {
unsigned char FUN_1412d2e70(const unsigned char* value)
{
    return *value;
}
}   // namespace f4m_1412d2e70

// @f4 0x1412d2e80
namespace f4m_1412d2e80 {
unsigned char FUN_1412d2e80(const unsigned char* value)
{
    return *value;
}
}   // namespace f4m_1412d2e80

// @f4 0x1412d2e90
namespace f4m_1412d2e90 {
unsigned char FUN_1412d2e90(const unsigned char* value)
{
    return *value;
}
}   // namespace f4m_1412d2e90

// @f4 0x1412d2ea0
namespace f4m_1412d2ea0 {
unsigned char FUN_1412d2ea0(const unsigned char* value)
{
    return *value;
}
}   // namespace f4m_1412d2ea0

// @f4 0x1412d2eb0
namespace f4m_1412d2eb0 {
extern char DAT_14380af40;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_1412d2eb0() const;
};

const void* BGSProcedureRangeExecState::FUN_1412d2eb0() const
{
    return &DAT_14380af40;
}
}   // namespace f4m_1412d2eb0

// @f4 0x1412d2ec0
namespace f4m_1412d2ec0 {
extern char DAT_14380af44;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_1412d2ec0() const;
};

const void* BGSProcedureRangeExecState::FUN_1412d2ec0() const
{
    return &DAT_14380af44;
}
}   // namespace f4m_1412d2ec0

// @f4 0x1412d2ed0
namespace f4m_1412d2ed0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_1412d2ed0(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1412d2ed0

// @f4 0x1412d2ee0
namespace f4m_1412d2ee0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_1412d2ee0(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1412d2ee0

// @f4 0x1412d2ef0
namespace f4m_1412d2ef0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_1412d2ef0(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1412d2ef0

// @f4 0x1412d2f00
namespace f4m_1412d2f00 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_1412d2f00(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1412d2f00

// @f4 0x1412d2f10
namespace f4m_1412d2f10 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_1412d2f10(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1412d2f10

// @f4 0x1412d2f20
namespace f4m_1412d2f20 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_1412d2f20(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1412d2f20

// @f4 0x1412d2f30
namespace f4m_1412d2f30 {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void FUN_141b0f2e0(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void FUN_141b107a0(uint32_t* outHash, uint32_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager DAT_1438cc980;
// src: reasoned
extern "C" uint32_t DAT_1438cce00;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        return &DAT_1438cc980;
    }
};

// BSTScatterTable<uint32_t, uint64_t> entry; value type unverified  // src: modding community
struct ScatterEntry {
    uint32_t key;
    uint64_t value;
    ScatterEntry* next;
};

// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void FUN_1412d3b30(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

// BSTScatterTable  // src: modding community
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable<uint32_t, uint64_t>::Grow instantiation; exact owner unverified
    void FUN_1412d2f30();
};

void BSTScatterTable::FUN_1412d2f30() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        FUN_141b0efd0(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(ScatterEntry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                FUN_141b107a0(&hash, entry->key, 0);
                FUN_1412d3b30(this, entries, hash, entry);
            }
            ++entry;
        }
        FUN_141b0f2e0(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace f4m_1412d2f30
