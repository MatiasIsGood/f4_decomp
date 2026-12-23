// src/f4staging/f4blk_140870000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140872020
namespace f4m_140872020 {
extern uint32_t DAT_145a59524;
extern uint32_t DAT_145a59528;
extern uint32_t DAT_145a5959c;
extern uint32_t DAT_145a595a0;

uint32_t FUN_14108a550(const char*);

uint32_t FUN_140872020()
{
    if ((DAT_145a595a0 & 1) == 0) {
        DAT_145a595a0 |= 1;
        if ((DAT_145a59528 & 1) == 0) {
            DAT_145a59528 |= 1;
            DAT_145a59524 = FUN_14108a550("CombatCoveredPath");
        }
        uint32_t value = DAT_145a59524;
        DAT_145a5959c = FUN_14108a550("CombatSharedPath") ^ value;
    }
    return DAT_145a5959c;
}
}   // namespace f4m_140872020

// @f4 0x1408720a0
namespace f4m_1408720a0 {
extern uint32_t DAT_145a594f0;
extern uint32_t DAT_145a594f4;
extern uint32_t DAT_145a5958c;
extern uint32_t DAT_145a59590;

uint32_t FUN_14108a550(const char*);

uint32_t FUN_1408720a0()
{
    if ((DAT_145a59590 & 1) == 0) {
        DAT_145a59590 |= 1;
        if ((DAT_145a594f4 & 1) == 0) {
            DAT_145a594f4 |= 1;
            DAT_145a594f0 = FUN_14108a550("CombatPath");
        }
        uint32_t value = DAT_145a594f0;
        DAT_145a5958c = FUN_14108a550("CombatSharedPath") ^ value;
    }
    return DAT_145a5958c;
}
}   // namespace f4m_1408720a0

// @f4 0x140872120
namespace f4m_140872120 {
struct FixedString
{
    const char* entry;
};

extern FixedString DAT_145a59508;
extern uint32_t DAT_145a59510;

void FUN_141b41d40(FixedString* destination, const char* text);
int FUN_142936bcc(void (*cleanup)());
void FUN_142bc50c0();

const FixedString* FUN_140872120()
{
    if (!(DAT_145a59510 & 1))
    {
        DAT_145a59510 |= 1;
        FUN_141b41d40(&DAT_145a59508, "CombatBehaviorTreeCreateContextNode");
        FUN_142936bcc(FUN_142bc50c0);
    }
    return &DAT_145a59508;
}
}   // namespace f4m_140872120

// @f4 0x140872180
namespace f4m_140872180 {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.

extern uint32_t DAT_145a59534;
extern uint32_t DAT_145a59538;

uint32_t FUN_14108a550(const char* name);

uint32_t FUN_140872180()
{
    if ((DAT_145a59538 & 1) == 0)
    {
        DAT_145a59538 |= 1;
        DAT_145a59534 = FUN_14108a550("CombatChargingSearch");
    }
    return DAT_145a59534;
}
}   // namespace f4m_140872180

// @f4 0x1408721c0
namespace f4m_1408721c0 {
extern int32_t DAT_145a59528;
extern int32_t DAT_145a59524;

int32_t FUN_14108a550(const char* name);

int32_t FUN_1408721c0()
{
    int32_t flag = DAT_145a59528;
    if ((flag & 1) == 0) {
        flag |= 1;
        const char* name = "CombatCoveredPath";
        DAT_145a59528 = flag;
        int32_t result = FUN_14108a550(name);
        DAT_145a59524 = result;
        return result;
    }
    return DAT_145a59524;
}
}   // namespace f4m_1408721c0

// @f4 0x140872200
namespace f4m_140872200 {
extern int32_t DAT_145a59530;
extern int32_t DAT_145a5952c;

int32_t FUN_14108a550(const char* name);

int32_t FUN_140872200()
{
    int32_t flag = DAT_145a59530;
    if ((flag & 1) == 0) {
        flag |= 1;
        const char* name = "CombatFollowTargetPathController";
        DAT_145a59530 = flag;
        int32_t result = FUN_14108a550(name);
        DAT_145a5952c = result;
        return result;
    }
    return DAT_145a5952c;
}
}   // namespace f4m_140872200

