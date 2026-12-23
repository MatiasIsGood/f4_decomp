// src/f4staging/f4blk_1405f0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>

// @f4 0x1405f2030
namespace f4m_1405f2030 {
struct BSTTupleTESFileUint;  // BSTTuple<TESFile*,uint>

// BSTArray<BSTTuple<TESFile*,uint>, BSTArrayHeapAllocator>
struct BSTTupleTESFileUintArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTupleTESFileUintArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BSTTuple<TESFile*,uint>) */);
}
}   // namespace f4m_1405f2030

// @f4 0x1405f2070
namespace f4m_1405f2070 {
struct BGSLocationReferenceIDArray;  // BGSLocationReferenceIDArray

// BSTArray<BGSLocationReferenceIDArray, BSTArrayHeapAllocator>
struct BGSLocationReferenceIDArrayArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSLocationReferenceIDArrayArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 32  /* sizeof(BGSLocationReferenceIDArray) */);
}
}   // namespace f4m_1405f2070

// @f4 0x1405f20b0
namespace f4m_1405f20b0 {
struct Anonymous_namespace_UNLOADED_NPC_DATA;  // `anonymous_namespace'::UNLOADED_NPC_DATA

// BSTArray<`anonymous_namespace'::UNLOADED_NPC_DATA, BSTArrayHeapAllocator>
struct Anonymous_namespace_UNLOADED_NPC_DATAArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t Anonymous_namespace_UNLOADED_NPC_DATAArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 32  /* sizeof(`anonymous_namespace'::UNLOADED_NPC_DATA) */);
}
}   // namespace f4m_1405f20b0

// @f4 0x1405f20f0
namespace f4m_1405f20f0 {
extern const void* const DAT_142cbbb98[];

// src: REASONED grows the array using the allocator identified by RTTI and returns the new entry index.
uint32_t AppendInlineEntryOfSize4(uint8_t* fields) {
    uint32_t capacity = *reinterpret_cast<uint32_t*>(fields) & 0x7fffffff;
    const void* callback[] = {DAT_142cbbb98, fields};
    return reinterpret_cast<BSTArrayBase*>(fields + 0x10)->AddUninitialized(
        *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(callback), capacity, 0x4);
}
}   // namespace f4m_1405f20f0

