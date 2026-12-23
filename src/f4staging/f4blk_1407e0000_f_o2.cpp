// src/f4staging/f4blk_1407e0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray_inst.h"
#include "TESForm.h"
#include <string.h>
#include "BSTArray.h"

// @f4 0x1407ef070
namespace f4m_1407ef070 {
class BGSRegisteredStoryEvent;
class BGSStoryManagerBranchNode;
class BGSStoryManagerQuestFinder;
class BSLog;
struct TESConditionItem;

namespace BSCRC32
{
    void GenerateCRC(unsigned int& auiHash, unsigned __int64 auiData, unsigned int auiSize);
}

struct BSTSingletonSDMOpStaticBuffer {};

template <class T, class Op>
struct BSTSingletonSDM
{
    Op Storage;
};

class BGSStoryManagerTreeForm : public TESForm
{
    unsigned int uiLastVisitorID;
};

class BGSStoryManagerNodeBase : public BGSStoryManagerTreeForm
{
    BGSStoryManagerBranchNode* pParent;
    BGSStoryManagerNodeBase* pPrevSibling;
    TESConditionItem* pConditions;
    unsigned short usFlags;
    unsigned short usMaxQuests;
    unsigned int uiNumQuests;
};

class BGSStoryManagerBranchNode : public BGSStoryManagerNodeBase
{
public:
    void AddChild(BGSStoryManagerNodeBase* apChild, int aiIndex, bool abInitialized);

private:
    BSTArray<BGSStoryManagerNodeBase*, BSTArrayHeapAllocator> Children;
};

class BGSStoryManagerEventNode : public BGSStoryManagerBranchNode
{
public:
    const BGSRegisteredStoryEvent* pEvent;
};

struct BSTScatterTableDefaultKVStorage {};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& arKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(arKey), 0);
        return uiHash;
    }
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;
    Value value;
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
    uint64_t uiAllocatorHeader;
    Entry* pEntries;

    Entry* Allocate(uint32_t auiCount);
    void Deallocate(Entry* apEntries);
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits
{
    typedef BSTScatterTableTraits Traits;
    typedef Key key_type;
    typedef Value mapped_type;
    typedef HashPolicy hash_policy;
    typedef Allocator allocator_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    static const unsigned int kMinSize = MinSize;
};

template <class Traits>
struct BSTScatterTableKernel
{
    struct NoOpPreviousValueFunctor
    {
        void operator()(const typename Traits::mapped_type&) const {}
    };

    typedef typename Traits::key_type key_type;
    typedef typename Traits::mapped_type mapped_type;
    typedef typename Traits::hash_policy hash_policy;
    typedef typename Traits::entry_type entry_type;

    uint32_t uiFlags;
    uint32_t uiSize;
    uint32_t uiFreeCount;
    uint32_t uiLastFree;
    entry_type* pSentinel;

    entry_type* GetFreeEntry(entry_type* apEntries);

    template <class Functor>
    bool SetAt(entry_type* apEntries, unsigned int auiHash, const key_type& arKey, const mapped_type& arValue, Functor& arFunctor)
    {
        if (!apEntries)
            return false;

        entry_type* pBucket = &apEntries[auiHash & (uiSize - 1)];
        if (pBucket->pNext == 0)
        {
            pBucket->key = arKey;
            pBucket->value = arValue;
            pBucket->pNext = pSentinel;
            --uiFreeCount;
            return true;
        }

        for (entry_type* pCur = pBucket; pCur != pSentinel; pCur = pCur->pNext)
        {
            if (pCur->key == arKey)
            {
                arFunctor(pCur->value);
                pCur->value = arValue;
                return true;
            }
        }

        entry_type* pFree = GetFreeEntry(apEntries);
        if (!pFree)
            return false;

        unsigned int uiExistingHash = hash_policy()(pBucket->key);
        entry_type* pHome = &apEntries[uiExistingHash & (uiSize - 1)];
        if (pHome == pBucket)
        {
            pFree->key = arKey;
            pFree->value = arValue;
            pFree->pNext = pBucket->pNext;
            pBucket->pNext = pFree;
        }
        else
        {
            while (pHome->pNext != pBucket)
                pHome = pHome->pNext;

            memcpy_s(pFree, sizeof(entry_type), pBucket, sizeof(entry_type));
            pHome->pNext = pFree;
            pBucket->key = arKey;
            pBucket->value = arValue;
            pBucket->pNext = pSentinel;
        }

        return true;
    }
};

