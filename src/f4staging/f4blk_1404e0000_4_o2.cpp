// src/f4staging/f4blk_1404e0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "SCRIPT_PARAMETER.h"
#include "ScriptLocals.h"
#include "TESForm.h"
#include "TESObjectREFR.h"
#include "BSSimpleList.h"
#include <windows.h>
#include "MemoryManager.h"

// @f4 0x1404e4170
namespace f4m_1404e4170 {
// src: PC_PDB_2019
class DynamicMemoryManagementPol;

// src: PC_PDB_2019
template <class CharT, int InlineCapacity, class AllocatorPolicy>
struct BSStringT
{
    CharT* pString;
    unsigned short usCapacity;
    unsigned short usSize;
};

// src: PC_PDB_2019
struct SCRIPT_REFERENCED_OBJECT
{
    BSStringT<char, -1, DynamicMemoryManagementPol> cEditorID;
    TESForm* pForm;
    unsigned int uiVariableID;
};

// src: PC_PDB_2019
enum SCRIPT_OUTPUT : int;

// src: RTTI, with fields named for the global variable form
class TESGlobal : public TESForm
{
public:
    BSStringT<char, -1, DynamicMemoryManagementPol> sFormula;
    float fValue;
};

// src: PC_PDB_2019
class Script : public TESForm
{
public:
    SCRIPT_REFERENCED_OBJECT* GetReferencedObject(unsigned int auiIndex, ScriptLocals* apScriptLocals); // src: PC_PDB_2019 0x1404e36a0
    static bool ParseParameters(const SCRIPT_PARAMETER* apParameters, const char* apCompiledData,
                                unsigned int& auiDataOffset, TESObjectREFR* apRefObject,
                                TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals,
                                ...); // src: PC_PDB_2019 0x1404e37d0
    static bool GetValue(float& adValue, const char* apCompiledData, unsigned int& auiDataOffset,
                         TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
                         ScriptLocals* apScriptLocals, bool abEndian);
};

// src: PC_PDB_2019
struct SCRIPT_FUNCTION
{
    typedef bool (*Execute)(const SCRIPT_PARAMETER*, const char*, TESObjectREFR*, TESObjectREFR*,
                            Script*, ScriptLocals*, float&, unsigned int&);

