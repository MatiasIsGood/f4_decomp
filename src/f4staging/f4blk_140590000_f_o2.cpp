// src/f4staging/f4blk_140590000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>

// @f4 0x14059f1d0
namespace f4m_14059f1d0 {
// Hash map at 0x143714c10: capacity +0x04, end sentinel +0x10, entry array +0x20.
extern unsigned char g_143714c14[]; // unsigned int capacity (power of two)
extern unsigned char g_143714c20[]; // Entry* end-of-chain sentinel
extern unsigned char g_143714c30[]; // Entry* bucket array
void FUN_14058a540(int* outDefault);
void FUN_141b10830(int* outHash, __int64 key, int seed);

struct Entry {
    __int64 key;        // +0x00
    unsigned int value; // +0x08
    int pad;            // +0x0C
    Entry* next;        // +0x10
};
struct It { Entry* e; Entry* end; };

inline It Find(__int64 key, unsigned int hash)
{
    It r; r.e = 0; r.end = 0;
    Entry* entries = *(Entry**)g_143714c30;
    if (!entries) return r;
    Entry* e = &entries[(*(unsigned int*)g_143714c14 - 1) & hash];
    if (!e || !e->next) return r;
    Entry* sentinel = *(Entry**)g_143714c20;
    do {
        if (e->key == key) { r.e = e; return r; }
        e = e->next;
    } while (e && e != sentinel);
    return r;
}

int FUN_14059f1d0(__int64 form, unsigned short* outLow, unsigned short* outHigh)
{
    __int64 key = form; // Q14: copying the parameter frees its home slot for the locals below
    int hash;
    int defaultValue;
    FUN_14058a540(&defaultValue);
    FUN_141b10830(&hash, key, 0);

    It it = Find(key, hash);
    unsigned int value = it.e ? it.e->value : defaultValue;

    *outLow = (unsigned short)value;
    *outHigh = (unsigned short)(value >> 16);
    return value >> 16;
}
}   // namespace f4m_14059f1d0

// @f4 0x14059f280
namespace f4m_14059f280 {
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
    bool SetAt(Entry* apEntries, uint32_t auiHash, const Key& arKey, const Value& arValue, Functor& arFunctor);
};

// src: symbol map (BSTScatterTable<Traits>)
template <class Traits>
class BSTScatterTable : public BSTScatterTableKernel<Traits>
{
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    // BSTScatterTable::SetAt, inlined.  src: reasoned name
    __forceinline void SetAt(typename Traits::KeyType arKey, const typename Traits::ValueType& arValue)
    {
        const uint32_t hash = this->CalcHash(arKey);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->m_entries, hash, arKey, arValue, functor))
            this->Rehash();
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


class BGSScenePhase;

// src: PC_PDB_2019
struct SCENE_QUESTSTAGEDATA
{
    SCENE_QUESTSTAGEDATA();

    uint16_t usBeginStage;      // 00
    uint16_t usEndStage;        // 02
};

typedef BSTScatterTableTraits<const BGSScenePhase*, SCENE_QUESTSTAGEDATA, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<const BGSScenePhase*>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<const BGSScenePhase*, SCENE_QUESTSTAGEDATA,
                                                                                BSTScatterTableDefaultKVStorage> >,
                              8>
    QuestStageDataTraits;

extern BSTScatterTable<QuestStageDataTraits> DAT_143714c10;     // scene phase -> begin/end quest stages
extern const uint16_t DAT_142cbbbc0;    // the "no quest stage" value (0xffff)

// src: PC_PDB_2019
class BGSScenePhase
{
public:
    void SetQuestStages(uint16_t ausBeginStage, uint16_t ausEndStage);
};

