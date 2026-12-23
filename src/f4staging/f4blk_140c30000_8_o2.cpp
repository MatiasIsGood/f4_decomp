// src/f4staging/f4blk_140c30000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <string.h>
#include <stddef.h>
#include <stdint.h>

// @f4 0x140c38180
namespace f4m_140c38180 {
// addr: 0x140c38180
// src: PC_PDB_2019 0x140c38180
// src: public symbol name, PC_PDB_2019 0x140c38180

class TESQuest_140c38180
{
public:
    char pad[0xf7];
    unsigned char eType; // 0xf7
};

class BGSQuestObjective_140c38180
{
public:
    void* pad0;
    TESQuest_140c38180* pOwnerQuest; // 0x08
};

class BGSInstancedQuestObjective_140c38180
{
public:
    BGSQuestObjective_140c38180* pObjective;
    unsigned int uiInstanceID;
    unsigned int eInstanceState;
};

struct BSTTuple_140c38180
{
    BSTTuple_140c38180() {}
    BSTTuple_140c38180(const BSTTuple_140c38180& o) : first(o.first), second(o.second) {}
    BSTTuple_140c38180(TESQuest_140c38180* a, unsigned __int64 b) : first(a), second(b) {}
    TESQuest_140c38180* first;
    unsigned __int64 second;
};

extern BSTTuple_140c38180 DAT_145a69940;

class PipboyQuestData_140c38180
{
public:
    static BSTTuple_140c38180 FUN_140c38180(const BGSInstancedQuestObjective_140c38180* apQuestObjective);
};

BSTTuple_140c38180 PipboyQuestData_140c38180::FUN_140c38180(const BGSInstancedQuestObjective_140c38180* apQuestObjective)
{
    return (apQuestObjective && apQuestObjective->pObjective->pOwnerQuest && apQuestObjective->pObjective->pOwnerQuest->eType == 6)
        ? DAT_145a69940
        : BSTTuple_140c38180(apQuestObjective->pObjective->pOwnerQuest, apQuestObjective->uiInstanceID);
}
}   // namespace f4m_140c38180

// @f4 0x140c381f0
namespace f4m_140c381f0 {
struct Owner6 {
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Notify() = 0;
};

// FUN_140c381f0: notify the optional object, then report success.
int FUN_140c381f0(void* self, Owner6* obj)
{
    if (obj) obj->Notify();
    return 1;
}
}   // namespace f4m_140c381f0

// @f4 0x140c38220
namespace f4m_140c38220 {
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
int FUN_140c38220(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace f4m_140c38220

// @f4 0x140c38250
namespace f4m_140c38250 {
extern "C" void FUN_141b111f0(BSTArrayHeapAllocator* self);
extern "C" void FUN_141b10fc0(void* self);
extern "C" void FUN_141b11250(void* self);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct Alloc_1403774c0 {
    void* data;
    uint32_t capacity;
    uint32_t pad0c;
    BSTArrayBase base;
    uint32_t unk14;
};

extern "C" int FUN_140c38250(Alloc_1403774c0* self, void* unused, Alloc_1403774c0* obj)
{
    if (obj != nullptr) {
        if (obj->data != nullptr) {
            FUN_141b111f0(reinterpret_cast<BSTArrayHeapAllocator*>(obj));
            *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 0x10) = 0;
        }
        FUN_141b10fc0(reinterpret_cast<uint8_t*>(obj) + 0x10);
        FUN_141b11250(obj);
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, obj, false);
    }
    return 1;
}
}   // namespace f4m_140c38250

