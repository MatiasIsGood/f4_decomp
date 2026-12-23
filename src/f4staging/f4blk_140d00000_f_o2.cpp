// src/f4staging/f4blk_140d00000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <ctype.h>
#include <windows.h>

// @f4 0x140d0f090
namespace f4m_140d0f090 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_140d0f090(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140d0f090

// @f4 0x140d0f0d0
namespace f4m_140d0f0d0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_140d0f0d0(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140d0f0d0

// @f4 0x140d0f150
namespace f4m_140d0f150 {
struct BSFixedString
{
    ~BSFixedString();
    uint8_t unknown000[0x10];
};

struct StringArray
{
    uint32_t flags;
    uint8_t unknown004[4];
    BSFixedString* strings;
};

void FUN_140d0f150(StringArray* object, uint32_t index, uint32_t count)
{
    BSFixedString* base;
    if (object->flags & 0x80000000)
        base = (BSFixedString*)&object->strings;
    else
        base = object->strings;
    BSFixedString* current = base + index;
    if (count != 0)
    {
        uint64_t remaining = count;
        do
        {
            current->BSFixedString::~BSFixedString();
            ++current;
            --remaining;
        } while (remaining != 0);
    }
}
}   // namespace f4m_140d0f150

// @f4 0x140d0f1a0
namespace f4m_140d0f1a0 {
struct Object;

struct Member8_Object
{
	char data[0x8];
};

struct Member10_Object
{
	char data[0x11d];
};

struct Object
{
	char pad00[0x8];
	Member8_Object k8;
	Member10_Object k10;
	unsigned char u12d;
};

extern unsigned __int64 DAT_1458d32e8;
void FUN_141b7da30();
void FUN_141b6f390(void*);
void FUN_140d10390(unsigned __int64, void*);
void FUN_141b7da50();
unsigned __int64 FUN_141b6f3f0(void*);
void FUN_140d10fc0(unsigned __int64, void*);

void FUN_140d0f1a0(Object* apThis, unsigned char auiArg1)
{
	if ((unsigned char)auiArg1 != apThis->u12d)
	{
	apThis->u12d = (unsigned char)auiArg1;
	if ((unsigned char)auiArg1)
	{
	FUN_141b7da30();
	FUN_141b6f390(&apThis->k8);
	unsigned __int64 v0 = DAT_1458d32e8;
	FUN_140d10390(v0, &apThis->k10);
	return;
	}
	FUN_141b7da50();
	unsigned __int64 r4 = FUN_141b6f3f0(&apThis->k8);
	unsigned __int64 v1 = r4;
	FUN_140d10fc0(DAT_1458d32e8, &apThis->k10);
	return;
	}
}
}   // namespace f4m_140d0f1a0

// @f4 0x140d0f210
namespace f4m_140d0f210 {
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(void* manager, void* state);

struct SmallEntry {
    uint32_t key;
    uint32_t value;
    SmallEntry* next;

    void Destroy();
};

struct LargeEntry {
    uint8_t key[0xc];
    uint32_t value;
    LargeEntry* next;

    void Destroy();
};

void FUN_140d0fa70(SmallEntry* entry, uint32_t* value);
void FUN_140d0fa80(LargeEntry* entry, uint32_t* value);

inline void SmallEntry::Destroy()
{
    FUN_140d0fa70(this, &value);
}

inline void LargeEntry::Destroy()
{
    FUN_140d0fa80(this, &value);
}

template <class Entry> struct HashTable {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t capacity;
    uint64_t freeCount;
    Entry* sentinel;
    uint64_t unk20;
    Entry* entries;

    __forceinline void Clear()
    {
        Entry* entry = entries;
        if (entry) {
            for (uint32_t count = capacity; count != 0;) {
                --count;
                if (entry->next) {
                    entry->Destroy();
                    entry->next = 0;
                }
                ++entry;
            }
            void* memory = entries;
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(memory, false);
            entries = 0;
        }
        capacity = 0;
        freeCount = 0;
    }
};

class RefCountedObject {
public:
    virtual ~RefCountedObject();

    long refCount;
};

class Manager {
public:
    void FUN_141b887e0(RefCountedObject** object, uint32_t reason);
};

void FUN_141b880a0(Manager** manager);

struct Owner {
    uint8_t unk00[0x20];
    HashTable<SmallEntry> smallTable;
    HashTable<LargeEntry> largeTable;
    uint8_t unk80[0x110 - 0x80];
    RefCountedObject* object;
    uint8_t unk118[0x12d - 0x118];
    bool registered;
};

void FUN_140d0f210(Owner* owner, uint32_t reason)
{
    if (owner->registered && owner->object) {
        Manager* manager = 0;
        FUN_141b880a0(&manager);
        manager->FUN_141b887e0(&owner->object, reason);

        RefCountedObject* object = owner->object;
        if (object) {
            owner->object = 0;
            if (_InterlockedDecrement(&object->refCount) == 0) {
                delete object;
            }
        }

        owner->smallTable.Clear();
        owner->largeTable.Clear();
    }
}
}   // namespace f4m_140d0f210

// @f4 0x140d0f3e0
namespace f4m_140d0f3e0 {
// FUN_140d0f3e0: scatter table lookup, copies the found value out.
struct Entry_140d0f3e0 {
    char pad[0xc];
    uint32_t value;
};

struct Table_140d0f3e0 {
    char pad[0x20];
    void* entries;
};

struct Owner_140d0f3e0 {
    char pad[8];
    Table_140d0f3e0 table;
};

Entry_140d0f3e0* FUN_140d0f470(Table_140d0f3e0* table, void* entries, uint32_t hash, const uint32_t* key);

static inline bool Contains_140d0f3e0(Entry_140d0f3e0* e)
{
    return e ? true : false;
}

bool FUN_140d0f3e0(Owner_140d0f3e0* self, const uint32_t* key, uint32_t* out)
{
    Table_140d0f3e0* table = &self->table;
    Entry_140d0f3e0* e = FUN_140d0f470(table, table->entries, *key, key);
    bool found = Contains_140d0f3e0(e);
    if (found) {
        *out = e->value;
    }
    return found;
}
}   // namespace f4m_140d0f3e0

// @f4 0x140d0f470
namespace f4m_140d0f470 {
struct Key {
    uint32_t a;
    uint32_t b;
    uint32_t c;
};

struct Entry {
    Key key;
    uint32_t pad;
    Entry* next;
};

class Table {
public:
    Entry* Find(Entry* entries, uint32_t hash, const Key* key);

    uint32_t unused;
    uint32_t mask;
    uint64_t unused2;
    Entry* sentinel;
};

Entry* Table::Find(Entry* entries, uint32_t hash, const Key* key)
{
    Entry* result = 0;
    if (entries) {
        Entry* e = entries + (uint64_t)((mask - 1) & hash);
        if (e && e->next) {
            uint64_t rhs = ((uint64_t)key->b << 32) | key->a;
            uint32_t rc = key->c;
            do {
                uint64_t lhs = ((uint64_t)e->key.b << 32) | e->key.a;
                bool x = lhs == rhs;
                bool y = e->key.c == rc;
                if (x & y) {
                    result = e;
                    break;
                }
                e = e->next;
            } while (e && e != sentinel);
        }
    }
    return result;
}
}   // namespace f4m_140d0f470

// @f4 0x140d0f510
namespace f4m_140d0f510 {
struct Key {
    uint32_t a;
    uint32_t b;
    uint32_t c;
};

struct Node {
    Key key;
    Node* next;
};

static inline bool KeyEq(const Key& x, const Key& y)
{
    uint64_t xl = ((uint64_t)x.b << 32) | x.a;
    uint64_t yl = ((uint64_t)y.b << 32) | y.a;
    bool lo = xl == yl;
    bool hi = x.c == y.c;
    return (lo & hi) != 0;
}

class NodeTable {
public:
    Node* Find(Node* table, uint32_t hash, const Key* key);

    uint32_t pad0;
    uint32_t mask;
    uint8_t pad8[0x8];
    Node* sentinel;
};

Node* NodeTable::Find(Node* table, uint32_t hash, const Key* key)
{
    Node* result = 0;
    if (table) {
        Node* n = table + (uint64_t)((mask - 1) & hash);
        if (n && n->next != result) {
            do {
                if (KeyEq(n->key, *key)) {
                    result = n;
                    break;
                }
                n = n->next;
            } while (n && n != sentinel);
        }
    }
    return result;
}
}   // namespace f4m_140d0f510

// @f4 0x140d0f600
namespace f4m_140d0f600 {
char* FUN_140d0f470(char*, char*, uint32_t, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
bool FUN_140d0f600(char* arg0, char* arg1, char* arg2)
{
    uint32_t value1 = *reinterpret_cast<uint32_t*>(arg1);
    char* value2 = *reinterpret_cast<char**>((arg0 + 0x20));
    char* result3 = FUN_140d0f470(arg0, value2, value1, arg1);
    bool value4 = result3 != 0;
    if (value4 != 0) {
        uint32_t value5 = *reinterpret_cast<uint32_t*>((result3 + 0xC));
        *reinterpret_cast<uint32_t*>(arg2) = value5;
    }
    return value4;
}
}   // namespace f4m_140d0f600

// @f4 0x140d0f630
namespace f4m_140d0f630 {
struct Vec3_140d0f630
{
    float x, y, z;
    Vec3_140d0f630& operator=(const Vec3_140d0f630& o) { z = o.z; uint64_t xy = ((uint64_t)*(const uint32_t*)&o.y << 32) | *(const uint32_t*)&o.x; *(uint32_t*)&x = (uint32_t)xy; *(uint32_t*)&y = (uint32_t)(xy >> 32); return *this; }
};

struct Table_140d0f630
{
    char pad[0x20];
    void* entries;          // 0x20
};

void FUN_141b10740(uint32_t* outHash, const void* key, uint32_t seed, uint32_t size);
Vec3_140d0f630* FUN_140d0f510(Table_140d0f630* self, void* entries, uint32_t hash, const void* key);

bool FUN_140d0f630(Table_140d0f630* self, const void* key, Vec3_140d0f630* out)
{
    uint32_t hash;
    FUN_141b10740(&hash, key, 12, 0);
    Vec3_140d0f630* found = FUN_140d0f510(self, self->entries, hash, key);
    bool ok = found != 0;
    if (ok)
        *out = *found;
    return ok;
}
}   // namespace f4m_140d0f630

// @f4 0x140d0f6b0
namespace f4m_140d0f6b0 {
// The hash function.  src: traced callee
extern "C" void FUN_141b10740(void* dst, void* src, uint32_t a3, uint32_t a4);

// The table lookup.  src: traced callee
extern "C" void* FUN_140d0f510(void* table, void* p, uint32_t hash, void* key);

// The hash table.  src: reasoned name
struct HashTable {
    uint32_t m_uField0;      // +0x00
    uint32_t m_uField4;      // +0x04
    uint8_t m_pad008[0x18];
    void* m_pField20;        // +0x20
};

// The owner.  src: reasoned name
struct Owner {
    uint8_t m_pad000[8];
    HashTable m_table;       // +0x08
};

// Looks the key up in the owner's table.  src: reasoned name
bool FUN_140d0f6b0(Owner* self, void* a2)
{
    HashTable* table = (HashTable*)((char*)self + 8);

    uint32_t hash;
    FUN_141b10740(&hash, a2, 0xc, 0);

    void* r = FUN_140d0f510(table, table->m_pField20, hash, a2);
    return r != 0;
}
}   // namespace f4m_140d0f6b0

// @f4 0x140d0f700
namespace f4m_140d0f700 {
struct HashEntry_140d0f700
{
    uint64_t value;     // 00
    HashEntry_140d0f700* next;    // 08
};

struct HashTable_140d0f700
{
    uint32_t unk00;       // 00
    uint32_t capacity;    // 04
    uint32_t freeCount;   // 08
    uint32_t freeOffset;  // 0C
};

// Finds an unused entry in the table's storage, scanning down from the last free slot.
HashEntry_140d0f700* FUN_140d0f700(HashTable_140d0f700* table, HashEntry_140d0f700* entries)
{
    HashEntry_140d0f700* result = 0;
    if (table->freeCount != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeOffset = (table->freeOffset - 1) & mask;
            HashEntry_140d0f700* entry = &entries[table->freeOffset];
            if (entry->next == 0) {
                result = entry;
            }
        } while (result == 0);
        --table->freeCount;
    }
    return result;
}
}   // namespace f4m_140d0f700

// @f4 0x140d0f750
namespace f4m_140d0f750 {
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
    BSFixedStringIBSTCreatorIProcedureEntry* FUN_140d0f750(BSFixedStringIBSTCreatorIProcedureEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringIBSTCreatorIProcedureEntry* BSFixedStringIBSTCreatorIProcedureEntryKernel::FUN_140d0f750(BSFixedStringIBSTCreatorIProcedureEntry* entries)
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
}   // namespace f4m_140d0f750

// @f4 0x140d0f7b0
namespace f4m_140d0f7b0 {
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
    BSFixedStringIBSTCreatorIProcedureEntry* FUN_140d0f7b0(BSFixedStringIBSTCreatorIProcedureEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringIBSTCreatorIProcedureEntry* BSFixedStringIBSTCreatorIProcedureEntryKernel::FUN_140d0f7b0(BSFixedStringIBSTCreatorIProcedureEntry* entries)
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
}   // namespace f4m_140d0f7b0

// @f4 0x140d0f820
namespace f4m_140d0f820 {
void FUN_141b10740(void* buffer, void* context, uint32_t count, uint32_t flags);

uint32_t FUN_140d0f820(void* object, void* context)
{
    uint32_t result;
    FUN_141b10740(&result, context, 12, 0);
    return result;
}
}   // namespace f4m_140d0f820

// @f4 0x140d0f950
namespace f4m_140d0f950 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145a738d0;
extern SingletonSource DAT_145a738e0;
Singleton* FUN_140d0de70(SingletonSource* source);

// Creates the global object on first use.
void FUN_140d0f950()
{
    if (!DAT_145a738d0)
        DAT_145a738d0 = FUN_140d0de70(&DAT_145a738e0);
}
}   // namespace f4m_140d0f950

// @f4 0x140d0f980
namespace f4m_140d0f980 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145a738d0;
extern SingletonSource DAT_145a738e0;
Singleton* FUN_140d0de70(SingletonSource* source);

// Creates the global object on first use.
void FUN_140d0f980()
{
    if (!DAT_145a738d0)
        DAT_145a738d0 = FUN_140d0de70(&DAT_145a738e0);
}
}   // namespace f4m_140d0f980

// @f4 0x140d0fa10
namespace f4m_140d0fa10 {
class SharedObjectForShutdown {
public:
    virtual void Destroy(bool releaseStorage);
};
extern SharedObjectForShutdown* DAT_145a738d0;

// src: REASONED; Runs the virtual destructor and clears the static pointer.
void FUN_140d0fa10() {
    if (DAT_145a738d0) {
        DAT_145a738d0->Destroy(false);
        DAT_145a738d0 = nullptr;
    }
}
}   // namespace f4m_140d0fa10

// @f4 0x140d0fa40
namespace f4m_140d0fa40 {
// AppResourceCaching::`anonymous_namespace'::Manager: the singleton object (destroyed through its virtual destructor).
class AppResourceCaching_Anonymous_namespace_Manager {
public:
    virtual ~AppResourceCaching_Anonymous_namespace_Manager();
};

extern AppResourceCaching_Anonymous_namespace_Manager* g_145a738d0;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<AppResourceCaching::`anonymous_namespace'::Manager,BSTSingletonSDMOpStaticBuffer<AppResourceCaching::`anonymous_namespace'::Manager>>>
struct AppResourceCaching_Anonymous_namespace_ManagerSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void AppResourceCaching_Anonymous_namespace_ManagerSDMBase::KillSDM()
{
    if (g_145a738d0) {
        g_145a738d0->~AppResourceCaching_Anonymous_namespace_Manager();
        g_145a738d0 = nullptr;
    }
}
}   // namespace f4m_140d0fa40

// @f4 0x140d0fa70
namespace f4m_140d0fa70 {
// Does nothing (an empty override or callback).
void FUN_140d0fa70()
{
}
}   // namespace f4m_140d0fa70

// @f4 0x140d0fa80
namespace f4m_140d0fa80 {
// Does nothing (an empty override or callback).
void FUN_140d0fa80()
{
}
}   // namespace f4m_140d0fa80

// @f4 0x140d0fa90
namespace f4m_140d0fa90 {
// Does nothing (an empty override or callback).
void FUN_140d0fa90()
{
}
}   // namespace f4m_140d0fa90

// @f4 0x140d0faa0
namespace f4m_140d0faa0 {
// Does nothing (an empty override or callback).
void FUN_140d0faa0()
{
}
}   // namespace f4m_140d0faa0

// @f4 0x140d0fab0
namespace f4m_140d0fab0 {
// Does nothing (an empty override or callback).
void FUN_140d0fab0()
{
}
}   // namespace f4m_140d0fab0

// @f4 0x140d0fac0
namespace f4m_140d0fac0 {
// Does nothing (an empty override or callback).
void FUN_140d0fac0()
{
}
}   // namespace f4m_140d0fac0

// @f4 0x140d0fad0
namespace f4m_140d0fad0 {
// Does nothing (an empty override or callback).
void FUN_140d0fad0()
{
}
}   // namespace f4m_140d0fad0

// @f4 0x140d0fae0
namespace f4m_140d0fae0 {
// Does nothing (an empty override or callback).
void FUN_140d0fae0()
{
}
}   // namespace f4m_140d0fae0

// @f4 0x140d0faf0
namespace f4m_140d0faf0 {
// Does nothing (an empty override or callback).
void FUN_140d0faf0()
{
}
}   // namespace f4m_140d0faf0

// @f4 0x140d0fb00
namespace f4m_140d0fb00 {
// Does nothing (an empty override or callback).
void FUN_140d0fb00()
{
}
}   // namespace f4m_140d0fb00

// @f4 0x140d0fe70
namespace f4m_140d0fe70 {
enum BSEventNotifyControl
{
    BSEVENT_CONTINUE = 0,
    BSEVENT_STOP = 1
};

template <class T> class BSTEventSource;

template <class T>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
    virtual BSEventNotifyControl ProcessEvent(const T& arEvent, BSTEventSource<T>* apSource) = 0;
};

namespace BSResource
{
    struct FileID
    {
        unsigned int uiFile;
        unsigned int uiExt;
    };

    struct ID : FileID
    {
        unsigned int uiDir;
    };

    class Location;

    struct NameFoundEvent
    {
        const char* pNameText;
        const ID& rID;
        Location& rLocation;
    };

    struct ArchiveRegisteredEvent;

    unsigned int QPathSeparator();
}

struct TESDataHandlerPostBuildFileListEvent;

// Empty singleton base (static-buffer policy), declared only for the layout.
template <class T>
struct BSTSingletonSDM
{
};

// Scatter table entry and table field names are guesses; offsets are the real ones.
template <class Key, class Value>
struct BSTScatterTableEntry
{
    Key key;
    Value value;
    BSTScatterTableEntry* pNext;
};

template <class Key, class Value>
class BSTHashMap
{
public:
    typedef BSTScatterTableEntry<Key, Value> Entry;

    const Entry* Find(const Key& arKey) const
    {
        const Entry* pFound = 0;
        if (pTable)
        {
            const Entry* pEntry = &pTable[arKey & (uiSize - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->key == arKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool GetAt(const Key& arKey, Value& arValue) const
    {
        const Entry* pEntry = Find(arKey);
        bool bFound = pEntry != 0;
        if (bFound)
            arValue = pEntry->value;
        return bFound;
    }

    uint64_t uiUnknown00;   // meaning unknown
    unsigned int uiUnknown08; // meaning unknown
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    Entry* pSentinel;
    uint64_t uiAllocator;   // meaning unknown (allocator state)
    Entry* pTable;
};

namespace AppResourceCaching
{
    namespace
    {
        class Manager;
    }
}

// Manager::AddOp (not bound in the symbol map).
void FUN_140d0ec50(AppResourceCaching::Manager* apManager, const char* apPath,
                   BSResource::Location& arLocation, unsigned int auiValue);

namespace AppResourceCaching
{
    namespace
    {
        // Bases from the Manager vtable symbols (one vtable per event sink) and its RTTI.
        class Manager : public BSTSingletonSDM<Manager>,
                        public BSTEventSink<BSResource::NameFoundEvent>,
                        public BSTEventSink<BSResource::ArchiveRegisteredEvent>,
                        public BSTEventSink<TESDataHandlerPostBuildFileListEvent>
        {
        public:
            virtual BSEventNotifyControl ProcessEvent(const BSResource::NameFoundEvent& arEvent,
                                                      BSTEventSource<BSResource::NameFoundEvent>*);

            uint64_t uiUnknown18;   // meaning unknown (the constructor treats this+0x18 as the singleton base)
            BSTHashMap<unsigned int, unsigned int> kDirMap;   // name is a guess
            BSTHashMap<BSResource::ID, unsigned int> kFileMap;   // name is a guess; type from the SetAt symbols
            BSTHashMap<BSResource::ID, BSResource::ID> kFileSet;  // a BSTSet<ID> in the destructor; name is a guess
            uint64_t uiUnknownB0;   // meaning unknown
            uint64_t uiUnknownB8;   // meaning unknown
            uint64_t uiUnknownC0;   // meaning unknown
            uint64_t uiUnknownC8;   // meaning unknown
            uint64_t uiUnknownD0;   // meaning unknown
            uint64_t uiUnknownD8;   // meaning unknown
            uint64_t uiUnknownE0;   // meaning unknown
            uint64_t uiUnknownE8;   // meaning unknown
            uint64_t uiUnknownF0;   // meaning unknown
            uint64_t uiUnknownF8;   // meaning unknown
            uint64_t uiUnknown100;   // meaning unknown
            uint64_t uiUnknown108;   // meaning unknown
            void* pTask;            // BSTSmartPointer<BSResource::CacheDrive::Task> in AddOp
            unsigned int uiUnknown118;     // meaning unknown
            unsigned int uiLastDir;        // name is a guess
            unsigned int uiLastValue;      // name is a guess
            unsigned int uiUnknown124;     // meaning unknown
            unsigned int uiUnknown128;     // meaning unknown
            bool bLastDirFound;            // name is a guess
        };

        // src: PC_PDB_2019 0x140d0fe70
        BSEventNotifyControl Manager::ProcessEvent(const BSResource::NameFoundEvent& arEvent,
                                                   BSTEventSource<BSResource::NameFoundEvent>*)
        {
            unsigned int uiDir = arEvent.rID.uiDir;
            if (uiDir != uiLastDir)
            {
                uiLastDir = uiDir;
                bLastDirFound = kDirMap.GetAt(uiDir, uiLastValue);
            }
            if (bLastDirFound)
            {
                char path[MAX_PATH];
                const char* pSrc = arEvent.pNameText;
                char* pDst = path;
                bool bMore = true;
                do
                {
                    int c = *pSrc++;
                    if (c != 0 && (c == '/' || c == '\\'))
                        *pDst = (char)BSResource::QPathSeparator();
                    else if (c != 0 && c >= 'a' && c <= 'z')
                        *pDst = (char)toupper(c);
                    else
                    {
                        if (c == 0)
                            bMore = false;
                        *pDst = (char)c;
                    }
                    ++pDst;
                } while (bMore);
                FUN_140d0ec50(this, path, arEvent.rLocation, uiLastValue);
            }
            return BSEVENT_CONTINUE;
        }
    }
}
}   // namespace f4m_140d0fe70

// @f4 0x140d0ffb0
namespace f4m_140d0ffb0 {
namespace AppResourceCaching {
namespace {
class Manager {
public:
    virtual int FUN_140d0ffb0() const;
};

int Manager::FUN_140d0ffb0() const
{
    return 0;
}
}
}
}   // namespace f4m_140d0ffb0

// @f4 0x140d0ffc0
namespace f4m_140d0ffc0 {
extern char DAT_145a738e0;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_140d0ffc0() const;
};

const void* BGSProcedureRangeExecState::FUN_140d0ffc0() const
{
    return &DAT_145a738e0;
}
}   // namespace f4m_140d0ffc0

// @f4 0x140d0ffd0
namespace f4m_140d0ffd0 {
extern void* DAT_145a738d0;

void* FUN_140d0ffd0()
{
    return DAT_145a738d0;
}
}   // namespace f4m_140d0ffd0

// @f4 0x140d0ffe0
namespace f4m_140d0ffe0 {
extern void* DAT_145a738d0;

void* FUN_140d0ffe0()
{
    return DAT_145a738d0;
}
}   // namespace f4m_140d0ffe0

// @f4 0x140d0fff0
namespace f4m_140d0fff0 {
extern char DAT_145a738d0;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_140d0fff0() const;
};

const void* BGSProcedureRangeExecState::FUN_140d0fff0() const
{
    return &DAT_145a738d0;
}
}   // namespace f4m_140d0fff0
