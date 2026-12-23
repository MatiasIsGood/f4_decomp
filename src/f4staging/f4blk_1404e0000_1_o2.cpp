// src/f4staging/f4blk_1404e0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSSimpleList.h"
#include <stdint.h>
#include <string.h>
#include "BSSpinLock.h"

// @f4 0x1404e10a0
namespace f4m_1404e10a0 {
struct Data
{
    uint8_t unknown000[0x18];
    uint32_t unknown018;
};

struct ListNode
{
    Data* unknown000;
    ListNode* unknown008;
};

struct Node
{
    uint8_t unknown000[0x60];
    ListNode unknown060;
};

struct Object
{
    Node* unknown000;
};

bool FUN_1404e10a0(Object* object, uint32_t value)
{
    Node* node = object->unknown000;
    if (node == nullptr)
        return false;
    ListNode* current = &node->unknown060;
    while (current != nullptr)
    {
        Data* data = current->unknown000;
        if (data == nullptr)
            return false;
        if (data->unknown018 == value)
            return true;
        current = current->unknown008;
    }
    return false;
}
}   // namespace f4m_1404e10a0

// @f4 0x1404e1320
namespace f4m_1404e1320 {
class TESForm;
class TESObjectREFR;
class Script;

// src: symbol map (MemoryManager::UpdateInitState)
void FUN_141b0f450(MemoryManager* instance, uint32_t* state);
extern MemoryManager DAT_1438cc980;     // the memory manager singleton
extern uint32_t DAT_1438cce00;          // its initialization state (2 = ready)

__forceinline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

// src: PC_PDB_2019 (BGSLoadGameBuffer)
class BGSLoadGameBuffer
{
public:
    // src: symbol map (BGSLoadGameBuffer::LoadDataEndian)
    void FUN_140d06e20(void* data, uint32_t size, uint32_t elementSize);
    // src: symbol map (BGSLoadGameBuffer::LoadVariableSizedValue)
    uint32_t FUN_140d06dc0();
    // src: symbol map (BGSLoadGameBuffer::LoadFormID)
    bool FUN_140d06bc0(uint32_t& formID);

    uint8_t pad00[0x28];
};

// src: PC_PDB_2019 (BGSLoadFormData)
class BGSLoadFormData
{
public:
    // src: symbol map (BGSLoadFormData::GetReference)
    TESObjectREFR* FUN_140d06470();

    uint8_t pad00[0x28];
};

// src: PC_PDB_2019 (BGSLoadFormBuffer)
class BGSLoadFormBuffer : public BGSLoadGameBuffer, public BGSLoadFormData
{
};

// src: PC_PDB_2019 (SCRIPT_LOCAL)
struct SCRIPT_LOCAL
{
    uint32_t uiID;      // 00
    float fValue;       // 04
    bool bIsInteger;    // 08
};

// src: PC_PDB_2019 (ACTION_OBJECT)
struct ACTION_OBJECT
{
    TESForm* pForm;     // 00
    uint32_t uiFlags;   // 08
};

// src: PC_PDB_2019 (SCRIPT_EFFECT_DATA)
struct SCRIPT_EFFECT_DATA
{
    bool bEffectStart;  // 00
    bool bEffectFinish; // 01
    uint8_t pad02[2];
    float fSecondsElapsed;  // 04
};

class ScriptLocals;

// src: reasoned name (the cached variable lookup of the running script: owner, variable, and its index)
struct ScriptVariableCacheEntry
{
    uint8_t pad00[0x18];
    uint32_t uiID;      // 18
};
extern __declspec(thread) void* DAT_146a8c838;
extern __declspec(thread) uint32_t DAT_146a8c844;
extern __declspec(thread) ScriptVariableCacheEntry* DAT_146a8c848;
extern __declspec(thread) ScriptLocals* DAT_146a8c858;

// src: PC_PDB_2019 (ScriptRunManager)
class ScriptRunManager
{
public:
    // src: symbol map (ScriptRunManager::Instance)
    static ScriptRunManager* FUN_140557580();
    // src: symbol map (ScriptRunManager::InitActionList)
    bool FUN_140557820(Script* script, TESObjectREFR* ref, ScriptLocals* locals);
};

class ScriptLocals
{
public:
    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    // src: symbol map (ScriptLocals::SetActionFlag)
    bool FUN_1404e07a0(TESForm* form, uint32_t flag);