template <class Traits>
struct BSTScatterTableBase : public BSTScatterTableKernel<Traits>
{
    typedef typename Traits::key_type key_type;
    typedef typename Traits::mapped_type mapped_type;
    typedef typename Traits::hash_policy hash_policy;
    typedef typename Traits::allocator_type allocator_type;
    typedef typename Traits::entry_type entry_type;
    typedef typename BSTScatterTableKernel<Traits>::NoOpPreviousValueFunctor NoOpPreviousValueFunctor;

    allocator_type kAllocator;

    void SetAt(const key_type& arKey, const mapped_type& arValue)
    {
        unsigned int uiHash = hash_policy()(arKey);
        NoOpPreviousValueFunctor kNoOp;
        while (!BSTScatterTableKernel<Traits>::SetAt(kAllocator.pEntries, uiHash, arKey, arValue, kNoOp))
        {
            Rehash();
        }
    }

private:
    void Rehash()
    {
        uint32_t uiOldSize = this->uiSize;
        entry_type* pOldEntries = kAllocator.pEntries;
        uint32_t uiNewSize = uiOldSize ? (uiOldSize * 2) : Traits::kMinSize;
        entry_type* pNewEntries = kAllocator.Allocate(uiNewSize);
        if (!pNewEntries)
            return;

        for (uint32_t i = 0; i < uiNewSize; ++i)
            pNewEntries[i].pNext = 0;

        this->uiSize = uiNewSize;
        this->uiFreeCount = uiNewSize;
        this->uiLastFree = uiNewSize;
        kAllocator.pEntries = pNewEntries;

        if (pOldEntries)
        {
            NoOpPreviousValueFunctor kNoOp;
            for (uint32_t i = 0; i < uiOldSize; ++i)
            {
                if (pOldEntries[i].pNext != 0)
                {
                    unsigned int uiHash = hash_policy()(pOldEntries[i].key);
                    BSTScatterTableKernel<Traits>::SetAt(pNewEntries, uiHash, pOldEntries[i].key, pOldEntries[i].value, kNoOp);
                }
            }
            kAllocator.Deallocate(pOldEntries);
        }
    }
};

template <class Key, class Value>
struct BSTDefaultScatterTable : BSTScatterTableTraits<
    Key, Value, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<Key>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> {};

template <class Key, class Value, template <class, class> class Table>
class BSTHashMap
{
public:
    void SetAt(const Key& arKey, const Value& arValue)
    {
        TableImpl.SetAt(arKey, arValue);
    }

private:
    BSTScatterTableDefaultHashPolicy<Key> HashPolicy;
    BSTScatterTableBase<typename Table<Key, Value>::Traits> TableImpl;
};

class BGSStoryManager : public BSTSingletonSDM<BGSStoryManager, BSTSingletonSDMOpStaticBuffer>
{
public:
    virtual ~BGSStoryManager();
    void AddEventNode(const BGSRegisteredStoryEvent* apEvent, BGSStoryManagerEventNode* apNode);

private:
    BGSStoryManagerBranchNode* pRoot;
    BSTHashMap<const BGSRegisteredStoryEvent*, BGSStoryManagerEventNode*, BSTDefaultScatterTable> EventBranchMap;
    BGSStoryManagerQuestFinder* pVisitor;
    unsigned int iNextQueryID;
    BSLog* pLog;
};

// src: PC_PDB_2019 0x1407ef070
void BGSStoryManager::AddEventNode(const BGSRegisteredStoryEvent* apEvent, BGSStoryManagerEventNode* apNode)
{
    apNode->pEvent = apEvent;
    EventBranchMap.SetAt(apEvent, apNode);
    pRoot->AddChild(apNode, -1, (apNode->iFormFlags & (1u << 3)) != 0);
}
}   // namespace f4m_1407ef070

