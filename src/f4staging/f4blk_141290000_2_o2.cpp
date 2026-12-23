// src/f4staging/f4blk_141290000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <new>
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x141292060
namespace f4m_141292060 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

extern "C" void* DAT_1458cf070;
extern "C" void FUN_140109b50(void* db, void* handle);

struct ResourceEntry_141291b30 {
    uint8_t pad00[0x0c];
    volatile uint32_t stateFlags;
};

struct QueuedNode_141291b30 {
    ResourceEntry_141291b30* entry;
    uint64_t pad08;
    uint32_t nextIndex;
    uint32_t pad14;
};

struct QueuedResourceList_141291b30 {
    uint8_t pad00[0x78];
    uint32_t pendingCount;
    uint8_t pad7c[0x0c];
    uint32_t capacityAndFlags;
    uint32_t pad8c;
    union {
        QueuedNode_141291b30* heapData;
        uint8_t localStorage[0x20];
    };
    uint32_t headIndex;

    __forceinline QueuedNode_141291b30* Data() {
        return (capacityAndFlags & 0x80000000u) ? reinterpret_cast<QueuedNode_141291b30*>(localStorage) : heapData;
    }

    uint32_t DrainPending_141292060();
};

// Drains queued resource nodes and requests loading for entries in states 1 or 2.
// src: PC_PDB_2019 0x141292060
uint32_t QueuedResourceList_141291b30::DrainPending_141292060() {
    uint32_t* pCur = &headIndex;
    uint32_t idx = *pCur;
    while (idx != 0xffffffffu) {
        ResourceEntry_141291b30* entry = Data()[idx].entry;
        if (entry != nullptr) {
            uint32_t state = entry->stateFlags & 0x70000000u;
            if (state == 0x10000000u || state == 0x20000000u) {
                FUN_140109b50(DAT_1458cf070, &Data()[idx]);
            }
        }
        *pCur = Data()[idx].nextIndex;
        --pendingCount;
        idx = *pCur;
    }
    return pendingCount;
}
}   // namespace f4m_141292060

// @f4 0x1412921e0
namespace f4m_1412921e0 {
struct ResourceEntry_1412921e0 {
    uint32_t pad00[3];
    volatile uint32_t uiFlags;
};

struct HandleEntry_1412921e0 {
    ResourceEntry_1412921e0* pEntry;
    uint64_t unk08;
    uint32_t uiNext;
    uint32_t pad14;
};

struct SmallArray_1412921e0 {
    uint32_t uiFlags;
    uint32_t pad04;
    union {
        HandleEntry_1412921e0* pHeap;
        HandleEntry_1412921e0 Local[1];
    };
    uint32_t uiSize;
    uint32_t pad24;

    HandleEntry_1412921e0* Data() {
        return (uiFlags & 0x80000000u) ? Local : pHeap;
    }
};

struct RescheduleFunctor_1412921e0 {
    uint32_t uiPriority;
};

extern "C" {
extern uint8_t* DAT_1458cf070;
void FUN_14010ced0(void* apStreamer, ResourceEntry_1412921e0* apEntry, uint32_t auiPriority);
}

class BSQueuedResourceCollection_1412921e0 {
public:
    uint8_t pad00[0x78];
    uint32_t uiBusyCount;
    uint8_t pad7C[0x0C];
    SmallArray_1412921e0 HandlesA;
    uint32_t BusyList;

    uint32_t ProcessBusyHandles(const RescheduleFunctor_1412921e0& aFunctor);
};

// Processes busy resource handles, rescheduling active entries and unlinking completed ones.
// src: PC_PDB_2019 0x1412921e0
uint32_t BSQueuedResourceCollection_1412921e0::ProcessBusyHandles(const RescheduleFunctor_1412921e0& aFunctor) {
    uint32_t* pCur = &BusyList;
    uint32_t idx = *pCur;
    while (idx != 0xFFFFFFFFu) {
        ResourceEntry_1412921e0* pEntry = HandlesA.Data()[idx].pEntry;
        if (pEntry) {
            uint32_t state = pEntry->uiFlags & 0x70000000u;
            if (state == 0x10000000u || state == 0x20000000u) {
                ResourceEntry_1412921e0* pResched = HandlesA.Data()[idx].pEntry;
                if (pResched) {
                    FUN_14010ced0(DAT_1458cf070 + 0x200, pResched, aFunctor.uiPriority);
                }
                pCur = &HandlesA.Data()[idx].uiNext;
                idx = *pCur;
                continue;
            }
        }
        *pCur = HandlesA.Data()[idx].uiNext;
        --uiBusyCount;
        idx = *pCur;
    }
    return uiBusyCount;
}
}   // namespace f4m_1412921e0

