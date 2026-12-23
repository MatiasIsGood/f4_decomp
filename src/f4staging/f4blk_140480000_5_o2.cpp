// src/f4staging/f4blk_140480000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <string.h>

// @f4 0x140485000
namespace f4m_140485000 {
// src: PC_PDB_2019 0x140485000
// TESLeveledList::ForEachNonListFormRecursive<lambda>: walks a leveled list's base entries, descending into nested
// leveled lists, and runs the functor on every other form until it asks to stop. This instantiation's functor
// (from TESObjectREFR_ExtraData.cpp) checks that each form is a bound object of a given projectile source category.

namespace BSContainer {
    // src: PC_PDB_2019 (BSContainer::ForEachResult)
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

// src: PC_PDB_2019 (TESForm)
class TESForm
{
public:
    virtual void VirtualSlot00();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual bool IsBoundObject() const;     // 2e (reasoned: guards the bound-object query below)
};

int GetProjectileSourceCategory(const TESForm* apForm);

// src: PC_PDB_2019 (LEVELED_OBJECT)
struct LEVELED_OBJECT
{
    TESForm* pForm;             // 00
    void* pItemExtra;           // 08
    unsigned short usCount;     // 10
    unsigned short usLevel;     // 12
    signed char cChanceNone;    // 14
};

// src: PC_PDB_2019 (BaseFormComponent)
class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
};

// src: PC_PDB_2019 (TESLeveledList)
class TESLeveledList : public BaseFormComponent
{
public:
    static TESLeveledList* GetFormAsLeveledList(TESForm* apForm);

    template <class Func>
    BSContainer::ForEachResult ForEachNonListFormRecursive(const Func& arFunc) const;

    void* pChanceGlobal;                // 08
    void* pKeywordChanceA;              // 10
    LEVELED_OBJECT* pLeveledListA;      // 18
    LEVELED_OBJECT** pScriptAddedListA; // 20
    unsigned char ucScriptListCount;    // 28
    unsigned char ucBaseListCount;      // 29
};

template <class Func>
BSContainer::ForEachResult TESLeveledList::ForEachNonListFormRecursive(const Func& arFunc) const
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (unsigned int i = 0; i < ucBaseListCount && eResult == BSContainer::kContinue; ++i)
    {
        if (pLeveledListA[i].pForm)
        {
            TESLeveledList* pList = GetFormAsLeveledList(pLeveledListA[i].pForm);
            if (pList)
                eResult = pList->ForEachNonListFormRecursive(arFunc);
            else
                eResult = arFunc(pLeveledListA[i].pForm);
        }
    }
    return eResult;
}

// The lambda of the original: every form must be a bound object of the wanted projectile source category.
struct MatchesProjectileSourceCategory
{
    BSContainer::ForEachResult operator()(TESForm* apForm) const
    {
        if (apForm->IsBoundObject())
            rbMatches = GetProjectileSourceCategory(apForm) == riCategory;
        else
            rbMatches = false;
        return rbMatches ? BSContainer::kContinue : BSContainer::kStop;
    }

    bool& rbMatches;
    const int& riCategory;
};

template BSContainer::ForEachResult TESLeveledList::ForEachNonListFormRecursive<MatchesProjectileSourceCategory>(const MatchesProjectileSourceCategory&) const;
}   // namespace f4m_140485000

// @f4 0x140485130
namespace f4m_140485130 {
struct Node
{
    uint64_t key;
    uint8_t value;
    uint8_t unknown009[7];
    Node* next;
};

struct BucketTable
{
    uint8_t unknown000[4];
    uint32_t count;
    uint8_t unknown008[8];
    Node* endMarker;
};

bool FUN_140485130(BucketTable* table, Node* buckets, uint32_t mask, uint64_t* key, uint8_t* valueOut)
{
    Node* found = NULL;
    if (buckets != NULL)
    {
        uint64_t index = (uint64_t)(table->count - 1) & mask;
        Node* node = &buckets[index];
        if (node != NULL && node->next != NULL)
        {
            uint64_t searchKey = *key;
            do
            {
                if (node->key == searchKey)
                {
                    found = node;
                    break;
                }
                node = node->next;
            }
            while (node != NULL && node != table->endMarker);
        }
    }
    bool result = (found != NULL);
    if (result)
        *valueOut = found->value;
    return result;
}
}   // namespace f4m_140485130

