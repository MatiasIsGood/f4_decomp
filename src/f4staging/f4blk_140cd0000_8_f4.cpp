// src/f4staging/f4blk_140cd0000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include <string.h>
#include <new>

// @f4 0x140cd80c0
namespace f4m_140cd80c0 {
// The two words a slot stores.
struct SlotValue_140cd80c0 {
    uint32_t first;     // 0x00
    uint32_t unk04;
    uint64_t second;    // 0x08
};

// One 32-byte bucket of the table; also the node of a collision chain.
struct Slot_140cd80c0 {
    uint32_t key;               // 0x00
    uint32_t unk04;
    SlotValue_140cd80c0 value;  // 0x08
    Slot_140cd80c0* next;       // 0x18
};

struct LockedTable_140cd80c0 {
    uint8_t unk00[0xc];
    uint32_t size;              // 0x0c
    uint8_t unk10[8];
    Slot_140cd80c0* end;        // 0x18
    uint8_t unk20[8];
    Slot_140cd80c0* slots;      // 0x28
    uint8_t lock[8];            // 0x30
};

void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);
void FUN_141b10930(void* lock);
void FUN_141b10bf0(void* lock);

static inline bool Find_140cd80c0(LockedTable_140cd80c0* table, uint32_t key, SlotValue_140cd80c0* value)
{
    uint32_t hash;
    FUN_141b107a0(&hash, key, 0);

    Slot_140cd80c0* found = 0;
    if (table->slots) {
        Slot_140cd80c0* slot = &table->slots[hash & (table->size - 1)];
        if (slot && slot->next) {
            do {
                if (slot->key == key) {
                    found = slot;
                    break;
                }
                slot = slot->next;
                if (!slot)
                    break;
            } while (slot != table->end);
        }
    }

    bool any = found != 0;
    if (any)
        *value = found->value;
    return any;
}

struct ReadGuard_140cd80c0 {
    void* lock;
    explicit ReadGuard_140cd80c0(void* l) : lock(l) { FUN_141b10930(lock); }
    ~ReadGuard_140cd80c0() { if (lock) FUN_141b10bf0(lock); }
};

bool FUN_140cd80c0(LockedTable_140cd80c0* table, uint32_t key)
{
    ReadGuard_140cd80c0 guard(table->lock);
    SlotValue_140cd80c0 value;
    return Find_140cd80c0(table, key, &value);
}
}   // namespace f4m_140cd80c0

// @f4 0x140cd8160
namespace f4m_140cd8160 {
// The two words a slot stores.
struct SlotValue_140cd8160 {
    uint32_t first;     // 0x00
    uint32_t unk04;
    uint64_t second;    // 0x08
};

struct LockedTable_140cd8160 {
    uint8_t unk00[8];
    uint8_t inner[0x28];
    uint8_t lock[8];            // 0x30
};

void FUN_141b10930(void* lock);
void FUN_141b10bf0(void* lock);
bool FUN_140cd9680(void* inner, uint32_t* key, SlotValue_140cd8160* value);

struct ReadGuard_140cd8160 {
    void* lock;
    explicit ReadGuard_140cd8160(void* l) : lock(l) { FUN_141b10930(lock); }
    ~ReadGuard_140cd8160() { if (lock) FUN_141b10bf0(lock); }
};

bool FUN_140cd8160(LockedTable_140cd8160* table, uint32_t key, SlotValue_140cd8160* value)
{
    ReadGuard_140cd8160 guard(table->lock);
    return FUN_140cd9680(table->inner, &key, value);
}
}   // namespace f4m_140cd8160

// @f4 0x140cd81c0
namespace f4m_140cd81c0 {
// The two words a slot stores.
struct SlotValue_140cd81c0 {
    uint32_t first;     // 0x00
    uint32_t unk04;
    uint64_t second;    // 0x08
};

// One 32-byte bucket of the table; also the node of a collision chain.
struct Slot_140cd81c0 {
    uint32_t key;               // 0x00
    uint32_t unk04;
    SlotValue_140cd81c0 value;  // 0x08
    Slot_140cd81c0* next;       // 0x18
};

struct LockedTable_140cd81c0 {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t size;              // 0x0c
    uint64_t unk10;
    Slot_140cd81c0* end;        // 0x18
    uint64_t unk20;
    Slot_140cd81c0* slots;      // 0x28
    uint64_t lock;              // 0x30
};

void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);
void FUN_141b10930(void* lock);
void FUN_141b10bf0(void* lock);