    const char* pFunctionName;
    const char* pShortName;
    SCRIPT_OUTPUT eOutput;
    const char* pHelpString;
    bool bReferenceFunction;
    unsigned short sParamCount;
    const SCRIPT_PARAMETER* pParameters;
    Execute pExecuteFunction;
};

// src: PC_PDB_2019
class ScriptCompiler
{
public:
    static SCRIPT_FUNCTION* GetFunctionDef(SCRIPT_OUTPUT aeOutput); // src: PC_PDB_2019 0x1404eb800
};

// src: PC_PDB_2019 ScriptLocals::GetVariable
float FUN_1404e0fd0(const ScriptLocals* apScriptLocals, unsigned int auiVariableID, const Script* apScript);

// src: PC_PDB_2019 0x1404e4170
bool Script::GetValue(float& adValue, const char* apCompiledData, unsigned int& auiDataOffset,
                      TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
                      ScriptLocals* apScriptLocals, bool abEndian)
{
    if (!apScriptLocals)
        return false;

    SCRIPT_REFERENCED_OBJECT* pReferencedObject = nullptr;
    if (abEndian)
    {
        const unsigned char scriptFlags = static_cast<unsigned char>(apScript->iFormFlags >> 3);
        abEndian = (scriptFlags & 1) ? false : abEndian;
    }

    // Q14: Keep the floating-point literal's operand offset separate from the script cursor.
    char valueType = apCompiledData[auiDataOffset];
    const size_t operandOffset = auiDataOffset + 1;
    ++auiDataOffset;
    switch (valueType)
    {
    default:
        if (valueType == 'z')
        {
            memcpy(&adValue, apCompiledData + operandOffset, sizeof(adValue));
            auiDataOffset += sizeof(adValue);
            return true;
        }
        if (valueType != 'X')
            goto readVariable;
        break;

    case 'n':
        adValue = static_cast<float>(*reinterpret_cast<const int*>(apCompiledData + auiDataOffset));
        auiDataOffset += sizeof(int);
        return true;

    case 'G':
    case 'Z':
    case 'r':
    {
        const short refIndex = *reinterpret_cast<const short*>(apCompiledData + auiDataOffset);
        auiDataOffset += sizeof(refIndex);
        pReferencedObject = apScript->GetReferencedObject(refIndex, apScriptLocals);

        // Q14: Keep the resolved-reference branch as a single block.
        if (pReferencedObject)
        {
            TESForm* pForm = pReferencedObject->pForm;
            if (!pForm && !abEndian)
            {
                if (!pReferencedObject->uiVariableID)
                    return false;
                adValue = 0.0f;
                return true;
            }

            if (valueType == 'G')
            {
                if (pForm)
                    adValue = static_cast<TESGlobal*>(pForm)->fValue;
                return true;
            }

            if (valueType == 'Z')
            {
                if (pForm)
                    memcpy(&adValue, &pForm->iFormID, sizeof(adValue));
                return true;
            }

            valueType = apCompiledData[auiDataOffset++];
            if (valueType != 'X')
                goto readVariable;
        }
        else
        {
            return false;
        }
        break;
    }
    }

    {
        const short opcode = *reinterpret_cast<const short*>(apCompiledData + auiDataOffset);
        auiDataOffset += 2 * sizeof(short);
        SCRIPT_FUNCTION* pFunction = ScriptCompiler::GetFunctionDef(static_cast<SCRIPT_OUTPUT>(opcode));
        if (!pFunction)
            return false;

        if (pReferencedObject && pReferencedObject->pForm)
        {
            TESForm* pForm = pReferencedObject->pForm;
            const unsigned int formType = pForm->cFormType;
            // src: reasoned bounds for reference form types
            const unsigned int firstReferenceForm = 0x40;
            const unsigned int lastReferenceForm = 0x49;
            apRefObject = formType >= firstReferenceForm && formType <= lastReferenceForm
                ? static_cast<TESObjectREFR*>(pForm)
                : nullptr;
        }

        const SCRIPT_PARAMETER* pParameters = pFunction->pParameters;
        if (abEndian)
        {
            if (pParameters)
                ParseParameters(pParameters, apCompiledData, auiDataOffset, apRefObject,
                                apContainer, apScript, apScriptLocals);
            return false;
        }

        if ((!pFunction->bReferenceFunction || apRefObject) && pFunction->pExecuteFunction &&
            pFunction->pExecuteFunction(pParameters, apCompiledData, apRefObject, apContainer,
                                        apScript, apScriptLocals, adValue, auiDataOffset))
            return true;
        return false;
    }

readVariable:
    const short variableIndex = *reinterpret_cast<const short*>(apCompiledData + auiDataOffset);
    auiDataOffset += sizeof(variableIndex);
    switch (valueType)
    {
    case 'f':
    case 'l':
    case 's':
        adValue = FUN_1404e0fd0(apScriptLocals, variableIndex, apScript);
        return true;
    default:
        return false;
    }
}
}   // namespace f4m_1404e4170

// @f4 0x1404e4400
namespace f4m_1404e4400 {
// FUN_1404e4400: copies the 32-bit value stored at src to the location dst points at.
void FUN_1404e4400(uint32_t* src, uint32_t* dst) {
    *dst = *src;
}
}   // namespace f4m_1404e4400

// @f4 0x1404e4410
namespace f4m_1404e4410 {
// FUN_1404e4410: copy one 32-bit value from the source into the
// destination.
void FUN_1404e4410(int* dst, const int* src) {
  *dst = *src;
}
}   // namespace f4m_1404e4410