// @f4 0x1405f2130
namespace f4m_1405f2130 {
struct Record_1405f2130
{
    uint32_t flags;              
    uint32_t unk04;              
    uint32_t* data;              
    uint32_t count;              
    uint32_t unk14;              
};

struct Object_1405f2130
{
    uint64_t unk00;              
    uint64_t unk08;              
    uint64_t unk10;              
    uint64_t unk18;              
    uint64_t unk20;              
    uint64_t unk28;              
    uint64_t unk30;              
    uint64_t unk38;              
    uint64_t unk40;              
    uint64_t unk48;              
    uint64_t unk50;              
    uint64_t unk58;              
    uint64_t unk60;              
    uint64_t unk68;              
    uint64_t unk70;              
    uint64_t unk78;              
    uint64_t unk80;              
    uint64_t unk88;              
    uint64_t unk90;              
    uint64_t unk98;              
    uint64_t unkA0;              
    uint64_t unkA8;              
    uint64_t unkB0;              
    Record_1405f2130* records;   
    uint64_t unkC0;              
    uint64_t unkC8;              
    uint64_t unkD0;              
    uint64_t unkD8;              
    uint64_t unkE0;              
    uint64_t unkE8;              
    uint64_t unkF0;              
    uint64_t unkF8;              
    uint64_t unk100;             
    uint64_t unk108;             
    uint64_t unk110;             
    uint64_t unk118;             
    uint64_t unk120;             
    uint64_t unk128;             
    uint64_t unk130;             
    uint64_t unk138;             
    uint64_t unk140;             
    uint64_t unk148;             
    uint64_t unk150;             
    uint64_t unk158;             
    uint64_t unk160;             
    uint64_t unk168;             
    uint64_t unk170;             
    uint64_t unk178;             
    uint64_t unk180;             
    uint64_t unk188;             
    uint64_t unk190;             
    uint64_t unk198;             
    uint64_t unk1A0;             
    uint64_t unk1A8;             
    uint64_t unk1B0;             
    uint64_t unk1B8;             
    uint64_t unk1C0;             
    uint64_t unk1C8;             
    uint64_t unk1D0;             
    uint64_t unk1D8;             
    uint64_t unk1E0;             
    uint64_t unk1E8;             
    uint64_t unk1F0;             
    uint64_t unk1F8;             
    uint64_t unk200;             
    uint64_t unk208;             
    uint64_t unk210;             
    uint64_t unk218;             
    uint64_t unk220;             
    uint64_t unk228;             
    uint64_t unk230;             
    uint64_t unk238;             
    uint64_t unk240;             
    uint64_t unk248;             
    uint64_t unk250;             
    uint64_t unk258;             
    uint64_t unk260;             
    uint64_t unk268;             
    uint64_t unk270;             
    uint64_t unk278;             
    uint64_t unk280;             
    uint64_t unk288;             
    uint64_t unk290;             
    uint64_t unk298;             
    uint64_t unk2A0;             
    uint64_t unk2A8;             
    uint32_t counter;            
    uint32_t unk2B4;             
};

void FUN_1405f1940(Record_1405f2130* record, uint32_t* value);

bool FUN_1405f2130(Object_1405f2130* object, uint32_t index, uint32_t* value)
{
    Record_1405f2130* record = &object->records[index];
    uint32_t count = record->count;
    uint32_t found = UINT32_MAX;

    for (uint32_t i = 0; i < count && found == UINT32_MAX; ++i)
    {
        uint32_t* entries = (record->flags & 0x80000000)
            ? (uint32_t*)&record->data
            : record->data;
        if (entries[i] == *value)
            found = i;
    }

    bool notFound = (found == UINT32_MAX);
    if (notFound)
    {
        FUN_1405f1940(record, value);
        ++object->counter;
    }
    return notFound;
}
}   // namespace f4m_1405f2130

// @f4 0x1405f21c0
namespace f4m_1405f21c0 {
struct EntryTable {
    uint64_t keys[6];
    void* values[7];
};

struct Entry {
    uint64_t key;
    void* next;
};

// Copies the key at index into entry and links it to the value that follows it.
void FUN_1405f21c0(Entry* entry, EntryTable* table, uint32_t index) {
    memcpy_s(entry, sizeof(entry->key), &table->keys[index], sizeof(entry->key));
    entry->next = table->values[index + 1];
}
}   // namespace f4m_1405f21c0

// @f4 0x1405f2210
namespace f4m_1405f2210 {
struct Obj {
    char m_pad_0x0[0x8];
    void* m_value;
};

extern "C" void FUN_141b119a0(void*, int, int, int);
void FUN_1405f2210(Obj* self, int b, int c) { FUN_141b119a0(self->m_value, b, c, 4); }
}   // namespace f4m_1405f2210

