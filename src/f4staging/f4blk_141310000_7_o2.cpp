// src/f4staging/f4blk_141310000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <string.h>
#include <new>

// @f4 0x141317070
namespace f4m_141317070 {
struct Slot {
    void* key;
    void* next;
};

struct SlotTable {
    uint32_t field_0;
    uint32_t count;
    uint8_t field_8[0x18];
    Slot* slots;
};

static bool IsEmptySlot(const Slot* current, const Slot* limit) { return current < limit && current->next == 0; }

struct SlotIterator {
    Slot* current;
    Slot* limit;

    explicit SlotIterator(const SlotTable* table)
    {
        current = 0;
        limit = 0;
        if (table->slots) {
            current = table->slots;
            limit = table->slots + table->count;
            while (IsEmptySlot(current, limit))
                ++current;
        }
    }

    void advance()
    {
        do {
            ++current;
        } while (current < limit && current->next == 0);
    }
};

extern int FUN_141314cf0(void* context, Slot* slot);

// Calls a function on each occupied slot of a table until one returns something other than 1.
void FUN_141317070(SlotTable* table, void** context)
{
    SlotIterator iterator(table);
    Slot* end = 0;
    if (table->slots) {
        end = table->slots + table->count;
    }
    int result = 1;
    for (; iterator.current != end && result == 1; iterator.advance()) {
        result = FUN_141314cf0(*context, iterator.current);
    }
}
}   // namespace f4m_141317070

// @f4 0x141317110
namespace f4m_141317110 {
// src: PC_PDB_2019 0x141317110

extern "C" char DAT_142d8f6c8[];

struct Entry { void* value; void* key; };
struct Table { char pad0[4]; unsigned int count; char pad1[0x18]; Entry* pTable; };
static_assert(sizeof(Table) == 40, "layout");
struct Lam { void* first; void* logger; void* second; };
struct Functor { Lam* p; };
struct Capture { void* first; void* second; Entry* entry; };
struct Msg { void* vtable; Capture* capture; void* text; };

void FUN_14270a120(void* msg);
void FUN_14270a140(void* msg);
void FUN_141b41ca0(void* text);
void FUN_141b41e60(void* text);
void FUN_14270a8f0(void* logger, void* msg, bool sev);

void FUN_141317110(Table* table, Functor const& aFunctor)
{
    Entry* entries = table->pTable;
    Entry* end = 0;
    Entry* it = end;
    Entry* fence = end;
    if (entries)
    {
        it = entries;
        fence = entries + table->count;
        bool stop = false;
        while (!stop) {
            if (it >= fence) stop = true;
            else if (it->key) stop = true;
            else ++it;
        }
    }
    if (table->pTable)
        end = table->pTable + table->count;
    if (it == end)
        return;

    void* vtable = DAT_142d8f6c8;
    for (;;)
    {
        Lam* lam = aFunctor.p;
        if (it->value)
        {
            Capture cap;
            cap.entry = it;
            cap.first = lam->first;
            cap.second = lam->second;
            void* logger = lam->logger;

            Msg msg;
            FUN_14270a120(&msg);
            msg.capture = &cap;
            msg.vtable = vtable;

            FUN_141b41ca0(&msg.text);
            FUN_14270a8f0(logger, &msg, false);
            FUN_141b41e60(&msg.text);
            FUN_14270a140(&msg);
        }
        do { ++it; if (it >= fence) break; if (it->key) break; } while (it < fence);
        if (it == end)
            return;
    }
}
}   // namespace f4m_141317110

// @f4 0x141317230
namespace f4m_141317230 {
struct Slot {
    void* key;
    void* next;
};

struct SlotTable {
    uint32_t field_0;
    uint32_t count;
    uint8_t field_8[0x18];
    Slot* slots;
};

static bool IsEmptySlot(const Slot* current, const Slot* limit) { return current < limit && current->next == 0; }

struct SlotIterator {
    Slot* current;
    Slot* limit;