    // src: reasoned name (finds a local variable by ID)
    SCRIPT_LOCAL* GetVariable(uint32_t id) const
    {
        for (BSSimpleList<SCRIPT_LOCAL*>* node = m_pLocalList; node; ) {
            SCRIPT_LOCAL* local = node->m_item;
            if (!local)
                break;
            node = node->m_pkNext;
            if (local->uiID == id)
                return local;
        }
        return 0;
    }

    // src: reasoned name (sets a loaded variable and drops the thread's cached lookup of it)
    void SetVariable(uint32_t id, float value)
    {
        SCRIPT_LOCAL* local = GetVariable(id);
        if (local) {
            local->fValue = value;
            if (DAT_146a8c858 == this && DAT_146a8c848 && DAT_146a8c848->uiID == id) {
                DAT_146a8c838 = 0;
                DAT_146a8c858 = 0;
                DAT_146a8c844 = (uint32_t)-1;
                DAT_146a8c848 = 0;
            }
        }
    }

    Script* m_pMasterScript;                        // 00
    char m_cFlags;                                  // 08
    BSSimpleList<ACTION_OBJECT*>* m_pActionList;    // 10
    BSSimpleList<SCRIPT_LOCAL*>* m_pLocalList;      // 18
    SCRIPT_EFFECT_DATA* m_pScriptEffectData;        // 20
};

// src: PC_PDB_2019 0x1404e1320
void ScriptLocals::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    const uint32_t count = apLoadGameBuffer->FUN_140d06dc0();
    for (uint32_t i = 0; i < count; ++i) {
        float value = 0.0f;
        uint32_t id = 0;
        apLoadGameBuffer->FUN_140d06e20(&id, 4, 4);
        if (id & 0x80000000) {
            id &= ~0x80000000;
            uint32_t formID = 0;
            apLoadGameBuffer->FUN_140d06bc0(formID);
            value = *(float*)&formID;
        } else {
            apLoadGameBuffer->FUN_140d06e20(&value, 4, 4);
        }
        SetVariable(id, value);
    }
    bool hasEffectData = false;
    apLoadGameBuffer->FUN_140d06e20(&hasEffectData, 1, 1);
    if (hasEffectData) {
        m_pScriptEffectData = (SCRIPT_EFFECT_DATA*)GetMemoryManager().Allocate(sizeof(SCRIPT_EFFECT_DATA), 0, false);
        apLoadGameBuffer->FUN_140d06e20(m_pScriptEffectData, sizeof(SCRIPT_EFFECT_DATA), 1);
    }
    bool actionFlag = false;
    apLoadGameBuffer->FUN_140d06e20(&actionFlag, 1, 1);
    if (!m_pActionList) {
        TESObjectREFR* ref = apLoadGameBuffer->FUN_140d06470();
        ScriptRunManager::FUN_140557580()->FUN_140557820(m_pMasterScript, ref, this);
    } else {
        for (BSSimpleList<ACTION_OBJECT*>* node = m_pActionList; node; ) {
            ACTION_OBJECT* action = node->m_item;
            if (!action)
                break;
            node = node->m_pkNext;
            action->uiFlags = 0;
        }
    }
    if (actionFlag)
        FUN_1404e07a0(0, 0x1000);
}
}   // namespace f4m_1404e1320

// @f4 0x1404e1590
namespace f4m_1404e1590 {
class BGSLoadFormBuffer;
class Script;
struct SCRIPT_LOCAL;
struct SCRIPT_EFFECT_DATA;

template <class T>
class BSSimpleList;

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void FUN_141b0f450(void* pool, int* initState) throw();
void FUN_141b0f2e0(void* pool, void* block, uint32_t flags) throw();

class ScriptLocals
{
public:
    void Revert(BGSLoadFormBuffer* buffer);

