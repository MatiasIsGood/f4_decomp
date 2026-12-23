// src/f4staging/f4blk_1405d0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "BSTArray.h"

// @f4 0x1405dd0a0
namespace f4m_1405dd0a0 {
struct BSReadWriteLock_1405dd0a0
{
    void FUN_141b10930() throw();   // LockForRead
    void FUN_141b10bf0() throw();   // UnlockRead
};

void FUN_141b107a0(uint32_t& result, uint32_t data, uint32_t start) throw();   // BSCRC32::GenerateCRC

struct BSReadLocker_1405dd0a0
{
    explicit BSReadLocker_1405dd0a0(BSReadWriteLock_1405dd0a0* l) throw() : lock(l) { lock->FUN_141b10930(); }
    ~BSReadLocker_1405dd0a0() throw() { if (lock) lock->FUN_141b10bf0(); }
    BSReadWriteLock_1405dd0a0* lock;
};

class BGSLocation_1405dd0a0;

struct LocPair_1405dd0a0 { uint32_t key; BGSLocation_1405dd0a0* value; };
struct LocEntry_1405dd0a0 : LocPair_1405dd0a0 { LocEntry_1405dd0a0* next; };
struct LocMap_1405dd0a0
{
    char pad[0xc];
    uint32_t capacity;
    char pad98[8];
    LocEntry_1405dd0a0* sentinel;
    char pada8[8];
    LocEntry_1405dd0a0* entries;
    __forceinline LocEntry_1405dd0a0* FindEntry(uint32_t key) const
    {
        uint32_t hash;
        FUN_141b107a0(hash, key, 0);
        if (!entries) return 0;
        LocEntry_1405dd0a0* entry = &entries[hash & (capacity - 1)];
        if (!entry || !entry->next) return 0;
        do
        {
            if (entry->key == key) return entry;
            entry = entry->next;
        } while (entry && entry != sentinel);
        return 0;
    }
    __forceinline LocPair_1405dd0a0* Find(uint32_t key) const
    {
        LocEntry_1405dd0a0* e = FindEntry(key);
        return e ? static_cast<LocPair_1405dd0a0*>(e) : 0;
    }
};


class TESQuest_1405dd0a0
{
public:
    char pad0[0x88];
    LocMap_1405dd0a0 map;
    char padb8[0xd0 - 0xb8];
    BSReadWriteLock_1405dd0a0 AliasAccessLock;

    BGSLocation_1405dd0a0* FUN_1405dd0a0(unsigned int aiAliasID) const;   // GetAliasedLoc
};

// addr: 0x1405dd0a0
// src: reasoned from PC_PDB_2019 0x1405dd0a0 (TESQuest::GetAliasedLoc)
BGSLocation_1405dd0a0* TESQuest_1405dd0a0::FUN_1405dd0a0(unsigned int aiAliasID) const
{
    BSReadLocker_1405dd0a0 guard(const_cast<BSReadWriteLock_1405dd0a0*>(&AliasAccessLock));
    BGSLocation_1405dd0a0* result = 0;
    LocPair_1405dd0a0* found = map.Find(aiAliasID);
    if (found)
        result = found->value;
    return result;
}
}   // namespace f4m_1405dd0a0

// @f4 0x1405dd160
namespace f4m_1405dd160 {
extern "C" void* FUN_140152c90(uint32_t id);
extern "C" void FUN_140411410(void* self, void* out);
extern "C" void FUN_1405e8fc0(void* self, void* args);

struct Cls_1405dd160 {
    uint8_t unk00[0x1a];
    uint8_t unk1a;
};

extern "C" uint32_t FUN_1405dd160(Cls_1405dd160* self, uint32_t id)
{
    uint32_t result = 0xFFFFFFFFU;
    void* obj = FUN_140152c90(id);
    if (obj != nullptr) {
        uint8_t b = *reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(obj) + 0x1a);
        b -= 0x40;
        if (b <= 1) {
            uint64_t local58;
            FUN_140411410(obj, &local58);
            void* args[2];
            args[0] = &result;
            args[1] = &local58;
            FUN_1405e8fc0(self, args);
        }
    }
    return result;
}
}   // namespace f4m_1405dd160

