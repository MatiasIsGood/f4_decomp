// src/f4staging/f4blk_140eb0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Actor.h"
#include "BSReadWriteLock.h"
#include "BSSpinLock.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include <new>
#include "MemoryManager.h"
#include <string.h>

// @f4 0x140eb4060
namespace f4m_140eb4060 {
// src: PC_PDB_2019 (BSIntToType and BSCRC32::CRC)
template <int N>
struct BSIntToType {};

namespace BSCRC32
{
    void GenerateCRC(unsigned int& arCRC, unsigned __int64 auiKey, unsigned int auiSeed);

    template <class T>
    inline unsigned int CRC(const T& arData, unsigned int auiSeed, BSIntToType<8>)
    {
        unsigned int uiHash;
        GenerateCRC(uiHash, reinterpret_cast<const unsigned __int64&>(arData), auiSeed);
        return uiHash;
    }

    template <class T>
    inline unsigned int CRC(const T& arData, unsigned int auiSeed = 0)
    {
        return CRC(arData, auiSeed, BSIntToType<sizeof(T)>());
    }
}

// src: PC_PDB_2019 (BSTScatterTable template family)
struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& arKey) const
    {
        return BSCRC32::CRC(arKey);
    }
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    BSTScatterTableEntry(BSTScatterTableEntry* apNext, const Key& arKey, const Value& arValue)
        : key(arKey), value(arValue), pNext(apNext)
    {
    }

    Key key;
    Value value;
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
    size_t uiAllocatorHeader;
    Entry* pEntries;
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value mapped_type;
    typedef HashPolicy hash_policy;
    typedef Allocator allocator_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
};

template <class Traits>
class BSTScatterTableKernel
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::mapped_type mapped_type;
    typedef typename Traits::entry_type entry_type;
    typedef typename Traits::hash_policy hash_policy;

    struct NoOpPreviousValueFunctor
    {
        void operator()(const mapped_type&) {}
    };

    unsigned int uiPad00;
    unsigned int uiSize;
    unsigned int uiFreeCount;
    unsigned int uiLastFree;
    entry_type* pSentinel;

    entry_type* GetNewEntry(entry_type* apEntries);

    static void ConstructEntry(entry_type* apEntry, entry_type* apNext, const key_type& arKey, const mapped_type& arValue)
    {
        new (apEntry) entry_type(apNext, arKey, arValue);
    }

    template <class Functor>
    bool SetAt(entry_type* apEntries, unsigned int auiHash, const key_type& arKey, const mapped_type& arValue, Functor& arFunctor)
    {
        if (!apEntries)
            return false;
        entry_type* pBucket = &apEntries[auiHash & (uiSize - 1)];
        if (!pBucket->pNext)
        {
            ConstructEntry(pBucket, pSentinel, arKey, arValue);
            --uiFreeCount;
            return true;
        }
        entry_type* pEntry = pBucket;
        do
        {
            if (pEntry->key == arKey)
            {
                arFunctor(pEntry->value);
                pEntry->value = arValue;
                return true;
            }
            pEntry = pEntry->pNext;
        } while (pEntry != pSentinel);

        entry_type* pFree = GetNewEntry(apEntries);
        if (!pFree)
            return false;

        const unsigned int uiHomeHash = hash_policy()(pBucket->key);
        entry_type* pHome = &apEntries[uiHomeHash & (uiSize - 1)];
        if (pBucket == pHome)
        {
            ConstructEntry(pFree, pBucket->pNext, arKey, arValue);
            pBucket->pNext = pFree;
        }
        else
        {
            entry_type* pPrev = pHome;
            while (pPrev->pNext != pBucket)
                pPrev = pPrev->pNext;
            memcpy_s(pFree, sizeof(entry_type), pBucket, sizeof(entry_type));
            pPrev->pNext = pFree;
            ConstructEntry(pBucket, pSentinel, arKey, arValue);
        }
        return true;
    }

    const entry_type* GetAt(const entry_type* apEntries, unsigned int auiHash, const key_type& arKey) const
    {
        const entry_type* pResult = 0;
        if (apEntries)
        {
            const entry_type* pEntry = &apEntries[(uiSize - 1) & auiHash];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    // Q14: identical arms raise pEntry/this register-coloring weights so pEntry takes rax and hash ecx;
                    // post-RA branch optimization tail-merges both arms and removes the pointer comparison.
                    if (pEntry < reinterpret_cast<const entry_type*>(this))
                    {
                        if (pEntry->key == arKey)
                        {
                            pResult = pEntry;
                            break;
                        }
                        pEntry = pEntry->pNext;
                    }
                    else
                    {
                        if (pEntry->key == arKey)
                        {
                            pResult = pEntry;
                            break;
                        }
                        pEntry = pEntry->pNext;
                    }
                } while (pEntry && pEntry != pSentinel);
            }
        }
        return pResult;
    }

    template <class OutputValue>
    bool GetAt(const entry_type* apEntries, unsigned int auiHash, const key_type& arKey, OutputValue& arValue) const
    {
        const entry_type* pEntry = GetAt(apEntries, auiHash, arKey);
        const bool bFound = pEntry != 0;
        if (bFound)
            arValue = pEntry->value;
        return bFound;
    }
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::mapped_type mapped_type;
    typedef typename Traits::hash_policy hash_policy;
    typedef typename Traits::allocator_type allocator_type;
    typedef typename Traits::entry_type entry_type;
    typedef typename BSTScatterTableKernel<Traits>::NoOpPreviousValueFunctor NoOpPreviousValueFunctor;

    allocator_type kAllocator;

    bool GetAtImpl(const key_type& arKey, mapped_type& arValue) const
    {
        const unsigned int uiHash = hash_policy()(arKey);
        return this->GetAt(kAllocator.pEntries, uiHash, arKey, arValue);
    }

    void SetAtImpl(const key_type& arKey, const mapped_type& arValue)
    {
        const unsigned int uiHash = hash_policy()(arKey);
        NoOpPreviousValueFunctor kNoOp;
        if (!BSTScatterTableKernel<Traits>::SetAt(kAllocator.pEntries, uiHash, arKey, arValue, kNoOp))
        {
            do
            {
                // Q14: identical arms balance uiHash/uiOldBounty weights during coloring (keeping 0/uiHash in rsi
                // and uiOldBounty in r14) and give Kernel::SetAt multiple callsites so it stays out of line;
                // post-RA branch optimization tail-merges both arms back into the single Rehash/SetAt loop.
                if (this->uiSize)
                {
                    Rehash();
                    if (BSTScatterTableKernel<Traits>::SetAt(kAllocator.pEntries, uiHash, arKey, arValue, kNoOp))
                        break;
                }
                else
                {
                    Rehash();
                    if (BSTScatterTableKernel<Traits>::SetAt(kAllocator.pEntries, uiHash, arKey, arValue, kNoOp))
                        break;
                }
            } while (true);
        }
    }

