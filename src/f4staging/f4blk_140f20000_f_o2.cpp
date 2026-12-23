// src/f4staging/f4blk_140f20000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "BSFixedString.h"
#include <intrin.h>
#include <new>
#include <stdlib.h>
#include "NiPoint3.h"

// @f4 0x140f2f000
namespace f4m_140f2f000 {
struct TableEntry {
    uint64_t key;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* FUN_140f2f000(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::FUN_140f2f000(TableEntry* table, uint32_t hash, const uint64_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace f4m_140f2f000

// @f4 0x140f2f060
namespace f4m_140f2f060 {
struct TableEntry {
    uint64_t key;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* FUN_140f2f060(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::FUN_140f2f060(TableEntry* table, uint32_t hash, const uint64_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace f4m_140f2f060

// @f4 0x140f2f0c0
namespace f4m_140f2f0c0 {
extern void FUN_141b107a0(uint32_t* outHash, uint32_t key, uint32_t seed);

bool FUN_140f2f0c0(const void* table, const uint32_t* key, uint64_t* outValue)
{
    uint32_t hash;
    FUN_141b107a0(&hash, *key, 0);

    const uint8_t* base = static_cast<const uint8_t*>(table);
    const uint8_t* entries = *reinterpret_cast<const uint8_t* const*>(base + 0x618);
    const uint8_t* found = nullptr;

    if (entries != nullptr) {
        uint32_t capacity = *reinterpret_cast<const uint32_t*>(base + 0x4);
        const uint8_t* entry = entries + static_cast<size_t>(hash & (capacity - 1)) * 0x18;
        if (entry != nullptr && *reinterpret_cast<const uint8_t* const*>(entry + 0x10) != nullptr) {
            do {
                if (*reinterpret_cast<const uint32_t*>(entry) == *key) {
                    found = entry;
                    break;
                }
                entry = *reinterpret_cast<const uint8_t* const*>(entry + 0x10);
            } while (entry != nullptr && entry != *reinterpret_cast<const uint8_t* const*>(base + 0x10));
        }
    }

    bool ok = (found != nullptr);
    if (ok) {
        *outValue = *reinterpret_cast<const uint64_t*>(found + 0x8);
    }
    return ok;
}
}   // namespace f4m_140f2f0c0

// @f4 0x140f2f160
namespace f4m_140f2f160 {
extern "C" void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);

struct Entry_140f2f160 { uint64_t key; void* value; Entry_140f2f160* next; };

struct Table_140f2f160 {
    uint8_t pad0[0x4];
    uint32_t capacity;
    uint8_t pad8[0x8];
    Entry_140f2f160* sentinel;
    uint8_t pad18[0x600];
    Entry_140f2f160* entries;

    __forceinline Entry_140f2f160* find(const uint64_t& key)
    {
        uint32_t hash;
        FUN_141b10830(&hash, key, 0);
        Entry_140f2f160* result = 0;
        if (entries) {
            Entry_140f2f160* e = &entries[hash & (capacity - 1)];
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

// src: reasoned name (hash-table get: copies the mapped value out when the key is present)
bool ScatterTableGet_140f2f160(Table_140f2f160* table, const uint64_t& key, void*& value)
{
    Entry_140f2f160* entry = table->find(key);
    bool found = entry != 0;
    if (found)
        value = entry->value;
    return found;
}
}   // namespace f4m_140f2f160

// @f4 0x140f2f200
namespace f4m_140f2f200 {
// One bucket of the keyed map: the key, its value, and the next entry of the chain.
struct MapEntry {
    uint64_t key;      // 0x00
    void* value;       // 0x08
    MapEntry* next;    // 0x10
};

// A keyed map: an open-addressed bucket array whose entries chain up to a terminator.
// src: reasoned name
class KeyedMap {
public:
    bool Get(const uint64_t* key, void** value);

private:
    char pad00[4];
    uint32_t capacity;     // 0x04
    char pad08[8];
    MapEntry* end;         // 0x10
    char pad18[0x300];
    MapEntry* buckets;     // 0x318
};

extern "C" void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);

// Reports an entry lookup to the caller: writes the value only when the entry was found.
static inline bool LookupEntry(MapEntry* entry, void** value)
{
    bool found = entry != 0;
    if (found)
        *value = entry->value;
    return found;
}

// Looks up a key and copies out the stored value.  src: reasoned name
bool KeyedMap::Get(const uint64_t* key, void** value)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);

    MapEntry* result = 0;
    MapEntry* table = buckets;
    if (table) {
        uint64_t index = (uint64_t)(capacity - 1) & hash;
        MapEntry* node = &table[index];
        if (node && node->next) {
            uint64_t wanted = *key;
            do {
                if (node->key == wanted) {
                    result = node;
                    break;
                }
                node = node->next;
                if (!node)
                    break;
            } while (node != end);
        }
    }

    return LookupEntry(result, value);
}
}   // namespace f4m_140f2f200

// @f4 0x140f2f2a0
namespace f4m_140f2f2a0 {
extern "C" void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);

struct ScatterEntry_140f2f2a0 { uint32_t key; void* value; ScatterEntry_140f2f2a0* next; };

struct ScatterTable_140f2f2a0 {
    uint32_t pad0;
    uint32_t capacity;
    uint8_t pad8[8];
    ScatterEntry_140f2f2a0* sentinel;
    uint8_t pad18[0x600];
    ScatterEntry_140f2f2a0* entries;

    __forceinline ScatterEntry_140f2f2a0* find(const uint32_t& key)
    {
        uint32_t hash;
        FUN_141b107a0(&hash, key, 0);
        ScatterEntry_140f2f2a0* result = 0;
        if (entries) {
            ScatterEntry_140f2f2a0* e = &entries[hash & (capacity - 1)];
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

struct Owner_140f2f2a0 {
    uint8_t pad0[0x8];
    ScatterTable_140f2f2a0 table;
};

// src: reasoned name (hash-table find returning the mapped value, or 0)
void* ScatterTableFindValue_140f2f2a0(Owner_140f2f2a0* self, const uint32_t& key)
{
    void* value = 0;
    ScatterEntry_140f2f2a0* e = self->table.find(key);
    if (e)
        value = e->value;
    return value;
}
}   // namespace f4m_140f2f2a0

// @f4 0x140f2f330
namespace f4m_140f2f330 {
extern "C" void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);

struct Entry_140f2f330 { uint64_t key; void* value; Entry_140f2f330* next; };

struct Table_140f2f330 {
    uint8_t pad0[0x4];
    uint32_t capacity;
    uint8_t pad8[0x8];
    Entry_140f2f330* sentinel;
    uint8_t pad18[0x600];
    Entry_140f2f330* entries;

    __forceinline Entry_140f2f330* find(const uint64_t& key)
    {
        uint32_t hash;
        FUN_141b10830(&hash, key, 0);
        Entry_140f2f330* result = 0;
        if (entries) {
            Entry_140f2f330* e = &entries[hash & (capacity - 1)];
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

struct Owner_140f2f330 {
    uint8_t pad0[0x8];
    Table_140f2f330 table;
};

// src: reasoned name (hash-table find returning the mapped value, or 0)
void* ScatterTableFindValue_140f2f330(Owner_140f2f330* table, const uint64_t& key)
{
    void* value = 0;
    Entry_140f2f330* e = table->table.find(key);
    if (e)
        value = e->value;
    return value;
}
}   // namespace f4m_140f2f330

// @f4 0x140f2f3c0
namespace f4m_140f2f3c0 {
extern "C" void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);

struct Entry_140f2f3c0 { uint64_t key; void* value; Entry_140f2f3c0* next; };

struct Table_140f2f3c0 {
    uint8_t pad0[0x4];
    uint32_t capacity;
    uint8_t pad8[0x8];
    Entry_140f2f3c0* sentinel;
    uint8_t pad18[0x300];
    Entry_140f2f3c0* entries;

    __forceinline Entry_140f2f3c0* find(const uint64_t& key)
    {
        uint32_t hash;
        FUN_141b10830(&hash, key, 0);
        Entry_140f2f3c0* result = 0;
        if (entries) {
            Entry_140f2f3c0* e = &entries[hash & (capacity - 1)];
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

struct Owner_140f2f3c0 {
    uint8_t pad0[0x8];
    Table_140f2f3c0 table;
};

// src: reasoned name (hash-table find returning the mapped value, or 0)
void* ScatterTableFindValue_140f2f3c0(Owner_140f2f3c0* table, const uint64_t& key)
{
    void* value = 0;
    Entry_140f2f3c0* e = table->table.find(key);
    if (e)
        value = e->value;
    return value;
}
}   // namespace f4m_140f2f3c0

// @f4 0x140f2f4e0
namespace f4m_140f2f4e0 {
// BSScrapArrayAllocator  // src: PDB 1.10.155
class ScrapHeap;
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator>  // src: PDB 1.10.155
struct OptWarpToMessageArrayFunctor
{
    const void* __vftable;
    BSScrapArrayAllocator* pAllocator;
};

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator>::`vftable`  // src: PDB 1.10.155
extern const unsigned char DAT_142c49db8[];

// BSTArrayBase::InitialReserve  // src: PDB 1.10.155
bool FUN_141b10d50(BSTArrayBase* apBase, OptWarpToMessageArrayFunctor* arFunctor, unsigned int auiReserveSize, unsigned int auiElemSize);

// BSTArray<OptWarpToMessage, BSScrapArrayAllocator>  // src: PDB 1.10.155
struct OptWarpToMessageArray
{
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// BSTArray<OptWarpToMessage, BSScrapArrayAllocator>::InitialReserve  // src: PDB 1.10.155
bool FUN_140f2f4e0(OptWarpToMessageArray* this_, unsigned int aiReserveSize)
{
    OptWarpToMessageArrayFunctor functor;
    functor.__vftable = (const void*)DAT_142c49db8;
    functor.pAllocator = &this_->allocator;
    return FUN_141b10d50(&this_->base, &functor, aiReserveSize, 0x40u);
}
}   // namespace f4m_140f2f4e0

// @f4 0x140f2f520
namespace f4m_140f2f520 {
// Reserve the first block through the allocator functor.
bool FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray140f2f520 {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool FUN_140f2f520(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray140f2f520::FUN_140f2f520(uint32_t capacity)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return FUN_141b10d50(&base, functor, capacity, sizeof(void*));
}
}   // namespace f4m_140f2f520

// @f4 0x140f2f560
namespace f4m_140f2f560 {
extern "C" {
    void FUN_141b10d10(BSTArrayBase* self, void* param_rdx, uint32_t param_r8, uint32_t param_r9, uint32_t param_rsp_20, uint32_t param_rsp_28);
}





void FUN_140f2f560(BSTArrayBase* param_rcx, uint32_t param_rdx, uint32_t param_r8, uint32_t param_r9)
{
    void* param_rax = (void*)param_rcx;
    void* param_rdx_deref = *(void**)((uint8_t*)param_rax + 8);
    
    
    
    
    
    
    
    
    
    uint32_t stack_28 = 8;
    uint32_t stack_20 = param_r9;
    uint32_t arg_r8 = param_r8;
    uint32_t arg_rdx = param_rdx;

    FUN_141b10d10(
        (BSTArrayBase*)((uint8_t*)param_rcx + 0x18),
        param_rdx_deref,
        arg_rdx,
        arg_r8,
        stack_20,
        stack_28
    );
}
}   // namespace f4m_140f2f560

// @f4 0x140f2f590
namespace f4m_140f2f590 {
struct BSTSmartPointerMovementMessageBSTSmartPointerIntrusiveRefCount;  // BSTSmartPointer<MovementMessage,BSTSmartPointerIntrusiveRefCount>

// BSTArray<BSTSmartPointer<MovementMessage,BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>
struct BSTSmartPointerMovementMessageBSTSmartPointerIntrusiveRefCountArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTSmartPointerMovementMessageBSTSmartPointerIntrusiveRefCountArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 8  /* sizeof(BSTSmartPointer<MovementMessage,BSTSmartPointerIntrusiveRefCount>) */);
}
}   // namespace f4m_140f2f590

// @f4 0x140f2f5c0
namespace f4m_140f2f5c0 {
// Does nothing (an empty override or callback).
void FUN_140f2f5c0()
{
}
}   // namespace f4m_140f2f5c0

// @f4 0x140f2f5d0
namespace f4m_140f2f5d0 {
// Does nothing (an empty override or callback).
void FUN_140f2f5d0()
{
}
}   // namespace f4m_140f2f5d0

// @f4 0x140f2f5e0
namespace f4m_140f2f5e0 {
// src: reasoned - address of subobject at 0x1c00
void* FUN_140f2f5e0(void* self)
{
    return (char*)self + 0x1c00;
}
}   // namespace f4m_140f2f5e0

// @f4 0x140f2f5f0
namespace f4m_140f2f5f0 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
    int unk38;
    int unk3c;
    int unk40;
};
int FUN_140f2f5f0(const UnknownRecord* record)
{
    return record->unk40;
}
}   // namespace f4m_140f2f5f0

// @f4 0x140f2f600
namespace f4m_140f2f600 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
};
int FUN_140f2f600(const UnknownRecord* record)
{
    return record->unk10;
}
}   // namespace f4m_140f2f600

// @f4 0x140f2f610
namespace f4m_140f2f610 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
};
int FUN_140f2f610(const UnknownRecord* record)
{
    return record->unk10;
}
}   // namespace f4m_140f2f610

// @f4 0x140f2f620
namespace f4m_140f2f620 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
};
int FUN_140f2f620(const UnknownRecord* record)
{
    return record->unk28;
}
}   // namespace f4m_140f2f620

// @f4 0x140f2f630
namespace f4m_140f2f630 {
extern char DAT_145ad2ff8;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_140f2f630() const;
};

const void* BGSProcedureRangeExecState::FUN_140f2f630() const
{
    return &DAT_145ad2ff8;
}
}   // namespace f4m_140f2f630

// @f4 0x140f2f640
namespace f4m_140f2f640 {
extern char DAT_145ad3000;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_140f2f640() const;
};

const void* BGSProcedureRangeExecState::FUN_140f2f640() const
{
    return &DAT_145ad3000;
}
}   // namespace f4m_140f2f640

// @f4 0x140f2f650
namespace f4m_140f2f650 {
extern char DAT_1465946a8;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_140f2f650() const;
};

const void* BGSProcedureRangeExecState::FUN_140f2f650() const
{
    return &DAT_1465946a8;
}
}   // namespace f4m_140f2f650

// @f4 0x140f2f660
namespace f4m_140f2f660 {
struct FixedString;
void FUN_141b41d40(FixedString* name, const char* text);
void DAT_142be5170();
int FUN_142936bcc(void (*cleanup)());

struct FixedString
{
    const char* text;
    explicit FixedString(const char* value)
    {
        FUN_141b41d40(this, value);
    }
};

extern FixedString DAT_145ad3030;
extern uint32_t DAT_145ad3038;

const FixedString* FUN_140f2f660()
{
    if (!(DAT_145ad3038 & 1))
    {
        DAT_145ad3038 |= 1;
        DAT_145ad3030.FixedString::FixedString("IMovementSetSprinting");
        FUN_142936bcc(DAT_142be5170);
    }
    return &DAT_145ad3030;
}
}   // namespace f4m_140f2f660

// @f4 0x140f2f870
namespace f4m_140f2f870 {
// src: PC_PDB_2019 0x140f2f870
// BSTSingletonImplicit<BSTFactoryManager<unsigned int,IBSTCreator<MovementMessage>,64,BSTSingletonImplicit> >::QInstance


extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

class MovementMessage;
// src: PC_PDB_2019 (IBSTCreator<T>)
template <class T>
struct IBSTCreator
{
    virtual ~IBSTCreator();
    virtual T* Create() const = 0;
};

// src: PC_PDB_2019 (BSTScatterTableEntry<Key, const Creator*>)
template <class Key, class Creator>
struct FactoryMapEntry
{
    Key key;                            // 00
    const Creator* value;               // 08
    FactoryMapEntry* next;              // 10
};

// The scatter tables' shared end-of-chain sentinel ("deadbeef").
extern char DAT_143798a2c;

// src: PC_PDB_2019 (BSTFactoryManager: a BSTStaticHashMap<Key, const Creator*, N>, reduced)
template <class Key, class Creator, int N, template <class> class Singleton>
class BSTFactoryManager
{
public:
    typedef FactoryMapEntry<Key, Creator> Entry;

