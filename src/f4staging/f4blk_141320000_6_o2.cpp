// src/f4staging/f4blk_141320000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <string.h>
#include "BSSpinLock.h"
#include <intrin.h>
#include <atomic>

// @f4 0x141326050
namespace f4m_141326050 {
// Callees bound to their own addresses, declared with the signatures used here.
void FUN_141b10830(int* out, const void* key, int mode);
void FUN_141321510(void* object, const void* value, int code, void* owner, void** result);

// A command entry carries a target pointer at offset 0x20.
struct CommandRecord {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    const void* target;
};

struct Container {
    void* unk00;
    CommandRecord command;
};

struct Source {
    const void* key;
};

// Resolve a source's code, then dispatch the command with the caller's value.
void FUN_141326050(Container* container, Source* source, void* value) {
    CommandRecord* cmd = &container->command;
    int code;
    FUN_141b10830(&code, source->key, 0);

    __declspec(align(16)) void* result = value;
    FUN_141321510(cmd, cmd->target, code, source, &result);
}
}   // namespace f4m_141326050

// @f4 0x1413260b0
namespace f4m_1413260b0 {
void FUN_141321510(void* object, void* source, void* count, void* context, void*& value);

void FUN_1413260b0(void* object, void* source, void* count, void* context, void* value)
{
    void* copy = value;
    FUN_141321510(object, source, count, context, copy);
}
}   // namespace f4m_1413260b0

// @f4 0x1413260e0
namespace f4m_1413260e0 {
// FUN_1413260e0: hashes a pointer key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void FUN_141b10830(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table_1413260e0
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void FUN_141321510(void* a_entries, uint32_t a_hash, void* const& a_key, void* const& a_value);
	void FUN_1413260e0(void* const& a_key, void* a_value);
};

void Table_1413260e0::FUN_1413260e0(void* const& a_key, void* a_value)
{
	Table_1413260e0* t = this;
	uint32_t hash;
	FUN_141b10830(&hash, a_key, 0);
	void* value = a_value;
	t->FUN_141321510(t->entries, hash, a_key, value);
}
}   // namespace f4m_1413260e0

// @f4 0x141326190
namespace f4m_141326190 {
struct SetEntry
{
    uint64_t key;
    uint64_t data[2];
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
bool FUN_141326190(SetTable* table, SetEntry* entries, uint32_t hash, const SetEntry* value)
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
}   // namespace f4m_141326190

// @f4 0x141326330
namespace f4m_141326330 {
extern "C" uint32_t __fastcall FUN_141b10830(uint32_t* hashOut, uint64_t key, uint32_t seed);

struct _141326330_Entry {
    uint64_t key;
    uint8_t data[0x20];
    _141326330_Entry* next;
};


class _141326330_Table {
public:
    uint32_t unk0;
    uint32_t cap;
    uint32_t freeCount;
    uint32_t freeCursor;
    _141326330_Entry* sentinel;

