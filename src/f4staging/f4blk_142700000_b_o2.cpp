// src/f4staging/f4blk_142700000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <string.h>

// @f4 0x14270b5d0
namespace f4m_14270b5d0 {
// src: PC_PDB_2019 0x14270b5d0

class BSFixedString
{
public:
    BSFixedString();
    BSFixedString(BSFixedString const&);
    ~BSFixedString();
    BSFixedString& operator=(BSFixedString const&);
    BSFixedString& operator=(char const*);
    const char* QString() const;

    void* data;
};

struct MessageSink
{
    void** vtable;
};

struct ErrorLogger
{
    const char* fileName;
    unsigned int lineNumber;
    char pad0c[4];
    MessageSink* sink;
    unsigned int severity;
};

extern "C"
{
    int FUN_1400431d0(char*, size_t, char const*, ...);
    extern BSFixedString DAT_14671e730;
    extern BSFixedString DAT_14671e738;
    extern BSFixedString DAT_14671e740;
    extern BSFixedString DAT_14671e748;
    extern BSFixedString DAT_14671e750;
}

void FUN_14270b5d0(ErrorLogger* logger, BSFixedString* arsMessage) throw()
{
    char messageBuffer[0x400];
    BSFixedString severityString;

    switch (logger->severity)
    {
    case 0: severityString = DAT_14671e730; break;
    case 1: severityString = DAT_14671e740; break;
    case 2: severityString = DAT_14671e738; break;
    case 3: severityString = DAT_14671e748; break;
    case 4: severityString = DAT_14671e750; break;
    }

    BSFixedString errMessage;
    MessageSink* sink = logger->sink;
    ((void (*)(MessageSink*, BSFixedString&))sink->vtable[1])(sink, errMessage);

    const char* errText = errMessage.QString();
    const char* severityText = severityString.QString();
    FUN_1400431d0(messageBuffer, 0x400, "%s(%u) : %s: %s",
                  logger->fileName, logger->lineNumber, severityText, errText);
    *arsMessage = messageBuffer;
}
}   // namespace f4m_14270b5d0

// @f4 0x14270b730
namespace f4m_14270b730 {
// The arguments of the report: how many items and where they start.
struct MessageArgs
{
    uint32_t count;      // 0x00
    uint32_t pad;        // 0x04
    void* items;         // 0x08
};

// The error message handed to the reporter: its vtable and the object it belongs to.
struct CachedErrorMessage
{
    const void* vtable;  // 0x00
    void* owner;         // 0x08
};

// A scratch object that lives for the duration of the report.
struct Scratch
{
    uint64_t first;
    uint64_t second;
};

extern const char DAT_14307b798;

void FUN_141b41ca0(Scratch* scratch);
void FUN_141b41e60(Scratch* scratch);
void FUN_14270a8f0(void* items, CachedErrorMessage* message, uint32_t count);

// Reports the message list through a cached error message object.
void FUN_14270b730(void* owner, MessageArgs* args)
{
    CachedErrorMessage message;
    message.vtable = &DAT_14307b798;
    message.owner = owner;
    Scratch scratch;
    FUN_141b41ca0(&scratch);
    FUN_14270a8f0(args->items, &message, args->count);
    FUN_141b41e60(&scratch);
}
}   // namespace f4m_14270b730

// @f4 0x14270b780
namespace f4m_14270b780 {
// The dispatch-table pointer of the cached-error-message helper for the lambda in this unit.
extern void* DAT_14307b7b0;

// The argument record: a size dword and the receiving object.
struct Args {
    unsigned int field00;    // +0x00
    void* field08;           // +0x08
};

// The cached-error-message wrapper: dispatch table plus the entry it reports on.
struct CachedErrorMessageImpl {
    void* vfptr;             // +0x00
    void* owner;             // +0x08
};

// The message-queue member constructed and destroyed by the helpers.
struct Local2 {
    void* field00;           // +0x00
    void* field08;           // +0x08
};

void FUN_141b41ca0(void* dst);
void FUN_14270a8f0(void* receiver, CachedErrorMessageImpl* message, unsigned int size);
void FUN_141b41e60(void* dst);

// Prepares the cached-error-message wrapper for this entry, hands it to the message
// dispatcher together with the argument record's payload, and tears the queue member down.
void FUN_14270b780(void* self, Args* arg2) {
    CachedErrorMessageImpl cemi;
    cemi.vfptr = &DAT_14307b7b0;
    cemi.owner = self;
    Local2 local2;
    FUN_141b41ca0(&local2);
    FUN_14270a8f0(arg2->field08, &cemi, arg2->field00);
    FUN_141b41e60(&local2);
}
}   // namespace f4m_14270b780

