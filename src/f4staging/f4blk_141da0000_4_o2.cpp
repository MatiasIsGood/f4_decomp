// src/f4staging/f4blk_141da0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>

// @f4 0x141da4480
namespace f4m_141da4480 {
template <class K, class V, class S>
struct BSTScatterTableEntry {
    K key;
    V value;
    BSTScatterTableEntry* pNext;   // 10
};
struct BSTScatterTableDefaultKVStorage {};
template <class K> struct BSTScatterTableDefaultHashPolicy {};
template <class E> struct BSTScatterTableHeapAllocator {};
template <class K, class V, class S, class H, class A, int N>
struct BSTScatterTableTraits {
    typedef BSTScatterTableEntry<K, V, S> EntryType;
};
template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::EntryType EntryType;
    EntryType* GetNewEntry(EntryType* apTable);
    uint32_t uiPad0;        // 00
    uint32_t uiSize;        // 04
    uint32_t uiFree;        // 08
    uint32_t uiLastFree;    // 0c
};
class bhkNPCollisionObject;
struct DamageImpactData;
typedef BSTScatterTableTraits<bhkNPCollisionObject*, DamageImpactData*, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<bhkNPCollisionObject*>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<bhkNPCollisionObject*, DamageImpactData*, BSTScatterTableDefaultKVStorage> >, 8> ImpactTraits;

// src: PC_PDB_2019 0x141da4480
template <>
ImpactTraits::EntryType* BSTScatterTableKernel<ImpactTraits>::GetNewEntry(EntryType* apTable) {
    EntryType* pEntry = 0;
    if (uiFree != 0) {
        const uint32_t uiMask = uiSize - 1;
        do {
            uiLastFree = (uiLastFree - 1) & uiMask;
            EntryType* p = &apTable[uiLastFree];
            if (!p->pNext)
                pEntry = p;
        } while (!pEntry);
        --uiFree;
    }
    return pEntry;
}
}   // namespace f4m_141da4480

// @f4 0x141da4880
namespace f4m_141da4880 {
// Hashes one 64-bit value and stores the result through the first pointer.
void FUN_141b10830(uint32_t* result, uint64_t value, uint32_t seed);

// Hashes the value the caller points at, starting from a zero seed.
uint32_t FUN_141da4880(void* unused, const uint64_t* value)
{
    uint32_t hash;
    FUN_141b10830(&hash, *value, 0);
    return hash;
}
}   // namespace f4m_141da4880

// @f4 0x141da4900
namespace f4m_141da4900 {
extern unsigned char DAT_146543ea0[];
extern void* DAT_146543e80;
void* FUN_141da1710(void*);

void FUN_141da4900()
{
    if (DAT_146543e80 == 0)
    {
        DAT_146543e80 = FUN_141da1710(DAT_146543ea0);
    }
}
}   // namespace f4m_141da4900

// @f4 0x141da4960
namespace f4m_141da4960 {
extern unsigned char DAT_146543ea0[];
extern void* DAT_146543e80;
void* FUN_141da1710(void*);

void FUN_141da4960()
{
    if (DAT_146543e80 == 0)
    {
        DAT_146543e80 = FUN_141da1710(DAT_146543ea0);
    }
}
}   // namespace f4m_141da4960

// @f4 0x141da49c0
namespace f4m_141da49c0 {
struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object;

struct Object
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
};

extern unsigned char DAT_142c49db8[];
void FUN_141b10d50(void*, void*, int, int);

void FUN_141da49c0(Object* apArg1, int apArg2)
{
    StackObj20 tmp;
    tmp.m8 = apArg1;
    tmp.m0 = DAT_142c49db8;
    FUN_141b10d50(&apArg1->m18, &tmp, apArg2, 8);
}
}   // namespace f4m_141da49c0

// @f4 0x141da4a50
namespace f4m_141da4a50 {
extern void* DAT_146543e80;
void FUN_141da2060(void*);

void FUN_141da4a50()
{
    if (DAT_146543e80 != 0)
    {
        FUN_141da2060(DAT_146543e80);
        DAT_146543e80 = 0;
    }
}
}   // namespace f4m_141da4a50