// @f4 0x1404e4670
namespace f4m_1404e4670 {
struct Script {
    static void AddPendingEnabledReference(TESObjectREFR* apRef);
};
struct CRITICAL_SECTION { char opaque[40]; };

extern "C" __declspec(dllimport) void EnterCriticalSection(CRITICAL_SECTION* cs);
extern "C" __declspec(dllimport) void LeaveCriticalSection(CRITICAL_SECTION* cs);
extern "C" void FUN_1400b4b70(BSSimpleList<TESObjectREFR*>* list, void* fn, void* arg);   // RemoveAll
extern "C" bool FUN_1404e4820(TESObjectREFR* ref);                                      // IsPendingEnabledReference
extern "C" void* FUN_141b0efd0(void* cbuffer, size_t size, unsigned int flags, bool clear);
extern "C" void FUN_141b0f2e0(void* cbuffer, void* ptr, bool clear);
extern "C" void FUN_141b0f450(void* cbuffer, unsigned int* fence);

extern "C" CRITICAL_SECTION DAT_1459d9f68;
extern "C" BSSimpleList<TESObjectREFR*> DAT_1459d9f90;
extern "C" BSSimpleList<TESObjectREFR*>* DAT_1459d9f98;
extern "C" TESObjectREFR* DAT_1459d9fa0;
extern "C" BSSimpleList<TESObjectREFR*>* DAT_1459d9fa8;
extern "C" char DAT_1438cc980[];
extern "C" unsigned int DAT_1438cce00;

void Script::AddPendingEnabledReference(TESObjectREFR* apRef)
{
    EnterCriticalSection(&DAT_1459d9f68);
    if (apRef) {
        BSSimpleList<TESObjectREFR*>* node = &DAT_1459d9f90;
        BSSimpleList<TESObjectREFR*>* nextNode = DAT_1459d9f98;
        if (nextNode || DAT_1459d9f90.m_item) {
            node = &DAT_1459d9f90;
            BSSimpleList<TESObjectREFR*>* previous = node;
            do {
                if (node->m_item == apRef)
                    break;
                previous = node;
                node = node->m_pkNext;
            } while (node);
            if (!node)
                goto afterRemove;
            if (node == &DAT_1459d9f90) {
                if (nextNode) {
                    DAT_1459d9f98 = nextNode->m_pkNext;
                    DAT_1459d9f90.m_item = nextNode->m_item;
                    nextNode->m_pkNext = 0;
                    FUN_1400b4b70(nextNode, 0, 0);
                    if (DAT_1438cce00 != 2)
                        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                    FUN_141b0f2e0(&DAT_1438cc980, nextNode, false);
                }
                else
                    DAT_1459d9f90.m_item = 0;
            }
            else {
                previous->m_pkNext = node->m_pkNext;
                node->m_pkNext = 0;
                FUN_1400b4b70(node, 0, 0);
                if (DAT_1438cce00 != 2)
                    FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                FUN_141b0f2e0(&DAT_1438cc980, node, false);
            }
        }

    afterRemove:
        if (!FUN_1404e4820(apRef)) {
            if (DAT_1459d9fa0) {
                if (DAT_1438cce00 != 2)
                    FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                BSSimpleList<TESObjectREFR*>* fresh = static_cast<BSSimpleList<TESObjectREFR*>*>(FUN_141b0efd0(&DAT_1438cc980, 0x10, 0, false));
                if (fresh) {
                    fresh->m_item = DAT_1459d9fa0;
                    fresh->m_pkNext = 0;
                }
                else
                    fresh = 0;
                fresh->m_pkNext = DAT_1459d9fa8;
                DAT_1459d9fa8 = fresh;
            }
            DAT_1459d9fa0 = apRef;
        }
    }
    LeaveCriticalSection(&DAT_1459d9f68);
}
}   // namespace f4m_1404e4670

// @f4 0x1404e4820
namespace f4m_1404e4820 {
struct Node
{
    void* value;
    Node* next;
};

extern CRITICAL_SECTION DAT_1459d9f68;
extern Node DAT_1459d9fa0;

bool FUN_1404e4820(void* object)
{
    bool found = false;
    EnterCriticalSection(&DAT_1459d9f68);
    if (object != NULL)
    {
        Node* node = &DAT_1459d9fa0;
        while (node != NULL)
        {
            if (node->value == object)
            {
                found = true;
                break;
            }
            node = node->next;
        }
    }
    LeaveCriticalSection(&DAT_1459d9f68);
    return found;
}
}   // namespace f4m_1404e4820

// @f4 0x1404e4890
namespace f4m_1404e4890 {
struct RegistryObject;
struct CriticalSection;

extern CriticalSection DAT_1459d9f68;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CriticalSection*);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CriticalSection*);

struct RegistryLink
{
    RegistryObject* object;
    RegistryLink* next;
};

extern RegistryLink DAT_1459d9f90;

bool FUN_1404e4890(RegistryObject* object)
{
    bool found = false;
    EnterCriticalSection(&DAT_1459d9f68);
    if (object) {
        RegistryLink* link = &DAT_1459d9f90;
        do {
            if (link->object == object) {
                found = true;
                break;
            }
            link = link->next;
        } while (link);
    }
    LeaveCriticalSection(&DAT_1459d9f68);
    return found;
}
}   // namespace f4m_1404e4890

