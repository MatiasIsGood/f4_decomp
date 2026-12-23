// src/f4staging/f4blk_1410a0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <string.h>
#include <new>

// @f4 0x1410ab000
namespace f4m_1410ab000 {
// Scatter table entry: 0x18 bytes (key: 4 bytes, value: 8 bytes (NiPointer), pNext: 8 bytes)
// src: PDB 1.10.155
struct ScatterEntry {
    uint32_t Key;
    char pad_4[4];
    __int64 Value;
    ScatterEntry* pNext;
};

// Scatter table base: uiSize at 0x4, pTable at 0x20
// src: PDB 1.10.155
struct ScatterTable {
    uint32_t unusedHeader0;
    uint32_t uiSize;
    uint64_t unusedHeader8;
    uint64_t unusedHeader10;
    uint64_t unusedHeader18;
    ScatterEntry* pTable;
};

// Forward declaration of the lambda's operator()
int FUN_1410a9d10(__int64 pFunctor, uint32_t key, __int64* pValue);

void FUN_1410ab000(ScatterTable* pTableBase, __int64 pFunctor)
{
    ScatterEntry* pTable = pTableBase->pTable;
    ScatterEntry* pEnd = nullptr;
    ScatterEntry* pCurrent = nullptr;
    ScatterEntry* pScanEnd = nullptr;

    if (pTable != nullptr) {
        pCurrent = pTableBase->pTable;
        pScanEnd = &pTable[pTableBase->uiSize];
        while (pCurrent < pScanEnd ? pCurrent->pNext == nullptr : false)
            ++pCurrent;
    }
    if (pTableBase->pTable != nullptr)
        pEnd = &pTable[pTableBase->uiSize];

    int result = 1;
    while (pCurrent != pEnd) {
        if (result != 1)
            break;
        result = FUN_1410a9d10(pFunctor, pCurrent->Key, &pCurrent->Value);
        do
            ++pCurrent;
        while (pCurrent < pScanEnd && pCurrent->pNext == nullptr);
    }
}
}   // namespace f4m_1410ab000

// @f4 0x1410ab0a0
namespace f4m_1410ab0a0 {
int FUN_1410a9df0(void* context, uint32_t id, void* value);
struct ListEntry { uint32_t id; uint32_t hint; void* value; void* owner; };
class EntryTable { public:
    uint32_t flag; uint32_t count; uint64_t reserved08; uint64_t reserved10; uint64_t reserved18; ListEntry* entries; };
struct Iter { ListEntry* cur; ListEntry* end;
  bool atEmpty() const { return cur < end && cur->owner == 0; } };
int FUN_1410ab0a0(EntryTable* table, void* context)
{
    ListEntry* it = 0; ListEntry* end = 0;
    if (table->entries) {
        Iter i; i.cur = table->entries; i.end = i.cur + table->count;
        while (i.atEmpty()) ++i.cur;
        it = i.cur; end = i.end;
    }

    ListEntry* stop = 0;
    if (table->entries)
        stop = table->entries + table->count;
    int result = 1;
    while (it != stop) {
        if (result != 1)
            break;
        result = FUN_1410a9df0(context, it->id, &it->value);
        do {
            ++it;
        } while (it < end && it->owner == 0);
    }
    return result;
}
}   // namespace f4m_1410ab0a0

// @f4 0x1410ab140
namespace f4m_1410ab140 {
int FUN_1410a99e0(void* context, uint32_t id, void* value);
struct ListEntry { uint32_t id; uint32_t hint; void* value; void* owner; };
class EntryTable { public:
    uint32_t flag; uint32_t count; uint64_t reserved08; uint64_t reserved10; uint64_t reserved18; ListEntry* entries; };
struct Iter { ListEntry* cur; ListEntry* end;
  bool atEmpty() const { return cur < end && cur->owner == 0; } };
int FUN_1410ab140(EntryTable* table, void* context)
{
    ListEntry* it = 0; ListEntry* end = 0;
    if (table->entries) {
        Iter i; i.cur = table->entries; i.end = i.cur + table->count;
        while (i.atEmpty()) ++i.cur;
        it = i.cur; end = i.end;
    }

    ListEntry* stop = 0;
    if (table->entries)
        stop = table->entries + table->count;
    int result = 1;
    while (it != stop) {
        if (result != 1)
            break;
        result = FUN_1410a99e0(context, it->id, &it->value);
        do {
            ++it;
        } while (it < end && it->owner == 0);
    }
    return result;
}
}   // namespace f4m_1410ab140