// @f4 0x14270b800
namespace f4m_14270b800 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_14270b800(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14270b800

// @f4 0x14270b850
namespace f4m_14270b850 {
struct BSTEventSinkBSScript_LogEvent;  // BSTEventSink<BSScript::LogEvent>

// BSTArray<BSTEventSink<BSScript::LogEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSScript_LogEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find(BSTEventSinkBSScript_LogEventPtrArray& array, BSTEventSinkBSScript_LogEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBSScript_LogEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14270b850

// @f4 0x14270b8d0
namespace f4m_14270b8d0 {
// BSTScatterTableBase<..uint, ErrorLogger::PerThreadErrorCounts..>::ForEachImpl<BSScript::ErrorLogger::TotalErrorFunctor>
// src: PC_PDB_2019 0x14270b8d0

namespace BSContainer
{
	enum ForEachResult
	{
		kStop = 0,
		kContinue = 1
	};
}

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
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
	unsigned __int64 uiPad;
	Entry* pEntries;
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
	typedef Key KeyType;
	typedef Value ValueType;
	typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
	typedef Allocator AllocatorType;
};

template <class Traits>
class BSTScatterTableBase
{
public:
	typedef typename Traits::EntryType Entry;

	static bool IsFreeEntry(const Entry* apEntry, const Entry* apEntryEnd)
	{
		return apEntry < apEntryEnd && !apEntry->pNext;
	}

	struct ConstIterator
	{
		const Entry* pEntry;
		const Entry* pEntryEnd;

		ConstIterator() : pEntry(0), pEntryEnd(0) {}
		ConstIterator(const Entry* apEntry, const Entry* apEntryEnd) : pEntry(apEntry), pEntryEnd(apEntryEnd) {}
		ConstIterator& operator++()
		{
			do
			{
				++pEntry;
			} while (pEntry < pEntryEnd && !pEntry->pNext);
			return *this;
		}
		const Entry& operator*() const { return *pEntry; }
		bool operator!=(const ConstIterator& aRhs) const { return pEntry != aRhs.pEntry; }
	};

	ConstIterator begin() const
	{
		ConstIterator iter;
		if (kAllocator.pEntries)
		{
			iter.pEntryEnd = kAllocator.pEntries + uiCapacity;
			iter.pEntry = kAllocator.pEntries;
			while (IsFreeEntry(iter.pEntry, iter.pEntryEnd))
				++iter.pEntry;
		}
		return iter;
	}
	ConstIterator end() const
	{
		if (kAllocator.pEntries)
			return ConstIterator(kAllocator.pEntries + uiCapacity, kAllocator.pEntries + uiCapacity);
		return ConstIterator();
	}

protected:
	template <class Functor>
	void ForEachImpl(Functor& aFunctor) const;

public:
	unsigned int uiPad08;
	unsigned int uiCapacity;
	unsigned int uiFree;
	unsigned int uiGood;
	const Entry* pSentinel;
	typename Traits::AllocatorType kAllocator;
};

namespace BSScript
{
	class ErrorLogger
	{
	public:
		struct PerThreadErrorCounts
		{
			unsigned int uiFatalCount;
			unsigned int uiErrorCount;
			unsigned int uiWarningCount;
		};

		class TotalErrorFunctor
		{
		public:
			template <class Entry>
			BSContainer::ForEachResult operator()(const Entry& arEntry)
			{
				uiTotal += arEntry.value.uiErrorCount;
				return BSContainer::kContinue;
			}

			unsigned int uiTotal;
		};
	};
}

typedef BSTScatterTableEntry<unsigned int, BSScript::ErrorLogger::PerThreadErrorCounts, BSTScatterTableDefaultKVStorage> ErrorEntry;
typedef BSTScatterTableTraits<unsigned int, BSScript::ErrorLogger::PerThreadErrorCounts, BSTScatterTableDefaultKVStorage,
	BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<ErrorEntry>, 8> ErrorTraits;

// Iterator begin()/end() as in the matched ErrorLogger::GetGlobalErrorCount 0x14270a5e0. The game keeps the functor
// total in a register (load once, add, store each pass); the inlined functor body is written with the total in a local.
// No compiler hints used.
template <>
template <>
void BSTScatterTableBase<ErrorTraits>::ForEachImpl<BSScript::ErrorLogger::TotalErrorFunctor>(
	BSScript::ErrorLogger::TotalErrorFunctor& aFunctor) const
{
	ConstIterator iter = begin();
	ConstIterator iterEnd = end();
	if (iter != iterEnd)
	{
		unsigned int uiTotal = aFunctor.uiTotal;
		for (; iter != iterEnd; ++iter)
		{
			uiTotal += (*iter).value.uiErrorCount;
			aFunctor.uiTotal = uiTotal;
		}
	}
}
}   // namespace f4m_14270b8d0

// @f4 0x14270b940
namespace f4m_14270b940 {
namespace BSScript
{
namespace ErrorLogger
{
// src: PC_PDB_2019 0x14270b940
struct PerThreadErrorCounts
{
	unsigned int uiFatalCount;
	unsigned int uiErrorCount;
	unsigned int uiWarningCount;
};

// src: PC_PDB_2019 0x14270b940
struct TotalFatalFunctor
{
	unsigned int uiTotal;
};
} // namespace ErrorLogger
} // namespace BSScript

// src: PDB 1.10.155
struct BSTScatterTableEntry
{
	unsigned int key;
	BSScript::ErrorLogger::PerThreadErrorCounts value;
	BSTScatterTableEntry* pNext;
};

// src: PDB 1.10.155
struct BSTScatterTableKernel
{
	char gap0;
	unsigned int uiSize;
	unsigned int uiFree;
	unsigned int uiLastFree;
	BSTScatterTableEntry* pTerminator;
};

// src: PDB 1.10.155
struct BSTScatterTableBase : BSTScatterTableKernel
{
	char gap18;
	BSTScatterTableEntry* pTable;
};

// Walks the occupied slots of a scatter table.  src: reasoned
struct ScatterIterator
{
	BSTScatterTableEntry* entry;
	BSTScatterTableEntry* stop;

	ScatterIterator() :
		entry(nullptr), stop(nullptr)
	{
	}

	void seek()
	{
		while (keepSeeking(entry, stop))
			++entry;
	}

private:
	static bool keepSeeking(BSTScatterTableEntry* current, BSTScatterTableEntry* stop)
	{
		return current < stop && current->pNext == nullptr;
	}
};

// src: reasoned
static ScatterIterator tableBegin(BSTScatterTableEntry* entries, unsigned int uiSize)
{
	ScatterIterator it;
	if (entries != nullptr)
	{
		it.stop = entries + uiSize;
		it.entry = entries;
		it.seek();
	}
	return it;
}

// src: reasoned
static ScatterIterator tableEnd(BSTScatterTableEntry* entries, unsigned int uiSize)
{
	ScatterIterator it;
	if (entries != nullptr)
	{
		it.entry = entries + uiSize;
	}
	return it;
}

// Adds the fatal count of every occupied entry to the functor's running total.
void FUN_14270b940(const BSTScatterTableBase* table, BSScript::ErrorLogger::TotalFatalFunctor* functor)
{
	BSTScatterTableEntry* pTable = table->pTable;
	ScatterIterator current = tableBegin(pTable, table->uiSize);
	ScatterIterator last = tableEnd(pTable, table->uiSize);

	if (current.entry != last.entry)
	{
		unsigned int uiTotal = functor->uiTotal;
		do
		{
			uiTotal += current.entry->value.uiFatalCount;
			functor->uiTotal = uiTotal;
			do
			{
				++current.entry;
			} while (current.entry < current.stop && current.entry->pNext == nullptr);
		} while (current.entry != last.entry);
	}
}
}   // namespace f4m_14270b940

// @f4 0x14270b9b0
namespace f4m_14270b9b0 {
// BSTScatterTableBase<..uint, ErrorLogger::PerThreadErrorCounts..>::ForEachImpl<BSScript::ErrorLogger::TotalWarningFunctor>
// src: PC_PDB_2019 0x14270b9b0

namespace BSContainer
{
	enum ForEachResult
	{
		kStop = 0,
		kContinue = 1
	};
}

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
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
	unsigned __int64 uiPad;
	Entry* pEntries;
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
	typedef Key KeyType;
	typedef Value ValueType;
	typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
	typedef Allocator AllocatorType;
};

template <class Traits>
class BSTScatterTableBase
{
public:
	typedef typename Traits::EntryType Entry;

	static bool IsFreeEntry(const Entry* apEntry, const Entry* apEntryEnd)
	{
		return apEntry < apEntryEnd && !apEntry->pNext;
	}

	struct ConstIterator
	{
		const Entry* pEntry;
		const Entry* pEntryEnd;

		ConstIterator() : pEntry(0), pEntryEnd(0) {}
		ConstIterator(const Entry* apEntry, const Entry* apEntryEnd) : pEntry(apEntry), pEntryEnd(apEntryEnd) {}
		ConstIterator& operator++()
		{
			do
			{
				++pEntry;
			} while (pEntry < pEntryEnd && !pEntry->pNext);
			return *this;
		}
		const Entry& operator*() const { return *pEntry; }
		bool operator!=(const ConstIterator& aRhs) const { return pEntry != aRhs.pEntry; }
	};

	ConstIterator begin() const
	{
		ConstIterator iter;
		if (kAllocator.pEntries)
		{
			iter.pEntryEnd = kAllocator.pEntries + uiCapacity;
			iter.pEntry = kAllocator.pEntries;
			while (IsFreeEntry(iter.pEntry, iter.pEntryEnd))
				++iter.pEntry;
		}
		return iter;
	}
	ConstIterator end() const
	{
		if (kAllocator.pEntries)
			return ConstIterator(kAllocator.pEntries + uiCapacity, kAllocator.pEntries + uiCapacity);
		return ConstIterator();
	}

protected:
	template <class Functor>
	void ForEachImpl(Functor& aFunctor) const;

public:
	unsigned int uiPad08;
	unsigned int uiCapacity;
	unsigned int uiFree;
	unsigned int uiGood;
	const Entry* pSentinel;
	typename Traits::AllocatorType kAllocator;
};

namespace BSScript
{
	class ErrorLogger
	{
	public:
		struct PerThreadErrorCounts
		{
			unsigned int uiFatalCount;
			unsigned int uiErrorCount;
			unsigned int uiWarningCount;
		};

		class TotalWarningFunctor
		{
		public:
			template <class Entry>
			BSContainer::ForEachResult operator()(const Entry& arEntry)
			{
				uiTotal += arEntry.value.uiWarningCount;
				return BSContainer::kContinue;
			}

			unsigned int uiTotal;
		};
	};
}

typedef BSTScatterTableEntry<unsigned int, BSScript::ErrorLogger::PerThreadErrorCounts, BSTScatterTableDefaultKVStorage> ErrorEntry;
typedef BSTScatterTableTraits<unsigned int, BSScript::ErrorLogger::PerThreadErrorCounts, BSTScatterTableDefaultKVStorage,
	BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<ErrorEntry>, 8> ErrorTraits;

// Iterator begin()/end() as in the matched ErrorLogger::GetGlobalErrorCount 0x14270a5e0. The game keeps the functor
// total in a register (load once, add, store each pass); the inlined functor body is written with the total in a local.
// No compiler hints used.
template <>
template <>
void BSTScatterTableBase<ErrorTraits>::ForEachImpl<BSScript::ErrorLogger::TotalWarningFunctor>(
	BSScript::ErrorLogger::TotalWarningFunctor& aFunctor) const
{
	ConstIterator iter = begin();
	ConstIterator iterEnd = end();
	if (iter != iterEnd)
	{
		unsigned int uiTotal = aFunctor.uiTotal;
		for (; iter != iterEnd; ++iter)
		{
			uiTotal += (*iter).value.uiWarningCount;
			aFunctor.uiTotal = uiTotal;
		}
	}
}
}   // namespace f4m_14270b9b0

