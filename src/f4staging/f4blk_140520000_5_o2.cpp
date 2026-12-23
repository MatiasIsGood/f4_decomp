// src/f4staging/f4blk_140520000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSimpleList.h"
#include <string.h>
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"

// @f4 0x140525010
namespace f4m_140525010 {
struct SCRIPT_PARAMETER;
class TESObjectREFR;
class ScriptLocals;
class TESQuestStageItem;
class TESQuest;

class QuestName;
struct QuestNameMethods { char pad[0x40]; const char* (*get)(QuestName*); };
class QuestName { public: QuestNameMethods* methods; };
class TESQuest { public: char pad[0x28]; QuestName name; static void GetQuestLog(BSSimpleList<TESQuestStageItem*>*, TESQuest*, bool, bool, bool); };
class TESQuestStageItem { public: char pad[0x18]; TESQuest* quest; const char* GetLogEntry(const TESQuest*) const; };
class ConsoleLog { public: void PrintLine(const char*, ...); };
extern ConsoleLog* DAT_1458e0ae0;
extern const char DAT_142c9e720[], DAT_142c57b00[];
extern "C" void FUN_140549c70(BSSimpleList<TESQuestStageItem*>*);
class Script { public:
    static bool ParseParameters(const SCRIPT_PARAMETER*, const char*, unsigned&, TESObjectREFR*, TESObjectREFR*, Script*, ScriptLocals*, ...);
    static bool ShowQuestLogFunction(const SCRIPT_PARAMETER*, const char*, TESObjectREFR*, TESObjectREFR*, Script*, ScriptLocals*, float&, unsigned&);
};
// src: PC_PDB_2019 0x140525010
bool Script::ShowQuestLogFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float&, unsigned& auiOffset)
{
    int iShowCompleted = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &iShowCompleted)) return false;
    BSSimpleList<TESQuestStageItem*> questLog;
    questLog.m_item = 0;
    questLog.m_pkNext = 0;
    TESQuest::GetQuestLog(&questLog, 0, iShowCompleted != 0, false, false);
    BSSimpleList<TESQuestStageItem*>* pNode = &questLog;
    while (pNode && pNode->m_item)
    {
        TESQuestStageItem* pItem = pNode->m_item;
        pNode = pNode->m_pkNext;
        TESQuest* pQuest = pItem->quest;
        char message[260] = {};
        strncpy_s(message, pItem->GetLogEntry(pQuest), sizeof(message) - 1);
        DAT_1458e0ae0->PrintLine(DAT_142c9e720);
        ConsoleLog* pC = DAT_1458e0ae0;
        pC->PrintLine(DAT_142c57b00, pItem->quest->name.methods->get(&pItem->quest->name));
        DAT_1458e0ae0->PrintLine(DAT_142c57b00, message);
    }
    FUN_140549c70(&questLog);
    return true;
}
}   // namespace f4m_140525010

// @f4 0x140525180
namespace f4m_140525180 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// The in-game console's message log.
class ConsoleLog {
public:
    void FUN_141262e90(const char* format, ...);  // prints one formatted line to the console
};

extern ConsoleLog* DAT_1458e0ae0;  // the console log singleton
extern __declspec(thread) bool DAT_146a8c830;  // whether this thread echoes condition results to the console

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool FUN_1404e37d0(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

class TESQuest;

// The full-name component of a form (its virtual GetFullName is slot 8, vtable offset 0x40).
class ShowFullQuestLogFullName {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual const char* GetFullName();  // 8
};

// One quest log entry: its quest at +0x18.
struct ShowFullQuestLogEntry {
    char unk00[0x18];  // 00
    TESQuest* quest;   // 18
};

// A singly linked list of log entries (an item and the next node).
struct ShowFullQuestLogNode {
    ShowFullQuestLogEntry* item;  // 00
    ShowFullQuestLogNode* next;   // 08
};

// Fills the list with a quest's log entries.
void FUN_1405d7420(ShowFullQuestLogNode* list, TESQuest* quest, void* unk1, void* unk2, bool unk3);
const char* FUN_1405f93b0(ShowFullQuestLogEntry* entry, TESQuest* quest);  // an entry's log text
void FUN_140549c70(ShowFullQuestLogNode* list);                              // frees the list's nodes

// The quest's full-name component (+0x28).
inline ShowFullQuestLogFullName* QuestFullNameOf(TESQuest* quest)
{
    return reinterpret_cast<ShowFullQuestLogFullName*>(reinterpret_cast<char*>(quest) + 0x28);
}

// src: STRING "ShowFullQuestLog" in the console command table (its execute slot points here); named the way the modding
// community names command handlers (Cmd_<command>_Execute).
// Prints every log entry of a quest: a separator line, the quest's name and the entry's text.
bool Cmd_ShowFullQuestLog_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                  TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                  ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    TESQuest* quest = NULL;
    if (!FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &quest)) {
        return false;
    }
    ShowFullQuestLogNode list;
    list.item = NULL;
    list.next = NULL;
    FUN_1405d7420(&list, quest, NULL, NULL, false);
    for (ShowFullQuestLogNode* node = &list; node && node->item; ) {
        ShowFullQuestLogEntry* entry = node->item;
        node = node->next;
        TESQuest* owner = entry->quest;
        char text[260] = {};
        strncpy_s(text, FUN_1405f93b0(entry, owner), 259);
        DAT_1458e0ae0->FUN_141262e90("------------------------------------------------");
        ConsoleLog* console = DAT_1458e0ae0;
        console->FUN_141262e90("%s", QuestFullNameOf(entry->quest)->GetFullName());
        DAT_1458e0ae0->FUN_141262e90("%s", text);
    }
    FUN_140549c70(&list);
    return true;
}
}   // namespace f4m_140525180