static inline bool Find_140cd81c0(LockedTable_140cd81c0* table, uint32_t key, SlotValue_140cd81c0* value)

{
    uint32_t hash;
    FUN_141b107a0(&hash, key, 0);

    Slot_140cd81c0* found = 0;
    if (table->slots) {
        Slot_140cd81c0* slot = &table->slots[hash & (table->size - 1)];
        if (slot && slot->next) {
            do {
                if (slot->key == key) {
                    found = slot;
                    break;
                }
                slot = slot->next;
                if (!slot)
                    break;
            } while (slot != table->end);
        }
    }

    bool any = found != 0;
    if (any)
        *value = found->value;
    return any;
}

struct ReadGuard_140cd81c0 {
    void* lock;
    explicit ReadGuard_140cd81c0(void* l) : lock(l) { FUN_141b10930(lock); }
    ~ReadGuard_140cd81c0() { if (lock) FUN_141b10bf0(lock); }
};


uint32_t* FUN_140cd81c0(LockedTable_140cd81c0* table, uint32_t* __restrict out, uint32_t key)

{
    ReadGuard_140cd81c0 guard(&table->lock);
    SlotValue_140cd81c0 value;
    if (Find_140cd81c0(table, key, &value))
        *out = (uint32_t)value.first;
    else
        *out = 0;
    return out;
}
}   // namespace f4m_140cd81c0

// @f4 0x140cd8290
namespace f4m_140cd8290 {
// The two words a slot stores.
struct SlotValue_140cd8290 {
    uint32_t first;     // 0x00
    uint32_t unk04;
    uint64_t second;    // 0x08
};

// One 32-byte bucket of the table; also the node of a collision chain.
struct Slot_140cd8290 {
    uint32_t key;               // 0x00
    uint32_t unk04;
    SlotValue_140cd8290 value;  // 0x08
    Slot_140cd8290* next;       // 0x18
};

struct LockedTable_140cd8290 {
    uint8_t unk00[0xc];
    uint32_t size;              // 0x0c
    uint8_t unk10[8];
    Slot_140cd8290* end;        // 0x18
    uint8_t unk20[8];
    Slot_140cd8290* slots;      // 0x28
    uint8_t lock[8];            // 0x30
};

void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);
void FUN_141b10930(void* lock);
void FUN_141b10bf0(void* lock);

static inline bool Find_140cd8290(LockedTable_140cd8290* table, uint32_t key, SlotValue_140cd8290* value)
{
    uint32_t hash;
    FUN_141b107a0(&hash, key, 0);

    Slot_140cd8290* found = 0;
    if (table->slots) {
        Slot_140cd8290* slot = &table->slots[hash & (table->size - 1)];
        if (slot && slot->next) {
            do {
                if (slot->key == key) {
                    found = slot;
                    break;
                }
                slot = slot->next;
                if (!slot)
                    break;
            } while (slot != table->end);
        }
    }

    bool any = found != 0;
    if (any)
        *value = found->value;
    return any;
}

struct ReadGuard_140cd8290 {
    void* lock;
    explicit ReadGuard_140cd8290(void* l) : lock(l) { FUN_141b10930(lock); }
    ~ReadGuard_140cd8290() { if (lock) FUN_141b10bf0(lock); }
};

struct Mask_140cd8290 {
    uint32_t bits;
};

bool FUN_140cd8290(LockedTable_140cd8290* table, uint32_t key, Mask_140cd8290 mask)
{
    ReadGuard_140cd8290 guard(table->lock);
    SlotValue_140cd8290 value;
    if (Find_140cd8290(table, key, &value))
        return (value.first & mask.bits) != 0;
    return false;
}
}   // namespace f4m_140cd8290