// @f4 0x140485260
namespace f4m_140485260 {
struct SubMap_140485260 {
    uint64_t unk00[3];
    uint64_t lock;
};

extern "C" uint8_t DAT_1438cc980;
extern "C" uint32_t DAT_1438cce00;
extern "C" void FUN_141b0f450(void* mgr, uint32_t* state);
extern "C" void* FUN_141b0efd0(void* mgr, size_t size, uint32_t align, bool zero);
extern "C" void FUN_141b0f2e0(void* mgr, void* ptr, bool zero);
extern "C" SubMap_140485260* FUN_1401cdab0(void* ptr, uint32_t arg);
extern "C" void FUN_1401cdb60(SubMap_140485260* sub);
extern "C" void FUN_141b109b0(void* lock);
extern "C" void FUN_141b10c00(void* lock);
extern "C" void FUN_1404851a0(SubMap_140485260* sub, void* a2, void* a3);
extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;

static inline void* GetMemMgr_140485260() {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

struct AutoWriteLock_140485260 {
    void* lock;
    AutoWriteLock_140485260(void* l) : lock(l) {
        FUN_141b109b0(l);
    }
    ~AutoWriteLock_140485260() {
        if (lock) {
            FUN_141b10c00(lock);
        }
    }
};

struct AutoTag_140485260 {
    uint32_t prev;
    AutoTag_140485260(uint32_t v) {
        prev = DAT_146a8c9c0;
        DAT_146a8c9c0 = v;
    }
    ~AutoTag_140485260() {
        DAT_146a8c9c0 = prev;
    }
};

struct Handler_140485260 {
    uint64_t unk00[4];
    SubMap_140485260* subMap;

    void Dispatch(void* a2, void* a3);
};

// Lazily initializes the sub-map under a TLS memory tag and dispatches to it.
// src: reasoned name
void Handler_140485260::Dispatch(void* a2, void* a3) {
    AutoTag_140485260 tag(0x3c);
    if (!subMap) {
        void* mem = FUN_141b0efd0(GetMemMgr_140485260(), sizeof(SubMap_140485260), 0, false);
        SubMap_140485260* created = mem ? FUN_1401cdab0(mem, 1) : NULL;
        if (_InterlockedCompareExchange64(reinterpret_cast<long long*>(&subMap), reinterpret_cast<long long>(created), 0) != 0 && created) {
            {
                AutoWriteLock_140485260 guard(&created->lock);
            }
            FUN_1401cdb60(created);
            FUN_141b0f2e0(GetMemMgr_140485260(), created, false);
        }
    }
    FUN_1404851a0(subMap, a2, a3);
}
}   // namespace f4m_140485260

// @f4 0x1404853a0
namespace f4m_1404853a0 {
struct ScatterEntry
{
    uint32_t key;    // 00
    uint32_t value;  // 04
    ScatterEntry* next;  // 08
};

struct ScatterTable
{
    uint32_t unk00;          // 00
    uint32_t capacity;       // 04
    uint32_t freeCount;      // 08
    uint32_t freeOffset;     // 0C
    uint64_t unk10;          // 10
    void* allocator;         // 18
    ScatterEntry* entries;   // 20
};

typedef void (*ScatterEntryFunc)(ScatterEntry* entry, uint32_t* value);

void FUN_141b14580(void* allocator, void* memory);

void FUN_1404853a0(ScatterTable* table, ScatterEntryFunc func, bool release)
{
    ScatterEntry* entry = table->entries;
    if (entry) {
        uint32_t count = table->capacity;
        while (count--) {
            if (entry->next) {
                func(entry, &entry->value);
                entry->next = 0;
            }
            ++entry;
        }
        if (release) {
            FUN_141b14580(table->allocator, table->entries);
            table->capacity = 0;
            table->entries = 0;
        }
    } else {
        table->capacity = 0;
    }
    table->freeCount = table->capacity;
    table->freeOffset = table->capacity;
}
}   // namespace f4m_1404853a0

// @f4 0x140485440
namespace f4m_140485440 {
extern "C" void FUN_141b14580(void* alloc, void* ptr);
struct Entry {
    uint64_t key;
    uint64_t val;
    Entry* next;
};
struct Map {
    uint32_t u0;
    uint32_t cap;
    uint32_t freeCount;
    uint32_t cursor;
    uint64_t u10;
    void* alloc;
    Entry* entries;
};
typedef void (*DestroyFn)(void*, void*);
void FUN_140485440(Map* m, DestroyFn fn, bool freeMem) {
    Entry* e = m->entries;
    if (e) {
        uint32_t n = m->cap;
        while (n) {
            --n;
            if (e->next) {
                fn(&e->key, &e->val);
                e->next = 0;
            }
            ++e;
        }
        if (freeMem) {
            FUN_141b14580(m->alloc, m->entries);
            m->cap = 0;
            m->entries = 0;
        }
    } else {
        m->cap = 0;
    }
    m->freeCount = m->cap;
    m->cursor = m->cap;
}
}   // namespace f4m_140485440

// @f4 0x1404854e0
namespace f4m_1404854e0 {
struct ScatterEntry_1404854e0 {
    uint32_t key;
    uint8_t value;
    ScatterEntry_1404854e0* next;