// @f4 0x1405252f0
namespace f4m_1405252f0 {
class TESQuest;
class QuestTargetArray;
class TESObjectREFR;
struct SCRIPT_PARAMETER;

// One slot of the quest-target scatter table: the quest key, its target array and the next slot in the chain.
struct BSTScatterTableEntry
{
    TESQuest* pKey;              // 0x00
    QuestTargetArray* pValue;    // 0x08
    BSTScatterTableEntry* pNext; // 0x10
};

// Tests whether a scatter-table slot is empty.
static inline bool IsEmpty(const BSTScatterTableEntry* cur, const BSTScatterTableEntry* end)
{
    return cur < end && cur->pNext == nullptr;
}

// Spin lock guarding the player's quest target table.  src: PDB 1.10.155
struct GuardLock
{
    unsigned int uiOwningThread; // 0x00
    volatile long uiLockCount;   // 0x04
};

struct PlayerCharacter;

extern "C" void FUN_1400244d0(GuardLock* apLock, const char* apId); // BSSpinLock::Lock  // src: PDB 1.10.155
extern "C" int FUN_14054c1a0(struct ShowQuestTargetsFunctor* apSelf, TESQuest** apKey, QuestTargetArray* apValue); // ShowQuestTargetsFunctor::operator()  // src: PDB 1.10.155
extern "C" PlayerCharacter* DAT_145aa4388;                            // pPlayer  // src: PDB 1.10.155

struct ShowQuestTargetsFunctor
{
    char unused[1];

    int operator()(BSTScatterTableEntry* entry)
    {
        return FUN_14054c1a0(this, &entry->pKey, entry->pValue);
    }
};

// BSTHashMap<TESQuest *, QuestTargetArray *>: open-addressed table with chaining.
struct QuestTargetsMap
{
    char pad0[4];
    unsigned int uiSize;               // 0x04
    unsigned int uiFree;               // 0x08
    unsigned int uiLastFree;           // 0x0C
    BSTScatterTableEntry* pTerminator; // 0x10
    char pad18[8];
    BSTScatterTableEntry* pTable; // 0x20

    BSTScatterTableEntry* End() const
    {
        if (pTable)
            return pTable + uiSize;
        return nullptr;
    }

    __forceinline void ForEach(ShowQuestTargetsFunctor& show)
    {
        BSTScatterTableEntry* slots = pTable;
        BSTScatterTableEntry* current = nullptr;
        BSTScatterTableEntry* limit = nullptr;
        if (slots)
        {
            current = slots;
            limit = slots + uiSize;
            while (IsEmpty(current, limit))
                ++current;
        }
        BSTScatterTableEntry* end = End();

        int result = 1;
        while (current != end && result == 1)
        {
            result = show(current);
            do
                ++current;
            while (current < limit && current->pNext == nullptr);
        }
    }
};

struct PlayerCharacter
{
    char pad0[0x630];
    GuardLock QuestTargetLock; // 0x630
    char pad638[0x7f8 - 0x638];
    QuestTargetsMap QuestTargets; // 0x7F8
};

// Holds the lock across the enumeration.  src: PDB 1.10.155
struct QuestTargetAccess
{
    GuardLock* lock;

    void Enter(GuardLock& target)
    {
        lock = &target;
        FUN_1400244d0(lock, nullptr);
    }

    void Leave()
    {
        if (lock != nullptr)
        {
            long lockCount = lock->uiLockCount;
            if (lockCount - 1 == 0)
            {
                lock->uiOwningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange(&lock->uiLockCount, 0, lockCount);
            }
            else
            {
                _InterlockedDecrement(&lock->uiLockCount);
            }
        }
    }
};

// Enumerates the player's active quest targets and draws their markers.
bool FUN_1405252f0(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
                   TESObjectREFR* apRefObject, TESObjectREFR* apContainer)
{
    PlayerCharacter* player = DAT_145aa4388;
    QuestTargetAccess access;
    access.Enter(player->QuestTargetLock);

    ShowQuestTargetsFunctor showFunc;
    player->QuestTargets.ForEach(showFunc);

    access.Leave();
    return true;
}
}   // namespace f4m_1405252f0

// @f4 0x1405253f0
namespace f4m_1405253f0 {
class HandleRefObject
{
public:
	virtual ~HandleRefObject();
	virtual void DeleteThis();

	void DecRefHandle()
	{
		if ((_InterlockedDecrement(&refCount) & 0x3FF) == 0)
			DeleteThis();
	}

	long refCount;
};

struct TargetRef
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	HandleRefObject handle;
};

extern uint32_t DAT_1438cce04;

struct RefHandle
{
	RefHandle() : value(DAT_1438cce04) {}
	RefHandle(const RefHandle& other) : value(other.value) {}

	uint32_t value;
};

struct TargetLink
{
	void* first;
};

struct TargetItem
{
	uint8_t unk00[0x20];
	TargetLink* links;
	uint8_t unk28[0x8];
	uint32_t linkCount;
};

struct TargetList
{
	TargetItem** items;
	uint64_t capacity;
	uint32_t count;
};

extern void* DAT_145aa4388;
extern void* DAT_1458e0ae0;
extern const char DAT_142c9e9c8[];

bool FUN_1404e37d0(void* paramInfo, void* scriptData, void* opcodeOffset, void* thisObj, void* containingObj,
	void* script, void* locals, void** reference, int32_t* index);
bool FUN_140ea4cf0(void* manager, void** reference, TargetList** targets);
RefHandle* FUN_1405faf50(void* link, void* storage, bool create);
void FUN_14000ac90(RefHandle* handle, TargetRef** target);
void FUN_1404fdd60(void* manager, TargetRef* target, float x, float y, float z);
void FUN_141262e90(void* console, const char* format, ...);

