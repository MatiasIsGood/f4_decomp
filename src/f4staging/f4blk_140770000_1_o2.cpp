// src/f4staging/f4blk_140770000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <string.h>
#include <new>
#include <stdint.h>
#include <stddef.h>

// @f4 0x1407710b0
namespace f4m_1407710b0 {
struct Object;

struct Object
{
    uint8_t pad0[0x58];
    void* m58; // +0x58
    uint8_t pad60[0x8];
    void* m68; // +0x68
};

extern Object* DAT_145aa4288;
int FUN_1400fcf00(void*);
void* FUN_1403b1690(void*);
void* FUN_140771420(void*, void*);

bool FUN_1407710b0(void* arFunctor)
{
    if (DAT_145aa4288->m58 != 0)
    {
        void* result = FUN_1403b1690(DAT_145aa4288->m58);
        if (result == 0)
        {
            return true;
        }
        FUN_140771420(result, arFunctor);
        return true;
    }
    int result3 = FUN_1400fcf00(DAT_145aa4288);
    if (result3 != 0)
    {
        __int64 cur = 0;
        unsigned __int64 cur2 = (unsigned int)result3;
        do
        {
            if ((*(void**)((uint8_t*)DAT_145aa4288->m68 + cur)) != 0)
            {
                void* result4 = FUN_1403b1690((*(void**)((uint8_t*)DAT_145aa4288->m68 + cur)));
                if (result4 != 0)
                {
                    FUN_140771420(result4, arFunctor);
                }
            }
            cur = cur + 8;
            cur2 = cur2 - 1;
        } while ((cur2) != 0);
    }
    return true;
}
}   // namespace f4m_1407710b0

// @f4 0x140771150
namespace f4m_140771150 {
struct Object;

struct Object
{
    uint8_t pad0[0x58];
    void* m58; // +0x58
    uint8_t pad60[0x8];
    void* m68; // +0x68
};

extern Object* DAT_145aa4288;
int FUN_1400fcf00(void*);
void* FUN_1403b1690(void*);
void* FUN_140771570(void*, void*);

bool FUN_140771150(void* arFunctor)
{
    if (DAT_145aa4288->m58 != 0)
    {
        void* result = FUN_1403b1690(DAT_145aa4288->m58);
        if (result == 0)
        {
            return true;
        }
        FUN_140771570(result, arFunctor);
        return true;
    }
    int result3 = FUN_1400fcf00(DAT_145aa4288);
    if (result3 != 0)
    {
        __int64 cur = 0;
        unsigned __int64 cur2 = (unsigned int)result3;
        do
        {
            if ((*(void**)((uint8_t*)DAT_145aa4288->m68 + cur)) != 0)
            {
                void* result4 = FUN_1403b1690((*(void**)((uint8_t*)DAT_145aa4288->m68 + cur)));
                if (result4 != 0)
                {
                    FUN_140771570(result4, arFunctor);
                }
            }
            cur = cur + 8;
            cur2 = cur2 - 1;
        } while ((cur2) != 0);
    }
    return true;
}
}   // namespace f4m_140771150

// @f4 0x1407711f0
namespace f4m_1407711f0 {
struct Object;

struct Object
{
    uint8_t pad0[0x58];
    void* m58; // +0x58
    uint8_t pad60[0x8];
    void* m68; // +0x68
};

extern Object* DAT_145aa4288;
int FUN_1400fcf00(void*);
void* FUN_1403b1690(void*);
void* FUN_1407716c0(void*, void*);

bool FUN_1407711f0(void* arFunctor)
{
    if (DAT_145aa4288->m58 != 0)
    {
        void* result = FUN_1403b1690(DAT_145aa4288->m58);
        if (result == 0)
        {
            return true;
        }
        FUN_1407716c0(result, arFunctor);
        return true;
    }
    int result3 = FUN_1400fcf00(DAT_145aa4288);
    if (result3 != 0)
    {
        __int64 cur = 0;
        unsigned __int64 cur2 = (unsigned int)result3;
        do
        {
            if ((*(void**)((uint8_t*)DAT_145aa4288->m68 + cur)) != 0)
            {
                void* result4 = FUN_1403b1690((*(void**)((uint8_t*)DAT_145aa4288->m68 + cur)));
                if (result4 != 0)
                {
                    FUN_1407716c0(result4, arFunctor);
                }
            }
            cur = cur + 8;
            cur2 = cur2 - 1;
        } while ((cur2) != 0);
    }
    return true;
}
}   // namespace f4m_1407711f0

