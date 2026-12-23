// src/f4staging/f4blk_140c90000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "BSTArray.h"
#include <stdarg.h>
#include <string.h>

// @f4 0x140c9e030
namespace f4m_140c9e030 {
extern "C" void FUN_140c2c9e0(void* self);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" int DAT_1438cce00;
extern "C" char DAT_1438cc980;

struct RefCounted_140c9e030 {
    volatile long refCount;
    uint32_t unk04;
    uint64_t unk08;
};

extern "C" void FUN_140c9e030(RefCounted_140c9e030* self)
{
    if (self == nullptr) {
        return;
    }
    if (_InterlockedDecrement(&self->refCount) == 0) {
        FUN_140c2c9e0(reinterpret_cast<uint8_t*>(self) + 0x10);
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, self, false);
    }
}
}   // namespace f4m_140c9e030

// @f4 0x140c9e080
namespace f4m_140c9e080 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

void FUN_141ac8a60(char*, uint32_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140c9e080(char* arg0)
{
    if (arg0 != 0) {
        long value1 = _InterlockedDecrement(reinterpret_cast<long*>(arg0));
        if (value1 == 0) {
            uint32_t value2 = *reinterpret_cast<uint32_t*>((arg0 + 0x4));
            if (value2 != 0xFFFFFFFF) {
                FUN_141ac8a60((arg0 + 0x4), 0x1F4);
            }
            int value4 = DAT_1438cce00;
            if (value4 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(arg0, false);
        }
    }
}
}   // namespace f4m_140c9e080

// @f4 0x140c9e0e0
namespace f4m_140c9e0e0 {
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, uint8_t flag);
extern "C" int32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct RefCounted_14042ddc0 {
    volatile long refCount;
};

extern "C" void FUN_140c9e0e0(RefCounted_14042ddc0* self)
{
    if (self == nullptr) {
        return;
    }
    if (_InterlockedDecrement(&self->refCount) == 0) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, self, 0);
    }
}
}   // namespace f4m_140c9e0e0

// @f4 0x140c9e140
namespace f4m_140c9e140 {
// src: REASONED chooses inline or heap data, fills the removed range, and updates the element count.
void EraseOrderedInlineRangeOfItemSize8(uint8_t* fields, uint32_t first, uint32_t count) {
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x18);
    uint32_t oldCount = entries->size;
    if (count == oldCount) {
        void* items = (*reinterpret_cast<const uint32_t*>(fields) & 0x80000000u)
        ? fields + 8 : *reinterpret_cast<void**>(fields + 8);
        if (items) {
            entries->size = 0;
        }
        return;
    }
    uint32_t remaining = oldCount - first - count;
    void* items = (*reinterpret_cast<const uint32_t*>(fields) & 0x80000000u)
        ? fields + 8 : *reinterpret_cast<void**>(fields + 8);
    entries->MoveItems(items, first, first + count, remaining, 0x8);
    entries->size -= count;
}
}   // namespace f4m_140c9e140

// @f4 0x140c9e1c0
namespace f4m_140c9e1c0 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;
extern void FUN_141b0f450(char* apInstanceBuffer, unsigned int* apuiInitFence);
void FUN_141b0f2e0(MemoryManager*, void*, bool);

namespace TESAudio { namespace VoiceCategoryMgmt {
class SpeechEntry {
public:
    long refCount;
    static void operator delete(void* storage) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, storage, false);
    }
};
}}

struct BSTSmartPointerIntrusiveRefCount;
template<class T, class Policy> class BSTSmartPointer {
    T* pPtr;
public:
    ~BSTSmartPointer() {
        T* entry = pPtr;
        if (entry && _InterlockedDecrement(&entry->refCount) == 0)
            delete entry;
    }
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    public:
    void Remove(unsigned aiIndex, unsigned aiHowMany);
};

typedef BSTSmartPointer<TESAudio::VoiceCategoryMgmt::SpeechEntry, BSTSmartPointerIntrusiveRefCount> SpeechPtr;

extern void FUN_140c9af70(void* self, unsigned int aiStartIndex, unsigned int aiCount);