// src: PC_PDB_2019 0x14059f280
void BGSScenePhase::SetQuestStages(uint16_t ausBeginStage, uint16_t ausEndStage)
{
    if (ausBeginStage == DAT_142cbbbc0 && ausEndStage == DAT_142cbbbc0) {
        DAT_143714c10.Remove(this);
    } else {
        SCENE_QUESTSTAGEDATA kstageData;
        kstageData.usBeginStage = ausBeginStage;
        kstageData.usEndStage = ausEndStage;
        DAT_143714c10.SetAt(this, kstageData);
    }
}
}   // namespace f4m_14059f280

// @f4 0x14059f600
namespace f4m_14059f600 {
// Forward declarations

// TESCondition: pHead at offset 0x00 (from PDB layout) // src: PDB 1.10.155
struct TESCondition
{
    void* pHead;
};

// ConditionCheckParams — local at [rsp+20h]
// Frame: 0x90 total, shadow 0x20, locals 0x70
// pParentQuest (8 bytes) + ConditionCheckParams = 0x70
// ConditionCheckParams = 0x68 bytes
struct ConditionCheckParams
{
    char pad[0x68];
};

// BGSScenePhase layout from PDB 1.10.155
struct BGSScenePhase
{
    TESCondition StartConditions;         // offset 0x00
    TESCondition CompletionConditions;    // offset 0x08
    unsigned __int16 iPhaseFlags;         // offset 0x10
    bool bActive;                         // offset 0x12
    bool bScriptEndRun;                   // offset 0x13
    bool bRunEnd;                         // offset 0x14
};

// BGSScene — pParentQuest at offset 0xa8
struct BGSScene
{
    char pad[0xa8];
    void* pParentQuest;
};

// Callee declarations
char __fastcall FUN_14059f060(BGSScenePhase*, BGSScene*, unsigned int);
void __fastcall FUN_14072a770(ConditionCheckParams*, void*, void*, void*);
char __fastcall FUN_14072afe0(TESCondition*, ConditionCheckParams*);

// pPlayer singleton pointer
extern void* DAT_145aa4388;

// BGSScenePhase::EndPhase // src: PDB 1.10.155
char __fastcall FUN_14059f600(
    BGSScenePhase* thisPtr,
    BGSScene* apParent,
    unsigned int auiPhaseIndex,
    bool abActionsDone)
{
    void* pParentQuest;
    ConditionCheckParams conditionParams;

    if (thisPtr->bActive)
    {
        if (apParent != nullptr)
            pParentQuest = apParent->pParentQuest;
        else
            pParentQuest = nullptr;
        FUN_14072a770(&conditionParams, DAT_145aa4388, nullptr, pParentQuest);
        if (thisPtr->CompletionConditions.pHead != nullptr)
        {
            if (FUN_14072afe0(&thisPtr->CompletionConditions, &conditionParams))
                goto LABEL_9;
            if (thisPtr->CompletionConditions.pHead != nullptr)
                goto LABEL_13;
        }
        if (!abActionsDone)
            goto LABEL_13;
    LABEL_9:
        if (thisPtr->bScriptEndRun)
        {
        LABEL_13:
            if (thisPtr->bRunEnd)
            {
                thisPtr->bActive = 0;
                thisPtr->bScriptEndRun = 0;
                thisPtr->bRunEnd = false;
                return 1;
            }
            return 0;
        }
        FUN_14059f060(thisPtr, apParent, auiPhaseIndex);
        return 0;
    }
    return 0;
}
}   // namespace f4m_14059f600

// @f4 0x14059f6e0
namespace f4m_14059f6e0 {
extern void *FUN_140152c90(uint32_t formID);
// src: reasoned — marks the indexed entry of an enabled form list.
void MarkIndexedFormListEntry(uint32_t formID, uint32_t index) {
  uint8_t *form = static_cast<uint8_t *>(FUN_140152c90(formID));
  if (form && (form[0x28] & 1) &&
      *reinterpret_cast<const uint32_t *>(form + 0x40) > index) {
    void **entries = *reinterpret_cast<void ***>(form + 0x30);
    uint8_t *entry = static_cast<uint8_t *>(entries[index]);
    if (entry)
      entry[0x14] = 1;
  }
}
}   // namespace f4m_14059f6e0

