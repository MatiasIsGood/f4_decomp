// src/f4staging/f4blk_140590000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <string.h>

// @f4 0x14059a1b0
namespace f4m_14059a1b0 {
uint64_t FUN_140d06e20(uint64_t, uint64_t, uint32_t, uint32_t);
uint64_t FUN_1405977c0(uint64_t, uint64_t, uint64_t);
uint64_t FUN_141b20c40(uint64_t, uint32_t, uint64_t);

extern uint64_t DAT_1458d0780;

uint64_t FUN_14059a1b0(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    uint32_t outputValue1;
    FUN_140d06e20(arg3, arg1 + 0x48, 4, 4);
    outputValue1 = 0xffffffffu;
    FUN_140d06e20(arg3, reinterpret_cast<uintptr_t>(&outputValue1), 4, 4);
    const uint32_t value4 = outputValue1;
    if (value4 == 0xffffffffu) {
        const uint64_t callResult3 = FUN_1405977c0(arg1, arg2, arg3);
        return callResult3;
    }
    const uint64_t value5 = DAT_1458d0780;
    const uint64_t callResult3 = FUN_141b20c40(value5, value4, arg1 + 0x68);
    const uint64_t callResult4 = FUN_1405977c0(arg1, arg2, arg3);
    return callResult4;
}
}   // namespace f4m_14059a1b0

// @f4 0x14059a240
namespace f4m_14059a240 {
// addr: 0x14059a240
// src: reasoned name, PC_PDB_2019 0x14059a240, BGSSceneActionDialogue SaveGame

struct SaveBufferLayout_14059a240
{
    void* pVTable;           // +0x00
    char* pBuffer;           // +0x08
    uint32_t uiCapacity;     // +0x10
    uint32_t uiPosition;     // +0x14
};

class BGSSaveGameBuffer : public SaveBufferLayout_14059a240
{
public:
    template <class T>
    void Put(T aValue, uint32_t auiSize)
    {
        uint32_t uiNewPos = uiPosition + auiSize;
        if (uiNewPos > uiCapacity)
            ExpandBuffer(uiNewPos);
        *reinterpret_cast<T*>(pBuffer + uiPosition) = aValue;
        uiPosition = uiNewPos;
    }

    void SaveData(const void* apData, uint32_t auiSize, uint32_t auiType, uint32_t auiMeta)
    {
        if (auiSize == 4)
            Put(*static_cast<const uint32_t*>(apData), auiSize);
        else
            SaveDataEndian(apData, auiSize, auiType, auiMeta);
    }

    void SaveDataEndian(const void* apData, uint32_t auiSize, uint32_t auiType, uint32_t auiMeta);

protected:
    void ExpandBuffer(uint32_t auiSize);
};

class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
};

struct BSInputEnableLayer_14059a240
{
    uint32_t uiLayerID;
};

struct SceneActionLayout_14059a240
{
};

class BGSSceneAction : public SceneActionLayout_14059a240
{
public:
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);
};

class BGSSceneActionDialogue_14059a240 : public BGSSceneAction
{
public:
    char pad8[0x40];
    float fCurrentLoopTimer;          // +0x48
    char pad4C[0x1C];
    BSInputEnableLayer_14059a240* pInputLayer;  // +0x68

    virtual void FUN_14059a240(BGSSaveFormBuffer* apSaveGameBuffer);
};

// Saves the loop timer and input layer, then the base action state.
void BGSSceneActionDialogue_14059a240::FUN_14059a240(BGSSaveFormBuffer* apSaveGameBuffer)
{
    apSaveGameBuffer->Put(fCurrentLoopTimer, sizeof(float));
    uint32_t uilayerID;
    if (!pInputLayer)
        uilayerID = 0xFFFFFFFF;
    else
        uilayerID = pInputLayer->uiLayerID;
    apSaveGameBuffer->SaveData(&uilayerID, sizeof(uilayerID), 1, 0);
    BGSSceneAction::SaveGame(apSaveGameBuffer);
}
}   // namespace f4m_14059a240

// @f4 0x14059a2f0
namespace f4m_14059a2f0 {
// src: RTTI (BGSSceneActionDialogue : BGSSceneAction). Virtual slot 13: resets the dialogue state (+0x48), drops
// its shared block (+0x68: released by FUN_141b22460, freed to the MemoryManager on the last reference), clears
// flag 0x4000 (+0x10), then runs the BGSSceneAction version (FUN_1405978d0). Real slot name unknown.

extern int DAT_1438cce00;               // MemoryManager singleton init state
extern MemoryManager DAT_1438cc980;     // MemoryManager singleton
void FUN_141b0f450(MemoryManager* singleton, int* state);

struct SharedBlock14059a2f0;
int FUN_141b22460(SharedBlock14059a2f0* block) throw();   // drops a reference, returns the remaining count

inline void FreeBlock14059a2f0(void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    DAT_1438cc980.Deallocate(block, false);
}

// A counted handle to the shared block.
struct SharedRef14059a2f0
{
    void Reset()
    {
        if (SharedBlock14059a2f0* block = ptr) {
            ptr = 0;
            if (FUN_141b22460(block) == 0)
                FreeBlock14059a2f0(block);
        }
    }