// @f4 0x140771290
namespace f4m_140771290 {
struct BSReadWriteLock_140771290
{
    void FUN_141b10930() throw();   // LockForRead
    void FUN_141b10bf0() throw();   // UnlockRead
};

struct BSAutoReadLock_140771290
{
    explicit BSAutoReadLock_140771290(BSReadWriteLock_140771290* l) throw() : lock(l) /* acquire */ { lock->FUN_141b10930(); }
    ~BSAutoReadLock_140771290() throw() { if (lock) lock->FUN_141b10bf0(); }
    BSReadWriteLock_140771290* lock;
};

class NavMeshArray_140771290;

class TESObjectCELL_140771290
{
public:
    NavMeshArray_140771290* FUN_1403b1690();   // GetNavMeshArray
};

struct TES_140771290
{
    char pad00[0x58];
    TESObjectCELL_140771290* pInteriorCell;     // 0x58
    char pad60[8];
    TESObjectCELL_140771290** pGridCells;       // 0x68

    uint32_t FUN_1400fcf00() throw();           // loaded grid cell count
};

struct FetchNavmeshPtr_140771290;

struct NonDeletedWrapper_140771290
{
    FetchNavmeshPtr_140771290* functor;
};

extern TES_140771290* DAT_145aa4288;
extern BSReadWriteLock_140771290 DAT_145a05fd0;
void FUN_14076fe60(NavMeshArray_140771290* arr, NonDeletedWrapper_140771290* w) throw();

struct CellVisitor_140771290
{
    static void Visit(TESObjectCELL_140771290* cell, FetchNavmeshPtr_140771290& arFunctor) // one cell
    {
        NavMeshArray_140771290* arr = cell->FUN_1403b1690();
        if (arr)
        {
            NonDeletedWrapper_140771290 w = { &arFunctor };
            BSAutoReadLock_140771290 guard(&DAT_145a05fd0);
            FUN_14076fe60(arr, &w);
        }
    }
};

// addr: 0x140771290
// src: reasoned from PC_PDB_2019 0x140771290 (ForEachLoadedNavmesh)
bool FUN_140771290(FetchNavmeshPtr_140771290& arFunctor)
{
    TESObjectCELL_140771290* cell = DAT_145aa4288->pInteriorCell;
    if (cell)
    {
        CellVisitor_140771290::Visit(cell, arFunctor);
    }
    else
    {
        uint32_t n = DAT_145aa4288->FUN_1400fcf00();
        for (uint32_t i = 0; i < n; i++)
        {
            TESObjectCELL_140771290* c = DAT_145aa4288->pGridCells[i];
            if (c)
                CellVisitor_140771290::Visit(c, arFunctor);
        }
    }
    return true;
}
}   // namespace f4m_140771290

// @f4 0x140771380
namespace f4m_140771380 {
struct Object;

struct Object
{
    uint8_t pad0[0x58];
    void* m58; // +0x58
    uint8_t pad60[0x8];
    void* m68; // +0x68
};

extern Object* DAT_145aa4288;
int FUN_1400fcf00(void*);
void* FUN_1403b1690(void*);
void* FUN_140771840(void*, void*);

bool FUN_140771380(void* arFunctor)
{
    if (DAT_145aa4288->m58 != 0)
    {
        void* result = FUN_1403b1690(DAT_145aa4288->m58);
        if (result == 0)
        {
            return true;
        }
        FUN_140771840(result, arFunctor);
        return true;
    }
    int result3 = FUN_1400fcf00(DAT_145aa4288);
    if (result3 != 0)
    {
        __int64 cur = 0;
        unsigned __int64 cur2 = (unsigned int)result3;
        do
        {
            if ((*(void**)((uint8_t*)DAT_145aa4288->m68 + cur)) != 0)
            {
                void* result4 = FUN_1403b1690((*(void**)((uint8_t*)DAT_145aa4288->m68 + cur)));
                if (result4 != 0)
                {
                    FUN_140771840(result4, arFunctor);
                }
            }
            cur = cur + 8;
            cur2 = cur2 - 1;
        } while ((cur2) != 0);
    }
    return true;
}
}   // namespace f4m_140771380