// @f4 0x1405dd1d0
namespace f4m_1405dd1d0 {
class TESObjectREFR;

extern __declspec(thread) int32_t DAT_146a8c9c0;
extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
extern TESObjectREFR* DAT_1459dafa0;
extern uint32_t DAT_1459dafe4;

void FUN_141b0f450(void* manager, uint32_t* initFence);
void* FUN_141b0efd0(void* manager, uint64_t size, uint32_t alignment, bool aligned);
TESObjectREFR* FUN_140d6e9a0(void* memory, bool flag);
void FUN_140153f00(TESObjectREFR* form);
uint32_t* FUN_140411410(TESObjectREFR* ref, uint32_t* outHandle);

struct MemoryContextScope
{
    int32_t previous;

    void Enter(int32_t contextId)
    {
        previous = DAT_146a8c9c0;
        DAT_146a8c9c0 = contextId;
    }

    void Leave()
    {
        DAT_146a8c9c0 = previous;
    }
};

inline void* AllocateAlignedMemory(uint64_t size, uint32_t alignment)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return FUN_141b0efd0(&DAT_1438cc980, size, alignment, true);
}

class TESQuest
{
public:
    static TESObjectREFR* GetAliasTestCharacter();
};

// src: PC_PDB_2019 0x1405dd1d0
TESObjectREFR* TESQuest::GetAliasTestCharacter()
{
    MemoryContextScope context;
    context.Enter(0x57);

    if (!DAT_1459dafa0)
    {
        void* memory = AllocateAlignedMemory(0x490, 0x10);
        TESObjectREFR* actor = memory ? FUN_140d6e9a0(memory, false) : 0;
        DAT_1459dafa0 = actor;
        FUN_140153f00(actor);

        uint32_t handleStorage;
        DAT_1459dafe4 = *FUN_140411410(DAT_1459dafa0, &handleStorage);
    }

    TESObjectREFR* result = DAT_1459dafa0;
    context.Leave();
    return result;
}
}   // namespace f4m_1405dd1d0

// @f4 0x1405dd3b0
namespace f4m_1405dd3b0 {
extern "C" uint32_t DAT_1459dafe4;
extern "C" uint32_t DAT_1438cce04;
extern "C" void FUN_1405dd1d0();

extern "C" uint32_t* FUN_1405dd3b0(uint32_t* self)
{
    uint32_t value = DAT_1459dafe4;
    if (value == DAT_1438cce04) {
        FUN_1405dd1d0();
        value = DAT_1459dafe4;
    }
    *self = value;
    return self;
}
}   // namespace f4m_1405dd3b0

// @f4 0x1405dd3f0
namespace f4m_1405dd3f0 {
struct ObjectHandle
{
    uint32_t value;
};

struct ReferenceCountedHandle
{
    virtual void Destroy();
    virtual void DeleteThis();

    long references;
};

struct ObjectReference
{
    void* dispatch;
    void* sourceFiles;
    uint32_t flags;
    uint32_t formID;
    uint16_t fileIndex;
    uint8_t formType;
    ReferenceCountedHandle handle;
};

struct ReferenceTracker;

extern ReferenceTracker* DAT_1459dafa0;
extern ObjectHandle DAT_1459dafe4;
extern ObjectHandle DAT_1438cce04;
extern ObjectReference* DAT_1459dafe8;

void FUN_1405f3550(ObjectHandle* handle);
ObjectHandle* FUN_140411410(ObjectReference* reference, ObjectHandle* result);
void FUN_140127fd0(ObjectHandle* handle);

void FUN_1405dd3f0()
{
    if (DAT_1459dafa0)
    {
        DAT_1459dafa0 = 0;
        FUN_1405f3550(&DAT_1459dafe4);
        DAT_1459dafe4 = DAT_1438cce04;
    }

    if (DAT_1459dafe8)
    {
        {
            ObjectHandle handle;
            FUN_140127fd0(FUN_140411410(DAT_1459dafe8, &handle));
        }
        ObjectReference* reference = DAT_1459dafe8;
        if (reference)
        {
            ReferenceCountedHandle* counted = &reference->handle;
            DAT_1459dafe8 = 0;
            if (!(_InterlockedDecrement(&counted->references) & 0x3ff))
                return counted->DeleteThis();
        }
    }
}
}   // namespace f4m_1405dd3f0