// @f4 0x14270ba20
namespace f4m_14270ba20 {
struct PerThreadErrorCounts_14270ba20
{
    uint32_t uiFatalCount;
    uint32_t uiErrorCount;
    uint32_t uiWarningCount;
};

struct Entry_14270ba20
{
    uint32_t key;                           // 0x00
    PerThreadErrorCounts_14270ba20 value;   // 0x04
    Entry_14270ba20* next;                  // 0x10: null when the slot is empty
};

struct Table_14270ba20
{
    uint32_t pad00;
    uint32_t uiSize;                        // 0x04
    char pad08[0x8];
    Entry_14270ba20* pTerminator;           // 0x10
};

// Looks up the key in its hashed bucket chain and copies the value out.
bool FUN_14270ba20(const Table_14270ba20* table, const Entry_14270ba20* entries, uint32_t hash, const uint32_t* key,
    PerThreadErrorCounts_14270ba20* outValue)
{
    const Entry_14270ba20* result = 0;
    if (entries)
    {
        const Entry_14270ba20* entry = &entries[hash & (table->uiSize - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == *key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->pTerminator);
        }
    }
    bool found = result != 0;
    if (found)
        *outValue = result->value;
    return found;
}
}   // namespace f4m_14270ba20

// @f4 0x14270ba90
namespace f4m_14270ba90 {
// BSTArray<T>  // src: modding community
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    uint64_t* Data() const {
        return static_cast<uint64_t*>(data);
    }