    BSTFactoryManager() : uiCapacity(0), uiFree(0), uiGood(0), pSentinel((Entry*)&DAT_143798a2c), pEntries(0) {}
    ~BSTFactoryManager();

    uint64_t uiHashPad;                 // 00
    uint32_t uiPad08;                   // 08
    uint32_t uiCapacity;                // 0c
    uint32_t uiFree;                    // 10
    uint32_t uiGood;                    // 14
    Entry* pSentinel;                   // 18
    Entry staticEntries[(N<=8?8:N<=16?16:N<=32?32:N<=64?64:N<=128?128:N<=256?256:N<=512?512:1024)];             // 20
    Entry* pEntries;                    // 620 (N = 64)
};

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

typedef BSTFactoryManager<unsigned int, IBSTCreator<MovementMessage>, 64, BSTSingletonImplicit> FactoryInstance;

extern unsigned int DAT_145ad336c;
extern uint32_t DAT_145ad3998;
extern FactoryInstance DAT_145ad3370;
void FUN_142be5150();

template <>
FactoryInstance& BSTSingletonImplicit<FactoryInstance>::QInstance()
{
    struct SpinCounter { unsigned int uiCount; };
    unsigned int uiBarrier = DAT_145ad336c;
    if (uiBarrier != 2)
    {
        uiBarrier = (unsigned int)_InterlockedCompareExchange((long*)&DAT_145ad336c, 1, 0);
        if (uiBarrier == 1)
        {
            SpinCounter spin = { 0 };
            do
            {
                if (spin.uiCount < 10000)
                {
                    ++spin.uiCount;
                    Sleep(0);
                }
                else
                {
                    Sleep(1);
                }
                uiBarrier = DAT_145ad336c;
            } while (uiBarrier == 1);
        }
    }

    if (!(DAT_145ad3998 & 1))
    {
        DAT_145ad3998 |= 1;
        new (&DAT_145ad3370) FactoryInstance;
        atexit(FUN_142be5150);
    }

    if (uiBarrier == 0)
    {
        _mm_mfence();
        DAT_145ad336c = 2;
    }
    return DAT_145ad3370;
}
}   // namespace f4m_140f2f870

// @f4 0x140f2f950
namespace f4m_140f2f950 {
// src: PC_PDB_2019 0x140f2f950
// BSTSingletonImplicit<BSTFactoryManager<unsigned int,IBSTCreator<MovementArbiter>,64,BSTSingletonImplicit> >::QInstance


extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

class MovementArbiter;
class BSFixedString { const char* m_data; };

// src: PC_PDB_2019 (IBSTCreator<T>)
template <class T>
struct IBSTCreator
{
    virtual ~IBSTCreator();
    virtual T* Create() const = 0;
};

// src: PC_PDB_2019 (BSTScatterTableEntry<Key, const Creator*>)
template <class Key, class Creator>
struct FactoryMapEntry
{
    Key key;                            // 00
    const Creator* value;               // 08
    FactoryMapEntry* next;              // 10
};

// The scatter tables' shared end-of-chain sentinel ("deadbeef").
extern char DAT_143798a28;

// src: PC_PDB_2019 (BSTFactoryManager: a BSTStaticHashMap<Key, const Creator*, N>, reduced)
template <class Key, class Creator, int N, template <class> class Singleton>
class BSTFactoryManager
{
public:
    typedef FactoryMapEntry<Key, Creator> Entry;

