// src/f4staging/f4blk_1404e0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include "TESObjectREFR.h"
#include <stdint.h>

// @f4 0x1404e2250
namespace f4m_1404e2250 {
// src: PC_PDB_2019 0x1404e2250
// void Script::SetText(const char* newText): replaces the script's source text with a copy of newText.

extern char DAT_1438cc980[];          // the memory manager's storage
extern unsigned int DAT_1438cce00;    // its initialisation fence

// src: PC_PDB_2019 (MemoryManager)
class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *(MemoryManager*)DAT_1438cc980;
    }

    void* Allocate(unsigned __int64 auiSize, unsigned int auiAlignment, bool abAligned);
    void Deallocate(void* apMemory, bool abAligned);

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apFence);
};

// src: PC_PDB_2019 (Script : TESForm); only the field this function uses.
class Script
{
public:
    void SetText(const char* newText);

    void* vtable;          // 00 (TESForm)
    char formData[0x30];   // 08 (TESForm)
    char* text;            // 38
};

void Script::SetText(const char* newText)
{
    char* oldText = text;
    if (oldText)
        MemoryManager::GetSingleton().Deallocate(oldText, false);
    if (newText) {
        size_t length = strlen(newText);
        size_t size = length + 1;
        char* copy = (char*)MemoryManager::GetSingleton().Allocate(size, 0, false);
        memset(copy, 0, size);
        text = copy;
        memcpy(copy, newText, length);
    } else {
        text = 0;
    }
}
}   // namespace f4m_1404e2250

// @f4 0x1404e2350
namespace f4m_1404e2350 {
// The thread's current memory context id.
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

// src: PC_PDB_2019 (MemoryManager)
class MemoryManager
{
public:
    void* Allocate(size_t size, uint32_t alignment, bool alignmentRequired) throw();

protected:
    static void UpdateInitState(char* buffer, uint32_t* initFence) throw();

public:
    // src: PC_PDB_2019 (the singleton lives in a static buffer built on first use)
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    static char DAT_1438cc980[];       // cbuffer
    static uint32_t DAT_1438cce00;     // uiinitFence
};

template <class T> class BSSimpleList;
struct ACTION_OBJECT;
struct SCRIPT_LOCAL;
struct SCRIPT_EFFECT_DATA;
class Script;

// src: PC_PDB_2019 (ScriptLocals, a running script's local variables)
class ScriptLocals
{
public:
    // clears the flags and both lists in one go (0x18 bytes from m_cFlags), then the two pointers around them
    ScriptLocals() { memset(&m_cFlags, 0, 0x18); m_pMasterScript = 0; m_pScriptEffectData = 0; }

    void Init(Script* pScript, BSSimpleList<SCRIPT_LOCAL*>* pLocalList)
    {
        m_pMasterScript = pScript;
        m_pLocalList = pLocalList;
    }

    static void* operator new(size_t size) { return MemoryManager::GetSingleton().Allocate(size, 0, false); }
    static void operator delete(void* p);

    Script* m_pMasterScript;                        // 00
    char m_cFlags;                                  // 08
    BSSimpleList<ACTION_OBJECT*>* m_pActionList;    // 10
    BSSimpleList<SCRIPT_LOCAL*>* m_pLocalList;      // 18
    SCRIPT_EFFECT_DATA* m_pScriptEffectData;        // 20
};

// src: PC_PDB_2019 (Script, Shared/TESForms/Gameplay/TESScript.h)
class Script
{
public:
    ScriptLocals* CloneLocals();
    BSSimpleList<SCRIPT_LOCAL*>* CreateLocalList() throw();
};

// src: PC_PDB_2019 0x1404e2350
ScriptLocals* Script::CloneLocals()
{
    MemoryContextScope scope(0x14);
    ScriptLocals* pLocals = new ScriptLocals;
    pLocals->Init(this, CreateLocalList());
    return pLocals;
}
}   // namespace f4m_1404e2350