// @f4 0x1410ab1e0
namespace f4m_1410ab1e0 {
// One slot in the threat scatter table.  // src: PDB 1.10.155
struct ThreatTableEntry {
    uint32_t key;                  // Key
    uint32_t unusedKeyPadding;
    void* value;                   // Value (NiPointer<CombatThreat>)
    ThreatTableEntry* pNext;
};

// Header of the threat scatter table.  // src: PDB 1.10.155
struct CombatThreatTable {
    uint32_t unusedHeader0;
    uint32_t uiSize;
    uint64_t unusedHeader8;
    uint64_t unusedHeader10;
    uint64_t unusedHeader18;
    ThreatTableEntry* pTable;
};

// Invokes the caller's functor on one populated slot.
int FUN_1410a9b90(void* functor, uint32_t key, void* value);

void FUN_1410ab1e0(CombatThreatTable* table, void* aFunctor) {
    ThreatTableEntry* pTable = table->pTable;
    ThreatTableEntry* last = nullptr;
    ThreatTableEntry* current = nullptr;
    ThreatTableEntry* end = nullptr;
    if (pTable != nullptr) {
        current = table->pTable;
        end = &pTable[table->uiSize];
        while (current < end ? current->pNext == nullptr : false)
            ++current;
    }
    if (table->pTable != nullptr)
        last = &pTable[table->uiSize];
    int keepGoing = 1;
    while (current != last) {
        if (keepGoing != 1)
            break;
        keepGoing = FUN_1410a9b90(aFunctor, current->key, &current->value);
        do
            ++current;
        while (current < end && current->pNext == nullptr);
    }
}
}   // namespace f4m_1410ab1e0

// @f4 0x1410ab280
namespace f4m_1410ab280 {
// src: modding community (BSReadWriteLock: writer thread id, then a lock count masked with 0xfffffff)
class BSReadWriteLock {
public:
    void FUN_141b10930();  // LockForRead: re-entrant for the thread that holds the write lock
    void FUN_141b10bf0();  // UnlockRead

    uint32_t writerThread;  // 0
    uint32_t lockCount;     // 4
};

// Holds a read lock for its lifetime.
class BSAutoReadLock {
public:
    explicit BSAutoReadLock(BSReadWriteLock* lock) : lock(lock) { lock->FUN_141b10930(); }
    ~BSAutoReadLock()
    {
        if (lock) {
            lock->FUN_141b10bf0();
        }
    }

    BSReadWriteLock* lock;
};

class TableVisitor;

// A BSTArray of 16-byte entries.
class TableEntryArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    // Each calls the visitor on each entry until it asks to stop. The game keeps no unwind state across these
    // calls, so they are declared as not throwing.
    void FUN_1410ab000(TableVisitor& visitor) throw();
    void FUN_1410ab0a0(TableVisitor& visitor) throw();
    void FUN_1410ab140(TableVisitor& visitor) throw();
};

// src: reasoned name. An object that keeps a BSTArray of 16-byte entries at +0x10 behind a reader/writer lock
// at +0x38 (the same layout as the locked entry list of the 0x140510000 block).
class LockedEntryTable {
public:
    void FUN_1410ab280(TableVisitor& visitor);
    void FUN_1410ab2d0(TableVisitor& visitor);
    void FUN_1410ab320(TableVisitor& visitor);

    char unk00[0x10];
    TableEntryArray entries;  // 10
    char unk28[0x10];
    BSReadWriteLock lock;     // 38
};

// Visits every entry while holding the read lock.
void LockedEntryTable::FUN_1410ab280(TableVisitor& visitor)
{
    BSAutoReadLock locker(&lock);
    entries.FUN_1410ab000(visitor);
}
}   // namespace f4m_1410ab280

// @f4 0x1410ab2d0
namespace f4m_1410ab2d0 {
// src: modding community (BSReadWriteLock: writer thread id, then a lock count masked with 0xfffffff)
class BSReadWriteLock {
public:
    void FUN_141b10930();  // LockForRead: re-entrant for the thread that holds the write lock
    void FUN_141b10bf0();  // UnlockRead