// @f4 0x1405dd490
namespace f4m_1405dd490 {
// A growable array: its data, capacity and size.
struct ResetPairArray {
    void* data;         // 00
    uint64_t capacity;  // 08
    uint32_t size;      // 10
};

// One of the two global states reset here (packed: the 16-bit field at +0xD1 is unaligned).
#pragma pack(push, 1)
struct ResetPairState {
    char base[0x70];        // 00 (reset by FUN_14072a8d0)
    void* unk70;            // 70
    void* unk78;            // 78
    void* unk80;            // 80
    void* unk88;            // 88
    bool unk90;             // 90
    char unk91[0x07];       // 91
    ResetPairArray first;   // 98
    ResetPairArray second;  // B0
    void* unkC8;            // C8
    bool unkD0;             // D0
    uint16_t unkD1;         // D1
    bool unkD3;             // D3
};
#pragma pack(pop)

extern ResetPairState DAT_143715ae8;  // the first state
extern ResetPairState DAT_143715bc8;  // the second state

void FUN_14072a8d0(ResetPairState* state);   // resets the base part
void FUN_141b111f0(ResetPairArray* array);   // frees an array's storage

// Clears a state: its base, its fields, and both arrays (freed when they hold storage).
__forceinline void ResetPairClear(ResetPairState* state)
{
    FUN_14072a8d0(state);
    state->unk78 = NULL;
    state->unk70 = NULL;
    state->unk88 = NULL;
    state->unk80 = NULL;
    state->unk90 = false;
    state->unkD1 = 0;
    state->unkD0 = false;
    state->unkD3 = false;
    if (state->first.data) {
        FUN_141b111f0(&state->first);
        state->first.size = 0;
    }
    if (state->second.data) {
        FUN_141b111f0(&state->second);
        state->second.size = 0;
    }
    state->unkC8 = NULL;
}

// src: reasoned name (resets two global states; the real name is not known yet).
void FUN_1405dd490()
{
    ResetPairClear(&DAT_143715ae8);
    ResetPairClear(&DAT_143715bc8);
}
}   // namespace f4m_1405dd490

// @f4 0x1405dd5a0
namespace f4m_1405dd5a0 {
struct FUN_1405dd5a0_Struct {
    uint64_t unk00[7];
    void** unk38;
    uint64_t unk40;
    uint32_t unk48;
};

extern "C" void* FUN_1405dd5a0(FUN_1405dd5a0_Struct* self, uint32_t id)
{
    void* result = nullptr;
    uint32_t count = self->unk48;
    uint32_t i = 0;
    if (count != 0) {
        uint64_t offset = 0;
        do {
            if (result != nullptr)
                break;
            void* entry = *(void**)((uint8_t*)self->unk38 + offset);
            if (entry != nullptr && *(uint32_t*)entry == id)
                result = entry;
            ++i;
            offset += 8;
        } while (i < count);
    }
    return result;
}
}   // namespace f4m_1405dd5a0

// @f4 0x1405dd5f0
namespace f4m_1405dd5f0 {
struct IdentifiedEntry
{
    uint32_t id;
};

struct EntryTable
{
    void* vtable;
    void* unknown08;
    void* unknown10;
    void* unknown18;
    void* unknown20;
    void* unknown28;
    void* unknown30;
    IdentifiedEntry** entries;
    uint32_t unknown40;
    uint32_t unknown44;
    uint32_t count;
};

// Returns the first entry in the table whose id equals the given one, or null.
IdentifiedEntry* FUN_1405dd5f0(EntryTable* table, uint32_t id)
{
    IdentifiedEntry* found = 0;
    for (uint32_t index = 0; index < table->count; ++index)
    {
        if (found)
        {
            break;
        }
        IdentifiedEntry* entry = table->entries[index];
        if (entry && entry->id == id)
        {
            found = entry;
        }
    }
    return found;
}
}   // namespace f4m_1405dd5f0