// @f4 0x1404e2410
namespace f4m_1404e2410 {
// src: PDB 1.10.155
struct SCRIPT_LOCAL {
    unsigned int uiID;
    float fValue;
    bool bIsInteger;
};

// src: PDB 1.10.155
struct ScriptVariable {
    SCRIPT_LOCAL data;      // 00
    void* cName[2];         // BSStringT<char> name  // src: PDB 1.10.155
};

template <class T>
struct BSSimpleList {
    T m_item;
    BSSimpleList<T>* m_pkNext;
};

struct Script {
    char _pad[0x70];
    BSSimpleList<ScriptVariable*> listVariables;  // src: PDB 1.10.155
};

extern __declspec(thread) int DAT_146a8c9c0;   // per-thread marker at .tls + 0x9c0
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

// MemoryManager::Allocate  // src: PDB 1.10.155
extern void* FUN_141b0efd0(void* aPool, unsigned aSize, unsigned aAlign, bool aClear);
// MemoryManager::UpdateInitState  // src: PDB 1.10.155
extern void FUN_141b0f450(void* aBuffer, void* aFence);

// Saves the thread-local marker on construction; the caller restores it when done.
struct Marker {
    int saved;
    Marker()
        : saved(DAT_146a8c9c0)
    {
        DAT_146a8c9c0 = 0x14;
    }
};

// Script::CreateLocalList  // src: PDB 1.10.155
BSSimpleList<SCRIPT_LOCAL*>* FUN_1404e2410(Script* thisPtr)
{
    Marker marker;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    void* pHeadMem = FUN_141b0efd0(DAT_1438cc980, (unsigned)sizeof(BSSimpleList<SCRIPT_LOCAL*>), 0, false);
    BSSimpleList<SCRIPT_LOCAL*>* pList;
    if (pHeadMem != nullptr) {
        pList = (BSSimpleList<SCRIPT_LOCAL*>*)pHeadMem;
        pList->m_item = nullptr;
        pList->m_pkNext = nullptr;
    } else {
        pList = nullptr;
    }

    BSSimpleList<ScriptVariable*>* pVariables = &thisPtr->listVariables;
    if (pVariables != nullptr) {
        do {
            ScriptVariable* pVariable = pVariables->m_item;
            if (pVariable == nullptr)
                break;
            pVariables = pVariables->m_pkNext;

            if (DAT_1438cce00 != 2)
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            void* pLocalMem = FUN_141b0efd0(DAT_1438cc980, (unsigned)sizeof(SCRIPT_LOCAL), 0, false);
            if (pLocalMem != nullptr) {
                SCRIPT_LOCAL* pLocal = (SCRIPT_LOCAL*)pLocalMem;
                pLocal->bIsInteger = pVariable->data.bIsInteger;
                pLocal->uiID = pVariable->data.uiID;
                pLocal->fValue = pVariable->data.fValue;

                BSSimpleList<SCRIPT_LOCAL*>* pLast = pList;
                while (pLast->m_pkNext != nullptr)
                    pLast = pLast->m_pkNext;

                if (pLast->m_item != nullptr) {
                    if (DAT_1438cce00 != 2)
                        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
                    void* pNodeMem = FUN_141b0efd0(DAT_1438cc980, (unsigned)sizeof(BSSimpleList<SCRIPT_LOCAL*>), 0, false);
                    BSSimpleList<SCRIPT_LOCAL*>* pNode;
                    if (pNodeMem != nullptr) {
                        pNode = (BSSimpleList<SCRIPT_LOCAL*>*)pNodeMem;
                        pNode->m_item = pLocal;
                        pNode->m_pkNext = nullptr;
                    } else {
                        pNode = nullptr;
                    }
                    pLast->m_pkNext = pNode;
                } else {
                    pLast->m_item = pLocal;
                }
            }
        } while (pVariables != nullptr);
    }

    DAT_146a8c9c0 = marker.saved;
    return pList;
}
}   // namespace f4m_1404e2410