    uint32_t writerThread;  // 0
    uint32_t lockCount;     // 4
};

// Holds a read lock for its lifetime.
class BSAutoReadLock {
public:
    explicit BSAutoReadLock(BSReadWriteLock* lock) : lock(lock) { lock->FUN_141b10930(); }
    ~BSAutoReadLock()
    {
        if (lock) {
            lock->FUN_141b10bf0();
        }
    }

    BSReadWriteLock* lock;
};

class TableVisitor;

// A BSTArray of 16-byte entries.
class TableEntryArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    // Each calls the visitor on each entry until it asks to stop. The game keeps no unwind state across these
    // calls, so they are declared as not throwing.
    void FUN_1410ab000(TableVisitor& visitor) throw();
    void FUN_1410ab0a0(TableVisitor& visitor) throw();
    void FUN_1410ab140(TableVisitor& visitor) throw();
};

// src: reasoned name. An object that keeps a BSTArray of 16-byte entries at +0x10 behind a reader/writer lock
// at +0x38 (the same layout as the locked entry list of the 0x140510000 block).
class LockedEntryTable {
public:
    void FUN_1410ab280(TableVisitor& visitor);
    void FUN_1410ab2d0(TableVisitor& visitor);
    void FUN_1410ab320(TableVisitor& visitor);

    char unk00[0x10];
    TableEntryArray entries;  // 10
    char unk28[0x10];
    BSReadWriteLock lock;     // 38
};

// Visits every entry while holding the read lock.
void LockedEntryTable::FUN_1410ab2d0(TableVisitor& visitor)
{
    BSAutoReadLock locker(&lock);
    entries.FUN_1410ab0a0(visitor);
}
}   // namespace f4m_1410ab2d0

// @f4 0x1410ab320
namespace f4m_1410ab320 {
// src: modding community (BSReadWriteLock: writer thread id, then a lock count masked with 0xfffffff)
class BSReadWriteLock {
public:
    void FUN_141b10930();  // LockForRead: re-entrant for the thread that holds the write lock
    void FUN_141b10bf0();  // UnlockRead

    uint32_t writerThread;  // 0
    uint32_t lockCount;     // 4
};

// Holds a read lock for its lifetime.
class BSAutoReadLock {
public:
    explicit BSAutoReadLock(BSReadWriteLock* lock) : lock(lock) { lock->FUN_141b10930(); }
    ~BSAutoReadLock()
    {
        if (lock) {
            lock->FUN_141b10bf0();
        }
    }

    BSReadWriteLock* lock;
};

class TableVisitor;

// A BSTArray of 16-byte entries.
class TableEntryArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    // Each calls the visitor on each entry until it asks to stop. The game keeps no unwind state across these
    // calls, so they are declared as not throwing.
    void FUN_1410ab000(TableVisitor& visitor) throw();
    void FUN_1410ab0a0(TableVisitor& visitor) throw();
    void FUN_1410ab140(TableVisitor& visitor) throw();
};

// src: reasoned name. An object that keeps a BSTArray of 16-byte entries at +0x10 behind a reader/writer lock
// at +0x38 (the same layout as the locked entry list of the 0x140510000 block).
class LockedEntryTable {
public:
    void FUN_1410ab280(TableVisitor& visitor);
    void FUN_1410ab2d0(TableVisitor& visitor);
    void FUN_1410ab320(TableVisitor& visitor);

    char unk00[0x10];
    TableEntryArray entries;  // 10
    char unk28[0x10];
    BSReadWriteLock lock;     // 38
};

// Visits every entry while holding the read lock.
void LockedEntryTable::FUN_1410ab320(TableVisitor& visitor)
{
    BSAutoReadLock locker(&lock);
    entries.FUN_1410ab140(visitor);
}
}   // namespace f4m_1410ab320

// @f4 0x1410ab370
namespace f4m_1410ab370 {
// A lock taken and released through the two routines.
struct TableLock {
    void FUN_141b10930() throw();
    void FUN_141b10bf0() throw();
};

// Holds a lock for the length of a scope.
struct TableLockGuard {
    TableLockGuard(TableLock& target) throw() : lock(&target) { lock->FUN_141b10930(); }
    ~TableLockGuard() throw()
    {
        if (lock) {
            lock->FUN_141b10bf0();
        }
    }

    TableLock* lock;
};

struct Table {
    void FUN_1410ab1e0(void* item) throw();
};

struct LockedTable {
    void FUN_1410ab370(void* item);