    Script* m_pMasterScript;
    char m_cFlags;
    uint8_t pad09[0x7];
    BSSimpleList<SCRIPT_LOCAL*>* m_pActionList;
    BSSimpleList<SCRIPT_LOCAL*>* m_pLocalList;
    SCRIPT_EFFECT_DATA* m_pScriptEffectData;
};

void FUN_1404e0bb0(ScriptLocals* locals) throw();
BSSimpleList<SCRIPT_LOCAL*>* FUN_1404e2410(Script* script) throw();

struct ScriptLocalNode
{
    SCRIPT_LOCAL* value;
    ScriptLocalNode* next;
};

struct ScriptLocalCount
{
    uint8_t pad0[8];
    int count;
};

// src: PC_PDB_2019 0x1404e1590
void ScriptLocals::Revert(BGSLoadFormBuffer* buffer)
{
    FUN_1404e0bb0(this);

    ScriptLocalNode* node = (ScriptLocalNode*)m_pActionList;
    int zero = 0;
    if (node != nullptr)
    {
        do
        {
            SCRIPT_LOCAL* local = node->value;
            if (local == nullptr)
                break;
            node = node->next;
            ((ScriptLocalCount*)local)->count = zero;
        } while (node != nullptr);
    }

    if (m_pMasterScript != nullptr)
        m_pLocalList = FUN_1404e2410(m_pMasterScript);

    void* effectData = m_pScriptEffectData;
    if (effectData != nullptr)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, effectData, 0);
    }
    m_pScriptEffectData = nullptr;
}
}   // namespace f4m_1404e1590

// @f4 0x1404e1630
namespace f4m_1404e1630 {
extern __declspec(thread) uint64_t DAT_146a8c868;
extern __declspec(thread) uint32_t DAT_146a8c840;
extern __declspec(thread) uint64_t DAT_146a8c860;

void FUN_1404e1630()
{
    DAT_146a8c868 = static_cast<uint64_t>(0);
    DAT_146a8c840 = 0xffffffffu;
    DAT_146a8c860 = static_cast<uint64_t>(0);
}
}   // namespace f4m_1404e1630

// @f4 0x1404e1670
namespace f4m_1404e1670 {
extern __declspec(thread) bool DAT_146a8c830;
class TESForm {
public:
    TESForm();
    virtual ~TESForm();
    void* SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};
struct SCRIPT_HEADER {
    void Clear() { memset(this, 0, sizeof(*this)); }
    unsigned int variableCount;
    unsigned int refObjectCount;
    unsigned int dataSize;
    unsigned int lastID;
    unsigned int scriptFlags;
};
struct SCRIPT_REFERENCED_OBJECT;
class ScriptVariable;
template<class T> struct ScriptList : BSSimpleList<T> {
    ScriptList() { m_item = 0; m_pkNext = 0; }
};
class Script : public TESForm {
public:
    Script();
    virtual ~Script();
    SCRIPT_HEADER header;
    char* text;
    char* data;
    float fProfilerTimer;
    float fQuestScriptDelay;
    float fQuestScriptGetSecondsBuffer;
    void* pParentQuest;
    ScriptList<SCRIPT_REFERENCED_OBJECT*> listRefObjects;
    ScriptList<ScriptVariable*> listVariables;
};
// src: PC_PDB_2019 0x1404e1670
Script::Script() : TESForm() {
    header.Clear();
    data = 0;
    text = 0;
    DAT_146a8c830 = false;
    pParentQuest = 0;
    fProfilerTimer = 0;
    fQuestScriptDelay = 0;
    fQuestScriptGetSecondsBuffer = 0;
    cFormType = 22;
}
}   // namespace f4m_1404e1670

// @f4 0x1404e16f0
namespace f4m_1404e16f0 {
struct Member60
{
	char data[0x10];
};

struct Member70
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x58];
	Member60 k60;
	Member70 k70;
};
extern void* DAT_142c97c48[];
void FUN_1404e1780(Object* apThis);
void FUN_1404e5d90(void* apThis);
void FUN_1404e5cf0(void* apThis);
void FUN_140152030(Object* apThis);

void FUN_1404e16f0(Object* apThis)
{
	apThis->pVtable = DAT_142c97c48;
	FUN_1404e1780(apThis);
	FUN_1404e5d90(&apThis->k70);
	FUN_1404e5cf0(&apThis->k60);
	FUN_140152030(apThis);
}
}   // namespace f4m_1404e16f0

// @f4 0x1404e1730
namespace f4m_1404e1730 {
class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};

class TESFileArray;
class TESForm : public BaseFormComponent {
    const TESFileArray* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;

protected:
    enum { kScriptForm = 22 };
    uint8_t formType;
};

struct SCRIPT_HEADER {
    uint32_t variableCount;
    uint32_t refObjectCount;
    uint32_t dataSize;
    uint32_t lastID;
    bool isQuestScript;
    bool isMagicEffectScript;
    bool isCompiled;
};