// Console command: applies the manager's action to the reference's current target with the given index.
bool FUN_1405253f0(void* paramInfo, void* scriptData, void* thisObj, void* containingObj, void* script, void* locals,
	void* result, void* opcodeOffset)
{
	int32_t index = 1;
	void* reference = NULL;
	if (!FUN_1404e37d0(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, script, locals, &reference, &index))
		return false;
	if (!reference)
		return true;
	TargetList* targets;
	if (!FUN_140ea4cf0(DAT_145aa4388, &reference, &targets) || !targets || !targets->count)
	{
		FUN_141262e90(DAT_1458e0ae0, "No current targets");
		return true;
	}
	uint32_t count = targets->count;
	if (index <= 0 || index > static_cast<int32_t>(count))
	{
		FUN_141262e90(DAT_1458e0ae0, DAT_142c9e9c8, count);
		return true;
	}
	TargetItem* item = targets->items[static_cast<uint32_t>(index - 1)];
	uint32_t storage;
	RefHandle handle = (item->linkCount > 0 && item->links->first) ? *FUN_1405faf50(item->links->first, &storage, true)
		: RefHandle();
	TargetRef* target = NULL;
	FUN_14000ac90(&handle, &target);
	TargetRef* object = target;
	if (!object)
		return true;
	FUN_1404fdd60(DAT_145aa4388, object, 0.0f, 0.0f, 0.0f);
	object->handle.DecRefHandle();
	return true;
}
}   // namespace f4m_1405253f0

// @f4 0x1405255a0
namespace f4m_1405255a0 {
extern void* DAT_1458d0ac8;

void* FUN_14204c3f0();
void FUN_14204cb90(void*, void*, int);

bool FUN_1405255a0()
{
    void* value = DAT_1458d0ac8;
    FUN_14204cb90(value, FUN_14204c3f0(), 1);
    return true;
}
}   // namespace f4m_1405255a0

// @f4 0x1405255e0
namespace f4m_1405255e0 {
typedef void (*StoredCallback1)(uint64_t);
typedef void (*StoredCallback2)(uint64_t, uint64_t);
uint64_t FUN_140128cb0();
uint64_t FUN_140153690(uint64_t, uint32_t);
uint64_t FUN_1401322b0(uint64_t, uint64_t);
void FUN_14012e470(uint64_t, uint64_t, uint64_t);
void FUN_140130a20(uint64_t, uint64_t);
void FUN_1406514a0(uint64_t, uint64_t, uint8_t);

uint8_t FUN_1405255e0(void)

{
  int64_t *value1;
  int64_t value2;
  uint64_t value3;
  
  value2 = FUN_140128cb0();
  value1 = *(int64_t **)(value2 + 0x40);
  value2 = FUN_140153690((uint64_t)(value1),(uint32_t)(0xffffffff));
  if (value2 != 0) {
    value3 = FUN_1401322b0((uint64_t)(value2),(uint64_t)(0x4000));
    FUN_14012e470((uint64_t)(value3),(uint64_t)(0),(uint64_t)(0));
    FUN_140130a20((uint64_t)(value3),(uint64_t)(value1));
    (*reinterpret_cast<const StoredCallback1*>((*value1 + 0x40)))((uint64_t)(value1));
    (*reinterpret_cast<const StoredCallback2*>((*value1 + 0x48)))((uint64_t)(value1), (uint64_t)(value3));
    value3 = FUN_140128cb0();
    FUN_1406514a0((uint64_t)(value3),(uint64_t)(value1),(uint8_t)(1));
  }
  return 1;
}
}   // namespace f4m_1405255e0

// @f4 0x140525670
namespace f4m_140525670 {
typedef void (*StoredCallback1)(uint64_t);
typedef void (*StoredCallback2)(uint64_t, uint64_t);
uint64_t FUN_140128cb0();
uint64_t FUN_140153690(uint64_t, uint32_t);
uint64_t FUN_1401322b0(uint64_t, uint64_t);
void FUN_14012e470(uint64_t, uint64_t, uint64_t);
void FUN_140130a20(uint64_t, uint64_t);

uint8_t FUN_140525670(void)

{
  int64_t *value1;
  int64_t value2;
  uint64_t value3;
  
  value2 = FUN_140128cb0();
  value1 = *(int64_t **)(value2 + 0x48);
  value2 = FUN_140153690((uint64_t)(value1),(uint32_t)(0xffffffff));
  if (value2 != 0) {
    value3 = FUN_1401322b0((uint64_t)(value2),(uint64_t)(0x4000));
    FUN_14012e470((uint64_t)(value3),(uint64_t)(0),(uint64_t)(0));
    FUN_140130a20((uint64_t)(value3),(uint64_t)(value1));
    (*reinterpret_cast<const StoredCallback1*>((*value1 + 0x40)))((uint64_t)(value1));
    (*reinterpret_cast<const StoredCallback2*>((*value1 + 0x48)))((uint64_t)(value1), (uint64_t)(value3));
  }
  return 1;
}
}   // namespace f4m_140525670

// @f4 0x1405256f0
namespace f4m_1405256f0 {
// Always true (a trivial override).
bool FUN_1405256f0()
{
    return true;
}
}   // namespace f4m_1405256f0

// @f4 0x140525700
namespace f4m_140525700 {
// Always true (a trivial override).
bool FUN_140525700()
{
    return true;
}
}   // namespace f4m_140525700

// @f4 0x140525710
namespace f4m_140525710 {
struct SCRIPT_PARAMETER;
class ScriptLocals;
class TESObjectREFR;

// The player.  src: PC_PDB_2019 PlayerCharacter (byCharGenFlag at 0xcf2)
class PlayerCharacter {
public:
    enum {
        CHARGEN_WAITING_DISABLED = 1,
        CHARGEN_ACTIVATION_MESSAGE = 2,
        CHARGEN_SAVING_DISABLED = 4
    };