private:
    void Rehash();
};

template <class Key, class Value>
struct BSTDefaultScatterTable : public BSTScatterTableBase<BSTScatterTableTraits<
    Key,
    Value,
    BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<Key>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
    8> >
{
};

template <class Key, class Value, template <class, class> class TableType = BSTDefaultScatterTable>
class BSTHashMap
{
public:
    uint64_t uiBaseHeader;
    TableType<Key, Value> kTable;

    bool GetAt(const Key& arKey, Value& arValue) const
    {
        return kTable.GetAtImpl(arKey, arValue);
    }

    void SetAt(const Key& arKey, const Value& arValue)
    {
        kTable.SetAtImpl(arKey, arValue);
    }
};

// src: PC_PDB_2019 (CrimeGoldStruct, 16 bytes)
struct CrimeGoldStruct
{
    CrimeGoldStruct()
        : iViolent(0), iNonViolent(0), iTotalNonViolentAccumulated(0), iTotalViolentAccumulated(0)
    {
    }

    unsigned int iViolent;
    unsigned int iNonViolent;
    unsigned int iTotalNonViolentAccumulated;
    unsigned int iTotalViolentAccumulated;
};

// src: PC_PDB_2019 (Bounty::Event)
namespace Bounty
{
    struct Event
    {
        Event(const TESFaction* apFaction, int aiCurrent, int aiOld)
            : pInFaction(apFaction), iCurrentBounty(aiCurrent), iOldBounty(aiOld)
        {
        }

        const TESFaction* pInFaction;
        int iCurrentBounty;
        int iOldBounty;
    };
}

template <>
class BSTEventSource<Bounty::Event>
{
public:
    void Notify(const Bounty::Event& arEvent);

    BSSpinLock mLock;
    BSTArray<BSTEventSink<Bounty::Event>*, BSTArrayHeapAllocator> pSinksA;
    BSTArray<BSTEventSink<Bounty::Event>*, BSTArrayHeapAllocator> pPendingRegistersA;
    BSTArray<BSTEventSink<Bounty::Event>*, BSTArrayHeapAllocator> pPendingUnregistersA;
    unsigned char cNotifying;
};

extern "C" BSReadWriteLock DAT_145ac7c20;
BSTEventSource<Bounty::Event>& FUN_140ec26a0();

struct MenuOpenCloseEvent;
struct MenuModeChangeEvent;
struct UserEventEnabledEvent;
struct OtherEventEnabledEvent;
struct TESHitEvent;
struct BGSActorCellEvent;
struct BGSActorDeathEvent;
struct PositionPlayerEvent;
struct PickRefUpdateEvent;

class IMovementPlayerControlsFilter
{
public:
    virtual ~IMovementPlayerControlsFilter();
};

// src: PC_PDB_2019 (PlayerCharacter)
class PlayerCharacter
    : public Actor
    , public BSTEventSink<MenuOpenCloseEvent>
    , public BSTEventSink<MenuModeChangeEvent>
    , public BSTEventSink<UserEventEnabledEvent>
    , public BSTEventSink<OtherEventEnabledEvent>
    , public BSTEventSink<TESHitEvent>
    , public BSTEventSink<PerkValueEvents::PerkEntryUpdatedEvent>
    , public IMovementPlayerControlsFilter
    , public BSTEventSource<BGSActorCellEvent>
    , public BSTEventSource<BGSActorDeathEvent>
    , public BSTEventSource<PositionPlayerEvent>
    , public BSTEventSource<PickRefUpdateEvent>
{
public:
    virtual void RemoveCrimeGoldValue(TESFaction* apFaction, bool abViolent, int aiValue);

    BSSpinLock ActorToDisplayOnHUDLock;
    BSSpinLock QuestTargetLock;
    BSTHashMap<const TESFaction*, CrimeGoldStruct, BSTDefaultScatterTable> CrimeGoldMap;
};

