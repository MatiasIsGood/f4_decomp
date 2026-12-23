// src/f4staging/f4blk_1404e0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSimpleList.h"
#include <string.h>
#include <ctype.h>
#include "MemoryManager.h"
#include "BSFixedString.h"
#include <stdlib.h>

// @f4 0x1404e7180
#pragma push_macro("MemoryManager_1404e7180")
namespace f4m_1404e7180 {
// addr: 0x1404e7180
// src: Fallout calloc wrapper ourCalloc (PC_PDB_2019 0x1404e7180)

extern "C" void* __cdecl memset(void* dst, int val, size_t count);

void* FUN_1404e7180(unsigned __int64 aNum, unsigned __int64 aSize);

#define MemoryManager_1404e7180 MemoryManager
class MemoryManager_1404e7180
{
    friend void* FUN_1404e7180(unsigned __int64 aNum, unsigned __int64 aSize);
protected:
    static void UpdateInitState(char* aManager, unsigned int* aState);
public:
    void* Allocate(unsigned __int64 aSize, unsigned int aAlignment, bool aAligned);
};

extern unsigned int DAT_1438cce00;
extern MemoryManager_1404e7180 DAT_1438cc980;

void* FUN_1404e7180(unsigned __int64 aNum, unsigned __int64 aSize)
{
    aSize *= aNum;
    if (DAT_1438cce00 != 2)
        MemoryManager_1404e7180::UpdateInitState((char*)&DAT_1438cc980, &DAT_1438cce00);
    void* p = DAT_1438cc980.Allocate(aSize, 0, false);
    memset(p, 0, aSize);
    return p;
}
}   // namespace f4m_1404e7180
#pragma pop_macro("MemoryManager_1404e7180")