// @f4 0x141da4a80
namespace f4m_141da4a80 {
extern void* DAT_146543e80;
void FUN_141da2060(void*);

void FUN_141da4a80()
{
    if (DAT_146543e80 != 0)
    {
        FUN_141da2060(DAT_146543e80);
        DAT_146543e80 = 0;
    }
}
}   // namespace f4m_141da4a80

// @f4 0x141da4ab0
namespace f4m_141da4ab0 {
// Empty stub: returns immediately without touching any state.
void FUN_141da4ab0() {
}
}   // namespace f4m_141da4ab0

// @f4 0x141da4ac0
namespace f4m_141da4ac0 {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *FUN_141da4ac0();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::FUN_141da4ac0()
{
    return form;
}
}   // namespace f4m_141da4ac0

// @f4 0x141da4ad0
namespace f4m_141da4ad0 {
// Unknown class; FUN_141da4ad0 returns the float stored at offset 0x20.  src: placeholder
struct Unk_140563960
{
    int   unk00;
    int   unk04;
    int   unk08;
    int   unk0C;
    int   unk10;
    int   unk14;
    int   unk18;
    int   unk1C;
    float unk20;
};

float FUN_141da4ad0(Unk_140563960* object)
{
    return object->unk20;
}
}   // namespace f4m_141da4ad0

// @f4 0x141da4ae0
namespace f4m_141da4ae0 {
struct Object;

struct Object
{
    uint8_t pad0[0x348];
    float m348; // +0x348
};


float FUN_141da4ae0(Object* apArg1)
{
    return apArg1->m348;
}
}   // namespace f4m_141da4ae0

// @f4 0x141da4af0
namespace f4m_141da4af0 {
struct Record_141da4af0
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    unsigned __int64 unk38;
    unsigned __int64 unk40;
    unsigned __int64 unk48;
    unsigned __int64 unk50;
    unsigned __int64 unk58;
    float value;
};
float FUN_141da4af0(const Record_141da4af0* record)
{
    return record->value;
}
}   // namespace f4m_141da4af0

// @f4 0x141da4b00
namespace f4m_141da4b00 {
extern unsigned char DAT_146543ea0[];

void* FUN_141da4b00()
{
    return DAT_146543ea0;
}
}   // namespace f4m_141da4b00

// @f4 0x141da4b10
namespace f4m_141da4b10 {
extern unsigned char DAT_146543e90[];

void* FUN_141da4b10()
{
    return DAT_146543e90;
}
}   // namespace f4m_141da4b10

// @f4 0x141da4b20
namespace f4m_141da4b20 {
struct Object;

struct Object
{
    uint8_t pad0[0x398];
    float m398; // +0x398
};


float FUN_141da4b20(Object* apArg1)
{
    return apArg1->m398;
}
}   // namespace f4m_141da4b20

// @f4 0x141da4b30
namespace f4m_141da4b30 {
// Stand-in for the object whose layout is not yet in the shared headers:
// the only known member is a pointer at offset 0x20.
class Object20
{
public:
    char unk00;
    char unk01;
    char unk02;
    char unk03;
    char unk04;
    char unk05;
    char unk06;
    char unk07;
    char unk08;
    char unk09;
    char unk0A;
    char unk0B;
    char unk0C;
    char unk0D;
    char unk0E;
    char unk0F;
    char unk10;
    char unk11;
    char unk12;
    char unk13;
    char unk14;
    char unk15;
    char unk16;
    char unk17;
    char unk18;
    char unk19;
    char unk1A;
    char unk1B;
    char unk1C;
    char unk1D;
    char unk1E;
    char unk1F;
    void * unk20;

    void * FUN_141da4b30();
};

// FUN_141da4b30: returns the pointer stored at offset 0x20 of the object.
void * Object20::FUN_141da4b30()
{
    return this->unk20;
}
}   // namespace f4m_141da4b30

// @f4 0x141da4b40
namespace f4m_141da4b40 {
extern unsigned int DAT_146543de8;
unsigned int FUN_141da4b40()
{
    return DAT_146543de8;
}
}   // namespace f4m_141da4b40