// @f4 0x140872240
namespace f4m_140872240 {
// Hash a type name into a type id.
uint32_t FUN_14108a550(const char* name);
// The function-local static type id and its guard bits.
extern uint32_t DAT_145a594f0;
extern uint32_t DAT_145a594f4;

// src: string "CombatPath" - the type id of CombatPath, computed once.
uint32_t FUN_140872240()
{
    if ((DAT_145a594f4 & 1) == 0)
    {
        DAT_145a594f4 |= 1;
        DAT_145a594f0 = FUN_14108a550("CombatPath");
    }
    return DAT_145a594f0;
}
}   // namespace f4m_140872240

// @f4 0x140872280
namespace f4m_140872280 {
uint32_t* FUN_141b10470(uint32_t* id, const char* name, void* unk1, void* unk2);  // looks the type name up

extern uint32_t DAT_145a59520;  // initialization flags of the cached id below (bit 0 once computed)
extern uint32_t DAT_145a5951c;  // the cached type id

// src: STRING "CombatPathBuilderOpen" (the type name looked up once and cached); reasoned name for the rest. Returns the id of the
// type, computing it the first time.
uint32_t FUN_140872280()
{
    uint32_t id;
    if (!(DAT_145a59520 & 1)) {
        DAT_145a59520 |= 1;
        FUN_141b10470(&id, "CombatPathBuilderOpen", 0, 0);
        DAT_145a5951c = id;
    }
    return DAT_145a5951c;
}
}   // namespace f4m_140872280

// @f4 0x1408722d0
namespace f4m_1408722d0 {
extern int DAT_145a59518;
extern int DAT_145a59514;
void FUN_141b10470(void*, const char*, int, int);

int FUN_1408722d0()
{
    if ((DAT_145a59518 & 1) == 0)
    {
        DAT_145a59518 = DAT_145a59518 | 1;
        int result;
        FUN_141b10470(&result, "CombatPathBuilderStandard", 0, 0);
        DAT_145a59514 = result;
    }
    return DAT_145a59514;
}
}   // namespace f4m_1408722d0