// @f4 0x1404e7250
namespace f4m_1404e7250 {
extern void* DAT_1458cd0a0;

void FUN_14000eea0(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1404e7250(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_14000eea0(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1404e7250

// @f4 0x1404e72a0
namespace f4m_1404e72a0 {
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

bool FUN_1404e72a0(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458cd0a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_14000e040(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_1404e72a0

// @f4 0x1404e72f0
namespace f4m_1404e72f0 {
class DynamicMemoryManagementPol;
class Script;
class ScriptVariable;
struct SCRIPT_REFERENCED_OBJECT;
struct SCRIPT_LINE;

template <class T, int N, class Policy>
class BSStringT
{
public:
    bool Set(const T* apString, size_t aLength);

    T* pString;
    unsigned int uiLength;
};

extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;
extern const char DAT_142c4bb83[];

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void* Allocate(size_t aSize, unsigned int aAlignment, bool abAligned);

protected:
    static void UpdateInitState(char* pBuffer, unsigned int* pFence);
};

struct SCRIPT_HEADER
{
    unsigned int uiUnknown0;
    unsigned int uiUnknown4;
    unsigned int uiUnknown8;
    unsigned int uiUnknownC;
    unsigned int uiUnknown10;

};

class ScriptCompileData
{
public:
    ScriptCompileData();

    const char* input;
    unsigned int uiInputOffset;
    unsigned int eCompilerIndex;
    BSStringT<char, -1, DynamicMemoryManagementPol> cScriptName;
    unsigned int eLastError;
    bool bIsPartialScript;
    unsigned int uiLastLineNumber;
    char* pOutput;
    unsigned int uiOutputOffset;
    SCRIPT_HEADER header;
    BSSimpleList<ScriptVariable*> listVariables;
    BSSimpleList<SCRIPT_REFERENCED_OBJECT*> listRefObjects;
    Script* pCurrentScript;
    BSSimpleList<SCRIPT_LINE*> listLines;
};

// src: PC_PDB_2019 0x1404e72f0
ScriptCompileData::ScriptCompileData()
{
    cScriptName.pString = 0;
    cScriptName.uiLength = 0;
    listVariables.m_item = 0;
    listVariables.m_pkNext = 0;
    listRefObjects.m_item = 0;
    listRefObjects.m_pkNext = 0;
    listLines.m_item = 0;
    listLines.m_pkNext = 0;
    uiLastLineNumber = 0;
    uiInputOffset = 0;
    uiOutputOffset = 0;
    char* pBuffer = static_cast<char*>(MemoryManager::GetSingleton().Allocate(0x4000, 0, false));
    memset(pBuffer, 0, 0x4000);
    pOutput = pBuffer;
    memset(pBuffer, 0, 8);
    memset(&header, 0, sizeof(header));
    memset(pOutput, 0, 8);
    bIsPartialScript = false;
    eCompilerIndex = 0;
    pCurrentScript = 0;
    cScriptName.Set(DAT_142c4bb83, 0);
    eLastError = 0;
}
}   // namespace f4m_1404e72f0

// @f4 0x1404e73e0
namespace f4m_1404e73e0 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;

void FUN_1404e7950(void* object);
void FUN_1404e7a30(void* object);
void FUN_1404e7b60(void* object);
void FUN_1404ee290(void* member);
void FUN_1404e5cf0(void* member);
void FUN_1404e5d90(void* member);
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, int flags);

struct BufferedContainer {
    char field_00[0x10];
    void* buffer;
    char field_18[0x18];
    void* storage;
    char field_38[0x18];
    char member_50[0x10];
    char member_60[0x18];
    char member_78[8];
};

inline void FreeMemory(void* memory)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, memory, 0);
}

// Releases the object's storage, tears down its members and frees its buffer.
void FUN_1404e73e0(BufferedContainer* object)
{
    FUN_1404e7950(object);
    FUN_1404e7a30(object);
    FUN_1404e7b60(object);
    FreeMemory(object->storage);
    FUN_1404ee290(object->member_78);
    FUN_1404e5cf0(object->member_60);
    FUN_1404e5d90(object->member_50);
    if (object->buffer) {
        FreeMemory(object->buffer);
        object->buffer = 0;
    }
}
}   // namespace f4m_1404e73e0

// @f4 0x1404e74a0
namespace f4m_1404e74a0 {
enum COMPILER_NAME : int;
enum SCRIPT_ERROR : int;
enum SCRIPT_OUTPUT : int;
struct SCRIPT_REFERENCED_OBJECT;
struct SCRIPT_LINE;
struct TESFileCollection;

// src: PDB 1.10.155
struct BSStringT
{
    char* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};

// src: PDB 1.10.155
struct SCRIPT_LOCAL
{
    unsigned int uiID;
    float fValue;
    bool bIsInteger;
};

// src: PDB 1.10.155
struct ScriptVariable
{
    SCRIPT_LOCAL data;
    BSStringT cName;
};

// src: PDB 1.10.155
struct SCRIPT_HEADER
{
    unsigned int variableCount;
    unsigned int refObjectCount;
    unsigned int dataSize;
    unsigned int m_uiLastID;
    bool bIsQuestScript;
    bool bIsMagicEffectScript;
    bool bIsCompiled;
};

// src: PDB 1.10.155
class TESForm
{
public:
    enum FormType : uint8_t
    {
        kGlobal = 11 // src: reasoned name for the global-variable form type
    };

    void* pVtbl;
    TESFileCollection* pSourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    uint16_t sInGameFormFlags;
    FormType cFormType;
};

// src: PC_PDB_2019 0x1404e74a0
struct SCRIPT_WORD
{
    char pText[512];
    unsigned int uiRefObjectIndex;
    char cVariableType;
    SCRIPT_OUTPUT eFunctionCode;
    unsigned int uiVariableID;
    TESForm* pForm;
};

class Script
{
public:
    char FindVariable(const char* apText, unsigned int* apVariableID) const; // src: PC_PDB_2019 0x1404e3000
};

// src: PC_PDB_2019 0x1404e74a0
class ScriptCompileData
{
public:
    bool GetVariable(SCRIPT_WORD* apCurrentWord);
    bool GetReferencedObject(SCRIPT_WORD* apCurrentWord, bool abSearchVariables, bool abAllowPlayer); // src: PC_PDB_2019 0x1404e7620

    const char* input;
    unsigned int uiInputOffset;
    COMPILER_NAME eCompilerIndex;
    BSStringT cScriptName;
    SCRIPT_ERROR eLastError;
    bool bIsPartialScript;
    unsigned int uiLastLineNumber;
    char* pOutput;
    unsigned int uiOutputOffset;
    SCRIPT_HEADER header;
    BSSimpleList<ScriptVariable*> listVariables;
    BSSimpleList<SCRIPT_REFERENCED_OBJECT*> listRefObjects;
    Script* pCurrentScript;
    BSSimpleList<SCRIPT_LINE*> listLines;
};

TESForm* FUN_140152eb0(const char* apEditorID);

// src: PC_PDB_2019 0x1404e74a0
bool ScriptCompileData::GetVariable(SCRIPT_WORD* apCurrentWord)
{
    const size_t wordLength = strlen(apCurrentWord->pText);
    if (apCurrentWord->pForm)
    {
        apCurrentWord->uiVariableID = 0;
        return false;
    }
    if (apCurrentWord->uiRefObjectIndex)
    {
        apCurrentWord->uiVariableID = 0;
        apCurrentWord->cVariableType = 0;
        return false;
    }
    apCurrentWord->uiVariableID = 0;

    for (const BSSimpleList<ScriptVariable*>* node = &listVariables; node; node = node->m_pkNext)
    {
        const ScriptVariable* variable = node->m_item;
        if (!variable)
            break;

        if (_strnicmp(variable->cName.pString ? variable->cName.pString : "", apCurrentWord->pText, wordLength) == 0)
        {
            const char* name = variable->cName.pString ? variable->cName.pString : "";
            const unsigned char next = static_cast<unsigned char>(name[wordLength]);
            if (!isalnum(next) && next != '-' && next != '_')
            {
                apCurrentWord->cVariableType = variable->data.bIsInteger ? 's' : 'f';
                apCurrentWord->uiVariableID = variable->data.uiID;
                return true;
            }
        }
    }

    if (pCurrentScript)
    {
        apCurrentWord->cVariableType = pCurrentScript->FindVariable(apCurrentWord->pText, &apCurrentWord->uiVariableID);
        if (apCurrentWord->cVariableType)
            return true;
    }

    const TESForm* form = FUN_140152eb0(apCurrentWord->pText);
    bool foundGlobal;
    if (form && form->cFormType == TESForm::kGlobal && GetReferencedObject(apCurrentWord, false, false))
    {
        apCurrentWord->cVariableType = 'G';
        foundGlobal = true;
    }
    else
    {
        apCurrentWord->cVariableType = 0;
        foundGlobal = false;
    }
    apCurrentWord->uiVariableID = 0;
    return foundGlobal;
}
}   // namespace f4m_1404e74a0

// @f4 0x1404e78f0
namespace f4m_1404e78f0 {
extern uint8_t DAT_142c4bb83[];
extern uint64_t FUN_1404eb730(uint64_t, uint64_t, uint64_t);

uint8_t FUN_1404e78f0(int64_t argument1)
{
  uint64_t *value1;
  uint64_t *value2;
  uint64_t value3;
  uint8_t *value4;

  value2 = (uint64_t *)(argument1 + 0x60);
  do {
    if ((value2 == (uint64_t *)0x0) ||
       (value1 = (uint64_t *)*value2, value1 == (uint64_t *)0x0)) {
      return (1);
    }
    value2 = (uint64_t *)value2[1];
  } while ((value1[2] != 0) || (*(int *)(value1 + 3) != 0));
  value4 = (uint8_t *)DAT_142c4bb83;
  if ((uint8_t *)*value1 != (uint8_t *)0x0) {
    value4 = (uint8_t *)*value1;
  }
  value3 = FUN_1404eb730((uint64_t)(argument1), (uint64_t)("Unknown referenced object \'%s\'."), (uint64_t)(value4));
  return (uint8_t)(value3 & 0xffffffffffffff00);
}
}   // namespace f4m_1404e78f0

// @f4 0x1404e7950
namespace f4m_1404e7950 {
struct SCRIPT_LINE;

bool FUN_1404ee6f0(const BSSimpleList<SCRIPT_LINE*>* apList);                                                    // BSSimpleList<SCRIPT_LINE*>::IsEmpty
void FUN_1404ee710(BSSimpleList<SCRIPT_LINE*>* apList, void (*apCallback)(BSSimpleList<SCRIPT_LINE*>*, void*), void* apData);   // ::RemoveAll

// Removes the list's first item (its node is moved up, the second node freed).
inline void RemoveHead(BSSimpleList<SCRIPT_LINE*>* apList)
{
    BSSimpleList<SCRIPT_LINE*>* pNext = apList->m_pkNext;
    if (pNext) {
        apList->m_pkNext = pNext->m_pkNext;
        apList->m_item = pNext->m_item;
        pNext->m_pkNext = 0;
        FUN_1404ee710(pNext, 0, 0);
        MemoryManager::Instance().Deallocate(pNext, false);
    } else {
        apList->m_item = 0;
    }
}

// src: PC_PDB_2019 (layout of the fields this function uses)
class ScriptCompileData {
public:
    void ClearAllScriptLines();

    char acUnknown00[0x78];                       // 0x00 (input, output, header, variables, references, script)
    BSSimpleList<SCRIPT_LINE*> listLines;         // 0x78
};

// src: PC_PDB_2019 0x1404e7950
void ScriptCompileData::ClearAllScriptLines()
{
    BSSimpleList<SCRIPT_LINE*>* pList = &listLines;
    {
        while (pList && !FUN_1404ee6f0(pList)) {
            SCRIPT_LINE* pLine = pList->m_item;
            MemoryManager::Instance().Deallocate(pLine, false);
            RemoveHead(pList);
        }
    }
}
}   // namespace f4m_1404e7950

// @f4 0x1404e7a30
namespace f4m_1404e7a30 {
extern int32_t DAT_1438cce00;
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

struct SCRIPT_REFERENCED_OBJECT {
    char* pName;
};

typedef BSSimpleList<SCRIPT_REFERENCED_OBJECT*> RefObjectList;

bool FUN_1404e69b0(RefObjectList* list);
void FUN_1404e6cb0(RefObjectList* list, void (*destroy)(RefObjectList*, void*), void* arg);

struct ScriptCompileData {
    const char* input;
    uint32_t uiInputOffset;
    int32_t eCompilerIndex;
    char cScriptName[16];
    int32_t eLastError;
    bool bIsPartialScript;
    uint32_t uiLastLineNumber;
    char* pOutput;
    uint32_t uiOutputOffset;
    char header[20];
    char listVariables[16];
    RefObjectList listRefObjects;
    void* pCurrentScript;
    char listLines[16];

    void ClearAllReferenceObjects();
};

inline void FreeBlock(void* block) {
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}

inline void DestroyFront(RefObjectList* list) {
    SCRIPT_REFERENCED_OBJECT* object = list->m_item;
    if (object) {
        if (object->pName) {
            FreeBlock(object->pName);
            object->pName = 0;
        }
        FreeBlock(object);
    }
    RefObjectList* next = list->m_pkNext;
    if (next) {
        list->m_pkNext = next->m_pkNext;
        list->m_item = next->m_item;
        next->m_pkNext = 0;
        FUN_1404e6cb0(next, 0, 0);
        FreeBlock(next);
    } else {
        list->m_item = 0;
    }
}

// src: PC_PDB_2019 0x1404e7a30
void ScriptCompileData::ClearAllReferenceObjects() {
    RefObjectList* list = &listRefObjects;
    while (list && !FUN_1404e69b0(list))
        DestroyFront(list);
}
}   // namespace f4m_1404e7a30

// @f4 0x1404e7b60
namespace f4m_1404e7b60 {
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);

static inline void HeapFree(void* memory) {
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    DAT_1438cc980.Deallocate(memory, false);
}

struct Current {
    uint64_t unk00;
    uint64_t unk08;
    void* buffer;
};

struct Node {
    Current* current;
    Node* link;
};

struct NodeList {
    Current* current;
    Node* top;
};

struct Owner {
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
    NodeList list;
};

bool FUN_1404e69d0(NodeList* list);
void FUN_1404e6d80(Node* node, int a, int b);

void FUN_1404e7b60(Owner* owner)
{
    NodeList* list = &owner->list;
    {
        while (list && !FUN_1404e69d0(list)) {
            Current* cur = list->current;
            if (cur) {
                void* buf = cur->buffer;
                if (buf) {
                    HeapFree(buf);
                    cur->buffer = 0;
                }
                HeapFree(cur);
            }
            Node* node = list->top;
            if (node) {
                list->top = node->link;
                list->current = node->current;
                node->link = 0;
                FUN_1404e6d80(node, 0, 0);
                HeapFree(node);
            } else {
                list->current = 0;
            }
        }
    }
}
}   // namespace f4m_1404e7b60

// @f4 0x1404e7c90
namespace f4m_1404e7c90 {
// Returns the object itself.
void* FUN_1404e7c90(void* self) { return self; }
}   // namespace f4m_1404e7c90

// @f4 0x1404e7ca0
namespace f4m_1404e7ca0 {
// Does nothing (an empty override or callback).
void FUN_1404e7ca0()
{
}
}   // namespace f4m_1404e7ca0

// @f4 0x1404e7cb0
namespace f4m_1404e7cb0 {
struct ScriptCompileData
{
    void* m0;
    char pad8[0x4];
    int m0c;
    bool m10[20];
    uint8_t m24;
    uint8_t pad25[0x4b];
    void* m70;
    unsigned char permtail[16];
};

extern uint64_t DAT_1436f3120[];
void FUN_140044040(void*, void*, int);
extern "C" void FUN_1404e72f0(ScriptCompileData*);
void FUN_1404e73e0(ScriptCompileData*);
uint8_t FUN_1404eb860(void*, void*, ScriptCompileData*);

uint8_t FUN_1404e7cb0(void* a1, void* a2, uint64_t a3, int a4)
{
    __declspec(align(8)) ScriptCompileData compileData;
    void* saved = a2;

    FUN_1404e72f0(&compileData);
    compileData.m0c = a4;
    compileData.m24 = 1;
    compileData.m70 = saved;
    if (a4 != 1)
    {
        uint64_t vtable = *(uint64_t*)saved;
        if ((((int(*)(void*))((void**)vtable)[0x1c8 / 8])(saved)) != 0)
        {
            void** t1 = *(void***)compileData.m70;
            void* str = ((void*(*)(void*))t1[0x1d0 / 8])(compileData.m70);
            FUN_140044040((&compileData.m10)[0], str, 0);
            goto done;
        }
    }
    int idx = compileData.m0c;
    void* str = (void*)DAT_1436f3120[idx];
    FUN_140044040(compileData.m10, str, 0);
done:
    compileData.m0 = (void *)(*(uint64_t*)((uint8_t*)saved + 0x38));
    uint8_t result = FUN_1404eb860(a1, saved, &compileData);
    FUN_1404e73e0(&compileData);
    return result;
}
}   // namespace f4m_1404e7cb0

// @f4 0x1404e7d80
namespace f4m_1404e7d80 {
struct Source_1404e7d80 {
    uint64_t unk00;           
    uint64_t unk08;           
    uint64_t unk10;           
    uint64_t unk18;           
    uint64_t unk20;           
    uint64_t unk28;           
    uint64_t unk30;           
    void* unk38;              
};

struct Context_1404e7d80 {
    void* object;             
    uint32_t unk08;           
    uint32_t argument;        
    uint32_t unk10;           
    uint32_t unk14;           
    uint32_t unk18;           
    uint32_t unk1c;           
    uint32_t unk20;           
    bool flag;                
    uint8_t unk25[0x4b];      
    Source_1404e7d80* source; 
    uint64_t unk78;           
    uint64_t unk80;           
    uint64_t unk88;           
};

void FUN_1404e72f0(Context_1404e7d80* context);
bool FUN_1404eb860(void* owner, Source_1404e7d80* source, Context_1404e7d80* context);
void FUN_1404e73e0(Context_1404e7d80* context);

bool FUN_1404e7d80(void* owner, Source_1404e7d80* source, uint32_t argument)
{
    Context_1404e7d80 context;
    FUN_1404e72f0(&context);
    context.object = source->unk38;
    context.argument = argument;
    context.source = source;
    context.flag = false;
    bool result = FUN_1404eb860(owner, source, &context);
    FUN_1404e73e0(&context);
    return result;
}
}   // namespace f4m_1404e7d80

// @f4 0x1404e7e00
namespace f4m_1404e7e00 {
class TESForm;
class TESObjectREFR;
class TESFile;

class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
    virtual uint32_t GetFormComponentType() const;
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void CopyComponent(BaseFormComponent* copy);
    virtual void CopyComponent(BaseFormComponent* copy, TESForm* owner);
};

class TESForm : public BaseFormComponent
{
public:
    virtual void InitializeData();
    virtual void ClearData();
    virtual bool Load(TESFile* file);
    virtual bool LoadPartial(TESFile* file);
    virtual bool LoadEdit(TESFile* file);
    virtual TESForm* CreateDuplicateForm(bool createEditorID, void* copyMap);
    virtual bool AddChange(uint32_t changeFlags);
    virtual void RemoveChange(uint32_t changeFlags);
    virtual bool FindInFileFast(TESFile* file);
    virtual bool CheckSaveGame(void* saveGameBuffer) const;
    virtual void SaveGame(void* saveGameBuffer);
    virtual void LoadGame(void* loadGameBuffer);
    virtual void InitLoadGame(void* loadGameBuffer);
    virtual void FinishLoadGame(void* loadGameBuffer);
    virtual void Revert(void* loadGameBuffer);
    virtual void InitItemImpl();
    virtual TESFile* GetRevertFile() const;
    virtual TESFile* GetDescriptionOwnerFile() const;
    virtual uint8_t GetSavedFormType() const;
    virtual void GetFormDetailedString(char* dest, uint32_t size) const;
    virtual bool GetKnown() const;
    virtual bool GetRandomAnim() const;
    virtual bool GetPlayable(const void* data) const;
    virtual bool IsHeadingMarker() const;
    virtual bool IsHeadtrackMarker() const;
    virtual bool GetDangerous() const;
    virtual bool QHasCurrents() const;
    virtual bool GetObstacle() const;
    virtual bool QIsLODLandObject() const;
    virtual bool GetOnLocalMap() const;
    virtual bool GetMustUpdate() const;
    virtual void SetOnLocalMap(bool value);
    virtual bool GetIgnoredBySandbox() const;
    virtual void SetDelete(bool deleted);
    virtual void SetAltered(bool altered);
    virtual void SaveObjectBound();
    virtual void LoadObjectBound(TESFile* file);
    virtual void SavePreviewTransform(uint32_t chunk);
    virtual void LoadPreviewTransform(TESFile* file);
    virtual bool IsBoundObject() const;
    virtual bool IsObject() const;
    virtual bool IsMagicItem() const;
    virtual bool IsWater() const;
    virtual TESObjectREFR* IsReference();
    virtual const TESObjectREFR* IsReference() const;
    virtual uint32_t GetRefCount() const;
    virtual const char* GetTextForParsedSubTag(const void* subTag) const;
    virtual void Copy(TESForm* copy);
    virtual bool BelongsInGroup(void* groupForm, bool allowParentGroups, bool currentOnly);
    virtual void CreateGroupData(void* outGroupForm, void* parentGroup);
    virtual uint32_t GetFormEditorIDLength() const;
    virtual const char* GetFormEditorID() const;