// @f4 0x140c382d0
namespace f4m_140c382d0 {
class MemoryManager {
public:
    void FUN_141b0f2e0(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

void FUN_141b111f0(char*);
void FUN_141b10fc0(char*);
void FUN_141b11250(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_140c382d0(char* arg0, char* arg1)
{
    if (arg1 != 0) {
        char* value1 = *reinterpret_cast<char**>(arg1);
        if (value1 != 0) {
            FUN_141b111f0(arg1);
            *reinterpret_cast<uint32_t*>((arg1 + 0x10)) = 0;
        }
        FUN_141b10fc0((arg1 + 0x10));
        FUN_141b11250(arg1);
        int value5 = DAT_1438cce00;
        if (value5 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.FUN_141b0f2e0(arg1, false);
    }
    return 1;
}
}   // namespace f4m_140c382d0

// @f4 0x140c384f0
namespace f4m_140c384f0 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140c384f0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c384f0

// @f4 0x140c38570
namespace f4m_140c38570 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140c38570(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c38570

// @f4 0x140c38600
namespace f4m_140c38600 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140c38600(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140c38600

// @f4 0x140c38620
namespace f4m_140c38620 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1438ccfd8;
void FUN_140004050(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool FUN_140c38620(EventSink* sink)
{
    FUN_140004050(DAT_1438ccfd8, sink);
    return true;
}
}   // namespace f4m_140c38620

// @f4 0x140c38670
namespace f4m_140c38670 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140c38670 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140c38670 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140c38670* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void FUN_1400041b0(void* list, Entry140c38670* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_140c38670(void* context, Entry140c38670** item)
{
    EntryManager140c38670* manager = DAT_1438ccfd0;
    Entry140c38670* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_1400041b0(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140c38670

// @f4 0x140c386c0
namespace f4m_140c386c0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140c386c0(ManagedObject* const& object)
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
}   // namespace f4m_140c386c0

// @f4 0x140c38760
namespace f4m_140c38760 {
// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

struct Object;
void FUN_141b10740(Handle* handle, Object* object, int kind, uint32_t value);

// The kind-16 handle for the object and value.
uint32_t FUN_140c38760(Object* object, uint32_t value)
{
    Handle handle;
    FUN_141b10740(&handle, object, 16, value);
    return handle.value;
}
}   // namespace f4m_140c38760

// @f4 0x140c38790
namespace f4m_140c38790 {
// src: modding community (Buffout 4 PDB)
template <uint32_t N>
struct BSIntToType {
};

// BSTTuple<TESQuest*,unsigned___int64> (stand-in)
struct BSTTupleTESQuestUInt64;

// CRC-32 checksums of objects.  src: modding community (Buffout 4 PDB)
struct BSCRC32 {
    // BSCRC32::GenerateCRC(uint&, void*, uint, uint)  // src: modding community (Buffout 4 PDB)
    static void FUN_141b10740(uint32_t& result, void* data, uint32_t size, uint32_t seed);

    template <class T, uint32_t N>
    static uint32_t CRC(T& data, uint32_t seed, BSIntToType<N>);
};

// The checksum of the 16 bytes of data, continuing from seed.  src: modding community (Buffout 4 PDB)
template <>
uint32_t BSCRC32::CRC<BSTTupleTESQuestUInt64, 16>(BSTTupleTESQuestUInt64& data, uint32_t seed, BSIntToType<16>)
{
    uint32_t result;
    FUN_141b10740(result, &data, 16, seed);
    return result;
}
}   // namespace f4m_140c38790

// @f4 0x140c387c0
namespace f4m_140c387c0 {
struct EntryKey
{
    const void* owner;
    const void* name;
};

struct Entry
{
    EntryKey key;
    void* value;
    Entry* next;
};

struct LookupTable
{
    uint32_t growthPolicy;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    Entry* chainEnd;
};

uint32_t FUN_140c387c0(LookupTable* table, Entry* entries, uint32_t hash,
    const EntryKey& key, void** const& removedValue)
{
    bool removed = false;
    if (entries)
    {
        Entry* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next)
        {
            const void* owner = key.owner;
            Entry* previous = 0;
            do
            {
                if (entry->key.owner == owner && entry->key.name == key.name)
                {
                    removed = true;
                    *removedValue = entry->value;
                    Entry* next = entry->next;
                    Entry* chainEnd = table->chainEnd;
                    if (next == chainEnd)
                    {
                        if (previous)
                            previous->next = chainEnd;
                        entry->next = 0;
                    }
                    else
                    {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(Entry), next, sizeof(Entry));
                        next->next = 0;
                    }
                    ++table->freeCount;
                }
                else
                {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->chainEnd);
        }
    }
    return removed;
}
}   // namespace f4m_140c387c0

// @f4 0x140c38900
namespace f4m_140c38900 {
class PipboyArray;
class PipboyObject;
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* heap, uint32_t* state);
void* FUN_141b0efd0(MemoryManager* heap, size_t size, uint32_t alignment, bool aligned);
PipboyObject* FUN_140c312d0(void* storage, PipboyArray* parent);
void FUN_140c04950(PipboyArray* parent, uint32_t index, PipboyObject* object);
void FUN_140c04780(PipboyArray* parent, PipboyObject* object, uint32_t index);

// src: reasoned name from the PipboyObject vtable installed by the constructor and the two array update paths.
PipboyObject* CreatePipboyArrayObject(PipboyArray* parent, uint32_t index, bool replaceExisting)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t objectSize = 0x98;
    void* storage = FUN_141b0efd0(&DAT_1438cc980, objectSize, 0, false);
    PipboyObject* object = storage ? FUN_140c312d0(storage, parent) : nullptr;
    if (replaceExisting) {
        FUN_140c04950(parent, index, object);
    } else {
        FUN_140c04780(parent, object, index);
    }

    return object;
}
}   // namespace f4m_140c38900

// @f4 0x140c389b0
namespace f4m_140c389b0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    unsigned char m18; // +0x18
};

extern int DAT_1438cce00;
extern unsigned char DAT_142d2be90[];
extern unsigned char DAT_1438cc980[];
void* FUN_140c31a60(void*, void*, Object*);
void* FUN_140c47ac0(Object*, void*);
Object* FUN_141b0efd0(void*, int, int, int);
void* FUN_141b0f450(void*, void*, void*);
void* FUN_141b41d70(void*, void*);
void* FUN_141b41e60(void*);

Object* FUN_140c389b0(void* arName, void* aValue, void* apArg1)
{
    int tmp;
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00, apArg1);
    }
    Object* result2 = (Object*)(FUN_141b0efd0(DAT_1438cc980, 0 + 0x20, 0, 0));
    Object* value8;
    if (result2 != 0)
    {
        void* result3 = FUN_141b41d70(&tmp, apArg1);
        FUN_140c47ac0(result2, arName);
        result2->m0 = DAT_142d2be90;
        FUN_141b41d70(&result2->m18, result3);
        FUN_141b41e60(result3);
        value8 = result2;
    }
    else
    {
        value8 = 0;
    }
    FUN_140c31a60(arName, aValue, value8);
    return value8;
}
}   // namespace f4m_140c389b0

// @f4 0x140c38a70
namespace f4m_140c38a70 {
struct SearchEntry
{
    void* value;
    uint32_t key;
    uint8_t unknown00c[0x4];
};

struct SearchArray
{
    uint8_t unknown000[0x8];
    SearchEntry* entries;
    uint8_t unknown010[0x8];
    uint32_t count;
};

struct SearchValue
{
    void* value;
    uint32_t key;
};

int FUN_140c38a70(SearchArray* object, SearchValue* target, uint32_t startIndex)
{
    uint32_t count = object->count;
    int result = -1;
    for (; startIndex < count; ++startIndex)
    {
        if (result != -1)
            break;
        if (object->entries[startIndex].value == target->value &&
            object->entries[startIndex].key == target->key)
            result = (int)startIndex;
    }
    return result;
}
}   // namespace f4m_140c38a70

// @f4 0x140c38ad0
namespace f4m_140c38ad0 {
struct HandleKey {
    void* object;
    uint32_t id;
};

struct HandleEntry {
    void* object;
    uint32_t id;
    uint32_t pad0c;
};

struct HandleTable {
    int32_t FUN_140c38ad0(const HandleKey& key);