    BSTFactoryManager() : uiCapacity(0), uiFree(0), uiGood(0), pSentinel((Entry*)&DAT_143798a28), pEntries(0) {}
    ~BSTFactoryManager();

    uint64_t uiHashPad;                 // 00
    uint32_t uiPad08;                   // 08
    uint32_t uiCapacity;                // 0c
    uint32_t uiFree;                    // 10
    uint32_t uiGood;                    // 14
    Entry* pSentinel;                   // 18
    Entry staticEntries[(N<=8?8:N<=16?16:N<=32?32:N<=64?64:N<=128?128:N<=256?256:N<=512?512:1024)];             // 20
    Entry* pEntries;                    // 620 (N = 64)
};

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

typedef BSTFactoryManager<BSFixedString, IBSTCreator<MovementArbiter>, 32, BSTSingletonImplicit> FactoryInstance;

extern unsigned int DAT_145ad303c;
extern uint32_t DAT_145ad3368;
extern FactoryInstance DAT_145ad3040;
void FUN_142be5160();

template <>
FactoryInstance& BSTSingletonImplicit<FactoryInstance>::QInstance()
{
    struct SpinCounter { unsigned int uiCount; };
    unsigned int uiBarrier = DAT_145ad303c;
    if (uiBarrier != 2)
    {
        uiBarrier = (unsigned int)_InterlockedCompareExchange((long*)&DAT_145ad303c, 1, 0);
        if (uiBarrier == 1)
        {
            SpinCounter spin = { 0 };
            do
            {
                if (spin.uiCount < 10000)
                {
                    ++spin.uiCount;
                    Sleep(0);
                }
                else
                {
                    Sleep(1);
                }
                uiBarrier = DAT_145ad303c;
            } while (uiBarrier == 1);
        }
    }

    if (!(DAT_145ad3368 & 1))
    {
        DAT_145ad3368 |= 1;
        new (&DAT_145ad3040) FactoryInstance;
        atexit(FUN_142be5160);
    }

    if (uiBarrier == 0)
    {
        _mm_mfence();
        DAT_145ad303c = 2;
    }
    return DAT_145ad3040;
}
}   // namespace f4m_140f2f950

// @f4 0x140f2fae0
namespace f4m_140f2fae0 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

struct BSStream_140f414f0 {
    void (**vtbl)(void);
    __forceinline void ReadU32(uint32_t& out) {
        ((void (*)(BSStream_140f414f0*, uint32_t&))vtbl[4])(this, out);
    }
};

struct PathingObj_140f414f0 {
    void (**vtbl)(void);
    volatile long refCount;