// @f4 0x1405dd640
namespace f4m_1405dd640 {
// addr: 0x1405dd640
// src: reasoned name, quest journal entry check

struct ObjectArray;
bool ObjectArray_AnyFlagged(ObjectArray* a);

struct Q1405dd640;
struct Iter1405dd640
{
    ObjectArray** p;
    Iter1405dd640(ObjectArray** q) : p(q) {}
    Iter1405dd640(Q1405dd640* q);
    ~Iter1405dd640() {}
    bool operator!=(const Iter1405dd640& o) const { return p != o.p; }
};

struct Q1405dd640
{
    char pad[0x100];
    ObjectArray** data;   // +0x100
    char pad2[8];
    uint32_t count;       // +0x110
};

inline Iter1405dd640::Iter1405dd640(Q1405dd640* q) : p(q->count == 0 ? 0 : q->data + q->count) {}

bool FUN_1405dd640(Q1405dd640* self)
{
    bool found = false;
    for (Iter1405dd640 it(self->count == 0 ? 0 : self->data);
         it != Iter1405dd640(self) && !found;
         ++it.p)
    {
        ObjectArray* o = *it.p;
        if (o && ObjectArray_AnyFlagged(o))
            found = true;
        else
            found = false;
    }
    return found;
}
}   // namespace f4m_1405dd640

// @f4 0x1405dd6f0
namespace f4m_1405dd6f0 {
struct Record_1405753c0
{
    uint32_t id;
};

void SetRecordValueAndFlags(Record_1405753c0* record, uint16_t value, uint8_t flags);

struct Owner_1405dd6f0
{
    char pad00[0x38];
    Record_1405753c0** records;     // 0x38
    char pad40[8];
    uint32_t count;                 // 0x48
    char pad4c[4];
    uint32_t key;                   // 0x50

    void FUN_1405dd6f0(uint16_t value, uint8_t flags);
};

void Owner_1405dd6f0::FUN_1405dd6f0(uint16_t value, uint8_t flags)
{
    uint32_t id = key;
    Record_1405753c0* found = 0;
    for (uint32_t i = 0; i < count && !found; ++i)
    {
        Record_1405753c0* record = records[i];
        if (record && record->id == id)
            found = record;
    }
    if (found)
        SetRecordValueAndFlags(found, value, flags);
}
}   // namespace f4m_1405dd6f0

// @f4 0x1405dd770
namespace f4m_1405dd770 {
// addr: 0x1405dd770
// src: reasoned journal text lookup (PC_PDB_2019 0x1405dd770)
extern "C" void FUN_1405753d0(const void* text, const void* quest, void* out);
struct Quest_1405dd770 { char pad[0x38]; void** perks; char padx[8]; int perkCount; int pad3; int field50; };
void FUN_1405dd770(const Quest_1405dd770* self, void* out) {
    int key = self->field50;
    void* found = 0;
    for (unsigned i = 0; i < (unsigned)self->perkCount; ++i) {
        if (found) break;
        int* p = (int*)self->perks[i];
        if (p && *p == key) found = p;
    }
    if (found) FUN_1405753d0(found, self, out);
}
}   // namespace f4m_1405dd770