// @f4 0x140cd8360
namespace f4m_140cd8360 {
// The two words a slot stores.
struct SlotValue_140cd8360 {
    uint32_t first;     // 0x00
    uint32_t unk04;
    uint64_t second;    // 0x08
};

// One 32-byte bucket of the table; also the node of a collision chain.
struct Slot_140cd8360 {
    uint32_t key;               // 0x00
    uint32_t unk04;
    SlotValue_140cd8360 value;  // 0x08
    Slot_140cd8360* next;       // 0x18
};

struct LockedTable_140cd8360 {
    uint8_t unk00[0xc];
    uint32_t size;              // 0x0c
    uint8_t unk10[8];
    Slot_140cd8360* end;        // 0x18
    uint8_t unk20[8];
    Slot_140cd8360* slots;      // 0x28
    uint8_t lock[8];            // 0x30
};

void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);
void FUN_141b10930(void* lock);
void FUN_141b10bf0(void* lock);

static inline bool Find_140cd8360(LockedTable_140cd8360* table, uint32_t key, SlotValue_140cd8360* value)
{
    uint32_t hash;
    FUN_141b107a0(&hash, key, 0);

    Slot_140cd8360* found = 0;
    if (table->slots) {
        Slot_140cd8360* slot = &table->slots[hash & (table->size - 1)];
        if (slot && slot->next) {
            do {
                if (slot->key == key) {
                    found = slot;
                    break;
                }
                slot = slot->next;
                if (!slot)
                    break;
            } while (slot != table->end);
        }
    }

    bool any = found != 0;
    if (any)
        *value = found->value;
    return any;
}

struct ReadGuard_140cd8360 {
    void* lock;
    explicit ReadGuard_140cd8360(void* l) : lock(l) { FUN_141b10930(lock); }
    ~ReadGuard_140cd8360() { if (lock) FUN_141b10bf0(lock); }
};

uint64_t* FUN_140cd8360(LockedTable_140cd8360* table, uint64_t* out, uint32_t key)
{
    ReadGuard_140cd8360 guard(table->lock);
    SlotValue_140cd8360 value;
    if (Find_140cd8360(table, key, &value))
        *out = value.second;
    else
        *out = 0;
    return out;
}
}   // namespace f4m_140cd8360

// @f4 0x140cd8430
namespace f4m_140cd8430 {
template <class T0, class T1, template <class, class> class T2>
class BSTHashMap;
template <class T0, class T1>
struct BSTDefaultScatterTable;

extern __declspec(thread) unsigned int DAT_146a8c9c0;

class AutoMemContext {
public:
    AutoMemContext(uint32_t context) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~AutoMemContext() { DAT_146a8c9c0 = previous; }

    uint32_t previous;
};

class BSReadWriteLock {
public:
    void LockForWrite();
    void UnlockWrite();

    uint32_t writerThread;
    uint32_t lockCount;
};

class BSAutoWriteLock {
public:
    BSAutoWriteLock(BSReadWriteLock& target) : lock(&target) { lock->LockForWrite(); }
    ~BSAutoWriteLock()
    {
        if (lock)
            lock->UnlockWrite();
    }

    BSReadWriteLock* lock;
};

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

struct BSTScatterTableDefaultKVStorage {
    template <class E>
    static auto GetKey(const E& entry) -> decltype((entry.first)) { return entry.first; }
    template <class E>
    static auto GetValue(E& entry) -> decltype((entry.second)) { return entry.second; }
    template <class E, class K, class V>
    static void Construct(E& entry, const K& key, const V& value)
    {
        entry.first = key;
        entry.second = value;
    }
};

template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    bool IsEmpty() const { return !next; }
    const K& GetKey() const { return Storage::GetKey(*this); }
    V& GetValue() { return Storage::GetValue(*this); }
    BSTScatterTableEntry* GetNext() const { return next; }
    void SetNext(BSTScatterTableEntry* entry) { next = entry; }
    void Construct(const K& key, const V& value, BSTScatterTableEntry* nextEntry)
    {
        Storage::Construct(*this, key, value);
        next = nextEntry;
    }
    void Relocate(const BSTScatterTableEntry& other) { memcpy_s(this, sizeof(BSTScatterTableEntry), &other, sizeof(other)); }

    K first;
    V second;
    BSTScatterTableEntry* next;
};

template <class K>
struct BSTScatterTableDefaultHashPolicy {
    static bool Equal(const K& left, const K& right) { return left == right; }
    static unsigned int Hash(const K& key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        return hash;
    }
};

template <class E>
struct BSTScatterTableHeapAllocator {
    uint64_t unk00;
    E* entries;
};