// @f4 0x1405f2220
namespace f4m_1405f2220 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_1405f2220(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_1405f2220

// @f4 0x1405f2270
namespace f4m_1405f2270 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_1405f2270(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_1405f2270

// @f4 0x1405f22c0
namespace f4m_1405f22c0 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_1405f22c0(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_1405f22c0

// @f4 0x1405f2320
namespace f4m_1405f2320 {
// Inserts an index into a small scatter table: each slot holds (index << 16) | next, 0xFFFFFFFF marks a free slot.

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    const T& operator[](uint32_t index) const { return static_cast<const T*>(this->data)[index]; }
};


class BGSBaseAlias
{
public:
    virtual ~BGSBaseAlias();

    uint64_t unk08;
    uint64_t unk10;
    uint32_t unk18;
};

class TESQuest
{
public:
    struct AliasesAccess
    {
        // src: reasoned name
        static uint32_t GetHash(const BSTArray<BGSBaseAlias*, BSTArrayHeapAllocator>& aliases, unsigned int index) { return aliases[index]->unk18; }
    };
};

template <class Container, class Access>
struct BSTSmallIndexScatterTableTraits
{
    typedef Container ContainerType;
    typedef Access AccessType;
};

template <class Traits>
class BSTSmallIndexScatterTable
{
public:
    typedef typename Traits::ContainerType Container;
    typedef typename Traits::AccessType Access;

    enum
    {
        kEmpty = 0xFFFFFFFF,
        kEndOfChain = 0xFFFF
    };

private:
    bool BaseInsert(unsigned int index, const Container& container);

    uint64_t unk00;
    uint32_t* table;
    uint32_t size;
    uint32_t mask;
    uint32_t freeCount;
    uint32_t freeCursor;
};

// src: PC_PDB_2019 0x1405f2320
template <class Traits>
bool BSTSmallIndexScatterTable<Traits>::BaseInsert(unsigned int index, const Container& container)
{
    uint32_t hash = Access::GetHash(container, index) & mask;
    uint32_t& home = table[hash];
    if (home == kEmpty)
    {
        home = (index << 16) | kEndOfChain;
        --freeCount;
        return true;
    }

    if (freeCount != 0)
    {
        do
        {
            freeCursor = (freeCursor - 1) & mask;
        } while (table[freeCursor] != kEmpty);

        uint32_t slot = freeCursor;

        uint32_t occupant = home;
        uint32_t occupantHash = Access::GetHash(container, occupant >> 16) & mask;
        if (occupantHash == hash)
        {
            table[slot] = (index << 16) | (occupant & 0xFFFF);
            table[hash] = (table[hash] & 0xFFFF0000) | slot;
        }
        else
        {
            uint32_t prev = occupantHash;
            for (uint32_t next = static_cast<uint16_t>(table[prev]); next != hash; next = static_cast<uint16_t>(table[prev]))
                prev = next;
            table[slot] = occupant;
            table[prev] = (table[prev] & 0xFFFF0000) | slot;
            table[hash] = (index << 16) | kEndOfChain;
        }
        --freeCount;
        return true;
    }
    return false;
}
typedef BSTSmallIndexScatterTable<BSTSmallIndexScatterTableTraits<BSTArray<BGSBaseAlias*, BSTArrayHeapAllocator>, TESQuest::AliasesAccess> > AliasScatterTable;

template bool AliasScatterTable::BaseInsert(unsigned int, const BSTArray<BGSBaseAlias*, BSTArrayHeapAllocator>&);
}   // namespace f4m_1405f2320

// @f4 0x1405f2490
namespace f4m_1405f2490 {
// Inserts an index into a small scatter table: each slot holds (index << 16) | next, 0xFFFFFFFF marks a free slot.

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    const T& operator[](uint32_t index) const { return static_cast<const T*>(this->data)[index]; }
};


class BGSQuestObjective
{
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t unk18;
    uint16_t unk1C;
};

class TESQuest
{
public:
    struct ListObjectivesAccess
    {
        // src: reasoned name
        static uint32_t GetHash(const BSTArray<BGSQuestObjective*, BSTArrayHeapAllocator>& objectives, unsigned int index) { return objectives[index]->unk1C; }
    };
};

template <class Container, class Access>
struct BSTSmallIndexScatterTableTraits
{
    typedef Container ContainerType;
    typedef Access AccessType;
};

template <class Traits>
class BSTSmallIndexScatterTable
{
public:
    typedef typename Traits::ContainerType Container;
    typedef typename Traits::AccessType Access;

    enum
    {
        kEmpty = 0xFFFFFFFF,
        kEndOfChain = 0xFFFF
    };

private:
    bool BaseInsert(unsigned int index, const Container& container);

    uint64_t unk00;
    uint32_t* table;
    uint32_t size;
    uint32_t mask;
    uint32_t freeCount;
    uint32_t freeCursor;
};

// src: PC_PDB_2019 0x1405f2490
template <class Traits>
bool BSTSmallIndexScatterTable<Traits>::BaseInsert(unsigned int index, const Container& container)
{
    uint32_t hash = Access::GetHash(container, index) & mask;
    uint32_t& home = table[hash];
    if (home == kEmpty)
    {
        home = (index << 16) | kEndOfChain;
        --freeCount;
        return true;
    }

    if (freeCount != 0)
    {
        do
        {
            freeCursor = (freeCursor - 1) & mask;
        } while (table[freeCursor] != kEmpty);

        uint32_t slot = freeCursor;

        uint32_t occupant = home;
        uint32_t occupantHash = Access::GetHash(container, occupant >> 16) & mask;
        if (occupantHash == hash)
        {
            table[slot] = (index << 16) | (occupant & 0xFFFF);
            table[hash] = (table[hash] & 0xFFFF0000) | slot;
        }
        else
        {
            uint32_t prev = occupantHash;
            for (uint32_t next = static_cast<uint16_t>(table[prev]); next != hash; next = static_cast<uint16_t>(table[prev]))
                prev = next;
            table[slot] = occupant;
            table[prev] = (table[prev] & 0xFFFF0000) | slot;
            table[hash] = (index << 16) | kEndOfChain;
        }
        --freeCount;
        return true;
    }
    return false;
}
typedef BSTSmallIndexScatterTable<BSTSmallIndexScatterTableTraits<BSTArray<BGSQuestObjective*, BSTArrayHeapAllocator>, TESQuest::ListObjectivesAccess> > ObjectiveScatterTable;

template bool ObjectiveScatterTable::BaseInsert(unsigned int, const BSTArray<BGSQuestObjective*, BSTArrayHeapAllocator>&);
}   // namespace f4m_1405f2490

// @f4 0x1405f2600
namespace f4m_1405f2600 {
// Inserts an index into a small scatter table: each slot holds (index << 16) | next, 0xFFFFFFFF marks a free slot.

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    const T& operator[](uint32_t index) const { return static_cast<const T*>(this->data)[index]; }
};


class TESQuestStage
{
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
};

class TESQuest
{
public:
    struct ListStagesAccess
    {
        // src: reasoned name
        static uint32_t GetHash(const BSTArray<TESQuestStage*, BSTArrayHeapAllocator>& stages, unsigned int index) { return stages[index]->unk18; }
    };
};

template <class Container, class Access>
struct BSTSmallIndexScatterTableTraits
{
    typedef Container ContainerType;
    typedef Access AccessType;
};

template <class Traits>
class BSTSmallIndexScatterTable
{
public:
    typedef typename Traits::ContainerType Container;
    typedef typename Traits::AccessType Access;

    enum
    {
        kEmpty = 0xFFFFFFFF,
        kEndOfChain = 0xFFFF
    };

private:
    bool BaseInsert(unsigned int index, const Container& container);

    uint64_t unk00;
    uint32_t* table;
    uint32_t size;
    uint32_t mask;
    uint32_t freeCount;
    uint32_t freeCursor;
};

// src: PC_PDB_2019 0x1405f2600
template <class Traits>
bool BSTSmallIndexScatterTable<Traits>::BaseInsert(unsigned int index, const Container& container)
{
    uint32_t hash = Access::GetHash(container, index) & mask;
    uint32_t& home = table[hash];
    if (home == kEmpty)
    {
        home = (index << 16) | kEndOfChain;
        --freeCount;
        return true;
    }

    if (freeCount != 0)
    {
        do
        {
            freeCursor = (freeCursor - 1) & mask;
        } while (table[freeCursor] != kEmpty);

        uint32_t slot = freeCursor;

        uint32_t occupant = home;
        uint32_t occupantHash = Access::GetHash(container, occupant >> 16) & mask;
        if (occupantHash == hash)
        {
            table[slot] = (index << 16) | (occupant & 0xFFFF);
            table[hash] = (table[hash] & 0xFFFF0000) | slot;
        }
        else
        {
            uint32_t prev = occupantHash;
            for (uint32_t next = static_cast<uint16_t>(table[prev]); next != hash; next = static_cast<uint16_t>(table[prev]))
                prev = next;
            table[slot] = occupant;
            table[prev] = (table[prev] & 0xFFFF0000) | slot;
            table[hash] = (index << 16) | kEndOfChain;
        }
        --freeCount;
        return true;
    }
    return false;
}
typedef BSTSmallIndexScatterTable<BSTSmallIndexScatterTableTraits<BSTArray<TESQuestStage*, BSTArrayHeapAllocator>, TESQuest::ListStagesAccess> > StageScatterTable;

template bool StageScatterTable::BaseInsert(unsigned int, const BSTArray<TESQuestStage*, BSTArrayHeapAllocator>&);
}   // namespace f4m_1405f2600