// @f4 0x1405dd7e0
namespace f4m_1405dd7e0 {
extern uint64_t FUN_1405753d0(uint64_t, uint64_t, uint64_t);

void FUN_1405dd7e0(int64_t argument1,uint64_t argument2,int argument3)
{
  int *value1;
  int *value2;
  uint32_t value3;
  int64_t value4;

  value2 = (int *)0x0;
  value3 = 0;
  if (*(uint32_t *)(argument1 + 0x48) != 0) {
    value4 = 0;
    do {
      if (value2 != (int *)0x0) goto finish;
      value1 = *(int **)(value4 + *(int64_t *)(argument1 + 0x38));
      if ((value1 != (int *)0x0) && (*value1 == argument3)) {
        value2 = value1;
      }
      value3 = value3 + 1;
      value4 = value4 + 8;
    } while (value3 < *(uint32_t *)(argument1 + 0x48));
    if (value2 != (int *)0x0) {
finish:
      FUN_1405753d0((uint64_t)(value2), (uint64_t)(argument1), (uint64_t)(argument2));
    }
  }
  return;
}
}   // namespace f4m_1405dd7e0

// @f4 0x1405dd850
namespace f4m_1405dd850 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// A text buffer: its characters, length and capacity.
struct DD850Text {
    char* data;          // 00
    uint16_t length;     // 08
    uint16_t capacity;   // 0A

    // Empties the text, keeping a one-character buffer when one can be had, and frees the old buffer if it moved.
    __forceinline void Clear()
    {
        char* old = data;
        size_t wanted = 1;
        if (wanted > capacity) {
            const size_t got = FUN_140043110(this, wanted, this);
            capacity = static_cast<uint16_t>(got <= 0xFFFF ? got : 0xFFFF);
            if (capacity < wanted) {
                wanted = capacity;
            }
        }
        if (data) {
            if (wanted) {
                data[0] = '\0';
                length = 0;
            } else {
                data = NULL;
                *reinterpret_cast<uint32_t*>(&length) = 0;
            }
            if (old != data && old) {
                if (DAT_1438cce00 != 2) {
                    FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                }
                DAT_1438cc980.Deallocate(old, false);
            }
        }
    }

    static size_t FUN_140043110(DD850Text* text, size_t capacity, DD850Text* source);  // grows the buffer
};

struct DD850Entry {
    char unk00[0x16];   // 00
    bool hasText;       // 16
};

class DD850Owner;

void* FUN_1405d7f80(DD850Owner* owner, uint16_t index);               // the owner's item at an index
DD850Entry* FUN_1405f8f10(void* item, uint8_t index);                 // the item's entry
const char* FUN_1405f93b0(DD850Entry* entry, DD850Owner* owner);      // the entry's text
void FUN_140044040(DD850Text* text, const char* source, uint32_t length);  // sets the text

// src: reasoned name (reads an entry's text; the real name is not known yet).
// Empties the text, then copies in the text of the owner's item entry when it has one.
void FUN_1405dd850(DD850Owner* owner, DD850Text* text, uint16_t itemIndex, uint8_t entryIndex)
{
    text->Clear();
    void* item = FUN_1405d7f80(owner, itemIndex);
    if (item) {
        DD850Entry* entry = FUN_1405f8f10(item, entryIndex);
        if (entry && entry->hasText) {
            FUN_140044040(text, FUN_1405f93b0(entry, owner), 0);
        }
    }
}
}   // namespace f4m_1405dd850

// @f4 0x1405dd970
namespace f4m_1405dd970 {
struct HandleRefCount
{
    virtual ~HandleRefCount();
    virtual void DeleteThis();
    volatile long count;
};

struct ObjectReference
{
    uint8_t formState[0x20];
    HandleRefCount handle;
    uint16_t formFlags;
    uint16_t type;
    uint8_t referenceState[0x14];
    const void* owner;
};

struct ReferencePointer
{
    ObjectReference* object;

    void Release()
    {
        if (object)
        {
            HandleRefCount& handle = object->handle;
            if (!(_InterlockedDecrement(&handle.count) & 0x3ff))
                handle.DeleteThis();
        }
    }
};

struct RequestData;
struct MatchContext
{
    RequestData* request;
    uint32_t targetHandle;
    uint32_t sourceHandle;
    uint8_t mode;
    void* options;
    uint64_t operation;
    bool processed;
    uint32_t requestFlags;
    uint32_t type;
    uint32_t flags;
    void* extraContext;
    const void* owner;
    bool result;