    __forceinline void Read(BSStream_140f414f0* stream) {
        ((void (*)(PathingObj_140f414f0*, BSStream_140f414f0*))vtbl[4])(this, stream);
    }
    __forceinline void Delete() {
        ((void (*)(PathingObj_140f414f0*, int32_t))vtbl[0])(this, 1);
    }
};

struct Creator_140f414f0 {
    void (**vtbl)(void);
    __forceinline PathingObj_140f414f0* Create() {
        return ((PathingObj_140f414f0* (*)(Creator_140f414f0*))vtbl[1])(this);
    }
};

struct FactoryEntry_140f414f0 {
    uint32_t key;
    uint32_t unk04;
    Creator_140f414f0* creator;
    FactoryEntry_140f414f0* next;
};

struct FactoryManager_140f414f0 {
    uint8_t unk00[0x0c];
    uint32_t capacity;
    uint8_t unk10[0x08];
    FactoryEntry_140f414f0* sentinel;
    uint8_t unk20[0x600];
    FactoryEntry_140f414f0* entries;

    __forceinline FactoryEntry_140f414f0* Find(uint32_t key, uint32_t hash) {
        FactoryEntry_140f414f0* found = 0;
        if (entries != 0) {
            FactoryEntry_140f414f0* e = &entries[hash & (capacity - 1)];
            if (e != 0 && e->next != 0) {
                do {
                    if (e->key == key) {
                        found = e;
                        break;
                    }
                    e = e->next;
                } while (e != 0 && e != sentinel);
            }
        }
        return found;
    }
};

struct SmartPtr_140f414f0 {
    PathingObj_140f414f0* ptr;