    void Set(const uint32_t& newKey, const uint8_t& newValue, ScatterEntry_1404854e0* nextEntry) {
        key = newKey;
        value = newValue;
        next = nextEntry;
    }
};

struct ScatterTable_1404854e0;
extern ScatterEntry_1404854e0* FUN_1404867c0(ScatterTable_1404854e0* table, ScatterEntry_1404854e0* entries);
extern void FUN_141b107a0(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable_1404854e0 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_1404854e0* sentinel;

    // src: reasoned name (insert key-value entry into scatter table without growing)
    bool InsertEntry(ScatterEntry_1404854e0* entries, uint32_t hash, const uint32_t* key, const uint8_t* value);
};

bool ScatterTable_1404854e0::InsertEntry(ScatterEntry_1404854e0* entries, uint32_t hash, const uint32_t* key, const uint8_t* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_1404854e0* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            entry->Set(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_1404854e0* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry_1404854e0* freeEntry = FUN_1404867c0(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b107a0(&existingHash, entry->key, 0);
                    ScatterEntry_1404854e0* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        freeEntry->Set(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_1404854e0), entry, sizeof(ScatterEntry_1404854e0));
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
}   // namespace f4m_1404854e0

// @f4 0x140485650
namespace f4m_140485650 {
struct HashEntry
{
    uint64_t key;
    uint8_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* FUN_140486810(HashTable* table, HashEntry* entries);
extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

inline void Fill(HashEntry* entry, HashEntry* next, const uint64_t* key, const uint8_t* value)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint64_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool FUN_140485650(HashTable* table, HashEntry* entries, uint32_t hash, const uint64_t* key, const uint8_t* value)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            Fill(bucket, table->chainEnd, key, value);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, key);
            if (found) {
                found->value = *value;
                inserted = true;
            } else {
                HashEntry* freeEntry = FUN_140486810(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    FUN_141b10830(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Fill(freeEntry, bucket->next, key, value);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Fill(bucket, table->chainEnd, key, value);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace f4m_140485650

// @f4 0x1404857c0
namespace f4m_1404857c0 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void FUN_141b107a0(Key* key, uint32_t id, uint32_t flag);
bool FUN_1404854e0(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void FUN_140486ab0(Object* object);

// Retries an operation until it succeeds.
void FUN_1404857c0(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    FUN_141b107a0(&key, *id, 0);
    uint32_t value = key.value;
    while (!FUN_1404854e0(object, object->field_20, value, id, arg, extra))
        FUN_140486ab0(object);
}
}   // namespace f4m_1404857c0

// @f4 0x140485850
namespace f4m_140485850 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void FUN_140486b80(ScatterTable* table);
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t mode);
bool FUN_140485650(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void FUN_140485850(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_140485650(table, table->entries, keyHash, key, value, extra)) {
        FUN_140486b80(table);
    }
}
}   // namespace f4m_140485850

// @f4 0x1404858e0
namespace f4m_1404858e0 {
struct PhysicsBody;
struct NiNode;

struct CollisionObject
{
    typedef PhysicsBody* (*GetBodyMethod)(CollisionObject* object);

    bool HasBody()
    {
        return reinterpret_cast<GetBodyMethod>(methods[25])(this) != 0;
    }

    const void* const* methods;
    uint32_t referenceCount;
    void* sceneObject;
    uint16_t flags;
};

bool FUN_141d80cd0(CollisionObject* object);

struct Vector3
{
    float x, y, z;
};

struct MatrixRow
{
    Vector3 axis;
    float padding;
};

struct Transform
{
    MatrixRow right;
    MatrixRow forward;
    MatrixRow up;
    Vector3 translation;
    float scale;
};

struct Bound
{
    Vector3 center;
    float radius;
};

class NiAVObject
{
public:
    virtual ~NiAVObject();
    virtual void DeleteThis();
    virtual const void* GetRTTI() const;
    virtual void* AsGeometry();
    virtual NiNode* AsNode();

    uint32_t referenceCount;
    const char* name;
    void* controller;
    void* extraData;
    NiNode* parent;
    Transform local;
    Transform world;
    Transform previousWorld;
    Bound worldBound;
    CollisionObject* collision;
    void* properties;
    uint64_t flags;
    void* userData;
};

struct SceneChild
{
    NiAVObject* object;

    NiAVObject* Get() const { return object; }
};

struct ChildArray
{
    void* allocator;
    SceneChild* entries;
    uint16_t capacity;
    uint16_t endIndex;

    const SceneChild& GetAt(unsigned int index) const { return entries[index]; }
};

struct NiNode : NiAVObject
{
    ChildArray children;
};

int FUN_1404858e0(NiAVObject* object, void* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (object)
    {
        CollisionObject* collision = object->collision;
        if (collision && collision->HasBody() && !FUN_141d80cd0(collision))
            collision->flags |= 8;

        NiNode* node = object->AsNode();
        if (node)
        {
            const unsigned int endIndex = node->children.endIndex;
            for (; index < endIndex && result != 1; ++index)
                result = FUN_1404858e0(node->children.GetAt(index).Get(), visitor);
        }
    }
    return result;
}
}   // namespace f4m_1404858e0

// @f4 0x1404859b0
namespace f4m_1404859b0 {
// addr: 0x1404859b0
// src: public symbol PC_PDB_2019 0x1404859b0
// BSVisit::TraverseScenegraphNPCollision, visitor body inlined

struct bhkNPCollisionObject_1404859b0 {
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v0a();
    virtual void v0b();
    virtual void v0c();
    virtual void v0d();
    virtual void v0e();
    virtual void v0f();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void* GetBody();
};

// collision object query, bhkNPCollisionObject::SetMotionType
extern bool FUN_141d80a50(bhkNPCollisionObject_1404859b0* apCollision);
extern void FUN_141d7ebe0(const bhkNPCollisionObject_1404859b0* apCollision, int aePreset);

struct NiNode_1404859b0;

struct NiAVObject_1404859b0 {
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual NiNode_1404859b0* IsNode();

    uint8_t pad08[0xf8];
    bhkNPCollisionObject_1404859b0* spCollisionObject;
};

struct NiNode_1404859b0 : NiAVObject_1404859b0 {
    uint8_t pad108[0x20];
    NiAVObject_1404859b0** children;
    uint16_t capacity;
    uint16_t childCount;
};

struct Visitor_1404859b0 {
    uint8_t dummy;
};

int FUN_1404859b0(NiAVObject_1404859b0* apAVObject, Visitor_1404859b0& visitor)
{
    uint32_t i = 0;
    int result = 0;
    if (apAVObject) {
        bhkNPCollisionObject_1404859b0* collision = apAVObject->spCollisionObject;
        if (collision && collision->GetBody() && !FUN_141d80a50(collision)) {
            FUN_141d7ebe0(collision, 2);
        }
        NiNode_1404859b0* node = apAVObject->IsNode();
        if (node) {
            uint32_t count = node->childCount;
            for (; i < count; ++i) {
                if (result == 1) {
                    break;
                }
                NiAVObject_1404859b0** children = node->children;
                NiAVObject_1404859b0* child = children[i];
                result = FUN_1404859b0(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace f4m_1404859b0

// @f4 0x140485a80
namespace f4m_140485a80 {
extern unsigned char DAT_1436eae74[];
extern unsigned char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

extern "C" void FUN_141b0f450(void* cbuffer, void* initFence);
extern "C" void* FUN_141b0e470(void* cbuffer);

struct ScatterEntry;

// BSTDefaultScrapScatterTable<uint, bool> // src: PDB 1.10.155
struct ScatterKernel
{
    char           gap0;
    unsigned int   uiSize;
    unsigned int   uiFree;
    unsigned int   uiLastFree;
    ScatterEntry*  pTerminator;
};

struct ScrapAllocator
{
    void* pThreadScrapHeap;
};

struct FUN_140485a80 : ScatterKernel, ScrapAllocator
{
    ScatterEntry* volatile pTable;

    FUN_140485a80();
};

// BSTDefaultScrapScatterTable<unsigned int,bool>::BSTDefaultScrapScatterTable<unsigned int,bool>  // src: PDB 1.10.155
FUN_140485a80::FUN_140485a80()
{
    pTerminator = (ScatterEntry*)DAT_1436eae74;
    uiSize = 0;
    uiFree = 0;
    uiLastFree = 0;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    pThreadScrapHeap = FUN_141b0e470(DAT_1438cc980);
    pTable = nullptr;
}
}   // namespace f4m_140485a80

// @f4 0x140485ae0
namespace f4m_140485ae0 {
extern const char DAT_1436eae70[];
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

Entry* FUN_140485ae0(Entry* entry)
{
    entry->field_10 = DAT_1436eae70;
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
}   // namespace f4m_140485ae0

// @f4 0x140485b40
namespace f4m_140485b40 {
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
extern uint8_t DAT_1436eae74;

void FUN_141b0f450(void*, int*);
uint64_t FUN_141b0e470(void*);

// Initializes the object and takes its database handle.
InitObject* FUN_140485b40(InitObject* self)
{
    self->vtable = &DAT_1436eae74;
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
}   // namespace f4m_140485b40

// @f4 0x140485ba0
namespace f4m_140485ba0 {
// The two handles the object takes from the database.
struct DatabaseHandles_140485ba0
{
    uint64_t handle;  // 0x00
    uint64_t unk08;   // 0x08
};

// The object under construction: a vtable word, counters and two handles.
struct InitObject_140485ba0
{
    uint32_t unk00;          // 0x00
    uint32_t unk04;          // 0x04
    uint32_t unk08;          // 0x08
    uint32_t unk0c;          // 0x0c
    uint32_t unk10;          // 0x10
    uint32_t unk14;          // 0x14
    void* vtable;            // 0x18
    DatabaseHandles_140485ba0 handles; // 0x20
};

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern uint8_t DAT_1436eae70;

void FUN_141b0f450(void*, int*);
uint64_t FUN_141b0e470(void*);

// Initializes the object and takes its database handle.
InitObject_140485ba0* FUN_140485ba0(InitObject_140485ba0* self)
{
    self->vtable = &DAT_1436eae70;
    self->unk0c = 0;
    self->unk10 = 0;
    self->unk14 = 0;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    DatabaseHandles_140485ba0 handles;
    handles.handle = FUN_141b0e470(&DAT_1438cc980);
    handles.unk08 = 0;
    self->handles = handles;
    return self;
}
}   // namespace f4m_140485ba0

// @f4 0x140485c00
namespace f4m_140485c00 {
extern const char DAT_1436eae74[];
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

Entry* FUN_140485c00(Entry* entry)
{
    entry->field_10 = DAT_1436eae74;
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
}   // namespace f4m_140485c00

// @f4 0x140485c60
namespace f4m_140485c60 {
extern const char DAT_1436eae70[];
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

Entry* FUN_140485c60(Entry* entry)
{
    entry->field_10 = DAT_1436eae70;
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
}   // namespace f4m_140485c60

// @f4 0x140485d40
namespace f4m_140485d40 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* FUN_141b0e470(void*);
void FUN_141b0f450(void*, void*);

void* FUN_140485d40(void* apArg1)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result = FUN_141b0e470(DAT_1438cc980);
    *reinterpret_cast<void**>(apArg1) = result;
    return apArg1;
}
}   // namespace f4m_140485d40

// @f4 0x140485d80
namespace f4m_140485d80 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* FUN_141b0e470(void*);
void FUN_141b0f450(void*, void*);

void* FUN_140485d80(void* apArg1)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result = FUN_141b0e470(DAT_1438cc980);
    *reinterpret_cast<void**>(apArg1) = result;
    return apArg1;
}
}   // namespace f4m_140485d80

// @f4 0x140485dc0
namespace f4m_140485dc0 {
// The two handles the object takes from the database.
struct DatabaseHandles_140485dc0
{
    uint64_t handle;  // 0x00
    uint64_t unk08;   // 0x08
};

// The object under construction: a vtable word, counters and two handles.
struct InitObject_140485dc0
{
    uint32_t unk00;          // 0x00
    uint32_t unk04;          // 0x04
    uint32_t unk08;          // 0x08
    uint32_t unk0c;          // 0x0c
    uint32_t unk10;          // 0x10
    uint32_t unk14;          // 0x14
    void* vtable;            // 0x18
    DatabaseHandles_140485dc0 handles; // 0x20
};

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern uint8_t DAT_1436eae74;

void FUN_141b0f450(void*, int*);
uint64_t FUN_141b0e470(void*);

// Initializes the object and takes its database handle.
InitObject_140485dc0* FUN_140485dc0(InitObject_140485dc0* self)
{
    self->vtable = &DAT_1436eae74;
    self->unk0c = 0;
    self->unk10 = 0;
    self->unk14 = 0;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    DatabaseHandles_140485dc0 handles;
    handles.handle = FUN_141b0e470(&DAT_1438cc980);
    handles.unk08 = 0;
    self->handles = handles;
    return self;
}
}   // namespace f4m_140485dc0

// @f4 0x140485e20
namespace f4m_140485e20 {
struct MemoryManager;
struct ScrapHeap;
struct ScatterEntry;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern const ScatterEntry DAT_1436eae70;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
ScrapHeap* FUN_141b0e470(MemoryManager* manager);

struct ScratchStorage
{
    ScrapHeap* heap;
    ScatterEntry* entries;

    explicit ScratchStorage(ScrapHeap* heap) : heap(heap), entries(0) {}
};

struct ScratchScatterTable
{
    uint32_t policyState[3];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    const ScatterEntry* chainEnd;
    ScratchStorage storage;

    ScratchScatterTable* FUN_140485e20();
};

ScratchScatterTable* ScratchScatterTable::FUN_140485e20()
{
    chainEnd = &DAT_1436eae70;
    capacity = 0;
    freeCount = 0;
    freeHint = 0;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    storage = ScratchStorage(FUN_141b0e470(&DAT_1438cc980));
    return this;
}
}   // namespace f4m_140485e20

// @f4 0x140485f80
namespace f4m_140485f80 {
class BSFixedString {
public:
  BSFixedString(const BSFixedString &source);
  const char *data;
};
// src: reasoned — constructs a tagged name/value record with a copied fixed
// string.
struct TaggedNameRecord {
  uint32_t tag;
  BSFixedString name;
  uint32_t value;
  TaggedNameRecord(const BSFixedString &source, uint32_t initialValue);
};
TaggedNameRecord::TaggedNameRecord(const BSFixedString &source,
                                   uint32_t initialValue)
    : tag(0), name(source), value(initialValue) {}
}   // namespace f4m_140485f80

// @f4 0x140485ff0
namespace f4m_140485ff0 {
struct HashEntry
{
	uint32_t key;
	uint32_t value;
	HashEntry* next;
};

struct HashTable
{
	uint32_t unk00;
	uint32_t capacity;
	uint32_t freeCount;
	uint32_t freeOffset;
	HashEntry* sentinel;
	void* allocator;
	HashEntry* entries;
};

void FUN_1404869b0(HashEntry* entry, uint32_t* value);
void FUN_141b14580(void* allocator, HashEntry* entries);

// Destroys every used entry, frees the entry block and resets the counts.
void FUN_140485ff0(HashTable* table)
{
	HashEntry* entry = table->entries;
	if (entry)
	{
		uint32_t remaining = table->capacity;
		while (remaining)
		{
			--remaining;
			if (entry->next)
			{
				FUN_1404869b0(entry, &entry->value);
				entry->next = NULL;
			}
			++entry;
		}
		FUN_141b14580(table->allocator, table->entries);
		table->capacity = 0;
		table->freeCount = 0;
		table->entries = NULL;
	}
	else
	{
		table->capacity = 0;
		table->freeCount = 0;
	}
	table->freeOffset = 0;
}
}   // namespace f4m_140485ff0