    uint32_t FUN_1405dd970(ObjectReference* object);
};

void FUN_14000ab60(const uint32_t& handle, ObjectReference*& reference);
bool FUN_14061a940(ObjectReference* object, RequestData* request, bool* processed,
                  ObjectReference* target, ObjectReference* source, uint8_t mode, void* options);

uint32_t MatchContext::FUN_1405dd970(ObjectReference* object)
{
    if (object && object->type == type && owner == object->owner)
    {
        ReferencePointer source = {nullptr};
        FUN_14000ab60(sourceHandle, source.object);
        ReferencePointer target = {nullptr};
        FUN_14000ab60(targetHandle, target.object);

        ReferencePointer sourceCopy = source;
        ReferencePointer targetCopy = target;
        result = FUN_14061a940(object, request, &processed, targetCopy.object, sourceCopy.object, mode, options);
        if (targetCopy.object)
        {
            targetCopy.Release();
            sourceCopy = source;
        }
        sourceCopy.Release();
    }
    return !result;
}
}   // namespace f4m_1405dd970

// @f4 0x1405dda80
namespace f4m_1405dda80 {
class BGSKeyword;
class BGSDialogueBranch;
class TESTopic;
class TESTopicInfo;
template <class T, class Allocator>
class BSTArray;

enum DIALOGUE_TYPE {
    kDialogueKeywordOverride = 7,
    kDialogueNone = 8
};

enum DIALOGUE_SUBTYPE {
    kDialogueSubtypeFirstKeyword = 0x58,
    kDialogueSubtypeSecondKeyword = 0x68,
    kDialogueSubtypeNone = 0x7D
};

extern unsigned int DAT_1438cce04;
extern BGSKeyword* DAT_1459db010;
extern BGSKeyword* DAT_1459db048;

template <unsigned int IndexBits, unsigned int AgeShift>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : value(DAT_1438cce04) {}

private:
    unsigned int value;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle {
    Handle handle;
};

class TESObjectREFR {
public:
    BSPointerHandle<TESObjectREFR> GetHandle();
};

class TESQuest {
public:
    class GetAllMatchingInfosFunctor {
    public:
        GetAllMatchingInfosFunctor()
            : topic(nullptr), selectedTopic(nullptr), matchedTopic(false), type(kDialogueNone),
              subtype(kDialogueSubtypeNone), keyword(nullptr), found(false) {}

        BSTArray<TESTopicInfo*, BSTArrayHeapAllocator>* infos;
        BSPointerHandle<TESObjectREFR> speaker;
        BSPointerHandle<TESObjectREFR> listener;
        bool checkConditions;
        TESTopic* topic;
        TESTopic* selectedTopic;
        bool matchedTopic;
        DIALOGUE_TYPE type;
        DIALOGUE_SUBTYPE subtype;
        BGSDialogueBranch* branch;
        BGSKeyword* keyword;
        bool found;
    };