    __forceinline void Assign(PathingObj_140f414f0* p) {
        PathingObj_140f414f0* old = ptr;
        if (p != old) {
            if (p) {
                _InterlockedIncrement(&p->refCount);
            }
            ptr = p;
            if (old) {
                if (_InterlockedDecrement(&old->refCount) == 0) {
                    old->Delete();
                }
            }
        }
    }

    __forceinline void Clear() {
        if (ptr != 0) {
            PathingObj_140f414f0* old = ptr;
            ptr = 0;
            if (old && (_InterlockedExchangeAdd(&old->refCount, -1) - 1) == 0) {
                old->Delete();
            }
        }
    }
};

extern "C" {
FactoryManager_140f414f0& FUN_140f2f870();
void FUN_141b107a0(uint32_t& outCrc, uint32_t val, uint32_t seed);
}

// src: PC_PDB_2019 0x140f2fae0
bool Read_140f2fae0(BSStream_140f414f0* stream, SmartPtr_140f414f0& outPtr) {
    uint32_t typeId;
    stream->ReadU32(typeId);
    if (typeId != 0) {
        PathingObj_140f414f0* created = 0;
        FactoryManager_140f414f0& mgr = FUN_140f2f870();
        uint32_t crc;
        FUN_141b107a0(crc, typeId, 0);
        FactoryEntry_140f414f0* e = mgr.Find(typeId, crc);
        if (e != 0 && e->creator != 0) {
            created = e->creator->Create();
        }
        outPtr.Assign(created);
        outPtr.ptr->Read(stream);
    } else {
        outPtr.Clear();
    }
    return true;
}
}   // namespace f4m_140f2fae0

// @f4 0x140f2fc00
namespace f4m_140f2fc00 {
// BSPathingStream::Trait<OptWarpToMessage>::Read  // src: PC_PDB_2019 0x140f2fc00

struct BSPathingStreamRead  // src: PDB 1.10.155
{
    virtual bool DoRead(void* value) = 0;
    virtual bool DoRead_2(float* value) = 0;
    virtual bool DoRead_3(unsigned __int64* value) = 0;
    virtual bool DoRead_4(__int64* value) = 0;
    virtual bool DoRead_5(unsigned int* value) = 0;
};

struct BSPathingLocation  // src: PDB 1.10.155, 48 bytes
{
    char pad[0x30];
};

struct OptWarpToMessage  // src: PDB 1.10.155
{
    BSPathingLocation Location;  // offset 0, 48 bytes
    NiPoint3 Angle;              // offset 0x30
    unsigned int uiMessageCount; // offset 0x3C
};

// BSPathingLocation::Read  // src: PDB 1.10.155
extern void FUN_14248b130(BSPathingLocation* aLoc, BSPathingStreamRead* arStream);

bool FUN_140f2fc00(BSPathingStreamRead* arStream, OptWarpToMessage* arVal)
{
    float* pAngle = &arVal->Angle.x;
    FUN_14248b130(&arVal->Location, arStream);
    arStream->DoRead_2(pAngle);
    arStream->DoRead_2(pAngle + 1);
    arStream->DoRead_2(pAngle + 2);
    arStream->DoRead_5(&arVal->uiMessageCount);
    return true;
}
}   // namespace f4m_140f2fc00

// @f4 0x140f2fc70
namespace f4m_140f2fc70 {
// src: PC_PDB_2019 0x140f2fc70

class BSNavmeshInfo;
class BSPathingCell;

template <class T>
struct BSTSmartPointerIntrusiveRefCount {
};

template <class T, template <class> class RefCount>
class BSTSmartPointer {
public:
    T* pPtr;
};

template <class T, class Alloc = BSTArrayHeapAllocator>
class BSTArray {
public:
    T* pData;
    unsigned int uiAllocSize;
    unsigned int uiSize;