template<>
// src: PC_PDB_2019 0x140c9e1c0
void BSTArray<SpeechPtr, BSTArrayHeapAllocator>::Remove(unsigned aiIndex, unsigned aiHowMany)
{
    if (aiHowMany == size) {
        SpeechPtr* next = static_cast<SpeechPtr*>(data);
        if (next) {
            for (unsigned i = 0, count = size; i < count; ++i, ++next)
                next->~SpeechPtr();
            size = 0;
        }
    } else {
        FUN_140c9af70(this, aiIndex, aiHowMany);
        MoveItems(data, aiIndex, aiIndex + aiHowMany, size - aiIndex - aiHowMany, sizeof(SpeechPtr));
        size -= aiHowMany;
    }
}
}   // namespace f4m_140c9e1c0

// @f4 0x140c9e290
namespace f4m_140c9e290 {
struct UnkMap_140c9e290
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

struct UnkOwner_140c9e290
{
    uint64_t unk00;
    UnkMap_140c9e290 map;  // 08
};

void FUN_141b107a0(uint32_t* a_hash, uint32_t a_key, uint32_t a_seed);
bool FUN_140c932e0(UnkMap_140c9e290* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, bool* a_result);

bool FUN_140c9e290(UnkOwner_140c9e290* a_this, const uint32_t* a_key)
{
    UnkMap_140c9e290* map = &a_this->map;
    bool result;
    uint32_t hash;
    FUN_141b107a0(&hash, *a_key, 0);
    return FUN_140c932e0(map, map->entries, hash, a_key, &result);
}
}   // namespace f4m_140c9e290

// @f4 0x140c9e2e0
namespace f4m_140c9e2e0 {
struct UnkMap_140c9e2e0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

struct UnkOwner_140c9e2e0
{
    uint64_t unk00;
    UnkMap_140c9e2e0 map;  // 08
};

void FUN_141b107a0(uint32_t* a_hash, uint32_t a_key, uint32_t a_seed);
bool FUN_140c93470(UnkMap_140c9e2e0* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, bool* a_result);

bool FUN_140c9e2e0(UnkOwner_140c9e2e0* a_this, const uint32_t* a_key)
{
    UnkMap_140c9e2e0* map = &a_this->map;
    bool result;
    uint32_t hash;
    FUN_141b107a0(&hash, *a_key, 0);
    return FUN_140c93470(map, map->entries, hash, a_key, &result);
}
}   // namespace f4m_140c9e2e0

// @f4 0x140c9e330
namespace f4m_140c9e330 {
struct UnkMap_140c9e330
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

struct UnkOwner_140c9e330
{
    uint64_t unk00;
    UnkMap_140c9e330 map;  // 08
};

void FUN_141b107a0(uint32_t* a_hash, uint32_t a_key, uint32_t a_seed);
bool FUN_140c93560(UnkMap_140c9e330* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, bool* a_result);

bool FUN_140c9e330(UnkOwner_140c9e330* a_this, const uint32_t* a_key)
{
    UnkMap_140c9e330* map = &a_this->map;
    bool result;
    uint32_t hash;
    FUN_141b107a0(&hash, *a_key, 0);
    return FUN_140c93560(map, map->entries, hash, a_key, &result);
}
}   // namespace f4m_140c9e330

// @f4 0x140c9e380
namespace f4m_140c9e380 {
struct ScatterTable64;
struct ScatterTableEntry64;

// The removed entry's copy.  src: reasoned name
struct RemovedEntry {
    uint64_t key;
    uint64_t value;
};

bool FUN_140c932e0(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key, RemovedEntry* removed);

// Removes the key, discarding the removed entry.
bool FUN_140c9e380(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key)
{
    RemovedEntry removed;
    return FUN_140c932e0(table, entries, count, key, &removed);
}
}   // namespace f4m_140c9e380

// @f4 0x140c9e3a0
namespace f4m_140c9e3a0 {
struct ScatterTable64;
struct ScatterTableEntry64;

// The removed entry's copy.  src: reasoned name
struct RemovedEntry {
    uint64_t key;
    uint64_t value;
};

bool FUN_140c933b0(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key, RemovedEntry* removed);

// Removes the key, discarding the removed entry.
bool FUN_140c9e3a0(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key)
{
    RemovedEntry removed;
    return FUN_140c933b0(table, entries, count, key, &removed);
}
}   // namespace f4m_140c9e3a0