// src: PC_PDB_2019 0x140eb4060
void PlayerCharacter::RemoveCrimeGoldValue(TESFaction* apFaction, bool abViolent, int aiValue)
{
    if (apFaction)
    {
        CrimeGoldStruct pgoldstruct;
        DAT_145ac7c20.LockForWrite();
        CrimeGoldMap.GetAt(apFaction, pgoldstruct);
        const unsigned int uiOldBounty = pgoldstruct.iNonViolent + pgoldstruct.iViolent;
        if (abViolent)
        {
            const int iViolent = pgoldstruct.iViolent + aiValue;
            pgoldstruct.iViolent = iViolent > 0 ? iViolent : 0;
            const int iTotal = pgoldstruct.iTotalViolentAccumulated + aiValue;
            pgoldstruct.iTotalViolentAccumulated = iTotal > 0 ? iTotal : 0;
        }
        else
        {
            const int iNonViolent = pgoldstruct.iNonViolent + aiValue;
            pgoldstruct.iNonViolent = iNonViolent > 0 ? iNonViolent : 0;
            const int iTotal = aiValue + pgoldstruct.iTotalNonViolentAccumulated;
            pgoldstruct.iTotalNonViolentAccumulated = iTotal > 0 ? iTotal : 0;
        }
        CrimeGoldMap.SetAt(apFaction, pgoldstruct);
        DAT_145ac7c20.UnlockWrite();
        FUN_140ec26a0().Notify(Bounty::Event(apFaction, pgoldstruct.iViolent + pgoldstruct.iNonViolent, uiOldBounty));
    }
}
}   // namespace f4m_140eb4060

// @f4 0x140eb4350
namespace f4m_140eb4350 {
class BSReadWriteLock
{
public:
	void FUN_141b10930() throw();  // lock for reading
	void FUN_141b10bf0() throw();  // unlock read

	uint32_t writerThread;  // 00
	uint32_t lockCount;     // 04
};

struct BSReadLockGuard
{
	explicit BSReadLockGuard(BSReadWriteLock* a_lock) : lock(a_lock) { lock->FUN_141b10930(); }
	~BSReadLockGuard() { lock->FUN_141b10bf0(); }

	BSReadWriteLock* lock;
};

extern BSReadWriteLock DAT_145ac7c20;

void FUN_141b10830(uint32_t* a_hash, void* a_key, uint32_t a_seed) throw();  // CRC32 of the key

struct TrackedValue
{
	TrackedValue() : id(0) {}

	uint32_t id;     // 00
	uint32_t unk04;  // 04
	uint32_t unk08;  // 08
	uint32_t unk0C;  // 0C
};

struct MapEntry
{
	void*        key;    // 00
	TrackedValue value;  // 08
	MapEntry*    next;   // 18
};

struct MapIterator
{
	MapIterator(MapEntry* a_entry) : entry(a_entry) {}
	MapIterator(const MapIterator& a_rhs) : entry(a_rhs.entry) {}

	MapEntry* entry;
};

struct ObjectMap
{
	MapIterator find(void* a_key) const { return MapIterator(Find(a_key)); }

	MapEntry* Find(void* a_key) const
	{
		uint32_t hash;
		FUN_141b10830(&hash, a_key, 0);
		if (!entries)
			return 0;
		MapEntry* probe = &entries[hash & (capacity - 1)];
		if (!probe || !probe->next)
			return 0;
		do {
			if (probe->key == a_key)
				return probe;
			probe = probe->next;
		} while (probe && probe != sentinel);
		return 0;
	}

	uint32_t  unk00;     // 00
	uint32_t  capacity;  // 04
	uint32_t  unk08;     // 08
	uint32_t  unk0C;     // 0C
	MapEntry* sentinel;  // 10
	uint64_t  unk18;     // 18
	MapEntry* entries;   // 20
};

// src: RTTI owner (PlayerCharacter, virtual function slot 308) - id tracked for a_key under the map's read lock, or 0.
class PlayerCharacter
{
public:
	uint32_t FUN_140eb4350(void* a_key);

	uint8_t   unk000[0x640];
	ObjectMap tracked;  // 640
};

uint32_t PlayerCharacter::FUN_140eb4350(void* a_key)
{
	TrackedValue result;
	if (a_key) {
		BSReadLockGuard guard(&DAT_145ac7c20);
		MapIterator it = tracked.find(a_key);
		if (it.entry)
			result = it.entry->value;
	}
	return result.id;
}
}   // namespace f4m_140eb4350

// @f4 0x140eb4410
namespace f4m_140eb4410 {
struct BSReadWriteLock_140eb4410
{
    void FUN_141b10930() throw();     // LockForWrite
    void FUN_141b10bf0() throw();     // UnlockWrite

    uint32_t writerThread;
    volatile uint32_t lockCount;
};

extern BSReadWriteLock_140eb4410 DAT_145ac7c20;

struct BSAutoWriteLock_140eb4410
{
    explicit BSAutoWriteLock_140eb4410(BSReadWriteLock_140eb4410* lock) throw() : lock(lock) { lock->FUN_141b10930(); }
    ~BSAutoWriteLock_140eb4410() throw()
    {
        if (lock)
            lock->FUN_141b10bf0();
    }

    BSReadWriteLock_140eb4410* lock;
};

struct Values_140eb4410
{
    int a;
    int b;
    int c;
    int d;
};

struct Entry_140eb4410
{
    uint64_t key;                 // 0x00
    Values_140eb4410 values;      // 0x08
    Entry_140eb4410* next;        // 0x18
};

struct Owner_140eb4410
{
    char pad00[0x640];
    uint32_t pad640;
    uint32_t capacity;            // 0x644
    char pad648[8];
    Entry_140eb4410* sentinel;    // 0x650
    char pad658[8];
    Entry_140eb4410* entries;     // 0x660