    T& operator[](unsigned int auiIndex) {
        return pData[auiIndex];
    }
};

class BSPathingStreamRead {
public:
    virtual ~BSPathingStreamRead();
    virtual bool ReadFloat(float& arVal);
    virtual void vfn_10();
    virtual void vfn_18();
    virtual bool ReadUInt(unsigned int& arVal);
};

class BSPathingLocation {
public:
    NiPoint3 Location;
    uint8_t pad0C[4];
    const BSNavmeshInfo* pNavMesh;
    const BSTArray<const BSNavmeshInfo*, BSTArrayHeapAllocator>* pNavMeshes;
    BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount> spCell;
    unsigned short usTriangle;
    unsigned char uiFlags;
    unsigned char uiClientData;
    uint8_t pad2C[4];
};

struct OptWarpToMessage {
    BSPathingLocation Location;
    NiPoint3 Angle;
    unsigned int uiMessageCount;
};

extern bool FUN_140f302d0(BSTArray<OptWarpToMessage, BSTArrayHeapAllocator>* apArray, unsigned int aiNewSize);
extern void FUN_14248b130(BSPathingLocation* apLocation, BSPathingStreamRead& aStream);

static inline bool ReadNiPoint3(BSPathingStreamRead& arStream, NiPoint3& arRetVal) {
    arStream.ReadFloat(arRetVal.x);
    arStream.ReadFloat(arRetVal.y);
    arStream.ReadFloat(arRetVal.z);
    return true;
}

static inline bool ReadOptWarpToMessage(BSPathingStreamRead& arStream, OptWarpToMessage& arRetVal) {
    FUN_14248b130(&arRetVal.Location, arStream);
    ReadNiPoint3(arStream, arRetVal.Angle);
    arStream.ReadUInt(arRetVal.uiMessageCount);
    return true;
}

bool FUN_140f2fc70(BSPathingStreamRead& arStream, BSTArray<OptWarpToMessage, BSTArrayHeapAllocator>& arRetVal) {
    unsigned int isize;
    arStream.ReadUInt(isize);
    FUN_140f302d0(&arRetVal, isize);
    for (unsigned int i = 0; i < isize; ++i) {
        ReadOptWarpToMessage(arStream, arRetVal[i]);
    }
    return true;
}
}   // namespace f4m_140f2fc70

// @f4 0x140f2fd20
namespace f4m_140f2fd20 {
struct Reader_140f2fd20
{
    virtual void Unknown00();
    virtual void Unknown08();
    virtual void Unknown10();
    virtual void Unknown18();
    virtual void GetCount(uint32_t* count);     // 0x20