    uint8_t GetFormType() const { return formType; }

    TESFile** sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
    uint8_t field_1b;
};

class TESObjectREFR : public TESForm
{
public:
    char field_20[0xc0];
    TESForm* objectReference;
};

class Actor : public TESObjectREFR
{
};

class TESObjectCELL : public TESForm
{
public:
    bool IsInterior() const { return (cellFlags & 1) != 0; }

    char field_20[0x20];
    uint16_t cellFlags;
};

class TESQuest : public TESForm
{
};

class MagicItem : public TESForm
{
};

class SpellItem : public MagicItem
{
};

class TESObject : public TESForm
{
};

class TESObjectBOOK : public TESObject
{
};

class TESActorBase : public TESObject
{
};

class EffectSetting : public TESForm
{
};

class TESPackage : public TESForm
{
};

class TESCombatStyle : public TESForm
{
};

class BGSListForm : public TESForm
{
};

class BGSMenuIcon : public TESForm
{
};

class BGSPerk : public TESForm
{
};

class BGSNote : public TESForm
{
};

class BGSEncounterZone : public TESForm
{
};

class TESIdleForm : public TESForm
{
};

class BGSKeyword : public TESForm
{
};

class BGSLocationRefType : public BGSKeyword
{
};

class BGSBaseAlias
{
public:
    virtual ~BGSBaseAlias();

    BSFixedString aliasName;
    TESQuest* owningQuest;
    uint32_t aliasID;
};

struct Script
{
    char field_0[0x58];
    TESQuest* ownerQuest;
    TESQuest* GetOwnerQuest() const { return ownerQuest; }
};

struct ScriptCompileData
{
    char field_0[0x70];
    Script* script;
};

struct ScriptLineBuffer
{
    uint32_t lineNumber;
    char line[0x200];
    uint32_t lineLength;
    uint32_t lineOffset;
    char output[0x200];
    uint32_t outputLength;
};

struct ScriptParameter
{
    const char* name;
    int type;
    bool optional;
};

struct ScriptParameterTypeInfo
{
    int type;
    bool lookForVariable;
    bool isReference;
};

struct SCRIPT_WORD
{
    SCRIPT_WORD()
    {
        refIndex = 0;
        variableID = 0;
        variableType = 0;
        functionCode = 0;
        form = 0;
        memset(text, 0, sizeof(text));
    }