    void SetCharGenFlags(bool abWaitingDisabled, bool abActivationMessageEnabled, bool abSavingDisabled)
    {
        if (abWaitingDisabled) {
            byCharGenFlag |= CHARGEN_WAITING_DISABLED;
        } else {
            byCharGenFlag &= ~CHARGEN_WAITING_DISABLED;
        }
        if (abActivationMessageEnabled) {
            byCharGenFlag |= CHARGEN_ACTIVATION_MESSAGE;
        } else {
            byCharGenFlag &= ~CHARGEN_ACTIVATION_MESSAGE;
        }
        if (abSavingDisabled) {
            byCharGenFlag |= CHARGEN_SAVING_DISABLED;
        } else {
            byCharGenFlag &= ~CHARGEN_SAVING_DISABLED;
        }
    }

    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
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
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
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
    uint64_t unk2a0;
    uint64_t unk2a8;
    uint64_t unk2b0;
    uint64_t unk2b8;
    uint64_t unk2c0;
    uint64_t unk2c8;
    uint64_t unk2d0;
    uint64_t unk2d8;
    uint64_t unk2e0;
    uint64_t unk2e8;
    uint64_t unk2f0;
    uint64_t unk2f8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    uint64_t unk3a0;
    uint64_t unk3a8;
    uint64_t unk3b0;
    uint64_t unk3b8;
    uint64_t unk3c0;
    uint64_t unk3c8;
    uint64_t unk3d0;
    uint64_t unk3d8;
    uint64_t unk3e0;
    uint64_t unk3e8;
    uint64_t unk3f0;
    uint64_t unk3f8;
    uint64_t unk400;
    uint64_t unk408;
    uint64_t unk410;
    uint64_t unk418;
    uint64_t unk420;
    uint64_t unk428;
    uint64_t unk430;
    uint64_t unk438;
    uint64_t unk440;
    uint64_t unk448;
    uint64_t unk450;
    uint64_t unk458;
    uint64_t unk460;
    uint64_t unk468;
    uint64_t unk470;
    uint64_t unk478;
    uint64_t unk480;
    uint64_t unk488;
    uint64_t unk490;
    uint64_t unk498;
    uint64_t unk4a0;
    uint64_t unk4a8;
    uint64_t unk4b0;
    uint64_t unk4b8;
    uint64_t unk4c0;
    uint64_t unk4c8;
    uint64_t unk4d0;
    uint64_t unk4d8;
    uint64_t unk4e0;
    uint64_t unk4e8;
    uint64_t unk4f0;
    uint64_t unk4f8;
    uint64_t unk500;
    uint64_t unk508;
    uint64_t unk510;
    uint64_t unk518;
    uint64_t unk520;
    uint64_t unk528;
    uint64_t unk530;
    uint64_t unk538;
    uint64_t unk540;
    uint64_t unk548;
    uint64_t unk550;
    uint64_t unk558;
    uint64_t unk560;
    uint64_t unk568;
    uint64_t unk570;
    uint64_t unk578;
    uint64_t unk580;
    uint64_t unk588;
    uint64_t unk590;
    uint64_t unk598;
    uint64_t unk5a0;
    uint64_t unk5a8;
    uint64_t unk5b0;
    uint64_t unk5b8;
    uint64_t unk5c0;
    uint64_t unk5c8;
    uint64_t unk5d0;
    uint64_t unk5d8;
    uint64_t unk5e0;
    uint64_t unk5e8;
    uint64_t unk5f0;
    uint64_t unk5f8;
    uint64_t unk600;
    uint64_t unk608;
    uint64_t unk610;
    uint64_t unk618;
    uint64_t unk620;
    uint64_t unk628;
    uint64_t unk630;
    uint64_t unk638;
    uint64_t unk640;
    uint64_t unk648;
    uint64_t unk650;
    uint64_t unk658;
    uint64_t unk660;
    uint64_t unk668;
    uint64_t unk670;
    uint64_t unk678;
    uint64_t unk680;
    uint64_t unk688;
    uint64_t unk690;
    uint64_t unk698;
    uint64_t unk6a0;
    uint64_t unk6a8;
    uint64_t unk6b0;
    uint64_t unk6b8;
    uint64_t unk6c0;
    uint64_t unk6c8;
    uint64_t unk6d0;
    uint64_t unk6d8;
    uint64_t unk6e0;
    uint64_t unk6e8;
    uint64_t unk6f0;
    uint64_t unk6f8;
    uint64_t unk700;
    uint64_t unk708;
    uint64_t unk710;
    uint64_t unk718;
    uint64_t unk720;
    uint64_t unk728;
    uint64_t unk730;
    uint64_t unk738;
    uint64_t unk740;
    uint64_t unk748;
    uint64_t unk750;
    uint64_t unk758;
    uint64_t unk760;
    uint64_t unk768;
    uint64_t unk770;
    uint64_t unk778;
    uint64_t unk780;
    uint64_t unk788;
    uint64_t unk790;
    uint64_t unk798;
    uint64_t unk7a0;
    uint64_t unk7a8;
    uint64_t unk7b0;
    uint64_t unk7b8;
    uint64_t unk7c0;
    uint64_t unk7c8;
    uint64_t unk7d0;
    uint64_t unk7d8;
    uint64_t unk7e0;
    uint64_t unk7e8;
    uint64_t unk7f0;
    uint64_t unk7f8;
    uint64_t unk800;
    uint64_t unk808;
    uint64_t unk810;
    uint64_t unk818;
    uint64_t unk820;
    uint64_t unk828;
    uint64_t unk830;
    uint64_t unk838;
    uint64_t unk840;
    uint64_t unk848;
    uint64_t unk850;
    uint64_t unk858;
    uint64_t unk860;
    uint64_t unk868;
    uint64_t unk870;
    uint64_t unk878;
    uint64_t unk880;
    uint64_t unk888;
    uint64_t unk890;
    uint64_t unk898;
    uint64_t unk8a0;
    uint64_t unk8a8;
    uint64_t unk8b0;
    uint64_t unk8b8;
    uint64_t unk8c0;
    uint64_t unk8c8;
    uint64_t unk8d0;
    uint64_t unk8d8;
    uint64_t unk8e0;
    uint64_t unk8e8;
    uint64_t unk8f0;
    uint64_t unk8f8;
    uint64_t unk900;
    uint64_t unk908;
    uint64_t unk910;
    uint64_t unk918;
    uint64_t unk920;
    uint64_t unk928;
    uint64_t unk930;
    uint64_t unk938;
    uint64_t unk940;
    uint64_t unk948;
    uint64_t unk950;
    uint64_t unk958;
    uint64_t unk960;
    uint64_t unk968;
    uint64_t unk970;
    uint64_t unk978;
    uint64_t unk980;
    uint64_t unk988;
    uint64_t unk990;
    uint64_t unk998;
    uint64_t unk9a0;
    uint64_t unk9a8;
    uint64_t unk9b0;
    uint64_t unk9b8;
    uint64_t unk9c0;
    uint64_t unk9c8;
    uint64_t unk9d0;
    uint64_t unk9d8;
    uint64_t unk9e0;
    uint64_t unk9e8;
    uint64_t unk9f0;
    uint64_t unk9f8;
    uint64_t unka00;
    uint64_t unka08;
    uint64_t unka10;
    uint64_t unka18;
    uint64_t unka20;
    uint64_t unka28;
    uint64_t unka30;
    uint64_t unka38;
    uint64_t unka40;
    uint64_t unka48;
    uint64_t unka50;
    uint64_t unka58;
    uint64_t unka60;
    uint64_t unka68;
    uint64_t unka70;
    uint64_t unka78;
    uint64_t unka80;
    uint64_t unka88;
    uint64_t unka90;
    uint64_t unka98;
    uint64_t unkaa0;
    uint64_t unkaa8;
    uint64_t unkab0;
    uint64_t unkab8;
    uint64_t unkac0;
    uint64_t unkac8;
    uint64_t unkad0;
    uint64_t unkad8;
    uint64_t unkae0;
    uint64_t unkae8;
    uint64_t unkaf0;
    uint64_t unkaf8;
    uint64_t unkb00;
    uint64_t unkb08;
    uint64_t unkb10;
    uint64_t unkb18;
    uint64_t unkb20;
    uint64_t unkb28;
    uint64_t unkb30;
    uint64_t unkb38;
    uint64_t unkb40;
    uint64_t unkb48;
    uint64_t unkb50;
    uint64_t unkb58;
    uint64_t unkb60;
    uint64_t unkb68;
    uint64_t unkb70;
    uint64_t unkb78;
    uint64_t unkb80;
    uint64_t unkb88;
    uint64_t unkb90;
    uint64_t unkb98;
    uint64_t unkba0;
    uint64_t unkba8;
    uint64_t unkbb0;
    uint64_t unkbb8;
    uint64_t unkbc0;
    uint64_t unkbc8;
    uint64_t unkbd0;
    uint64_t unkbd8;
    uint64_t unkbe0;
    uint64_t unkbe8;
    uint64_t unkbf0;
    uint64_t unkbf8;
    uint64_t unkc00;
    uint64_t unkc08;
    uint64_t unkc10;
    uint64_t unkc18;
    uint64_t unkc20;
    uint64_t unkc28;
    uint64_t unkc30;
    uint64_t unkc38;
    uint64_t unkc40;
    uint64_t unkc48;
    uint64_t unkc50;
    uint64_t unkc58;
    uint64_t unkc60;
    uint64_t unkc68;
    uint64_t unkc70;
    uint64_t unkc78;
    uint64_t unkc80;
    uint64_t unkc88;
    uint64_t unkc90;
    uint64_t unkc98;
    uint64_t unkca0;
    uint64_t unkca8;
    uint64_t unkcb0;
    uint64_t unkcb8;
    uint64_t unkcc0;
    uint64_t unkcc8;
    uint64_t unkcd0;
    uint64_t unkcd8;
    uint64_t unkce0;
    uint64_t unkce8;
    char cMurder;
    uint8_t _PerkCount;
    uint8_t byCharGenFlag;
};

extern PlayerCharacter* DAT_145aa4388;

// A script.  src: PC_PDB_2019 Script, f4decomp_symbols.json
class Script {
public:
    static bool ParseParameters(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, uint32_t& auiOffset, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, ...);
    static bool SetInChargenFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset);
};