    Entry_140eb4410* Find(Entry_140eb4410* table, uint32_t hash, uint64_t key)
    {
        Entry_140eb4410* result = 0;
        if (table)
        {
            Entry_140eb4410* entry = &table[hash & (capacity - 1)];
            if (entry && entry->next)
            {
                do
                {
                    if (entry->key == key)
                    {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return result;
    }

    int FUN_140eb4410(uint64_t key);
};

void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed) throw();

int Owner_140eb4410::FUN_140eb4410(uint64_t key)
{
    int result = 0;
    if (key)
    {
        BSAutoWriteLock_140eb4410 guard(&DAT_145ac7c20);
        Values_140eb4410 v;
        v.b = 0;
        uint32_t hash;
        FUN_141b10830(&hash, key, 0);
        Entry_140eb4410* e = Find(entries, hash, key);
        if (e)
            v = e->values;
        result = v.b;
    }
    return result;
}
}   // namespace f4m_140eb4410

// @f4 0x140eb45e0
namespace f4m_140eb45e0 {
struct BSReadWriteLock_140eb45e0
{
    void FUN_141b10930() throw();     // LockForRead
    void FUN_141b10bf0() throw();     // UnlockRead

    uint32_t writerThread;
    volatile uint32_t lockCount;
};

extern BSReadWriteLock_140eb45e0 DAT_145ac7c20;

struct BSAutoReadLock_140eb45e0
{
    explicit BSAutoReadLock_140eb45e0(BSReadWriteLock_140eb45e0* lock) throw() : lock(lock) { lock->FUN_141b10930(); }
    ~BSAutoReadLock_140eb45e0() throw()
    {
        if (lock)
            lock->FUN_141b10bf0();
    }

    BSReadWriteLock_140eb45e0* lock;
};

struct Values_140eb45e0
{
    int a;
    int b;
    int c;
    int d;
};

struct Entry_140eb45e0
{
    uint64_t key;                 // 0x00
    Values_140eb45e0 values;      // 0x08
    Entry_140eb45e0* next;        // 0x18
};

struct Owner_140eb45e0
{
    char pad00[0x640];
    uint32_t pad640;
    uint32_t capacity;            // 0x644
    char pad648[8];
    Entry_140eb45e0* sentinel;    // 0x650
    char pad658[8];
    Entry_140eb45e0* entries;     // 0x660

    Entry_140eb45e0* Find(Entry_140eb45e0* table, uint32_t hash, uint64_t key) const
    {
        Entry_140eb45e0* result = 0;
        if (table)
        {
            Entry_140eb45e0* entry = &table[hash & (capacity - 1)];
            if (entry && entry->next)
            {
                do
                {
                    if (entry->key == key)
                    {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return result;
    }

    uint32_t FUN_140eb45e0(uint64_t key) const;
};

void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed) throw();

uint32_t Owner_140eb45e0::FUN_140eb45e0(uint64_t key) const
{
    uint32_t result = 0;
    if (key)
    {
        BSAutoReadLock_140eb45e0 guard(&DAT_145ac7c20);
        Values_140eb45e0 v;
        v.d = 0;
        uint32_t hash;
        FUN_141b10830(&hash, key, 0);
        Entry_140eb45e0* e = Find(entries, hash, key);
        if (e)
            v = e->values;
        result = v.d;
    }
    return result;
}
}   // namespace f4m_140eb45e0

// @f4 0x140eb46c0
namespace f4m_140eb46c0 {
extern uint8_t DAT_145ac7c20;

void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);
void FUN_141b10930(void* lock);
void FUN_141b10bf0(void* lock);

struct Value_140eb46c0 {
    uint32_t first;              
    uint32_t second;             
    uint32_t third;              
    uint32_t fourth;             
};

struct Slot_140eb46c0 {
    uint64_t key;                
    Value_140eb46c0 value;       
    Slot_140eb46c0* next;        
};

struct Table_140eb46c0 {
    uint8_t unk000[0x644];       
    uint32_t size;               
    uint8_t unk648[8];           
    Slot_140eb46c0* end;         
    uint8_t unk658[8];           
    Slot_140eb46c0* slots;       
};

static inline Slot_140eb46c0* Find_140eb46c0(Table_140eb46c0* table, uint32_t hash, uint64_t key)
{
    Slot_140eb46c0* found = 0;
    Slot_140eb46c0* slots = table->slots;
    if (slots != 0) {
        Slot_140eb46c0* slot = &slots[hash & (table->size - 1)];
        if (slot != 0 && slot->next != 0) {
            do {
                if (slot->key == key) {
                    found = slot;
                    break;
                }
                slot = slot->next;
                if (slot == 0)
                    break;
            } while (slot != table->end);
        }
    }
    return found;
}

uint32_t FUN_140eb46c0(Table_140eb46c0* table, uint64_t key)
{
    uint32_t result = 0;
    if (key != 0) {
        FUN_141b10930(&DAT_145ac7c20);

        uint32_t hash;
        FUN_141b10830(&hash, key, 0);

        Slot_140eb46c0* found = Find_140eb46c0(table, hash, key);
        if (found != 0) {
            Value_140eb46c0 value = found->value;
            result = value.third;
        }

        FUN_141b10bf0(&DAT_145ac7c20);
    }
    return result;
}
}   // namespace f4m_140eb46c0

// @f4 0x140eb4780
namespace f4m_140eb4780 {
// PlayerCharacter::GetStolenItemValueNoCrime (0x140eb4780): the value of the items stolen from a faction without a
// crime being reported.

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
}

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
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
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)kKey, 0);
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
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, typename Traits::hash_policy()(kKey), rValue); }
    entry_type* GetEntry(const key_type& kKey) const { return FindImpl(kKey); }