// @f4 0x140c9e3c0
namespace f4m_140c9e3c0 {
struct ScatterTable64;
struct ScatterTableEntry64;

// The removed entry's copy.  src: reasoned name
struct RemovedEntry {
    uint64_t key;
    uint64_t value;
};

bool FUN_140c93470(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key, RemovedEntry* removed);

// Removes the key, discarding the removed entry.
bool FUN_140c9e3c0(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key)
{
    RemovedEntry removed;
    return FUN_140c93470(table, entries, count, key, &removed);
}
}   // namespace f4m_140c9e3c0

// @f4 0x140c9e3e0
namespace f4m_140c9e3e0 {
struct ScatterTable64;
struct ScatterTableEntry64;

// The removed entry's copy.  src: reasoned name
struct RemovedEntry {
    uint64_t key;
    uint64_t value;
};

bool FUN_140c93560(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key, RemovedEntry* removed);

// Removes the key, discarding the removed entry.
bool FUN_140c9e3e0(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key)
{
    RemovedEntry removed;
    return FUN_140c93560(table, entries, count, key, &removed);
}
}   // namespace f4m_140c9e3e0

// @f4 0x140c9e400
namespace f4m_140c9e400 {
struct ScatterTable64;
struct ScatterTableEntry64;

// The removed entry's copy.  src: reasoned name
struct RemovedEntry {
    uint64_t key;
    uint64_t value;
};

bool FUN_140c93650(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key, RemovedEntry* removed);

// Removes the key, discarding the removed entry.
bool FUN_140c9e400(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key)
{
    RemovedEntry removed;
    return FUN_140c93650(table, entries, count, key, &removed);
}
}   // namespace f4m_140c9e400

// @f4 0x140c9e420
namespace f4m_140c9e420 {
namespace TESAudio {
namespace VoiceCategoryMgmt {
class SpeechEntry;
}
}

struct BSTSmartPointerIntrusiveRefCount;

// A counted reference to an object.  src: PC_PDB_2019 (class name)
template <class T, class RefCount>
class BSTSmartPointer
{
public:
    T* object;
};

// Points at one element of a BSTArray.  src: PC_PDB_2019 (class name)
template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* item) : ptr(item) {}
    BSTArrayIterator(const BSTArrayIterator& other) : ptr(other.ptr) {}
    ~BSTArrayIterator() {}

    T* ptr;
};

// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // src: PC_PDB_2019
    void Remove(uint32_t index, uint32_t count);

    uint32_t IndexOf(BSTArrayIterator<T> it) { return static_cast<uint32_t>(it.ptr - static_cast<T*>(this->data)); }

    BSTArrayIterator<T> RemoveAt(BSTArrayIterator<T> it);
};

// Removes the element the iterator points at; returns an iterator to the element now at that index.
// src: PC_PDB_2019 0x140c9e420
template <class T, class Allocator>
BSTArrayIterator<T> BSTArray<T, Allocator>::RemoveAt(BSTArrayIterator<T> it)
{
    uint32_t index = IndexOf(it);
    Remove(index, 1);
    return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + index);
}

template BSTArrayIterator<BSTSmartPointer<TESAudio::VoiceCategoryMgmt::SpeechEntry, BSTSmartPointerIntrusiveRefCount> > BSTArray<BSTSmartPointer<TESAudio::VoiceCategoryMgmt::SpeechEntry, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::RemoveAt(BSTArrayIterator<BSTSmartPointer<TESAudio::VoiceCategoryMgmt::SpeechEntry, BSTSmartPointerIntrusiveRefCount> >);
}   // namespace f4m_140c9e420

// @f4 0x140c9e490
namespace f4m_140c9e490 {
// FUN_140c9e490: hashes a 32-bit key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void FUN_141b107a0(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);

struct Table_140c9e490
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void FUN_140c93210(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* const& a_value);
};

struct Owner_140c9e490
{
	void*           vtbl;   // 00
	Table_140c9e490 table;  // 08