    bool GetAllMatchingInfos(GetAllMatchingInfosFunctor& arFunctor);
    bool GetAllMatchingInfos(DIALOGUE_TYPE aeType, DIALOGUE_SUBTYPE aeSubtype, TESObjectREFR* apSpeaker,
                             TESObjectREFR* apListener, BSTArray<TESTopicInfo*, BSTArrayHeapAllocator>* apInfos,
                             bool abCheckConditions, TESTopic* apTopic, BGSDialogueBranch* apBranch, BGSKeyword* apKeyword);
};

// src: PC_PDB_2019 0x1405dda80
bool TESQuest::GetAllMatchingInfos(DIALOGUE_TYPE aeType, DIALOGUE_SUBTYPE aeSubtype, TESObjectREFR* apSpeaker,
                                  TESObjectREFR* apListener, BSTArray<TESTopicInfo*, BSTArrayHeapAllocator>* apInfos,
                                  bool abCheckConditions, TESTopic* apTopic, BGSDialogueBranch* apBranch,
                                  BGSKeyword* apKeyword) {
    GetAllMatchingInfosFunctor filter;
    filter.infos = apInfos;
    filter.branch = apBranch;
    filter.checkConditions = abCheckConditions;
    filter.speaker = apSpeaker->GetHandle();
    filter.listener = apListener->GetHandle();
    filter.topic = apTopic;
    const BGSKeyword* firstKeyword = DAT_1459db010;
    const BGSKeyword* secondKeyword = DAT_1459db048;
    if (firstKeyword && apKeyword == firstKeyword) {
        filter.subtype = kDialogueSubtypeFirstKeyword;
        filter.type = kDialogueKeywordOverride;
        filter.keyword = nullptr;
    } else if (secondKeyword && apKeyword == secondKeyword) {
        filter.subtype = kDialogueSubtypeSecondKeyword;
        filter.type = kDialogueKeywordOverride;
        filter.keyword = nullptr;
    } else {
        filter.subtype = aeSubtype;
        filter.type = aeType;
        filter.keyword = apKeyword;
    }
    return GetAllMatchingInfos(filter);
}
}   // namespace f4m_1405dda80

// @f4 0x1405ddba0
namespace f4m_1405ddba0 {
// src: PC_PDB_2019 0x1405ddba0

namespace BSContainer
{
    enum ForEachResult { kStop = 0, kContinue = 1 };
}

namespace BSCRC32
{
    void GenerateCRC(unsigned int& arCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

enum DIALOGUE_TYPE { };
enum DIALOGUE_SUBTYPE { };

class TESTopic
{
public:
    char pad00[0x32];
    unsigned short usSubtype;   // +0x32
    char pad34[0x3];
    unsigned char ucPriority;   // +0x37
};

class TESTopicInfo;
class BGSDialogueBranch;
class BGSKeyword;

template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* apCurrent) : pCurrent(apCurrent) {}
    bool operator!=(const BSTArrayIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    BSTArrayIterator& operator++() { ++pCurrent; return *this; }
    T& operator*() const { return *pCurrent; }
    T* pCurrent;
};

template <class T, class A>
class BSTArray : public A, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;
    iterator begin() const { return iterator(!size ? 0 : static_cast<T*>(A::data)); }
    iterator end() const { return iterator(!size ? 0 : static_cast<T*>(A::data) + size); }
    template <class F>
    BSContainer::ForEachResult ForEach(F& arFunctor);
};

struct BSTScatterTableDefaultKVStorage {};
template <class K> struct BSTScatterTableDefaultHashPolicy {};
template <class K, class V, class S>
struct BSTScatterTableEntry
{
    K key;
    V value;
    BSTScatterTableEntry* pNext;
};
template <class E> struct BSTScatterTableHeapAllocator {};
template <class K, class V, class S, class H, class A, unsigned int N>
struct BSTScatterTableTraits {};

class TESQuest;

typedef BSTArray<TESTopic*, BSTArrayHeapAllocator> TopicArray;
typedef BSTScatterTableEntry<BGSDialogueBranch*, TopicArray*, BSTScatterTableDefaultKVStorage> BranchTopicEntry;

template <class Traits>
class BSTScatterTableBase
{
    friend class TESQuest;

protected:
    template <class F>
    void ForEachImpl(const F& arFunctor) const;

public:
    BranchTopicEntry* Find(BGSDialogueBranch* const& arKey, unsigned int auiHash) const
    {
        BranchTopicEntry* pResult = 0;
        if (pEntries) {
            BranchTopicEntry* pEntry = &pEntries[auiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext) {
                do {
                    if (pEntry->key == arKey) {
                        pResult = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        return pResult;
    }

    bool GetAt(BGSDialogueBranch* const& arKey, TopicArray*& arValue) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)arKey, 0);
        BranchTopicEntry* pEntry = Find(arKey, uiHash);
        bool bFound = pEntry != 0;
        if (bFound)
            arValue = pEntry->value;
        return bFound;
    }

    char pad00[0x4];
    unsigned int uiCapacity;        // +0x04
    char pad08[0x8];
    BranchTopicEntry* pSentinel;    // +0x10
    char pad18[0x8];
    BranchTopicEntry* pEntries;     // +0x20
};

typedef BSTScatterTableBase<BSTScatterTableTraits<BGSDialogueBranch*, TopicArray*, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<BGSDialogueBranch*>,
    BSTScatterTableHeapAllocator<BranchTopicEntry>, 8> >
    BranchTopicTable;

struct BranchTopicMap
{
    void* pPad00;
    BranchTopicTable kTable;   // +0x08
};

class TESQuest
{
public:
    class GetAllMatchingInfosFunctor
    {
    public:
        BSContainer::ForEachResult operator()(TESTopic* apTopic);