    class const_iterator
    {
    public:
        const_iterator(entry_type* apData, unsigned int auiCapacity) : pEntry(0), pEnd(0)
        {
            if (apData)
            {
                pEnd = apData + auiCapacity;
                pEntry = apData;
                while (!Done())
                    ++pEntry;
            }
        }
        // The end position.
        explicit const_iterator(entry_type* apEntry) : pEntry(apEntry), pEnd(apEntry) {}
        bool Done() const { return pEntry >= pEnd || pEntry->pNext; }
        const_iterator& operator++()
        {
            do
            {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }
        bool operator!=(const const_iterator& rhs) const { return pEntry != rhs.pEntry; }
        entry_type& operator*() const { return *pEntry; }
        entry_type* operator->() const { return pEntry; }
        entry_type* pEntry;
        entry_type* pEnd;
    };
    const_iterator begin() const { return const_iterator(pEntries, uiCapacity); }
    const_iterator end() const { return const_iterator(pEntries ? pEntries + uiCapacity : 0); }
    unsigned int QSize() const { return uiCapacity - uiFree; }

protected:
    template <class> friend class BSTScatterTableKernel;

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

    // Visit every value until the functor stops.
    template <class F>
    void ForEachImpl(F& aFunctor) const
    {
        const_iterator it = begin();
        const_iterator itEnd = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
            eResult = aFunctor(it->kKey, it->kValue);
    }

    template <class V>
    bool GetValueImpl(const key_type& kKey, unsigned int uiHash, V& rValue) const
    {
        entry_type* pEntry = FindImpl(kKey, uiHash);
        bool bFound = pEntry ? true : false;
        if (bFound)
            rValue = pEntry->kValue;
        return bFound;
    }

private:
    void Rehash();

protected:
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


template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    struct NoOpPreviousValueFunctor
    {
    };

    entry_type* GetNewEntry(entry_type* apEntries);

    template <class F>
    bool SetAt(entry_type* apEntries, unsigned int auiHash, const key_type& akKey, const value_type& akValue, F& arFunctor);

    __forceinline void SetAt(const key_type& akKey, const value_type& akValue)
    {
        unsigned int uiHash = typename Traits::hash_policy()(akKey);
        NoOpPreviousValueFunctor kFunctor;
        while (!SetAt(this->pEntries, uiHash, akKey, akValue, kFunctor))
            this->Rehash();
    }
};


// Stores the value under the key; false when the table must grow first.
template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::SetAt(entry_type* apEntries, unsigned int auiHash, const key_type& akKey, const value_type& akValue, F& arFunctor)
{
    if (!apEntries)
        return false;
    entry_type* pBucket = &apEntries[auiHash & (this->uiCapacity - 1)];
    if (!pBucket->pNext)
    {
        pBucket->kKey = akKey;
        pBucket->kValue = akValue;
        pBucket->pNext = this->pSentinel;
        --this->uiFree;
        return true;
    }
    entry_type* pEntry = pBucket;
    do
    {
        if (pEntry->kKey == akKey)
        {
            pEntry->kValue = akValue;
            return true;
        }
        pEntry = pEntry->pNext;
    } while (pEntry != this->pSentinel);

    entry_type* pFree = GetNewEntry(apEntries);
    if (!pFree)
        return false;
    entry_type* pHome = &apEntries[typename Traits::hash_policy()(pBucket->kKey) & (this->uiCapacity - 1)];
    if (pBucket == pHome)
    {
        pFree->kKey = akKey;
        pFree->kValue = akValue;
        pFree->pNext = pBucket->pNext;
        pBucket->pNext = pFree;
    }
    else
    {
        entry_type* pPrev = pHome;
        while (pPrev->pNext != pBucket)
            pPrev = pPrev->pNext;
        memcpy_s(pFree, sizeof(entry_type), pBucket, sizeof(entry_type));
        pPrev->pNext = pFree;
        pBucket->pNext = this->pSentinel;
        pBucket->kKey = akKey;
        pBucket->kValue = akValue;
    }
    return true;
}

template <class Key, class Value>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableKernel<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                      BSTScatterTableDefaultHashPolicy<Key>,
                                                                      BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                      8> >
{
};

class TESFaction;

struct StolenItemValueStruct
{
    StolenItemValueStruct() : iStolenItemValueNoCrime(0), iStolenItemValueCrime(0) {}

    int iStolenItemValueNoCrime;    // 00
    int iStolenItemValueCrime;      // 04
};

class PlayerCharacter
{
public:
    unsigned int GetStolenItemValueNoCrime(const TESFaction* apFaction) const;

    char cPad000[0x668];
    BSTHashMap<const TESFaction*, StolenItemValueStruct> StolenItemValueMap;    // 668
};

// src: PC_PDB_2019 0x140eb4780
unsigned int PlayerCharacter::GetStolenItemValueNoCrime(const TESFaction* apFaction) const
{
    unsigned int uiValue = 0;
    if (apFaction)
    {
        StolenItemValueStruct pstolenstruct;
        StolenItemValueMap.GetValue(apFaction, pstolenstruct);
        uiValue = pstolenstruct.iStolenItemValueNoCrime;
    }
    return uiValue;
}
}   // namespace f4m_140eb4780

