// src/f4staging/f4blk_141270000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x141275070
namespace f4m_141275070 {
extern "C" {
void FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool FUN_141275070(uint8_t* self, const uint64_t* keyPtr, uint32_t* outVal) {
    uint32_t hash;
    FUN_141b10830(&hash, *keyPtr, 0);
    uint8_t* table = *reinterpret_cast<uint8_t**>(self + 0x20);
    uint8_t* found = nullptr;
    if (table != nullptr) {
        uint32_t cap = *reinterpret_cast<const uint32_t*>(self + 4);
        uint8_t* cur = table + static_cast<uint64_t>(hash & (cap - 1)) * 0x18;
        if (cur != nullptr && *reinterpret_cast<void* const*>(cur + 0x10) != nullptr) {
            uint64_t key = *keyPtr;
            do {
                if (*reinterpret_cast<const uint64_t*>(cur) == key) {
                    found = cur;
                    break;
                }
                cur = *reinterpret_cast<uint8_t* const*>(cur + 0x10);
            } while (cur != nullptr && cur != *reinterpret_cast<uint8_t* const*>(self + 0x10));
        }
    }
    bool ok = (found != nullptr);
    if (ok) {
        *outVal = *reinterpret_cast<const uint32_t*>(found + 8);
    }
    return ok;
}
}   // namespace f4m_141275070

// @f4 0x141275110
namespace f4m_141275110 {
extern "C" void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);

struct ScatterEntry_141275110 { uint64_t key; ScatterEntry_141275110* next; };

struct ScatterTable_141275110 {
    uint32_t pad0;
    uint32_t capacity;
    uint8_t pad8[8];
    ScatterEntry_141275110* sentinel;
    uint8_t pad18[8];
    ScatterEntry_141275110* entries;