// @f4 0x1405f27b0
namespace f4m_1405f27b0 {
struct Cursor {
    char* position;
    void* owner;

    Cursor() {}
    Cursor(char* positionValue, void* ownerValue) : position(positionValue), owner(ownerValue) {}
};

struct Container {
    char pad_00[8];
    void* field_08;
    char pad_10[8];
    char* field_18;
    char pad_20[8];
    char* field_28;
    char* field_30;
};

inline Cursor EmptyCursor(Container* container)
{
    char* begin = container->field_28;
    if (container->field_18 != 0) {
        char* limit = container->field_18 + 0x400;
        if (begin >= limit) {
            char* target = *reinterpret_cast<char**>(limit);
            if (target != 0) {
                begin = target;
            }
        }
    }
    return Cursor(begin, 0);
}

inline Cursor FilledCursor(Container* container)
{
    void* owner = container->field_08;
    return Cursor(owner != 0 ? container->field_30 : 0, owner);
}

// Builds a cursor from the container's two position fields and stores it in the result.
Cursor* FUN_1405f27b0(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace f4m_1405f27b0

// @f4 0x1405f28a0
namespace f4m_1405f28a0 {
int64_t FUN_141b158f0();

struct CheckInterval
{
    int64_t startTime;
    int64_t timeLimit;
    uint32_t checks;
    bool expired;

    bool FUN_1405f28a0(uint32_t checkEvery);
};

bool CheckInterval::FUN_1405f28a0(uint32_t checkEvery)
{
    if (!expired)
    {
        ++checks;
        if (checks >= checkEvery)
        {
            checks = 0;
            const int64_t elapsed = FUN_141b158f0() - startTime;
            expired = elapsed > timeLimit;
        }
    }
    return expired;
}
}   // namespace f4m_1405f28a0

// @f4 0x1405f28e0
namespace f4m_1405f28e0 {
// BSTArray<BGSKeyword*, BSTArrayHeapAllocator>
struct BGSKeywordPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Empties the array; the element pointers need no destructor, so only the
// block is released, and only when freeMemory is set.
void FUN_1405f28e0(BGSKeywordPtrArray* array, bool freeMemory)
{
    if (array->data) {
        if (freeMemory) {
            array->Deallocate();
        }
        array->size = 0;
    }
}
}   // namespace f4m_1405f28e0

// @f4 0x1405f2910
namespace f4m_1405f2910 {
struct BSTEventSinkQuestStatus_Event;  // BSTEventSink<QuestStatus::Event>

// BSTArray<BSTEventSink<QuestStatus::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkQuestStatus_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkQuestStatus_EventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1405f2910

// @f4 0x1405f2940
namespace f4m_1405f2940 {
struct BSTEventSinkTESQuestEvent_Event;  // BSTEventSink<TESQuestEvent::Event>

// BSTArray<BSTEventSink<TESQuestEvent::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESQuestEvent_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkTESQuestEvent_EventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1405f2940

// @f4 0x1405f2970
namespace f4m_1405f2970 {
struct BGSQuestInstanceText;  // BGSQuestInstanceText

// BSTArray<BGSQuestInstanceText*, BSTArrayHeapAllocator>
struct BGSQuestInstanceTextPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BGSQuestInstanceTextPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1405f2970

// @f4 0x1405f29a0
namespace f4m_1405f29a0 {
struct BGSQuestObjective;  // BGSQuestObjective

// BSTArray<BGSQuestObjective*, BSTArrayHeapAllocator>
struct BGSQuestObjectivePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BGSQuestObjectivePtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1405f29a0

// @f4 0x1405f29d0
namespace f4m_1405f29d0 {
struct BGSScene;  // BGSScene

// BSTArray<BGSScene*, BSTArrayHeapAllocator>
struct BGSScenePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BGSScenePtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1405f29d0

// @f4 0x1405f2a00
namespace f4m_1405f2a00 {
struct TESGlobal;  // TESGlobal

// BSTArray<TESGlobal*, BSTArrayHeapAllocator>
struct TESGlobalPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void TESGlobalPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1405f2a00

// @f4 0x1405f2a30
namespace f4m_1405f2a30 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void FUN_141b114b0(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void FUN_1405f2a30(bool enable);
};

void NiCamera::FUN_1405f2a30(bool enable)
{
    if (unk08) {
        if (enable) {
            FUN_141b114b0(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_1405f2a30

// @f4 0x1405f2a60
namespace f4m_1405f2a60 {
struct TESQuestStage;  // TESQuestStage

// BSTArray<TESQuestStage*, BSTArrayHeapAllocator>
struct TESQuestStagePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void TESQuestStagePtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1405f2a60

// @f4 0x1405f2a90
namespace f4m_1405f2a90 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void FUN_141b114b0(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void FUN_1405f2a90(bool enable);
};

void NiCamera::FUN_1405f2a90(bool enable)
{
    if (unk08) {
        if (enable) {
            FUN_141b114b0(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_1405f2a90

// @f4 0x1405f2ac0
namespace f4m_1405f2ac0 {
struct TESTopic;  // TESTopic

// BSTArray<TESTopic*, BSTArrayHeapAllocator>
struct TESTopicPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void TESTopicPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1405f2ac0

// @f4 0x1405f2af0
namespace f4m_1405f2af0 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void FUN_141b114b0(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void FUN_1405f2af0(bool enable);
};

void NiCamera::FUN_1405f2af0(bool enable)
{
    if (unk08) {
        if (enable) {
            FUN_141b114b0(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_1405f2af0

// @f4 0x1405f2b20
namespace f4m_1405f2b20 {
struct BSTTupleTESFileUint;  // BSTTuple<TESFile*,uint>

// BSTArray<BSTTuple<TESFile*,uint>, BSTArrayHeapAllocator>
struct BSTTupleTESFileUintArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTTupleTESFileUintArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1405f2b20

// @f4 0x1405f2b50
namespace f4m_1405f2b50 {
void FUN_141b111f0(uint64_t);
void FUN_141b10fc0(uint64_t);
void FUN_141b11250(uint64_t);

void FUN_1405f2b50(int64_t *argument1,char argument2)

{
  int64_t *value1;
  uint64_t value2;
  
  if (*argument1 != 0) {
    if (*(uint32_t *)(argument1 + 2) != 0) {
      value1 = (int64_t *)(*argument1 + 8);
      value2 = (uint64_t)*(uint32_t *)(argument1 + 2);
      do {
        if (*value1 != 0) {
          FUN_141b111f0((uint64_t)(value1));
          *(uint32_t *)(value1 + 2) = 0;
        }
        FUN_141b10fc0((uint64_t)(value1 + 2));
        FUN_141b11250((uint64_t)(value1));
        value1 = value1 + 4;
        value2 = value2 - 1;
      } while (value2 != 0);
    }
    if (argument2 != '\0') {
      FUN_141b111f0((uint64_t)(argument1));
    }
    *(uint32_t *)(argument1 + 2) = 0;
  }
  return;
}
}   // namespace f4m_1405f2b50

// @f4 0x1405f2be0
namespace f4m_1405f2be0 {
struct Anonymous_namespace_UNLOADED_NPC_DATA;  // `anonymous_namespace'::UNLOADED_NPC_DATA

// BSTArray<`anonymous_namespace'::UNLOADED_NPC_DATA, BSTArrayHeapAllocator>
struct Anonymous_namespace_UNLOADED_NPC_DATAArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void Anonymous_namespace_UNLOADED_NPC_DATAArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1405f2be0

// @f4 0x1405f2c10
namespace f4m_1405f2c10 {
// FUN_1405f2c10: empties a small array that has a block: frees the block when asked, and zeroes the count.
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_1405f2c10 {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  FUN_141b11be0();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
};

struct SmallArray_1405f2c10 {
    void FUN_1405f2c10(bool a_freeMemory);

    SmallArrayAllocator_1405f2c10 allocator;  // 00
    BSTArrayBase              base;       // 10
};

void SmallArray_1405f2c10::FUN_1405f2c10(bool a_freeMemory)
{
    if (allocator.Data()) {
        if (a_freeMemory) {
            allocator.FUN_141b11be0();
        }
        base.size = 0;
    }
}
}   // namespace f4m_1405f2c10

// @f4 0x1405f2c50
namespace f4m_1405f2c50 {
struct Elem {
    uint32_t flags;
    uint8_t pad4[0x4];
    void* ptr;
    uint32_t len;
};

class ElemArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void Clear(bool freeMem);
};

void FUN_141b11be0(void* p);
void FUN_141b10fc0(void* p);

void ElemArray::Clear(bool freeMem)
{
    Elem* e = (Elem*)data;
    if (e) {
        uint32_t count = size;
        if (count) {
            uint64_t n = count;
            do {
                void* p = (e->flags & 0x80000000) ? (void*)&e->ptr : e->ptr;
                if (p) {
                    FUN_141b11be0(e);
                    e->len = 0;
                }
                FUN_141b10fc0(&e->len);
                ++e;
                --n;
            } while (n != 0);
        }
        if (freeMem) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1405f2c50

// @f4 0x1405f2d30
namespace f4m_1405f2d30 {
// One block of the arena: 128 slots, then the link to the next block.
struct ArenaPage
{
    void* slots[128];
    ArenaPage* next;
};

struct ObjectArena
{
    void* unknown00;
    ArenaPage* head;        // 08: oldest block
    ArenaPage** tailLink;   // 10
    ArenaPage* current;     // 18: block being filled
    ArenaPage* freePages;   // 20
    void** writePos;        // 28
    void** readPos;         // 30
    uint32_t count;         // 38
};

void FUN_141b138c0(ObjectArena* arena, ArenaPage* page);

inline void ReleaseHead(ObjectArena* arena, ArenaPage* page, ArenaPage* next, bool release)
{
    if (page == arena->current) {
        arena->writePos = 0;
        arena->readPos = 0;
        arena->tailLink = &arena->head;
        arena->current = 0;
    } else {
        arena->readPos = next->slots;
    }
    if (release) {
        FUN_141b138c0(arena, page);
    } else {
        page->next = arena->freePages;
        arena->freePages = arena->head;
    }
    arena->head = next;
}

// Drops every queued slot; blocks are freed when release is set, else kept on the spare list.
void FUN_1405f2d30(ObjectArena* arena, bool release)
{
    while (arena->count) {
        ArenaPage* page = arena->head;
        ++arena->readPos;
        if (arena->readPos >= page->slots + 128) {
            ArenaPage* next = page->next;
            ReleaseHead(arena, page, next, release);
        }
        --arena->count;
    }
    while (arena->head) {
        ArenaPage* next = arena->head->next;
        ReleaseHead(arena, arena->head, next, release);
    }
    arena->current = 0;
    arena->writePos = 0;
    arena->readPos = 0;
    arena->tailLink = &arena->head;
    if (release) {
    while (arena->freePages) {
        ArenaPage* next = arena->freePages->next;
        FUN_141b138c0(arena, arena->freePages);
        arena->freePages = next;
    }
    }
}
}   // namespace f4m_1405f2d30

// @f4 0x1405f2e80
namespace f4m_1405f2e80 {
extern unsigned char DAT_143845978[];

void FUN_141b16b20(unsigned char* pointer);
void FUN_141b16980(unsigned char* pointer, int32_t count);

struct Object
{
    uint8_t unknown000[0x8];
    unsigned char* unknown008;
    int32_t unknown010;
    int32_t unknown014;
    int32_t unknown018;
    int32_t unknown01c;
};

void FUN_1405f2e80(Object* object, bool flag)
{
    unsigned char* pointer = object->unknown008;
    if (pointer == DAT_143845978)
        return;

    if (flag)
    {
        FUN_141b16b20(pointer);
        object->unknown008 = DAT_143845978;
        object->unknown014 = 1;
        object->unknown010 = 2;
        object->unknown018 = 0;
        object->unknown01c = 1;
        return;
    }

    FUN_141b16980(pointer, object->unknown010);
    int32_t value = object->unknown010;
    object->unknown018 = value;
    object->unknown01c = value - 1;
}
}   // namespace f4m_1405f2e80

// @f4 0x1405f2ef0
namespace f4m_1405f2ef0 {
extern unsigned char DAT_143845978[];

void FUN_141b16b20(unsigned char* pointer);
void FUN_141b16980(unsigned char* pointer, int32_t count);

struct Object
{
    uint8_t unknown000[0x8];
    unsigned char* unknown008;
    int32_t unknown010;
    int32_t unknown014;
    int32_t unknown018;
    int32_t unknown01c;
};

void FUN_1405f2ef0(Object* object, bool flag)
{
    unsigned char* pointer = object->unknown008;
    if (pointer == DAT_143845978)
        return;

    if (flag)
    {
        FUN_141b16b20(pointer);
        object->unknown008 = DAT_143845978;
        object->unknown014 = 1;
        object->unknown010 = 2;
        object->unknown018 = 0;
        object->unknown01c = 1;
        return;
    }

    FUN_141b16980(pointer, object->unknown010);
    int32_t value = object->unknown010;
    object->unknown018 = value;
    object->unknown01c = value - 1;
}
}   // namespace f4m_1405f2ef0

// @f4 0x1405f2f60
namespace f4m_1405f2f60 {
struct HashEntry;
extern HashEntry DAT_143845978;
void FUN_141b16b20(HashEntry* entries);
void FUN_141b16980(HashEntry* entries, uint32_t capacity);

struct HashTable
{
    void* allocator;
    HashEntry* entries;
    uint32_t capacity;
    uint32_t indexMask;
    uint32_t freeCount;
    uint32_t freeHint;

    void FUN_1405f2f60(bool releaseStorage);
};

void HashTable::FUN_1405f2f60(bool releaseStorage)
{
    if (entries != &DAT_143845978)
    {
        if (releaseStorage)
        {
            FUN_141b16b20(entries);
            entries = &DAT_143845978;
            indexMask = 1;
            capacity = 2;
            freeCount = 0;
            freeHint = 1;
        }
        else
        {
            FUN_141b16980(entries, capacity);
            freeCount = capacity;
            freeHint = capacity - 1;
        }
    }
}
}   // namespace f4m_1405f2f60

// @f4 0x1405f2fd0
namespace f4m_1405f2fd0 {
struct Member8
{
	char data[0x70];
};

struct Object
{
	char pad00[0x8];
	Member8 k8;
	unsigned __int64 u78;
	unsigned __int64 u80;
	unsigned __int64 u88;
	unsigned __int64 u90;
	unsigned char u98;
};
void FUN_14072a8d0(void* apThis);

void FUN_1405f2fd0(Object* apThis)
{
	FUN_14072a8d0(&apThis->k8);
	apThis->u80 = 0;
	apThis->u78 = 0;
	apThis->u90 = 0;
	apThis->u88 = 0;
	apThis->u98 = 0;
}
}   // namespace f4m_1405f2fd0