    uint64_t unk00;
    HandleEntry* entries;
    uint64_t unk10;
    uint32_t count;
};

// Index of the matching entry, or -1.
int32_t HandleTable::FUN_140c38ad0(const HandleKey& key) {
    int32_t result = -1;
    for (uint32_t i = 0; i < count; ++i) {
        if (result != -1) {
            break;
        }
        if (entries[i].object == key.object && entries[i].id == key.id) {
            result = i;
        }
    }
    return result;
}
}   // namespace f4m_140c38ad0

// @f4 0x140c38e40
namespace f4m_140c38e40 {
extern unsigned char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

extern void FUN_141b0f2e0(void* manager, void* allocation, bool isArray);
extern void FUN_141b0f450(void* initialized, unsigned int* initFence);
extern void FUN_141b10fc0(BSTArrayBase* arrayBase);
extern void FUN_141b111f0(BSTArrayHeapAllocator* allocator);
extern void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// A dynamically allocated array of instanced quest objectives.  src: PDB 1.10.155
struct QuestObjectiveArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase elements;
};

// A scatter-table entry: key, value and the next entry in the chain.  src: PDB 1.10.155
struct QuestScatterEntry {
    void* quest;
    unsigned __int64 objectiveId;
    QuestObjectiveArray* value;
    QuestScatterEntry* next;
};

//  src: PDB 1.10.155
struct BSTScatterTableBase {
    unsigned char gap0;
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    QuestScatterEntry* pTerminator;
    unsigned char gap18[8];
    QuestScatterEntry* pTable;
};

static bool IsEmpty(const QuestScatterEntry* cur, const QuestScatterEntry* end)
{
    return cur < end && cur->next == 0;
}

void FUN_140c38e40(BSTScatterTableBase* self, const void* functor)
{
    (void)functor;

    QuestScatterEntry* end;
    QuestScatterEntry* it = nullptr;
    QuestScatterEntry* pEnd = nullptr;
    if (self->pTable) {
        it = self->pTable;
        pEnd = self->pTable + self->uiSize;
        while (IsEmpty(it, pEnd))
            ++it;
    }
    if (self->pTable)
        end = self->pTable + self->uiSize;
    else
        end = nullptr;

    while (it != end) {
        QuestObjectiveArray* value = it->value;
        if (value != nullptr) {
            if (value->allocator.data != nullptr) {
                FUN_141b111f0(&value->allocator);
                value->elements.size = 0;
            }
            FUN_141b10fc0(&value->elements);
            FUN_141b11250(&value->allocator);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(DAT_1438cc980, value, false);
        }
        do {
            ++it;
        } while (it < pEnd && !it->next);
    }
}
}   // namespace f4m_140c38e40