class TESQuest;
class Script : public TESForm {
public:
    virtual void InitializeData();

private:
    SCRIPT_HEADER header;
    char* text;
    char* compiledData;
    float profilerTimer;
    float questScriptDelay;
    float questScriptElapsed;
    TESQuest* parentQuest;
};

extern __declspec(thread) bool DAT_146a8c830;  // Enables console output during condition evaluation.

// src: PC_PDB_2019 0x1404e1730
void Script::InitializeData()
{
    memset(&header, 0, sizeof(header));
    compiledData = nullptr;
    text = nullptr;
    DAT_146a8c830 = false;
    parentQuest = nullptr;
    profilerTimer = 0.0f;
    questScriptDelay = 0.0f;
    questScriptElapsed = 0.0f;
    formType = kScriptForm;
}
}   // namespace f4m_1404e1730

// @f4 0x1404e1780
namespace f4m_1404e1780 {
// Globals guarded by the engine's global object lock.
extern BSSpinLock DAT_1438cc980;
extern uint32_t DAT_1438cce00;

// Engine helpers.
void FUN_141b0f450(BSSpinLock* lock, uint32_t* state);
void FUN_141b0f2e0(BSSpinLock* lock, void* value, int flags);
void FUN_1404e53f0(void* script);
void FUN_1404e52a0(void* script);

// Script (RTTI: ??_R0?AVScript@@@8). Only the fields touched here are modelled.
struct Script {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    void* ref38;
    void* ref40;

    void ReleaseReferences();
};

// Clears the script's two global references under the shared lock.  // src: RTTI (Script), virtual slot 8
void Script::ReleaseReferences()
{
    void* ref = ref40;
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(&DAT_1438cc980, ref, 0);

    ref = ref38;
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(&DAT_1438cc980, ref, 0);

    FUN_1404e53f0(this);
    return FUN_1404e52a0(this);
}
}   // namespace f4m_1404e1780

// @f4 0x1404e1820
namespace f4m_1404e1820 {
// src: PC_PDB_2019 0x1404e1820 (declaration types; members are read and written at byte offsets)

extern uint8_t DAT_142c4bb83[];
bool FUN_1404e1950(uint8_t*, uint8_t*);
void FUN_1404e1c60(uint8_t*, uint32_t, uint8_t*);
void FUN_1404e3090(uint8_t*, uint8_t*, uint8_t*);
void FUN_1404e31f0(uint8_t*, uint8_t*, uint8_t*);
void FUN_1404e52a0(uint8_t*);
void FUN_1404e53f0(uint8_t*);

void FUN_1404e1820(uint8_t* self, uint8_t* a1)
{
    uint64_t v0;
    uint64_t v1;
    bool r0;
    if (((uint8_t)((uint8_t)(*(uint32_t*)(self + 0x10) >> (uint8_t)0x3) & (uint8_t)0x1) == (uint8_t)0x0)) {
        ((void (*)())*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)(self) + 0xb0))();
    }
    if (((uint16_t)*(uint16_t*)(a1 + 0x18) == (uint16_t)0xffff)) {
        v0 = ((uint64_t)(uint32_t)*(uint16_t*)(a1 + 0x18) | 0xffffffffffffffffull);
        do {
            v0 = (v0 + (uint64_t)1);
        } while ((*(uint8_t*)(((uint8_t*)(uint8_t*)*(uint64_t*)(a1 + 0x10) + v0)) != (uint8_t)0x0));
        v1 = v0;
    } else {
        v1 = (uint64_t)(uint32_t)(uint16_t)*(uint16_t*)(a1 + 0x18);
    }
    if (((uint32_t)v1 == 0)) {
        ((void (*)(uint8_t*, uint8_t))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)(self) + 0x140))(self, (uint8_t)0x1);
        return;
    } else {
        r0 = FUN_1404e1950(self, a1);
        if (((uint8_t)r0 != (uint8_t)0x0)) {
            ((void (*)(uint8_t*, uint64_t))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)(self) + 0x1d8))(self, ((*(uint64_t*)(a1 + 0x10) != (uint64_t)0) ? *(uint64_t*)(a1 + 0x10) : (uint64_t)DAT_142c4bb83));
            *(uint64_t*)(self + 0x20) = *(uint64_t*)(a1 + 0x3c);
            *(uint64_t*)(self + 0x28) = *(uint64_t*)(a1 + 0x44);
            *(uint32_t*)(self + 0x30) = *(uint32_t*)(a1 + 0x4c);
            FUN_1404e1c60(self, ((uint32_t*)(self + 0x28))[0], (uint8_t*)*(uint64_t*)(a1 + 0x30));
            FUN_1404e52a0(self);
            FUN_1404e53f0(self);
            if ((*(uint32_t*)(self + 0x28) != 0)) {
                FUN_1404e3090((a1 + 0x60), (self + 0x60), self);
                FUN_1404e31f0((a1 + 0x50), (self + 0x70), self);
            }
            ((void (*)(uint8_t*, uint32_t))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)(self) + 0x140))(self, 0);
            ((void (*)(uint8_t*, uint8_t))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)(self) + 0x148))(self, (uint8_t)0x1);
        }
        return;
    }
}
}   // namespace f4m_1404e1820