template <class K, class V, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits {
    typedef K Key;
    typedef V Value;
    typedef Allocator AllocatorType;
    typedef HashPolicy Hasher;
    typedef BSTScatterTableEntry<K, V, Storage> Entry;
};

template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::Key Key;
    typedef typename Traits::Value Value;
    typedef typename Traits::Entry Entry;

    struct NoOpPreviousValueFunctor {
        void operator()(const Value&) const {}
    };

    Entry* GetEntry(Entry* table, unsigned int hash) const { return table + (hash & (size - 1)); }

    Entry* GetAt(Entry* table, unsigned int hash, const Key& key) const
    {
        Entry* found = 0;
        if (table) {
            Entry* entry = GetEntry(table, hash);
            if (entry && entry->next) {
                do {
                    if (entry->first == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return found;
    }

    template <class T>
    bool GetAt(Entry* table, unsigned int hash, const Key& key, T& value) const
    {
        Entry* entry = GetAt(table, hash, key);
        if (entry) {
            value = entry->second;
            return true;
        }
        return false;
    }

    Entry* GetNewEntry();

    template <class F>
    bool SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor);

    uint32_t unk00;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
};

// @f4-second-body 0x140cd8f10
template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor)
{
    if (table) {
        Entry* entry = GetEntry(table, hash);
        if (entry->IsEmpty()) {
            entry->Construct(key, value, sentinel);
            --freeCount;
            return true;
        }

        Entry* current = entry;
        do {
            if (Traits::Hasher::Equal(current->GetKey(), key)) {
                functor(current->GetValue());
                current->GetValue() = value;
                return true;
            }
            current = current->GetNext();
        } while (current != sentinel);

        Entry* fresh = GetNewEntry();
        if (fresh) {
            Entry* home = GetEntry(table, Traits::Hasher::Hash(entry->GetKey()));
            if (entry == home) {
                fresh->Construct(key, value, entry->GetNext());
                entry->SetNext(fresh);
            } else {
                while (home->GetNext() != entry)
                    home = home->GetNext();
                fresh->Relocate(*entry);
                home->SetNext(fresh);
                entry->Construct(key, value, sentinel);
            }
            return true;
        }
        return false;
    }
    return false;
}

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::AllocatorType {
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    bool GetAtImpl(const typename Kernel::Key& key, typename Kernel::Value& value) const
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        return Kernel::GetAt(this->entries, hash, key, value);
    }

    __forceinline void SetAt(const typename Kernel::Key& key, const typename Kernel::Value& value)
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->entries, hash, key, value, functor))
            Rehash();
    }

private:
    void Rehash();
};

template <class K, class V, template <class, class> class Table>
class BSTHashMap {
public:
    bool GetAt(const K& key, V& value) const { return table.GetAtImpl(key, value); }

    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;
};

class BGSChangeFlags {
public:
    int iFlags;
};

class BGSFormChanges {
public:
    BGSFormChanges() : changeFlags(), pBuffer(0) {}
    BGSFormChanges(const BGSFormChanges& other) : changeFlags(other.changeFlags), pBuffer(0) { pBuffer = other.pBuffer; }

    BGSChangeFlags changeFlags;
    void* pBuffer;
};

class BGSSaveLoadChangesMap : public BSTHashMap<unsigned int, BGSFormChanges, BSTDefaultScatterTable> {
public:
    void AddChangeFlags(unsigned int aiFormID, BGSChangeFlags aiChangeFlags);

    BSReadWriteLock RWLock;
};

// src: PC_PDB_2019 0x140cd8430
void BGSSaveLoadChangesMap::AddChangeFlags(unsigned int aiFormID, BGSChangeFlags aiChangeFlags)
{
    AutoMemContext context(0x58);
    BSAutoWriteLock lock(RWLock);

    BGSFormChanges changes;
    GetAt(aiFormID, changes);
    if (!changes.pBuffer) {
        changes.changeFlags.iFlags |= aiChangeFlags.iFlags;
        table.SetAt(aiFormID, changes);
    }
}
}   // namespace f4m_140cd8430