    bool FUN_140f2fd20(uint64_t** array);
    void FUN_140f2fae0(uint64_t* item);
};

void FUN_140f30510(uint64_t** array, uint32_t count);

bool Reader_140f2fd20::FUN_140f2fd20(uint64_t** array)
{
    uint32_t count;
    GetCount(&count);
    FUN_140f30510(array, count);
    for (uint32_t i = 0; i < count; ++i)
        FUN_140f2fae0(&(*array)[i]);
    return true;
}
}   // namespace f4m_140f2fd20

// @f4 0x140f2fda0
namespace f4m_140f2fda0 {
class BSPathingStreamRead
{
public:
    virtual ~BSPathingStreamRead();
    virtual void ReadFloat(float& arValue);          // 0x08
    virtual void ReadInt8(int8_t& arValue);          // 0x10
    virtual void ReadInt16(int16_t& arValue);        // 0x18
    virtual void ReadUInt32(uint32_t& arValue);      // 0x20

    void ReadPoint(NiPoint3& arPoint)
    {
        ReadFloat(arPoint.x);
        ReadFloat(arPoint.y);
        ReadFloat(arPoint.z);
    }
};

class BSPathingLocation
{
public:
    void FUN_14248b130(BSPathingStreamRead& arStream);  // Read

    char data[0x30];
};

class OptWarpToMessage
{
public:
    void Read(BSPathingStreamRead& arStream);