        char pad00[0x2c];
        DIALOGUE_TYPE eType;            // +0x2c
        DIALOGUE_SUBTYPE eSubtype;      // +0x30
        BGSDialogueBranch* pBranch;     // +0x38
        char pad40[0x8];
        bool bDone;                     // +0x48
    };

    template <class T>
    class ForEachTopicFunctor
    {
    public:
        void operator()(TopicArray* apTopics) const
        {
            if (apTopics)
                apTopics->ForEach(rFunctor);
        }
        T& rFunctor;
    };

    bool GetAllMatchingInfos(GetAllMatchingInfosFunctor& arMatcher);

    char pad000[0xf4];
    unsigned short usFlags;               // +0xf4
    char pad0f6[0x1a0 - 0xf6];
    BranchTopicMap BranchedDialogueA[2];  // +0x1a0
    TopicArray TopicsA[6];                // +0x200
};

bool TESQuest::GetAllMatchingInfos(GetAllMatchingInfosFunctor& arMatcher)
{
    if (arMatcher.pBranch && arMatcher.eType < 2) {
        TopicArray* pTopics = 0;
        if (BranchedDialogueA[arMatcher.eType].kTable.GetAt(arMatcher.pBranch, pTopics) && pTopics)
            pTopics->ForEach(arMatcher);
    }
    else if (arMatcher.eType < 2) {
        ForEachTopicFunctor<GetAllMatchingInfosFunctor> kFunctor = { arMatcher };
        BranchedDialogueA[arMatcher.eType].kTable.ForEachImpl(kFunctor);
    }
    else {
        const unsigned int uiIndex = arMatcher.eType - 2;
        if (static_cast<bool>((usFlags >> 2) & 1) && arMatcher.eSubtype == 0x58) {
            TESTopic* pHello = 0;
            TESTopic* pGreeting = 0;
            for (TopicArray::iterator kIter = TopicsA[uiIndex].begin(), kEnd = TopicsA[uiIndex].end(); kIter != kEnd; ++kIter) {
                TESTopic* pTopic = *kIter;
                if (pTopic->usSubtype == 0x58) {
                    pHello = pTopic;
                    if (pGreeting)
                        break;
                }
                else if (pTopic->usSubtype == 0x68) {
                    pGreeting = pTopic;
                    if (pHello)
                        break;
                }
            }
            TESTopic* pFirst = pHello;
            TESTopic* pSecond = pGreeting;
            if (pGreeting && (!pHello || (float)pGreeting->ucPriority > (float)pHello->ucPriority)) {
                pFirst = pGreeting;
                pSecond = pHello;
            }
            if (pFirst) {
                arMatcher.eSubtype = (DIALOGUE_SUBTYPE)pFirst->usSubtype;
                if (arMatcher(pFirst) == BSContainer::kContinue && pSecond) {
                    arMatcher.eSubtype = (DIALOGUE_SUBTYPE)pSecond->usSubtype;
                    arMatcher(pSecond);
                }
                arMatcher.eSubtype = (DIALOGUE_SUBTYPE)0x58;
            }
        }
        else
            TopicsA[uiIndex].ForEach(arMatcher);
    }
    return arMatcher.bDone;
}
}   // namespace f4m_1405ddba0