// @f4 0x1404e1950
namespace f4m_1404e1950 {
// A string with a cached length; 0xffff means the length was too long to cache.
struct CachedString
{
    const char* data;          // 0x00
    uint16_t length;           // 0x08

    uint32_t GetLength() const
    {
        return length == 0xffff ? (uint32_t)strlen(data) : length;
    }

    const char* c_str() const
    {
        return data ? data : "";
    }
};

// A singly linked list node holding one item.
template <class T>
struct SimpleList
{
    T* item;                   // 0x00
    SimpleList* next;          // 0x08

    uint32_t ItemCount() const
    {
        uint32_t count = 0;
        for (const SimpleList* node = this; node; node = node->next) {
            if (node->item)
                ++count;
        }
        return count;
    }
};

struct Condition;
struct Keyword
{
    char unk00[0x10];
    void* unk10;               // 0x10
};

bool FUN_1405581d0(Condition* left, Condition* right);

struct Description
{
    char unk00[0x10];
    CachedString name;         // 0x10
    char unk20[0x10];
    const uint8_t* bytes;      // 0x30
    char unk38[0x08];
    uint32_t unk40;            // 0x40
    uint32_t byteCount;        // 0x44
    char unk48[0x08];
    SimpleList<Condition> conditions;  // 0x50
    SimpleList<Keyword> keywords;      // 0x60
};

class Record
{
public:
    virtual void Slot00();
    // slots 0x1c8 and 0x1d0
    virtual void Slot08(); virtual void Slot10(); virtual void Slot18(); virtual void Slot20(); virtual void Slot28();
    virtual void Slot30(); virtual void Slot38(); virtual void Slot40(); virtual void Slot48(); virtual void Slot50();
    virtual void Slot58(); virtual void Slot60(); virtual void Slot68(); virtual void Slot70(); virtual void Slot78();
    virtual void Slot80(); virtual void Slot88(); virtual void Slot90(); virtual void Slot98(); virtual void SlotA0();
    virtual void SlotA8(); virtual void SlotB0(); virtual void SlotB8(); virtual void SlotC0(); virtual void SlotC8();
    virtual void SlotD0(); virtual void SlotD8(); virtual void SlotE0(); virtual void SlotE8(); virtual void SlotF0();
    virtual void SlotF8(); virtual void Slot100(); virtual void Slot108(); virtual void Slot110(); virtual void Slot118();
    virtual void Slot120(); virtual void Slot128(); virtual void Slot130(); virtual void Slot138(); virtual void Slot140();
    virtual void Slot148(); virtual void Slot150(); virtual void Slot158(); virtual void Slot160(); virtual void Slot168();
    virtual void Slot170(); virtual void Slot178(); virtual void Slot180(); virtual void Slot188(); virtual void Slot190();
    virtual void Slot198(); virtual void Slot1A0(); virtual void Slot1A8(); virtual void Slot1B0(); virtual void Slot1B8();
    virtual void Slot1C0();
    virtual int HasName();             // 0x1c8
    virtual const char* GetName();     // 0x1d0