// @f4 0x14059f720
namespace f4m_14059f720 {
extern "C" void* DAT_145aa4388;
extern "C" void FUN_14072a770(void* self, void* a2, void* a3, void* a4);
extern "C" void FUN_14072afe0(void* self, void* a2);

extern "C" void FUN_14059f720(void* self, void* obj)
{
    void* r9;
    if (obj != nullptr) {
        r9 = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(obj) + 0xA8);
    } else {
        r9 = nullptr;
    }
    uint8_t buffer[0x70];
    FUN_14072a770(buffer, DAT_145aa4388, nullptr, r9);
    FUN_14072afe0(self, buffer);
}
}   // namespace f4m_14059f720

// @f4 0x14059f770
namespace f4m_14059f770 {
struct Object;

struct Member12_Object
{
	char data[0x1];
};

struct Member13_Object
{
	char data[0x1];
};

struct Member14_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x12];
	Member12_Object k12;
	Member13_Object k13;
	Member14_Object k14;
};

void FUN_140d06e20(unsigned __int64, void*, unsigned int, unsigned int);

void FUN_14059f770(Object* apThis, unsigned __int64 auiArg1)
{
	FUN_140d06e20(auiArg1, &apThis->k14, 1, 1);
	FUN_140d06e20(auiArg1, &apThis->k13, 1, 1);
	FUN_140d06e20(auiArg1, &apThis->k12, 1, 1);
}
}   // namespace f4m_14059f770

// @f4 0x14059f7d0
namespace f4m_14059f7d0 {
extern "C" void FUN_140d0a110(void* self, uint32_t count);

struct Src_14059f7d0 {
    uint8_t unk00[0x12];
    uint8_t unk12;
    uint8_t unk13;
    uint8_t unk14;
};

struct Dst_14059f7d0 {
    uint8_t unk00[8];
    uint8_t* data;
    uint32_t capacity;
    uint32_t size;
};

extern "C" void FUN_14059f7d0(Src_14059f7d0* src, Dst_14059f7d0* dst)
{
    uint32_t idx = dst->size;
    uint8_t b0 = src->unk14;
    ++idx;
    if (idx > dst->capacity) {
        FUN_140d0a110(dst, idx);
    }
    dst->data[dst->size] = b0;
    dst->size = idx;

    uint8_t b1 = src->unk13;
    ++idx;
    if (idx > dst->capacity) {
        FUN_140d0a110(dst, idx);
    }
    dst->data[dst->size] = b1;
    dst->size = idx;

    uint8_t b2 = src->unk12;
    ++idx;
    if (idx > dst->capacity) {
        FUN_140d0a110(dst, idx);
    }
    dst->data[dst->size] = b2;
    dst->size = idx;
}
}   // namespace f4m_14059f7d0

// @f4 0x14059f880
namespace f4m_14059f880 {
// Reasoned: clears three state bytes (0x12-0x14).
struct FUN_14059f880_Object
{
    void FUN_14059f880();

    uint8_t unk00[0x12];
    uint8_t unk12;
    uint8_t unk13;
    uint8_t unk14;
};

void FUN_14059f880_Object::FUN_14059f880()
{
    unk13 = 0;
    unk14 = 0;
    unk12 = 0;
}
}   // namespace f4m_14059f880

// @f4 0x14059f8a0
namespace f4m_14059f8a0 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable21e {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the given object when present; the owning cell is untouched.
int FUN_14059f8a0(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}
}   // namespace f4m_14059f8a0