// @f4 0x140771800
namespace f4m_140771800 {
extern unsigned char DAT_145a05fd0[];

extern "C" void FUN_14076fe60(void* array, void* functor);
extern "C" void FUN_141b10930(void* lock, void* arg2);
extern "C" void FUN_141b10bf0(void* lock);

// src: PC_PDB_2019 0x140771800
void FUN_140771800(void* array, void* arFunctor)
{
    void* savedArray = array;
    {
        void* wrapper = arFunctor;
        FUN_141b10930(DAT_145a05fd0, arFunctor);
        FUN_14076fe60(savedArray, &wrapper);
    }
    FUN_141b10bf0(DAT_145a05fd0);
}
}   // namespace f4m_140771800

// @f4 0x140771840
namespace f4m_140771840 {
// src: PC_PDB_2019 0x140771840
struct NavMesh;

struct BSReadWriteLock {
    void LockForRead();
    void UnlockRead();
    uint32_t threadId;
    uint32_t lockCount;
};

extern BSReadWriteLock DAT_145a05fd0;

struct NavMeshPtr {
    NavMesh* ptr;
};

struct NavMeshPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    NavMeshPtr* begin() { if (!size) return 0; return static_cast<NavMeshPtr*>(data); }
    NavMeshPtr* end() { if (!size) return 0; return static_cast<NavMeshPtr*>(data) + size; }
};

struct FetchNavmeshPtrIntoScrapMap {
    void* unk00;
};

struct NonDeletedWrapper {
    FetchNavmeshPtrIntoScrapMap* pFunctor;
};

int FUN_140773c70(NonDeletedWrapper* apWrapper, NavMeshPtr* apPtr);

class NavMeshArray {
public:
    void FUN_140771840(FetchNavmeshPtrIntoScrapMap& arFunctor);

    NavMeshPtrArray NavMeshes;
};

void NavMeshArray::FUN_140771840(FetchNavmeshPtrIntoScrapMap& arFunctor)
{
    {
        NonDeletedWrapper wrapper;
        wrapper.pFunctor = &arFunctor;
        DAT_145a05fd0.LockForRead();
        NavMeshPtr* it = NavMeshes.begin();
        NavMeshPtr* last = NavMeshes.end();
        for (; it != last; ++it) {
            if (FUN_140773c70(&wrapper, it) != 1)
                break;
        }
    }
    DAT_145a05fd0.UnlockRead();
}
}   // namespace f4m_140771840

// @f4 0x1407718c0
namespace f4m_1407718c0 {
// Refcount at +0x08, first virtual releases the object. src: reasoned from lock inc/dec and the virtual call.
struct RefCounted {
    virtual void Destroy(int flags) = 0;
    volatile long refCount;
};

// 24-byte chained bucket: two key dwords, a refcounted pointer, then next.
// src: reasoned from the 24-byte stride and the compares at +0x00, +0x04 and +0x10.
struct PairHashEntry {
    uint32_t keyA;
    uint32_t keyB;
    RefCounted* value;
    PairHashEntry* next;
};

struct PairKey {
    uint32_t a;
    uint32_t b;
};

// capacity at +0x04, sentinel at +0x10. src: reasoned from the mask and the chain end.
class PairHashMap {
public:
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    PairHashEntry* sentinel;

    bool FUN_1407718c0(PairHashEntry* buckets, uint32_t hash, const PairKey* key, RefCounted** slot);
};

bool PairHashMap::FUN_1407718c0(PairHashEntry* buckets, uint32_t hash, const PairKey* key, RefCounted** slot) {
    PairHashEntry* found = nullptr;
    if (buckets) {
        PairHashEntry* entry = &buckets[hash & (capacity - 1u)];
        if (entry && entry->next) {
            do {
                if (entry->keyA == key->a && entry->keyB == key->b) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry || entry == sentinel)
                    break;
            } while (true);
        }
    }