    explicit SlotIterator(const SlotTable* table)
    {
        current = 0;
        limit = 0;
        if (table->slots) {
            current = table->slots;
            limit = table->slots + table->count;
            while (IsEmptySlot(current, limit))
                ++current;
        }
    }

    void advance()
    {
        do {
            ++current;
        } while (current < limit && current->next == 0);
    }
};

extern int FUN_141315440(void* context, Slot* slot);

// Calls a function on each occupied slot of a table until one returns something other than 1.
void FUN_141317230(SlotTable* table, void** context)
{
    SlotIterator iterator(table);
    Slot* end = 0;
    if (table->slots) {
        end = table->slots + table->count;
    }
    int result = 1;
    for (; iterator.current != end && result == 1; iterator.advance()) {
        result = FUN_141315440(*context, iterator.current);
    }
}
}   // namespace f4m_141317230

// @f4 0x1413172d0
namespace f4m_1413172d0 {
struct ChainNode {
    uint64_t key;
    void* value;
    ChainNode* next;
};

struct ChainTable {
    uint32_t field_00;
    uint32_t bucket_count;
    uint64_t field_08;
    ChainNode* end_marker;
};

void FUN_1413191d0(void* context, void* value);

// Looks up a key in a chained hash table; when the key is found, passes its stored value on.
bool FUN_1413172d0(ChainTable* table, ChainNode* buckets, uint32_t hash, const uint64_t* key, void* context) {
    ChainNode* found = 0;
    if (buckets != 0) {
        ChainNode* node = &buckets[(table->bucket_count - 1) & hash];
        if (node != 0 && node->next != 0) {
            do {
                if (node->key == *key) {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node != 0 && node != table->end_marker);
        }
    }
    bool ok = found != 0;
    if (ok) {
        FUN_1413191d0(context, &found->value);
    }
    return ok;
}
}   // namespace f4m_1413172d0

// @f4 0x141317340
namespace f4m_141317340 {
struct RegistryRecord;
struct RegistryKey;

struct RecordPtr
{
    RegistryRecord* value;
};

void FUN_141319270(RecordPtr* destination, const RecordPtr* source);

struct RegistryEntry
{
    const RegistryKey* key;
    RecordPtr record;
    RegistryEntry* next;
};

struct RegistryTable
{
    uint32_t size;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    RegistryEntry* endOfChain;

    RegistryEntry* Find(RegistryEntry* entries, uint32_t hash, const RegistryKey* const& key) const
    {
        RegistryEntry* found = 0;
        if (entries)
        {
            size_t bucket = static_cast<size_t>(capacity - 1) & static_cast<size_t>(hash);
            RegistryEntry* entry = &entries[bucket];
            if (entry && entry->next)
            {
                const RegistryKey* match = key;
                do
                {
                    if (entry->key == match)
                    {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != endOfChain);
            }
        }
        return found;
    }

    bool FUN_141317340(RegistryEntry* entries, uint32_t hash, const RegistryKey* const& key, RecordPtr* result) const;
};

bool RegistryTable::FUN_141317340(RegistryEntry* entries, uint32_t hash, const RegistryKey* const& key, RecordPtr* result) const
{
    RegistryEntry* entry = Find(entries, hash, key);
    bool found = entry != 0;
    if (found)
        FUN_141319270(result, &entry->record);
    return found;
}
}   // namespace f4m_141317340

// @f4 0x1413173b0
namespace f4m_1413173b0 {
struct Slot {
    void* field_00;
    void* field_08;
    void* field_10;
};

struct Container {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* field_18;
    Slot* data;
};

extern int DAT_1438cce00;
extern char DAT_1438cc980;
void FUN_141318cf0(Slot* slot);
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, int flags);

// Runs a callback over each occupied slot, optionally frees the storage, then syncs the counters.
void FUN_1413173b0(Container* container, void (*callback)(Slot*, void**), bool release)
{
    Slot* slot = container->data;
    if (slot) {
        uint32_t remaining = container->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (slot->field_10) {
                    callback(slot, &slot->field_08);
                    slot->field_10 = 0;
                    FUN_141318cf0(slot);
                }
                ++slot;
            } while (remaining != 0);
        }
        if (release) {
            void* memory = container->data;
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, memory, 0);
            container->count = 0;
            container->data = 0;
        }
    } else {
        container->count = 0;
    }
    container->field_08 = container->count;
    container->field_0c = container->count;
}
}   // namespace f4m_1413173b0

