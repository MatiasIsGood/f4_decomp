// src/f4staging/f4blk_141000000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x141003080
namespace f4m_141003080 {
// BSTScatterTableEntry<uint, CombatBlackboardFlag*>: one slot of the hash table.
struct UintCombatBlackboardFlagEntry {
    uint32_t key;
    void* value;
    UintCombatBlackboardFlagEntry* next;
};

// BSTScatterTableKernel for keys uint and values CombatBlackboardFlag*: the counts of a hash table.
struct UintCombatBlackboardFlagEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintCombatBlackboardFlagEntry* GetNewEntry(UintCombatBlackboardFlagEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintCombatBlackboardFlagEntry* UintCombatBlackboardFlagEntryKernel::GetNewEntry(UintCombatBlackboardFlagEntry* entries)
{
    UintCombatBlackboardFlagEntry* entry = nullptr;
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
}   // namespace f4m_141003080

// @f4 0x1410030e0
namespace f4m_1410030e0 {
// BSTScatterTableEntry<BSFixedString, CombatBlackboardMemberBase*>: one slot of the hash table.
struct BSFixedStringCombatBlackboardMemberBaseEntry {
    void* key;
    void* value;
    BSFixedStringCombatBlackboardMemberBaseEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values CombatBlackboardMemberBase*: the counts of a hash table.
struct BSFixedStringCombatBlackboardMemberBaseEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringCombatBlackboardMemberBaseEntry* GetNewEntry(BSFixedStringCombatBlackboardMemberBaseEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringCombatBlackboardMemberBaseEntry* BSFixedStringCombatBlackboardMemberBaseEntryKernel::GetNewEntry(BSFixedStringCombatBlackboardMemberBaseEntry* entries)
{
    BSFixedStringCombatBlackboardMemberBaseEntry* entry = nullptr;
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
}   // namespace f4m_1410030e0

// @f4 0x141003240
namespace f4m_141003240 {
// Does nothing (an empty override or callback).
void FUN_141003240()
{
}
}   // namespace f4m_141003240

// @f4 0x141003250
namespace f4m_141003250 {
struct Obj {
    char m_pad_0x0[0xc];
    int m_a;
    int m_b;
};
int FUN_141003250(Obj* self) { return self->m_a - self->m_b; }
}   // namespace f4m_141003250

// @f4 0x141003260
namespace f4m_141003260 {
struct Record_141003260
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
};
unsigned int FUN_141003260(const Record_141003260* record)
{
    return record->unk04 - record->unk08;
}
}   // namespace f4m_141003260

// @f4 0x141003270
namespace f4m_141003270 {
extern char DAT_1437b5038;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_141003270() const;
};

const void* BGSProcedureRangeExecState::FUN_141003270() const
{
    return &DAT_1437b5038;
}
}   // namespace f4m_141003270

// @f4 0x141003280
namespace f4m_141003280 {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void FUN_141b0f2e0(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void FUN_141b107a0(uint32_t* outHash, uint32_t key, uint32_t seed);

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

// BSTScatterTable<uint32_t, uint64_t> entry; value type unverified  // src: modding community
struct ScatterEntry {
    uint32_t key;
    uint64_t value;
    ScatterEntry* next;
};

// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void FUN_1410034c0(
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

    // BSTScatterTable<uint32_t, uint64_t>::Grow instantiation; exact owner unverified
    void FUN_141003280();
};

void BSTScatterTable::FUN_141003280() {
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
                FUN_1410034c0(this, entries, hash, entry);
            }
            ++entry;
        }
        FUN_141b0f2e0(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace f4m_141003280

// @f4 0x141003390
namespace f4m_141003390 {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void FUN_141b0f2e0(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);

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

// BSTScatterTable<uint64_t, uint64_t> entry; value type unverified  // src: modding community
struct ScatterEntry {
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void FUN_141003610(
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

    // BSTScatterTable<uint64_t, uint64_t>::Grow instantiation; exact owner unverified
    void FUN_141003390();
};

void BSTScatterTable::FUN_141003390() {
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
                FUN_141b10830(&hash, entry->key, 0);
                FUN_141003610(this, entries, hash, entry);
            }
            ++entry;
        }
        FUN_141b0f2e0(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace f4m_141003390

// @f4 0x1410034c0
namespace f4m_1410034c0 {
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

extern ScatterEntry* FUN_141003080(ScatterTable* table, ScatterEntry* entries);
extern void FUN_141b107a0(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool FUN_1410034c0(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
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
            ScatterEntry* freeEntry = FUN_141003080(table, entries);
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
}   // namespace f4m_1410034c0

// @f4 0x141003610
namespace f4m_141003610 {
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

extern ScatterEntry* FUN_1410030e0(ScatterTable* table, ScatterEntry* entries);
extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool FUN_141003610(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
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
            ScatterEntry* freeEntry = FUN_1410030e0(table, entries);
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
}   // namespace f4m_141003610

// @f4 0x141003760
namespace f4m_141003760 {
// A hash map whose entry table sits at +0x20.
struct HashMap_141003760
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);
bool FUN_1410022e0(HashMap_141003760* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void FUN_141003280(HashMap_141003760* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    FUN_141b107a0(&hash, key, 0);
    return hash;
}

void FUN_141003760(HashMap_141003760* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!FUN_1410022e0(map, map->entries, hash, key, value, &existed))
    {
        FUN_141003280(map);
    }
}
}   // namespace f4m_141003760

// @f4 0x1410037f0
namespace f4m_1410037f0 {
struct HashMap_1410037f0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_141002450(HashMap_1410037f0* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_141003390(HashMap_1410037f0* map);

void FUN_1410037f0(HashMap_1410037f0* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_141002450(map, map->entries, keyHash, key, value, &result))
        FUN_141003390(map);
}
}   // namespace f4m_1410037f0

// @f4 0x141003950
namespace f4m_141003950 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1458cd0a0;

void FUN_14000eea0(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool FUN_141003950(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        FUN_14000eea0((char*)DAT_1458cd0a0 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_141003950

// @f4 0x1410039a0
namespace f4m_1410039a0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1410039a0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1410039a0

// @f4 0x141003a30
namespace f4m_141003a30 {
struct Node_141003a30
{
    uint8_t unk00;
    uint8_t unk01;
    uint8_t type;
    uint8_t flags;
};

typedef bool (*MatchFunc)(Node_141003a30* a_node, Node_141003a30* a_other);

extern MatchFunc** DAT_145a5cf50;

struct NodeRef_141003a30
{
    Node_141003a30* node;
};

uint32_t FUN_141003a30(NodeRef_141003a30* a_this, Node_141003a30* a_node)
{
    if ((a_node->flags & 0x80) ||
        DAT_145a5cf50[a_node->type][a_this->node->type](a_node, a_this->node) != (bool)(a_node->flags & 1))
    {
        return 1;
    }
    return 0;
}
}   // namespace f4m_141003a30

// @f4 0x141003aa0
namespace f4m_141003aa0 {
struct Node_141003aa0
{
    uint8_t unk00;
    uint8_t unk01;
    uint8_t type;
    uint8_t flags;
};

typedef bool (*MatchFunc)(Node_141003aa0* a_node, Node_141003aa0* a_other);

extern MatchFunc** DAT_145a5cf50;

struct NodeRef_141003aa0
{
    Node_141003aa0* node;
};

uint32_t FUN_141003aa0(NodeRef_141003aa0* a_this, Node_141003aa0* a_node)
{
    if ((a_node->flags & 0x80) ||
        DAT_145a5cf50[a_node->type][a_this->node->type](a_node, a_this->node) != (bool)(a_node->flags & 1))
    {
        return 1;
    }
    return 0;
}
}   // namespace f4m_141003aa0

// @f4 0x141003b10
namespace f4m_141003b10 {
struct ShapeKey;

typedef bool (*PairTest)(ShapeKey* first, ShapeKey* second);

// Pair tests indexed by the two shapes' types.
extern PairTest** DAT_145a5cf50;

// Shape descriptor: type at 2; flags at 3 (bit 7 = test required, bit 0 = expected result).
struct ShapeKey
{
    uint8_t pad00[2];
    uint8_t type;   // 0x02
    uint8_t flags;  // 0x03
};

struct ShapeFilter
{
    ShapeKey* shape;  // 0x00

    int FUN_141003b10(ShapeKey* other);
};

// Passes unless the other shape requires a pair test whose result differs from the expected one.
int ShapeFilter::FUN_141003b10(ShapeKey* other)
{
    if (other->flags & 0x80)
    {
        bool result = DAT_145a5cf50[other->type][shape->type](other, shape);
        if (result != (bool)(other->flags & 1))
            return 0;
    }
    return 1;
}
}   // namespace f4m_141003b10

// @f4 0x141003c00
namespace f4m_141003c00 {
struct TargetStruct
{
    uint8_t unk00[0x08];
    float field_08;
    float field_0c;
};

extern "C" bool FUN_141003c00(const TargetStruct* self, const TargetStruct* other)
{
    if (self->field_0c >= other->field_08)
    {
        if (other->field_0c >= self->field_08)
        {
            return true;
        }
    }

    return false;
}
}   // namespace f4m_141003c00

// @f4 0x141003c30
namespace f4m_141003c30 {
struct FloatRange
{
    uint8_t m_auGap00[8];
    float m_fMin;  // 0x08
    float m_fMax;  // 0x0c
};

float FUN_141003c30(FloatRange* self, float value)
{
    if (value > self->m_fMax)
        return value - self->m_fMax;
    if (!(value >= self->m_fMin))
        goto neg;
    return 0.0f;
neg:
    return self->m_fMin - value;
}
}   // namespace f4m_141003c30

// @f4 0x141003c60
namespace f4m_141003c60 {
struct Object;

struct Object
{
	unsigned __int64 u0;
	float f8;
	float fc;
};



void FUN_141003c60(Object* apThis, float afArg1, float afArg2, unsigned __int64 auiArg3)
{
	apThis->f8 = afArg1;
	apThis->fc = afArg2;
	apThis->u0 = auiArg3;
}
}   // namespace f4m_141003c60

// @f4 0x141003c80
namespace f4m_141003c80 {
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* base);

template <class T>
class BSTArray
{
public:
    BSTArray()
    {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

class NiPoint3
{
public:
    NiPoint3() {}
    NiPoint3(const NiPoint3& kPoint) : x(kPoint.x), y(kPoint.y), z(kPoint.z) {}

    float x;
    float y;
    float z;
};

class BSNavmesh;

class BSNavmeshTriangleHandle
{
public:
    BSNavmeshTriangleHandle(const BSNavmeshTriangleHandle& arHandle) : pNavmesh(arHandle.pNavmesh), usTriangle(arHandle.usTriangle) {}

    BSNavmesh* pNavmesh;
    unsigned short usTriangle;
};

class BSNavmeshEdgeHandle : public BSNavmeshTriangleHandle
{
public:
    BSNavmeshEdgeHandle(const BSNavmeshEdgeHandle& arHandle) : BSNavmeshTriangleHandle(arHandle), uiEdge(arHandle.uiEdge) {}

    unsigned int uiEdge;
};

class CombatCoverEdge
{
public:
    BSNavmeshEdgeHandle hEdge;
    NiPoint3 VertexArray[2];
    NiPoint3 Normal;
    NiPoint3 EdgeVector;
    float fLength;
    unsigned int uiCoverKey;
    unsigned short usCoverEdgeIndexArray[2];
};

struct CombatCoverSegment;

class CombatCoverReservation
{
public:
    CombatCoverReservation(const CombatCoverEdge& arCoverEdge);

    CombatCoverEdge CoverEdge;
    BSTArray<CombatCoverSegment> SegmentArray;
};

// src: PC_PDB_2019 0x141003c80
CombatCoverReservation::CombatCoverReservation(const CombatCoverEdge& arCoverEdge) : CoverEdge(arCoverEdge)
{
}
}   // namespace f4m_141003c80