    char text[0x200];
    uint32_t refIndex;
    char variableType;
    uint32_t functionCode;
    uint32_t variableID;
    TESForm* form;
};

// A form-factory visitor that finds the form type whose name matches.
struct FindObjectTypeHelper
{
    const void* const* vtable;
    const char* typeName;
    int formType;
};

struct MovementSelectIdleState
{
    uint32_t field_0;
    uint32_t field_4;
};

// A movement enumeration visitor that finds the idle state whose name matches.
struct FindMovementIdleEnumHelper
{
    const void* const* vtable;
    MovementSelectIdleState fromState;
    MovementSelectIdleState toState;
    const char* stateName;
    bool found;
};

struct ConsoleManager;

extern ScriptParameterTypeInfo DAT_1437110e0[];
extern TESForm* DAT_1459d6f30;
extern ConsoleManager* DAT_1458e0ae0;
extern const char* DAT_1436e04c0[];
extern const char* DAT_1437152b0[];
extern const char* DAT_1436d6390[];
extern const char* DAT_1437346d0[];
extern const char* DAT_1437144a0[];
extern const void* const DAT_142c989a8[];
extern const void* const DAT_142c989c0[];

int FUN_1404ed510(ScriptCompileData* compileData, SCRIPT_WORD* word, char* line, uint32_t* lineOffset, bool lookForVariable,
                  bool unknown);
bool FUN_1404e7620(ScriptCompileData* compileData, SCRIPT_WORD* word, bool unknown1, bool unknown2);
void FUN_1404eb730(ScriptCompileData* compileData, const char* format, ...);
void FUN_141262e90(ConsoleManager* console, const char* format, ...);
bool FUN_14014f1f0(uint8_t formType);
void* FUN_1404011f0(TESObjectREFR* reference);
bool FUN_1404c5cc0(const char* text);
bool FUN_1404c5d20(const char* text);
BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
void FUN_141b41e60(BSFixedString* string);
const char* FUN_141b41fe0(const BSFixedString* string);
bool FUN_1401e1600(const BSFixedString* name, uint32_t* stat);
int FUN_141b10470(uint32_t* result, const char* text, int unknown1, uint32_t unknown2);
BGSBaseAlias* FUN_1405d9930(TESQuest* quest, const BSFixedString* name);
int FUN_141cc6690(const BSFixedString* name);
void FUN_140151d00(FindObjectTypeHelper* visitor);
void FUN_140151b50(FindObjectTypeHelper* visitor);
void FUN_1424f3970(FindMovementIdleEnumHelper* visitor);
void FUN_1424f39f0(FindMovementIdleEnumHelper* visitor);
void FUN_1424f3950(FindMovementIdleEnumHelper* visitor);
const char* FUN_14007b9e0(int source);
const char* FUN_14007ba10(int state);

inline void InitMovementIdleHelper(FindMovementIdleEnumHelper* helper, const char* stateName)
{
    helper->vtable = DAT_142c989c0;
    helper->fromState.field_0 = 0;
    helper->fromState.field_4 = 0;
    helper->toState.field_0 = 0;
    helper->toState.field_4 = 0;
    helper->found = false;
    helper->stateName = stateName;
}

inline void WriteIdleState(ScriptLineBuffer* line, const MovementSelectIdleState& state)
{
    uint32_t* dest = reinterpret_cast<uint32_t*>(&line->output[line->outputLength]);
    dest[0] = state.field_0;
    dest[1] = state.field_4;
}

inline Actor* AsActor(TESObjectREFR* reference)
{
    return reference->formType == 0x41 ? static_cast<Actor*>(reference) : 0;
}

// Copies a word for use as a format argument, with every '%' replaced by '0'.
inline void CopySafeText(char* dest, const char* text)
{
    const char* source = text;
    while (*source && static_cast<unsigned int>(source - text) < 0x1ff)
    {
        *dest++ = *source == '%' ? '0' : *source;
        ++source;
    }
    *dest = 0;
}

// Compiles the parameters of a script command line: reads each word, checks it against the parameter type and
// writes its compiled form to the line's output.
// src: console diagnostics name ScriptCompiler::StandardCompile.
bool ScriptCompilerStandardCompile(unsigned short parameterCount, const ScriptParameter* parameters, ScriptLineBuffer* line,
                   ScriptCompileData* compileData)
{
    line->lineOffset = 0;
    char* countDestination = &line->output[line->outputLength];
    *reinterpret_cast<unsigned short*>(countDestination) = parameterCount;
    line->outputLength += 2;

    for (short index = 0; index < parameterCount; ++index)
    {
        bool lookForVariable = DAT_1437110e0[parameters[index].type].lookForVariable;
        SCRIPT_WORD word;
        int length = FUN_1404ed510(compileData, &word, line->line, &line->lineOffset, lookForVariable, false);
        if (!length)
        {
            if (!parameters[index].optional)
            {
                FUN_1404eb730(compileData, "Missing parameter %s.\r\nCompiled script not saved!", parameters[index].name);
                return false;
            }
            *reinterpret_cast<unsigned short*>(countDestination) = index;
            return true;
        }

        if (!lookForVariable && (word.refIndex || word.variableType))
        {
            FUN_1404eb730(compileData, "Parameter %s may not be a variable.\r\nCompiled script not saved!",
                          parameters[index].name);
            return false;
        }

        bool isNullReference = false;
        if (DAT_1437110e0[parameters[index].type].isReference &&
            (!FUN_1404e7620(compileData, &word, false, false) || !word.refIndex))
        {
            if (!parameters[index].optional || (_stricmp(word.text, "0") && _stricmp(word.text, "nullptr")))
            {
                char safeText[0x200];
                CopySafeText(safeText, word.text);
                FUN_1404eb730(compileData, "Item '%s' not found for parameter %s.\r\nCompiled script not saved!", safeText,
                              parameters[index].name);
                return false;
            }
            isNullReference = true;
        }

        if (DAT_1437110e0[parameters[index].type].isReference)
        {
            if (!isNullReference)
            {
                switch (parameters[index].type)
                {
                case 3:
                    if (!word.variableID && (!word.form || !FUN_14014f1f0(word.form->GetFormType())))
                    {
                        char safeText[0x200];
                        CopySafeText(safeText, word.text);
                        FUN_1404eb730(compileData,
                                      "Invalid inventory object '%s' for parameter %s.\r\nCompiled script not saved!",
                                      safeText, parameters[index].name);
                        return false;
                    }
                    break;

                case 53:
                    if (!word.variableID &&
                        (!word.form || (!FUN_14014f1f0(word.form->GetFormType()) && word.form->GetFormType() != 0x5e)))
                    {
                        char safeText[0x200];
                        CopySafeText(safeText, word.text);
                        FUN_1404eb730(compileData,
                                      "Invalid inventory object '%s' for parameter %s.\r\nCompiled script not saved!",
                                      safeText, parameters[index].name);
                        return false;
                    }
                    break;

                case 56:
                    if (!word.variableID && (!word.form || (!word.form->IsObject() && word.form->GetFormType() != 0x5e)))
                    {
                        char safeText[0x200];
                        CopySafeText(safeText, word.text);
                        FUN_1404eb730(compileData, "Invalid object '%s' for parameter %s.\r\nCompiled script not saved!",
                                      safeText, parameters[index].name);
                        return false;
                    }
                    break;

                case 4:
                case 6:
                case 24:
                case 26:
                    if (!word.variableID)
                    {
                        TESObjectREFR* reference = dynamic_cast<TESObjectREFR*>(word.form);
                        if (!reference)
                        {
                            char safeText[0x200];
                            CopySafeText(safeText, word.text);
                            FUN_1404eb730(compileData,
                                          "Invalid object reference '%s' for parameter %s.\r\nCompiled script not saved!",
                                          safeText, parameters[index].name);
                            return false;
                        }

                        switch (parameters[index].type)
                        {
                        case 26:
                            if (!FUN_1404011f0(reference))
                            {
                                char safeText[0x200];
                                CopySafeText(safeText, word.text);
                                FUN_1404eb730(
                                    compileData,
                                    "Invalid container reference '%s' for parameter %s.\r\nCompiled script not saved!",
                                    safeText, parameters[index].name);
                                return false;
                            }
                            break;

                        case 24:
                            if (reference->objectReference != DAT_1459d6f30)
                            {
                                char safeText[0x200];
                                CopySafeText(safeText, word.text);
                                FUN_1404eb730(compileData,
                                              "Invalid map marker '%s' for parameter %s.\r\nCompiled script not saved!",
                                              safeText, parameters[index].name);
                                return false;
                            }
                            break;

                        case 6:
                            if (!AsActor(reference))
                            {
                                char safeText[0x200];
                                CopySafeText(safeText, word.text);
                                FUN_1404eb730(compileData,
                                              "Invalid actor '%s' for parameter %s.\r\nCompiled script not saved!",
                                              safeText, parameters[index].name);
                                return false;
                            }
                            break;
                        }
                    }
                    break;

                case 7:
                    if (!word.variableID &&
                        (!word.form || (!dynamic_cast<SpellItem*>(word.form) && !dynamic_cast<TESObjectBOOK*>(word.form))))
                    {
                        char safeText[0x200];
                        CopySafeText(safeText, word.text);
                        FUN_1404eb730(compileData,
                                      "Invalid spell item '%s' for parameter %s.\r\nCompiled script not saved!", safeText,
                                      parameters[index].name);
                        return false;
                    }
                    break;

                case 9: {
                    TESObjectCELL* cell = dynamic_cast<TESObjectCELL*>(word.form);
                    if (!word.variableID && (!cell || !cell->IsInterior()))
                    {
                        char safeText[0x200];
                        CopySafeText(safeText, word.text);
                        FUN_1404eb730(compileData,
                                      "Invalid interior cell '%s' for parameter %s.\r\nCompiled script not saved!",
                                      safeText, parameters[index].name);
                        return false;
                    }
                }
                break;

                case 50: {
                    BGSEncounterZone* zone = dynamic_cast<BGSEncounterZone*>(word.form);
                    if (!word.variableID && !zone)
                    {
                        char safeText[0x200];
                        CopySafeText(safeText, word.text);
                        FUN_1404eb730(compileData,
                                      "Invalid encounter zone '%s' for parameter %s.\r\nCompiled script not saved!",
                                      safeText, parameters[index].name);
                        return false;
                    }
                }
                break;

                case 59: {
                    BGSKeyword* keyword = dynamic_cast<BGSKeyword*>(word.form);
                    if (!word.variableID && !keyword)
                    {
                        char safeText[0x200];
                        CopySafeText(safeText, word.text);
                        FUN_1404eb730(compileData, "Invalid keyword '%s' for parameter %s.\r\nCompiled script not saved!",
                                      safeText, parameters[index].name);
                        return false;
                    }
                }
                break;

                case 60: {
                    BGSLocationRefType* refType = dynamic_cast<BGSLocationRefType*>(word.form);
                    if (!word.variableID && !refType)
                    {
                        char safeText[0x200];
                        CopySafeText(safeText, word.text);
                        FUN_1404eb730(compileData,
                                      "Invalid location ref type '%s' for parameter %s.\r\nCompiled script not saved!",
                                      safeText, parameters[index].name);
                        return false;
                    }
                }
                break;

                case 51: {
                    TESIdleForm* idle = dynamic_cast<TESIdleForm*>(word.form);
                    if (!word.variableID && !idle)
                    {
                        char safeText[0x200];
                        CopySafeText(safeText, word.text);
                        FUN_1404eb730(compileData,
                                      "Invalid Idle form'%s' for parameter %s.\r\nCompiled script not saved!", safeText,
                                      parameters[index].name);
                        return false;
                    }
                }
                break;

                case 37: {
                    BGSListForm* list = dynamic_cast<BGSListForm*>(word.form);
                    if (!word.variableID && !list)
                    {
                        char safeText[0x200];
                        CopySafeText(safeText, word.text);
                        FUN_1404eb730(compileData,
                                      "Invalid form list '%s' for parameter %s.\r\nCompiled script not saved!", safeText,
                                      parameters[index].name);
                        return false;
                    }
                }
                break;

                case 38: {
                    BGSMenuIcon* icon = dynamic_cast<BGSMenuIcon*>(word.form);
                    if (!word.variableID && !icon)
                    {
                        char safeText[0x200];
                        CopySafeText(safeText, word.text);
                        FUN_1404eb730(compileData,
                                      "Invalid menu icon '%s' for parameter %s.\r\nCompiled script not saved!", safeText,
                                      parameters[index].name);
                        return false;
                    }
                }
                break;

                case 39: {
                    BGSPerk* perk = dynamic_cast<BGSPerk*>(word.form);
                    if (!word.variableID && !perk)
                    {
                        char safeText[0x200];
                        CopySafeText(safeText, word.text);
                        FUN_1404eb730(compileData, "Invalid perk '%s' for parameter %s.\r\nCompiled script not saved!",
                                      safeText, parameters[index].name);
                        return false;
                    }
                }
                break;

                case 40: {
                    BGSNote* note = dynamic_cast<BGSNote*>(word.form);
                    if (!word.variableID && !note)
                    {
                        char safeText[0x200];
                        CopySafeText(safeText, word.text);
                        FUN_1404eb730(compileData, "Invalid note '%s' for parameter %s.\r\nCompiled script not saved!",
                                      safeText, parameters[index].name);
                        return false;
                    }
                }
                break;

                case 27:
                    if (!word.variableID &&
                        (!word.form || (word.form->GetFormType() != 0x4a && word.form->GetFormType() != 0x5e)))
                    {
                        char safeText[0x200];
                        CopySafeText(safeText, word.text);
                        FUN_1404eb730(compileData,
                                      "Invalid worldspace or formlist '%s' for parameter %s.\r\nCompiled script not saved!",
                                      safeText, parameters[index].name);
                        return false;
                    }
                    break;

                case 11:
                    if (!word.variableID && (!word.form || !dynamic_cast<MagicItem*>(word.form)))
                    {
                        char safeText[0x200];
                        CopySafeText(safeText, word.text);
                        FUN_1404eb730(compileData,
                                      "Invalid magic item '%s' for parameter %s.\r\nCompiled script not saved!", safeText,
                                      parameters[index].name);
                        return false;
                    }
                    break;

                case 31:
                    if (!word.variableID && (!word.form || !dynamic_cast<EffectSetting*>(word.form)))
                    {
                        char safeText[0x200];
                        CopySafeText(safeText, word.text);
                        FUN_1404eb730(compileData,
                                      "Invalid effect setting '%s' for parameter %s.\r\nCompiled script not saved!",
                                      safeText, parameters[index].name);
                        return false;
                    }
                    break;

                case 12:
                    if (!word.variableID && (!word.form || word.form->GetFormType() != 0x84))
                    {
                        char safeText[0x200];
                        CopySafeText(safeText, word.text);
                        FUN_1404eb730(compileData, "Invalid sound '%s' for parameter %s.\r\nCompiled script not saved!",
                                      safeText, parameters[index].name);
                        return false;
                    }
                    break;

                case 57:
                    if (!word.variableID && (!word.form || word.form->GetFormType() != 0x71))
                    {
                        char safeText[0x200];
                        CopySafeText(safeText, word.text);
                        FUN_1404eb730(compileData,
                                      "Invalid music type '%s' for parameter %s.\r\nCompiled script not saved!", safeText,
                                      parameters[index].name);
                        return false;
                    }
                    break;

                case 13: {
                    char safeText[0x200];
                    CopySafeText(safeText, word.text);
                    if (!word.variableID && (!word.form || word.form->GetFormType() != 0x4e))
                    {
                        FUN_1404eb730(compileData, "Invalid topic '%s' for parameter %s.\r\nCompiled script not saved!",
                                      safeText, parameters[index].name);
                        return false;
                    }
                }
                break;

                case 14: {
                    char safeText[0x200];
                    CopySafeText(safeText, word.text);
                    if (!word.variableID && (!word.form || word.form->GetFormType() != 0x50))
                    {
                        FUN_1404eb730(compileData, "Invalid info '%s' for parameter %s.\r\nCompiled script not saved!",
                                      safeText, parameters[index].name);
                        return false;
                    }
                }
                break;

                case 15: {
                    char safeText[0x200];
                    CopySafeText(safeText, word.text);
                    if (!word.variableID && (!word.form || word.form->GetFormType() != 0x11))
                    {
                        FUN_1404eb730(compileData, "Invalid race '%s' for parameter %s.\r\nCompiled script not saved!",
                                      safeText, parameters[index].name);
                        return false;
                    }
                }
                break;

                case 16: {
                    char safeText[0x200];
                    CopySafeText(safeText, word.text);
                    if (!word.variableID && (!word.form || word.form->GetFormType() != 0x0d))
                    {
                        FUN_1404eb730(compileData, "Invalid class '%s' for parameter %s.\r\nCompiled script not saved!",
                                      safeText, parameters[index].name);
                        return false;
                    }
                }
                break;

                case 17:
                    if (!word.variableID && (!word.form || word.form->GetFormType() != 0x0e))
                    {
                        char safeText[0x200];
                        CopySafeText(safeText, word.text);
                        FUN_1404eb730(compileData, "Invalid faction '%s' for parameter %s.\r\nCompiled script not saved!",
                                      safeText, parameters[index].name);
                        return false;
                    }
                    break;

                case 19:
                    if (!word.variableID && (!word.form || word.form->GetFormType() != 0x0b))
                    {
                        char safeText[0x200];
                        CopySafeText(safeText, word.text);
                        FUN_1404eb730(compileData, "Invalid global '%s' for parameter %s.\r\nCompiled script not saved!",
                                      safeText, parameters[index].name);
                        return false;
                    }
                    break;

                case 20:
                    if (!word.variableID && (!word.form || (word.form->GetFormType() != 0x2a &&
                                                            word.form->GetFormType() != 0x37 &&
                                                            word.form->GetFormType() != 0x5e)))
                    {
                        char safeText[0x200];
                        CopySafeText(safeText, word.text);
                        FUN_1404eb730(compileData,
                                      "Invalid furniture object/list '%s' for parameter %s.\r\nCompiled script not saved!",
                                      safeText, parameters[index].name);
                        return false;
                    }
                    break;

                case 21:
                    if (!word.variableID && (!word.form || !dynamic_cast<TESObject*>(word.form)))
                    {
                        char safeText[0x200];
                        CopySafeText(safeText, word.text);
                        FUN_1404eb730(compileData, "Invalid object '%s' for parameter %s.\r\nCompiled script not saved!",
                                      safeText, parameters[index].name);
                        return false;
                    }
                    break;

                case 25:
                    if (!word.variableID && (!word.form || !dynamic_cast<TESActorBase*>(word.form)))
                    {
                        char safeText[0x200];
                        CopySafeText(safeText, word.text);
                        FUN_1404eb730(compileData,
                                      "Invalid actor base '%s' for parameter %s.\r\nCompiled script not saved!", safeText,
                                      parameters[index].name);
                        return false;
                    }
                    break;

                case 29:
                    if (!word.variableID && (!word.form || !dynamic_cast<TESPackage*>(word.form)))
                    {
                        char safeText[0x200];
                        CopySafeText(safeText, word.text);
                        FUN_1404eb730(compileData, "Invalid package '%s' for parameter %s.\r\nCompiled script not saved!",
                                      safeText, parameters[index].name);
                        return false;
                    }
                    break;

                case 30:
                    if (!word.variableID && (!word.form || !dynamic_cast<TESCombatStyle*>(word.form)))
                    {
                        char safeText[0x200];
                        CopySafeText(safeText, word.text);
                        FUN_1404eb730(compileData,
                                      "Invalid combat style '%s' for parameter %s.\r\nCompiled script not saved!", safeText,
                                      parameters[index].name);
                        return false;
                    }
                    break;

                case 33:
                    if (!word.variableID && (!word.form || word.form->GetFormType() != 0x39))
                    {
                        char safeText[0x200];
                        CopySafeText(safeText, word.text);
                        FUN_1404eb730(compileData, "Invalid weather '%s' for parameter %s.\r\nCompiled script not saved!",
                                      safeText, parameters[index].name);
                        return false;
                    }
                    break;

                case 42:
                    if (!word.variableID && (!word.form || word.form->GetFormType() != 0x5d))
                    {
                        char safeText[0x200];
                        CopySafeText(safeText, word.text);
                        FUN_1404eb730(compileData,
                                      "Invalid Imagespace Modifier '%s' for parameter %s.\r\nCompiled script not saved!",
                                      safeText, parameters[index].name);
                        return false;
                    }
                    break;

                case 43:
                    if (!word.variableID && (!word.form || word.form->GetFormType() != 0x5c))
                    {
                        char safeText[0x200];
                        CopySafeText(safeText, word.text);
                        FUN_1404eb730(compileData,
                                      "Invalid Imagespace '%s' for parameter %s.\r\nCompiled script not saved!", safeText,
                                      parameters[index].name);
                        return false;
                    }
                    break;

                case 34:
                    if (!word.variableID && (!word.form || word.form->GetFormType() != 0x2d))
                    {
                        char safeText[0x200];
                        CopySafeText(safeText, word.text);
                        FUN_1404eb730(compileData, "Invalid NPC '%s' for parameter %s.\r\nCompiled script not saved!",
                                      safeText, parameters[index].name);
                        return false;
                    }
                    break;

                case 35:
                    if (!word.variableID &&
                        (!word.form || (word.form->GetFormType() != 0x2d && word.form->GetFormType() != 0x0e)))
                    {
                        char safeText[0x200];
                        CopySafeText(safeText, word.text);
                        FUN_1404eb730(compileData, "Invalid owner '%s' for parameter %s.\r\nCompiled script not saved!",
                                      safeText, parameters[index].name);
                        return false;
                    }
                    break;

                case 36:
                    if (!word.variableID && (!word.form || word.form->GetFormType() != 0x58))
                    {
                        char safeText[0x200];
                        CopySafeText(safeText, word.text);
                        FUN_1404eb730(compileData,
                                      "Invalid Effect Shader '%s' for parameter %s.\r\nCompiled script not saved!",
                                      safeText, parameters[index].name);
                        return false;
                    }
                    break;

                case 52:
                    if (!word.variableID && (!word.form || word.form->GetFormType() != 0x6c))
                    {
                        char safeText[0x200];
                        CopySafeText(safeText, word.text);
                        FUN_1404eb730(compileData, "Invalid message '%s' for parameter %s.\r\nCompiled script not saved!",
                                      safeText, parameters[index].name);
                        return false;
                    }
                    break;

                case 61:
                    if (!word.variableID && (!word.form || word.form->GetFormType() != 0x6b))
                    {
                        char safeText[0x200];
                        CopySafeText(safeText, word.text);
                        FUN_1404eb730(compileData,
                                      "Invalid location '%s' for parameter %s.\r\nCompiled script not saved!", safeText,
                                      parameters[index].name);
                        return false;
                    }
                    break;

                case 62:
                case 78:
                    if (!word.variableID)
                    {
                        if (!word.form)
                        {
                            char safeText[0x200];
                            CopySafeText(safeText, word.text);
                            FUN_1404eb730(compileData, "Invalid form '%s' for parameter %s.\r\nCompiled script not saved!",
                                          safeText, parameters[index].name);
                            return false;
                        }
                        if (word.form->IsReference())
                        {
                            char safeText[0x200];
                            CopySafeText(safeText, word.text);
                            FUN_1404eb730(
                                compileData,
                                "Form '%s' for parameter %s is a reference, which is not allowed\r\nCompiled script not saved!",
                                safeText, parameters[index].name);
                            return false;
                        }
                    }
                    break;

                case 79:
                    if (!word.variableID && (!word.form || word.form->GetFormType() != 0x3d))
                    {
                        char safeText[0x200];
                        CopySafeText(safeText, word.text);
                        FUN_1404eb730(compileData, "Invalid Region '%s' for parameter %s.\r\nCompiled script not saved!",
                                      safeText, parameters[index].name);
                        return false;
                    }
                    break;

                case 84:
                    if (!word.variableID && (!word.form || word.form->GetFormType() != 0x0c))
                    {
                        char safeText[0x200];
                        CopySafeText(safeText, word.text);
                        FUN_1404eb730(compileData,
                                      "Invalid Damage Type '%s' for parameter %s.\r\nCompiled script not saved!", safeText,
                                      parameters[index].name);
                        return false;
                    }
                    break;

                case 55:
                    if (!word.variableID && (!word.form || word.form->GetFormType() != 0x7c))
                    {
                        char safeText[0x200];
                        CopySafeText(safeText, word.text);
                        FUN_1404eb730(compileData,
                                      "Invalid EquipSlot '%s' for parameter %s.\r\nCompiled script not saved!", safeText,
                                      parameters[index].name);
                        return false;
                    }
                    break;

                case 67:
                    if (!word.variableID && (!word.form || word.form->GetFormType() != 0x7e))
                    {
                        char safeText[0x200];
                        CopySafeText(safeText, word.text);
                        FUN_1404eb730(compileData,
                                      "Invalid BGSScene '%s' for parameter %s.\r\nCompiled script not saved!", safeText,
                                      parameters[index].name);
                        return false;
                    }
                    break;

                case 69:
                    if (!word.variableID && (!word.form || word.form->GetFormType() != 0x7f))
                    {
                        char safeText[0x200];
                        CopySafeText(safeText, word.text);
                        FUN_1404eb730(compileData,
                                      "Invalid BGSAssociationType '%s' for parameter %s.\r\nCompiled script not saved!",
                                      safeText, parameters[index].name);
                        return false;
                    }
                    break;

                case 49:
                    if (!word.variableID &&
                        (!word.form || (word.form->GetFormType() != 0x65 && word.form->GetFormType() != 0x5e)))
                    {
                        char safeText[0x200];
                        CopySafeText(safeText, word.text);
                        FUN_1404eb730(compileData,
                                      "Invalid VoiceType/FormList '%s' for parameter %s.\r\nCompiled script not saved!",
                                      safeText, parameters[index].name);
                        return false;
                    }
                    break;

                case 75:
                    if (!word.variableID && (!word.form || word.form->GetFormType() != 0x3c))
                    {
                        char safeText[0x200];
                        CopySafeText(safeText, word.text);
                        FUN_1404eb730(compileData,
                                      "Invalid BGSReferenceEffect '%s' for parameter %s.\r\nCompiled script not saved!",
                                      safeText, parameters[index].name);
                        return false;
                    }
                    break;

                case 77:
                    if (!word.variableID && (!word.form || word.form->GetFormType() != 0x86))
                    {
                        char safeText[0x200];
                        CopySafeText(safeText, word.text);
                        FUN_1404eb730(compileData,
                                      "Invalid sound category type '%s' for parameter %s.\r\nCompiled script not saved!",
                                      safeText, parameters[index].name);
                        return false;
                    }
                    break;

                case 80:
                    if (!word.variableID && (!word.form || word.form->GetFormType() != 0x06))
                    {
                        char safeText[0x200];
                        CopySafeText(safeText, word.text);
                        FUN_1404eb730(compileData,
                                      "Invalid BGSAction '%s' for parameter %s.\r\nCompiled script not saved!", safeText,
                                      parameters[index].name);
                        return false;
                    }
                    break;

                case 5:
                    if (!word.variableID && (!word.form || word.form->GetFormType() != 0x62))
                    {
                        char safeText[0x200];
                        CopySafeText(safeText, word.text);
                        FUN_1404eb730(compileData,
                                      "Invalid ActorValue '%s' for parameter %s.\r\nCompiled script not saved!", safeText,
                                      parameters[index].name);
                        return false;
                    }
                    break;

                case 86:
                    if (!word.variableID &&
                        (!word.form || (word.form->GetFormType() != 0x04 && word.form->GetFormType() != 0x5e)))
                    {
                        char safeText[0x200];
                        CopySafeText(safeText, word.text);
                        FUN_1404eb730(compileData,
                                      "Invalid Keyword/FormList '%s' for parameter %s.\r\nCompiled script not saved!",
                                      safeText, parameters[index].name);
                        return false;
                    }
                    break;

                default:
                    FUN_141262e90(DAT_1458e0ae0,
                                  "Param type '%d' (referenced object) unimplemented in ScriptCompiler::StandardCompile.",
                                  parameters[index].type);
                    return false;
                }
            }

            char* output = line->output;
            output[line->outputLength] = 'r';
            line->outputLength++;
            *reinterpret_cast<unsigned short*>(&output[line->outputLength]) = static_cast<unsigned short>(word.refIndex);
            line->outputLength += 2;
        }
        else
        {
            switch (parameters[index].type)
            {
            case 0:
                *reinterpret_cast<unsigned short*>(&line->output[line->outputLength]) = static_cast<unsigned short>(length);
                line->outputLength += 2;
                memcpy(&line->output[line->outputLength], word.text, length);
                line->outputLength += length;
                break;

            case 1:
            case 2:
            case 23:
            case 85: {
                char* output = line->output;
                if (word.refIndex)
                {
                    if (word.variableType == 'G')
                    {
                        output[line->outputLength] = 'G';
                        line->outputLength++;
                    }
                    else
                    {
                        output[line->outputLength] = 'r';
                        line->outputLength++;
                    }
                    *reinterpret_cast<unsigned short*>(&output[line->outputLength]) =
                        static_cast<unsigned short>(word.refIndex);
                    line->outputLength += 2;
                }

                if (word.variableType != 'G')
                {
                    if (word.variableID > 0)
                    {
                        output[line->outputLength] = word.variableType;
                        line->outputLength++;
                        *reinterpret_cast<unsigned short*>(&output[line->outputLength]) =
                            static_cast<unsigned short>(word.variableID);
                        line->outputLength += 2;
                    }
                    else if (parameters[index].type == 1 || parameters[index].type == 23 || parameters[index].type == 85)
                    {
                        if (!FUN_1404c5cc0(word.text))
                        {
                            char safeText[0x200];
                            CopySafeText(safeText, word.text);
                            FUN_1404eb730(compileData,
                                          "Unknown variable '%s' for parameter %s.\r\nCompiled script not saved!", safeText,
                                          parameters[index].name);
                            return false;
                        }
                        output[line->outputLength] = 'n';
                        line->outputLength++;
                        *reinterpret_cast<int*>(&output[line->outputLength]) = atol(word.text);
                        line->outputLength += 4;
                    }
                    else
                    {
                        if (!FUN_1404c5d20(word.text))
                        {
                            char safeText[0x200];
                            CopySafeText(safeText, word.text);
                            FUN_1404eb730(compileData,
                                          "Unknown variable '%s' for parameter %s.\r\nCompiled script not saved!", safeText,
                                          parameters[index].name);
                            return false;
                        }
                        output[line->outputLength] = 'z';
                        line->outputLength++;
                        *reinterpret_cast<float*>(&output[line->outputLength]) = static_cast<float>(atof(word.text));
                        line->outputLength += 4;
                    }
                }
            }
            break;

            case 54: {
                short alignment;
                for (alignment = 0; alignment < 5; ++alignment)
                {
                    if (!_stricmp(DAT_1436d6390[alignment], word.text))
                        break;
                }
                if (alignment == 5)
                {
                    char safeText[0x200];
                    CopySafeText(safeText, word.text);
                    FUN_1404eb730(compileData, "Invalid alignment '%s' for parameter %s.\r\nCompiled script not saved!",
                                  safeText, parameters[index].name);
                    return false;
                }
                *reinterpret_cast<unsigned short*>(&line->output[line->outputLength]) = alignment;
                line->outputLength += 2;
            }
            break;

            case 58: {
                short stage;
                for (stage = 0; stage < 7; ++stage)
                {
                    if (!_stricmp(DAT_1437346d0[stage], word.text))
                        break;
                }
                if (stage == 7)
                {
                    char safeText[0x200];
                    CopySafeText(safeText, word.text);
                    FUN_1404eb730(compileData,
                                  "Invalid CriticalStage '%s' for parameter %s.\r\nCompiled script not saved!", safeText,
                                  parameters[index].name);
                    return false;
                }
                *reinterpret_cast<unsigned short*>(&line->output[line->outputLength]) = stage;
                line->outputLength += 2;
            }
            break;

            case 68: {
                int source = 4;
                for (unsigned int i = 0; i < 4 && source == 4; ++i)
                {
                    if (!_stricmp(word.text, FUN_14007b9e0(i)))
                        source = i;
                }
                if (source >= 4)
                {
                    char safeText[0x200];
                    CopySafeText(safeText, word.text);
                    FUN_1404eb730(compileData,
                                  "Invalid Casting Source '%s' for parameter %s.\r\nCompiled script not saved!",
                                  safeText, parameters[index].name);
                    return false;
                }
                *reinterpret_cast<unsigned short*>(&line->output[line->outputLength]) = static_cast<unsigned short>(source);
                line->outputLength += 2;
            }
            break;

            case 70: {
                int state = 3;
                for (unsigned int i = 0; i < 3 && state == 3; ++i)
                {
                    if (!_stricmp(word.text, FUN_14007ba10(i)))
                        state = i;
                }
                if (state >= 3)
                {
                    char safeText[0x200];
                    CopySafeText(safeText, word.text);
                    FUN_1404eb730(compileData, "Invalid Ward State '%s' for parameter %s.\r\nCompiled script not saved!",
                                  safeText, parameters[index].name);
                    return false;
                }
                *reinterpret_cast<unsigned short*>(&line->output[line->outputLength]) = static_cast<unsigned short>(state);
                line->outputLength += 2;
            }
            break;

            case 87: {
                BSFixedString entryName;
                FUN_141b41d40(&entryName, word.text);
                int entryType = FUN_141cc6690(&entryName);
                if (!entryType)
                {
                    FUN_1404eb730(compileData,
                                  "Invalid Furniture Entry Type '%s' for parameter %s.\r\nCompiled script not saved!",
                                  word.text, parameters[index].name);
                    FUN_141b41e60(&entryName);
                    return false;
                }
                *reinterpret_cast<unsigned short*>(&line->output[line->outputLength]) =
                    static_cast<unsigned short>(entryType);
                line->outputLength += 2;
                FUN_141b41e60(&entryName);
            }
            break;

            case 66: {
                short rank;
                for (rank = 0; rank < 9; ++rank)
                {
                    if (!_stricmp(DAT_1437144a0[rank], word.text))
                        break;
                }
                if (rank == 9)
                {
                    char safeText[0x200];
                    CopySafeText(safeText, word.text);
                    FUN_1404eb730(compileData,
                                  "Invalid Relationship Rank '%s' for parameter %s.\r\nCompiled script not saved!",
                                  safeText, parameters[index].name);
                    return false;
                }
                *reinterpret_cast<unsigned short*>(&line->output[line->outputLength]) = rank;
                line->outputLength += 2;
            }
            break;

            case 63: {
                TESQuest* quest = compileData->script ? compileData->script->GetOwnerQuest() : nullptr;
                if (!quest)
                {
                    FUN_1404eb730(compileData, "No owner quest on script for parameter %s.\r\nCompiled script not saved!",
                                  parameters[index].name);
                    return false;
                }
                BSFixedString aliasName;
                BGSBaseAlias* alias = FUN_1405d9930(quest, FUN_141b41d40(&aliasName, word.text));
                FUN_141b41e60(&aliasName);
                if (!alias)
                {
                    char safeText[0x200];
                    CopySafeText(safeText, word.text);
                    FUN_1404eb730(compileData,
                                  "Invalid Alias '%s' for parameter %s in owner quest '%s'.\r\nCompiled script not saved!",
                                  safeText, parameters[index].name, quest->GetFormEditorID());
                    return false;
                }
                *reinterpret_cast<unsigned short*>(&line->output[line->outputLength]) =
                    static_cast<unsigned short>(alias->aliasID);
                line->outputLength += 2;
            }
            break;

            case 41: {
                BSFixedString statName;
                FUN_141b41d40(&statName, word.text);
                uint32_t stat = 0;
                if (!FUN_1401e1600(&statName, &stat))
                {
                    char safeText[0x200];
                    CopySafeText(safeText, word.text);
                    FUN_1404eb730(compileData, "Invalid misc stat '%s' for parameter %s.\r\nCompiled script not saved!",
                                  safeText, parameters[index].name);
                    FUN_141b41e60(&statName);
                    return false;
                }
                uint32_t statHash = 0;
                FUN_141b10470(&statHash, FUN_141b41fe0(&statName), 0, 0);
                *reinterpret_cast<uint32_t*>(&line->output[line->outputLength]) = statHash;
                line->outputLength += 4;
                FUN_141b41e60(&statName);
            }
            break;

            case 28: {
                if (!FUN_1404c5cc0(word.text))
                {
                    char safeText[0x200];
                    CopySafeText(safeText, word.text);
                    FUN_1404eb730(compileData,
                                  "Invalid crime type '%s' for parameter %s.  Crime type must be a numeric value from "
                                  "0-%d.\r\nCompiled script not saved!",
                                  safeText, parameters[index].name, 6);
                    return false;
                }
                int crimeType = atol(word.text);
                if (crimeType < 0 || crimeType > 6)
                {
                    char safeText[0x200];
                    CopySafeText(safeText, word.text);
                    FUN_1404eb730(compileData,
                                  "Invalid crime type '%s' for parameter %s.  Crime type must be a numeric value from "
                                  "0-%d.\r\nCompiled script not saved!",
                                  safeText, parameters[index].name, 6);
                    return false;
                }
                *reinterpret_cast<unsigned short*>(&line->output[line->outputLength]) =
                    static_cast<unsigned short>(crimeType);
                line->outputLength += 2;
            }
            break;

            case 8: {
                char axis = static_cast<char>(toupper(word.text[0]));
                if (axis != 'X' && axis != 'Y' && axis != 'Z')
                {
                    FUN_1404eb730(compileData, "Axis (X,Y,Z) required for parameter %s.\r\nCompiled script not saved!",
                                  parameters[index].name);
                    return false;
                }
                line->output[line->outputLength] = axis;
                line->outputLength++;
            }
            break;

            case 18: {
                int sex = 2;
                if (!_stricmp(word.text, DAT_1437152b0[0]))
                    sex = 0;
                else if (!_stricmp(word.text, DAT_1437152b0[1]))
                    sex = 1;
                if (sex == 2)
                {
                    FUN_1404eb730(compileData,
                                  "Sex (Male, Female) required for parameter %s.\r\nCompiled script not saved!",
                                  parameters[index].name);
                    return false;
                }
                *reinterpret_cast<unsigned short*>(&line->output[line->outputLength]) = static_cast<unsigned short>(sex);
                line->outputLength += 2;
            }
            break;

            case 10: {
                int group = 255;
                for (int i = 0; i < 3; ++i)
                {
                    if (!_stricmp(word.text, DAT_1436e04c0[i]))
                    {
                        group = i;
                        break;
                    }
                }
                if (group == 255)
                {
                    char safeText[0x200];
                    CopySafeText(safeText, word.text);
                    FUN_1404eb730(compileData,
                                  "Animation group \"%s\" not found for parameter %s.\r\nCompiled script not saved!",
                                  safeText, parameters[index].name);
                    return false;
                }
                *reinterpret_cast<unsigned short*>(&line->output[line->outputLength]) = static_cast<unsigned short>(group);
                line->outputLength += 2;
            }
            break;

            case 32: {
                FindObjectTypeHelper helper;
                helper.vtable = DAT_142c989a8;
                helper.typeName = word.text;
                helper.formType = 0x7e;
                FUN_140151d00(&helper);
                if (helper.formType == 0x7e)
                {
                    char safeText[0x200];
                    CopySafeText(safeText, word.text);
                    FUN_1404eb730(compileData, "Form Type \"%s\" not found for parameter %s.\r\nCompiled script not saved!",
                                  safeText, parameters[index].name);
                    FUN_140151b50(&helper);
                    return false;
                }
                *reinterpret_cast<unsigned short*>(&line->output[line->outputLength]) =
                    static_cast<unsigned short>(helper.formType);
                line->outputLength += 2;
                FUN_140151b50(&helper);
            }
            break;

            case 81: {
                FindMovementIdleEnumHelper helper;
                InitMovementIdleHelper(&helper, word.text);
                FUN_1424f3970(&helper);
                if (!helper.found)
                {
                    char safeText[0x200];
                    CopySafeText(safeText, word.text);
                    FUN_1404eb730(
                        compileData,
                        "Movement Select Idle From State \"%s\" not found for parameter %s.\r\nCompiled script not saved!",
                        safeText, parameters[index].name);
                    FUN_1424f3950(&helper);
                    return false;
                }
                WriteIdleState(line, helper.fromState);
                line->outputLength += 8;
                FUN_1424f3950(&helper);
            }
            break;

            case 82: {
                FindMovementIdleEnumHelper helper;
                InitMovementIdleHelper(&helper, word.text);
                FUN_1424f39f0(&helper);
                if (!helper.found)
                {
                    char safeText[0x200];
                    CopySafeText(safeText, word.text);
                    FUN_1404eb730(
                        compileData,
                        "Movement Select Idle To State \"%s\" not found for parameter %s.\r\nCompiled script not saved!",
                        safeText, parameters[index].name);
                    FUN_1424f3950(&helper);
                    return false;
                }
                WriteIdleState(line, helper.toState);
                line->outputLength += 8;
                FUN_1424f3950(&helper);
            }
            break;

            default:
                FUN_141262e90(DAT_1458e0ae0, "Param type '%d' unimplemented in ScriptCompiler::StandardCompile.",
                              parameters[index].type);
                return false;
            }
        }
    }

    if (line->lineOffset < line->lineLength)
    {
        FUN_1404eb730(compileData, "Expected end of line.\r\nCompiled script not saved!");
        return false;
    }
    return true;
}
}   // namespace f4m_1404e7e00