// @f4 0x141da4b50
namespace f4m_141da4b50 {
struct Object;

struct Object
{
    uint8_t pad0[0x97];
    unsigned char m97; // +0x97
};


int FUN_141da4b50(Object* apArg1)
{
    return apArg1->m97;
}
}   // namespace f4m_141da4b50

// @f4 0x141da4b60
namespace f4m_141da4b60 {
// Object whose stored float this getter returns; fields named at their offsets.
struct Unk42B310 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    float unk48;
    float unk4c;
    float unk50;
};

static_assert(offsetof(Unk42B310, unk50) == 0x50, "field offset");

// Returns the float stored at offset 0x50.
float FUN_141da4b60(const Unk42B310* obj)
{
    return obj->unk50;
}
}   // namespace f4m_141da4b60

// @f4 0x141da4b70
namespace f4m_141da4b70 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_141da4bd0(void*);

void FUN_141da4b70(Object* apArg1)
{
    FUN_141da4bd0(&apArg1->m8);
}
}   // namespace f4m_141da4b70

// @f4 0x141da4b80
namespace f4m_141da4b80 {
struct BSTScatterTableEntryUnsignedFloat {
    uint32_t key;
    uint32_t pad04;
    BSTScatterTableEntryUnsignedFloat* next;
};

struct BSTScatterTableKernelUnsignedFloat {
    uint8_t pad00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    BSTScatterTableEntryUnsignedFloat* pTerminator;

    bool QContainsKey(BSTScatterTableEntryUnsignedFloat const* apTable, unsigned int auiHashValue, unsigned int const& aKey) const;
};

// src: PC_PDB_2019 0x141da4b80
bool BSTScatterTableKernelUnsignedFloat::QContainsKey(BSTScatterTableEntryUnsignedFloat const* apTable, unsigned int auiHashValue, unsigned int const& aKey) const
{
    BSTScatterTableEntryUnsignedFloat const* result = 0;
    if (apTable) {
        BSTScatterTableEntryUnsignedFloat const* entry = &apTable[(uiSize - 1) & auiHashValue];
        if (entry && entry->next) {
            unsigned int wanted = aKey;
            do {
                if (entry->key == wanted) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != pTerminator);
        }
    }
    return result ? true : false;
}
}   // namespace f4m_141da4b80

// @f4 0x141da4bd0
namespace f4m_141da4bd0 {
extern "C" void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);

struct BSTScatterTableEntry_uint_float_8 {
    uint32_t key;
    float value;
    BSTScatterTableEntry_uint_float_8* next;
};

struct BSTScatterTableBase_uint_float_8 {
    uint8_t pad0[4];
    uint32_t capacity;
    uint8_t pad8[8];
    BSTScatterTableEntry_uint_float_8* sentinel;
    uint8_t pad18[8];
    BSTScatterTableEntry_uint_float_8* pTable;

    bool QContainsKeyImpl(const uint32_t& aKey) const;
};