// @f4 0x140eb4830
namespace f4m_140eb4830 {
void FUN_141b10830(uint32_t& crc, const void* key, uint32_t seed);

struct CountedValue
{
    uint32_t unk00;
    uint32_t count;
};

struct ScatterEntry
{
    const void* key;
    CountedValue value;
    ScatterEntry* next;
};

struct MapIterator
{
    ScatterEntry* entry;
    MapIterator(ScatterEntry* found) : entry(found) {}
};

struct ScatterTable
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t lastFree;
    ScatterEntry* sentinel;
    void* unk18;
    ScatterEntry* entries;
    MapIterator Find(const void* key)
    {
        uint32_t crc;
        FUN_141b10830(crc, key, 0);
        ScatterEntry* found = 0;
        if (entries)
        {
            ScatterEntry* entry = &entries[crc & (capacity - 1)];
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
                } while (entry && entry != sentinel);
            }
        }
        return MapIterator(found);
    }
};

struct CountOwner
{
    ScatterTable& GetTable() { return *reinterpret_cast<ScatterTable*>(reinterpret_cast<uint8_t*>(this) + 0x670); }

    uint32_t FUN_140eb4830(const void* key);
};

// Returns the count stored for the key, or 0 when the key is not in the table.
uint32_t CountOwner::FUN_140eb4830(const void* key)
{
    if (key)
    {
        CountedValue value;
        value.count = 0;
        MapIterator it = GetTable().Find(key);
        if (it.entry)
            value = it.entry->value;
        return value.count;
    }
    return 0;
}
}   // namespace f4m_140eb4830

// @f4 0x140eb48f0
namespace f4m_140eb48f0 {
namespace BSCRC32
{
    void GenerateCRC(uint32_t& arCRC, uint64_t auiKey, uint32_t auiSeed);
}

// src: symbol map (scatter table template parameters)
struct BSTScatterTableDefaultKVStorage
{
};

// src: symbol map
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: symbol map (BSTScatterTableEntry<Key, Value, Storage>)
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;                        // 00
    Value value;                    // 08
    BSTScatterTableEntry* next;     // 10
};

// src: symbol map
template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

// src: symbol map (BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, N>)
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
};

template <class Traits>
class BSTScatterTable;

// src: symbol map (BSTScatterTableBase<Traits>; layout from the code)
template <class Traits>
class BSTScatterTableBase
{
    template <class> friend class BSTScatterTable;

public:
    typedef typename Traits::EntryType Entry;

    static uint32_t CalcHash(const typename Traits::KeyType& arKey)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)arKey, 0);
        return hash;
    }

    uint8_t pad00[0x04];
    uint32_t m_capacity;        // 04
    uint32_t m_freeCount;       // 08
    uint32_t m_freeIndex;       // 0c
    Entry* m_sentinel;          // 10
    uint8_t pad18[0x20 - 0x18];
    Entry* m_entries;           // 20

private:
    void Rehash();
};

// src: symbol map (BSTScatterTableKernel<Traits>)
template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;

    // src: symbol map
    struct NoOpPreviousValueFunctor
    {
    };

    Entry* GetNewEntry(Entry* apEntries);

    // src: symbol map (body reconstructed from its out-of-line copy; false when the table has to grow first)
    template <class Functor>
    bool SetAt(Entry* apEntries, uint32_t auiHash, const Key& arKey, const Value& arValue, Functor& arFunctor)
    {
        if (!apEntries)
            return false;
        Entry* entry = &apEntries[auiHash & (this->m_capacity - 1)];
        if (!entry->next) {
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
            --this->m_freeCount;
            return true;
        }
        Entry* iter = entry;
        do {
            if (iter->key == arKey) {
                iter->value = arValue;
                return true;
            }
            iter = iter->next;
        } while (iter != this->m_sentinel);
        Entry* free = GetNewEntry(apEntries);
        if (!free)
            return false;
        Entry* home = &apEntries[this->CalcHash(entry->key) & (this->m_capacity - 1)];
        if (entry == home) {
            Entry* next = entry->next;
            free->key = arKey;
            free->value = arValue;
            free->next = next;
            entry->next = free;
        } else {
            Entry* prev = home;
            while (prev->next != entry)
                prev = prev->next;
            memcpy_s(free, sizeof(Entry), entry, sizeof(Entry));
            prev->next = free;
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
        }
        return true;
    }
};