// @f4 0x140872320
namespace f4m_140872320 {
extern uint32_t DAT_145a59504, DAT_145a59500;
extern const char DAT_142d08fa8[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatPathDestinationActor; caches the registered type ID.
uint32_t FUN_140872320() {
    if (!(DAT_145a59504 & 1)) {
        DAT_145a59504 |= 1;
        return DAT_145a59500 = FUN_14108a550(DAT_142d08fa8);
    }
    return DAT_145a59500;
}
}   // namespace f4m_140872320

// @f4 0x140872360
namespace f4m_140872360 {
extern uint32_t DAT_145a594fc, DAT_145a594f8;
extern const char DAT_142d08f58[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatPathDestinationLocation; caches the registered type ID.
uint32_t FUN_140872360() {
    if (!(DAT_145a594fc & 1)) {
        DAT_145a594fc |= 1;
        return DAT_145a594f8 = FUN_14108a550(DAT_142d08f58);
    }
    return DAT_145a594f8;
}
}   // namespace f4m_140872360

// @f4 0x1408723a0
namespace f4m_1408723a0 {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.

extern uint32_t DAT_145a5953c;
extern uint32_t DAT_145a59540;

uint32_t FUN_141b10470(uint32_t* value, const char* name, uint32_t flags, uint32_t reserved);

uint32_t FUN_1408723a0()
{
    if ((DAT_145a59540 & 1) == 0)
    {
        DAT_145a59540 |= 1;
        uint32_t value = 0;
        FUN_141b10470(&value, "CombatPathingGoalPolicyCharge", 0, 0);
        DAT_145a5953c = value;
    }
    return DAT_145a5953c;
}
}   // namespace f4m_1408723a0

// @f4 0x1408723f0
namespace f4m_1408723f0 {
extern const char DAT_142d09b88[];  // "CombatPathingGoalPolicyWithdraw"
extern unsigned DAT_145a59554;
extern unsigned DAT_145a59558;

extern void FUN_141b10470(unsigned int* aiCRC, const char* className, int forceCase, int a4);

// CombatPathingGoalPolicyWithdraw::GetClassType
// src: PDB 1.10.155
unsigned int FUN_1408723f0()
{
    if ((DAT_145a59558 & 1u) == 0)
    {
        unsigned int aiCRC = 0;
        DAT_145a59558 |= 1u;
        FUN_141b10470(&aiCRC, DAT_142d09b88, 0, 0);
        DAT_145a59554 = aiCRC;
        return aiCRC;
    }
    return DAT_145a59554;
}
}   // namespace f4m_1408723f0

// @f4 0x140872440
namespace f4m_140872440 {
extern int DAT_145a59548;
extern int DAT_145a59544;
void FUN_141b10470(void*, const char*, int, int);

int FUN_140872440()
{
    if ((DAT_145a59548 & 1) == 0)
    {
        DAT_145a59548 = DAT_145a59548 | 1;
        int local = 0;
        FUN_141b10470(&local, "CombatPathingSearchPolicyCharge", 0, 0);
        DAT_145a59544 = local;
    }
    return DAT_145a59544;
}
}   // namespace f4m_140872440

// @f4 0x140872490
namespace f4m_140872490 {
extern int DAT_145a59550;
extern int DAT_145a5954c;
void FUN_141b10470(void*, const char*, int, int);

int FUN_140872490()
{
    if ((DAT_145a59550 & 1) == 0)
    {
        DAT_145a59550 = DAT_145a59550 | 1;
        int result = 0;
        FUN_141b10470(&result, "CombatPathingSearchPolicyWithdraw", 0, 0);
        DAT_145a5954c = result;
    }
    return DAT_145a5954c;
}
}   // namespace f4m_140872490

// @f4 0x140872590
namespace f4m_140872590 {
// src: reasoned name. The state object of the running thread (an incomplete type; views are cast per use).
struct ThreadState;

extern __declspec(thread) ThreadState* DAT_146a8c8f0;  // this thread's current state object

// src: reasoned name. One entry of a script frame: the data offset at +8.
struct ScriptFrameEntry {
    uint32_t unk00;   // 00
    uint32_t unk04;   // 04
    uint32_t offset;  // 08
    uint32_t unk0C;   // 0C
};

// src: reasoned name. A script frame: its data block, then a small array of entries (inline when the top bit of
// the capacity word is set).
struct ScriptFrame {
    char* data;                  // 00
    char unk08[8];               // 08
    uint32_t capacityAndFlag;    // 10
    uint32_t pad14;              // 14
    union {
        ScriptFrameEntry* heapEntries;    // 18
        ScriptFrameEntry inlineEntries[1];  // 18
    };
};

// src: reasoned name. The part of the state object that tracks the current frame and entry.
struct ThreadStateFrame {
    char unk000[0x128];
    ScriptFrame* frame;   // 128
    uint64_t index;       // 130
};

// src: reasoned name (one instance of a template). The address of the current entry's data in the current frame.
char* FUN_140872590()
{
    ThreadStateFrame* state = reinterpret_cast<ThreadStateFrame*>(DAT_146a8c8f0);
    ScriptFrame* frame = state->frame;
    uint64_t index = state->index;
    ScriptFrameEntry* entries = (frame->capacityAndFlag & 0x80000000) ? frame->inlineEntries : frame->heapEntries;
    return frame->data + entries[static_cast<uint32_t>(index)].offset;
}
}   // namespace f4m_140872590

// @f4 0x1408725e0
namespace f4m_1408725e0 {
// src: reasoned name. The state object of the running thread (an incomplete type; views are cast per use).
struct ThreadState;

extern __declspec(thread) ThreadState* DAT_146a8c8f0;  // this thread's current state object

// src: reasoned name. The part of the state object this test reads (+0x148).
struct ThreadStateMode {
    char unk000[0x148];
    uint32_t mode;  // 148
};

// src: reasoned name. Whether this thread's state object is in mode 1.
bool FUN_1408725e0()
{
    return reinterpret_cast<ThreadStateMode*>(DAT_146a8c8f0)->mode == 1;
}
}   // namespace f4m_1408725e0

// @f4 0x140872610
namespace f4m_140872610 {
// src: reasoned name. An object with a void* field at +0x0.
struct FieldHolder_ptr_0 {
    void* field;  // 0
};

// src: reasoned name (one instance of a field getter). Returns the field.
void* FUN_140872610(const FieldHolder_ptr_0* holder)
{
    return holder->field;
}
}   // namespace f4m_140872610

// @f4 0x140872620
namespace f4m_140872620 {
// src: reasoned name. An object with a void* field at +0x0.
struct FieldHolder_ptr_0 {
    void* field;  // 0
};

// src: reasoned name (one instance of a field getter). Returns the field.
void* FUN_140872620(const FieldHolder_ptr_0* holder)
{
    return holder->field;
}
}   // namespace f4m_140872620

// @f4 0x140872630
namespace f4m_140872630 {
extern float DAT_142c48d68;  // a float setting or constant

// src: reasoned name (one instance of a value getter). Returns the float.
float FUN_140872630()
{
    return DAT_142c48d68;
}
}   // namespace f4m_140872630

// @f4 0x140872640
namespace f4m_140872640 {
// Always false (a trivial override).
bool FUN_140872640()
{
    return false;
}
}   // namespace f4m_140872640

// @f4 0x140872650
namespace f4m_140872650 {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.

extern int DAT_145a59540;
extern int DAT_145a5953c;

struct ChargeGoal
{
    uint8_t unknown000[0x20];
};

struct GoalContainer
{
    uint8_t unknown000[0x1d0];
    ChargeGoal chargeGoal;
};

void FUN_141b10470(int* policyIndex, const char* policyName, int defaultIndex, int searchFlags);

ChargeGoal* FUN_140872650(GoalContainer* object, int goalPolicy)
{
    int flags = DAT_145a59540;
    int policy;
    if ((flags & 1) == 0)
    {
        int policyIndex = 0;
        DAT_145a59540 |= 1;
        FUN_141b10470(&policyIndex, "CombatPathingGoalPolicyCharge", 0, 0);
        DAT_145a5953c = policyIndex;
        policy = policyIndex;
    }
    else
    {
        policy = DAT_145a5953c;
    }
    if (policy == goalPolicy && object != NULL)
        return &object->chargeGoal;
    return NULL;
}
}   // namespace f4m_140872650

// @f4 0x1408726d0
namespace f4m_1408726d0 {
extern int DAT_145a5953c;
extern int DAT_145a59540;
void FUN_141b10470(void*, const char*, int, int);

void* FUN_1408726d0(void* apArg1, int apArg2)
{
    if ((DAT_145a59540 & 1) == 0)
    {
        DAT_145a59540 = DAT_145a59540 | 1;
        int result = 0;
        FUN_141b10470(&result, "CombatPathingGoalPolicyCharge", 0, 0);
        DAT_145a5953c = result;
    }
    if (DAT_145a5953c == apArg2 && apArg1 != nullptr)
    {
        return reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 0x1d0);
    }
    return nullptr;
}
}   // namespace f4m_1408726d0

// @f4 0x140872750
namespace f4m_140872750 {
uint32_t* FUN_141b10470(uint32_t* id, const char* name, void* unk1, void* unk2);  // looks the type name up

extern uint32_t DAT_145a59558;  // initialization flags of the cached id below (bit 0 once computed)
extern uint32_t DAT_145a59554;  // the cached type id

// src: reasoned name. An object with the part for this type at +0x1d0.
struct TypedPartOwner1d0 {
    char unk000[0x1d0];
    char part[1];  // 1d0
};

// src: STRING "CombatPathingGoalPolicyWithdraw" (the type name looked up once and cached); reasoned name for the rest. Returns the
// object's part for this type when the id asked for is this type's id, else null.
void* FUN_140872750(TypedPartOwner1d0* object, uint32_t id)
{
    uint32_t typeId;
    if (!(DAT_145a59558 & 1)) {
        DAT_145a59558 |= 1;
        typeId = 0;
        FUN_141b10470(&typeId, "CombatPathingGoalPolicyWithdraw", 0, 0);
        DAT_145a59554 = typeId;
    }
    if (DAT_145a59554 == id && object) {
        return object->part;
    }
    return 0;
}
}   // namespace f4m_140872750

// @f4 0x1408727d0
namespace f4m_1408727d0 {
uint32_t* FUN_141b10470(uint32_t* id, const char* name, void* unk1, void* unk2);  // looks the type name up

extern uint32_t DAT_145a59558;  // initialization flags of the cached id below (bit 0 once computed)
extern uint32_t DAT_145a59554;  // the cached type id

// src: reasoned name. An object with the part for this type at +0x1d0.
struct TypedPartOwner1d0 {
    char unk000[0x1d0];
    char part[1];  // 1d0
};

// src: STRING "CombatPathingGoalPolicyWithdraw" (the type name looked up once and cached); reasoned name for the rest. Returns the
// object's part for this type when the id asked for is this type's id, else null.
void* FUN_1408727d0(TypedPartOwner1d0* object, uint32_t id)
{
    uint32_t typeId;
    if (!(DAT_145a59558 & 1)) {
        DAT_145a59558 |= 1;
        typeId = 0;
        FUN_141b10470(&typeId, "CombatPathingGoalPolicyWithdraw", 0, 0);
        DAT_145a59554 = typeId;
    }
    if (DAT_145a59554 == id && object) {
        return object->part;
    }
    return 0;
}
}   // namespace f4m_1408727d0

// @f4 0x140872850
namespace f4m_140872850 {
void FUN_1411e50e0();

void FUN_140872850(void)
{
    FUN_1411e50e0();
    return;
}
}   // namespace f4m_140872850

// @f4 0x140872860
namespace f4m_140872860 {
// Zero value for callers that query this entry.
float FUN_140872860()
{
    return 0.0f;
}
}   // namespace f4m_140872860

// @f4 0x1408728b0
namespace f4m_1408728b0 {
struct BSSmallString_1408728b0 {
    unsigned int flags;
    unsigned int unk04;
    union {
        const char* heapData;
        char inlineData[0x30];
    };
    unsigned int length;
};

int64_t FUN_1408728b0(BSSmallString_1408728b0* self, const char** ptr)
{
    const char* data;
    if ((self->flags & 0x80000000u) != 0)
        data = self->inlineData;
    else
        data = self->heapData;

    return (*ptr - data) / 24;
}
}   // namespace f4m_1408728b0

// @f4 0x1408728f0
namespace f4m_1408728f0 {
int64_t FUN_1408728f0(uintptr_t rcx, uintptr_t rdx)
{
    int64_t a = *reinterpret_cast<int64_t*>(rdx);
    int64_t b = *reinterpret_cast<int64_t*>(rcx);
    return (a - b) >> 3;
}
}   // namespace f4m_1408728f0

// @f4 0x140872900
namespace f4m_140872900 {
// src: reasoned name. A 0x28-byte item.
struct Item28 {
    char bytes[0x28];
};

// src: reasoned name. An array of 0x28-byte items (block at +0, count at +0x10).
struct Item28Array {
    Item28* data;       // 00
    uint32_t capacity;  // 08
    uint32_t pad0C;     // 0C
    uint32_t size;      // 10
};

// src: reasoned name (BSTArray<T>::back, one instance of the template). Returns the last item.
Item28* FUN_140872900(Item28Array* array)
{
    return &array->data[array->size - 1];
}
}   // namespace f4m_140872900

// @f4 0x140872920
namespace f4m_140872920 {
// Returns the bits of *value that are also set in mask.
unsigned int FUN_140872920(const unsigned int* value, unsigned int mask)
{
    return *value & mask;
}
}   // namespace f4m_140872920

// @f4 0x140872930
namespace f4m_140872930 {
// src: reasoned name. The fields this function touches.
struct Record_140872930 {
    char unk0[0x8];
    uint32_t bits;  // 8
};

// src: reasoned name. Returns the 3-bit field at bits 25-27.
uint32_t FUN_140872930(const Record_140872930* record)
{
    return (record->bits >> 25) & 7;
}
}   // namespace f4m_140872930

// @f4 0x140872940
namespace f4m_140872940 {
struct Object
{
    uint8_t pad0[0x18];
    int field;
};

Object* FUN_140879730();

int FUN_140872940()
{
    Object* obj = FUN_140879730();
    return obj->field;
}
}   // namespace f4m_140872940

// @f4 0x140872970
namespace f4m_140872970 {
// BSTScatterTableEntry<uint, BSTSmallArray<CombatDelegateBase,2>*>: one slot of the hash table.
struct UintBSTSmallArrayCombatDelegateBase2Entry {
    uint32_t key;
    void* value;
    UintBSTSmallArrayCombatDelegateBase2Entry* next;
};

// BSTScatterTableKernel for keys uint and values BSTSmallArray<CombatDelegateBase,2>*: the counts of a hash table.
struct UintBSTSmallArrayCombatDelegateBase2EntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintBSTSmallArrayCombatDelegateBase2Entry* GetNewEntry(UintBSTSmallArrayCombatDelegateBase2Entry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintBSTSmallArrayCombatDelegateBase2Entry* UintBSTSmallArrayCombatDelegateBase2EntryKernel::GetNewEntry(UintBSTSmallArrayCombatDelegateBase2Entry* entries)
{
    UintBSTSmallArrayCombatDelegateBase2Entry* entry = nullptr;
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
}   // namespace f4m_140872970

// @f4 0x1408729d0
namespace f4m_1408729d0 {
struct ScatterEntry
{
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t entryCount;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;

    ScatterEntry* FUN_1408729d0(ScatterEntry* entries);
};

ScatterEntry* ScatterTable::FUN_1408729d0(ScatterEntry* entries)
{
    ScatterEntry* entry = 0;
    if (freeCount)
    {
        const uint32_t mask = capacity - 1;
        do
        {
            freeHint = (freeHint - 1) & mask;
            ScatterEntry* candidate = &entries[freeHint];
            if (candidate->next == 0)
                entry = candidate;
        }
        while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_1408729d0

// @f4 0x140872a30
namespace f4m_140872a30 {
struct HashEntry_140872a30
{
    uint64_t value;     // 00
    HashEntry_140872a30* next;    // 08
};

struct HashTable_140872a30
{
    uint32_t unk00;       // 00
    uint32_t capacity;    // 04
    uint32_t freeCount;   // 08
    uint32_t freeOffset;  // 0C
};

// Finds an unused entry in the table's storage, scanning down from the last free slot.
HashEntry_140872a30* FUN_140872a30(HashTable_140872a30* table, HashEntry_140872a30* entries)
{
    HashEntry_140872a30* result = 0;
    if (table->freeCount != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeOffset = (table->freeOffset - 1) & mask;
            HashEntry_140872a30* entry = &entries[table->freeOffset];
            if (entry->next == 0) {
                result = entry;
            }
        } while (result == 0);
        --table->freeCount;
    }
    return result;
}
}   // namespace f4m_140872a30

// @f4 0x140872a80
namespace f4m_140872a80 {
struct ThreadState140872a80 {
    char pad000[0x138];
    void* current;  // 138
};

// The current thread's state object (thread-local).
extern __declspec(thread) ThreadState140872a80* DAT_146a8c8f0;

// The current thread's object at +0x138 of its state.
void* FUN_140872a80()
{
    return DAT_146a8c8f0->current;
}
}   // namespace f4m_140872a80