// @f4 0x1407ef130
namespace f4m_1407ef130 {
class BGSRegisteredStoryEvent;
class BGSStoryManagerNodeBase;
class BGSStoryManagerEventNode;
class BGSStoryManagerBranchNode {
public:
  bool RemoveChild(BGSStoryManagerNodeBase *apChild, bool abUpdatePointers);
};
class BGSStoryManagerNodeBase {};
class BGSStoryManagerEventNode : public BGSStoryManagerNodeBase {};

namespace BSCRC32 {
void GenerateCRC(unsigned &, unsigned __int64, unsigned);
}

struct EventBranchMapType {
  struct Entry {
    const BGSRegisteredStoryEvent *key;
    BGSStoryManagerEventNode *value;
    Entry *next;
  };
  void *pad00;
  unsigned pad08, capacity, freeCount, pad14;
  Entry *sentinel;
  void *allocator;
  Entry *entries;

  static unsigned Hash(const BGSRegisteredStoryEvent *key) {
    unsigned hash;
    BSCRC32::GenerateCRC(hash, reinterpret_cast<unsigned __int64>(key), 0);
    return hash;
  }
  bool Get(const BGSRegisteredStoryEvent *key, BGSStoryManagerEventNode *&value) const {
    unsigned hash = Hash(key);
    Entry *found = 0;
    if (entries) {
      Entry *e = entries + (hash & (capacity - 1));
      if (e && e->next) {
        do {
          if (e->key == key) {
            found = e;
            break;
          }
          e = e->next;
        } while (e && e != sentinel);
      }
    }
    bool exists = found != 0;
    if (exists)
      value = found->value;
    return exists;
  }
};

class BGSStoryManager {
public:
  void RemoveEventNode(const BGSRegisteredStoryEvent *apEvent);

  char pad00[0x10];
  BGSStoryManagerBranchNode *pRoot;
  EventBranchMapType EventBranchMap;
};

// src: PC_PDB_2019 0x1407ef130
void BGSStoryManager::RemoveEventNode(const BGSRegisteredStoryEvent *apEvent) {
  BGSStoryManagerEventNode *pNode;
  if (!EventBranchMap.Get(apEvent, pNode) || !pNode)
    return;
  unsigned hash = EventBranchMapType::Hash(apEvent);
  if (EventBranchMap.entries) {
    EventBranchMapType::Entry *cursor = EventBranchMap.entries + (hash & (EventBranchMap.capacity - 1));
    if (cursor->next) {
      EventBranchMapType::Entry *previous = 0;
      do {
        if (cursor->key == apEvent) {
          EventBranchMapType::Entry *next = cursor->next;
          if (next == EventBranchMap.sentinel) {
            if (previous)
              previous->next = EventBranchMap.sentinel;
            cursor->next = 0;
          } else {
            cursor->next = 0;
            memcpy_s(cursor, sizeof(*cursor), next, sizeof(*next));
            next->next = 0;
          }
          ++EventBranchMap.freeCount;
          break;
        }
        previous = cursor;
        cursor = cursor->next;
      } while (cursor != EventBranchMap.sentinel);
    }
  }
  pRoot->RemoveChild(pNode, false);
}
}   // namespace f4m_1407ef130