// @f4 0x140c38fa0
namespace f4m_140c38fa0 {
// Segmented pointer array: blocks of 32 pointers, the next block's address stored right after the last slot.
// src: reasoned layout (block walk at +0x100, cursors at +0x28/+0x30)
struct PointerBlock140c38fa0 {
    void* items[32];
    PointerBlock140c38fa0* next;
};

struct SegmentIterator140c38fa0 {
    void** current;
    PointerBlock140c38fa0* block;

    SegmentIterator140c38fa0(void** position, PointerBlock140c38fa0* owner) : current(position), block(owner) {}
    SegmentIterator140c38fa0(const SegmentIterator140c38fa0& other) : current(other.current), block(other.block) {}
};

struct SegmentedPointerArray140c38fa0 {
    void* unk00;
    PointerBlock140c38fa0* readBlock;
    void* unk10;
    PointerBlock140c38fa0* lastBlock;
    void* unk20;
    void** writeCursor;
    void** readCursor;

    inline void** Normalize(void** position) const
    {
        PointerBlock140c38fa0* block = lastBlock;
        if (block && position >= block->items + 32) {
            if (block->next)
                position = (void**)block->next;
        }
        return position;
    }

    inline SegmentIterator140c38fa0 Begin() const
    {
        return readCursor == writeCursor ? SegmentIterator140c38fa0(Normalize(writeCursor), 0)
                                         : SegmentIterator140c38fa0(readBlock ? readCursor : 0, readBlock);
    }
};

// src: reasoned name (true when an element equal to *value is in the array)
bool SegmentedPointerArray_Contains_140c38fa0(SegmentedPointerArray140c38fa0* array, void* const* value)
{
    SegmentIterator140c38fa0 it = array->Begin();
    void** end = array->Normalize(array->writeCursor);
    void** current = it.current;
    PointerBlock140c38fa0* block = it.block;
    while (current != end) {
        if (*current == *value)
            return true;
        ++current;
        if (current >= block->items + 32) {
            block = block->next;
            if (block)
                current = (void**)block;
        }
    }
    return false;
}
}   // namespace f4m_140c38fa0
