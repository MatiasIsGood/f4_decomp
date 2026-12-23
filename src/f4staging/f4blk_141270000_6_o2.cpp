// src/f4staging/f4blk_141270000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "BSFixedString.h"

// @f4 0x141276090
namespace f4m_141276090 {
struct UnkTable_141276090
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner_141276090
{
    uint64_t unk00;
    UnkTable_141276090 table;
};

void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);
void FUN_141273080(UnkTable_141276090* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void FUN_141276090(UnkOwner_141276090* owner, uint64_t* key)
{
    UnkTable_141276090* table = &owner->table;
    uint32_t hash;
    bool result;
    FUN_141b10830(&hash, *key, 0);
    FUN_141273080(table, table->unk20, hash, key, &result);
}
}   // namespace f4m_141276090

// @f4 0x1412760e0
namespace f4m_1412760e0 {
struct ScatterTable64;
struct ScatterTableEntry64;

// The removed entry's copy.  src: reasoned name
struct RemovedEntry {
    uint64_t key;
    uint64_t value;
};

bool FUN_141272fc0(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key, RemovedEntry* removed);

// Removes the key, discarding the removed entry.
bool FUN_1412760e0(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key)
{
    RemovedEntry removed;
    return FUN_141272fc0(table, entries, count, key, &removed);
}
}   // namespace f4m_1412760e0

// @f4 0x141276100
namespace f4m_141276100 {
struct ScatterTable64;
struct ScatterTableEntry64;

// The removed entry's copy.  src: reasoned name
struct RemovedEntry {
    uint64_t key;
    uint64_t value;
};

bool FUN_141273080(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key, RemovedEntry* removed);

// Removes the key, discarding the removed entry.
bool FUN_141276100(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key)
{
    RemovedEntry removed;
    return FUN_141273080(table, entries, count, key, &removed);
}
}   // namespace f4m_141276100

// @f4 0x141276120
namespace f4m_141276120 {
struct UnkTable_141276120
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner_141276120
{
    uint64_t unk00;
    UnkTable_141276120 table;
};

void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);
void FUN_141272fc0(UnkTable_141276120* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void FUN_141276120(UnkOwner_141276120* owner, uint64_t* key)
{
    UnkTable_141276120* table = &owner->table;
    uint32_t hash;
    bool result;
    FUN_141b10830(&hash, *key, 0);
    FUN_141272fc0(table, table->unk20, hash, key, &result);
}
}   // namespace f4m_141276120

// @f4 0x141276170
namespace f4m_141276170 {
struct HashMap_141276170
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	void* entries;   // 20
};