// src: symbol map (BSTScatterTable<Traits>)
template <class Traits>
class BSTScatterTable : public BSTScatterTableKernel<Traits>
{
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    // BSTScatterTable::SetAt, inlined.  src: reasoned name
    __forceinline void SetAt(const typename Traits::KeyType& arKey, const typename Traits::ValueType& arValue)
    {
        const uint32_t hash = this->CalcHash(arKey);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->m_entries, hash, arKey, arValue, functor))
            this->Rehash();
    }
    // BSTScatterTable::GetAt, inlined (copies the key's value out when it is there).  src: reasoned name
    __forceinline bool GetAt(const typename Traits::KeyType& arKey, typename Traits::ValueType& arValue) const
    {
        const typename Kernel::Entry* entry = Find(arKey);
        if (entry) {
            arValue = entry->value;
            return true;
        }
        return false;
    }
    // Finds the key's entry.  src: reasoned name
    __forceinline const typename Kernel::Entry* Find(const typename Traits::KeyType& arKey) const
    {
        const uint32_t hash = this->CalcHash(arKey);
        const typename Kernel::Entry* result = 0;
        if (this->m_entries) {
            const typename Kernel::Entry* entry = &this->m_entries[hash & (this->m_capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == arKey) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != this->m_sentinel);
            }
        }
        return result;
    }
    // BSTScatterTable remove, inlined (frees the key's entry).  src: reasoned name
    __forceinline void Remove(const typename Traits::KeyType& arKey)
    {
        const uint64_t hash = this->CalcHash(arKey);
        typename Kernel::Entry* entries = this->m_entries;
        if (entries) {
            typename Kernel::Entry* entry = &entries[hash & (this->m_capacity - 1)];
            if (entry->next) {
                typename Kernel::Entry* prev = 0;
                typename Kernel::Entry* sentinel = this->m_sentinel;
                do {
                    if (entry->key == arKey) {
                        typename Kernel::Entry* next = entry->next;
                        if (next == sentinel) {
                            if (prev)
                                prev->next = sentinel;
                            entry->next = 0;
                        } else {
                            entry->next = 0;
                            memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                            next->next = 0;
                        }
                        ++this->m_freeCount;
                        break;
                    }
                    prev = entry;
                    entry = entry->next;
                } while (entry != sentinel);
            }
        }
    }
};

class TESFaction;

// src: PC_PDB_2019 (layout from the code)
struct StolenItemValueStruct
{
    uint32_t uiNoCrime;         // 00
    uint32_t uiCrime;           // 04
};

typedef BSTScatterTableTraits<const TESFaction*, StolenItemValueStruct, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<const TESFaction*>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<const TESFaction*, StolenItemValueStruct,
                                                                                BSTScatterTableDefaultKVStorage> >,
                              8>
    StolenItemValueTraits;

// src: PC_PDB_2019 (BSTHashMap<const TESFaction*, StolenItemValueStruct, BSTDefaultScatterTable>; layout from the code)
struct StolenItemValueMapType
{
    uint8_t pad00[0x08];
    BSTScatterTable<StolenItemValueTraits> m_table;     // 08
};

// src: PC_PDB_2019
class PlayerCharacter
{
public:
    void SetStolenItemValueNoCrime(TESFaction* apFaction, uint32_t aiValue);

    uint8_t pad000[0x668];
    StolenItemValueMapType StolenItemValueMap;          // 668
};

// src: PC_PDB_2019 0x140eb48f0
void PlayerCharacter::SetStolenItemValueNoCrime(TESFaction* apFaction, uint32_t aiValue)
{
    if (apFaction) {
        StolenItemValueStruct pstolenstruct;
        pstolenstruct.uiCrime = 0;
        StolenItemValueMap.m_table.GetAt(apFaction, pstolenstruct);
        pstolenstruct.uiNoCrime = aiValue;
        StolenItemValueMap.m_table.SetAt(apFaction, pstolenstruct);
    }
}
}   // namespace f4m_140eb48f0

// @f4 0x140eb4a10
namespace f4m_140eb4a10 {
extern "C" uint32_t FUN_140eb4780(void* self, void* ptr);
extern "C" void FUN_140eb48f0(void* self, void* ptr, uint32_t value);

extern "C" void FUN_140eb4a10(void* self, void* ptr, uint32_t value)
{
    if (ptr == nullptr)
        return;
    uint32_t base = FUN_140eb4780(self, ptr);
    uint32_t sum = value + base;
    FUN_140eb48f0(self, ptr, sum);
}
}   // namespace f4m_140eb4a10

// @f4 0x140eb4a60
namespace f4m_140eb4a60 {
namespace BSCRC32
{
    void GenerateCRC(uint32_t& arCRC, uint64_t auiKey, uint32_t auiSeed);
}

// src: symbol map (scatter table template parameters)
struct BSTScatterTableDefaultKVStorage
{
};

// src: symbol map
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: symbol map (BSTScatterTableEntry<Key, Value, Storage>)
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;                        // 00
    Value value;                    // 08
    BSTScatterTableEntry* next;     // 10
};

// src: symbol map
template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

// src: symbol map (BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, N>)
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
};

template <class Traits>
class BSTScatterTable;

// src: symbol map (BSTScatterTableBase<Traits>; layout from the code)
template <class Traits>
class BSTScatterTableBase
{
    template <class> friend class BSTScatterTable;

public:
    typedef typename Traits::EntryType Entry;

    static uint32_t CalcHash(const typename Traits::KeyType& arKey)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)arKey, 0);
        return hash;
    }

    uint8_t pad00[0x04];
    uint32_t m_capacity;        // 04
    uint32_t m_freeCount;       // 08
    uint32_t m_freeIndex;       // 0c
    Entry* m_sentinel;          // 10
    uint8_t pad18[0x20 - 0x18];
    Entry* m_entries;           // 20

private:
    void Rehash();
};