// @f4 0x1407ef270
namespace f4m_1407ef270 {
struct Object;

void FUN_141b10830(unsigned int*, unsigned __int64, unsigned int);

struct HashEntry0
{
	unsigned __int64 key;
	unsigned __int64 value;
	HashEntry0* next;
};

struct HashTable0
{
	char pad00[0xc];
	unsigned int capacity;
	char pad10[0x8];
	HashEntry0* sentinel;
	char pad20[0x8];
	HashEntry0* entries;
};

struct HashIter0
{
	HashEntry0* entry;
	bool operator!=(const HashIter0& aOther) const { return entry != aOther.entry; }
	HashEntry0* operator->() const { return entry; }
};

inline HashIter0 Find(HashTable0& aTable, const unsigned __int64& arKey)
{
	unsigned int hash;
	FUN_141b10830(&hash, arKey, 0);
	HashEntry0* result = 0;
	if (aTable.entries)
	{
		HashEntry0* entry = &aTable.entries[hash & (aTable.capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == arKey)
				{
					result = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != aTable.sentinel);
		}
	}
	HashIter0 it = { result };
	return it;
}

inline bool Get(HashTable0& aTable, const unsigned __int64& arKey, unsigned __int64& arValue)
{
	HashIter0 it = Find(aTable, arKey);
	HashIter0 end = { 0 };
	const bool found = it != end;
	if (found)
		arValue = it->value;
	return found;
}

#pragma pack(push, 1)
struct Object
{
	char pad00[0x18];
	HashTable0 k18;
};
#pragma pack(pop)



unsigned __int64 FUN_1407ef270(Object* apThis, unsigned __int64 auiArg1)
{
	unsigned __int64 hv0;
	bool r0 = Get(apThis->k18, auiArg1, hv0);
	if (r0)
	{
	return hv0;
	}
	return 0;
}
}   // namespace f4m_1407ef270

// @f4 0x1407ef300
namespace f4m_1407ef300 {
struct SetEntry {
    void* key;       
    void* value;     
    SetEntry* next;  
};

struct SetContainer {
    uint8_t unk00[0x10];  
    void* unk10;          
    uint8_t unk18[0x0c];  
    uint32_t unk24;       
    uint32_t unk28;       
    uint32_t unk2c;       
    uint8_t unk30[0x10];  
    SetEntry* buckets;    
};

void FUN_1407f0c50(SetEntry* entry, void** value);

void FUN_1407ef300(SetContainer* container)
{
    SetEntry* entry = container->buckets;
    void* zero = 0;
    if (entry != 0) {
        uint32_t remaining = container->unk24;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->next != 0) {
                    FUN_1407f0c50(entry, &entry->value);
                    entry->next = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
    } else {
        container->unk24 = 0;
    }
    container->unk28 = container->unk24;
    (&container->unk2c)[0] = container->unk24;
    container->unk10 = zero;
}
}   // namespace f4m_1407ef300

// @f4 0x1407ef380
namespace f4m_1407ef380 {
struct Owner6 {
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Notify() = 0;
};

// FUN_1407ef380: notify the optional object, then report success.
int FUN_1407ef380(void* self, Owner6* obj)
{
    if (obj) obj->Notify();
    return 1;
}
}   // namespace f4m_1407ef380

// @f4 0x1407ef3b0
namespace f4m_1407ef3b0 {
class FUN_1407ef3b0_Object
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();    virtual void Run(); // 0x30
};

// Reasoned: runs the object, if any; returns 1.
uint32_t FUN_1407ef3b0(FUN_1407ef3b0_Object* object)
{
    if (object)
        object->Run();
    return 1;
}
}   // namespace f4m_1407ef3b0