    bool hit = found != nullptr;
    if (hit) {
        RefCounted* next = found->value;
        RefCounted* prev = *slot;
        if (next != prev) {
            if (next)
                _InterlockedIncrement(&next->refCount);
            *slot = next;
            if (prev && _InterlockedDecrement(&prev->refCount) == 0)
                prev->Destroy(1);
        }
    }
    return hit;
}
}   // namespace f4m_1407718c0

// @f4 0x140771970
namespace f4m_140771970 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* singleton, int* state);

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

// An intrusively reference-counted object with a virtual destructor.
class RefCountedObject
{
public:
    virtual ~RefCountedObject();

    long refCount;  // 08
};

// Smart pointer that releases its object when the last reference goes away.
struct RefCountedPtr
{
    RefCountedObject* object;
};

// One slot of a hash table with a plain key and a reference-counted value.
struct HashEntry
{
    uint64_t key;         // 00
    RefCountedPtr value;  // 08
    HashEntry* next;      // 10
};

typedef void (*HashEntryVisitor)(HashEntry* entry, RefCountedPtr* value);

// Hash table of reference-counted objects.
struct HashTable
{
    uint32_t pad00;       // 00
    uint32_t capacity;    // 04
    uint32_t free;        // 08
    uint32_t good;        // 0C
    HashEntry* sentinel;  // 10
    uint64_t pad18;       // 18
    HashEntry* entries;   // 20
};

// Destroys every used slot (after handing it to the visitor) and optionally releases the slot storage.
void FUN_140771970(HashTable* table, HashEntryVisitor visitor, bool release)
{
    HashEntry* entry = table->entries;
    if (entry) {
        uint32_t count = table->capacity;
        while (count) {
            --count;
            if (entry->next) {
                visitor(entry, &entry->value);
                RefCountedObject* object = entry->value.object;
                entry->next = 0;
                if (object && _InterlockedDecrement(&object->refCount) == 0) {
                    delete object;
                }
            }
            ++entry;
        }
        if (release) {
            HashEntry* storage = table->entries;
            GetMemoryManager().Deallocate(storage, false);
            table->capacity = 0;
            table->entries = 0;
        }
    } else {
        table->capacity = 0;
    }
    table->free = table->capacity;
    table->good = table->capacity;
}
}   // namespace f4m_140771970

// @f4 0x140771a60
namespace f4m_140771a60 {
struct RefObj_140771a60 {
    virtual ~RefObj_140771a60();
    volatile long refCount;
};

struct Ptr_140771a60 {
    RefObj_140771a60* ptr;

    __forceinline Ptr_140771a60& operator=(const Ptr_140771a60& other) {
        RefObj_140771a60* old = ptr;
        RefObj_140771a60* p = other.ptr;
        if (p != old) {
            if (p) {
                _InterlockedIncrement(&p->refCount);
            }
            ptr = p;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                delete old;
            }
        }
        return *this;
    }

    Ptr_140771a60(const Ptr_140771a60& other) : ptr(other.ptr) {
        if (other.ptr) { _InterlockedIncrement(&other.ptr->refCount); }
    }
};