// src: PC_PDB_2019 0x140525710
bool Script::SetInChargenFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset)
{
    int32_t iwaitingDisabled = 0;
    int32_t iactivationMessageEnabled = 0;
    int32_t isavingDisabled = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &iwaitingDisabled, &iactivationMessageEnabled, &isavingDisabled)) {
        return false;
    }
    DAT_145aa4388->SetCharGenFlags(iwaitingDisabled != 0, iactivationMessageEnabled != 0, isavingDisabled != 0);
    return true;
}
}   // namespace f4m_140525710

// @f4 0x1405257d0
namespace f4m_1405257d0 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// The in-game console's message log.
class ConsoleLog {
public:
    void FUN_141262e90(const char* format, ...);  // prints one formatted line to the console
};

extern ConsoleLog* DAT_1458e0ae0;  // the console log singleton

// src: reasoned name (public modding-community class name). The water system; only its enabled flag is
// needed here.
class TESWaterSystem {
public:
    bool FUN_1407e01e0();                              // turns the water system on
    bool FUN_1407e0260(bool unk1, bool unk2);  // turns the water system off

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
    bool enabled;  // A8
};

extern TESWaterSystem* DAT_1458d0ab0;  // the water system

// src: STRING "ToggleWaterSystem" (short name "TWS", help "Toggles the water system"), opcode 0x1a5; this is the
// command's execute function, named the way the modding community names command handlers
// (Cmd_<command>_Execute).
// Turns the water system off when it is on and on when it is off, saying which on the console.
bool Cmd_ToggleWaterSystem_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                   ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    if (DAT_1458d0ab0->enabled) {
        DAT_1458e0ae0->FUN_141262e90("Water System Off");
        return DAT_1458d0ab0->FUN_1407e0260(true, false);
    }
    DAT_1458e0ae0->FUN_141262e90("Water System On");
    return DAT_1458d0ab0->FUN_1407e01e0();
}
}   // namespace f4m_1405257d0