    // src: reasoned name
    bool InsertEntry(_141326330_Entry* entries, uint32_t hash, const _141326330_Entry* src);
};


// Inserts a 48-byte scatter-table entry with Robin-Hood-style chain relocation.
bool _141326330_Table::InsertEntry(_141326330_Entry* entries, uint32_t hash, const _141326330_Entry* src) {
    if (entries) {
        uint32_t mask = cap - 1;
        _141326330_Entry* slot = entries + (hash & mask);
        if (!slot->next) {
            memcpy_s(slot, sizeof(*slot), src, sizeof(*slot));
            slot->next = sentinel;
            --freeCount;
            return true;
        }
        _141326330_Entry* freeSlot = 0;
        if (freeCount) {
            do {
                freeCursor = (freeCursor - 1) & mask;
                _141326330_Entry* cand = entries + freeCursor;
                if (!cand->next) {
                    freeSlot = cand;
                }
            } while (!freeSlot);
            --freeCount;
        }
        uint32_t bh;
        FUN_141b10830(&bh, slot->key, 0);
        _141326330_Entry* head = entries + (bh & (cap - 1));
        if (slot == head) {
            memcpy_s(freeSlot, sizeof(*slot), src, sizeof(*slot));
            freeSlot->next = slot->next;
            slot->next = freeSlot;
        } else {
            _141326330_Entry* prev = head;
            while (prev->next != slot) {
                prev = prev->next;
            }
            memcpy_s(freeSlot, sizeof(*slot), slot, sizeof(*slot));
            prev->next = freeSlot;
            memcpy_s(slot, sizeof(*slot), src, sizeof(*slot));
            slot->next = sentinel;
        }
        return true;
    }
    return false;
}
}   // namespace f4m_141326330

// @f4 0x1413264d0
namespace f4m_1413264d0 {
struct HashMap_1413264d0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_1413226d0(HashMap_1413264d0* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_141325da0(HashMap_1413264d0* map);

void FUN_1413264d0(HashMap_1413264d0* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_1413226d0(map, map->entries, keyHash, key, value, &result))
        FUN_141325da0(map);
}
}   // namespace f4m_1413264d0

// @f4 0x141326560
namespace f4m_141326560 {
struct HashMap_141326560
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_141322850(HashMap_141326560* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_141325e70(HashMap_141326560* map);

void FUN_141326560(HashMap_141326560* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_141322850(map, map->entries, keyHash, key, value, &result))
        FUN_141325e70(map);
}
}   // namespace f4m_141326560

// @f4 0x141326980
namespace f4m_141326980 {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

struct HolotapeChatterEvent;
struct HolotapePlayEvent;
struct TESContainerChangedEvent;
struct TESEquipEvent;

template <class Event>
class __declspec(novtable) BSTEventSink
{
public:
    virtual ~BSTEventSink() {}
    virtual void ProcessEvent(const Event* event, void* source) = 0;
};

namespace BSScript
{
    class IVirtualMachine
    {
    public:
        virtual ~IVirtualMachine();
        volatile long refCount;     // 0x08
    };
}

template <class T>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : ptr(0) {}
    BSTSmartPointer& operator=(T* p)
    {
        T* old = ptr;
        if (p != old)
        {
            if (p)
                _InterlockedIncrement(&p->refCount);
            ptr = p;
            if (old && AtomicDecrement(&old->refCount) == 0)
                delete old;
        }
        return *this;
    }
    T* ptr;
};

namespace GameScript
{
    class HandlePolicy;
    class InventoryEventHandler;
}

class GameVM
{
public:
    char pad00[0xb0];
    BSScript::IVirtualMachine* pImpl;           // 0xb0
    char padb8[0x1e0 - 0xb8];
    char kHandlePolicy[1];                      // 0x1e0
};
extern GameVM* DAT_1458d3308;       // GameVM* pinstanceS
extern GameScript::InventoryEventHandler* DAT_145adcde0;    // InventoryEventHandler* pinstanceS
extern char DAT_14380e628;          // 0xdeadbeef marker

template <class T>
class BSTSingletonSDM
{
public:
    BSTSingletonSDM() { DAT_145adcde0 = static_cast<T*>(this); }
    char pad;
};

struct InventoryFilterLock_141326980 : BSSpinLock
{
    InventoryFilterLock_141326980() throw() { owningThread = 0; lockCount = 0; }
};

struct InventoryFilters_141326980
{
    InventoryFilters_141326980() throw() : f54(0), f58(0), f5c(0), marker(&DAT_14380e628), pTable(0) {}
    char pad48[0x0c];
    uint32_t f54;
    uint32_t f58;
    uint32_t f5c;
    void* marker;       // 0x60
    char pad68[8];
    void* pTable;       // 0x70
};

namespace GameScript
{
    class InventoryEventHandler
        : public BSTEventSink<HolotapeChatterEvent>,
          public BSTEventSink<HolotapePlayEvent>,
          public BSTEventSink<TESContainerChangedEvent>,
          public BSTEventSink<TESEquipEvent>,
          public BSTSingletonSDM<InventoryEventHandler>
    {
    public:
        InventoryEventHandler(GameVM* apGameVM);
        virtual void ProcessEvent(const HolotapeChatterEvent* event, void* source);
        virtual void ProcessEvent(const HolotapePlayEvent* event, void* source);
        virtual void ProcessEvent(const TESContainerChangedEvent* event, void* source);
        virtual void ProcessEvent(const TESEquipEvent* event, void* source);

        GameVM& rGameVM;                            // 0x28
        HandlePolicy& rHandlePolicy;                // 0x30
        BSTSmartPointer<BSScript::IVirtualMachine> pVM;   // 0x38
        InventoryFilterLock_141326980 InventoryFilterLock;   // 0x40
        InventoryFilters_141326980 InventoryFilters;     // 0x48
    };

    // src: PC_PDB_2019 0x141326980
    InventoryEventHandler::InventoryEventHandler(GameVM* apGameVM)
        : rGameVM(*apGameVM),
          rHandlePolicy(*(HandlePolicy*)apGameVM->kHandlePolicy)
    {
        pVM = DAT_1458d3308->pImpl;
    }
}
}   // namespace f4m_141326980