    BSPathingLocation Location;   // 0x00
    NiPoint3 Angle;               // 0x30
    uint32_t uiMessageCount;      // 0x3c
};

// src: PC_PDB_2019 0x140f2fda0
void OptWarpToMessage::Read(BSPathingStreamRead& arStream)
{
    Location.FUN_14248b130(arStream);
    arStream.ReadPoint(Angle);
    arStream.ReadUInt32(uiMessageCount);
}
}   // namespace f4m_140f2fda0

// @f4 0x140f2fe60
namespace f4m_140f2fe60 {
struct Ref_140f2fe60 {
    virtual void Destroy(uint32_t flags);
    long refCount;
};

struct Arr_140f2fe60 {
    uint64_t allocator;
    Ref_140f2fe60** data;
    uint32_t capacity;
    uint32_t unk14;
    BSTArrayBase base;
};

// src: PC_PDB_2019 0x140f2fe60
void FUN_140f2fe60(Arr_140f2fe60* arr, uint32_t index, uint32_t count) {
    uint32_t size = arr->base.size;
    if (count == size) {
        Ref_140f2fe60** it = arr->data;
        if (it) {
            if (size) {
                size_t i = size;
                do {
                    Ref_140f2fe60* p = *it;
                    if (p && _InterlockedDecrement(&p->refCount) == 0) {
                        p->Destroy(1);
                    }
                    ++it;
                    --i;
                } while (i);
            }
            arr->base.size = 0;
        }
        return;
    }
    Ref_140f2fe60** it = arr->data + index;
    if (count) {
        size_t i = count;
        do {
            Ref_140f2fe60* p = *it;
            if (p && _InterlockedDecrement(&p->refCount) == 0) {
                p->Destroy(true);
            }
            ++it;
            --i;
        } while (i);
    }
    uint32_t moveCount = arr->base.size - index - count;
    arr->base.MoveItems(arr->data, index, index + count, moveCount, sizeof(Ref_140f2fe60*));
    arr->base.size -= count;
}
}   // namespace f4m_140f2fe60

// @f4 0x140f2ff50
namespace f4m_140f2ff50 {
struct RefCounted {
    virtual void* Destroy(uint32_t flags) = 0;
    uint32_t refCount;
};

struct RefArray {
    RefCounted** data;
    uint32_t capacity;
    uint32_t pad_0c;
    BSTArrayBase base;
};

static inline void Release(RefCounted* object)
{
    if (object && _InterlockedDecrement(reinterpret_cast<long*>(&object->refCount)) == 0)
        object->Destroy(1);
}

// Removes a run of reference-counted elements from an array, releasing them.
void FUN_140f2ff50(RefArray* array, uint32_t index, uint32_t count)
{
    if (count == array->base.size) {
        RefCounted** item = array->data;
        if (item) {
            if (array->base.size != 0) {
                for (uint64_t remaining = array->base.size; remaining != 0; ++item, --remaining)
                    Release(*item);
            }
            array->base.size = 0;
        }
    } else {
        RefCounted** item = array->data + index;
        if (count != 0) {
            for (uint64_t remaining = count; remaining != 0; ++item, --remaining)
                Release(*item);
        }
        array->base.MoveItems(array->data, index, index + count, array->base.size - index - count, 8);
        array->base.size -= count;
    }
}
}   // namespace f4m_140f2ff50