// @f4 0x140525830
namespace f4m_140525830 {
extern uint64_t DAT_1458d0ab0;

uint8_t FUN_140525830()
{
    const uint64_t value1 = DAT_1458d0ab0;
    const uint8_t value2 = *reinterpret_cast<const uint8_t*>(value1 + 0xa8);
    if (value2 == 0) {
        return 1;
    }
    *reinterpret_cast<uint8_t*>(value1 + 0xbd) = 1;
    return 1;
}
}   // namespace f4m_140525830

// @f4 0x140525850
namespace f4m_140525850 {
// Always true (a trivial override).
bool FUN_140525850()
{
    return true;
}
}   // namespace f4m_140525850

// @f4 0x140525860
namespace f4m_140525860 {
// Always true (a trivial override).
bool FUN_140525860()
{
    return true;
}
}   // namespace f4m_140525860

// @f4 0x140525870
namespace f4m_140525870 {
// Always true (a trivial override).
bool FUN_140525870()
{
    return true;
}
}   // namespace f4m_140525870

// @f4 0x140525880
namespace f4m_140525880 {
struct ScriptParameter;
struct Script;
struct ScriptLocals;
struct ObjectReference;
struct GameState;

extern GameState* DAT_145aa4288;

bool FUN_1404e37d0(const ScriptParameter* parameters, const uint8_t* bytecode,
                  uint32_t* cursor, ObjectReference* subject, ObjectReference* target,
                  Script* script, ScriptLocals* locals, ...);
void FUN_1400f8fd0(GameState* state, uint32_t commandValue);

bool FUN_140525880(const ScriptParameter* parameters, const uint8_t* bytecode,
                   ObjectReference* subject, ObjectReference* target, Script* script,
                   ScriptLocals* locals, float* result, uint32_t* cursor)
{
    uint32_t commandValue = 0;
    if (!FUN_1404e37d0(parameters, bytecode, cursor, subject, target, script, locals,
                        &commandValue))
        return false;

    FUN_1400f8fd0(DAT_145aa4288, commandValue);
    return true;
}
}   // namespace f4m_140525880

// @f4 0x1405258f0
namespace f4m_1405258f0 {
// A BSTArray of pointers, walked from the first item to the last.  src: modding community (CommonLibF4); layout src:
// shared header
template <class T>
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    T** begin() { return empty() ? 0 : static_cast<T**>(data); }
    T** end() { return empty() ? 0 : static_cast<T**>(data) + size; }
};

// A form.  src: RTTI
class TESForm;
// A reference.  src: RTTI
class TESObjectREFR;
// A console command parameter.  src: modding community (Buffout 4 PDB)
struct SCRIPT_PARAMETER;
// The local variables of a running script.  src: modding community (Buffout 4 PDB)
class ScriptLocals;

// The console's output.  src: modding community (Buffout 4 PDB)
class ConsoleLog {
public:
    // ConsoleLog::PrintLine  // src: modding community (Buffout 4 PDB)
    void FUN_141262e90(const char* format, ...);
};

// The console's output.  src: reasoned
extern ConsoleLog* DAT_1458e0ae0;

// Holds every form the game loaded.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct TESDataHandler {
    uint8_t pad000[0x7e8];  // src: reasoned (the quests start at 0x7e8)
    PointerArray<TESForm> forms;
};

// The data handler.  src: reasoned
extern TESDataHandler* DAT_1458cf080;

// A console script.  src: RTTI
class Script {
public:
    // Script::StartAllQuests  // src: modding community (Buffout 4 PDB)
    static bool StartAllQuests(SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* thisObject,
                       TESObjectREFR* containingObject, Script* script, ScriptLocals* locals, float& result,
                       uint32_t& offset);
};

// Starts one quest (a function of an unnamed namespace); 0 stops the walk.  src: modding community (Buffout 4 PDB)
int32_t FUN_140535660(TESForm* quest);

// Whether the console prints the results of its commands on this thread.  src: reasoned
extern __declspec(thread) bool DAT_146a8c830;

// The console command that starts every quest.
bool Script::StartAllQuests(SCRIPT_PARAMETER*, const char*, TESObjectREFR*, TESObjectREFR*, Script*, ScriptLocals*,
                            float&, uint32_t&)
{
    for (TESForm* quest : DAT_1458cf080->forms) {
        if (quest && !FUN_140535660(quest)) {
            break;
        }
    }
    if (DAT_146a8c830) {
        DAT_1458e0ae0->FUN_141262e90("All Quests Enabled.");
    }
    return true;
}
}   // namespace f4m_1405258f0