// @f4 0x141292340
namespace f4m_141292340 {
struct ScatterEntry_141292340 {
    uint64_t key;
    ScatterEntry_141292340* next;

    ScatterEntry_141292340(const uint64_t& newKey, ScatterEntry_141292340* nextEntry)
        : key(newKey), next(nextEntry) {}
};

struct ScatterTable_141292340;
extern ScatterEntry_141292340* FUN_1412954c0(ScatterTable_141292340* table, ScatterEntry_141292340* entries);
extern void FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterTable_141292340 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_141292340* sentinel;

    // src: reasoned name (insert 8-byte key into scatter set without growing)
    bool InsertEntry(ScatterEntry_141292340* entries, uint32_t hash, const uint64_t* key);
};

bool ScatterTable_141292340::InsertEntry(ScatterEntry_141292340* entries, uint32_t hash, const uint64_t* key) {
    bool result = false;
    if (entries) {
        ScatterEntry_141292340* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_141292340(*key, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_141292340* cur = entry;
            do {
                if (cur->key == *key) {
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry_141292340* freeEntry = FUN_1412954c0(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b10830(&existingHash, entry->key, 0);
                    ScatterEntry_141292340* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_141292340(*key, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_141292340), entry, sizeof(ScatterEntry_141292340));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_141292340(*key, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_141292340

// @f4 0x141292470
namespace f4m_141292470 {
struct NiObj_141292470 {
    uint64_t unk00;
    volatile long refCount;
};

struct NiPtr_141292470 {
    NiObj_141292470* ptr;
    NiPtr_141292470(const NiPtr_141292470& other) : ptr(other.ptr) {
        NiObj_141292470* p = other.ptr;
        if (p) { _InterlockedIncrement(&p->refCount); }
        ptr = p;
    }
};

struct ScatterEntry_141292470 {
    NiPtr_141292470 key;
    uint64_t value;
    ScatterEntry_141292470* next;
    ScatterEntry_141292470(const NiPtr_141292470& newKey, const uint64_t& newValue, ScatterEntry_141292470* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable_141292470;
extern ScatterEntry_141292470* FUN_141295510(ScatterTable_141292470* table, ScatterEntry_141292470* entries);
extern void FUN_141b10830(uint32_t* outHash, NiObj_141292470* key, uint32_t seed);

struct ScatterTable_141292470 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_141292470* sentinel;
    bool SetAt(ScatterEntry_141292470* entries, uint32_t hash, const NiPtr_141292470* key, const uint64_t* value);
};

// src: PC_PDB_2019 0x141292470
bool ScatterTable_141292470::SetAt(ScatterEntry_141292470* entries, uint32_t hash, const NiPtr_141292470* key, const uint64_t* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_141292470* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_141292470(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_141292470* cur = entry;
            do {
                if (cur->key.ptr == key->ptr) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_141292470* freeEntry = FUN_141295510(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b10830(&existingHash, entry->key.ptr, 0);
                    ScatterEntry_141292470* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_141292470(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_141292470), entry, sizeof(ScatterEntry_141292470));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_141292470(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_141292470

// @f4 0x141292610
namespace f4m_141292610 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void FUN_141295950(ScatterTable* table);
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t mode);
bool FUN_141292340(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void FUN_141292610(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_141292340(table, table->entries, keyHash, key, value, extra)) {
        FUN_141295950(table);
    }
}
}   // namespace f4m_141292610

// @f4 0x1412926a0
namespace f4m_1412926a0 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void FUN_141295a60(ScatterTable* table);
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t mode);
bool FUN_141292470(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void FUN_1412926a0(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_141292470(table, table->entries, keyHash, key, value, extra)) {
        FUN_141295a60(table);
    }
}
}   // namespace f4m_1412926a0

// @f4 0x141292730
namespace f4m_141292730 {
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

int FUN_14128f020(TraversalVisitor* visitor, TraversalNode* node);

// Visit a node, then its children in order, stopping early on a result of 1; a result of 2 skips the node.
int FUN_141292730(TraversalNode* node, TraversalVisitor* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        result = FUN_14128f020(visitor, node);
        if (result == 2) {
            result = 0;
        } else {
            TraversalChildren* group = node->GetChildren();
            if (group) {
                unsigned int count = group->childCount;
                for (; index < count && result != 1; ++index) {
                    TraversalNode* child = static_cast<TraversalNode*>(group->children[index]);
                    result = FUN_141292730(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_141292730

// @f4 0x141292800
namespace f4m_141292800 {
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

int FUN_14128ec60(TraversalVisitor* visitor, TraversalNode* node);

// Visit a node, then its children in order, stopping early on a result of 1; a result of 2 skips the node.
int FUN_141292800(TraversalNode* node, TraversalVisitor* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        result = FUN_14128ec60(visitor, node);
        if (result == 2) {
            result = 0;
        } else {
            TraversalChildren* group = node->GetChildren();
            if (group) {
                unsigned int count = group->childCount;
                for (; index < count && result != 1; ++index) {
                    TraversalNode* child = static_cast<TraversalNode*>(group->children[index]);
                    result = FUN_141292800(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_141292800

// @f4 0x1412928d0
namespace f4m_1412928d0 {
struct Node_1412928d0;
struct Leaf_1412928d0;

// A scene object: either a leaf the visitor handles, or a node whose children are visited in turn.
class Object_1412928d0 {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual Node_1412928d0* AsNode();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual Leaf_1412928d0* AsLeaf();
};

struct Node_1412928d0 {
    uint8_t unk00[0x128];
    Object_1412928d0** children;    // 0x128
    uint16_t capacity;              // 0x130
    uint16_t count;                 // 0x132
};

// Visits one leaf; 1 stops the walk.
int FUN_14128f200(void* visitor, Leaf_1412928d0* leaf);

// Walks the object and its children depth first, handing every leaf to the visitor until it answers 1.
int FUN_1412928d0(Object_1412928d0* object, void* visitor)
{
    int result = 0;
    if (object) {
        if (Leaf_1412928d0* leaf = object->AsLeaf()) {
            result = FUN_14128f200(visitor, leaf);
        } else if (Node_1412928d0* node = object->AsNode()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                Object_1412928d0* child = node->children[i];
                result = FUN_1412928d0(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace f4m_1412928d0

// @f4 0x1412929c0
namespace f4m_1412929c0 {
struct Membera8
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x58];
	void** pVtable60;
	char pad68[0x20];
	unsigned int u88;
	char pad8c[0x1c];
	Membera8 ka8;
	unsigned int ub0;
};
void FUN_141ca8880(Object* apThis);
extern void* DAT_142d88fc8[];
extern void* DAT_142d89080[];
void FUN_141b10d00(void* apThis);

Object* FUN_1412929c0(Object* apThis)
{
	FUN_141ca8880(apThis);
	apThis->pVtable = DAT_142d88fc8;
	apThis->pVtable60 = DAT_142d89080;
	apThis->u88 = 0x80000000;
	FUN_141b10d00(&apThis->ka8);
	apThis->ub0 = 0xffffffff;
	return apThis;
}
}   // namespace f4m_1412929c0

// @f4 0x141292a10
namespace f4m_141292a10 {
// The texture collection's virtual table and the table stored in its 0x60 slot.
extern const void* const DAT_142d88e08[];
extern const void* const DAT_142d88ec0[];

struct TextureEntryDatabase
{
    uint64_t unk00;
};

struct BSQueuedResourceCollection
{
    const void* const* vtable; // 0x00
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    const void* const* unk60;  // 0x60
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint32_t unk88;            // 0x88
    uint32_t unk8C;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    TextureEntryDatabase unkA8; // 0xA8
    uint32_t unkB0;            // 0xB0
};

void FUN_141ca8880(BSQueuedResourceCollection* object);
void FUN_141b10d00(TextureEntryDatabase* database);

void* FUN_141292a10(BSQueuedResourceCollection* object)
{
    FUN_141ca8880(object);

    object->vtable = DAT_142d88e08;
    object->unk60 = DAT_142d88ec0;
    object->unk88 = 0x80000000;
    FUN_141b10d00(&object->unkA8);
    object->unkB0 = 0xffffffff;

    return object;
}
}   // namespace f4m_141292a10

// @f4 0x141292a60
namespace f4m_141292a60 {
extern "C" {
void FUN_141b10fd0(void* self);
void FUN_141b10d00(void* self);
}

// FUN_141292a60: construct the array allocator and base, then return it.
void* FUN_141292a60(void* array)
{
    FUN_141b10fd0(array);
    FUN_141b10d00((char*)array + 0x10);
    return array;
}
}   // namespace f4m_141292a60

// @f4 0x141292a80
namespace f4m_141292a80 {
void FUN_141b10d00(void*);

void* FUN_141292a80(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    FUN_141b10d00(reinterpret_cast<uint8_t*>(apArg1) + 0x20);
    return apArg1;
}
}   // namespace f4m_141292a80

// @f4 0x141292ab0
namespace f4m_141292ab0 {
void FUN_141b10d00(void*);

void* FUN_141292ab0(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    FUN_141b10d00(reinterpret_cast<uint8_t*>(apArg1) + 0x20);
    return apArg1;
}
}   // namespace f4m_141292ab0

// @f4 0x141292ae0
namespace f4m_141292ae0 {
extern void FUN_141b10d00(BSTArrayBase*);
extern void FUN_141b10fd0(BSTArrayHeapAllocator*);
extern bool FUN_141b10d50(BSTArrayBase*, BSTArrayBase::IAllocatorFunctor*, uint32_t, uint32_t);

// src: REASONED initializes the array and reserves storage with the allocator identified by RTTI.
uint8_t* InitializeHeapArrayForA0ByteEntries(uint8_t* fields, uint32_t count) {
    BSTArrayHeapAllocator* heap = reinterpret_cast<BSTArrayHeapAllocator*>(fields);
    FUN_141b10fd0(heap);
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    FUN_141b10d00(entries);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> callback(heap);
    FUN_141b10d50(entries, &callback, count, 0xa0);
    return fields;
}
}   // namespace f4m_141292ae0

// @f4 0x141292ba0
namespace f4m_141292ba0 {
extern const char DAT_143808004[];
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void FUN_141b0f450(char* storage, int* flag);
uint64_t FUN_141b0e470(char* storage);

struct Handle {
    uint64_t value;
    uint64_t extra;
};

struct Entry {
    int field_00;
    uint32_t field_04;
    uint32_t field_08;
    uint32_t field_0c;
    const void* field_10;
    Handle handle;
};

Entry* FUN_141292ba0(Entry* entry)
{
    entry->field_10 = DAT_143808004;
    entry->field_04 = 0;
    entry->field_08 = 0;
    entry->field_0c = 0;
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    Handle handle = {FUN_141b0e470(DAT_1438cc980), 0};
    entry->handle = handle;
    return entry;
}
}   // namespace f4m_141292ba0

// @f4 0x141292c00
namespace f4m_141292c00 {
// src: RTTI (the referenced global sits beside the Inventory3DManager type descriptor)
extern void* DAT_143808004;
extern int DAT_1438cce00;
extern void* DAT_1438cc980;

void FUN_141b0f450(void* init, int* state);
void* FUN_141b0e470(void* global);

// The trailing pair of words written by the constructor.
struct Tail {
    void* perThread;
    uint64_t unk08;
};

struct InventoryState {
    uint64_t unk00;
    uint32_t unk04;
    uint32_t fieldC;
    uint32_t field10;
    uint32_t field14;
    void* field18;
    Tail tail;
};

InventoryState* FUN_141292c00(InventoryState* self)
{
    uint64_t zero = 0;
    self->field18 = &DAT_143808004;
    self->fieldC = 0;
    self->field10 = 0;
    self->field14 = 0;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    Tail t = { FUN_141b0e470(&DAT_1438cc980), zero };
    self->tail = t;
    return self;
}
}   // namespace f4m_141292c00

// @f4 0x141292cb0
namespace f4m_141292cb0 {
extern const char DAT_143808004[];
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void FUN_141b0f450(char* storage, int* flag);
uint64_t FUN_141b0e470(char* storage);

struct Handle {
    uint64_t value;
    uint64_t extra;
};

struct Entry {
    int field_00;
    uint32_t field_04;
    uint32_t field_08;
    uint32_t field_0c;
    const void* field_10;
    Handle handle;
};

Entry* FUN_141292cb0(Entry* entry)
{
    entry->field_10 = DAT_143808004;
    entry->field_04 = 0;
    entry->field_08 = 0;
    entry->field_0c = 0;
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    Handle handle = {FUN_141b0e470(DAT_1438cc980), 0};
    entry->handle = handle;
    return entry;
}
}   // namespace f4m_141292cb0

// @f4 0x141292dd0
namespace f4m_141292dd0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* FUN_141b0e470(void*);
void FUN_141b0f450(void*, void*);

void* FUN_141292dd0(void* apArg1)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result = FUN_141b0e470(DAT_1438cc980);
    *reinterpret_cast<void**>(apArg1) = result;
    return apArg1;
}
}   // namespace f4m_141292dd0

// @f4 0x141292e10
namespace f4m_141292e10 {
// The two handles the object takes from the database.
struct DatabaseHandles
{
    uint64_t handle;  // 0x00
    uint64_t unk08;   // 0x08
};

// The object under construction: a vtable word, counters and two handles.
struct InitObject
{
    uint32_t unk00;          // 0x00
    uint32_t unk04;          // 0x04
    uint32_t unk08;          // 0x08
    uint32_t unk0c;          // 0x0c
    uint32_t unk10;          // 0x10
    uint32_t unk14;          // 0x14
    void* vtable;            // 0x18
    DatabaseHandles handles; // 0x20
};

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern uint8_t DAT_143808004;

void FUN_141b0f450(void*, int*);
uint64_t FUN_141b0e470(void*);

// Initializes the object and takes its database handle.
InitObject* FUN_141292e10(InitObject* self)
{
    self->vtable = &DAT_143808004;
    self->unk0c = 0;
    self->unk10 = 0;
    self->unk14 = 0;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    DatabaseHandles handles;
    handles.handle = FUN_141b0e470(&DAT_1438cc980);
    handles.unk08 = 0;
    self->handles = handles;
    return self;
}
}   // namespace f4m_141292e10

// @f4 0x141292ec0
namespace f4m_141292ec0 {
void FUN_141b10d00(void*);

void* FUN_141292ec0(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    FUN_141b10d00(reinterpret_cast<uint8_t*>(apArg1) + 0x20);
    return apArg1;
}
}   // namespace f4m_141292ec0

// @f4 0x141292ef0
namespace f4m_141292ef0 {
void FUN_141b10d00(void*);

void* FUN_141292ef0(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    FUN_141b10d00(reinterpret_cast<uint8_t*>(apArg1) + 0x20);
    return apArg1;
}
}   // namespace f4m_141292ef0

// @f4 0x141292f20
namespace f4m_141292f20 {
extern "C" bool FUN_140153cc0(void* obj);
extern "C" void FUN_140d14a80(void* mgr, void* obj);
extern "C" void* DAT_1458d0788;

extern "C" void** FUN_141292f20(void** self, void* obj)
{
    *self = obj;
    if (obj != nullptr) {
        if (FUN_140153cc0(obj)) {
            if (*reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(obj) + 0x1A) == 0x30) {
                FUN_140d14a80(DAT_1458d0788, obj);
            }
        }
    }
    return self;
}
}   // namespace f4m_141292f20