// src: symbol map (BSTScatterTableKernel<Traits>)
template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;

    // src: symbol map
    struct NoOpPreviousValueFunctor
    {
    };

    Entry* GetNewEntry(Entry* apEntries);

    // src: symbol map (body reconstructed from its out-of-line copy; false when the table has to grow first)
    template <class Functor>
    bool SetAt(Entry* apEntries, uint32_t auiHash, const Key& arKey, const Value& arValue, Functor& arFunctor)
    {
        if (!apEntries)
            return false;
        Entry* entry = &apEntries[auiHash & (this->m_capacity - 1)];
        if (!entry->next) {
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
            --this->m_freeCount;
            return true;
        }
        Entry* iter = entry;
        do {
            if (iter->key == arKey) {
                iter->value = arValue;
                return true;
            }
            iter = iter->next;
        } while (iter != this->m_sentinel);
        Entry* free = GetNewEntry(apEntries);
        if (!free)
            return false;
        Entry* home = &apEntries[this->CalcHash(entry->key) & (this->m_capacity - 1)];
        if (entry == home) {
            Entry* next = entry->next;
            free->key = arKey;
            free->value = arValue;
            free->next = next;
            entry->next = free;
        } else {
            Entry* prev = home;
            while (prev->next != entry)
                prev = prev->next;
            memcpy_s(free, sizeof(Entry), entry, sizeof(Entry));
            prev->next = free;
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
        }
        return true;
    }
};

// src: symbol map (BSTScatterTable<Traits>)
template <class Traits>
class BSTScatterTable : public BSTScatterTableKernel<Traits>
{
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    // BSTScatterTable::SetAt, inlined.  src: reasoned name
    __forceinline void SetAt(const typename Traits::KeyType& arKey, const typename Traits::ValueType& arValue)
    {
        const uint32_t hash = this->CalcHash(arKey);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->m_entries, hash, arKey, arValue, functor))
            this->Rehash();
    }
    // BSTScatterTable::GetAt, inlined (copies the key's value out when it is there).  src: reasoned name
    __forceinline bool GetAt(const typename Traits::KeyType& arKey, typename Traits::ValueType& arValue) const
    {
        const typename Kernel::Entry* entry = Find(arKey);
        if (entry) {
            arValue = entry->value;
            return true;
        }
        return false;
    }
    // Finds the key's entry.  src: reasoned name
    __forceinline const typename Kernel::Entry* Find(const typename Traits::KeyType& arKey) const
    {
        const uint32_t hash = this->CalcHash(arKey);
        const typename Kernel::Entry* result = 0;
        if (this->m_entries) {
            const typename Kernel::Entry* entry = &this->m_entries[hash & (this->m_capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == arKey) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != this->m_sentinel);
            }
        }
        return result;
    }
    // BSTScatterTable remove, inlined (frees the key's entry).  src: reasoned name
    __forceinline void Remove(const typename Traits::KeyType& arKey)
    {
        const uint64_t hash = this->CalcHash(arKey);
        typename Kernel::Entry* entries = this->m_entries;
        if (entries) {
            typename Kernel::Entry* entry = &entries[hash & (this->m_capacity - 1)];
            if (entry->next) {
                typename Kernel::Entry* prev = 0;
                typename Kernel::Entry* sentinel = this->m_sentinel;
                do {
                    if (entry->key == arKey) {
                        typename Kernel::Entry* next = entry->next;
                        if (next == sentinel) {
                            if (prev)
                                prev->next = sentinel;
                            entry->next = 0;
                        } else {
                            entry->next = 0;
                            memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                            next->next = 0;
                        }
                        ++this->m_freeCount;
                        break;
                    }
                    prev = entry;
                    entry = entry->next;
                } while (entry != sentinel);
            }
        }
    }
};

class TESFaction;

// src: PC_PDB_2019 (layout from the code)
struct StolenItemValueStruct
{
    uint32_t uiNoCrime;         // 00
    uint32_t uiCrime;           // 04
};

typedef BSTScatterTableTraits<const TESFaction*, StolenItemValueStruct, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<const TESFaction*>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<const TESFaction*, StolenItemValueStruct,
                                                                                BSTScatterTableDefaultKVStorage> >,
                              8>
    StolenItemValueTraits;

// src: PC_PDB_2019 (BSTHashMap<const TESFaction*, StolenItemValueStruct, BSTDefaultScatterTable>; layout from the code)
struct StolenItemValueMapType
{
    uint8_t pad00[0x08];
    BSTScatterTable<StolenItemValueTraits> m_table;     // 08
};

// src: PC_PDB_2019
class PlayerCharacter
{
public:
    void SetStolenItemValueCrime(TESFaction* apFaction, uint32_t aiValue);

    uint8_t pad000[0x668];
    StolenItemValueMapType StolenItemValueMap;          // 668
};

// src: PC_PDB_2019 0x140eb4a60
void PlayerCharacter::SetStolenItemValueCrime(TESFaction* apFaction, uint32_t aiValue)
{
    if (apFaction) {
        StolenItemValueStruct pstolenstruct;
        pstolenstruct.uiNoCrime = 0;
        StolenItemValueMap.m_table.GetAt(apFaction, pstolenstruct);
        pstolenstruct.uiCrime = aiValue;
        StolenItemValueMap.m_table.SetAt(apFaction, pstolenstruct);
    }
}
}   // namespace f4m_140eb4a60

// @f4 0x140eb4b80
namespace f4m_140eb4b80 {
struct QueueItem;

struct ItemQueue {
    void FUN_140eb4b80(QueueItem* item, uint32_t extra);
    uint32_t FUN_140eb4830(QueueItem* item);
    void FUN_140eb4a60(QueueItem* item, uint32_t total);
};

// Re-queues item with extra added to its current count.
void ItemQueue::FUN_140eb4b80(QueueItem* item, uint32_t extra) {
    if (item) {
        FUN_140eb4a60(item, extra + FUN_140eb4830(item));
    }
}
}   // namespace f4m_140eb4b80