// @f4 0x140525980
namespace f4m_140525980 {
struct ScriptArray {
    void** base;
    uint8_t pad[8];
    uint32_t count;
    uint32_t capacity;
};

struct ScriptOwner {
    uint8_t pad0[0x7e8];
    ScriptArray scripts;
};

struct ScriptRef {
    void* vtbl;
    void* field08;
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
    void* field60;
    void* field68;
    void* field70;
    void* field78;
    void* field80;
    void* field88;
    void* field90;
    void* field98;
    void* fielda0;
    void* fielda8;
    void* fieldb0;
    void* fieldb8;
    void* fieldc0;
    void* fieldc8;
    void* fieldd0;
    void* fieldd8;
    void* fielde0;
    void* fielde8;
    void* fieldf0;
    void* fieldf8;
    void* field100;
    void* field108;
    void* field110;
    void* field118;
    void* field120;
    void* field128;
    void* field130;
    void* field138;
    void* field140;
    void* field148;
    void* field150;
    void* field158;
    void* field160;
    void* field168;
    void* field170;
    void* field178;
    void* field180;
    void* field188;
    void* field190;
    void* field198;
    void* field1a0;
    void* field1a8;
    void* field1b0;
    void* field1b8;
    void* field1c0;
    void* field1c8;
    void* field1d0;
};

extern __declspec(thread) bool DAT_146a8c830;
extern ScriptOwner* DAT_1458cf080;
extern void* DAT_1458e0ae0;

bool FUN_1404e5110();
void FUN_1404e5100(bool enable);
int FUN_140535690(void* script);
void FUN_141262e90(void* log, const char* format, ...);

bool FUN_140525980(void* a, void* b, void* c)
{
    bool saved = FUN_1404e5110();
    FUN_1404e5100(false);
    ScriptArray* arr = &DAT_1458cf080->scripts;
    void** it = 0;
    if (arr->count)
        it = arr->base;
    void** end = 0;
    if (arr->count)
        end = arr->base + arr->count;
    for (; it != end; ++it) {
        if (*it) {
            if (!FUN_140535690(*it))
                break;
        }
    }
    FUN_1404e5100(saved);
    if (DAT_146a8c830)
        FUN_141262e90(DAT_1458e0ae0, "All Quest Stages Completed.");
    return true;
}
}   // namespace f4m_140525980

// @f4 0x140525a40
namespace f4m_140525a40 {
extern bool DAT_1436da580;
extern __declspec(thread) bool DAT_146a8c830;
extern void* DAT_1458e0ae0;

void FUN_141262e90(void* log, const char* format, ...);

// Toggles the map's fog of war and, when console output is on for this thread, reports the new state.
// src: New Vegas twin (Script_ToggleFogOfWar, 0x005d4510)
bool Script_ToggleFogOfWar()
{
    DAT_1436da580 = !DAT_1436da580;
    if (DAT_146a8c830) {
        FUN_141262e90(DAT_1458e0ae0, "Fog of war - %s.", !DAT_1436da580 ? "DISABLED" : "ENABLED");
    }
    return true;
}
}   // namespace f4m_140525a40

// @f4 0x140525ab0
namespace f4m_140525ab0 {
// Always true (a trivial override).
bool FUN_140525ab0()
{
    return true;
}
}   // namespace f4m_140525ab0

// @f4 0x140525ac0
namespace f4m_140525ac0 {
// Always true (a trivial override).
bool FUN_140525ac0()
{
    return true;
}
}   // namespace f4m_140525ac0

// @f4 0x140525ad0
namespace f4m_140525ad0 {
struct ScriptParameter;
struct Script;
struct ScriptLocals;
struct ScriptReference;

uint8_t FUN_1404e37d0(const ScriptParameter* parameters, const uint8_t* bytecode,
                      uint32_t* offset, ScriptReference* callingReference,
                      ScriptReference* containingReference, Script* script,
                      ScriptLocals* locals, ...);

bool FUN_140525ad0(const ScriptParameter* parameters, const uint8_t* bytecode,
                   ScriptReference* callingReference, ScriptReference* containingReference,
                   Script* script, ScriptLocals* locals, void* result, uint32_t* offset)
{
    float argument = 0.0f;
    return FUN_1404e37d0(parameters, bytecode, offset, callingReference,
                         containingReference, script, locals, &argument) != 0;
}
}   // namespace f4m_140525ad0

// @f4 0x140525b30
namespace f4m_140525b30 {
// src: reasoned name

void FUN_142869a30();

bool FUN_140525b30()
{
    FUN_142869a30();
    return 1;
}
}   // namespace f4m_140525b30

// @f4 0x140525b50
namespace f4m_140525b50 {
// Always true (a trivial override).
bool FUN_140525b50()
{
    return true;
}
}   // namespace f4m_140525b50

// @f4 0x140525b60
namespace f4m_140525b60 {
// Always true (a trivial override).
bool FUN_140525b60()
{
    return true;
}
}   // namespace f4m_140525b60

// @f4 0x140525b70
namespace f4m_140525b70 {
// Always true (a trivial override).
bool FUN_140525b70()
{
    return true;
}
}   // namespace f4m_140525b70

// @f4 0x140525b80
namespace f4m_140525b80 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// The in-game console's message log.
class ConsoleLog {
public:
    void FUN_141262e90(const char* format, ...);  // prints one formatted line to the console
};

extern ConsoleLog* DAT_1458e0ae0;  // the console log singleton
extern __declspec(thread) bool DAT_146a8c830;  // whether this thread echoes condition results to the console

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool FUN_1404e37d0(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

extern void* DAT_1458cf080;  // the manager that owns open script files

void* FUN_140115390(void* manager, const char* fileName);  // finds an open file by name
void FUN_14012e8b0(void* file, bool unk);                  // closes the file

// src: STRING "CloseFile" in the console command table (its execute slot points here); named the way the modding
// community names command handlers (Cmd_<command>_Execute).
// Closes the open file with the given name; the manager's byte at +0x100D is set while it closes.
bool Cmd_CloseFile_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                           TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                           ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    char fileName[512];
    fileName[0] = '\0';
    if (!FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, fileName)) {
        return false;
    }
    if (fileName[0]) {
        void* file = FUN_140115390(DAT_1458cf080, fileName);
        if (file) {
            static_cast<uint8_t*>(DAT_1458cf080)[0x100D] = 1;
            FUN_14012e8b0(file, false);
            static_cast<uint8_t*>(DAT_1458cf080)[0x100D] = 0;
            if (DAT_146a8c830) {
                DAT_1458e0ae0->FUN_141262e90("Closed file '%s'.", fileName);
                return true;
            }
        } else if (DAT_146a8c830) {
            DAT_1458e0ae0->FUN_141262e90("ERR: Could not find file '%s'.", fileName);
            return true;
        }
    } else if (DAT_146a8c830) {
        DAT_1458e0ae0->FUN_141262e90("ERR: No Filename.");
    }
    return true;
}
}   // namespace f4m_140525b80