// @f4 0x1404e4900
namespace f4m_1404e4900 {
struct Node
{
    void* value;
    Node* next;
};

extern CRITICAL_SECTION DAT_1459d9f68;
extern Node DAT_1459d9fc0;

bool FUN_1404e4900(void* object)
{
    bool found = false;
    EnterCriticalSection(&DAT_1459d9f68);
    if (object != NULL)
    {
        Node* node = &DAT_1459d9fc0;
        while (node != NULL)
        {
            if (node->value == object)
            {
                found = true;
                break;
            }
            node = node->next;
        }
    }
    LeaveCriticalSection(&DAT_1459d9f68);
    return found;
}
}   // namespace f4m_1404e4900

// @f4 0x1404e4970
namespace f4m_1404e4970 {
struct CriticalSection;
extern "C" __declspec(dllimport) void __stdcall
EnterCriticalSection(CriticalSection *);
extern "C" __declspec(dllimport) void __stdcall
LeaveCriticalSection(CriticalSection *);
extern CriticalSection DAT_1459d9f68;
extern int DAT_1438cce00;
struct GameHeap;
extern GameHeap DAT_1438cc980;
extern void FUN_141b0f450(GameHeap *, int *);
extern void FUN_141b0f2e0(GameHeap *, void *, bool);
struct ObjectList;
extern void FUN_1400b4b70(ObjectList *, void *, void *);
struct ObjectList {
  void *object;
  ObjectList *next;
  ~ObjectList() { FUN_1400b4b70(this, 0, 0); }
  void operator delete(void *memory) {
    if (DAT_1438cce00 != 2)
      FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, memory, false);
  }
};
extern ObjectList DAT_1459d9fa0, DAT_1459d9f90, DAT_1459d9fc0, DAT_1459d9fb0;

void FUN_1404e4970(void *object) {
  if (object) {
    EnterCriticalSection(&DAT_1459d9f68);
    {
      ObjectList &head = DAT_1459d9fa0;
      if (head.next || head.object) {
        ObjectList *current = &head;
        ObjectList *previous = &head;
        do {
          if (current->object == object) {
            if (current == &head) {
              ObjectList *second = head.next;
              if (second) {
                head.next = second->next;
                head.object = second->object;
                second->next = 0;
                delete second;
              } else
                head.object = 0;
            } else {
              previous->next = current->next;
              current->next = 0;
              delete current;
            }
            break;
          }
          previous = current;
          current = current->next;
        } while (current);
      }
    }
    {
      ObjectList &head = DAT_1459d9f90;
      if (head.next || head.object) {
        ObjectList *current = &head;
        ObjectList *previous = &head;
        do {
          if (current->object == object) {
            if (current == &head) {
              ObjectList *second = head.next;
              if (second) {
                head.next = second->next;
                head.object = second->object;
                second->next = 0;
                delete second;
              } else
                head.object = 0;
            } else {
              previous->next = current->next;
              current->next = 0;
              delete current;
            }
            break;
          }
          previous = current;
          current = current->next;
        } while (current);
      }
    }
    {
      ObjectList &head = DAT_1459d9fc0;
      if (head.next || head.object) {
        ObjectList *current = &head;
        ObjectList *previous = &head;
        do {
          if (current->object == object) {
            if (current == &head) {
              ObjectList *second = head.next;
              if (second) {
                head.next = second->next;
                head.object = second->object;
                second->next = 0;
                delete second;
              } else
                head.object = 0;
            } else {
              previous->next = current->next;
              current->next = 0;
              delete current;
            }
            break;
          }
          previous = current;
          current = current->next;
        } while (current);
      }
    }
    {
      ObjectList &head = DAT_1459d9fb0;
      if (head.next || head.object) {
        ObjectList *current = &head;
        ObjectList *previous = &head;
        do {
          if (current->object == object) {
            if (current == &head) {
              ObjectList *second = head.next;
              if (second) {
                head.next = second->next;
                head.object = second->object;
                second->next = 0;
                delete second;
              } else
                head.object = 0;
            } else {
              previous->next = current->next;
              current->next = 0;
              delete current;
            }
            break;
          }
          previous = current;
          current = current->next;
        } while (current);
      }
    }
    LeaveCriticalSection(&DAT_1459d9f68);
  }
}
}   // namespace f4m_1404e4970

// @f4 0x1404e4d40
namespace f4m_1404e4d40 {
struct CriticalSection;
extern "C" __declspec(dllimport) void __stdcall
EnterCriticalSection(CriticalSection *);
extern "C" __declspec(dllimport) void __stdcall
LeaveCriticalSection(CriticalSection *);
extern CriticalSection DAT_1459d9f68;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager *, int *);