    uint64_t unk00;
    uint64_t unk08;
    Table table;
    uint8_t unk11;
    uint16_t unk12;
    uint32_t unk14;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    TableLock lock;
};

// Passes the item to the table while holding the table's lock.
void LockedTable::FUN_1410ab370(void* item)
{
    TableLockGuard guard(lock);
    table.FUN_1410ab1e0(item);
}
}   // namespace f4m_1410ab370

// @f4 0x1410ab3c0
namespace f4m_1410ab3c0 {
struct RefCountedObject {
    virtual void unk00();
    virtual void Destroy();

    uint32_t unk08;
};

struct HashEntry {
    uint32_t key;             
    uint32_t unk04;           
    RefCountedObject* value;  
    HashEntry* next;          
};

struct HashTable {
    uint32_t unk00;           
    uint32_t mask;            
    uint64_t unk08;           
    HashEntry* end;           
    uint64_t unk18;           
    HashEntry* buckets;       
};

bool FUN_1410ab3c0(HashTable* table, HashEntry* buckets, uint32_t hash, const uint32_t* key, RefCountedObject** out)
{
    HashEntry* found = 0;
    if (buckets) {
        HashEntry* entry = &buckets[(table->mask - 1) & hash];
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
    if (result) {
        RefCountedObject* incoming = found->value;
        RefCountedObject* current = *out;
        if (current != incoming) {
            if (incoming)
                _InterlockedIncrement((long*)&incoming->unk08);
            *out = incoming;
            if (current && _InterlockedDecrement((long*)&current->unk08) == 0)
                current->Destroy();
        }
    }

    return result;
}
}   // namespace f4m_1410ab3c0

// @f4 0x1410ab460
namespace f4m_1410ab460 {
extern MemoryManager DAT_1438cc980;  // the memory manager
extern int DAT_1438cce00;            // its initialisation state (2 once set up)
void FUN_141b0f450(MemoryManager* a_manager, int* a_state);

// The memory manager, set up on first use.
inline MemoryManager& GetMemoryManager_1410ab460()
{
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	return DAT_1438cc980;
}

// A reference-counted object (count at +8) that deletes itself through its second virtual.
class RefObject_1410ab460
{
public:
	virtual ~RefObject_1410ab460();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0)
			DeleteThis();
		return count;
	}

	volatile long m_refCount;  // 08
};

// A counted pointer that releases its object when destroyed.
struct RefPointer_1410ab460
{
	RefObject_1410ab460* m_object;

	~RefPointer_1410ab460()
	{
		if (m_object)
			m_object->DecRefCount();
	}
};

// One entry of the hash map: key, counted value, next entry in its chain (null when the slot is free).
struct HashMapEntry_1410ab460
{
	void* m_key;                        // 00
	RefPointer_1410ab460 m_value;       // 08
	HashMapEntry_1410ab460* m_next;     // 10
};

// A hash map of counted values whose entries come from the memory manager.
struct HashMap_1410ab460
{
	uint32_t m_unk00;                   // 00
	uint32_t m_capacity;                // 04
	uint32_t m_free;                    // 08
	uint32_t m_good;                    // 0C
	const void* m_sentinel;             // 10
	void* m_allocator;                  // 18
	HashMapEntry_1410ab460* m_entries;  // 20

	void FUN_1410ab460(void (*a_visit)(HashMapEntry_1410ab460*, RefPointer_1410ab460*), bool a_freeEntries);
};

// Empties the map: every used entry is handed to a_visit, unlinked and its value released; with a_freeEntries the
// entry array goes back to the memory manager and the capacity becomes zero. The free and good counts are reset.
void HashMap_1410ab460::FUN_1410ab460(void (*a_visit)(HashMapEntry_1410ab460*, RefPointer_1410ab460*), bool a_freeEntries)
{
	if (m_entries)
	{
		HashMapEntry_1410ab460* entry = m_entries;
		for (uint32_t count = m_capacity; count; ++entry)
		{
			--count;
			if (entry->m_next)
			{
				a_visit(entry, &entry->m_value);
				RefObject_1410ab460* object = entry->m_value.m_object;
				entry->m_next = 0;
				if (object)
					object->DecRefCount();
			}
		}
		if (a_freeEntries)
		{
			HashMapEntry_1410ab460* entries = m_entries;
			GetMemoryManager_1410ab460().Deallocate(entries, false);
			m_capacity = 0;
			m_entries = 0;
		}
	}
	else
		m_capacity = 0;
	m_free = m_capacity;
	m_good = m_capacity;
}
}   // namespace f4m_1410ab460