// @f4 0x140525ce0
namespace f4m_140525ce0 {
extern void* DAT_1458e0ae0;
extern __declspec(thread) bool DAT_146a8c830;

void FUN_141262e90(void*, const char*);
bool FUN_1404e37d0(void*, void*, void*, void*, void*, void*, void*, void*);

bool FUN_140525ce0(void* a, void* b, void* c, void* d, void* e, void* f, void* g, void* h)
{
    float value = 0.0f;
    if (!FUN_1404e37d0(a, b, h, c, d, e, f, &value))
    {
        return false;
    }
    if (DAT_146a8c830)
    {
        FUN_141262e90(DAT_1458e0ae0, "Depth of field is not currently configurable.");
    }
    return true;
}
}   // namespace f4m_140525ce0

// @f4 0x140525d70
namespace f4m_140525d70 {
// src: F03 script extraction reference; target diagnostic Mesh LOD level override.
extern bool FUN_1404e37d0(void*,void*,unsigned*,void*,void*,void*,void*,...);extern __declspec(thread) unsigned char DAT_146a8c830;extern unsigned char DAT_1438c50c4;extern void* DAT_1458e0ae0;void FUN_141262e90(void*,const char*,...);
bool FUN_140525d70(void* params,void* data,void* object,void* containing,void* script,void* events,double* result,unsigned* offset){float value=0;if(!FUN_1404e37d0(params,data,offset,object,containing,script,events,&value))return false;DAT_1438c50c4=(unsigned char)value;if(DAT_146a8c830)FUN_141262e90(DAT_1458e0ae0,"Mesh LOD level override set to %u",DAT_1438c50c4);return true;}
}   // namespace f4m_140525d70

// @f4 0x140525e10
namespace f4m_140525e10 {
struct SCRIPT_PARAMETER;
class TESObjectREFR;
class ScriptLocals;

class Script
{
public:
    static bool ParseParameters(const SCRIPT_PARAMETER* a_paramInfo, const char* a_scriptData, uint32_t& a_opcodeOffset,
                                TESObjectREFR* a_thisObj, TESObjectREFR* a_containingObj, Script* a_scriptObj,
                                ScriptLocals* a_locals, ...);
    static bool DebugCombatFunction(const SCRIPT_PARAMETER* a_paramInfo, const char* a_scriptData,
                                    TESObjectREFR* a_thisObj, TESObjectREFR* a_containingObj, Script* a_scriptObj,
                                    ScriptLocals* a_locals, float& a_result, uint32_t& a_opcodeOffset);
};

// src: reasoned name
struct UnkDebugOutput
{
    uint64_t unk00;  // 00
};

extern UnkDebugOutput* DAT_1459da200;
extern UnkDebugOutput DAT_1459da260;

// src: PC_PDB_2019 0x140525e10
bool Script::DebugCombatFunction(const SCRIPT_PARAMETER* a_paramInfo, const char* a_scriptData,
                                 TESObjectREFR* a_thisObj, TESObjectREFR* a_containingObj, Script* a_scriptObj,
                                 ScriptLocals* a_locals, float& a_result, uint32_t& a_opcodeOffset)
{
    char args[10][512] = {};
    if (!ParseParameters(a_paramInfo, a_scriptData, a_opcodeOffset, a_thisObj, a_containingObj, a_scriptObj,
                         a_locals, args[0], args[1], args[2], args[3], args[4], args[5], args[6], args[7], args[8],
                         args[9])) {
        return false;
    }

    char text[512] = "";
    for (auto& entry : args) {
        const char* arg = entry;
        strcat_s(text, (arg && text[0]) ? " " : "");
        strcat_s(text, arg ? arg : "");
    }

    UnkDebugOutput* output = DAT_1459da200;
    if (!output) {
        output = &DAT_1459da260;
    }
    DAT_1459da200 = output;
    return true;
}
}   // namespace f4m_140525e10

// @f4 0x140525fe0
namespace f4m_140525fe0 {
struct SCRIPT_PARAMETER;
class TESObjectREFR;
class ScriptLocals;

// A script.  src: PC_PDB_2019 Script, f4decomp_symbols.json
class Script {
public:
    static bool ParseParameters(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, uint32_t& auiOffset, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, ...);
    static bool ToggleCombatDebugFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset);
};

// An empty string.
extern const char DAT_142c4bb83[];

// The combat debug display, a singleton kept in a static buffer.
class Unknown140525fe0CombatDebug {
public:
    static Unknown140525fe0CombatDebug* GetSingleton();
};

extern Unknown140525fe0CombatDebug* DAT_1459da200;
extern Unknown140525fe0CombatDebug DAT_1459da260;

inline Unknown140525fe0CombatDebug* Unknown140525fe0CombatDebug::GetSingleton()
{
    if (!DAT_1459da200) {
        DAT_1459da200 = &DAT_1459da260;
    }
    return DAT_1459da200;
}

// src: PC_PDB_2019 0x140525fe0
bool Script::ToggleCombatDebugFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset)
{
    char buffer[512];
    strcpy(buffer, DAT_142c4bb83);
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, buffer)) {
        return false;
    }
    Unknown140525fe0CombatDebug* pdebug = Unknown140525fe0CombatDebug::GetSingleton();
    return true;
}
}   // namespace f4m_140525fe0