    uint32_t Find(const uint64_t& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    bool FUN_14270ba90(const uint64_t& value) const;
};

bool BSTArray::FUN_14270ba90(const uint64_t& value) const {
    return Find(value) != kInvalidIndex;
}
}   // namespace f4m_14270ba90

// @f4 0x14270baf0
namespace f4m_14270baf0 {
struct BSTEventSinkBSScript_LogEvent;  // BSTEventSink<BSScript::LogEvent>

// BSTArray<BSTEventSink<BSScript::LogEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSScript_LogEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkBSScript_LogEventPtrArray& array, BSTEventSinkBSScript_LogEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBSScript_LogEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_14270baf0

// @f4 0x14270bb50
namespace f4m_14270bb50 {
// One chained hash-map slot.  src: reasoned name
struct MapEntry_14270bb50
{
    uint32_t unk00;
    uint32_t value;                 // 0x04
    uint64_t unk08;
    MapEntry_14270bb50* next;       // 0x10
};

// src: reasoned name
struct HashMap_14270bb50
{
    uint32_t unk00;
    uint32_t count;                 // 0x04
    uint32_t unk08;                 // 0x08
    uint32_t unk0c;                 // 0x0c
    uint32_t unk10;
    uint32_t unk14;
    uint64_t unk18;
    MapEntry_14270bb50* buckets;    // 0x20
};

typedef void (*EntryCallback_14270bb50)(MapEntry_14270bb50* entry, uint32_t* value);

extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(void* global, int* flag);
void FUN_141b0f2e0(void* global, void* block, bool mode);

// Runs the callback on every chained entry, then frees the bucket block when asked to.
void FUN_14270bb50(HashMap_14270bb50* map, EntryCallback_14270bb50 callback, bool freeBuckets)
{
    MapEntry_14270bb50* entry = map->buckets;
    if (entry != 0) {
        uint32_t remaining = map->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->next != 0) {
                    callback(entry, &entry->value);
                    entry->next = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeBuckets) {
            entry = map->buckets;
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, entry, false);
            map->count = 0;
            map->buckets = 0;
        }
    } else {
        map->count = 0;
    }
    map->unk08 = map->count;
    map->unk0c = map->count;
}
}   // namespace f4m_14270bb50