struct SceneState;
struct SceneTable {
  void (*base[6])();
  SceneState *(*getRoot)(SceneState *);
};
struct SceneState {
  SceneTable *methods;
  char objectState[0x100];
  unsigned flags;
  char fadeState[0x94];
  float fade;
  bool testFlag(unsigned bit) const {
    __int64 const &word = flags;
    return (word & (static_cast<size_t>(1) << bit)) != 0;
  }
};
struct TESObjectREFR;
struct ReferenceTable {
  void (*base[140])();
  SceneState *(*get3D)(TESObjectREFR *);
  void (*more[35])();
  void (*disable)(TESObjectREFR *);
};
struct TESObjectREFR {
  ReferenceTable *methods;
};
void FUN_14040da90(TESObjectREFR *, bool);
unsigned *FUN_140411410(TESObjectREFR *, unsigned *);
void FUN_140d241c0(const unsigned *);
extern bool DAT_1438c4e44;

typedef BSSimpleList<TESObjectREFR *> ReferenceList;
extern ReferenceList DAT_1459d9fa0, DAT_1459d9f90, DAT_1459d9fc0, DAT_1459d9fb0;
void FUN_1400b4b70(ReferenceList *, void *, void *);

static inline void releaseNode(ReferenceList *node) {
  node->m_pkNext = 0;
  FUN_1400b4b70(node, 0, 0);
  if (DAT_1438cce00 != 2)
    FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
  DAT_1438cc980.Deallocate(node, false);
}
static inline void popFront(ReferenceList &head) {
  ReferenceList *second = head.m_pkNext;
  if (second) {
    head.m_pkNext = second->m_pkNext;
    head.m_item = second->m_item;
    releaseNode(second);
  } else {
    head.m_item = 0;
  }
}
static inline void removeReference(ReferenceList &head, TESObjectREFR *ref) {
  if (head.m_pkNext || head.m_item) {
    ReferenceList *node = &head;
    ReferenceList *previous = &head;
    do {
      if (node->m_item == ref) {
        if (node == &head) {
          ReferenceList *second = head.m_pkNext;
          if (second) {
            head.m_pkNext = second->m_pkNext;
            head.m_item = second->m_item;
            releaseNode(second);
          } else {
            head.m_item = 0;
          }
        } else {
          previous->m_pkNext = node->m_pkNext;
          releaseNode(node);
        }
        break;
      }
      previous = node;
      node = node->m_pkNext;
    } while (node);
  }
}
struct Script {
  static void RunDelayedScriptActionsOnReferences();
};
// src: PC_PDB_2019 0x1404e4d40
void Script::RunDelayedScriptActionsOnReferences() {
  EnterCriticalSection(&DAT_1459d9f68);
  while (DAT_1459d9fa0.m_pkNext || DAT_1459d9fa0.m_item) {
    TESObjectREFR *ref = DAT_1459d9fa0.m_item;
    popFront(DAT_1459d9fa0);
    FUN_14040da90(ref, true);
  }
  while (DAT_1459d9f90.m_pkNext || DAT_1459d9f90.m_item) {
    TESObjectREFR *ref = DAT_1459d9f90.m_item;
    popFront(DAT_1459d9f90);
    ref->methods->disable(ref);
  }
  for (ReferenceList *node = &DAT_1459d9fc0; node;) {
    ReferenceList *next = node->m_pkNext;
    if (!next && !node->m_item)
      break;
    TESObjectREFR *ref = node->m_item;
    SceneState *scene = ref->methods->get3D(ref);
    if (!scene || !scene->testFlag(14) ||
        !(scene = scene->methods->getRoot(scene)) ||
        (!scene->testFlag(15) && DAT_1438c4e44 && scene->fade <= 0.0f)) {
      ref->methods->disable(ref);
      removeReference(DAT_1459d9fc0, ref);
      next = node != &DAT_1459d9fc0 ? next : &DAT_1459d9fc0;
    }
    node = next;
  }
  while (DAT_1459d9fb0.m_pkNext || DAT_1459d9fb0.m_item) {
    TESObjectREFR *ref = DAT_1459d9fb0.m_item;
    popFront(DAT_1459d9fb0);
    unsigned handle;
    FUN_140d241c0(FUN_140411410(ref, &handle));
  }
  LeaveCriticalSection(&DAT_1459d9f68);
}
}   // namespace f4m_1404e4d40