void FUN_141b10830(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool FUN_141272fc0(HashMap_141276170* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool FUN_141276170(HashMap_141276170* a_map, void** a_key)
{
	uint32_t hash;
	bool result;
	FUN_141b10830(&hash, *a_key, 0);
	return FUN_141272fc0(a_map, a_map->entries, hash, a_key, &result);
}
}   // namespace f4m_141276170

// @f4 0x1412761c0
namespace f4m_1412761c0 {
struct HashMap_1412761c0
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	void* entries;   // 20
};

void FUN_141b10830(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool FUN_141273080(HashMap_1412761c0* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool FUN_1412761c0(HashMap_1412761c0* a_map, void** a_key)
{
	uint32_t hash;
	bool result;
	FUN_141b10830(&hash, *a_key, 0);
	return FUN_141273080(a_map, a_map->entries, hash, a_key, &result);
}
}   // namespace f4m_1412761c0

// @f4 0x141276220
namespace f4m_141276220 {
struct SetEntry
{
    uint64_t key;
    SetEntry* next;
};

struct SetTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    SetEntry* chainEnd;
};

extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

inline SetEntry* GetFreeEntry(SetTable* table, SetEntry* entries)
{
    SetEntry* result = 0;
    if (table->freeCount) {
        do {
            table->freeCursor = (table->freeCursor - 1) & (table->capacity - 1);
            SetEntry* entry = &entries[table->freeCursor];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        --table->freeCount;
    }
    return result;
}

// Inserts a copy of value at its hash slot; a slot held by another chain's entry is moved to a free slot first.
bool FUN_141276220(SetTable* table, SetEntry* entries, uint32_t hash, const SetEntry* value)
{
    if (entries) {
    SetEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
    if (!bucket->next) {
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
        --table->freeCount;
        return true;
    }
    SetEntry* freeEntry = GetFreeEntry(table, entries);
    uint32_t residentHash;
    FUN_141b10830(&residentHash, bucket->key, 0);
    SetEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
    if (bucket == home) {
        memcpy_s(freeEntry, sizeof(*freeEntry), value, sizeof(*value));
        freeEntry->next = bucket->next;
        bucket->next = freeEntry;
    } else {
        while (home->next != bucket) {
            home = home->next;
        }
        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
        home->next = freeEntry;
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
    }
    return true;
    }
    return false;
}
}   // namespace f4m_141276220

// @f4 0x1412763c0
namespace f4m_1412763c0 {
struct ScatterEntry
{
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* FUN_1412751f0(ScatterTable* table, ScatterEntry* entries);
extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool FUN_1412763c0(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = FUN_1412751f0(table, entries);
            uint32_t residentHash;
            FUN_141b10830(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_1412763c0

// @f4 0x141276510
namespace f4m_141276510 {
struct HashMap_141276510
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_141273bf0(HashMap_141276510* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_141275e70(HashMap_141276510* map);

void FUN_141276510(HashMap_141276510* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_141273bf0(map, map->entries, keyHash, key, value, &result))
        FUN_141275e70(map);
}
}   // namespace f4m_141276510

// @f4 0x1412765a0
namespace f4m_1412765a0 {
struct HashMap_1412765a0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_141273d20(HashMap_1412765a0* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_141275f80(HashMap_1412765a0* map);

void FUN_1412765a0(HashMap_1412765a0* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_141273d20(map, map->entries, keyHash, key, value, &result))
        FUN_141275f80(map);
}
}   // namespace f4m_1412765a0

// @f4 0x141276630
namespace f4m_141276630 {
// The part of a small-buffer array block that does not depend on the buffer size.  src: modding community (Buffout 4 PDB)
class BSTSmallArrayHeapAllocatorCore {
public:
    // BSTSmallArrayHeapAllocatorCore::Allocate  // src: modding community (Buffout 4 PDB)
    bool FUN_141b119a0(uint32_t count, uint32_t itemSize, uint32_t localSize);
    // BSTSmallArrayHeapAllocatorCore::Reallocate  // src: modding community (Buffout 4 PDB)
    bool FUN_141b11a60(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize, uint32_t localSize);
};

// A BSTArray block that keeps up to LocalSize bytes in the object itself.  src: RTTI
template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore {
public:
    bool Allocate(uint32_t count, uint32_t itemSize) { return FUN_141b119a0(count, itemSize, LocalSize); }
    bool Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize)
    {
        return FUN_141b11a60(minCount, frontCount, shiftCount, backCount, itemSize, LocalSize);
    }

    // The capacity without the "items are local" flag (the top bit).  src: reasoned
    uint32_t GetCapacity() const { return capacityAndFlag & 0x7FFFFFFF; }
    // The items: the local storage while the flag is set, else the heap block.  src: reasoned
    void* GetData() { return (capacityAndFlag & 0x80000000) ? static_cast<void*>(localData) : heapData; }

    uint32_t capacityAndFlag;
    union {
        void* heapData;
        uint8_t localData[LocalSize];
    };
};

// BSTArray<int, BSTSmallArrayHeapAllocator<48>>
struct IntArraySmall48 : BSTSmallArrayHeapAllocator<48>, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool IntArraySmall48::SetSize(uint32_t newSize)
{
    bool result = true;
    if (newSize == 0) {
        if (GetData()) {
            size = 0;
        }
    } else if (newSize == size) {
        result = true;
    } else {
        uint32_t capacity = GetCapacity();
        if (newSize > capacity) {
            if (capacity == 0) {
                result = Allocate(newSize, 4  /* sizeof(int) */);
            } else {
                result = Reallocate(newSize, size, 0, 0, 4  /* sizeof(int) */);
            }
        }
    }
    if (result) {
        size = newSize;
    }
    return result;
}
}   // namespace f4m_141276630

// @f4 0x141276af0
namespace f4m_141276af0 {
struct Actor_141276af0;
struct Object_141276af0 {
    int FUN_141277c10(int, float, Actor_141276af0*);
    void FUN_1412773a0(int);
    void FUN_141276af0(int, float, Actor_141276af0*);
};
void Object_141276af0::FUN_141276af0(int arg, float value, Actor_141276af0* actor)
{
    FUN_1412773a0(FUN_141277c10(arg, value, actor));
}
}   // namespace f4m_141276af0

// @f4 0x141276b20
namespace f4m_141276b20 {
// The key value passed by address.
struct T
{
    void* p;
};

extern "C" int FUN_141277b50(void* a, T* key);
extern "C" void __declspec(noalias) FUN_1412773a0(void* a, int32_t result);

extern "C" void FUN_141276b20(void* a, T key)
{
    int32_t result = FUN_141277b50(a, &key);
    FUN_1412773a0(a, result);
}
}   // namespace f4m_141276b20

// @f4 0x141276b50
namespace f4m_141276b50 {
void FUN_1400244d0(BSSpinLock* lock, const char* name) throw();     // BSSpinLock::Lock

struct BSAutoLock_141276b50
{
    explicit BSAutoLock_141276b50(BSSpinLock* lock) throw() : lock(lock) { FUN_1400244d0(lock, 0); }
    ~BSAutoLock_141276b50() throw()
    {
        if (lock)
        {
            uint32_t expected = lock->lockCount;
            uint32_t count = expected - 1;
            if (0 == count)
            {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, count, expected);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

struct Entry_141276b50
{
    char pad00[0x38];
    uint8_t active;         // 0x38
    uint8_t pending;        // 0x39
    char pad3a[6];
};

struct Owner_141276b50
{
    void FUN_141276b50() throw();
    void FUN_1412773a0(uint32_t index) throw();

    char pad00[0x20];
    Entry_141276b50* entries;   // 0x20
    char pad28[8];
    uint32_t count;             // 0x30
    char pad34[0x40 - 0x34];
    BSSpinLock lock;            // 0x40
};

void Owner_141276b50::FUN_141276b50() throw()
{
    BSAutoLock_141276b50 guard(&lock);
    for (uint32_t i = 0; i < count; ++i)
    {
        if (entries[i].active)
        {
            entries[i].pending = 0;
            FUN_1412773a0(i);
        }
    }
}
}   // namespace f4m_141276b50

// @f4 0x141276bf0
namespace f4m_141276bf0 {
extern BSFixedString* FUN_141b41d40(BSFixedString*, const char*) throw();
extern BSFixedString* FUN_141b41d70(BSFixedString*, const BSFixedString&) throw();
extern void FUN_141b41e60(BSFixedString*) throw();
extern BSFixedString& FUN_141b41ed0(BSFixedString*, const BSFixedString&) throw();
class BGSMessage {
public:
    unsigned GetConvertedDescription(BSFixedString&) const throw();
};
class TutorialEvent {
public:
    BSFixedString strEvent;
    const BGSMessage* pMessage;
    TutorialEvent(const BSFixedString& event, const BGSMessage* message) {
        FUN_141b41d70(&strEvent, event);
        pMessage = message;
    }
    ~TutorialEvent() { FUN_141b41e60(&strEvent); }
};
template<class T> class BSTEventSource {
public:
    void Notify(const T&) throw();
};
struct EventSources {
    char precedingSources[0x120];
    BSTEventSource<TutorialEvent> tutorial;
};
extern EventSources* DAT_1458d0898;
extern float DAT_145b5b6d4;
template<class T> class BSTOptional {
public:
    T value;
    bool engaged;
    void operator=(const T& text) {
        if (engaged) FUN_141b41ed0(&value, text);
        else {
            FUN_141b41d70(&value, text);
            engaged = true;
        }
    }
};
struct IteratorCategory { ~IteratorCategory() {} };
template<class T> struct ArrayIterator : IteratorCategory {
    T* current;
    explicit ArrayIterator(T* p) throw() : current(p) {}
    T& operator*() const { return *current; }
    void operator++() { ++current; }
};
template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](unsigned index) { return static_cast<T*>(data)[index]; }
    void Remove(unsigned, unsigned) throw();
};
class HelpMessageManager {
public:
    class Data {
    public:
        const BGSMessage* pMessageForm;
        BSFixedString strEvent, strMsg, strContext;
        float fDuration, fInterval, fTimeElapsed;
        unsigned uiShowingsLeft, uiMessageConversionFailures;
        int iGroup;
        bool bActive, bGenerateCompletionEvent;
        bool IsInContext() const throw();
    };
    char receiverState[32];
    BSTArray<Data, BSTArrayHeapAllocator> ActiveArray;
    unsigned uiCurrentMessageIndex;
    int iCurrentMessageGroup;
    BSSpinLock HelpMessageArrayLock;
    bool QueueRefreshDescriptions;
protected:
    void ShowHelpMessage(unsigned) throw();
    void EndCurrentShowing() throw();
public:
    void UpdateHelpMessages(BSTOptional<BSFixedString>&) throw();
};

// src: PC_PDB_2019 0x141276bf0
void HelpMessageManager::UpdateHelpMessages(BSTOptional<BSFixedString>& arOutMessage) throw() {
    BSAutoLock<BSSpinLock> guard(HelpMessageArrayLock);
    if (QueueRefreshDescriptions) {
        QueueRefreshDescriptions = false;
        Data* first = 0;
        if ((&ActiveArray.size)[0]) first = static_cast<Data*>(ActiveArray.data);
        ArrayIterator<Data> it(first);
        Data* end = !(&ActiveArray.size)[0] ? 0 : static_cast<Data*>(ActiveArray.data) + ActiveArray.size;
        for (; it.current != end; ++it) {
            Data& message = *it;
            if (message.pMessageForm)
                message.uiMessageConversionFailures = message.pMessageForm->GetConvertedDescription(message.strMsg);
        }
    }
    for (unsigned index = 0; index < ActiveArray.size; ++index) {
        Data& message = ActiveArray[index];
        if (!message.bActive) {
            if (message.bGenerateCompletionEvent) {
                const BGSMessage* form = message.pMessageForm;
                BSFixedString name;
                {
                    TutorialEvent event(*FUN_141b41d40(&name, "MessageDoneDisplaying"), form);
                    DAT_1458d0898->tutorial.Notify(event);
                }
                FUN_141b41e60(&name);
            }
            ActiveArray.Remove(index, 1);
            if (index < uiCurrentMessageIndex && uiCurrentMessageIndex <= ActiveArray.size)
                --uiCurrentMessageIndex;
            --index;
        } else if (message.IsInContext()) {
            message.fTimeElapsed += DAT_145b5b6d4;
            if (index == uiCurrentMessageIndex) {
                if (message.fTimeElapsed >= message.fDuration) EndCurrentShowing();
            } else if (message.fTimeElapsed >= message.fInterval) {
                ShowHelpMessage(index);
            }
        } else if (index == uiCurrentMessageIndex) {
            if (message.uiShowingsLeft != ~0u) ++message.uiShowingsLeft;
            EndCurrentShowing();
        }
    }
    if (uiCurrentMessageIndex < ActiveArray.size) {
        arOutMessage = ActiveArray[uiCurrentMessageIndex].strMsg;
        iCurrentMessageGroup = ActiveArray[uiCurrentMessageIndex].iGroup;
    } else {
        iCurrentMessageGroup = 0;
    }
}
}   // namespace f4m_141276bf0

// @f4 0x141276e30
namespace f4m_141276e30 {
// The save-game buffer written by the serializers below.
void FUN_140d0a110(struct SaveBuffer141276e30* buffer, uint32_t size) throw();

struct SaveBuffer141276e30 {
    // Appends one 32-bit value, growing the buffer first when needed.
    void WriteUInt32(uint32_t value)
    {
        uint32_t end = position + 4;
        if (end > capacity)
            FUN_140d0a110(this, end);
        *(uint32_t*)(data + position) = value;
        position = end;
    }

    uint64_t unk00;
    uint8_t* data;
    uint32_t capacity;
    uint32_t position;
};

// One 64-byte entry of the list.
struct Entry141276e30 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
};

// BSTArray<Entry141276e30>: the heap block, then the count.
struct EntryArray141276e30 : BSTArrayHeapAllocator, BSTArrayBase {
};

struct EntryList141276e30 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    EntryArray141276e30 entries;
    uint32_t value38;
    uint32_t value3C;
    BSSpinLock lock;
};

void FUN_1400244d0(BSSpinLock* lock, const char* owner) throw();

// Holds a spin lock for the life of the scope.
struct SpinLockGuard141276e30 {
    explicit SpinLockGuard141276e30(BSSpinLock* lock) : lock(lock) { FUN_1400244d0(lock, 0); }
    ~SpinLockGuard141276e30()
    {
        if (lock) {
            uint32_t lockCount = lock->lockCount;
            if (lockCount - 1 == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, 0, lockCount);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};
void FUN_140d09c70(SaveBuffer141276e30* buffer, uint32_t count) throw();
void FUN_141277600(Entry141276e30* entry, SaveBuffer141276e30* buffer) throw();

// Writes the entry count, each entry and the two trailing values to the buffer, under the list's lock.
void FUN_141276e30(EntryList141276e30* list, SaveBuffer141276e30* buffer)
{
    SpinLockGuard141276e30 guard(&list->lock);
    EntryArray141276e30* entries = &list->entries;
    uint32_t count = entries ? list->entries.size : 0;
    FUN_140d09c70(buffer, count);
    for (uint32_t i = 0; i < count; ++i)
        FUN_141277600(&((Entry141276e30*)entries->data)[i], buffer);

    buffer->WriteUInt32(list->value38);
    buffer->WriteUInt32(list->value3C);
}
}   // namespace f4m_141276e30
