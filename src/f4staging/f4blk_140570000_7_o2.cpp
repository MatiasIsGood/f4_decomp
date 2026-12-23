// src/f4staging/f4blk_140570000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <windows.h>
#include "MemoryManager.h"
#include "BSTArray.h"
#include <new>
#include "BSScrapArray.h"

// @f4 0x140577150
namespace f4m_140577150 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void FUN_14000eea0(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140577150(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_14000eea0(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140577150

// @f4 0x1405771a0
namespace f4m_1405771a0 {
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

extern Dispatcher* DAT_1458cd0a0;

void FUN_14000e040(DispatchSink* sink, Record* record);

bool FUN_1405771a0(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458cd0a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_14000e040(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_1405771a0

// @f4 0x140577210
namespace f4m_140577210 {
struct MaskResponder14b5 {
    virtual void open();
    virtual void close();
    virtual void sync();
    virtual unsigned char consult(void* arg);   // 0x18
};

struct FlagHolder14b5 {
    unsigned char* flags;            // 0x00
    MaskResponder14b5* consulted;    // 0x08
};

int FUN_140577210(FlagHolder14b5* self, void* unused, void* arg)
{
    if (arg != NULL) {
        void* a = arg;
        MaskResponder14b5* responder = self->consulted;
        unsigned char* flags = self->flags;
        unsigned char answer = responder->consult(a);
        *flags &= answer;
    }
    return true;
}
}   // namespace f4m_140577210

// @f4 0x140577270
namespace f4m_140577270 {
struct Item;
struct Unused;
// Tests items.  src: reasoned name
struct Checker {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual bool Check(Item* item) = 0;  // vtable +0x20
};

// A callback's captured state: where the combined answer goes, and the checker.  src: reasoned name
struct CheckAll {
    bool* result;
    Checker* checker;
};

// Folds the checker's answer for the item into the result; always continues.
int FUN_140577270(CheckAll* state, Unused* unused, Item* item)
{
    if (item)
        *state->result &= state->checker->Check(item);
    return 1;
}
}   // namespace f4m_140577270

// @f4 0x1405772b0
namespace f4m_1405772b0 {
uint64_t FUN_140577fb0();

extern uint32_t DAT_143714118;

uint64_t FUN_1405772b0(uint64_t arg1)
{
    FUN_140577fb0();
    const uint64_t callResult2 = GetTickCount64();
    const uint32_t value3 = DAT_143714118;
    *reinterpret_cast<uint64_t*>(arg1 + 0x18) = (static_cast<uint64_t>((value3 * 0x3e8)) + callResult2);
    return arg1;
}
}   // namespace f4m_1405772b0

// @f4 0x1405772f0
namespace f4m_1405772f0 {
extern uint32_t DAT_143714118;

uint8_t FUN_1405772f0(uint64_t arg1)
{
    const uint64_t callResult1 = GetTickCount64();
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x18);
    if (!(callResult1 < value2)) {
        const uint32_t value3 = DAT_143714118;
        *reinterpret_cast<uint64_t*>(arg1 + 0x18) = (static_cast<uint64_t>((value3 * 0x3e8)) + callResult1);
        return 1;
    }
    return 0;
}
}   // namespace f4m_1405772f0

// @f4 0x140577330
namespace f4m_140577330 {
// Constructors/helpers called by this initializer.
extern "C" {
void FUN_1401b2cf0(void* p);
void FUN_1401b2e60(void* p, const char* name);
extern const char DAT_142c4bb83[];
}

// Stand-in layout for the object this initializer resets.
struct Obj {
    uint64_t unk00;   // 0x00
    uint64_t unk08;   // 0x08
    uint64_t unk10;   // 0x10
    uint32_t unk18;   // 0x18
    uint16_t unk1c;   // 0x1c
    uint16_t unk1e;   // 0x1e
    uint32_t unk20;   // 0x20
};

Obj* FUN_140577330(Obj* self) {
    FUN_1401b2cf0(self);
    self->unk1c = 0;
    FUN_1401b2e60(self, DAT_142c4bb83);
    self->unk1e = 0;
    self->unk08 = 0;
    self->unk20 = 0;
    self->unk18 = 0;
    self->unk10 = 0;
    return self;
}
}   // namespace f4m_140577330

// @f4 0x140577380
namespace f4m_140577380 {
void FUN_140577760(void*);
void FUN_141b427e0(void*);

void FUN_140577380(void* apArg1)
{
    FUN_140577760(apArg1);
    FUN_141b427e0(apArg1);
}
}   // namespace f4m_140577380

// @f4 0x1405773b0
namespace f4m_1405773b0 {
struct Object;

struct Object
{
	char pad00[0x8];
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned int u18;
	unsigned short u1c;
	unsigned short u1e;
	unsigned int u20;
};

extern char DAT_142c4bb83[];
unsigned __int64 FUN_1401b2e60(Object*, void*);

void FUN_1405773b0(Object* apThis)
{
	apThis->u1c = 0;
	unsigned __int64 r0 = FUN_1401b2e60(apThis, DAT_142c4bb83);
	unsigned __int64 v0 = r0;
	apThis->u1e = 0;
	apThis->u8 = 0;
	apThis->u20 = 0;
	apThis->u18 = 0;
	apThis->u10 = 0;
}
}   // namespace f4m_1405773b0

// @f4 0x140577410
namespace f4m_140577410 {
struct Object
{
    uint8_t unknown000[0x8];
    void* unknown008;
    void** items;
    uint32_t count;
    uint8_t unknown01c[0x2];
    uint8_t unknown01e;
};

void FUN_1405fae70(void* item, void* value);

void FUN_140577410(Object* object, void* value)
{
    if (object->unknown01e == 0)
    {
        object->unknown008 = value;
        for (uint32_t i = 0; i < object->count; ++i)
            FUN_1405fae70(object->items[i], value);
        object->unknown01e = 1;
    }
}
}   // namespace f4m_140577410

// @f4 0x140577480
namespace f4m_140577480 {
struct Reader_140577480 {
    uint8_t unk00[0x2b8];    
    uint32_t unk2b8;         
};

struct Target_140577480 {
    uint8_t unk00[0x1c];     
    uint16_t unk1c;          
    uint32_t unk20;          
};

uint32_t FUN_1401316e0(Reader_140577480* reader);
void FUN_1401317f0(Reader_140577480* reader, void* buffer, uint32_t size);
bool FUN_140131730(Reader_140577480* reader);
void FUN_1401b30b0(Target_140577480* target, Reader_140577480* reader);

void FUN_140577480(Target_140577480* target, Reader_140577480* reader)
{
    uint32_t tag = FUN_1401316e0(reader);
    if (tag == 0)
        return;

    for (;;) {
        switch (tag) {
        case 0x4A424F51u:
            if (reader->unk2b8 == 4) {
                uint32_t buffer = 0;
                FUN_1401317f0(reader, &buffer, 4);
                target->unk1c = (uint16_t)buffer;
            } else {
                FUN_1401317f0(reader, &target->unk1c, 2);
            }
            break;
        case 0x4D414E46u:
            FUN_1401317f0(reader, &target->unk20, 4);
            break;
        case 0x4D414E4Eu:
            FUN_1401b30b0(target, reader);
            return;
        }
        if (!FUN_140131730(reader))
            return;
        tag = FUN_1401316e0(reader);
        if (tag == 0)
            return;
    }
}
}   // namespace f4m_140577480

// @f4 0x140577650
namespace f4m_140577650 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);

inline void FreeMemory(void* memory)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    DAT_1438cc980.Deallocate(memory, false);
}

struct ListItem {
    void FUN_1405fad80();
};

struct ItemList {
    void* unk00;
    void* unk08;
    ListItem** items;
    uint32_t count;

    void FUN_140577650(ListItem* item);
};

// Removes the item from the list, destroys it, and frees the list storage once it is empty.
void ItemList::FUN_140577650(ListItem* item)
{
    if (count == 0)
        return;
    bool notFound = true;
    uint32_t i = 0;
    for (i = 0; i < count && notFound; ++i)
        notFound = item != items[i];
    if (!notFound) {
        for (; i < count; ++i)
            items[i - 1] = items[i];
        if (item) {
            item->FUN_1405fad80();
            FreeMemory(item);
        }
        if (--count == 0) {
            FreeMemory(items);
            items = 0;
        }
    }
}
}   // namespace f4m_140577650

// @f4 0x140577760
namespace f4m_140577760 {
struct BGSQuestObjective
{
    uint8_t pad0[0x10];
    void* pTargetsA;
    unsigned int uiNumTargets;
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1405fad80(void*);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void FUN_140577760(BGSQuestObjective* apThis)
{
    if (apThis->pTargetsA != 0)
    {
        unsigned int i = 0;
        if (i < apThis->uiNumTargets)
        {
            do
            {
                void* target = ((void**)apThis->pTargetsA)[i];
                if (target != 0)
                {
                    FUN_1405fad80(target);
                    if (DAT_1438cce00 != 2)
                    {
                        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
                    }
                    FUN_141b0f2e0(DAT_1438cc980, target, 0);
                }
                ++i;
            } while (i < apThis->uiNumTargets);
        }
        void* targets = apThis->pTargetsA;
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, targets, 0);
        apThis->pTargetsA = 0;
        apThis->uiNumTargets = 0;
    }
}
}   // namespace f4m_140577760

// @f4 0x140577840
namespace f4m_140577840 {
class StateTarget
{
public:
    virtual ~StateTarget();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual void V4();
    virtual void V5();
    virtual void V6();
    virtual void V7();
    virtual void V8();
    virtual void V9();
    virtual void V10();
    virtual void V11();
    virtual void V12();
    virtual void V13(uint32_t flags);

    uint32_t GetID() const { return *reinterpret_cast<const uint32_t*>(reinterpret_cast<const uint8_t*>(this) + 0x50); }
    uint16_t GetFlags() const { return *reinterpret_cast<const uint16_t*>(reinterpret_cast<const uint8_t*>(this) + 0xF4); }
    uint8_t GetKind() const { return *(reinterpret_cast<const uint8_t*>(this) + 0xF7); }
    bool IsFlag0() const { return GetFlags() & 1; }
    bool IsFlag1() const { return (GetFlags() >> 1) & 1; }
    bool IsFlag7() const { return (GetFlags() >> 7) & 1; }
};

class StateOwner;

struct StateChangeEvent
{
    int32_t oldState;
    int32_t newState;
    StateOwner* owner;
};

class BSTEventSource_140577cd0;
BSTEventSource_140577cd0* GetEventSource_140577cd0();
void FUN_1405793c0(BSTEventSource_140577cd0* source, const StateChangeEvent* event);
void FUN_1405d6060(StateTarget* target);
void FUN_140ea4240(void* manager, StateOwner* owner, uint32_t id);
extern void* DAT_145aa4388;

class StateOwner
{
public:
    void* unk00;
    StateTarget* target;
    void* unk10;
    uint8_t unk18;
    uint8_t unk19;
    uint8_t unk1A;
    uint8_t unk1B;
    uint8_t unk1C;
    uint8_t unk1D;
    uint8_t unk1E;
    int8_t state;

    void FUN_140577840(uint32_t newState);
    void FUN_140577a40(uint32_t newState);
    void FUN_140ae2370();
    void FUN_140ae2470();
    void FUN_140ae23f0();
};

// Switches the owner to a new state, runs the per-state hooks and sends the change event.
void StateOwner::FUN_140577840(uint32_t newState)
{
    StateTarget* current = target;
    if (current && (current->IsFlag0() || current->IsFlag7()))
    {
        current->V13(0x20000000);
        if (newState != 1)
        {
            if (newState - 2 <= 3)
                FUN_140577a40(newState);
        }
        else
        {
            FUN_1405d6060(current);
            FUN_140ae2370();
        }
        if (state == 1 && (!current->IsFlag1() || current->GetKind() == 6))
        {
            if (newState == 3)
                FUN_140ae2470();
            else if (newState == 5)
                FUN_140ae23f0();
        }
        StateChangeEvent event = { state, static_cast<int32_t>(newState), this };
        FUN_1405793c0(GetEventSource_140577cd0(), &event);
        state = static_cast<int8_t>(newState);
        FUN_140ea4240(DAT_145aa4388, this, current->GetID());
    }
}
}   // namespace f4m_140577840

// @f4 0x140577940
namespace f4m_140577940 {
struct Scratch_FUN_140577940 {
    void* field0;
    void* field8;
    void* field10;
    void* field18;
    void* field20;
    void* field28;
    void* field30;
    void* field38;
    void* field40;
    void* field48;
    void* field50;
    void* field58;
    uint32_t field60;
    uint32_t field64;
};

uint8_t* FUN_14072a720(uint8_t* buf);
void FUN_14072a820(uint8_t* buf, void* arg);

struct Job_FUN_140577940 {
    void* source;
    void* target;
    uint8_t* buffer;
    uint8_t flag;
};

struct Holder_FUN_140577940 {
    void* field0;
    void* field8;
    void* field10;
    uint32_t field18;
    uint16_t field1c;
    uint8_t field1e;
    uint8_t mode;
    void FUN_140577940(void* source, uint8_t flag);
};

void FUN_140578520(Holder_FUN_140577940* self, Job_FUN_140577940* job);

void Holder_FUN_140577940::FUN_140577940(void* source, uint8_t flag)
{
    if (mode == 1) {
        Scratch_FUN_140577940 scratch;
        uint8_t* buf = (uint8_t*)&scratch;
        FUN_14072a720(buf);
        FUN_14072a820(buf, field8);
        Job_FUN_140577940 job;
        job.source = source;
        job.target = field8;
        job.buffer = buf;
        job.flag = flag;
        FUN_140578520(this, &job);
    }
}
}   // namespace f4m_140577940

// @f4 0x1405779c0
namespace f4m_1405779c0 {
struct TESQuest {};
struct TESQuestTarget {};

template <class T>
struct BSScrapArray
{
    void* elems;
    unsigned int count;
    unsigned int capacity;
};

struct ConditionCheckParams
{
    unsigned char data[0x70];
};

struct TargetListUpdater
{
    BSScrapArray<TESQuestTarget*>* ArrayToFill; // 0x00
    TESQuest* pOwnerQuest;                     // 0x08
    ConditionCheckParams* ParamData;           // 0x10
    bool bPath;                                // 0x18
};

extern "C" void FUN_14072a720(ConditionCheckParams* params);
extern "C" void FUN_14072a820(ConditionCheckParams* params, TESQuest* quest);
extern "C" void FUN_1405783d0(void* self, TargetListUpdater* updater);

struct BGSQuestObjective
{
    unsigned char strDisplayText[8]; // 0x00
    TESQuest* pOwnerQuest;           // 0x08
    TESQuestTarget** pTargetsA;      // 0x10
    unsigned int uiNumTargets;       // 0x18
    unsigned short usIndex;          // 0x1c
    bool bInitialized;               // 0x1e
    char cState;                     // 0x1f
    unsigned int uiFlags;            // 0x20

    void UpdateCurrentTargetList(BSScrapArray<TESQuestTarget*>& arTargetArray, bool abPath);
};

// src: PC_PDB_2019 0x1405779c0
void BGSQuestObjective::UpdateCurrentTargetList(BSScrapArray<TESQuestTarget*>& arTargetArray, bool abPath)
{
    if (cState == 1)
    {
        ConditionCheckParams paramdata;
        FUN_14072a720(&paramdata);
        FUN_14072a820(&paramdata, pOwnerQuest);

        TargetListUpdater updater;
        updater.pOwnerQuest = pOwnerQuest;
        updater.ArrayToFill = &arTargetArray;
        updater.bPath = abPath;
        updater.ParamData = &paramdata;
        FUN_1405783d0(this, &updater);
    }
}
}   // namespace f4m_1405779c0

// @f4 0x140577a40
namespace f4m_140577a40 {
class BSTObjectArenaScrapAllocBase {
  void *scrapHeap;

public:
  BSTObjectArenaScrapAllocBase() throw();
};
struct BSTObjectArenaScrapAlloc : BSTObjectArenaScrapAllocBase {};

template <class T, class Alloc, unsigned N>
class BSTObjectArena : private Alloc {
public:
  struct Page {
    T entries[N];
    Page *next;
  };
  Page *head;
  Page **next;
  Page *tail;
  Page *freePages;
  T *endPos;
  T *beginPos;
  unsigned size;
  BSTObjectArena()
      : head(0), next(&head), tail(0), freePages(0), endPos(0), beginPos(0),
        size(0) {}
  ~BSTObjectArena() throw();
  struct Iterator {
    T *value;
    Page *page;
    Iterator(T *value, Page *page) : value(value), page(page) {}
    void advance() {
      ++value;
      if (value >= page->entries + N) {
        page = page->next;
        if (page)
          value = page->entries;
      }
    }
  };
  Iterator end() const {
    T *current = endPos;
    if (tail && current >= tail->entries + N && tail->next)
      current = tail->next->entries;
    return Iterator(current, 0);
  }
  Iterator begin() const {
    return beginPos == endPos ? end() : Iterator(head ? beginPos : 0, head);
  }
};

class BGSQuestObjective;
class TESQuest {
public:
  char pad0[0x50];
  unsigned int uiInstanceID;
  void GetObjectiveORBlock(
      BSTObjectArena<BGSQuestObjective *, BSTObjectArenaScrapAlloc, 32> &arArray,
      BGSQuestObjective *apObjective) throw();
};
class PlayerCharacter {
public:
  void UpdateInstancedQuestObjective(BGSQuestObjective *apObj,
                                     unsigned int auiInstanceID) throw();
};
extern PlayerCharacter *DAT_145aa4388;

enum QUEST_OBJECTIVE_STATE {
  QOS_DORMANT = 0,
  QOS_DISPLAYED = 1,
  QOS_COMPLETED = 2,
  QOS_COMPLETED_DISPLAYED = 3,
  QOS_FAILED = 4,
  QOS_FAILED_DISPLAYED = 5,
  QOS_DISPLAYED_ALL = 7
};

class BGSQuestObjective {
public:
  const char *strDisplayText;
  TESQuest *pOwnerQuest;
  void **pTargetsA;
  unsigned int uiNumTargets;
  unsigned short usIndex;
  bool bInitialized;
  char cState;
  unsigned int uiFlags;

  static bool IsDisplayed(QUEST_OBJECTIVE_STATE aeState) {
    return (aeState == QOS_DISPLAYED || aeState == QOS_COMPLETED_DISPLAYED ||
            aeState == QOS_FAILED_DISPLAYED);
  }
  bool IsStateDisplayed() const {
    return (cState == QOS_DISPLAYED || cState == QOS_COMPLETED_DISPLAYED ||
            cState == QOS_FAILED_DISPLAYED);
  }
  void SetORedObjectiveStates(QUEST_OBJECTIVE_STATE aeNewState);
};

// src: PC_PDB_2019 0x140577a40
void BGSQuestObjective::SetORedObjectiveStates(QUEST_OBJECTIVE_STATE aeNewState) {
  BSTObjectArena<BGSQuestObjective *, BSTObjectArenaScrapAlloc, 32> objectivesA;
  bool bDisplayed = IsDisplayed(aeNewState);
  pOwnerQuest->GetObjectiveORBlock(objectivesA, this);
  BSTObjectArena<BGSQuestObjective *, BSTObjectArenaScrapAlloc, 32>::Iterator it =
      objectivesA.begin();
  BSTObjectArena<BGSQuestObjective *, BSTObjectArenaScrapAlloc, 32>::Iterator end =
      objectivesA.end();
  for (; it.value != end.value; it.advance()) {
    BGSQuestObjective *pObjective = *it.value;
    if (pObjective && pObjective != this &&
        pObjective->IsStateDisplayed() == bDisplayed) {
      pObjective->cState = (char)aeNewState;
      DAT_145aa4388->UpdateInstancedQuestObjective(
          pObjective, pObjective->pOwnerQuest->uiInstanceID);
    }
  }
}
}   // namespace f4m_140577a40

// @f4 0x140577bd0
namespace f4m_140577bd0 {
struct Object;
struct Owner;
Owner* FUN_140577cd0(Object* object);
void FUN_140579720(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140577bd0(Object* object)
{
    FUN_140579720(FUN_140577cd0(object), object);
}
}   // namespace f4m_140577bd0

// @f4 0x140577c00
namespace f4m_140577c00 {
struct Object;
struct Owner;
Owner* FUN_140577cd0(Object* object);
void FUN_140579a80(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140577c00(Object* object)
{
    FUN_140579a80(FUN_140577cd0(object), object);
}
}   // namespace f4m_140577c00

// @f4 0x140577c30
namespace f4m_140577c30 {
uint64_t FUN_140577cd0();
uint64_t FUN_1405793c0(uint64_t, uint64_t);

void FUN_140577c30(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    struct LocalHelperState1 {
        uint32_t value1;
        uint32_t value2;
        uint64_t value3;
    };
    LocalHelperState1 localState1;
    if (arg1 == 0) {
        return;
    }
    localState1.value1 = static_cast<uint32_t>(arg2);
    localState1.value2 = static_cast<uint32_t>(arg3);
    localState1.value3 = arg1;
    const uint64_t callResult1 = FUN_140577cd0();
    FUN_1405793c0(callResult1, reinterpret_cast<uintptr_t>(&localState1));
    return;
}
}   // namespace f4m_140577c30

// @f4 0x140577c70
namespace f4m_140577c70 {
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
int FUN_140577c70(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}
}   // namespace f4m_140577c70

// @f4 0x140577ca0
namespace f4m_140577ca0 {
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
int FUN_140577ca0(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace f4m_140577ca0

// @f4 0x140577cd0
namespace f4m_140577cd0 {
extern void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
extern void FUN_141b10d00(BSTArrayBase* base);
extern "C" int FUN_142936bcc(void (*function)());

// BSSpinLock as the event source declares it: both words are shared between threads.  src: modding community
struct EventSourceSpinLock {
    EventSourceSpinLock() : owningThread(0), lockCount(0) {}
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;
};

// BSTArray<BSTEventSink<Event>*>: heap allocator, then the element count.  src: modding community
struct EventSinkArray {
    EventSinkArray() { FUN_141b10fd0(&allocator); FUN_141b10d00(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// BSTEventSource<Event> (0x58 bytes); one copy of the template per event type.  src: modding community (layout)
class BSTEventSource_140577cd0 {
public:
    BSTEventSource_140577cd0() : notifying(false) {}
    EventSourceSpinLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

extern uint32_t DAT_1459da808;
extern BSTEventSource_140577cd0 DAT_1459da7b0;
void FUN_142b6d930();

// src: reasoned name (function-local static BSTEventSource<Event> singleton: guarded construction, atexit destructor)
BSTEventSource_140577cd0* GetEventSource_140577cd0()
{
    if (!(DAT_1459da808 & 1)) {
        DAT_1459da808 |= 1;
        DAT_1459da7b0.BSTEventSource_140577cd0::BSTEventSource_140577cd0();
        FUN_142936bcc(FUN_142b6d930);
    }
    return &DAT_1459da7b0;
}
}   // namespace f4m_140577cd0

// @f4 0x140577d80
namespace f4m_140577d80 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void FUN_140006a20(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140577d80(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006a20(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140577d80

// @f4 0x140577e00
namespace f4m_140577e00 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_140577e00(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140577e00

// @f4 0x140577e90
namespace f4m_140577e90 {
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

bool FUN_140577e90(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1438ccfd0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_1400041b0(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_140577e90

// @f4 0x140577ee0
namespace f4m_140577ee0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140577ee0(ManagedObject* const& object)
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
}   // namespace f4m_140577ee0

// @f4 0x140577f60
namespace f4m_140577f60 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_140577f60(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140577f60

// @f4 0x140577f80
namespace f4m_140577f80 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_140577f80(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_140577f80

// @f4 0x140577fb0
namespace f4m_140577fb0 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

class ScrapHeap;
class TESQuestTarget;

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140577fb0Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// BSTArrayHeapAllocator::BSTArrayHeapAllocator, BSTArrayBase::BSTArrayBase and BSTArrayBase::InitialReserve.
// src: f4decomp_symbols.json
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator) throw();
void FUN_141b10d00(BSTArrayBase* base) throw();
bool FUN_141b10d50(BSTArrayBase* base, Unknown140577fb0Functor& functor, uint32_t count, uint32_t itemSize);

// A BSTArray<TESQuestTarget*, BSScrapArrayAllocator>.  src: PC_PDB_2019 0x140577fb0
class Unknown140577fb0Source {
public:
    TESQuestTarget* const* begin() const
    {
        TESQuestTarget* const* first = nullptr;
        if (base.size) {
            first = static_cast<TESQuestTarget* const*>(allocator.data);
        }
        return first;
    }
    TESQuestTarget* const* end() const
    {
        TESQuestTarget* const* last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = static_cast<TESQuestTarget* const*>(allocator.data) + base.size;
        }
        return last;
    }

    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// A BSTArray<TESQuestTarget*> on the heap allocator.  src: PC_PDB_2019 0x140577fb0
class Unknown140577fb0 {
public:
    // The copy constructor from a scrap array.  src: PC_PDB_2019 0x140577fb0
    Unknown140577fb0* FUN_140577fb0(const Unknown140577fb0Source& aCopy);

    void InitialReserve(uint32_t count)
    {
        Unknown140577fb0Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        FUN_141b10d50(&base, functor, count, sizeof(TESQuestTarget*));
    }

    void Add(TESQuestTarget* const& item)
    {
        Unknown140577fb0Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(TESQuestTarget*));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (static_cast<TESQuestTarget**>(allocator.data) + index) TESQuestTarget*(item);
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Unknown140577fb0* Unknown140577fb0::FUN_140577fb0(const Unknown140577fb0Source& aCopy)
{
    FUN_141b10fd0(&allocator);
    FUN_141b10d00(&base);
    InitialReserve(aCopy.base.size);
    TESQuestTarget* const* item = aCopy.begin();
    TESQuestTarget* const* last = aCopy.end();
    for (; item != last; ++item) {
        Add(*item);
    }
    return this;
}
}   // namespace f4m_140577fb0