// @f4 0x140cd8810
namespace f4m_140cd8810 {
// BGSSaveLoadChangesMap::RemoveChanges
// src: New Vegas twin BGSSaveLoadChangesMap::RemoveChanges (fnv_decomp fallout/misc/saveload/bgssaveloadchangesmap.cpp), CC0

extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

// MemoryManager::UpdateInitState(char*, unsigned int*), protected static in the game.
void FUN_141b0f450(char* apBuffer, unsigned int* apFence);

inline MemoryManager& GetMemoryManager_140cd8810()
{
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
	return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
}

namespace BSCRC32
{
	void GenerateCRC(unsigned int& aruiCRC, unsigned int auiData, unsigned int auiSeed);
}

// src: PC_PDB_2019 (class BSReadWriteLock, 8 bytes: the writing thread's id, then the lock count).
class BSReadWriteLock
{
public:
	void LockForWrite();
	void UnlockWrite();

	uint32_t uiWriterThread;
	volatile uint32_t uiLockCount;
};

template <class T>
struct BSAutoLockWriteLockPolicy
{
	static void Lock(T& arLock) { arLock.LockForWrite(); }
	static void Unlock(T& arLock) { arLock.UnlockWrite(); }
};

class BGSFormChanges
{
public:
	BGSFormChanges() : uiChangeFlags(0), pBuffer(0) {}
	static void Free(void* apMemory) { GetMemoryManager_140cd8810().Deallocate(apMemory, false); }
	void ReleaseBuffer()
	{
		Free(pBuffer);
		pBuffer = 0;
	}

	unsigned int uiChangeFlags;
	void* pBuffer;
};

template <class Key, class Value, template <class, class> class Storage>
struct BSTScatterTableEntry
{
	Key key;
	Value value;
	BSTScatterTableEntry* pNext;
};

template <class Key, class Value>
struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
	unsigned int GetHash(const Key& akKey) const
	{
		unsigned int uiHash;
		BSCRC32::GenerateCRC(uiHash, akKey, 0);
		return uiHash;
	}
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
	unsigned __int64 uiPad;
	Entry* pEntries;
};

template <class Key, class Value, template <class, class> class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
	typedef Key KeyType;
	typedef Value ValueType;
	typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
	typedef HashPolicy HashPolicyType;
	typedef Allocator AllocatorType;
};

template <class Traits>
class BSTScatterTableKernel : public Traits::HashPolicyType
{
public:
	typedef typename Traits::KeyType Key;
	typedef typename Traits::ValueType Value;
	typedef typename Traits::EntryType Entry;

	struct AlwaysMatchExtractValueFunctor
	{
		AlwaysMatchExtractValueFunctor(Value& arValue) : pValue(&arValue) {}
		Value* pValue;
	};

	template <class Functor>
	bool ConditionalRemoveAt(Entry* apEntries, unsigned int auiHash, const Key& akKey, Functor& arFunctor);

	bool GetAndRemove2(Key akHashKey, const Key& akKey, Value& arValue)
	{
		unsigned int uiHash = this->GetHash(akHashKey);
		AlwaysMatchExtractValueFunctor kFunctor(arValue);
		return ConditionalRemoveAt(kAllocator.pEntries, uiHash, akKey, kFunctor);
	}
	bool GetAndRemove(Key akKey, Value& arValue)
	{
		unsigned int uiHash = this->GetHash(akKey);
		AlwaysMatchExtractValueFunctor kFunctor(arValue);
		return ConditionalRemoveAt(kAllocator.pEntries, uiHash, akKey, kFunctor);
	}

	unsigned int uiPad08;
	unsigned int uiCapacity;
	unsigned int uiFree;
	unsigned int uiGood;
	const Entry* pSentinel;
	typename Traits::AllocatorType kAllocator;
};

typedef BSTScatterTableEntry<unsigned int, BGSFormChanges, BSTScatterTableDefaultKVStorage> FormChangesEntry;
typedef BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BGSFormChanges, BSTScatterTableDefaultKVStorage,
	BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<FormChangesEntry>, 8> > FormChangesKernel;

class BGSSaveLoadChangesMap
{
public:
	bool RemoveChanges(unsigned int aiFormID);

	unsigned __int64 uiPad00;
	FormChangesKernel kChangesMap;   // 08
	BSReadWriteLock kLock;           // 30
};