// @f4 0x1410ab530
namespace f4m_1410ab530 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

RefCounted* FUN_14108b190(void* apThis);

void FUN_1410ab530(void* apThis, RefCounted** apOut)
{
	RefCounted* pNew = FUN_14108b190(apThis);
	RefCounted* pOld = *apOut;
	if (pOld != pNew)
	{
		if (pNew)
			_InterlockedIncrement(&pNew->iRefCount);
		*apOut = pNew;
		if (pOld && !_InterlockedDecrement(&pOld->iRefCount))
			pOld->DeleteThis();
	}
}
}   // namespace f4m_1410ab530

// @f4 0x1410ab570
namespace f4m_1410ab570 {
struct NiRefObj_1410ab570 {
    virtual ~NiRefObj_1410ab570();
    virtual void DeleteThis();
    volatile long refCount;
};

struct NiPtr_1410ab570 {
    NiRefObj_1410ab570* ptr;

    __forceinline NiPtr_1410ab570& operator=(const NiPtr_1410ab570& other) {
        NiRefObj_1410ab570* old = ptr;
        NiRefObj_1410ab570* p = other.ptr;
        if (old != p) {
            if (p) {
                _InterlockedIncrement(&p->refCount);
            }
            ptr = p;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                old->DeleteThis();
            }
        }
        return *this;
    }

    NiPtr_1410ab570(const NiPtr_1410ab570& other) : ptr(other.ptr) {
        NiRefObj_1410ab570* p = other.ptr;
        if (p) {
            _InterlockedIncrement(&p->refCount);
        }
        ptr = p;
    }
};

struct ScatterEntry_1410ab570 {
    uint32_t key;
    NiPtr_1410ab570 value;
    ScatterEntry_1410ab570* next;