// @f4 0x141317470
namespace f4m_141317470 {
// Generic shapes for a table of named, reference-counted entries.
struct BSFixedString {
    uint64_t handle;
    ~BSFixedString();
};

struct RefTarget {
    uint32_t refCount;
    uint32_t field_04;
    uint64_t field_08;
    uint64_t field_10;
};

struct TableEntry {
    BSFixedString name;
    RefTarget* value;
    uint64_t flag;
};

struct EntryTable {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    uint64_t field_10;
    uint64_t field_18;
    TableEntry* entries;
};

typedef void (*EntryCallback)(TableEntry* entry, RefTarget** value);

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager* manager, uint32_t* guard);
extern void FUN_1412f9a60(void* object, void (*handler)(), bool flag);
extern void FUN_1413033a0();

inline void ReleaseStorage(void* memory)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    DAT_1438cc980.Deallocate(memory, false);
}

void FUN_141317470(EntryTable* table, EntryCallback callback, bool freeStorage)
{
    TableEntry* entries = table->entries;
    if (entries) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entries->flag != 0) {
                    callback(entries, &entries->value);
                    RefTarget* value = entries->value;
                    entries->flag = 0;
                    if (value) {
                        if (_InterlockedDecrement(reinterpret_cast<long*>(&value->refCount)) == 0) {
                            FUN_1412f9a60(&value->field_10, FUN_1413033a0, true);
                            ReleaseStorage(value);
                        }
                    }
                    entries->name.~BSFixedString();
                }
                ++entries;
            } while (remaining != 0);
        }
        if (freeStorage) {
            ReleaseStorage(table->entries);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace f4m_141317470

// @f4 0x1413175a0
namespace f4m_1413175a0 {
extern char DAT_142d8f710;

void FUN_14270a120(void* object);
void FUN_14270a140(void* object);
void FUN_141b41ca0(void* object);
void FUN_141b41e60(void* object);
void FUN_14270a8f0(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void FUN_1413175a0(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    FUN_14270a120(&message);
    message.vtable = &DAT_142d8f710;
    message.lambda = lambda;
    FUN_141b41ca0(&message.cachedMessage);
    FUN_14270a8f0(logger, &message, severity);
    FUN_141b41e60(&message.cachedMessage);
    FUN_14270a140(&message);
}
}   // namespace f4m_1413175a0

// @f4 0x141317620
namespace f4m_141317620 {
extern char DAT_142d8f728;

void FUN_14270a120(void* object);
void FUN_14270a140(void* object);
void FUN_141b41ca0(void* object);
void FUN_141b41e60(void* object);
void FUN_14270a8f0(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void FUN_141317620(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    FUN_14270a120(&message);
    message.vtable = &DAT_142d8f728;
    message.lambda = lambda;
    FUN_141b41ca0(&message.cachedMessage);
    FUN_14270a8f0(logger, &message, severity);
    FUN_141b41e60(&message.cachedMessage);
    FUN_14270a140(&message);
}
}   // namespace f4m_141317620

// @f4 0x1413176a0
namespace f4m_1413176a0 {
extern char DAT_142d8f6c8;

void FUN_14270a120(void* object);
void FUN_14270a140(void* object);
void FUN_141b41ca0(void* object);
void FUN_141b41e60(void* object);
void FUN_14270a8f0(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void FUN_1413176a0(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    FUN_14270a120(&message);
    message.vtable = &DAT_142d8f6c8;
    message.lambda = lambda;
    FUN_141b41ca0(&message.cachedMessage);
    FUN_14270a8f0(logger, &message, severity);
    FUN_141b41e60(&message.cachedMessage);
    FUN_14270a140(&message);
}
}   // namespace f4m_1413176a0

// @f4 0x141317720
namespace f4m_141317720 {
extern char DAT_142d8f6e0;

void FUN_14270a120(void* object);
void FUN_14270a140(void* object);
void FUN_141b41ca0(void* object);
void FUN_141b41e60(void* object);
void FUN_14270a8f0(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void FUN_141317720(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    FUN_14270a120(&message);
    message.vtable = &DAT_142d8f6e0;
    message.lambda = lambda;
    FUN_141b41ca0(&message.cachedMessage);
    FUN_14270a8f0(logger, &message, severity);
    FUN_141b41e60(&message.cachedMessage);
    FUN_14270a140(&message);
}
}   // namespace f4m_141317720

// @f4 0x1413177a0
namespace f4m_1413177a0 {
struct StringHandle {
    void* field_0;
};
struct MessageObject {
    void* vtable;
    char* text;
    StringHandle name;
};
// The receiving object: Report is virtual slot 0x3d.
class Target {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void Slot0C();
    virtual void Slot0D();
    virtual void Slot0E();
    virtual void Slot0F();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void Slot1B();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void Slot1E();
    virtual void Slot1F();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot2A();
    virtual void Slot2B();
    virtual void Slot2C();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void Slot2F();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot3A();
    virtual void Slot3B();
    virtual void Slot3C();
    virtual void Report(MessageObject* message, uint32_t flags);
};

extern char DAT_142d8dce0;
void FUN_14270a120(MessageObject* object);
void FUN_141b41ca0(StringHandle* handle);
void FUN_141b41e60(StringHandle* handle);
void FUN_14270a140(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void FUN_1413177a0(Target* target, char* text, uint32_t flags)
{
    MessageObject message;
    FUN_14270a120(&message);
    message.vtable = &DAT_142d8dce0;
    message.text = text;
    FUN_141b41ca0(&message.name);
    target->Report(&message, flags);
    FUN_141b41e60(&message.name);
    FUN_14270a140(&message);
}
}   // namespace f4m_1413177a0

// @f4 0x141317820
namespace f4m_141317820 {
struct StringHandle {
    void* field_0;
};
struct MessageObject {
    void* vtable;
    char* text;
    StringHandle name;
};
// The receiving object: Report is virtual slot 0x3d.
class Target {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void Slot0C();
    virtual void Slot0D();
    virtual void Slot0E();
    virtual void Slot0F();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void Slot1B();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void Slot1E();
    virtual void Slot1F();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot2A();
    virtual void Slot2B();
    virtual void Slot2C();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void Slot2F();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot3A();
    virtual void Slot3B();
    virtual void Slot3C();
    virtual void Report(MessageObject* message, uint32_t flags);
};

extern char DAT_142d8f6b0;
void FUN_14270a120(MessageObject* object);
void FUN_141b41ca0(StringHandle* handle);
void FUN_141b41e60(StringHandle* handle);
void FUN_14270a140(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void FUN_141317820(Target* target, char* text, uint32_t flags)
{
    MessageObject message;
    FUN_14270a120(&message);
    message.vtable = &DAT_142d8f6b0;
    message.text = text;
    FUN_141b41ca0(&message.name);
    target->Report(&message, flags);
    FUN_141b41e60(&message.name);
    FUN_14270a140(&message);
}
}   // namespace f4m_141317820

// @f4 0x1413178a0
namespace f4m_1413178a0 {
struct StringHandle {
    void* field_0;
};
struct MessageObject {
    void* vtable;
    char* text;
    StringHandle name;
};
// The receiving object: Report is virtual slot 0x3d.
class Target {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void Slot0C();
    virtual void Slot0D();
    virtual void Slot0E();
    virtual void Slot0F();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void Slot1B();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void Slot1E();
    virtual void Slot1F();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot2A();
    virtual void Slot2B();
    virtual void Slot2C();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void Slot2F();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot3A();
    virtual void Slot3B();
    virtual void Slot3C();
    virtual void Report(MessageObject* message, uint32_t flags);
};

extern char DAT_142d8f6f8;
void FUN_14270a120(MessageObject* object);
void FUN_141b41ca0(StringHandle* handle);
void FUN_141b41e60(StringHandle* handle);
void FUN_14270a140(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void FUN_1413178a0(Target* target, char* text, uint32_t flags)
{
    MessageObject message;
    FUN_14270a120(&message);
    message.vtable = &DAT_142d8f6f8;
    message.text = text;
    FUN_141b41ca0(&message.name);
    target->Report(&message, flags);
    FUN_141b41e60(&message.name);
    FUN_14270a140(&message);
}
}   // namespace f4m_1413178a0

// @f4 0x141317ad0
namespace f4m_141317ad0 {
struct KeyObj_141317ad0 { uint64_t unk00; };
extern "C" void FUN_1426ed160(KeyObj_141317ad0* obj);

struct KeyPtr_141317ad0 {
    KeyObj_141317ad0* ptr;
    __forceinline KeyPtr_141317ad0(const KeyPtr_141317ad0& other) : ptr(other.ptr) {
        if (other.ptr) {
            FUN_1426ed160(other.ptr);
        }
    }
};

struct RefObj_141317ad0 { volatile long refCount; };

struct SmartPtr_141317ad0 {
    RefObj_141317ad0* ptr;
    __forceinline SmartPtr_141317ad0(const SmartPtr_141317ad0& other) : ptr(other.ptr) {
        if (other.ptr) {
            _InterlockedIncrement(&other.ptr->refCount);
        }
    }
};

extern "C" void FUN_1413191d0(SmartPtr_141317ad0* dst, const SmartPtr_141317ad0* src);

struct ScatterEntry_141317ad0;
extern "C" void FUN_141319c80(ScatterEntry_141317ad0* dst, ScatterEntry_141317ad0* next, const KeyPtr_141317ad0* key, const SmartPtr_141317ad0* value);

struct ScatterEntry_141317ad0 {
    KeyPtr_141317ad0 key;
    SmartPtr_141317ad0 value;
    ScatterEntry_141317ad0* next;

    __forceinline ScatterEntry_141317ad0(ScatterEntry_141317ad0* nextEntry, const KeyPtr_141317ad0& newKey, const SmartPtr_141317ad0& newValue)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable_141317ad0;
extern ScatterEntry_141317ad0* FUN_14131a5e0(ScatterTable_141317ad0* table, ScatterEntry_141317ad0* entries);
extern void FUN_141b10830(uint32_t* outHash, KeyObj_141317ad0* key, uint32_t seed);

struct ScatterTable_141317ad0 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_141317ad0* sentinel;
    bool SetAt(ScatterEntry_141317ad0* entries, uint32_t hash, const KeyPtr_141317ad0* key, const SmartPtr_141317ad0* value);
};

// src: PC_PDB_2019 0x141317ad0
bool ScatterTable_141317ad0::SetAt(ScatterEntry_141317ad0* entries, uint32_t hash, const KeyPtr_141317ad0* key, const SmartPtr_141317ad0* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_141317ad0* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_141317ad0(sentinel, *key, *value);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_141317ad0* cur = entry;
            do {
                if (cur->key.ptr == key->ptr) {
                    FUN_1413191d0(&cur->value, value);
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_141317ad0* freeEntry = FUN_14131a5e0(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b10830(&existingHash, entry->key.ptr, 0);
                    ScatterEntry_141317ad0* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        FUN_141319c80(freeEntry, entry->next, key, value);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_141317ad0), entry, sizeof(ScatterEntry_141317ad0));
                        home->next = freeEntry;
                        FUN_141319c80(entry, sentinel, key, value);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_141317ad0

// @f4 0x141317c50
namespace f4m_141317c50 {
struct FixedStr_141317c50 {
    void* pData;
};

struct RefObj_141317c50 {
    volatile long refCount;
};

struct SmartPtr_141317c50 {
    RefObj_141317c50* ptr;
    __forceinline SmartPtr_141317c50(const SmartPtr_141317c50& other) : ptr(other.ptr) {
        if (other.ptr) {
            _InterlockedIncrement(&other.ptr->refCount);
        }
    }
};

extern "C" {
void FUN_141b41d70(FixedStr_141317c50* dst, const FixedStr_141317c50* src);
void FUN_141319270(SmartPtr_141317c50* dst, const SmartPtr_141317c50* src);
}

struct ScatterEntry_141317c50;
extern "C" void FUN_141319ce0(ScatterEntry_141317c50* dst, ScatterEntry_141317c50* next, const FixedStr_141317c50* key, const SmartPtr_141317c50* value);

struct ScatterEntry_141317c50 {
    FixedStr_141317c50 key;
    SmartPtr_141317c50 value;
    ScatterEntry_141317c50* next;

    __forceinline ScatterEntry_141317c50(ScatterEntry_141317c50* nextEntry, const FixedStr_141317c50& newKey, const SmartPtr_141317c50& newValue)
        : value(newValue) {
        FUN_141b41d70(&key, &newKey);
        next = nextEntry;
    }
};

struct FixedStrWrap_141317c50 {
    void* pData;
    __forceinline FixedStrWrap_141317c50(const FixedStrWrap_141317c50& o) {
        FUN_141b41d70((FixedStr_141317c50*)this, (const FixedStr_141317c50*)&o);
    }
};

struct ScatterEntryB_141317c50 {
    FixedStrWrap_141317c50 key;
    SmartPtr_141317c50 value;
    ScatterEntryB_141317c50* next;

    __forceinline ScatterEntryB_141317c50(ScatterEntryB_141317c50* nextEntry, const FixedStrWrap_141317c50& newKey, const SmartPtr_141317c50& newValue)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable_141317c50;
extern ScatterEntryB_141317c50* FUN_14131a640(ScatterTable_141317c50* table, ScatterEntryB_141317c50* entries);
extern void FUN_141b10830(uint32_t* outHash, void* key, uint32_t seed);

struct ScatterTable_141317c50 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntryB_141317c50* sentinel;
    bool SetAt(ScatterEntryB_141317c50* entries, uint32_t hash, const FixedStrWrap_141317c50* key, const SmartPtr_141317c50* value);
};

// src: PC_PDB_2019 0x141317c50
bool ScatterTable_141317c50::SetAt(ScatterEntryB_141317c50* entries, uint32_t hash, const FixedStrWrap_141317c50* key, const SmartPtr_141317c50* value) {
    bool result = false;
    if (entries) {
        ScatterEntryB_141317c50* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntryB_141317c50(sentinel, *key, *value);
            --freeCount;
            result = true;
        } else {
            ScatterEntryB_141317c50* cur = entry;
            do {
                if (cur->key.pData == key->pData) {
                    FUN_141319270(&cur->value, value);
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntryB_141317c50* freeEntry = FUN_14131a640(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b10830(&existingHash, entry->key.pData, 0);
                    ScatterEntryB_141317c50* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        FUN_141319ce0((ScatterEntry_141317c50*)freeEntry, (ScatterEntry_141317c50*)entry->next, (const FixedStr_141317c50*)key, value);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntryB_141317c50), entry, sizeof(ScatterEntryB_141317c50));
                        home->next = freeEntry;
                        FUN_141319ce0((ScatterEntry_141317c50*)entry, (ScatterEntry_141317c50*)sentinel, (const FixedStr_141317c50*)key, value);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_141317c50

// @f4 0x141317dd0
namespace f4m_141317dd0 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void FUN_14131a980(ScatterTable* table);
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t mode);
bool FUN_141317ad0(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void FUN_141317dd0(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_141317ad0(table, table->entries, keyHash, key, value, extra)) {
        FUN_14131a980(table);
    }
}
}   // namespace f4m_141317dd0

// @f4 0x141317e60
namespace f4m_141317e60 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void FUN_14131aa90(ScatterTable* table);
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t mode);
bool FUN_141317c50(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void FUN_141317e60(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_141317c50(table, table->entries, keyHash, key, value, extra)) {
        FUN_14131aa90(table);
    }
}
}   // namespace f4m_141317e60