	void FUN_140c9e490(const uint32_t& a_key, void* a_value);
};
void Owner_140c9e490::FUN_140c9e490(const uint32_t& a_key, void* a_value)
{
	Table_140c9e490* t = &table;
	uint32_t hash;
	FUN_141b107a0(&hash, a_key, 0);
	void* value = a_value;
	t->FUN_140c93210(t->entries, hash, a_key, value);
}
}   // namespace f4m_140c9e490

// @f4 0x140c9e4f0
namespace f4m_140c9e4f0 {
struct Arg;

// An 8-byte value passed by copy.  src: reasoned name
struct Value {
    void* data;
};

void FUN_140c93210(Arg* a, Arg* b, Arg* c, Arg* d, Value* value);

// Forwards the call, passing the fifth argument wrapped in a value by address.
void FUN_140c9e4f0(Arg* a, Arg* b, Arg* c, Arg* d, void* data)
{
    Value value;
    value.data = data;
    FUN_140c93210(a, b, c, d, &value);
}
}   // namespace f4m_140c9e4f0

// @f4 0x140c9e520
namespace f4m_140c9e520 {
// FUN_140c9e520: hashes a 32-bit key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void FUN_141b107a0(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);  // hashes a 32-bit key

struct Table_140c9e520
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void FUN_140c93210(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* const& a_value);
	void FUN_140c9e520(const uint32_t& a_key, void* a_value);
};

void Table_140c9e520::FUN_140c9e520(const uint32_t& a_key, void* a_value)
{
	Table_140c9e520* t = this;
	uint32_t hash;
	FUN_141b107a0(&hash, a_key, 0);
	void* value = a_value;
	t->FUN_140c93210(t->entries, hash, a_key, value);
}
}   // namespace f4m_140c9e520

// @f4 0x140c9e580
namespace f4m_140c9e580 {
// BSTScatterTableEntry<BSPointerHandle<TESObjectREFR>, BSTSmartPointer<RefAnimSounds>, ...>
struct ScatterEntry
{
    unsigned int Key;      // +0
    void* Value;           // +8
    ScatterEntry* pNext;   // +0x10
};

// BSTScatterTableBase for animation-sound references
struct ScatterTable
{
    unsigned char gap0;
    unsigned int uiSize;               // +4
    unsigned int uiFree;               // +8
    unsigned int uiLastFree;           // +0xC
    ScatterEntry* pTerminator;         // +0x10
    unsigned char gap18;
    ScatterEntry* pTable;              // +0x20
};

// Iterator of the same table
struct ScatterIterator
{
    ScatterEntry* pCurr;
    ScatterEntry* pEnd;
};

static bool IsEmpty(const ScatterEntry* entry, const ScatterEntry* end)
{
    return entry < end && entry->pNext == nullptr;
}

extern "C" void FUN_141b107a0(unsigned int* aiCRC, unsigned int key, int seed);
extern "C" void FUN_140c98f90(void* destination, const void* source);
extern "C" void FUN_140c98790(ScatterEntry* entry);

// BSTScatterTableBase<...>::RemoveAtImpl  // src: PC_PDB_2019 0x140170950
ScatterIterator* FUN_140c9e580(ScatterTable* table, ScatterIterator* result, const ScatterIterator* where)
{
    ScatterEntry* pCurr = where->pCurr;
    if (pCurr != nullptr)
    {
        ScatterEntry* pNext = pCurr->pNext;
        if (pNext != nullptr)
        {
            if (pNext == table->pTerminator)
            {
                unsigned int aiCRC;
                FUN_141b107a0(&aiCRC, pCurr->Key, 0);
                ScatterEntry* bucket = &table->pTable[aiCRC & (unsigned __int64)(table->uiSize - 1)];
                if (bucket != pCurr)
                {
                    ScatterEntry* predecessor = bucket;
                    ScatterEntry** link = &bucket->pNext;
                    if (predecessor->pNext != pCurr)
                    {
                        do
                        {
                            predecessor = *link;
                            link = &predecessor->pNext;
                        } while (predecessor->pNext != pCurr);
                    }
                    predecessor->pNext = table->pTerminator;
                }
                pNext = pCurr;
                ++pCurr;
            }
            else
            {
                pCurr->Key = pNext->Key;

                FUN_140c98f90(&pCurr->Value, &pNext->Value);
                pCurr->pNext = pNext->pNext;
                if (pNext < pCurr)
                    ++pCurr;
            }
            FUN_140c98790(pNext);
            ++table->uiFree;
        }
        while (IsEmpty(pCurr, where->pEnd))
            ++pCurr;
    }
    ScatterEntry* pEnd = where->pEnd;
    result->pCurr = pCurr;
    result->pEnd = pEnd;
    return result;
}
}   // namespace f4m_140c9e580