    ScatterEntry_1410ab570(const uint32_t& newKey, const NiPtr_1410ab570& newValue, ScatterEntry_1410ab570* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable_1410ab570;
extern ScatterEntry_1410ab570* FUN_1410ad600(ScatterTable_1410ab570* table, ScatterEntry_1410ab570* entries);
extern void FUN_141b107a0(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable_1410ab570 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_1410ab570* sentinel;

    bool SetAt(ScatterEntry_1410ab570* entries, uint32_t hash, const uint32_t* key, const NiPtr_1410ab570* value);
};

// src: PC_PDB_2019 0x1410ab570
bool ScatterTable_1410ab570::SetAt(ScatterEntry_1410ab570* entries, uint32_t hash, const uint32_t* key, const NiPtr_1410ab570* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_1410ab570* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_1410ab570(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_1410ab570* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry_1410ab570* freeEntry = FUN_1410ad600(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b107a0(&existingHash, entry->key, 0);
                    ScatterEntry_1410ab570* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_1410ab570(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_1410ab570), entry, sizeof(ScatterEntry_1410ab570));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_1410ab570(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1410ab570

// @f4 0x1410ab740
namespace f4m_1410ab740 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void FUN_141b107a0(Key* key, uint32_t id, uint32_t flag);
bool FUN_1410ab570(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void FUN_1410ada30(Object* object);

// Retries an operation until it succeeds.
void FUN_1410ab740(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    FUN_141b107a0(&key, *id, 0);
    uint32_t value = key.value;
    while (!FUN_1410ab570(object, object->field_20, value, id, arg, extra))
        FUN_1410ada30(object);
}
}   // namespace f4m_1410ab740

// @f4 0x1410ab7d0
namespace f4m_1410ab7d0 {
extern "C" int32_t FUN_1410aae30(void* self, void* param_rdx, void* param_r8, void** out);
extern "C" void FUN_1410ad8b0(void* self, uint32_t index, void* value);

extern "C" int32_t FUN_1410ab7d0(void* self, void* param_rdx, void* param_r8)
{
    void* local;
    int32_t index = FUN_1410aae30(self, param_rdx, param_r8, &local);
    if (index != -1) {
        FUN_1410ad8b0(self, (uint32_t)index, param_rdx);
    }
    return index;
}
}   // namespace f4m_1410ab7d0

// @f4 0x1410ab820
namespace f4m_1410ab820 {
struct Manager {
    char field_0000[0x3018];
    void* table;
};

struct Holder {
    void* field_0000;
    Manager manager;
};

struct Registrant {
    void* vtable;
};

extern char DAT_142d65740;
extern char DAT_142d65780;
extern unsigned int DAT_145ad87a0;
extern unsigned int DAT_145ad87a4;

unsigned int FUN_14108a550(const char* name);
Holder* FUN_140879650();
void FUN_141b107a0(unsigned int* result, unsigned int key, int flag);
bool FUN_14085b100(Manager* manager, void* table, unsigned int handle, unsigned int* key, Registrant** object, char* extra);
void FUN_14087a680(Manager* manager);

// Registers the object with the factory manager, retrying until it is accepted.
Registrant* FUN_1410ab820(Registrant* object)
{
    if ((DAT_145ad87a4 & 1) == 0) {
        DAT_145ad87a4 |= 1;
        DAT_145ad87a0 = FUN_14108a550("CombatThreatExplosion");
    }
    unsigned int handle;
    unsigned int id = DAT_145ad87a0;
    unsigned int key = id;
    char extra;
    Registrant* target = object;
    object->vtable = &DAT_142d65740;
    Manager* manager = &FUN_140879650()->manager;
    FUN_141b107a0(&handle, id, 0);
    id = handle;
    while (!FUN_14085b100(manager, manager->table, id, &key, &target, &extra)) {
        FUN_14087a680(manager);
    }
    object->vtable = &DAT_142d65780;
    return object;
}
}   // namespace f4m_1410ab820

// @f4 0x1410ab910
namespace f4m_1410ab910 {
struct Manager {
    char field_0000[0x3018];
    void* table;
};

struct Holder {
    void* field_0000;
    Manager manager;
};

struct Registrant {
    void* vtable;
};

extern char DAT_142d65840;
extern char DAT_142d65880;
extern unsigned int DAT_145ad87b0;
extern unsigned int DAT_145ad87b4;

unsigned int FUN_14108a550(const char* name);
Holder* FUN_140879650();
void FUN_141b107a0(unsigned int* result, unsigned int key, int flag);
bool FUN_14085b100(Manager* manager, void* table, unsigned int handle, unsigned int* key, Registrant** object, char* extra);
void FUN_14087a680(Manager* manager);

// Registers the object with the factory manager, retrying until it is accepted.
Registrant* FUN_1410ab910(Registrant* object)
{
    if ((DAT_145ad87b4 & 1) == 0) {
        DAT_145ad87b4 |= 1;
        DAT_145ad87b0 = FUN_14108a550("CombatThreatLOF");
    }
    unsigned int handle;
    unsigned int id = DAT_145ad87b0;
    unsigned int key = id;
    char extra;
    Registrant* target = object;
    object->vtable = &DAT_142d65840;
    Manager* manager = &FUN_140879650()->manager;
    FUN_141b107a0(&handle, id, 0);
    id = handle;
    while (!FUN_14085b100(manager, manager->table, id, &key, &target, &extra)) {
        FUN_14087a680(manager);
    }
    object->vtable = &DAT_142d65880;
    return object;
}
}   // namespace f4m_1410ab910

// @f4 0x1410aba00
namespace f4m_1410aba00 {
struct Manager {
    char field_0000[0x3018];
    void* table;
};

struct Holder {
    void* field_0000;
    Manager manager;
};

struct Registrant {
    void* vtable;
};

extern char DAT_142d658c0;
extern char DAT_142d65900;
extern unsigned int DAT_145ad87b8;
extern unsigned int DAT_145ad87bc;

unsigned int FUN_14108a550(const char* name);
Holder* FUN_140879650();
void FUN_141b107a0(unsigned int* result, unsigned int key, int flag);
bool FUN_14085b100(Manager* manager, void* table, unsigned int handle, unsigned int* key, Registrant** object, char* extra);
void FUN_14087a680(Manager* manager);

// Registers the object with the factory manager, retrying until it is accepted.
Registrant* FUN_1410aba00(Registrant* object)
{
    if ((DAT_145ad87bc & 1) == 0) {
        DAT_145ad87bc |= 1;
        DAT_145ad87b8 = FUN_14108a550("CombatThreatMelee");
    }
    unsigned int handle;
    unsigned int id = DAT_145ad87b8;
    unsigned int key = id;
    char extra;
    Registrant* target = object;
    object->vtable = &DAT_142d658c0;
    Manager* manager = &FUN_140879650()->manager;
    FUN_141b107a0(&handle, id, 0);
    id = handle;
    while (!FUN_14085b100(manager, manager->table, id, &key, &target, &extra)) {
        FUN_14087a680(manager);
    }
    object->vtable = &DAT_142d65900;
    return object;
}
}   // namespace f4m_1410aba00

// @f4 0x1410abaf0
namespace f4m_1410abaf0 {
// AutoRegisterCombatObject<CombatThreatProjectile>: registers a combat object
// type with the combat object factory. The registration object becomes the
// creator of its own type, keyed by the type's class type.  src: PDB 1.10.155

extern const char DAT_142d655f0[];  // "CombatThreatProjectile"
extern void* DAT_142d657c0;         // vtable of the registration base class  src: PDB 1.10.155
extern void* DAT_142d65800;         // vtable of the registered creator  src: PDB 1.10.155
extern unsigned int DAT_145ad87a8;  // cached class type of CombatThreatProjectile  src: PDB 1.10.155
extern unsigned int DAT_145ad87ac;  // guard of the cached class type  src: PDB 1.10.155

unsigned int FUN_14108a550(const char* name);  // CombatObjectBase::GenerateClassType
void* FUN_140879650();                         // BSTSingletonImplicit<BSTFactoryManager<...> >::QInstance
void FUN_141b107a0(unsigned int* crc, unsigned int key, unsigned int seed);  // BSCRC32::GenerateCRC

// One entry of the factory's scatter table: key, creator, chain link.  src: PDB 1.10.155
struct FactoryScatterEntry
{
    unsigned int key;
    const void* value;
    FactoryScatterEntry* next;
};

// Hash table of the factory manager: capacity, free count and the entry block.  src: PDB 1.10.155
struct FactoryScatterTable
{
    unsigned int gap0;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int lastFree;
    unsigned char gap10[0x3008];
    FactoryScatterEntry* entries;
};

// The factory manager; its scatter table sits behind the manager's header.  src: PDB 1.10.155
struct FactoryManager
{
    void* header;
    FactoryScatterTable factories;
};

// Insert policy that keeps the value an overwritten bucket held.  src: PDB 1.10.155
struct NoOpPreviousValueFunctor
{
};

bool FUN_14085b100(FactoryScatterTable* table, FactoryScatterEntry* entries, unsigned int crc,
                   const unsigned int* key, const void* const* value,
                   NoOpPreviousValueFunctor* keepPreviousValue);  // SetAt
void FUN_14087a680(FactoryScatterTable* table);                  // Rehash

void* FUN_1410abaf0(void* self)
{
    NoOpPreviousValueFunctor keepPreviousValue;
    unsigned int key;
    unsigned int crc;
    const void* value;
    unsigned int classType;
    unsigned int hash;
    FactoryManager* manager;
    FactoryScatterTable* table;
    FactoryScatterEntry* entries;

    // Class types are generated once and cached.
    if ((DAT_145ad87ac & 1) == 0)
    {
        DAT_145ad87ac |= 1;
        classType = FUN_14108a550(DAT_142d655f0);
        DAT_145ad87a8 = classType;
    }
    else
    {
        classType = DAT_145ad87a8;
    }

    key = classType;
    value = self;
    *(void**)self = &DAT_142d657c0;

    manager = (FactoryManager*)FUN_140879650();
    table = &manager->factories;
    FUN_141b107a0(&crc, classType, 0);
    hash = crc;

    entries = table->entries;
    // Insert the pair, growing the table until a free bucket takes it.
    while (!FUN_14085b100(table, entries, hash, &key, &value, &keepPreviousValue))
    {
        FUN_14087a680(table);
        entries = table->entries;
    }

    *(void**)self = &DAT_142d65800;
    return self;
}
}   // namespace f4m_1410abaf0

// @f4 0x1410abbe0
namespace f4m_1410abbe0 {
// vftables (src: RTTI): AutoRegisterFactory<BSTDerivedCreator<ZeroPitchHandler, IHandlerFunctor<Actor, BSFixedString>>,
// BSTCreateFactoryManager<...>> and AutoRegisterCreator<ZeroPitchHandler, BSTCreateFactoryManager<...>>.
extern const void* const DAT_142d65740[];
extern const void* const DAT_142d65760[];

struct FixedString1410abbe0 {
    const char* data;
};

struct FactoryManager1410abbe0 {
    void* vftable;       // 00
    char factories[1];   // 08 (map name -> creator)
};
// BSTCreateFactoryManager singleton.
FactoryManager1410abbe0* FUN_140879650();
// Register a creator under a name.
void FUN_14087d810(void* factories, const FixedString1410abbe0& name, void* const& creator);

// Stand-in for AutoRegisterCreator<ZeroPitchHandler, ...>.
struct AutoRegisterCreator1410abbe0 {
    const void* const* vftable;

    AutoRegisterCreator1410abbe0* FUN_1410abbe0(const FixedString1410abbe0& name);
};

// src: RTTI - AutoRegisterCreator<ZeroPitchHandler, ...> constructor: register this creator under `name`.
AutoRegisterCreator1410abbe0* AutoRegisterCreator1410abbe0::FUN_1410abbe0(const FixedString1410abbe0& name)
{
    vftable = DAT_142d65740;
    void* self = this;
    FUN_14087d810(FUN_140879650()->factories, name, self);
    vftable = DAT_142d65760;
    return this;
}
}   // namespace f4m_1410abbe0

// @f4 0x1410abc30
namespace f4m_1410abc30 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatThreatLOF;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool FUN_14087d810(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_140879650();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatThreatLOF, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatThreatLOF, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        FUN_140879650()->creators.FUN_14087d810(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatThreatLOF, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatThreatLOF, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatThreatLOF, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatThreatLOF, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace f4m_1410abc30

// @f4 0x1410abc80
namespace f4m_1410abc80 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatThreatMelee;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool FUN_14087d810(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_140879650();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatThreatMelee, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatThreatMelee, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        FUN_140879650()->creators.FUN_14087d810(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatThreatMelee, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatThreatMelee, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatThreatMelee, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatThreatMelee, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace f4m_1410abc80

// @f4 0x1410abcd0
namespace f4m_1410abcd0 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatThreatProjectile;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool FUN_14087d810(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_140879650();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatThreatProjectile, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatThreatProjectile, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        FUN_140879650()->creators.FUN_14087d810(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatThreatProjectile, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatThreatProjectile, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatThreatProjectile, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatThreatProjectile, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace f4m_1410abcd0

// @f4 0x1410abd20
namespace f4m_1410abd20 {
// vftable (src: RTTI): the AutoRegisterFactory.
extern const void* const DAT_142d65740[];

struct Key1410abd20 {
    const void* data;
};

struct FactoryManager1410abd20 {
    void* vftable;       // 00
    char factories[1];   // 08 (map key -> creator)
};
// The factory manager singleton.
FactoryManager1410abd20* FUN_140879650();
// Register a creator under a key.
void FUN_14087d810(void* factories, const Key1410abd20& key, void* const& creator);

// Stand-in for the AutoRegisterFactory.
struct AutoRegisterFactory1410abd20 {
    const void* const* vftable;

    AutoRegisterFactory1410abd20* FUN_1410abd20(const Key1410abd20& key);
};

// src: RTTI - AutoRegisterFactory constructor: register this factory under `key`.
AutoRegisterFactory1410abd20* AutoRegisterFactory1410abd20::FUN_1410abd20(const Key1410abd20& key)
{
    vftable = DAT_142d65740;
    void* self = this;
    FUN_14087d810(FUN_140879650()->factories, key, self);
    return this;
}
}   // namespace f4m_1410abd20

// @f4 0x1410abd70
namespace f4m_1410abd70 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatThreatLOF;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool FUN_14087d810(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_140879650();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatThreatLOF, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    FUN_140879650()->creators.FUN_14087d810(key, creator);
}
}   // namespace f4m_1410abd70

// @f4 0x1410abdc0
namespace f4m_1410abdc0 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatThreatMelee;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool FUN_14087d810(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_140879650();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatThreatMelee, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    FUN_140879650()->creators.FUN_14087d810(key, creator);
}
}   // namespace f4m_1410abdc0

// @f4 0x1410abe10
namespace f4m_1410abe10 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatThreatProjectile;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool FUN_14087d810(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_140879650();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatThreatProjectile, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    FUN_140879650()->creators.FUN_14087d810(key, creator);
}
}   // namespace f4m_1410abe10