// @f4 0x141326a50
namespace f4m_141326a50 {
uint64_t FUN_14132d880(uint64_t);
class DispatchInterface141326a50_55 {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

extern unsigned char DAT_142d8ffb0[];
extern unsigned char DAT_142d8ffc8[];
extern unsigned char DAT_142d8ffe0[];
extern unsigned char DAT_142d8fff8[];
extern unsigned char DAT_142d8ff98[];
extern unsigned char DAT_142d189e0[];
extern unsigned char DAT_142d8ff80[];
extern unsigned char DAT_142d8ff68[];
extern uint64_t DAT_145adcde0;

uint64_t FUN_141326a50(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>((arg1 + 0x50) - 0x50) = reinterpret_cast<uintptr_t>(DAT_142d8ffb0);
    *reinterpret_cast<uint64_t*>((arg1 + 0x50) - 0x48) = reinterpret_cast<uintptr_t>(DAT_142d8ffc8);
    *reinterpret_cast<uint64_t*>((arg1 + 0x50) - 0x40) = reinterpret_cast<uintptr_t>(DAT_142d8ffe0);
    *reinterpret_cast<uint64_t*>((arg1 + 0x50) - 0x38) = reinterpret_cast<uintptr_t>(DAT_142d8fff8);
    FUN_14132d880((arg1 + 0x50));
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(arg1 + 0x38);
    if (value6 == 0) {
        *reinterpret_cast<uint64_t*>(arg1 + 0x18) = reinterpret_cast<uintptr_t>(DAT_142d8ff98);
        *reinterpret_cast<uint64_t*>(arg1 + 0x10) = reinterpret_cast<uintptr_t>(DAT_142d189e0);
        *reinterpret_cast<uint64_t*>(arg1 + 0x8) = reinterpret_cast<uintptr_t>(DAT_142d8ff80);
        *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142d8ff68);
        DAT_145adcde0 = 0;
        return reinterpret_cast<uintptr_t>(DAT_142d8ff68);
    }
    const uint32_t atomicValue7 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value6 + 0x8)->fetch_sub(1) - 1);
    if (atomicValue7 != 0) {
        *reinterpret_cast<uint64_t*>(arg1 + 0x18) = reinterpret_cast<uintptr_t>(DAT_142d8ff98);
        *reinterpret_cast<uint64_t*>(arg1 + 0x10) = reinterpret_cast<uintptr_t>(DAT_142d189e0);
        *reinterpret_cast<uint64_t*>(arg1 + 0x8) = reinterpret_cast<uintptr_t>(DAT_142d8ff80);
        *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142d8ff68);
        DAT_145adcde0 = 0;
        return reinterpret_cast<uintptr_t>(DAT_142d8ff68);
    }
    reinterpret_cast<DispatchInterface141326a50_55*>(value6)->Invoke(1);
    *reinterpret_cast<uint64_t*>(arg1 + 0x18) = reinterpret_cast<uintptr_t>(DAT_142d8ff98);
    *reinterpret_cast<uint64_t*>(arg1 + 0x10) = reinterpret_cast<uintptr_t>(DAT_142d189e0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = reinterpret_cast<uintptr_t>(DAT_142d8ff80);
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142d8ff68);
    DAT_145adcde0 = 0;
    return reinterpret_cast<uintptr_t>(DAT_142d8ff68);
}
}   // namespace f4m_141326a50

// @f4 0x141326af0
namespace f4m_141326af0 {
void FUN_1404354a0(void*);
void FUN_140435c50(void*);
void FUN_140436270(void*);
void FUN_1404363c0(void*);

void FUN_141326af0(void* apArg1)
{
    void* v1 = apArg1 ? (char*)apArg1 + 0x10 : nullptr;
    FUN_1404354a0(v1);
    void* v2 = apArg1 ? (char*)apArg1 + 0x18 : nullptr;
    FUN_140435c50(v2);
    FUN_140436270(apArg1);
    void* v3 = apArg1 ? (char*)apArg1 + 8 : nullptr;
    FUN_1404363c0(v3);
}
}   // namespace f4m_141326af0

// @f4 0x141326b50
namespace f4m_141326b50 {
void FUN_1404354d0(void*);
void FUN_140435c80(void*);
void FUN_1404362a0(void*);
void FUN_1404363f0(void*);

void FUN_141326b50(void* apArg1)
{
    void* v1 = apArg1 ? (char*)apArg1 + 0x10 : nullptr;
    FUN_1404354d0(v1);
    void* v2 = apArg1 ? (char*)apArg1 + 0x18 : nullptr;
    FUN_140435c80(v2);
    FUN_1404362a0(apArg1);
    void* v3 = apArg1 ? (char*)apArg1 + 8 : nullptr;
    FUN_1404363f0(v3);
}
}   // namespace f4m_141326b50