// @f4 0x140c9e670
namespace f4m_140c9e670 {
struct UnkMap_140c9e670
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

struct UnkOwner_140c9e670
{
    uint64_t unk00;
    UnkMap_140c9e670 map;  // 08
};

void FUN_141b107a0(uint32_t* a_hash, uint32_t a_key, uint32_t a_seed);
bool FUN_140c933b0(UnkMap_140c9e670* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, bool* a_result);

bool FUN_140c9e670(UnkOwner_140c9e670* a_this, const uint32_t* a_key)
{
    UnkMap_140c9e670* map = &a_this->map;
    bool result;
    uint32_t hash;
    FUN_141b107a0(&hash, *a_key, 0);
    return FUN_140c933b0(map, map->entries, hash, a_key, &result);
}
}   // namespace f4m_140c9e670

// @f4 0x140c9e6c0
namespace f4m_140c9e6c0 {
struct UnkMap_140c9e6c0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

struct UnkOwner_140c9e6c0
{
    uint64_t unk00;
    UnkMap_140c9e6c0 map;  // 08
};

void FUN_141b107a0(uint32_t* a_hash, uint32_t a_key, uint32_t a_seed);
bool FUN_140c93650(UnkMap_140c9e6c0* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, bool* a_result);

bool FUN_140c9e6c0(UnkOwner_140c9e6c0* a_this, const uint32_t* a_key)
{
    UnkMap_140c9e6c0* map = &a_this->map;
    bool result;
    uint32_t hash;
    FUN_141b107a0(&hash, *a_key, 0);
    return FUN_140c93650(map, map->entries, hash, a_key, &result);
}
}   // namespace f4m_140c9e6c0

// @f4 0x140c9e710
namespace f4m_140c9e710 {
void FUN_140c9e710(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_140c9e710

// @f4 0x140c9e770
namespace f4m_140c9e770 {
// addr: 0x140fdee10
// src: reasoned from PC_PDB_2019 0x140fdee10 (BSTArray<BSPointerHandleSmartPointer<Projectile handle>,BSTArrayHeapAllocator>::RemoveFast)

struct Item_140fdee10
{
    uint64_t ptr;
};

class Iterator_140fdee10
{
public:
    Iterator_140fdee10() : pItem(0) {}
    Iterator_140fdee10(Item_140fdee10* apItem) : pItem(apItem) {}
    Iterator_140fdee10(const Iterator_140fdee10& arOther) : pItem(arOther.pItem) {}

    Item_140fdee10* pItem;
};

class Array_140fdee10
{
public:
    bool empty() const { return uiSize == 0; }

    unsigned int IndexOf(Iterator_140fdee10 aWhere)
    {
        return static_cast<unsigned int>(aWhere.pItem - pData);
    }

    Iterator_140fdee10 At(unsigned int auiIndex)
    {
        if (empty())
            return Iterator_140fdee10();
        return Iterator_140fdee10(pData + auiIndex);
    }

    void FUN_140c9e7e0(unsigned int auiIndex, unsigned int auiHowMany);
    Iterator_140fdee10 FUN_140c9e770(Iterator_140fdee10 aWhere);

    Item_140fdee10* pData;   // 00
    uint32_t uiCapacity;     // 08
    uint32_t uiPad;          // 0c
    uint32_t uiSize;         // 10
};

Iterator_140fdee10 Array_140fdee10::FUN_140c9e770(Iterator_140fdee10 aWhere)
{
    unsigned int uiIndex = IndexOf(aWhere);
    FUN_140c9e7e0(uiIndex, 1);
    return At(uiIndex);
}
}   // namespace f4m_140c9e770

// @f4 0x140c9e7e0
namespace f4m_140c9e7e0 {
extern void FUN_140c9af70(void* self, uint32_t index, uint32_t count);

void FUN_140c9e7e0(void* self, uint32_t index, uint32_t count)
{
    uint8_t* raw = static_cast<uint8_t*>(self);
    BSTArrayBase* base = reinterpret_cast<BSTArrayBase*>(raw + 0x10);
    uint32_t tail = base->size - index - count;
    uint32_t moveCount = (tail < count) ? tail : count;
    FUN_140c9af70(self, index, count);
    base->MoveItems(*reinterpret_cast<void**>(raw), index, base->size - moveCount, moveCount, 0x8);
    base->size -= count;
}
}   // namespace f4m_140c9e7e0

// @f4 0x140c9e860
namespace f4m_140c9e860 {
struct UnkMap_140c9e860
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;
};

void FUN_141b107a0(uint32_t* out, uint32_t key, uint32_t seed);
void* FUN_140c932e0(UnkMap_140c9e860* map, void* entries, uint32_t hash, const uint32_t* key, bool* found);

void* FUN_140c9e860(UnkMap_140c9e860* map, const uint32_t* key)
{
    uint32_t hash;
    FUN_141b107a0(&hash, *key, 0);
    bool found;
    return FUN_140c932e0(map, map->entries, hash, key, &found);
}
}   // namespace f4m_140c9e860

// @f4 0x140c9e8b0
namespace f4m_140c9e8b0 {
struct UnkMap_140c9e8b0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;
};

void FUN_141b107a0(uint32_t* out, uint32_t key, uint32_t seed);
void* FUN_140c933b0(UnkMap_140c9e8b0* map, void* entries, uint32_t hash, const uint32_t* key, bool* found);

void* FUN_140c9e8b0(UnkMap_140c9e8b0* map, const uint32_t* key)
{
    uint32_t hash;
    FUN_141b107a0(&hash, *key, 0);
    bool found;
    return FUN_140c933b0(map, map->entries, hash, key, &found);
}
}   // namespace f4m_140c9e8b0