// @f4 0x14059f8d0
namespace f4m_14059f8d0 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable221 {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the object when it exists; always reports success.
int FUN_14059f8d0(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace f4m_14059f8d0

// @f4 0x14059f910
namespace f4m_14059f910 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void FUN_140006a20(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_14059f910(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006a20(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_14059f910

// @f4 0x14059f990
namespace f4m_14059f990 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_14059f990(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14059f990

// @f4 0x14059fa20
namespace f4m_14059fa20 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1438ccfd0;

void FUN_1400041b0(DispatchSink* sink, Record* record);

bool FUN_14059fa20(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1438ccfd0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_1400041b0(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_14059fa20

// @f4 0x14059fa70
namespace f4m_14059fa70 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14059fa70(ManagedObject* const& object)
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
}   // namespace f4m_14059fa70

// @f4 0x14059faf0
namespace f4m_14059faf0 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_14059faf0(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_14059faf0

// @f4 0x14059fb10
namespace f4m_14059fb10 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_14059fb10(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_14059fb10

// @f4 0x14059fb60
namespace f4m_14059fb60 {
extern "C" {
void FUN_141b10830(uint32_t* out, uint64_t value, uint32_t seed);
}

// FUN_14059fb60: hash a 64-bit value with the supplied seed.
uint32_t FUN_14059fb60(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    FUN_141b10830(&hash, *value, seed);
    return hash;
}
}   // namespace f4m_14059fb60

// @f4 0x14059fb80
namespace f4m_14059fb80 {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void FUN_141b10830(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t FUN_14059fb80(Key** key, int flags, Context* context)
{
    Handle handle;
    FUN_141b10830(&handle, *key, flags);
    return handle.value;
}
}   // namespace f4m_14059fb80

// @f4 0x14059fba0
namespace f4m_14059fba0 {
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
bool ScatterTable64_Remove_14059fba0(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t hash, const uint64_t* key)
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
}   // namespace f4m_14059fba0

// @f4 0x14059fc70
namespace f4m_14059fc70 {
struct Entry {
    uint64_t key;
    uint32_t value;
    uint32_t pad;
    Entry* next;
};
struct Table {
    uint32_t pad0;
    uint32_t cap;
    void* pad8;
    Entry* sentinel;
};
bool FUN_14059fc70(Table* t, Entry* entries, uint32_t hash, uint64_t* keyPtr, uint32_t* outVal) {
    Entry* found = 0;
    if (entries) {
        Entry* e = &entries[hash & (t->cap - 1)];
        if (e && e->next) {
            uint64_t k = *keyPtr;
            do {
                if (e->key == k) {
                    found = e;
                    break;
                }
                e = e->next;
            } while (e && e != t->sentinel);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *outVal = found->value;
    }
    return ok;
}
}   // namespace f4m_14059fc70

// @f4 0x14059fce0
namespace f4m_14059fce0 {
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

void FUN_14059fce0(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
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
}   // namespace f4m_14059fce0

// @f4 0x14059fda0
namespace f4m_14059fda0 {
struct HashEntry
{
    uint64_t key;
    uint32_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* FUN_1405a06d0(HashTable* table, HashEntry* entries);
extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

inline void Construct(HashEntry* entry, const uint64_t* key, const uint32_t* value, HashEntry* next)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint64_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool FUN_14059fda0(HashTable* table, HashEntry* entries, uint32_t hash, const uint64_t* key, const uint32_t* value)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            Construct(bucket, key, value, table->chainEnd);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, key);
            if (found) {
                found->value = *value;
                inserted = true;
            } else {
                HashEntry* freeEntry = FUN_1405a06d0(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    FUN_141b10830(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Construct(freeEntry, key, value, bucket->next);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Construct(bucket, key, value, table->chainEnd);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace f4m_14059fda0

// @f4 0x14059ff10
namespace f4m_14059ff10 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void FUN_1405a0900(ScatterTable* table);
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t mode);
bool FUN_14059fda0(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void FUN_14059ff10(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_14059fda0(table, table->entries, keyHash, key, value, extra)) {
        FUN_1405a0900(table);
    }
}
}   // namespace f4m_14059ff10
