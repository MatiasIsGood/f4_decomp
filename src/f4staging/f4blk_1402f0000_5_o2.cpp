// src/f4staging/f4blk_1402f0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSScrapArray.h"

// @f4 0x1402f5000
namespace f4m_1402f5000 {
// BSTScatterTable<uint64_t, uint64_t>  // src: modding community
struct ScatterTableEntry {
    uint64_t           key;
    uint64_t           value;
    ScatterTableEntry* next;

    void Set(const uint64_t& newKey, const uint64_t& newValue, ScatterTableEntry* nextEntry) {
        key   = newKey;
        value = newValue;
        next  = nextEntry;
    }
};

struct BSTScatterTable;

extern "C" ScatterTableEntry* FUN_1402f6670(BSTScatterTable* table, ScatterTableEntry* entries);
extern "C" void               FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);

struct BSTScatterTable {
    uint32_t           flagsOrReserved;
    uint32_t           capacity;
    uint32_t           freeCount;
    uint32_t           lastFreeIndex;
    ScatterTableEntry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertEntry instantiation; exact owner unverified
    bool FUN_1402f5000(
        ScatterTableEntry* entries,
        uint32_t           hash,
        const uint64_t*    key,
        const uint64_t*    value);
};

bool BSTScatterTable::FUN_1402f5000(
    ScatterTableEntry* entries,
    uint32_t           hash,
    const uint64_t*    key,
    const uint64_t*    value) {
    bool result = false;
    if (entries) {
        ScatterTableEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            entry->Set(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterTableEntry* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result     = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterTableEntry* freeEntry = FUN_1402f6670(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b10830(&existingHash, entry->key, 0);
                    ScatterTableEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        freeEntry->Set(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(
                            freeEntry,
                            sizeof(ScatterTableEntry),
                            entry,
                            sizeof(ScatterTableEntry));
                        home->next = freeEntry;
                        entry->Set(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1402f5000

// @f4 0x1402f5170
namespace f4m_1402f5170 {
// BSTScatterTable<uint64_t, uint64_t>  // src: modding community
struct ScatterTableEntry {
    uint64_t           key;
    uint64_t           value;
    ScatterTableEntry* next;

    void Set(const uint64_t& newKey, const uint64_t& newValue, ScatterTableEntry* nextEntry) {
        key   = newKey;
        value = newValue;
        next  = nextEntry;
    }
};

struct BSTScatterTable;

extern "C" ScatterTableEntry* FUN_1402f66d0(BSTScatterTable* table, ScatterTableEntry* entries);
extern "C" void               FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);

struct BSTScatterTable {
    uint32_t           flagsOrReserved;
    uint32_t           capacity;
    uint32_t           freeCount;
    uint32_t           lastFreeIndex;
    ScatterTableEntry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertEntry instantiation; exact owner unverified
    bool FUN_1402f5170(
        ScatterTableEntry* entries,
        uint32_t           hash,
        const uint64_t*    key,
        const uint64_t*    value);
};

bool BSTScatterTable::FUN_1402f5170(
    ScatterTableEntry* entries,
    uint32_t           hash,
    const uint64_t*    key,
    const uint64_t*    value) {
    bool result = false;
    if (entries) {
        ScatterTableEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            entry->Set(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterTableEntry* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result     = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterTableEntry* freeEntry = FUN_1402f66d0(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b10830(&existingHash, entry->key, 0);
                    ScatterTableEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        freeEntry->Set(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(
                            freeEntry,
                            sizeof(ScatterTableEntry),
                            entry,
                            sizeof(ScatterTableEntry));
                        home->next = freeEntry;
                        entry->Set(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1402f5170

// @f4 0x1402f52e0
namespace f4m_1402f52e0 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void FUN_1402f7030(ScatterTable* table);
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t mode);
bool FUN_1402f5000(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void FUN_1402f52e0(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_1402f5000(table, table->entries, keyHash, key, value, extra)) {
        FUN_1402f7030(table);
    }
}
}   // namespace f4m_1402f52e0

// @f4 0x1402f5370
namespace f4m_1402f5370 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void FUN_1402f7140(ScatterTable* table);
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t mode);
bool FUN_1402f5170(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void FUN_1402f5370(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_1402f5170(table, table->entries, keyHash, key, value, extra)) {
        FUN_1402f7140(table);
    }
}
}   // namespace f4m_1402f5370

// @f4 0x1402f5400
namespace f4m_1402f5400 {
struct TraversalChildren {
    char pad_000[0x128];
    void** children;
    char pad_130[2];
    unsigned short childCount;
};

struct TraversalNode {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual TraversalChildren* GetChildren();
};

struct TraversalVisitor;

int FUN_1402f3f20(TraversalVisitor* visitor, TraversalNode* node);

// Visit a node, then its children in order, stopping early on a result of 1; a result of 2 skips the node.
int FUN_1402f5400(TraversalNode* node, TraversalVisitor* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        result = FUN_1402f3f20(visitor, node);
        if (result == 2) {
            result = 0;
        } else {
            TraversalChildren* group = node->GetChildren();
            if (group) {
                unsigned int count = group->childCount;
                for (; index < count && result != 1; ++index) {
                    TraversalNode* child = static_cast<TraversalNode*>(group->children[index]);
                    result = FUN_1402f5400(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1402f5400

// @f4 0x1402f54d0
namespace f4m_1402f54d0 {
struct NiNode;
struct NiAVObject {
    virtual void Destroy();
    virtual void DeleteThis();
    virtual const void* GetRTTI() const;
    virtual void* IsNiObject();
    virtual NiNode* IsNode();
    unsigned int m_uiRefCount;
    const char* m_kName;
    void* m_spControllers;
    void* m_pkExtra;
    NiNode* m_pkParent;
    float m_kLocal[16], m_kWorld[16], m_kWorldBound[4], m_kPreviousWorld[16];
    void* m_spCollisionObject;
    uint64_t m_uFlags, uiUserData;
    float fFadeAmount;
    unsigned char lodState[4];
};
struct NiNode : NiAVObject {
    void* childrenArrayVtable;
    NiAVObject** children;
    uint16_t capacity, size;
};
struct NamedAttachment { void* typeInfo; uint64_t identity; const char* name; };
extern "C" void FUN_1403f6520(NiNode*);
struct TaskQueueInterface;
extern TaskQueueInterface* DAT_145ac64f0;
extern "C" void FUN_140d58ae0(TaskQueueInterface*, NiAVObject*);

namespace BSVisit {
    enum BSVisitControl { Continue = 0, Stop = 1, Skip = 2 };

    template <class T>
    BSVisitControl TraverseScenegraphNodes(NiAVObject* ap3D, const T& visitor);
}

struct lambda_81b9bb6342bd67f51dbb196da506825f {
    NamedAttachment*& attachment;
    bool& found;
    BSVisit::BSVisitControl operator()(NiNode* node) const {
        if (node->m_kName == attachment->name) {
            found = true;
            FUN_1403f6520(node);
            FUN_140d58ae0(DAT_145ac64f0, node);
        }
        return found ? BSVisit::Stop : BSVisit::Continue;
    }
};

// src: PC_PDB_2019 0x1402f54d0
template <>
BSVisit::BSVisitControl BSVisit::TraverseScenegraphNodes<lambda_81b9bb6342bd67f51dbb196da506825f>(
    NiAVObject* ap3D, const lambda_81b9bb6342bd67f51dbb196da506825f& visitor)
{
    BSVisitControl result = Continue;
    if (ap3D) {
        NiNode* node = ap3D->IsNode();
        if (node) {
            result = visitor(node);
            if (result == Skip) {
                result = Continue;
            } else {
                unsigned int count = node->size;
                for (unsigned int i = 0; i < count; ++i) {
                    if (result == Stop)
                        break;
                    NiAVObject* child = node->children[i];
                    if (child)
                        result = TraverseScenegraphNodes(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1402f54d0

// @f4 0x1402f5840
namespace f4m_1402f5840 {
uint64_t FUN_140151bd0(uint8_t, uint64_t);

extern unsigned char DAT_142c71ca8[];

uint64_t FUN_1402f5840(uint64_t arg1, uint64_t arg2)
{
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = arg2;
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c71ca8);
    FUN_140151bd0(0x90, arg1);
    return arg1;
}
}   // namespace f4m_1402f5840

// @f4 0x1402f5870
namespace f4m_1402f5870 {
uint64_t FUN_140151bd0(uint8_t, uint64_t);

extern unsigned char DAT_142c71ca8[];
extern unsigned char DAT_142c71cf8[];

uint64_t FUN_1402f5870(uint64_t arg1, uint64_t arg2)
{
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = arg2;
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c71ca8);
    FUN_140151bd0(0x90, arg1);
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c71cf8);
    return arg1;
}
}   // namespace f4m_1402f5870

// @f4 0x1402f58d0
namespace f4m_1402f58d0 {
struct MemoryManager;

struct HeapArray
{
    void* storage;
    uint32_t capacity;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

inline void FreeStorage(void* storage)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, storage, false);
}

void FUN_1402f58d0(HeapArray* array)
{
    FreeStorage(array->storage);
    array->storage = 0;
    array->capacity = 0;
}
}   // namespace f4m_1402f58d0

// @f4 0x1402f5930
namespace f4m_1402f5930 {
struct Object
{
    void* link;
    uint32_t unknown008;
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];

void FUN_141b0f450(unsigned char* manager, int* counter);
void FUN_141b0f2e0(unsigned char* manager, void* link, void* context);

void FUN_1402f5930(Object* object)
{
    void* link = object->link;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(DAT_1438cc980, link, NULL);
    object->link = NULL;
    object->unknown008 = 0;
}
}   // namespace f4m_1402f5930

// @f4 0x1402f5a10
namespace f4m_1402f5a10 {
struct Entry
{
    void* key;
    void* value;
    Entry* next;
};

struct TableSize
{
    uint32_t capacity;
    uint32_t freeCount;
};

struct ScatterTable
{
    uint32_t allocatorFlags;
    TableSize size;
    uint32_t nextFree;
    Entry* chainEnd;
    void* allocator;
    Entry* entries;
};

struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_1402f6f00(void** key, void** value);
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* allocation, bool aligned);

inline void FreeEntries(Entry* entries)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, entries, false);
}

void FUN_1402f5a10(ScatterTable* table)
{
    Entry* entry = table->entries;
    const uint64_t emptySize = 0;
    if (entry)
    {
        uint32_t remaining = table->size.capacity;
        while (remaining)
        {
            --remaining;
            if (entry->next)
            {
                FUN_1402f6f00(&entry->key, &entry->value);
                entry->next = 0;
            }
            ++entry;
        }
        FreeEntries(table->entries);
        memcpy(&table->size, &emptySize, sizeof(table->size));
        table->entries = 0;
        table->nextFree = 0;
    }
    else
    {
        memcpy(&table->size, &emptySize, sizeof(table->size));
        table->nextFree = 0;
    }
}
}   // namespace f4m_1402f5a10

// @f4 0x1402f5ad0
namespace f4m_1402f5ad0 {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void FUN_1402f6f10(Entry* entry, void** owner);
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(void* heap, uint32_t* flags);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void FUN_1402f5ad0(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                FUN_1402f6f10(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace f4m_1402f5ad0

// @f4 0x1402f5c00
namespace f4m_1402f5c00 {
// Vtable of ConcreteFormFactory<BGSMod::Attachment::Mod, 144>.
extern "C" const unsigned char DAT_142c71ca8[];

// IFormFactory::UnregisterFormFactory  // src: PDB 1.10.155
extern "C" void FUN_140151c30(unsigned char formID);

// IFormFactory::~IFormFactory  // src: PDB 1.10.155
extern "C" void FUN_140151af0(void* factory);

// ConcreteFormFactory<BGSMod::Attachment::Mod, 144>::~ConcreteFormFactory
// src: PDB 1.10.155
extern "C" void ConcreteFormFactory_BGSMod_Attachment_Mod_144_dtor(void* factory)
{
	*(const unsigned char**)factory = DAT_142c71ca8;
	FUN_140151c30(0x90);
	FUN_140151af0(factory);
}
}   // namespace f4m_1402f5c00

// @f4 0x1402f5c30
namespace f4m_1402f5c30 {
uint64_t FUN_140151c30(uint8_t);
uint64_t FUN_140151af0(uint64_t);

extern unsigned char DAT_142c71ca8[];

uint64_t FUN_1402f5c30(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c71ca8);
    FUN_140151c30(0x90);
    return FUN_140151af0(arg1);
}
}   // namespace f4m_1402f5c30

// @f4 0x1402f5ca4
namespace f4m_1402f5ca4 {
namespace BGSMod {
namespace Attachment {

struct ModPrimaryBase_1402f5ca4 {
    virtual ~ModPrimaryBase_1402f5ca4();
    char pad[0x18];
};

struct ModSecondaryBase_1402f5ca4 {
    virtual ~ModSecondaryBase_1402f5ca4();
};

class Mod : public ModPrimaryBase_1402f5ca4, public ModSecondaryBase_1402f5ca4 {
public:
    // src: RTTI 0x1402f5ca4
    virtual ~Mod();
};

} // namespace Attachment
} // namespace BGSMod

template <class T>
void InstantiateVtable_1402f5ca4() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_1402f5ca4<BGSMod::Attachment::Mod>();
}   // namespace f4m_1402f5ca4

// @f4 0x1402f5cb0
namespace f4m_1402f5cb0 {
namespace BGSMod {
namespace Attachment {

struct ModPrimaryBase_1402f5cb0 {
    virtual ~ModPrimaryBase_1402f5cb0();
    char pad[0x28];
};

struct ModSecondaryBase_1402f5cb0 {
    virtual ~ModSecondaryBase_1402f5cb0();
};

class Mod : public ModPrimaryBase_1402f5cb0, public ModSecondaryBase_1402f5cb0 {
public:
    // src: RTTI 0x1402f5cb0
    virtual ~Mod();
};

} // namespace Attachment
} // namespace BGSMod

template <class T>
void InstantiateVtable_1402f5cb0() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_1402f5cb0<BGSMod::Attachment::Mod>();
}   // namespace f4m_1402f5cb0

// @f4 0x1402f5cbc
namespace f4m_1402f5cbc {
namespace BGSMod {
namespace Attachment {

struct ModPrimaryBase_1402f5cbc {
    virtual ~ModPrimaryBase_1402f5cbc();
    char pad[0x40];
};

struct ModSecondaryBase_1402f5cbc {
    virtual ~ModSecondaryBase_1402f5cbc();
};

class Mod : public ModPrimaryBase_1402f5cbc, public ModSecondaryBase_1402f5cbc {
public:
    // src: RTTI 0x1402f5cbc
    virtual ~Mod();
};

} // namespace Attachment
} // namespace BGSMod

template <class T>
void InstantiateVtable_1402f5cbc() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_1402f5cbc<BGSMod::Attachment::Mod>();
}   // namespace f4m_1402f5cbc

// @f4 0x1402f5cd0
namespace f4m_1402f5cd0 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;

extern void FUN_141b0f450(void*, void*);
extern void FUN_141b0f2e0(void*, void*, void*);

// Stand-in (Q5 flagged until include/ has the class).
class Cls1402f5cd0 {
public:
    void* f00;              // +0x00
    uint32_t f08;           // +0x08

    Cls1402f5cd0* FUN_1402f5cd0(int flags);
};

Cls1402f5cd0* Cls1402f5cd0::FUN_1402f5cd0(int flags)
{
    void* obj = f00;
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(&DAT_1438cc980, obj, 0);
    f00 = 0;
    f08 = 0;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, this, 0);
    }
    return this;
}
}   // namespace f4m_1402f5cd0

// @f4 0x1402f5d70
namespace f4m_1402f5d70 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(char* object, uint32_t* state);
    // MemoryManager::Deallocate  // src: modding community (Buffout 4 PDB)
    void FUN_141b0f2e0(void* block, bool aligned);
};

extern MemoryManager g_1438cc980;  // the MemoryManager singleton
extern uint32_t g_1438cce00;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (g_1438cce00 != 2) {
        MemoryManager::FUN_141b0f450(reinterpret_cast<char*>(&g_1438cc980), &g_1438cce00);
    }
    return g_1438cc980;
}

// BSTScatterTableEntry<BGSMod::Attachment::Mod*, BGSTypedKeywordValueArray<5>*>: one slot of the hash table.
struct BGSMod_Attachment_ModBGSTypedKeywordValueArray5Entry {
    void* key;
    void* value;
    BGSMod_Attachment_ModBGSTypedKeywordValueArray5Entry* next;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    BGSMod_Attachment_ModBGSTypedKeywordValueArray5Entry* FUN_1402f5d70(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
BGSMod_Attachment_ModBGSTypedKeywordValueArray5Entry* BGSMod_Attachment_ModBGSTypedKeywordValueArray5Entry::FUN_1402f5d70(uint32_t flags)
{
    next = nullptr;
    if (flags & 1) {
        GetMemoryManager().FUN_141b0f2e0(this, false);
    }
    return this;
}
}   // namespace f4m_1402f5d70

// @f4 0x1402f5dc0
namespace f4m_1402f5dc0 {
struct MemoryManager;
class AttachmentMod;
class TESObjectMISC;

struct AttachmentModEntry
{
    AttachmentMod* key;
    TESObjectMISC* value;
    AttachmentModEntry* next;

    AttachmentModEntry* FUN_1402f5dc0(uint32_t deletionFlags);
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

AttachmentModEntry* AttachmentModEntry::FUN_1402f5dc0(uint32_t deletionFlags)
{
    next = nullptr;
    const uint32_t freeStorage = 1;
    if (deletionFlags & freeStorage)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1402f5dc0

// @f4 0x1402f5e10
namespace f4m_1402f5e10 {
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_141b0f450(void* pool, int* initState);
void FUN_141b0f2e0(void* pool, void* block, int flags);

// The form factory for BGSMod::Attachment::Mod (form type 0x90).
struct BGSModAttachmentModFormFactory {
    const void* vtable;
};

extern const void* const DAT_142c71ca8; // ConcreteFormFactory<BGSMod::Attachment::Mod, 144> vtable
void FUN_140151c30(uint8_t formType);
void FUN_140151af0(BGSModAttachmentModFormFactory* factory);

// src: RTTI ConcreteFormFactory<BGSMod::Attachment::Mod,144> (scalar deleting destructor)
BGSModAttachmentModFormFactory* BGSModAttachmentModFormFactory_DeletingDestructor(BGSModAttachmentModFormFactory* factory, unsigned int flags)
{
    factory->vtable = &DAT_142c71ca8;
    FUN_140151c30(0x90);
    FUN_140151af0(factory);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, factory, 0);
    }
    return factory;
}
}   // namespace f4m_1402f5e10

// @f4 0x1402f5e80
namespace f4m_1402f5e80 {
// Forward declarations for callees
extern void FUN_140151c30(unsigned char formType);  // IFormFactory::UnregisterFormFactory
extern void FUN_140151af0(void *thisPtr);  // IFormFactory::~IFormFactory

extern void FUN_141b0f450(void *cbuffer, void *initFence);  // MemoryManager::UpdateInitState
extern void FUN_141b0f2e0(void *cbuffer, void *ptr, int zero);  // MemoryManager::Deallocate

extern void *DAT_142c71ca8;  // ConcreteFormFactory vtable
extern void *DAT_1438cc980;  // MemoryManager cbuffer
extern unsigned int DAT_1438cce00;  // MemoryManager initFence

// Scalar deleting destructor for ConcreteObjectFormFactory<BGSMod::Attachment::Mod,144,110,1>
// src: PDB 1.10.155
void *FUN_1402f5e80(void *thisPtr, int shouldDeallocate)
{
    *reinterpret_cast<void **>(thisPtr) = &DAT_142c71ca8;

    // Unregister the form factory
    FUN_140151c30(0x90);

    // Call base destructor
    FUN_140151af0(thisPtr);

    if (shouldDeallocate & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, thisPtr, 0);
    }

    return thisPtr;
}
}   // namespace f4m_1402f5e80

// @f4 0x1402f5ef0
namespace f4m_1402f5ef0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_1402f1a10(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_1402f5ef0(void* object, uint32_t flags)
{
    FUN_1402f1a10(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1402f5ef0

// @f4 0x1402f5f50
namespace f4m_1402f5f50 {
struct ScrapArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// Appends a pointer-sized element to a scrap-allocated array and returns its index.
uint32_t FUN_1402f5f50(ScrapArray* array, void** element)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        void** slot = &static_cast<void**>(array->allocator.data)[index];
        if (slot) {
            *slot = *element;
        }
    }
    return index;
}
}   // namespace f4m_1402f5f50