    __forceinline ScatterEntry_141275110* find(const uint64_t& key)
    {
        uint32_t hash;
        FUN_141b10830(&hash, key, 0);
        ScatterEntry_141275110* result = 0;
        if (entries) {
            ScatterEntry_141275110* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

struct Owner_141275110 {
    uint8_t pad0[0x8];
    ScatterTable_141275110 table;
};

// src: reasoned name (hash-set membership test)
bool ScatterSetContains_141275110(Owner_141275110* owner, const uint64_t& key)
{
    return owner->table.find(key) ? true : false;
}
}   // namespace f4m_141275110

// @f4 0x1412751a0
namespace f4m_1412751a0 {
struct HashEntry_1412751a0
{
    uint64_t value;     // 00
    HashEntry_1412751a0* next;    // 08
};

struct HashTable_1412751a0
{
    uint32_t unk00;       // 00
    uint32_t capacity;    // 04
    uint32_t freeCount;   // 08
    uint32_t freeOffset;  // 0C
};

// Finds an unused entry in the table's storage, scanning down from the last free slot.
HashEntry_1412751a0* FUN_1412751a0(HashTable_1412751a0* table, HashEntry_1412751a0* entries)
{
    HashEntry_1412751a0* result = 0;
    if (table->freeCount != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeOffset = (table->freeOffset - 1) & mask;
            HashEntry_1412751a0* entry = &entries[table->freeOffset];
            if (entry->next == 0) {
                result = entry;
            }
        } while (result == 0);
        --table->freeCount;
    }
    return result;
}
}   // namespace f4m_1412751a0

// @f4 0x1412751f0
namespace f4m_1412751f0 {
// BSTScatterTableEntry<TESBoundObject*, uint>: one slot of the hash table.
struct TESBoundObjectUintEntry {
    void* key;
    uint32_t value;
    TESBoundObjectUintEntry* next;
};

// BSTScatterTableKernel for keys TESBoundObject* and values uint: the counts of a hash table.
struct TESBoundObjectUintEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    TESBoundObjectUintEntry* GetNewEntry(TESBoundObjectUintEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
TESBoundObjectUintEntry* TESBoundObjectUintEntryKernel::GetNewEntry(TESBoundObjectUintEntry* entries)
{
    TESBoundObjectUintEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_1412751f0

// @f4 0x141275290
namespace f4m_141275290 {
// Hashes one 64-bit value and stores the result through the first pointer.
void FUN_141b10830(uint32_t* result, uint64_t value, uint32_t seed);

// Hashes the value the caller points at, starting from a zero seed.
uint32_t FUN_141275290(void* unused, const uint64_t* value)
{
    uint32_t hash;
    FUN_141b10830(&hash, *value, 0);
    return hash;
}
}   // namespace f4m_141275290

// @f4 0x141275350
namespace f4m_141275350 {
extern const void* const DAT_142c5bf48[];
extern bool FUN_141b10d50(BSTArrayBase*, void*, uint32_t, uint32_t);

// src: REASONED reserves the requested capacity using the allocator identified by RTTI.
bool ReserveInlineArrayFor4ByteEntries_141275350(uint8_t* fields, uint32_t count) {
    const void* callback[] = {DAT_142c5bf48, fields};
    return FUN_141b10d50(reinterpret_cast<BSTArrayBase*>(fields + 0x38), callback, count, 0x4);
}
}   // namespace f4m_141275350

// @f4 0x141275390
namespace f4m_141275390 {
extern const void* const DAT_142c5bf48[];
extern bool FUN_141b10d50(BSTArrayBase*, void*, uint32_t, uint32_t);

// src: REASONED resets the count and reserves at least the new count before restoring it on success.
void ResetAndReserveInlineArrayFor4ByteEntries(uint8_t* fields, uint32_t minimum, uint32_t count) {
    uint32_t capacity = minimum > count ? minimum : count;
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x38);
    entries->size = 0;
    const void* callback[] = {DAT_142c5bf48, fields};
    if (FUN_141b10d50(entries, callback, capacity, 0x4) && count) {
        entries->size = count;
    }
}
}   // namespace f4m_141275390

// @f4 0x141275430
namespace f4m_141275430 {
// Does nothing (an empty override or callback).
void FUN_141275430()
{
}
}   // namespace f4m_141275430

// @f4 0x141275440
namespace f4m_141275440 {
// Does nothing (an empty override or callback).
void FUN_141275440()
{
}
}   // namespace f4m_141275440

// @f4 0x141275450
namespace f4m_141275450 {
void FUN_1400244d0(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown141275450Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown141275450Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent141275450;
class Unknown141275450;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink141275450 {
public:
    virtual ~UnknownSink141275450();
    virtual int ProcessEvent(const UnknownEvent141275450* event, Unknown141275450* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown141275450 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink141275450*> sinks;
    BSTArray<UnknownSink141275450*> pendingRegisters;
    BSTArray<UnknownSink141275450*> pendingUnregisters;
    int8_t notifying;

    void FUN_141275450(const UnknownEvent141275450* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown141275450::FUN_141275450(const UnknownEvent141275450* event)
{
    FUN_1400244d0(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace f4m_141275450

// @f4 0x141275790
namespace f4m_141275790 {
extern int DAT_145adb798;
extern unsigned char DAT_145adb790[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bf18f0();

void* FUN_141275790()
{
    if ((DAT_145adb798 & 1) == 0)
    {
        DAT_145adb798 = DAT_145adb798 | 1;
        FUN_141b41d40(DAT_145adb790, "Quickkey10");
        FUN_142936bcc(FUN_142bf18f0);
    }
    return DAT_145adb790;
}
}   // namespace f4m_141275790

// @f4 0x1412757f0
namespace f4m_1412757f0 {
extern int DAT_145adb7a8;
extern unsigned char DAT_145adb7a0[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bf1900();

void* FUN_1412757f0()
{
    if ((DAT_145adb7a8 & 1) == 0)
    {
        DAT_145adb7a8 = DAT_145adb7a8 | 1;
        FUN_141b41d40(DAT_145adb7a0, "Quickkey11");
        FUN_142936bcc(FUN_142bf1900);
    }
    return DAT_145adb7a0;
}
}   // namespace f4m_1412757f0

// @f4 0x141275850
namespace f4m_141275850 {
// The quick-key manager is held in static storage; the companion word records whether it
// has been set up (bit 0). The name hint comes from the "Quickkey12" literal passed at init.
struct QuickKeyStorage {
    void FUN_141b41d40(const char* name);
    void* vftable;
};
extern QuickKeyStorage DAT_145adb7b0;
extern uint32_t DAT_145adb7b8;
extern void* DAT_142bf1910;
void FUN_142936bcc(void* target);

// Returns the shared manager, creating and registering it on first use.
QuickKeyStorage* FUN_141275850()
{
    uint32_t state = DAT_145adb7b8;
    if (!(state & 1))
    {
        DAT_145adb7b8 = state | 1;
        QuickKeyStorage* storage = &DAT_145adb7b0;
        storage->FUN_141b41d40("Quickkey12");
        FUN_142936bcc(&DAT_142bf1910);
    }
    return &DAT_145adb7b0;
}
}   // namespace f4m_141275850

// @f4 0x1412758b0
namespace f4m_1412758b0 {
extern int DAT_145adb708;
extern unsigned char DAT_145adb700[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bf1920();

void* FUN_1412758b0()
{
    if ((DAT_145adb708 & 1) == 0)
    {
        DAT_145adb708 = DAT_145adb708 | 1;
        FUN_141b41d40(DAT_145adb700, "Quickkey1");
        FUN_142936bcc(FUN_142bf1920);
    }
    return DAT_145adb700;
}
}   // namespace f4m_1412758b0

// @f4 0x141275910
namespace f4m_141275910 {
extern int DAT_145adb718;
extern unsigned char DAT_145adb710[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bf1930();

void* FUN_141275910()
{
    if ((DAT_145adb718 & 1) == 0)
    {
        DAT_145adb718 = DAT_145adb718 | 1;
        FUN_141b41d40(DAT_145adb710, "Quickkey2");
        FUN_142936bcc(FUN_142bf1930);
    }
    return DAT_145adb710;
}
}   // namespace f4m_141275910

// @f4 0x141275970
namespace f4m_141275970 {
extern int DAT_145adb728;
extern unsigned char DAT_145adb720[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bf1940();

void* FUN_141275970()
{
    if ((DAT_145adb728 & 1) == 0)
    {
        DAT_145adb728 = DAT_145adb728 | 1;
        FUN_141b41d40(DAT_145adb720, "Quickkey3");
        FUN_142936bcc(FUN_142bf1940);
    }
    return DAT_145adb720;
}
}   // namespace f4m_141275970

// @f4 0x1412759d0
namespace f4m_1412759d0 {
extern int DAT_145adb738;
extern unsigned char DAT_145adb730[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bf1950();

void* FUN_1412759d0()
{
    if ((DAT_145adb738 & 1) == 0)
    {
        DAT_145adb738 = DAT_145adb738 | 1;
        FUN_141b41d40(DAT_145adb730, "Quickkey4");
        FUN_142936bcc(FUN_142bf1950);
    }
    return DAT_145adb730;
}
}   // namespace f4m_1412759d0

// @f4 0x141275a30
namespace f4m_141275a30 {
// Interned engine string (BSFixedString: one pointer into the string pool).
struct FixedString
{
    const char* data;
};

extern uint32_t DAT_145adb748;
extern FixedString DAT_145adb740;

void FUN_141b41d40(FixedString* string, const char* text);
int FUN_142936bcc(void (*function)());
void DAT_142bf1960();

// The "Quickkey5" control name, built on first use and released at exit.
const FixedString* FUN_141275a30()
{
    if (!(DAT_145adb748 & 1))
    {
        DAT_145adb748 |= 1;
        FUN_141b41d40(&DAT_145adb740, "Quickkey5");
        FUN_142936bcc(DAT_142bf1960);
    }
    return &DAT_145adb740;
}
}   // namespace f4m_141275a30

// @f4 0x141275a90
namespace f4m_141275a90 {
extern int DAT_145adb758;
extern unsigned char DAT_145adb750[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bf1970();

void* FUN_141275a90()
{
    if ((DAT_145adb758 & 1) == 0)
    {
        DAT_145adb758 = DAT_145adb758 | 1;
        FUN_141b41d40(DAT_145adb750, "Quickkey6");
        FUN_142936bcc(FUN_142bf1970);
    }
    return DAT_145adb750;
}
}   // namespace f4m_141275a90

// @f4 0x141275af0
namespace f4m_141275af0 {
extern int DAT_145adb768;
extern unsigned char DAT_145adb760[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bf1980();

void* FUN_141275af0()
{
    if ((DAT_145adb768 & 1) == 0)
    {
        DAT_145adb768 = DAT_145adb768 | 1;
        FUN_141b41d40(DAT_145adb760, "Quickkey7");
        FUN_142936bcc(FUN_142bf1980);
    }
    return DAT_145adb760;
}
}   // namespace f4m_141275af0

// @f4 0x141275b50
namespace f4m_141275b50 {
extern char DAT_145adb770;
extern uint32_t DAT_145adb778;
extern char DAT_142bf1990;
extern void FUN_141b41d40(void*, const char*);
extern void FUN_142936bcc(void*);

void* FUN_141275b50()
{
    uint32_t fl = DAT_145adb778;
    if ((fl & 1) == 0) {
        fl |= 1;
        DAT_145adb778 = fl;
        FUN_141b41d40(&DAT_145adb770, "Quickkey8");
        FUN_142936bcc(&DAT_142bf1990);
    }
    return &DAT_145adb770;
}
}   // namespace f4m_141275b50

// @f4 0x141275bb0
namespace f4m_141275bb0 {
extern int DAT_145adb788;
extern unsigned char DAT_145adb780[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bf19a0();

void* FUN_141275bb0()
{
    if ((DAT_145adb788 & 1) == 0)
    {
        DAT_145adb788 = DAT_145adb788 | 1;
        FUN_141b41d40(DAT_145adb780, "Quickkey9");
        FUN_142936bcc(FUN_142bf19a0);
    }
    return DAT_145adb780;
}
}   // namespace f4m_141275bb0

// @f4 0x141275c10
namespace f4m_141275c10 {
extern int DAT_145adb6d8;
extern unsigned char DAT_145adb6d0[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bf19b0();

void* FUN_141275c10()
{
    if ((DAT_145adb6d8 & 1) == 0)
    {
        DAT_145adb6d8 = DAT_145adb6d8 | 1;
        FUN_141b41d40(DAT_145adb6d0, "QuickkeyDown");
        FUN_142936bcc(FUN_142bf19b0);
    }
    return DAT_145adb6d0;
}
}   // namespace f4m_141275c10

// @f4 0x141275c70
namespace f4m_141275c70 {
// Interned engine string (BSFixedString: one pointer into the string pool).
struct FixedString
{
    const char* data;
};

extern uint32_t DAT_145adb6e8;
extern FixedString DAT_145adb6e0;

void FUN_141b41d40(FixedString* string, const char* text);
int FUN_142936bcc(void (*function)());
void DAT_142bf19c0();

// The "QuickkeyLeft" control name, built on first use and released at exit.
const FixedString* FUN_141275c70()
{
    if (!(DAT_145adb6e8 & 1))
    {
        DAT_145adb6e8 |= 1;
        FUN_141b41d40(&DAT_145adb6e0, "QuickkeyLeft");
        FUN_142936bcc(DAT_142bf19c0);
    }
    return &DAT_145adb6e0;
}
}   // namespace f4m_141275c70

// @f4 0x141275cd0
namespace f4m_141275cd0 {
extern int DAT_145adb6f8;
extern unsigned char DAT_145adb6f0[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bf19d0();

void* FUN_141275cd0()
{
    if ((DAT_145adb6f8 & 1) == 0)
    {
        DAT_145adb6f8 = DAT_145adb6f8 | 1;
        FUN_141b41d40(DAT_145adb6f0, "QuickkeyRight");
        FUN_142936bcc(FUN_142bf19d0);
    }
    return DAT_145adb6f0;
}
}   // namespace f4m_141275cd0

// @f4 0x141275d30
namespace f4m_141275d30 {
extern int DAT_145adb6c8;
extern unsigned char DAT_145adb6c0[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bf19e0();

void* FUN_141275d30()
{
    if ((DAT_145adb6c8 & 1) == 0)
    {
        DAT_145adb6c8 = DAT_145adb6c8 | 1;
        FUN_141b41d40(DAT_145adb6c0, "QuickkeyUp");
        FUN_142936bcc(FUN_142bf19e0);
    }
    return DAT_145adb6c0;
}
}   // namespace f4m_141275d30

// @f4 0x141275d90
namespace f4m_141275d90 {
extern int DAT_145adb6b8;
extern unsigned char DAT_145adb6b0[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bf19f0();

void* FUN_141275d90()
{
    if ((DAT_145adb6b8 & 1) == 0)
    {
        DAT_145adb6b8 = DAT_145adb6b8 | 1;
        FUN_141b41d40(DAT_145adb6b0, "Quickkeys");
        FUN_142936bcc(FUN_142bf19f0);
    }
    return DAT_145adb6b0;
}
}   // namespace f4m_141275d90

// @f4 0x141275e70
namespace f4m_141275e70 {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void FUN_141b0f450(void* heap, void* initState);
void* FUN_141b0efd0(void* heap, size_t size, unsigned int alignment, bool aligned);
void FUN_141b0f2e0(void* heap, void* memory, bool aligned);
void FUN_141b10830(unsigned int* hash, unsigned __int64 key, unsigned int seed);

struct Entry_FUN_141275e70
{
    unsigned __int64 key;
    Entry_FUN_141275e70* next;
};

struct Table_FUN_141275e70
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_FUN_141275e70* entries;
};

void FUN_141276220(Table_FUN_141275e70* table, Entry_FUN_141275e70* entries, unsigned int hash, Entry_FUN_141275e70* source);

void FUN_141275e70(Table_FUN_141275e70* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_FUN_141275e70* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    Entry_FUN_141275e70* entries = (Entry_FUN_141275e70*)FUN_141b0efd0(&DAT_1438cc980, (size_t)newCapacity * sizeof(Entry_FUN_141275e70), 0, false);
    table->capacity = newCapacity;
    table->freeCount = newCapacity;
    table->entries = entries;
    table->freeIndex = newCapacity;

    if (entries)
    {
        for (unsigned int n = newCapacity; n; --n)
        {
            entries->next = 0;
            ++entries;
        }
    }

    if (oldEntries)
    {
        Entry_FUN_141275e70* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                FUN_141b10830(&hash, e->key, 0);
                FUN_141276220(table, table->entries, hash, e);
            }
            ++e;
        }
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_141275e70

// @f4 0x141275f80
namespace f4m_141275f80 {
struct MemoryManager
{
	uint8_t unk00[0x10];
};

struct ScatterEntry
{
	void* key;
	void* value;
	ScatterEntry* next;
};

struct ScatterTable
{
	uint32_t unk00;
	uint32_t capacity;
	uint32_t freeCount;
	uint32_t freeOffset;
	ScatterEntry* sentinel;
	void* unk18;
	ScatterEntry* entries;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);
void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
void FUN_1412763c0(ScatterTable* table, ScatterEntry* entries, uint32_t hash, ScatterEntry* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void FUN_141275f80(ScatterTable* table)
{
	uint32_t oldCapacity = table->capacity;
	ScatterEntry* oldEntries = table->entries;
	uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	ScatterEntry* entries = static_cast<ScatterEntry*>(
		FUN_141b0efd0(&DAT_1438cc980, newCapacity * sizeof(ScatterEntry), 0, false));
	table->capacity = newCapacity;
	table->freeCount = newCapacity;
	table->entries = entries;
	table->freeOffset = newCapacity;
	if (entries)
	{
		ScatterEntry* slot = entries;
		for (uint32_t n = newCapacity; n != 0; --n)
		{
			slot->next = NULL;
			++slot;
		}
	}
	if (!oldEntries)
		return;
	ScatterEntry* entry = oldEntries;
	uint32_t remaining = oldCapacity;
	while (remaining)
	{
		--remaining;
		if (entry->next)
		{
			uint32_t hash;
			FUN_141b10830(&hash, entry->key, 0);
			FUN_1412763c0(table, table->entries, hash, entry);
		}
		++entry;
	}
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	FUN_141b0f2e0(&DAT_1438cc980, oldEntries, false);
}
}   // namespace f4m_141275f80