// @f4 0x140c9e900
namespace f4m_140c9e900 {
struct UnkMap_140c9e900
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;
};

void FUN_141b107a0(uint32_t* out, uint32_t key, uint32_t seed);
void* FUN_140c93470(UnkMap_140c9e900* map, void* entries, uint32_t hash, const uint32_t* key, bool* found);

void* FUN_140c9e900(UnkMap_140c9e900* map, const uint32_t* key)
{
    uint32_t hash;
    FUN_141b107a0(&hash, *key, 0);
    bool found;
    return FUN_140c93470(map, map->entries, hash, key, &found);
}
}   // namespace f4m_140c9e900

// @f4 0x140c9e950
namespace f4m_140c9e950 {
struct UnkMap_140c9e950
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;
};

void FUN_141b107a0(uint32_t* out, uint32_t key, uint32_t seed);
void* FUN_140c93560(UnkMap_140c9e950* map, void* entries, uint32_t hash, const uint32_t* key, bool* found);

void* FUN_140c9e950(UnkMap_140c9e950* map, const uint32_t* key)
{
    uint32_t hash;
    FUN_141b107a0(&hash, *key, 0);
    bool found;
    return FUN_140c93560(map, map->entries, hash, key, &found);
}
}   // namespace f4m_140c9e950

// @f4 0x140c9e9a0
namespace f4m_140c9e9a0 {
struct UnkMap_140c9e9a0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;
};

void FUN_141b107a0(uint32_t* out, uint32_t key, uint32_t seed);
void* FUN_140c93650(UnkMap_140c9e9a0* map, void* entries, uint32_t hash, const uint32_t* key, bool* found);

void* FUN_140c9e9a0(UnkMap_140c9e9a0* map, const uint32_t* key)
{
    uint32_t hash;
    FUN_141b107a0(&hash, *key, 0);
    bool found;
    return FUN_140c93650(map, map->entries, hash, key, &found);
}
}   // namespace f4m_140c9e9a0

// @f4 0x140c9ea30
namespace f4m_140c9ea30 {
// FUN_140c9ea30: variadic wrapper that forwards its arguments as a va_list.
void FUN_140ca0490(void* target, const char* format, va_list args);

void FUN_140c9ea30(void* target, const char* format, ...)
{
    va_list args;
    va_start(args, format);
    FUN_140ca0490(target, format, args);
}
}   // namespace f4m_140c9ea30

