// src/f4staging/f4blk_140b90000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>

// @f4 0x140b98190
namespace f4m_140b98190 {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void FUN_141b0f2e0(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void FUN_141b107a0(uint32_t* outHash, uint16_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager DAT_1438cc980;
// src: reasoned
extern "C" uint32_t DAT_1438cce00;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        return &DAT_1438cc980;
    }
};

// BSTScatterTable<uint16_t, uint64_t> entry; value type unverified  // src: modding community
struct ScatterEntry {
    uint16_t key;
    uint64_t value;
    ScatterEntry* next;
};

// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void FUN_140b982b0(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

// BSTScatterTable  // src: modding community
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable<uint16_t, uint64_t>::Grow instantiation; exact owner unverified
    void FUN_140b98190();
};

void BSTScatterTable::FUN_140b98190() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        FUN_141b0efd0(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(ScatterEntry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                FUN_141b107a0(&hash, entry->key, 0);
                FUN_140b982b0(this, entries, hash, entry);
            }
            ++entry;
        }
        FUN_141b0f2e0(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace f4m_140b98190

// @f4 0x140b982b0
namespace f4m_140b982b0 {
struct ScatterEntry_140b982b0 {
    uint16_t key;
    uint8_t valueBytes[0xe];
    ScatterEntry_140b982b0* next;
};

struct ScatterTable_140b982b0;
extern ScatterEntry_140b982b0* FUN_140b97c00(ScatterTable_140b982b0* table, ScatterEntry_140b982b0* entries);
extern void FUN_141b107a0(uint32_t* outHash, uint16_t key, uint32_t seed);

struct ScatterTable_140b982b0 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_140b982b0* sentinel;

    // src: reasoned name (insert pre-packed scatter table entry without growing)
    bool InsertEntry(ScatterEntry_140b982b0* entries, uint32_t hash, const ScatterEntry_140b982b0* entry);
};

bool ScatterTable_140b982b0::InsertEntry(ScatterEntry_140b982b0* entries, uint32_t hash, const ScatterEntry_140b982b0* entry) {
    bool result = false;
    if (entries) {
        ScatterEntry_140b982b0* bucket = &entries[hash & (capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(ScatterEntry_140b982b0), entry, sizeof(ScatterEntry_140b982b0));
            bucket->next = sentinel;
            --freeCount;
        } else {
            ScatterEntry_140b982b0* freeSlot = FUN_140b97c00(this, entries);
            uint32_t existingHash;
            FUN_141b107a0(&existingHash, bucket->key, 0);
            ScatterEntry_140b982b0* home = &entries[existingHash & (capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeSlot, sizeof(ScatterEntry_140b982b0), entry, sizeof(ScatterEntry_140b982b0));
                freeSlot->next = bucket->next;
                bucket->next = freeSlot;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeSlot, sizeof(ScatterEntry_140b982b0), bucket, sizeof(ScatterEntry_140b982b0));
                home->next = freeSlot;
                memcpy_s(bucket, sizeof(ScatterEntry_140b982b0), entry, sizeof(ScatterEntry_140b982b0));
                bucket->next = sentinel;
            }
        }
        result = true;
    }
    return result;
}
}   // namespace f4m_140b982b0

// @f4 0x140b98400
namespace f4m_140b98400 {
void FUN_141b107a0(unsigned int* a_hash, unsigned short a_key, unsigned int a_seed);

struct HashTable_140748940_140b98400
{
    void* unk00;    // 0x00
    void* unk08;    // 0x08
    void* unk10;    // 0x10
    void* unk18;    // 0x18
    void* entries;  // 0x20

    bool FUN_140b972b0(void* a_entries, unsigned int a_hash, const unsigned short* a_key, void* a_value, bool* a_existed);
    void FUN_140b98190();

    static unsigned int HashKey(unsigned short a_key)
    {
        unsigned int crc;
        FUN_141b107a0(&crc, a_key, 0);
        return crc;
    }

    void FUN_140b98400(const unsigned short* a_key, void* a_value);
};

void HashTable_140748940_140b98400::FUN_140b98400(const unsigned short* a_key, void* a_value)
{
    const unsigned int hash = HashKey(*a_key);
    bool existed;
    while (!FUN_140b972b0(entries, hash, a_key, a_value, &existed)) {
        FUN_140b98190();
    }
}
}   // namespace f4m_140b98400