// src: PC_PDB_2019 0x141da4bd0
bool BSTScatterTableBase_uint_float_8::QContainsKeyImpl(const uint32_t& aKey) const
{
    uint32_t hash;
    FUN_141b107a0(&hash, aKey, 0);
    BSTScatterTableEntry_uint_float_8* result = nullptr;
    if (pTable) {
        BSTScatterTableEntry_uint_float_8* entry = pTable + ((capacity - 1) & hash);
        if (entry && entry->next) {
            do {
                if (entry->key == aKey) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return result ? true : false;
}
}   // namespace f4m_141da4bd0

// @f4 0x141da4e10
namespace f4m_141da4e10 {
// src: PC_PDB_2019 0x141da4e10
// bhkCharacterController::QUseZ

class hknpCharacterState
{
public:
    enum hknpCharacterStateType
    {
        STATE_DEFAULT = 0,
        STATE_QUERY = 4,
        STATE_LAST = 6
    };
};

class hknpCharacterContext
{
public:
    hknpCharacterState::hknpCharacterStateType getState() const;
};

class bhkCharacterController
{
public:
    bool QUseZ() const;

private:
    unsigned char m_state[0x2A0];
    hknpCharacterContext Context;   // 0x2A0
};

bool bhkCharacterController::QUseZ() const
{
    const hknpCharacterState::hknpCharacterStateType state = Context.getState();
    return state >= hknpCharacterState::STATE_QUERY && state <= hknpCharacterState::STATE_LAST;
}
}   // namespace f4m_141da4e10

// @f4 0x141da4e30
namespace f4m_141da4e30 {
// Grows a heap-allocated scatter table to twice its size and moves every used entry into the new block.

// The engine heap.  src: PC_PDB_2019
class MemoryManager {
public:
    // src: PC_PDB_2019 0x1400048a0
    static MemoryManager& Instance();

    // src: PC_PDB_2019 0x141b0efd0
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
    // src: PC_PDB_2019 0x141b0f2e0
    void Deallocate(void* block, bool aligned);

protected:
    // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* manager, uint32_t* state);
};

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

inline MemoryManager& MemoryManager::Instance()
{
    if (DAT_1438cce00 != 2) {
        UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

// src: PC_PDB_2019
namespace BSCRC32 {
    // src: PC_PDB_2019 0x141b10830
    void GenerateCRC(uint32_t& crc, uint64_t value, uint32_t seed);
}

// src: PC_PDB_2019
class bhkNPCollisionObject;

// src: PC_PDB_2019
struct DamageImpactData;

// src: PC_PDB_2019
struct BSTScatterTableDefaultKVStorage {
};



// src: PC_PDB_2019
template <class Key>
struct BSTScatterTableDefaultHashPolicy {
    uint32_t operator()(Key key) const
    {
        uint32_t crc;
        BSCRC32::GenerateCRC(crc, reinterpret_cast<uint64_t>(key), 0);
        return crc;
    }
};

// One slot of a scatter table; `next` is null while the slot is free.  src: PC_PDB_2019
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry {
    Key key;
    Value value;
    BSTScatterTableEntry* next;
};

// Keeps the entry block on the engine heap.  src: PC_PDB_2019
template <class Entry>
struct BSTScatterTableHeapAllocator {
    Entry* Allocate(uint32_t count)
    {
        return static_cast<Entry*>(MemoryManager::Instance().Allocate(count * sizeof(Entry), 0, false));
    }
    void Deallocate(Entry* block) { MemoryManager::Instance().Deallocate(block, false); }

    uint64_t unk00;
    Entry* entries;
};

// src: PC_PDB_2019
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, uint32_t MinSize>
struct BSTScatterTableTraits {
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
    typedef HashPolicy HashPolicyType;
    typedef Allocator AllocatorType;
    enum { MinimumSize = MinSize };
};

// The table bookkeeping and the algorithms on a block of entries.  src: PC_PDB_2019
template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::EntryType Entry;

    // src: PC_PDB_2019
    bool SetAt(Entry* entries, uint32_t hash, Entry* source);

    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t lastFree;
    Entry* sentinel;
};

// A scatter table with its entry block.  src: PC_PDB_2019
template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits> {
public:
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::HashPolicyType HashPolicy;

    typename Traits::AllocatorType allocator;

private:
    // src: PC_PDB_2019
    void Rehash();
};

template <class Traits>
void BSTScatterTableBase<Traits>::Rehash()
{
    uint32_t oldCapacity = this->capacity;
    Entry* oldEntries = allocator.entries;
    uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : Traits::MinimumSize;
    Entry* newEntries = allocator.Allocate(newCapacity);
    this->capacity = newCapacity;
    this->free = newCapacity;
    allocator.entries = newEntries;
    this->lastFree = newCapacity;
    if (newEntries) {
        for (uint32_t i = newCapacity; i; --i) {
            newEntries->next = 0;
            ++newEntries;
        }
    }
    if (oldEntries) {
        Entry* entry = oldEntries;
        uint32_t count = oldCapacity;
        while (count) {
            --count;
            if (entry->next) {
                this->SetAt(allocator.entries, HashPolicy()(entry->key), entry);
            }
            ++entry;
        }
        allocator.Deallocate(oldEntries);
    }
}

typedef BSTScatterTableEntry<bhkNPCollisionObject*, DamageImpactData*, BSTScatterTableDefaultKVStorage> TableEntry;
typedef BSTScatterTableTraits<bhkNPCollisionObject*, DamageImpactData*, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<bhkNPCollisionObject*>, BSTScatterTableHeapAllocator<TableEntry>, 8> TableTraits;

// src: PC_PDB_2019 0x141da4e30
template void BSTScatterTableBase<TableTraits>::Rehash();
}   // namespace f4m_141da4e30

// @f4 0x141da4f40
namespace f4m_141da4f40 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_1405d2110(void*, void*);

void* FUN_141da4f40(Object* apArg1, void* apArg2)
{
    FUN_1405d2110(&apArg1->m8, apArg2);
    return apArg2;
}
}   // namespace f4m_141da4f40

// @f4 0x141da4f80
namespace f4m_141da4f80 {
extern "C" bool FUN_141b10f40(void* self, void* functor, unsigned int n, unsigned int allocSize, unsigned int elemSize);
extern "C" char DAT_142c49db8;

struct Functor
{
    void* m_vtable;
    void* m_owner;
};

class BSTArray
{
public:
    bool SetAllocSize(unsigned int allocSize);
    char m_pad[0x10];
    unsigned int m_size;
};

// src: PC_PDB_2019 0x141da4f80
bool BSTArray::SetAllocSize(unsigned int allocSize)
{
    unsigned int n = m_size;
    void* vt = &DAT_142c49db8;
    Functor f;
    f.m_vtable = vt;
    f.m_owner = this;
    return FUN_141b10f40((char*)this + 0x18, &f, n, allocSize, 8);
}
}   // namespace f4m_141da4f80

// @f4 0x141da4fd0
namespace f4m_141da4fd0 {
struct ScatterEntry_141da4fd0 {
    uint64_t key;
    uint8_t val[8];
    ScatterEntry_141da4fd0* next;
};

struct ScatterTable_141da4fd0;
extern ScatterEntry_141da4fd0* FUN_141da4480(ScatterTable_141da4fd0* table, ScatterEntry_141da4fd0* entries);
extern void FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterTable_141da4fd0 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_141da4fd0* sentinel;

    bool SetAt(ScatterEntry_141da4fd0* entries, uint32_t hash, ScatterEntry_141da4fd0* srcEntry);
};

// src: PC_PDB_2019 0x141da4fd0
bool ScatterTable_141da4fd0::SetAt(ScatterEntry_141da4fd0* entries, uint32_t hash, ScatterEntry_141da4fd0* srcEntry) {
    bool result = false;
    if (entries) {
        ScatterEntry_141da4fd0* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            memcpy_s(entry, sizeof(ScatterEntry_141da4fd0), srcEntry, sizeof(ScatterEntry_141da4fd0));
            entry->next = sentinel;
            --freeCount;
            result = true;
        } else {
            ScatterEntry_141da4fd0* freeEntry = FUN_141da4480(this, entries);
            uint32_t existingHash;
                    FUN_141b10830(&existingHash, entry->key, 0);
            ScatterEntry_141da4fd0* home = &entries[existingHash & (capacity - 1)];
            if (entry == home) {
                memcpy_s(freeEntry, sizeof(ScatterEntry_141da4fd0), srcEntry, sizeof(ScatterEntry_141da4fd0));
                freeEntry->next = entry->next;
                entry->next = freeEntry;
            } else {
                while (home->next != entry) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(ScatterEntry_141da4fd0), entry, sizeof(ScatterEntry_141da4fd0));
                home->next = freeEntry;
                memcpy_s(entry, sizeof(ScatterEntry_141da4fd0), srcEntry, sizeof(ScatterEntry_141da4fd0));
                entry->next = sentinel;
            }
            result = true;
        }
    }
    return result;
}
}   // namespace f4m_141da4fd0