    char unk08[0x1c];
    uint32_t unk24;            // 0x24
    uint32_t byteCount;        // 0x28
    char unk2c[0x14];
    const uint8_t* bytes;      // 0x40
    char unk48[0x18];
    SimpleList<Keyword> keywords;      // 0x60
    SimpleList<Condition> conditions;  // 0x70
};

// Returns true when the description differs from the record.
bool FUN_1404e1950(Record* record, Description* description)
{
    if (record->HasName() && description->name.GetLength()) {
        const char* name = description->name.c_str();
        if (_stricmp(record->GetName(), name) != 0)
            return true;
    }
    if (record->byteCount != description->byteCount)
        return true;
    if (record->unk24 != description->unk40)
        return true;
    const uint8_t* theirBytes = description->bytes;
    for (uint32_t i = 0; i < record->byteCount; ++i, ++theirBytes) {
        if (record->bytes[i] != *theirBytes)
            return true;
    }

    const SimpleList<Condition>* theirConditions = &description->conditions;
    const SimpleList<Condition>* ourConditions = &record->conditions;
    if (theirConditions->ItemCount() != ourConditions->ItemCount())
        return true;
    for (; theirConditions && ourConditions; theirConditions = theirConditions->next, ourConditions = ourConditions->next) {
        Condition* theirs = theirConditions->item;
        Condition* ours = ourConditions->item;
        if (theirs && ours && FUN_1405581d0(theirs, ours))
            return true;
    }

    const SimpleList<Keyword>* theirKeywords = &description->keywords;
    const SimpleList<Keyword>* ourKeywords = &record->keywords;
    if (theirKeywords->ItemCount() != ourKeywords->ItemCount())
        return true;
    for (; theirKeywords && ourKeywords; theirKeywords = theirKeywords->next, ourKeywords = ourKeywords->next) {
        Keyword* theirs = theirKeywords->item;
        Keyword* ours = ourKeywords->item;
        if (theirs && ours && theirs->unk10 != ours->unk10)
            return true;
    }
    return false;
}
}   // namespace f4m_1404e1950

// @f4 0x1404e1b60
namespace f4m_1404e1b60 {
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* initState);

// Returns the heap, setting it up on first use.
inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

// The counters copied as one block.
struct Counters {
    struct Pair {
        uint32_t first;
        uint32_t second;
    };

    Counters& operator=(const Counters& other)
    {
        usage = other.usage;
        limits = other.limits;
        unknown10 = other.unknown10;
        return *this;
    }

    Pair usage;
    Pair limits;
    uint32_t unknown10;
};

struct Settings {
    bool GetShared() const { return (flags >> 3) & 1; }

    uint8_t unknown00[0x10];
    uint32_t flags;
    uint8_t unknown14[0xc];
    Counters counters;
    void* extra;
    void* items;
    uint8_t unknown48[0x18];
    uint8_t firstList[0x10];
    uint8_t secondList[0x10];

    void FUN_1404e1b60(const Settings* source);
};

void FUN_1404e1c60(Settings* settings, uint32_t size, void* items);
void FUN_1404e52a0(Settings* settings);
void FUN_1404e3090(const void* from, void* to, Settings* owner);
void FUN_1404e53f0(Settings* settings);
void FUN_1404e31f0(const void* from, void* to, Settings* owner);
void FUN_1404e2250(Settings* settings, void* extra);
void FUN_140153d70(Settings* settings, bool shared);

// Copies the settings from source, rebuilding the lists that belong to this object.
void Settings::FUN_1404e1b60(const Settings* source)
{
    if (source) {
        counters = source->counters;
        counters.usage.first = 0;
        FUN_1404e1c60(this, counters.limits.first, source->items);
        FUN_1404e52a0(this);
        FUN_1404e3090(source->firstList, firstList, this);
        FUN_1404e53f0(this);
        FUN_1404e31f0(source->secondList, secondList, this);
        if (source->extra) {
            FUN_1404e2250(this, source->extra);
        } else {
            void* block = extra;
            if (block) {
                GetMemoryManager().Deallocate(block, false);
            }
            extra = 0;
        }
        FUN_140153d70(this, source->GetShared());
    }
}
}   // namespace f4m_1404e1b60