// @f4 0x1407ef3f0
namespace f4m_1407ef3f0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void FUN_140006840(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1407ef3f0(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006840(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1407ef3f0

// @f4 0x1407ef470
namespace f4m_1407ef470 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void FUN_140006a20(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1407ef470(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006a20(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1407ef470

// @f4 0x1407ef500
namespace f4m_1407ef500 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_1407ef500(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1407ef500

// @f4 0x1407ef520
namespace f4m_1407ef520 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_1407ef520(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1407ef520

// @f4 0x1407ef570
namespace f4m_1407ef570 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1407ef570(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1407ef570

// @f4 0x1407ef5c0
namespace f4m_1407ef5c0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1407ef5c0(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1407ef5c0

// @f4 0x1407ef620
namespace f4m_1407ef620 {
extern "C" {
void FUN_141b10830(uint32_t* out, uint64_t value, uint32_t seed);
}

// FUN_1407ef620: hash a 64-bit value with the supplied seed.
uint32_t FUN_1407ef620(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    FUN_141b10830(&hash, *value, seed);
    return hash;
}
}   // namespace f4m_1407ef620

// @f4 0x1407ef640
namespace f4m_1407ef640 {
void FUN_141b10830(uint32_t*, uint64_t, uint32_t);

uint32_t FUN_1407ef640(uint64_t* source, uint32_t scale, uint32_t count)
{
    uint32_t value;
    FUN_141b10830(&value, *source, scale);
    return value;
}
}   // namespace f4m_1407ef640

// @f4 0x1407ef660
namespace f4m_1407ef660 {
// Bucket of a scatter table keyed by an 8-byte value.
struct ScatterTableEntry64 {
    uint64_t key;
    uint64_t value;
    ScatterTableEntry64* next;
};

// Scatter table header; the entry storage is passed separately.
struct ScatterTable64 {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0C;
    ScatterTableEntry64* sentinel;
};

// src: reasoned name; BSTScatterTable-style remove: unlinks the entry with the key from its chain.
bool ScatterTable64_Remove_1407ef660(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t hash, const uint64_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry64* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry64* prev = 0;
            do {
                if (entry->key == *key) {
                    ScatterTableEntry64* next = entry->next;
                    removed = true;
                    if (next == table->sentinel) {
                        if (prev) {
                            prev->next = table->sentinel;
                        }
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(ScatterTableEntry64), next, sizeof(ScatterTableEntry64));
                        next->next = 0;
                    }
                    ++table->freeCount;
                } else {
                    prev = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_1407ef660

// @f4 0x1407ef730
namespace f4m_1407ef730 {
struct HashEntry
{
    const void* key;
    void* value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t count;
    uint32_t capacity;
    HashEntry* entries;
    HashEntry* end;

    void Find(HashEntry*& found, HashEntry* buckets, uint32_t hash, const void* const& key) const
    {
        found = 0;
        if (buckets)
        {
            HashEntry* entry = buckets + (size_t(capacity - 1) & size_t(hash));
            if (entry && entry->next)
            {
                do
                {
                    if (entry->key == key)
                    {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != end);
            }
        }
    }

    bool FUN_1407ef730(HashEntry* buckets, uint32_t hash, const void* const& key, void*& value) const;
};

bool HashTable::FUN_1407ef730(HashEntry* buckets, uint32_t hash, const void* const& key, void*& value) const
{
    HashEntry* entry;
    Find(entry, buckets, hash, key);
    bool found = entry != 0;
    if (found)
        value = entry->value;
    return found;
}
}   // namespace f4m_1407ef730

// @f4 0x1407ef7a0
namespace f4m_1407ef7a0 {
// Clears an open-addressed table: hands every occupied entry to a callback and marks it empty, optionally returns
// the entry block to the pool, then resets the free counters to the capacity.

struct TablePool
{
	void FUN_141b0f450(int32_t* a_initState);
	void FUN_141b0f2e0(void* a_memory, int32_t a_flags);
};

extern TablePool DAT_1438cc980;
extern int32_t DAT_1438cce00;

static inline void TablePoolFree(void* a_memory)
{
	if (DAT_1438cce00 != 2)
		DAT_1438cc980.FUN_141b0f450(&DAT_1438cce00);
	DAT_1438cc980.FUN_141b0f2e0(a_memory, 0);
}

struct TableEntry
{
	void* key;         // 00
	void* value;       // 08
	TableEntry* next;  // 10
};

typedef void (*TableEntryCallback)(TableEntry* a_entry, void** a_value);

struct EntryTable
{
	void FUN_1407ef7a0(TableEntryCallback a_callback, bool a_freeEntries);

	uint32_t flags;        // 00
	uint32_t capacity;     // 04
	uint32_t freeCount;    // 08
	uint32_t goodCount;    // 0C
	uint64_t reserved;     // 10
	TableEntry* sentinel;  // 18
	TableEntry* entries;   // 20
};

void EntryTable::FUN_1407ef7a0(TableEntryCallback a_callback, bool a_freeEntries)
{
	TableEntry* entry = entries;
	if (entry) {
		uint32_t count = capacity;
		while (count--) {
			if (entry->next) {
				a_callback(entry, &entry->value);
				entry->next = 0;
			}
			++entry;
		}
		if (a_freeEntries) {
			TablePoolFree(entries);
			capacity = 0;
			entries = 0;
		}
	} else {
		capacity = 0;
	}
	freeCount = capacity;
	goodCount = capacity;
}
}   // namespace f4m_1407ef7a0

// @f4 0x1407ef860
namespace f4m_1407ef860 {
struct Entry {
    void* field_00;
    void* payload;
};

struct EntryTable {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    uint64_t field_10;
    uint64_t field_18;
    Entry* entries;
};

extern uint32_t DAT_1438cce00;
extern char DAT_1438cc980;
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, int flags);

// Runs a callback on every occupied entry, clears it, and optionally frees the storage.
void FUN_1407ef860(EntryTable* table, void (*callback)(Entry*, Entry*), bool freeStorage)
{
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->payload) {
                    callback(entry, entry);
                    entry->payload = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeStorage) {
            void* memory = table->entries;
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, memory, 0);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace f4m_1407ef860

// @f4 0x1407ef920
namespace f4m_1407ef920 {
struct PoolEntry {
    char field_00[8];
    char payload[8];
    void* handle;
};

struct PoolOwner {
    char field_00[4];
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0C;
    char field_10[0x10];
    PoolEntry* entries;
};

struct PoolAllocator;

extern int DAT_1438cce00;
extern PoolAllocator DAT_1438cc980;

void FUN_141b0f450(PoolAllocator* allocator, int* state);
void FUN_141b0f2e0(PoolAllocator* allocator, void* block, int flags);

void FUN_1407ef920(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                release(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (freeEntries) {
            PoolEntry* block = owner->entries;
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace f4m_1407ef920

// @f4 0x1407ef9e0
namespace f4m_1407ef9e0 {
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

extern "C" ScatterTableEntry* FUN_1407f0b40(BSTScatterTable* table, ScatterTableEntry* entries);
extern "C" void               FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);

struct BSTScatterTable {
    uint32_t           flagsOrReserved;
    uint32_t           capacity;
    uint32_t           freeCount;
    uint32_t           lastFreeIndex;
    ScatterTableEntry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertEntry instantiation; exact owner unverified
    bool FUN_1407ef9e0(
        ScatterTableEntry* entries,
        uint32_t           hash,
        const uint64_t*    key,
        const uint64_t*    value);
};

bool BSTScatterTable::FUN_1407ef9e0(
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
                ScatterTableEntry* freeEntry = FUN_1407f0b40(this, entries);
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
}   // namespace f4m_1407ef9e0

// @f4 0x1407efb50
namespace f4m_1407efb50 {
// Header of a scatter (open hash) table: only the slot array pointer is used here.
struct ScatterTableHeader20 {
    uint8_t pad00[0x20];  // 00
    void* entries;      // 20  slot array
};

void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);  // hashes a 64-bit key
bool FUN_1407ef9e0(ScatterTableHeader20* table, void* entries, uint32_t hash, const uint64_t* key, void* arg1, void* arg2);  // tries to insert
void FUN_1407f0d70(ScatterTableHeader20* table);  // grows the table

// The table's hash of a key.
inline uint32_t HashKey_141b10830(uint64_t key)
{
    uint32_t result;
    FUN_141b10830(&result, key, 0);
    return result;
}

// src: reasoned name (real name unknown). Hashes the key, then inserts it, growing the table until the insert finds room.
void FUN_1407efb50(ScatterTableHeader20* table, const uint64_t* key, void* arg1, void* arg2)
{
    const uint32_t hash = HashKey_141b10830(*key);
    while (!FUN_1407ef9e0(table, table->entries, hash, key, arg1, arg2)) {
        FUN_1407f0d70(table);
    }
}
}   // namespace f4m_1407efb50

// @f4 0x1407efbe0
namespace f4m_1407efbe0 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_1407efbe0(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_1407efbe0

// @f4 0x1407eff30
namespace f4m_1407eff30 {
void FUN_141b10fd0(void* allocator);
void FUN_141b10d00(void* base);

extern void* DAT_14374ac30;
extern void* DAT_14374ac28;

struct BSTArrayLike {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;

    BSTArrayLike() {
        FUN_141b10fd0(&alloc);
        FUN_141b10d00(&base);
    }
};

// src: RTTI
class BGSStoryManagerTreeVisitor {
public:
    BGSStoryManagerTreeVisitor()
        : unk08(0), unk10(0xffffffff), unk18(0), unk38(0), unk40(0), unk48(0), unk50(0), unk58(0) {}
    virtual void Unk_00() {}

    void* unk08;
    uint32_t unk10;
    uint32_t unk14;
    void* unk18;
    BSTArrayLike unk20;
    uint32_t unk38;
    uint32_t unk3c;
    uint32_t unk40;
    void* unk48;
    void* unk50;
    uint8_t unk58;
    uint8_t unk59[7];
};

struct QuestFinderSubObject {
    uint8_t unk00[0xc];
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    void* unk18;
    void* unk20;
    void* unk28;

    QuestFinderSubObject(void* data) : unk0c(0), unk10(0), unk14(0), unk18(data), unk28(0) {}
};

// src: RTTI
class BGSStoryManagerQuestFinder : public BGSStoryManagerTreeVisitor {
public:
    BGSStoryManagerQuestFinder();
    virtual void Unk_00() {}

    QuestFinderSubObject sub60;
    QuestFinderSubObject sub90;
};

BGSStoryManagerQuestFinder::BGSStoryManagerQuestFinder()
    : sub60(&DAT_14374ac30), sub90(&DAT_14374ac28) {}
}   // namespace f4m_1407eff30

// @f4 0x1407effe0
namespace f4m_1407effe0 {
// The CursorAncestry array: a BSTArray of BGSStoryManagerTreeForm pointers with a heap allocator.
// src: PDB 1.10.155 (BSTArray<BGSStoryManagerTreeForm *,BSTArrayHeapAllocator>)
struct __declspec(align(8)) StoryManagerFormArray
{
    BSTArrayHeapAllocator allocator;  // 0x00
    BSTArrayBase base;                // 0x10
};

// BSTArrayHeapAllocator::BSTArrayHeapAllocator and BSTArrayBase::BSTArrayBase are not declared in
// BSTArray.h yet; call them by placeholder as free functions taking the object pointer.
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);  // src: PDB 1.10.155
void FUN_141b10d00(BSTArrayBase* base);                // src: PDB 1.10.155

// `vftable' of BGSStoryManagerTreeVisitor  // src: PDB 1.10.155
extern const unsigned char DAT_142d03810[];

// BGSStoryManagerTreeVisitor  // src: PDB 1.10.155
struct BGSStoryManagerTreeVisitor
{
    const void* __vftable;                // 0x00
    void* pTimer;                         // 0x08
    int iCurrentCursorDepth;              // 0x10
    void* pLastQuestParent;               // 0x18
    StoryManagerFormArray CursorAncestry; // 0x20
    unsigned int iQueryID;                // 0x38
};

// BGSStoryManagerTreeVisitor::BGSStoryManagerTreeVisitor  // src: PDB 1.10.155
BGSStoryManagerTreeVisitor* FUN_1407effe0(BGSStoryManagerTreeVisitor* thisPtr)
{
    StoryManagerFormArray* cursor = &thisPtr->CursorAncestry;
    thisPtr->pTimer = nullptr;
    thisPtr->iCurrentCursorDepth = -1;
    thisPtr->pLastQuestParent = nullptr;
    thisPtr->__vftable = DAT_142d03810;
    FUN_141b10fd0(&cursor->allocator);
    FUN_141b10d00(&cursor->base);
    thisPtr->iQueryID = 0;
    return thisPtr;
}
}   // namespace f4m_1407effe0