// @f4 0x14270bc10
namespace f4m_14270bc10 {
struct Value {
    uint32_t first;
    uint32_t second;
    uint32_t third;
};

struct Entry {
    uint32_t key;
    Value value;
    Entry* next;
};

struct Table {
    uint32_t field_00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t field_0c;
    Entry* sentinel;
};

Entry* FUN_14270cab0(Table* table, Entry* entries);
void FUN_141b107a0(uint32_t* result, uint32_t key, int flags);

inline void Fill(Entry* entry, Entry* next, const uint32_t* key, const Value* value)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline Entry* Find(Table* table, Entry* start, const uint32_t* key)
{
    Entry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->sentinel);
    return 0;
}

// Inserts or updates an entry in a chained scatter table.
bool FUN_14270bc10(Table* table, Entry* entries, uint32_t hash, const uint32_t* key, const Value* value)
{
    bool inserted = false;
    if (entries) {
        Entry* slot = &entries[size_t(hash) & (table->capacity - 1)];
        if (!slot->next) {
            Fill(slot, table->sentinel, key, value);
            --table->freeCount;
            inserted = true;
        } else {
            Entry* found = Find(table, slot, key);
            if (found) {
                found->value = *value;
                inserted = true;
            } else {
                Entry* fresh = FUN_14270cab0(table, entries);
                if (fresh) {
                    uint32_t occupantHash;
                    FUN_141b107a0(&occupantHash, slot->key, 0);
                    Entry* home = &entries[size_t(occupantHash) & (table->capacity - 1)];
                    if (slot == home) {
                        Fill(fresh, slot->next, key, value);
                        slot->next = fresh;
                    } else {
                        while (home->next != slot) {
                            home = home->next;
                        }
                        memcpy_s(fresh, sizeof(*fresh), slot, sizeof(*slot));
                        home->next = fresh;
                        Fill(slot, table->sentinel, key, value);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace f4m_14270bc10

// @f4 0x14270bdb0
namespace f4m_14270bdb0 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void FUN_141b107a0(Key* key, uint32_t id, uint32_t flag);
bool FUN_14270bc10(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void FUN_14270cf30(Object* object);

// Retries an operation until it succeeds.
void FUN_14270bdb0(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    FUN_141b107a0(&key, *id, 0);
    uint32_t value = key.value;
    while (!FUN_14270bc10(object, object->field_20, value, id, arg, extra))
        FUN_14270cf30(object);
}
}   // namespace f4m_14270bdb0

// @f4 0x14270be40
namespace f4m_14270be40 {
extern "C" {
void FUN_141b10fd0(void* self);
void FUN_141b10d00(void* self);
}

// FUN_14270be40: construct the array allocator and base, then return it.
void* FUN_14270be40(void* array)
{
    FUN_141b10fd0(array);
    FUN_141b10d00((char*)array + 0x10);
    return array;
}
}   // namespace f4m_14270be40

// @f4 0x14270bea0
namespace f4m_14270bea0 {
// FUN_14270bea0: a constructor: a free spin lock, three empty arrays and a cleared flag; returns the object.
// src: reasoned (name unknown; BSTArray and BSSpinLock from the shared headers)

void FUN_141b10fd0(BSTArrayHeapAllocator* a_allocator);  // BSTArrayHeapAllocator's constructor
void FUN_141b10d00(BSTArrayBase* a_base);                 // BSTArrayBase's constructor

// One BSTArray: its heap block, then its count.
struct Array_14270bea0 {
    Array_14270bea0()
    {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
    }
    ~Array_14270bea0();

    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase          base;       // 10
};

// The engine's spin lock as this code sees it: both fields are written one at a time.
struct Lock_14270bea0 {
    union {
        struct {
            volatile uint32_t owningThread;  // 00
            volatile uint32_t lockCount;     // 04
        };
        volatile uint64_t state;  // 00, both fields at once
    };
};

struct Object_14270bea0 {
    Object_14270bea0* FUN_14270bea0();

    Lock_14270bea0  lock;    // 00
    Array_14270bea0 first;   // 08
    Array_14270bea0 second;  // 20
    Array_14270bea0 third;   // 38
    bool            flag;    // 50
};

Object_14270bea0* Object_14270bea0::FUN_14270bea0()
{
    lock.owningThread = 0;
    lock.lockCount = 0;
    lock.state;  // read back once
    first.Array_14270bea0::Array_14270bea0();
    second.Array_14270bea0::Array_14270bea0();
    third.Array_14270bea0::Array_14270bea0();
    flag = false;
    return this;
}
}   // namespace f4m_14270bea0