    SharedBlock14059a2f0* ptr;
};

// src: RTTI (BGSSceneAction)
class BGSSceneAction
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Reset(void* scene);   // slot 13

    void FUN_1405978d0(void* scene);   // BGSSceneAction::Reset

    char unk08[0x10 - 0x08];
    uint32_t flags;   // 10
};

// src: RTTI (BGSSceneActionDialogue)
class BGSSceneActionDialogue : public BGSSceneAction
{
public:
    virtual void Reset(void* scene);

    char unk18[0x48 - 0x18];
    uint32_t state;                  // 48
    char unk4c[0x68 - 0x4c];
    SharedRef14059a2f0 shared;       // 68
};

void BGSSceneActionDialogue::Reset(void* scene)
{
    state = 0;
    shared.Reset();
    flags &= ~0x4000u;
    FUN_1405978d0(scene);
}
}   // namespace f4m_14059a2f0

// @f4 0x14059a580
namespace f4m_14059a580 {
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
int FUN_14059a580(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}
}   // namespace f4m_14059a580

// @f4 0x14059a5b0
namespace f4m_14059a5b0 {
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
int FUN_14059a5b0(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace f4m_14059a5b0

// @f4 0x14059a5f0
namespace f4m_14059a5f0 {
struct Target;
void FUN_140011500(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_14059a5f0(Target** slot)
{
    FUN_140011500(*slot);
    return 1;
}
}   // namespace f4m_14059a5f0

// @f4 0x14059a620
namespace f4m_14059a620 {
struct Target;
void FUN_1400115b0(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_14059a620(Target** slot)
{
    FUN_1400115b0(*slot);
    return 1;
}
}   // namespace f4m_14059a620

// @f4 0x14059a660
namespace f4m_14059a660 {
class BSFixedString {
public:
    BSFixedString& operator=(const char* string);

    const char* data;
};

int32_t FormatTextBuffer(char* buffer, size_t size, const char* format, ...);

class TESForm {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v0a();
    virtual void v0b();
    virtual void v0c();
    virtual void v0d();
    virtual void v0e();
    virtual void v0f();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v1a();
    virtual void v1b();
    virtual void v1c();
    virtual void v1d();
    virtual void v1e();
    virtual void v1f();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v2a();
    virtual void v2b();
    virtual void v2c();
    virtual void v2d();
    virtual void v2e();
    virtual void v2f();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual const char* GetFormEditorID();

    uint8_t unk08[0xc];
    uint32_t formID;
};

struct TopicInfo {
    uint8_t unk00[0x18];
    uint32_t flags;
};

struct DialogueAction {
    void FUN_14059a660(BSFixedString* text);

    TESForm** speaker;
    TopicInfo* info;
};

// Builds the debug text for a dialogue action.
void DialogueAction::FUN_14059a660(BSFixedString* text) {
    uint32_t index = info->flags & 0x3fffffff;
    TESForm* form = *speaker;
    uint32_t formID = form->formID;
    char buffer[0x100];
    FormatTextBuffer(buffer, sizeof(buffer), "%s (%08X) dialogue action %u", form->GetFormEditorID(), formID, index);
    *text = buffer;
}
}   // namespace f4m_14059a660

// @f4 0x14059a6f0
namespace f4m_14059a6f0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void FUN_140006a20(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_14059a6f0(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006a20(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_14059a6f0

// @f4 0x14059a770
namespace f4m_14059a770 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_14059a770(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14059a770

// @f4 0x14059a800
namespace f4m_14059a800 {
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

bool FUN_14059a800(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1438ccfd0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_1400041b0(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_14059a800

// @f4 0x14059a850
namespace f4m_14059a850 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14059a850(ManagedObject* const& object)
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
}   // namespace f4m_14059a850

// @f4 0x14059a8d0
namespace f4m_14059a8d0 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_14059a8d0(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_14059a8d0

// @f4 0x14059a8f0
namespace f4m_14059a8f0 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_14059a8f0(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_14059a8f0

// @f4 0x14059a960
namespace f4m_14059a960 {
class TESForm;
class FormEntryArray;

struct FormEntry14059a960 {
    TESForm* form;
};

struct FormTypeCollector14059a960 {
    const uint8_t* formType;
    FormEntryArray** output;
};

uint32_t FUN_140011500(FormEntryArray* output, const FormEntry14059a960* entry);

// src: reasoned name from comparing the form type before appending its entry.
int CollectMatchingFormType_14059a960(FormTypeCollector14059a960* collector, const FormEntry14059a960& entry)
{
    const uint8_t wantedType = *collector->formType;
    const uint8_t entryType = reinterpret_cast<const uint8_t*>(entry.form)[0x1a];
    if (entryType == wantedType) {
        FUN_140011500(*collector->output, &entry);
    }
    return 1;
}
}   // namespace f4m_14059a960

// @f4 0x14059a9a0
namespace f4m_14059a9a0 {
void FUN_1400115b0(void* apArg1);

int FUN_14059a9a0(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    FUN_1400115b0(apArg1);
    return 1;
}
}   // namespace f4m_14059a9a0

// @f4 0x14059a9e0
namespace f4m_14059a9e0 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void FUN_1400115b0(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int FUN_14059a9e0(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        FUN_1400115b0(**matcher->target, slot);
    return 1;
}
}   // namespace f4m_14059a9e0

// @f4 0x14059aa10
namespace f4m_14059aa10 {
extern void* DAT_142cb78e8[];

// Reasoned: BSInputEnableManager::DebugNameFunctor<lambda> object: vtable plus the captured name.
struct FUN_14059aa10_Functor
{
    void** vtable;  // 0x00
    void*  capture; // 0x08
};

void FUN_141b22180(void* a, void* b, FUN_14059aa10_Functor* functor);

// Reasoned: forwards with a debug-name functor that captures the third argument.
void FUN_14059aa10(void* a, void* b, void* name)
{
    FUN_14059aa10_Functor functor;
    functor.vtable = DAT_142cb78e8;
    functor.capture = name;
    FUN_141b22180(a, b, &functor);
}
}   // namespace f4m_14059aa10

// @f4 0x14059aa50
namespace f4m_14059aa50 {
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

void FUN_14059aa50(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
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
}   // namespace f4m_14059aa50

// @f4 0x14059ab10
namespace f4m_14059ab10 {
// BSTScatterTable<uint64_t, uint64_t>  // src: modding community
struct ScatterTableEntry {
    uint64_t           key;
    uint64_t           value;
    ScatterTableEntry* next;

    void Set(const uint64_t& newKey, const uint64_t& newValue, ScatterTableEntry* nextEntry) {
        key   = newKey;
        value = newValue;
        next  = nextEntry;
    }
};

struct BSTScatterTable;

extern "C" ScatterTableEntry* FUN_14059b0e0(BSTScatterTable* table, ScatterTableEntry* entries);
extern "C" void               FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);

struct BSTScatterTable {
    uint32_t           flagsOrReserved;
    uint32_t           capacity;
    uint32_t           freeCount;
    uint32_t           lastFreeIndex;
    ScatterTableEntry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertEntry instantiation; exact owner unverified
    bool FUN_14059ab10(
        ScatterTableEntry* entries,
        uint32_t           hash,
        const uint64_t*    key,
        const uint64_t*    value);
};

bool BSTScatterTable::FUN_14059ab10(
    ScatterTableEntry* entries,
    uint32_t           hash,
    const uint64_t*    key,
    const uint64_t*    value) {
    bool result = false;
    if (entries) {
        ScatterTableEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            entry->Set(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterTableEntry* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result     = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterTableEntry* freeEntry = FUN_14059b0e0(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b10830(&existingHash, entry->key, 0);
                    ScatterTableEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        freeEntry->Set(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(
                            freeEntry,
                            sizeof(ScatterTableEntry),
                            entry,
                            sizeof(ScatterTableEntry));
                        home->next = freeEntry;
                        entry->Set(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_14059ab10

// @f4 0x14059ac80
namespace f4m_14059ac80 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void FUN_14059b260(ScatterTable* table);
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t mode);
bool FUN_14059ab10(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void FUN_14059ac80(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_14059ab10(table, table->entries, keyHash, key, value, extra)) {
        FUN_14059b260(table);
    }
}
}   // namespace f4m_14059ac80

// @f4 0x14059ae90
namespace f4m_14059ae90 {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void FUN_14059b180(Entry* entry, void** owner);
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(void* heap, uint32_t* flags);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void FUN_14059ae90(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                FUN_14059b180(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace f4m_14059ae90

// @f4 0x14059afa0
namespace f4m_14059afa0 {
class PinnedArrayAllocator;
void FUN_14059a660(PinnedArrayAllocator* allocator);

class PinnedArrayAllocatorFunctor
{
public:
    void FUN_14059afa0();

private:
    const void* vtable;
    PinnedArrayAllocator* allocator;
};

void PinnedArrayAllocatorFunctor::FUN_14059afa0()
{
    FUN_14059a660(allocator);
}
}   // namespace f4m_14059afa0

// @f4 0x14059afb0
namespace f4m_14059afb0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142cb78e8;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_14059afb0(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142cb78e8;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_14059afb0