// src: PC_PDB_2019 0x140cd8810
bool BGSSaveLoadChangesMap::RemoveChanges(unsigned int aiFormID)
{
	const unsigned int uiFormID = aiFormID;
	BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> kAutoLock(kLock);
	BGSFormChanges kFormChanges;
	FormChangesKernel& kMap = kChangesMap;
	unsigned int uiHash = kMap.GetHash(uiFormID);
	FormChangesKernel::AlwaysMatchExtractValueFunctor kFunctor(kFormChanges);
	bool bRemoved = kMap.ConditionalRemoveAt(kMap.kAllocator.pEntries, uiHash, aiFormID, kFunctor);
	if (bRemoved)
		kFormChanges.ReleaseBuffer();
	return bRemoved;
}
}   // namespace f4m_140cd8810

// @f4 0x140cd88e0
namespace f4m_140cd88e0 {
class BGSChangeFlags {
public:
    unsigned flags;
    BGSChangeFlags() : flags(0) {}
};

class BGSFormChanges {
public:
    BGSChangeFlags iChangeFlags;
    void* pUnloadedFormBuffer;
    BGSFormChanges() : pUnloadedFormBuffer(nullptr) {}
};

class BSReadWriteLock {
    unsigned writerThread;
    unsigned lockCount;
};

class BGSFormChanges;
class BSReadWriteLock;
class MemoryManager;
class TESDataHandler;
extern void FUN_141b109b0(BSReadWriteLock *self);
extern void FUN_141b107a0(unsigned int & aiCRC, unsigned int auiData, unsigned int aInitialValue);
extern bool FUN_14011b060(TESDataHandler *self, unsigned int aiFormID);
extern bool FUN_140cd8bd0(void *self, void * apTable, unsigned int auiHashValue, unsigned int const & arKey, void * arFunctor);
extern void FUN_141b0f450(char * apInstanceBuffer, unsigned int * apuiInitFence);
extern void FUN_141b0f2e0(MemoryManager *self, void * apMem, bool abAlignmentRequired);
extern bool FUN_140cd8f10(void *self, void * apTable, unsigned int auiHashValue, unsigned int const & aKey, class BGSFormChanges const & aValue, void * arPreviousValueHandler);
extern void FUN_140cd9920(void *self);
extern void FUN_141b10c00(BSReadWriteLock *self);
extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern TESDataHandler *DAT_1458cf080;

struct ScopedWriteLock {
    BSReadWriteLock* lock;
    ScopedWriteLock(BSReadWriteLock& rwLock) : lock(&rwLock) { FUN_141b109b0(lock); }
    ~ScopedWriteLock() { if (lock) FUN_141b10c00(lock); }
};

struct FormChangeEntry {
    unsigned key;
    BGSFormChanges value;
    FormChangeEntry* next;
};

struct FormChangeTable {
    unsigned reserved;
    unsigned size;
    unsigned freeCount;
    unsigned freeOffset;
    FormChangeEntry* sentinel;
    void* allocator;
    FormChangeEntry* entries;