// @f4 0x1404e1c60
namespace f4m_1404e1c60 {
void FUN_141b0f450(void* manager, BSSpinLock* lock);
void FUN_141b0f2e0(void* manager, void* block, bool aligned);
void* FUN_141b0efd0(void* manager, size_t size, uint32_t a3, uint32_t a4);

extern char DAT_1438cc980[];
extern BSSpinLock DAT_1438cce00;

struct Owner {
    uint64_t unk00, unk08, unk10, unk18, unk20;
    uint32_t count;
    uint32_t unk2c;
    uint64_t unk30, unk38;
    void* data;
};

void FUN_1404e1c60(Owner* self, uint32_t n, const void* src)
{
    auto old = self->data;
    if (DAT_1438cce00.owningThread != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(DAT_1438cc980, old, false);
    self->data = nullptr;
    self->count = n;
    if (n == 0)
        return;
    size_t size = n;
    if (DAT_1438cce00.owningThread != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    void* block = FUN_141b0efd0(DAT_1438cc980, size, 0, 0);
    memset(block, 0, size);
    self->data = block;
    memcpy(block, src, self->count);
}
}   // namespace f4m_1404e1c60

// @f4 0x1404e1d30
namespace f4m_1404e1d30 {
// src: RTTI (Script). Loads a script record from the plugin file: reads every
// chunk, keeps the compiled data, the locals and the references.

struct TESFile
{
    uint64_t unk000[87];
    uint32_t chunkSize;          // +0x2b8
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;

struct ContextSave
{
    explicit ContextSave(uint32_t context) : old(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    void Restore() { DAT_146a8c9c0 = old; }
    uint32_t old;
};

struct ScrapBuffer
{
    char* data;
};

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* initState);

struct ScriptLocal
{
    uint64_t unk00[2];
    uint8_t  name[0x10];         // +0x10
};

struct ScriptRef
{
    uint64_t unk00;
    uint32_t unk08;
    uint64_t form;               // +0x10
    uint32_t variable;           // +0x18
};

struct ListNode
{
    void*     item;
    ListNode* next;
};


class Script
{
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03(); virtual void V04();
    virtual void V05(); virtual void V06(); virtual void V07(); virtual void V08(); virtual void V09();
    virtual void V10(); virtual void V11(); virtual void V12(); virtual void V13(); virtual void V14();
    virtual void V15(); virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23(); virtual void V24();
    virtual void V25(); virtual void V26(); virtual void V27(); virtual void V28(); virtual void V29();
    virtual void V30(); virtual void V31(); virtual void V32(); virtual void V33(); virtual void V34();
    virtual void V35(); virtual void V36(); virtual void V37(); virtual void V38(); virtual void V39();
    virtual void V40(); virtual void V41(); virtual void V42(); virtual void LoadBounds(TESFile* file); virtual void V44();
    virtual void LoadPattern(TESFile* file); virtual void V46(); virtual void V47(); virtual void V48(); virtual void V49();
    virtual void V50(); virtual void V51(); virtual void V52(); virtual void V53(); virtual void V54();
    virtual void V55(); virtual void V56(); virtual void V57(); virtual const char* GetFormEditorID(); virtual bool SetFormEditorID(const char* id);
    virtual void V60(); virtual void V61(); virtual void V62(); virtual void V63(); virtual void V64();
    virtual void V65(); virtual void V66(); virtual void V67(); virtual void* GetObjectTemplate();

    bool FUN_1404e1d30(TESFile* file);

    uint64_t unk08[3];
    uint8_t  header[0x14];       // +0x20
    uint32_t unk34;
    uint64_t unk38;
    char*    data;               // +0x40
    uint64_t unk48[2];
    uint64_t lastID;             // +0x58
    ListNode refs;               // +0x60
    ListNode locals;             // +0x70
};

int32_t FUN_1401312a0(TESFile* file);
void    FUN_140154520(Script* form, TESFile* file);
int32_t FUN_1401316e0(TESFile* file);
bool    FUN_140131730(TESFile* file);
bool    FUN_1401317f0(TESFile* file, void* buffer, uint32_t size);
void    FUN_140131a50(TESFile* file, char* buffer);
void    FUN_140154230(Script* form, TESFile* file);
void    FUN_1401544d0(Script* form, TESFile* file);
void    FUN_141b0ecc0(ScrapBuffer* buffer, uint64_t size, uint32_t align);
void    FUN_141b0ed40(ScrapBuffer* buffer);
void    FUN_140051400(void* objectTemplate, TESFile* file);
ScriptLocal* FUN_140558150(ScriptLocal* local);
void    FUN_140558220(ScriptLocal* local, TESFile* file);
void    FUN_140044040(void* name, const char* text, uint32_t length);

bool Script::FUN_1404e1d30(TESFile* file)
{
    ScriptLocal* local = 0;
    if (FUN_1401312a0(file) != 0x16)
        return false;
    FUN_140154520(this, file);
    int32_t chunk = FUN_1401316e0(file);
    while (chunk) {
        {
            switch (chunk) {
            case 'DNBO':
                LoadBounds(file);
                break;
            case 'DIDE':
                {
                    ContextSave context(0x62);
                    ScrapBuffer buffer;
                    FUN_141b0ecc0(&buffer, file->chunkSize, 8);
                    char* text = buffer.data;
                    FUN_1401317f0(file, text, file->chunkSize);
                    SetFormEditorID(text);
                    FUN_141b0ed40(&buffer);
                    context.Restore();
                }
                break;
            case 'DAMV':
                FUN_140154230(this, file);
                break;
            case 'ADCS':
                {
                    int64_t size = (int32_t)file->chunkSize;
                    if (DAT_1438cce00 != 2)
                        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                    data = (char*)DAT_1438cc980.Allocate(size, 0, false);
                    memset(data, 0, size);
                    FUN_140131a50(file, data);
                }
                break;
            case 'DSLS':
                {
                    if (DAT_1438cce00 != 2)
                        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                    ScriptLocal* mem = (ScriptLocal*)DAT_1438cc980.Allocate(0x20, 0, false);
                    if (mem)
                        local = FUN_140558150(mem);
                    else
                        local = 0;
                    FUN_140558220(local, file);
                    if (local) {
                    ListNode* node = &locals;
                    while (node->next)
                        node = node->next;
                    if (node->item) {
                        if (DAT_1438cce00 != 2)
                            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                        ListNode* added = (ListNode*)DAT_1438cc980.Allocate(0x10, 0, false);
                        if (added) {
                            added->item = local;
                            added->next = 0;
                        } else {
                            added = 0;
                        }
                        node->next = added;
                    } else {
                        node->item = local;
                    }
                    }
                }
                break;
            case 'ETBO':
            case 'LMBO':
            case 'TLBO':
                {
                    void* objectTemplate = GetObjectTemplate();
                    if (objectTemplate)
                        FUN_140051400(objectTemplate, file);
                }
                break;
            case 'MANQ':
                {
                    uint32_t value = 0;
                    FUN_1401317f0(file, &value, 4);
                    lastID = value;
                }
                break;
            case 'MANR':
                {
                    uint32_t value;
                    FUN_1401317f0(file, &value, 4);
                }
                break;
            case 'NRTP':
                LoadPattern(file);
                break;
            case 'ORCS':
            case 'VRCS':
                {
                    if (DAT_1438cce00 != 2)
                        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                    ScriptRef* ref = (ScriptRef*)DAT_1438cc980.Allocate(0x20, 0, false);
                    if (ref) {
                        ref->unk00 = 0;
                        ref->unk08 = 0;
                        ref->form = 0;
                        ref->variable = 0;
                    } else {
                        ref = 0;
                    }
                    uint32_t value;
                    FUN_1401317f0(file, &value, 4);
                    if (chunk == 'ORCS')
                        ref->form = value;
                    else
                        ref->variable = value;
                    ListNode* node = &refs;
                    while (node->next)
                        node = node->next;
                    if (node->item) {
                        if (DAT_1438cce00 != 2)
                            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                        ListNode* added = (ListNode*)DAT_1438cc980.Allocate(0x10, 0, false);
                        if (added) {
                            added->item = ref;
                            added->next = 0;
                        } else {
                            added = 0;
                        }
                        node->next = added;
                    } else {
                        node->item = ref;
                    }
                }
                break;
            case 'PCTS':
                FUN_1401544d0(this, file);
                break;
            case 'RHCS':
                FUN_1401317f0(file, header, 0x14);
                break;
            case 'RVCS':
                if (local) {
                    ScrapBuffer buffer;
                    FUN_141b0ecc0(&buffer, file->chunkSize, 8);
                    char* text = buffer.data;
                    FUN_1401317f0(file, text, 0x200);
                    FUN_140044040(local->name, text, 0);
                    FUN_141b0ed40(&buffer);
                }
                break;
            }
        }
        if (!FUN_140131730(file))
            break;
        chunk = FUN_1401316e0(file);
    }
    return true;
}
}   // namespace f4m_1404e1d30