// @f4 0x1404e25e0
namespace f4m_1404e25e0 {
struct Script;
struct ScriptReferencedObject {
  char header[0x10];
  void *reference;
  unsigned index;
};
struct VariableNode {
  ScriptReferencedObject *value;
  VariableNode *next;
};
struct TESQuest {
  char formState[0xf0];
  float updateInterval;
  char questState[0x1d4];
  void *context;
};
struct Script {
  char formState[0x28];
  unsigned dataSize;
  unsigned short metadata[2];
  bool isQuestScript;
  char scriptState[0x1b];
  float questScriptDelay, questScriptGetSecondsBuffer;
  TESQuest *owner;
  VariableNode refObjects;
};
extern __declspec(thread) Script *DAT_146a8c838;
extern __declspec(thread) TESQuest *DAT_146a8c850;
extern __declspec(thread) void *DAT_146a8c870;
extern __declspec(thread) TESObjectREFR *DAT_146a8c878;
extern __declspec(thread) TESObjectREFR *DAT_146a8c880;
extern __declspec(thread) void *DAT_146a8c888;
extern float DAT_145b5b6d0, DAT_1436f0c30;
struct ScriptExecutor;
struct ScriptLocals;
extern ScriptExecutor *FUN_140557580();
extern bool FUN_1405575d0(ScriptExecutor *, Script *, TESObjectREFR *,
                          ScriptLocals *, TESObjectREFR *, bool, bool, bool,
                          float);
bool FUN_1404e25e0(Script *script, TESObjectREFR *subject, ScriptLocals *locals,
                   TESObjectREFR *target, bool force) {
  if (!force && script->dataSize <= 4)
    return false;
  if (script->isQuestScript && script->questScriptDelay > 0.0f) {
    script->questScriptDelay -= DAT_145b5b6d0;
    script->questScriptGetSecondsBuffer += DAT_145b5b6d0;
    if (!(script->questScriptDelay <= 0.0f))
      return false;
  }
  TESQuest *savedOwner = DAT_146a8c850;
  TESQuest *owner = script->owner;
  DAT_146a8c850 = owner;
  void *context = owner ? owner->context : 0;
  void *savedContext = DAT_146a8c888;
  DAT_146a8c888 = context;
  TESObjectREFR *actor =
      subject ? (subject->cFormType == 0x41 ? subject : 0) : 0;
  TESObjectREFR *savedActor = DAT_146a8c880;
  DAT_146a8c880 = actor;
  TESObjectREFR *savedReference = DAT_146a8c878;
  DAT_146a8c878 = subject;
  void *savedResult = DAT_146a8c870;
  DAT_146a8c870 = 0;
  bool result = FUN_1405575d0(FUN_140557580(), script, subject, locals, target,
                              force, false, false, 0.0f);
  DAT_146a8c850 = savedOwner;
  DAT_146a8c888 = savedContext;
  DAT_146a8c880 = savedActor;
  DAT_146a8c878 = savedReference;
  DAT_146a8c870 = savedResult;
  if (script->isQuestScript && DAT_1436f0c30 > 0.0f) {
    if (script->owner && script->owner->updateInterval > 0.0f)
      script->questScriptDelay += script->owner->updateInterval;
    else
      script->questScriptDelay += DAT_1436f0c30;
    script->questScriptGetSecondsBuffer = 0.0f;
  }
  if (DAT_146a8c838 == script)
    DAT_146a8c838 = 0;
  for (VariableNode *node = &script->refObjects;
       node && (node->next || node->value); node = node->next) {
    ScriptReferencedObject *ref = node->value;
    if (ref && ref->index)
      ref->reference = 0;
  }
  return result;
}
}   // namespace f4m_1404e25e0

// @f4 0x1404e2860
namespace f4m_1404e2860 {
// FUN_1404e2860: target of this claim (address-derived name, flagged Q9).
// The two helpers below are existing engine functions, referenced by their
// address-derived names.

extern "C" void* FUN_140557580(void* a, void* b, void* c);
extern "C" void* FUN_1405575d0(void* result, void* a, void* b, void* c,
                               void* d, bool e, bool f, bool g, float h);

void FUN_1404e2860(void* a, void* b, void* c)
{
    void* result = FUN_140557580(a, b, c);
    FUN_1405575d0(result, a, b, c, nullptr, false, true, false, 0.0f);
}
}   // namespace f4m_1404e2860

// @f4 0x1404e28d0
namespace f4m_1404e28d0 {
void* FUN_140557580(void*);
void FUN_1405575d0(void*, void*, void*, void*, int64_t, uint8_t, uint8_t, bool, float);

void FUN_1404e28d0(void* object, void* object2, void* object3)
{
    FUN_1405575d0(FUN_140557580(object), object, object2, object3, 0, 0, 0, true, 0.0f);
}
}   // namespace f4m_1404e28d0

// @f4 0x1404e2940
namespace f4m_1404e2940 {
class Owner_1404e2940;
struct Manager_1404e2940;

Manager_1404e2940* FUN_140557580(Owner_1404e2940* self);
void FUN_1405575d0(Manager_1404e2940* manager, Owner_1404e2940* self, void* a, void* b, void* c, bool d, bool e, bool f, float g);

class Owner_1404e2940
{
public:
    void FUN_1404e2940(void* a, void* b, float g);
};

void Owner_1404e2940::FUN_1404e2940(void* a, void* b, float g)
{
    FUN_1405575d0(FUN_140557580(this), this, a, b, 0, false, false, false, g);
}
}   // namespace f4m_1404e2940

// @f4 0x1404e2af0
namespace f4m_1404e2af0 {
uint64_t FUN_1404e25e0(uint64_t, uint64_t, uint64_t, uint32_t, uint8_t);

extern __declspec(thread) uint8_t DAT_146a8c830;

uint8_t FUN_1404e2af0(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    if (!(static_cast<uint32_t>(arg2) != 1)) {
        DAT_146a8c830 = static_cast<uint8_t>(arg2);
    }
    FUN_1404e25e0(arg1, arg3, arg4, 0, 1);
    DAT_146a8c830 = 0;
    return 1;
}
}   // namespace f4m_1404e2af0