// @f4 0x140b984f0
namespace f4m_140b984f0 {
extern "C" {
void FUN_1400244d0(BSSpinLock* lock, const char* name);
void FUN_1409e6c50(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    FUN_1400244d0(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void FUN_140b984f0(BSTEventSink* sink);
};

void BSTEventSource::FUN_140b984f0(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            FUN_1409e6c50(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_140b984f0

// @f4 0x140b98700
namespace f4m_140b98700 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140b98700(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140b98700

// @f4 0x140b98750
namespace f4m_140b98750 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140b98750(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140b98750

// @f4 0x140b987a0
namespace f4m_140b987a0 {
extern char DAT_142d23338;

struct VtableObject {
    void* vtable;
};

void FUN_140b9ff90(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* FUN_140b987a0(VtableObject* object)
{
    FUN_140b9ff90(object);
    object->vtable = &DAT_142d23338;
    return object;
}
}   // namespace f4m_140b987a0

// @f4 0x140b987d0
namespace f4m_140b987d0 {
namespace Scaleform
{
// Reference-counted render object (AddRef/Release are not inlined here).
class RefCountImpl_140b987d0
{
public:
    void FUN_14210ebf0() throw();       // AddRef
    void FUN_142107210() throw();       // Release
};

template <class C>
class Ptr
{
public:
    explicit Ptr(C* object) throw()
    {
        if (object)
            object->FUN_14210ebf0();
        pObject = object;
    }
    ~Ptr() throw()
    {
        if (pObject)
            pObject->FUN_142107210();
    }

    C* pObject;
};

namespace GFx
{

// src: Scaleform GFx 4 SDK (layout and type codes)
class Value
{
public:
    enum ValueType
    {
        VT_Undefined = 0x00,
        VT_Array = 0x09,
        VT_DisplayObject = 0x0A,

        VTC_ManagedBit = 0x40,
        VTC_TypeMask = 0x8F
    };

    class ObjectInterface
    {
    public:
        bool FUN_1420a8060(void* data, const char* name, Value* value, bool isDisplayObject) const throw();   // GetMember
        bool FUN_1420c74f0(void* data, uint32_t index, int32_t count) throw();                               // RemoveElements
        void FUN_1420b9c80(Value* value, void* data) throw();                                               // ObjectRelease

        void* vtable;                           // 0x00
        RefCountImpl_140b987d0* pMovieRoot;     // 0x08
    };

    Value() throw() : pObjectInterface(0), Type(VT_Undefined) {}
    ~Value() throw()
    {
        if (IsManagedValue())
            pObjectInterface->FUN_1420b9c80(this, mValue);
    }

    bool IsManagedValue() const { return ((uint32_t)Type >> 6) & 1; }
    ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    bool IsArray() const { return GetType() == VT_Array; }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }

    bool GetMember(const char* name, Value* value) const
    {
        return pObjectInterface->FUN_1420a8060(mValue, name, value, IsDisplayObject());
    }
    bool ClearElements() { return pObjectInterface->FUN_1420c74f0(mValue, 0, -1); }

    ObjectInterface* pObjectInterface;  // 0x00
    ValueType Type;                     // 0x08
    void* mValue;                       // 0x10
};

}
}

// The player's perk list (src: symbol map name ReadValue28 / ObjectWithValue28).
struct ObjectWithValue28
{
    char pad00[0x18];
    void** perks;           // 0x18
};

uint32_t ReadValue28(const ObjectWithValue28* object) throw();     // perk count

struct PlayerCharacter_140b987d0
{
    char pad000[0x320];
    ObjectWithValue28* perkList;        // 0x320
};

extern PlayerCharacter_140b987d0* DAT_1458d0af0;   // the player

struct PerkEntryBuilder_140b987d0
{
    Scaleform::Ptr<Scaleform::RefCountImpl_140b987d0>* movie;
    Scaleform::GFx::Value* list;

    void FUN_140b98930(void* perk) throw();       // appends one perk entry to the list
};

// src: RTTI (class name)
class PipboyPerksMenu
{
public:
    void FUN_140b987d0();

    void* vtable;                           // 0x00
    Scaleform::GFx::Value* menuObject;      // 0x08
};

// Virtual slot 2: rebuilds the menu's "PerksList" array from the player's perks.
void PipboyPerksMenu::FUN_140b987d0()
{
    Scaleform::GFx::Value perksList;
    PlayerCharacter_140b987d0* player = DAT_1458d0af0;
    menuObject->GetMember("PerksList", &perksList);
    if (perksList.IsArray())
    {
        perksList.ClearElements();
        Scaleform::Ptr<Scaleform::RefCountImpl_140b987d0> movie(perksList.pObjectInterface->pMovieRoot);
        PerkEntryBuilder_140b987d0 builder = { &movie, &perksList };
        for (uint32_t i = 0; i < ReadValue28(player->perkList); ++i)
            builder.FUN_140b98930(player->perkList->perks[i]);
    }
}
}   // namespace f4m_140b987d0

// @f4 0x140b98f60
namespace f4m_140b98f60 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140b98f60(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140b98f60

// @f4 0x140b98fe0
namespace f4m_140b98fe0 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140b98fe0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140b98fe0