    static unsigned Hash(unsigned key) {
        unsigned crc;
        FUN_141b107a0(crc, key, 0);
        return crc;
    }
    bool Find(unsigned key, BGSFormChanges& value) const {
        unsigned hash = Hash(key);
        FormChangeEntry* found = nullptr;
        if (entries) {
            FormChangeEntry* entry = entries + (hash & (size - 1));
            if (entry && entry->next) {
                do {
                    if (entry->key == key) { found = entry; break; }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        bool present = found != nullptr;
        if (present) value = found->value;
        return present;
    }
    void SetAt(unsigned hash, const unsigned& key, const BGSFormChanges& value) {
        struct NoOpPreviousValueFunctor {} handler;
        while (!FUN_140cd8f10(this, entries, hash, key, value, &handler))
            FUN_140cd9920(this);
    }
};

class BGSSaveLoadChangesMap {
    void* allocator;
    FormChangeTable table;
    BSReadWriteLock RWLock;
public:
    bool RemoveChangeFlags(unsigned aiFormID, BGSChangeFlags aiChangeFlags);
};

// src: PC_PDB_2019 0x140cd88e0
bool BGSSaveLoadChangesMap::RemoveChangeFlags(unsigned aiFormID, BGSChangeFlags aiChangeFlags)
{
    const unsigned key = aiFormID;
    ScopedWriteLock guard(RWLock);
    bool removed = false;
    BGSFormChanges changes;
    FormChangeTable &map = table;
    if (map.Find(key, changes) && !changes.pUnloadedFormBuffer) {
        changes.iChangeFlags.flags &= ~aiChangeFlags.flags;
        if (!changes.iChangeFlags.flags && !FUN_14011b060(DAT_1458cf080, key)) {
            removed = true;
            unsigned hash = FormChangeTable::Hash(key);
            BGSFormChanges *extract = &changes;
            if (FUN_140cd8bd0(&map, map.entries, hash, aiFormID, &extract)) {
                void *buffer = changes.pUnloadedFormBuffer;
                if (DAT_1438cce00 != 2)
                    FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
                FUN_141b0f2e0(reinterpret_cast<MemoryManager *>(DAT_1438cc980), buffer, false);
                changes.pUnloadedFormBuffer = nullptr;
            }
        } else {
            map.SetAt(FormChangeTable::Hash(key), aiFormID, changes);
        }
    }
    return removed;
}
}   // namespace f4m_140cd88e0

// @f4 0x140cd8f10
namespace f4m_140cd8f10 {
typedef uint32_t ScatterKey_140cd8f10;

struct ScatterSubVal_140cd8f10 {
    uint64_t ptr;
    ScatterSubVal_140cd8f10() : ptr(0) {}
};

struct ScatterVal_140cd8f10 {
    uint32_t flags;
    ScatterSubVal_140cd8f10 data;
    ScatterVal_140cd8f10() : flags(0), data() {}
    ScatterVal_140cd8f10(const ScatterVal_140cd8f10& other) : flags(other.flags), data() { data = other.data; }
};

struct ScatterEntry_140cd8f10 {
    ScatterKey_140cd8f10 key;
    uint32_t pad04;
    ScatterVal_140cd8f10 val;
    ScatterEntry_140cd8f10* next;
    ScatterEntry_140cd8f10(ScatterKey_140cd8f10 k, const ScatterVal_140cd8f10& v, ScatterEntry_140cd8f10* n)
        : key(k), val(v), next(n) {}
};

extern "C" {
    ScatterEntry_140cd8f10* FUN_140cd9720(void* table, ScatterEntry_140cd8f10* entries);
    void FUN_141b107a0(uint32_t* outHash, ScatterKey_140cd8f10 key, uint32_t seed);
}

struct ScatterTable_140cd8f10 {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0c;
    ScatterEntry_140cd8f10* sentinel;

    bool SetAt(ScatterEntry_140cd8f10* entries, uint32_t hash, const ScatterKey_140cd8f10& key, const ScatterVal_140cd8f10& val, void* functor);
};

// Inserts or updates a key-value entry in the scatter table, resolving bucket collisions.
// src: PC_PDB_2019 0x140cd8f10
bool ScatterTable_140cd8f10::SetAt(ScatterEntry_140cd8f10* entries, uint32_t hash, const ScatterKey_140cd8f10& key, const ScatterVal_140cd8f10& val, void* functor) {
    (void)functor;
    bool inserted = false;
    if (entries) {
        ScatterEntry_140cd8f10* slot = &entries[(capacity - 1) & hash];
        ScatterKey_140cd8f10 k = key;
        if (!slot->next) {
            new (slot) ScatterEntry_140cd8f10(k, val, sentinel);
            --freeCount;
            inserted = true;
        } else {
            ScatterEntry_140cd8f10* cur = slot;
            bool found = false;
            do {
                if (cur->key == k) {
                    cur->val = val;
                    found = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (found) {
                inserted = true;
            } else {
                ScatterEntry_140cd8f10* spare = FUN_140cd9720(this, entries);
                if (spare) {
                    uint32_t homeHash;
                    FUN_141b107a0(&homeHash, slot->key, 0);
                    ScatterEntry_140cd8f10* home = &entries[(capacity - 1) & homeHash];
                    if (slot == home) {
                        new (spare) ScatterEntry_140cd8f10(key, val, slot->next);
                        slot->next = spare;
                    } else {
                        ScatterEntry_140cd8f10* prev = home;
                        while (prev->next != slot) {
                            prev = prev->next;
                        }
                        memcpy_s(spare, sizeof(ScatterEntry_140cd8f10), slot, sizeof(ScatterEntry_140cd8f10));
                        prev->next = spare;
                        new (slot) ScatterEntry_140cd8f10(key, val, sentinel);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace f4m_140cd8f10