// @f4 0x140c9ea80
namespace f4m_140c9ea80 {
struct _140c9ea80_StaticString {
    char buf[0x80];
    char* data;
    uint16_t len;
    uint16_t cap;

    // Copies up to maxLen characters into fixed inline buffer storage.
    // src: reasoned name
    bool Set_140c9ea80(const char* src, size_t maxLen);
};


bool _140c9ea80_StaticString::Set_140c9ea80(const char* src, size_t maxLen) {
    size_t slen = src ? strlen(src) : 0;
    if (!maxLen) {
        maxLen = slen + 1;
    } else {
        ++maxLen;
    }
    if (maxLen > cap) {
        data = buf;
        cap = 0x80;
        if (maxLen > 0x80) {
            maxLen = 0x80;
        }
    }
    if (maxLen <= slen) {
        slen = maxLen - 1;
    }
    if (data) {
        if (src) {
            if (cap >= 1) {
                size_t copyCap = (cap < slen) ? cap : slen;
                if (src + slen > data && data + copyCap > src) {
                    memmove_s(data, copyCap, src, slen);
                } else {
                    memcpy_s(data, copyCap, src, slen);
                }
                data[slen] = '\0';
                len = (uint16_t)(slen <= 0xffff ? slen : 0xffff);
            } else {
                len = 0;
            }
        } else if (maxLen) {
            *data = '\0';
            len = 0;
        } else {
            data = 0;
            len = 0;
            cap = 0;
        }
    }
    return slen != 0;
}
}   // namespace f4m_140c9ea80

// @f4 0x140c9ec00
namespace f4m_140c9ec00 {
struct ScatterEntry
{
    uint32_t key;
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

extern ScatterEntry* FUN_140c9baf0(ScatterTable* table, ScatterEntry* entries);
extern void FUN_141b107a0(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool FUN_140c9ec00(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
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
            ScatterEntry* freeEntry = FUN_140c9baf0(table, entries);
            uint32_t residentHash;
            FUN_141b107a0(&residentHash, bucket->key, 0);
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
}   // namespace f4m_140c9ec00

// @f4 0x140c9ed50
namespace f4m_140c9ed50 {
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
bool FUN_140c9ed50(SetTable* table, SetEntry* entries, uint32_t hash, const SetEntry* value)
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
}   // namespace f4m_140c9ed50

// @f4 0x140c9eef0
namespace f4m_140c9eef0 {
// BSTScatterTable<uint64_t, uint64_t>  // src: modding community
class BSTScatterTable {
public:
    // src: modding community
    struct Entry {
        uint64_t key;
        uint64_t value;
        Entry* next;
    };

    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    Entry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertNoGrow instantiation; exact owner unverified
    bool FUN_140c9eef0(Entry* entries, uint32_t hash, const Entry* entry);
};

extern "C" {
// src: reasoned
BSTScatterTable::Entry* FUN_140c9bba0(BSTScatterTable* table, BSTScatterTable::Entry* entries);
// src: reasoned
void FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool BSTScatterTable::FUN_140c9eef0(Entry* entries, uint32_t hash, const Entry* entry) {
    bool result = false;
    if (entries) {
        Entry* bucket = &entries[hash & (capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(Entry), entry, sizeof(Entry));
            bucket->next = sentinel;
            --freeCount;
        } else {
            Entry* freeSlot = FUN_140c9bba0(this, entries);
            uint32_t existingHash;
            FUN_141b10830(&existingHash, bucket->key, 0);
            Entry* home = &entries[existingHash & (capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeSlot, sizeof(Entry), entry, sizeof(Entry));
                freeSlot->next = bucket->next;
                bucket->next = freeSlot;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeSlot, sizeof(Entry), bucket, sizeof(Entry));
                home->next = freeSlot;
                memcpy_s(bucket, sizeof(Entry), entry, sizeof(Entry));
                bucket->next = sentinel;
            }
        }
        result = true;
    }
    return result;
}
}   // namespace f4m_140c9eef0