struct ScatterEntry_140771a60 {
    uint32_t key;
    Ptr_140771a60 value;
    ScatterEntry_140771a60* next;
    ScatterEntry_140771a60(const uint32_t& newKey, const Ptr_140771a60& newValue, ScatterEntry_140771a60* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable_140771a60;
extern ScatterEntry_140771a60* FUN_140774da0(ScatterTable_140771a60* table, ScatterEntry_140771a60* entries);
extern void FUN_141b107a0(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable_140771a60 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_140771a60* sentinel;
    bool SetAt(ScatterEntry_140771a60* entries, uint32_t hash, const uint32_t* key, const Ptr_140771a60* value);
};

// src: PC_PDB_2019 0x140771a60
bool ScatterTable_140771a60::SetAt(ScatterEntry_140771a60* entries, uint32_t hash, const uint32_t* key, const Ptr_140771a60* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_140771a60* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_140771a60(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_140771a60* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_140771a60* freeEntry = FUN_140774da0(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b107a0(&existingHash, entry->key, 0);
                    ScatterEntry_140771a60* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_140771a60(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_140771a60), entry, sizeof(ScatterEntry_140771a60));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_140771a60(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140771a60

// @f4 0x140771c20
namespace f4m_140771c20 {
struct RefTarget {
    virtual ~RefTarget() = 0;
    volatile long refCount;
};
struct SmartVal {
    RefTarget* ptr;
    __forceinline SmartVal(const SmartVal& o) {
        ptr = o.ptr;
        if (o.ptr) {
            _InterlockedIncrement(&o.ptr->refCount);
        }
    }
    __forceinline SmartVal& operator=(const SmartVal& o) {
        RefTarget* np = o.ptr;
        RefTarget* op = ptr;
        if (np != op) {
            if (np) {
                _InterlockedIncrement(&np->refCount);
            }
            ptr = np;
            if (op) {
                if (_InterlockedDecrement(&op->refCount) == 0) {
                    delete op;
                }
            }
        }
        return *this;
    }
};
struct ScatterKey {
    uint32_t a;
    uint32_t b;
    __forceinline ScatterKey(const ScatterKey& o) : a(o.a), b(o.b) {}
    __forceinline bool operator==(const ScatterKey& o) const {
        return a == o.a && b == o.b;
    }
};
typedef SmartVal ScatterVal;
struct ScatterEntry {
    ScatterKey key;
    ScatterVal val;
    ScatterEntry* next;
    __forceinline ScatterEntry(const ScatterKey& k, const ScatterVal& v, ScatterEntry* n)
        : key(k), val(v), next(n) {}
};

extern "C" {
ScatterEntry* __fastcall FUN_140774e00(void* table, ScatterEntry* entries);
void __fastcall FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);
}

struct ScatterTable {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0c;
    ScatterEntry* sentinel;

    // src: PC_PDB_2019 0x140771c20
    bool SetAt(ScatterEntry* entries, uint32_t hash, const ScatterKey& key, const ScatterVal& val, void* functor);
};

bool ScatterTable::SetAt(ScatterEntry* entries, uint32_t hash, const ScatterKey& key, const ScatterVal& val, void* functor) {
    (void)functor;
    bool inserted = false;
    if (entries) {
        ScatterEntry* slot = &entries[(capacity - 1) & hash];
        if (!slot->next) {
            new (slot) ScatterEntry(key, val, sentinel);
            --freeCount;
            inserted = true;
        } else {
            ScatterEntry* cur = slot;
            bool found = false;
            do {
                if (cur->key == key) {
                    cur->val = val;
                    found = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (found) {
                inserted = true;
            } else {
                ScatterEntry* spare = FUN_140774e00(this, entries);
                if (spare) {
                    uint32_t homeHash;
                    FUN_141b10830(&homeHash, *reinterpret_cast<const uint64_t*>(&slot->key), 0);
                    ScatterEntry* home = &entries[(capacity - 1) & homeHash];
                    if (slot == home) {
                        new (spare) ScatterEntry(key, val, slot->next);
                        slot->next = spare;
                    } else {
                        ScatterEntry* prev = home;
                        while (prev->next != slot) {
                            prev = prev->next;
                        }
                        memcpy_s(spare, sizeof(ScatterEntry), slot, sizeof(ScatterEntry));
                        prev->next = spare;
                        new (slot) ScatterEntry(key, val, sentinel);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace f4m_140771c20

// @f4 0x140771e20
namespace f4m_140771e20 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void FUN_141b107a0(Key* key, uint32_t id, uint32_t flag);
bool FUN_140771a60(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void FUN_1407755b0(Object* object);

// Retries an operation until it succeeds.
void FUN_140771e20(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    FUN_141b107a0(&key, *id, 0);
    uint32_t value = key.value;
    while (!FUN_140771a60(object, object->field_20, value, id, arg, extra))
        FUN_1407755b0(object);
}
}   // namespace f4m_140771e20

// @f4 0x140771eb0
namespace f4m_140771eb0 {
// Header of a scatter (open hash) table: only the slot array pointer is used here.
struct ScatterTableHeader20 {
    uint8_t pad00[0x20];  // 00
    void* entries;      // 20  slot array
};

void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);  // hashes a 64-bit key
bool FUN_140771c20(ScatterTableHeader20* table, void* entries, uint32_t hash, const uint64_t* key, void* arg1, void* arg2);  // tries to insert
void FUN_140775680(ScatterTableHeader20* table);  // grows the table

// The table's hash of a key.
inline uint32_t HashKey_141b10830(uint64_t key)
{
    uint32_t result;
    FUN_141b10830(&result, key, 0);
    return result;
}

// src: reasoned name (real name unknown). Hashes the key, then inserts it, growing the table until the insert finds room.
void FUN_140771eb0(ScatterTableHeader20* table, const uint64_t* key, void* arg1, void* arg2)
{
    const uint32_t hash = HashKey_141b10830(*key);
    while (!FUN_140771c20(table, table->entries, hash, key, arg1, arg2)) {
        FUN_140775680(table);
    }
}
}   // namespace f4m_140771eb0

// @f4 0x140771f40
namespace f4m_140771f40 {
class BSNavmeshInfo;

struct NavmeshInfoArray
{
    void* allocatorState;
    BSNavmeshInfo const** data;
    uint32_t capacity;
    uint32_t pad14;
    uint32_t size;
    uint32_t pad1C;
};

struct NavmeshInfoCompareFunctor
{
    int32_t operator()(BSNavmeshInfo const* const& a, BSNavmeshInfo const* const& b) const
    {
        if (a > b)
            return 1;
        if (b <= a)
            return 0;
        return -1;
    }
};

uint32_t FUN_140771f40(const NavmeshInfoArray& arArray, BSNavmeshInfo const* const& arValue,
                       const NavmeshInfoCompareFunctor& arFunctor)
{
    bool found = false;
    uint32_t index = 0xFFFFFFFF;
    int32_t low = 0;

    if (arArray.size == 0)
    {
        index = 0;
    }
    else
    {
        int32_t high = static_cast<int32_t>(arArray.size) - 1;
        while (low <= high && index == 0xFFFFFFFF)
        {
            int32_t mid = low + ((high - low) >> 1);
            int32_t cmp = arFunctor(arValue, arArray.data[static_cast<uint32_t>(mid)]);
            if (cmp > 0)
            {
                low = mid + 1;
            }
            else if (cmp == 0)
            {
                index = static_cast<uint32_t>(mid);
                found = true;
            }
            else
            {
                high = mid - 1;
            }
        }
        if (index == 0xFFFFFFFF)
        {
            index = static_cast<uint32_t>(low);
        }
    }

    return found ? index : 0xFFFFFFFF;
}
}   // namespace f4m_140771f40

// @f4 0x140771fe0
namespace f4m_140771fe0 {
struct SortedArray_140771fe0
{
    char pad00[8];
    uint64_t* data;     // 0x08
    char pad10[8];
    uint32_t size;      // 0x18
};

static inline int Compare(uint64_t a, uint64_t b) { int r = 0; if (a > b) r = 1; else if (b > a) r = -1; return r; }
// Binary search for key; returns its index or 0xFFFFFFFF.
uint32_t FUN_140771fe0(SortedArray_140771fe0* array, const uint64_t* key)
{
    uint32_t index = 0xffffffff;
    bool found = false;
    int lo = 0;
    if (array->size == 0)
    {
        index = lo;
    }
    else
    {
        int hi = array->size - 1;
        if (hi >= 0)
        {
            do
            {
                if (index != 0xffffffff)
                    break;
                uint64_t kv = *key;
                uint32_t mid = lo + ((hi - lo) >> 1);
                uint64_t k = array->data[mid];
                int c = Compare(kv, k);
                if (c > 0)
                    lo = mid + 1;
                else if (c < 0)
                    hi = mid - 1;
                else
                {
                    index = mid;
                    found = true;
                }
            } while (lo <= hi);
        }
        if (index == 0xffffffff)
            index = lo;
    }
    return found ? index : 0xffffffff;
}
}   // namespace f4m_140771fe0
