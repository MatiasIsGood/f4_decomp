// src/f4staging/f4blk_1404e0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSimpleList.h"
#include "SCRIPT_PARAMETER.h"
#include "ScriptLocals.h"
#include "TESForm.h"
#include "TESObjectREFR.h"
#include "ENUM_FORM_ID.h"
#include <stdarg.h>
#include <string.h>
#include <stddef.h>

// @f4 0x1404e3000
namespace f4m_1404e3000 {
// One name-keyed record: an identifier, a one-byte kind and an optional name.
struct LookupEntry
{
    uint32_t id;
    uint32_t pad04;
    uint8_t kind;
    uint8_t pad09[7];
    const char* name;
};

// Chain node: the record it carries and the next node, or none at the end.
struct LookupLink
{
    LookupEntry* entry;
    LookupLink* next;
};

// Owner of the chain searched here; its first node is stored inline.
struct LookupList
{
    uint8_t pad00[0x70];
    LookupLink links;
};

char FUN_1404e3000(LookupList* list, const char* name, uint32_t* outId)
{
    LookupLink* link = &list->links;
    while (link != 0)
    {
        LookupEntry* entry = link->entry;
        if (entry == 0)
        {
            break;
        }

        LookupLink* next = link->next;
        if (_stricmp(entry->name != 0 ? entry->name : "", name) == 0)
        {
            *outId = entry->id;
            return entry->kind != 0 ? 0x73 : 0x66;
        }
        link = next;
    }

    *outId = 0;
    return 0;
}
}   // namespace f4m_1404e3000

// @f4 0x1404e3090
namespace f4m_1404e3090 {
class BSString_140044040;
class MemoryManager;
void FUN_1404e3090(uint8_t *a1, uint8_t *a2,uint8_t *a3);
class BSString_140044040 {
public:
    bool Set(char const *, unsigned __int64);
};
class MemoryManager {
    friend void FUN_1404e3090(uint8_t *a1, uint8_t *a2,uint8_t *a3);
public:
    void * Allocate(unsigned __int64, unsigned int, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};

extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;

void FUN_1404e3090(uint8_t *a1, uint8_t *a2,uint8_t *a3)
{
    int64_t *v1;
    int64_t v2;
    uint8_t *v3;
    uint8_t *self;
    uint64_t *v4;
    char *v5;

    if (a2 != (uint8_t *)0x0) {
        for (; (a1 != (uint8_t *)0x0 && ((*(int64_t *)(a1 + 8) != 0 || (*(int64_t *)a1 != 0)))); a1 = *(uint8_t **)(a1 + 8)) {
            if (DAT_1438cce00 != 2) {
                MemoryManager::UpdateInitState((char *)(&DAT_1438cc980), (uint32_t *)&DAT_1438cce00);
            }
            self = ((uint8_t *)(((MemoryManager *)((uint8_t *)&DAT_1438cc980))->Allocate(0x20, 0, false)));
            if (self != (uint8_t *)0x0) {
                v1 = *(int64_t **)a1;
                *(uint64_t *)self = 0;
                *(uint32_t *)(self + 8) = 0;
                v5 = "";
                if ((char *)*v1 != (char *)0x0) {
                    v5 = (char *)*v1;
                }
                ((BSString_140044040 *)(self))->Set((char const *)(v5), 0);
                *(int64_t *)(self + 0x10) = v1[2];
                *(int *)(self + 0x18) = (int)v1[3];
                v2 = *(int64_t *)(a2 + 8);
                v3 = a2;
                while (v2 != 0) {
                    v3 = *(uint8_t **)(v3 + 8);
                    v2 = *(int64_t *)(v3 + 8);
                }
                if (*(int64_t *)v3 != 0) {
                    if (DAT_1438cce00 != 2) {
                        MemoryManager::UpdateInitState((char *)(&DAT_1438cc980), (uint32_t *)&DAT_1438cce00);
                    }
                    v4 = (uint64_t *)(((uint8_t *)(((MemoryManager *)((uint8_t *)&DAT_1438cc980))->Allocate(0x10, 0, false))));
                    uint64_t *node;
                    if (v4 != (uint64_t *)0x0) {
                        v4[0] = (uint64_t)(self);
                        v4[1] = 0;
                        node = v4;
                    }
                    else {
                        node = (uint64_t *)0x0;
                    }
                    *(uint64_t **)(v3 + 8) = node;
                }
                else {
                    *(uint8_t **)v3 = self;
                }
            }
        }
    }
    return;
}
}   // namespace f4m_1404e3090

// @f4 0x1404e3320
namespace f4m_1404e3320 {
void FUN_1404e3330(void*, void*);

void FUN_1404e3320(void* apArg1)
{
    FUN_1404e3330(apArg1, apArg1);
}
}   // namespace f4m_1404e3320

// @f4 0x1404e3610
namespace f4m_1404e3610 {
class TESFile;

class TESForm
{
public:
    TESFile* GetFile(int index);
    static void AddCompileIndex(uint32_t& formId, TESFile* file);

    virtual ~TESForm();
    char pad08[0x10 - 0x8];
    uint32_t flags;             // 0x10
    uint32_t formID;            // 0x14
    bool IsDeleted() const { return (flags >> 3) & 1; }
};

class RefHolder_1404e3610 : public TESForm
{
public:
    bool FUN_1404e3610(TESForm* other);
    uint32_t GetRefID() { uint32_t id = refId; AddCompileIndex(id, GetFile(-1)); return id; }

    char pad18[0x58 - 0x18];
    union
    {
        uint32_t refId;         // 0x58
        TESForm* ref;
    };
};

bool RefHolder_1404e3610::FUN_1404e3610(TESForm* other)
{
    bool result = true;
    if (ref && ref != other) {
        result = false;
        if (!IsDeleted()) {
            uint32_t id = refId;
            AddCompileIndex(id, GetFile(-1));
            if (id == other->formID)
                result = true;
        }
    }
    return result;
}
}   // namespace f4m_1404e3610

// @f4 0x1404e36a0
namespace f4m_1404e36a0 {
// src: PC_PDB_2019 0x1404e36a0
// Shared/TESForms/Gameplay/TESScript.cpp

class Script;
class TESForm;

class ScriptLocals
{
public:
    float GetVariable(unsigned int aiVariableID, const Script* apScript) const;
};

struct SCRIPT_REFERENCED_OBJECT
{
    uint64_t unk00;             // +0x00  cEditorID
    uint64_t unk08;             // +0x08
    TESForm* pForm;             // +0x10
    unsigned int uiVariableID;  // +0x18
    unsigned int unk1c;         // +0x1c
};

class TESForm
{
public:
    static TESForm* GetFormByNumericID(unsigned int aiFormID);
};

class Script
{
public:
    SCRIPT_REFERENCED_OBJECT* GetReferencedObject(unsigned int aiIndex, ScriptLocals* apScriptLocals);

private:
    uint64_t unk00;            // +0x00
    uint64_t unk08;            // +0x08
    uint64_t unk10;            // +0x10
    uint64_t unk18;            // +0x18
    unsigned int unk20;        // +0x20
    unsigned int m_uiRefCount; // +0x24
    uint64_t unk28;            // +0x28
    uint64_t unk30;            // +0x30
    uint64_t unk38;            // +0x38
    uint64_t unk40;            // +0x40
    uint64_t unk48;            // +0x48
    uint64_t unk50;            // +0x50
    uint64_t unk58;            // +0x58
    BSSimpleList<SCRIPT_REFERENCED_OBJECT*> m_referencedObjects; // +0x60
};

union SCRIPT_VALUE
{
    float f;
    unsigned int u;
};

extern __declspec(thread) Script* DAT_146a8c838;
extern __declspec(thread) unsigned int DAT_146a8c844;
extern __declspec(thread) SCRIPT_REFERENCED_OBJECT* DAT_146a8c848;
extern __declspec(thread) ScriptLocals* DAT_146a8c858;

SCRIPT_REFERENCED_OBJECT* Script::GetReferencedObject(unsigned int aiIndex, ScriptLocals* apScriptLocals)
{
    if (!aiIndex)
        return 0;
    if (aiIndex > m_uiRefCount)
        return 0;

    if (DAT_146a8c838 == this && DAT_146a8c844 == aiIndex && DAT_146a8c858 == apScriptLocals)
        return DAT_146a8c848;

    BSSimpleList<SCRIPT_REFERENCED_OBJECT*>* pNode = &m_referencedObjects;
    unsigned int i = 1;
    while (pNode && (pNode->m_pkNext || pNode->m_item) && i < aiIndex)
    {
        pNode = pNode->m_pkNext;
        ++i;
    }
    if (!pNode)
        return 0;

    SCRIPT_REFERENCED_OBJECT* pObject = pNode->m_item;
    if (pObject->uiVariableID && apScriptLocals)
    {
        SCRIPT_VALUE formID;
        formID.f = apScriptLocals->GetVariable(pObject->uiVariableID, this);
        if (formID.u)
            pObject->pForm = TESForm::GetFormByNumericID(formID.u);
    }

    DAT_146a8c838 = this;
    DAT_146a8c858 = apScriptLocals;
    DAT_146a8c848 = pObject;
    DAT_146a8c844 = aiIndex;
    return pObject;
}
}   // namespace f4m_1404e36a0

// @f4 0x1404e37d0
namespace f4m_1404e37d0 {
// Script::ParseParameters: walks the compiled parameter data for a script
// function, reading each parameter in turn and, for the ref-typed ones,
// resolving the referenced object and checking its form against the type the
// parameter declares before storing it through the caller's variadic output
// pointers. Plain parameters are read inline from the compiled data (or
// through GetValue for the numeric ones). Output is only written when the
// script's flag bit is set; otherwise a missing ref parameter is walked past
// when it is optional and the rest still fail.

class ConsoleLog;
class TESContainer;

// src: local parameter type table, 88 entries indexed by SCRIPT_PARAM_TYPE
struct ScriptParamInfo
{
    SCRIPT_PARAM_TYPE type;
    bool canBeVariable;
    bool isReference;
    unsigned char padding[2];
};
static_assert(sizeof(ScriptParamInfo) == 8, "parameter type entry");
extern ScriptParamInfo DAT_1437110e0[];
extern ConsoleLog* DAT_1458e0ae0;
extern const char DAT_142c97f60[];

class ConsoleLog
{
public:
    void PrintLine(const char* format, ...);
};

class TESContainer
{
public:
    static bool ContainerCanHoldType(ENUM_FORM_ID formType);
};

struct SCRIPT_REFERENCED_OBJECT
{
    uint8_t editorData[0x10];
    TESForm* pObject;
};

class SpellItem : public TESForm
{
};

class MagicItem : public TESForm
{
};

class EffectSetting : public TESForm
{
};

class Script : public TESForm
{
public:
    static bool ParseParameters(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, unsigned int& auiOffset, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, ...);
    SCRIPT_REFERENCED_OBJECT* GetReferencedObject(unsigned int referenceIndex, ScriptLocals* apScriptLocals);
    static bool GetValue(float& fValue, const char* apCompiledParams, unsigned int& auiOffset, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, bool bWriteOutput);
    bool GetIsCompiled()
    {
        return ((iFormFlags >> 3) & 1) != 0;
    }

    uint8_t scriptData[0x60];
};

// src: PC_PDB_2019 0x1404e37d0
static_assert(sizeof(SCRIPT_PARAMETER)==16,"stride");
static_assert(offsetof(SCRIPT_PARAMETER, eParamType) == 8, "eParamType");
static_assert(offsetof(SCRIPT_PARAMETER, bOptional) == 12, "bOptional");
static_assert(offsetof(SCRIPT_REFERENCED_OBJECT, pObject) == 16, "pObject");
static_assert(offsetof(ScriptParamInfo, isReference) == 5, "reference indicator");
static inline bool IsRefForm32(ENUM_FORM_ID eType)
{
    switch (eType)
    {
    case 0x40: case 0x41: case 0x42: case 0x43: case 0x44:
    case 0x45: case 0x46: case 0x47: case 0x48: case 0x49:
        return true;
    default:
        return false;
    }
}
bool Script::ParseParameters(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, unsigned int& auiOffset, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, ...)
{
    if (!apParameters)
        return false;

    short paramCount = *(short*)(apCompiledParams + auiOffset);
    auiOffset += 2;

    va_list ap;
    va_start(ap, apScriptLocals);

    for (short paramIndex = 0; paramIndex < paramCount; ++paramIndex)
    {
        if (DAT_1437110e0[apParameters[paramIndex].eParamType].isReference)
        {
            if (apCompiledParams[auiOffset++] != 0x72)
                return false;

            short referenceIndex = *(short*)(apCompiledParams + auiOffset);
            auiOffset += 2;

            SCRIPT_REFERENCED_OBJECT* referencedObject = apScript->GetReferencedObject(referenceIndex, apScriptLocals);

            if (apScript->GetIsCompiled() && referencedObject && referencedObject->pObject)
            {
                switch (static_cast<int>(apParameters[paramIndex].eParamType))
                {
                case 3:
                    if (!TESContainer::ContainerCanHoldType(static_cast<ENUM_FORM_ID>(referencedObject->pObject->cFormType)))
                        return false;
                case 21:
                    {
                        TESForm** ppForm = va_arg(ap, TESForm**);
                        *ppForm = 0;
                        if (!referencedObject->pObject)
                            return false;
                        if (referencedObject->pObject->IsObject())
                            *ppForm = referencedObject->pObject;
                        if (!*ppForm)
                            return false;
                    }
                    break;
                case 53:
                    if (!TESContainer::ContainerCanHoldType(static_cast<ENUM_FORM_ID>(referencedObject->pObject->cFormType)) && referencedObject->pObject->cFormType != 0x5e)
                        return false;
                    {
                        TESForm** ppForm = va_arg(ap, TESForm**);
                        *ppForm = referencedObject->pObject;
                        if (!*ppForm)
                            return false;
                    }
                    break;
                case 56:
                    {
                        TESForm** ppForm = va_arg(ap, TESForm**);
                        *ppForm = 0;
                        if (!referencedObject->pObject)
                            return false;
                        if (referencedObject->pObject->IsObject() || referencedObject->pObject->cFormType == 0x5e)
                            *ppForm = referencedObject->pObject;
                        if (!*ppForm)
                            return false;
                    }
                    break;
                case 4:
                case 24:
                case 26:
                    if (!IsRefForm32(static_cast<ENUM_FORM_ID>(referencedObject->pObject->cFormType)))
                        return false;
                    {
                        TESForm** ppForm = va_arg(ap, TESForm**);
                        *ppForm = 0;
                        if (!referencedObject->pObject)
                            return false;
                        if (!IsRefForm32(static_cast<ENUM_FORM_ID>(referencedObject->pObject->cFormType)))
                            return false;
                        *ppForm = referencedObject->pObject;
                        if (!*ppForm)
                            return false;
                    }
                    break;
                case 6:
                    if (referencedObject->pObject->cFormType != 0x41)
                        return false;
                    {
                        TESForm** ppForm = va_arg(ap, TESForm**);
                        *ppForm = referencedObject->pObject;
                        if (!*ppForm)
                            return false;
                    }
                    break;
                case 9:
                    if (referencedObject->pObject->cFormType != 0x3f)
                        return false;
                    {
                        TESForm** ppForm = va_arg(ap, TESForm**);
                        *ppForm = referencedObject->pObject;
                        if (!*ppForm)
                            return false;
                    }
                    break;
                case 27:
                    if (referencedObject->pObject->cFormType != 0x4a && referencedObject->pObject->cFormType != 0x5e)
                        return false;
                    {
                        TESForm** ppForm = va_arg(ap, TESForm**);
                        *ppForm = referencedObject->pObject;
                        if (!*ppForm)
                            return false;
                    }
                    break;
                case 7:
                    {
                        TESForm** ppForm = va_arg(ap, TESForm**);
                        *ppForm = dynamic_cast<SpellItem*>(referencedObject->pObject);
                        if (!*ppForm)
                            return false;
                    }
                    break;
                case 11:
                    {
                        TESForm** ppForm = va_arg(ap, TESForm**);
                        *ppForm = dynamic_cast<MagicItem*>(referencedObject->pObject);
                        if (!*ppForm)
                            return false;
                    }
                    break;
                case 31:
                    {
                        TESForm** ppForm = va_arg(ap, TESForm**);
                        *ppForm = dynamic_cast<EffectSetting*>(referencedObject->pObject);
                        if (!*ppForm)
                            return false;
                    }
                    break;
                case 12:
                    if (referencedObject->pObject->cFormType != 0x12)
                        return false;
                    {
                        TESForm** ppForm = va_arg(ap, TESForm**);
                        *ppForm = referencedObject->pObject;
                        if (!*ppForm)
                            return false;
                    }
                    break;
                case 57:
                    if (referencedObject->pObject->cFormType != 0x71)
                        return false;
                    {
                        TESForm** ppForm = va_arg(ap, TESForm**);
                        *ppForm = referencedObject->pObject;
                        if (!*ppForm)
                            return false;
                    }
                    break;
                case 13:
                    if (referencedObject->pObject->cFormType != 0x4e)
                        return false;
                    {
                        TESForm** ppForm = va_arg(ap, TESForm**);
                        *ppForm = referencedObject->pObject;
                        if (!*ppForm)
                            return false;
                    }
                    break;
                case 14:
                    if (referencedObject->pObject->cFormType != 0x50)
                        return false;
                    {
                        TESForm** ppForm = va_arg(ap, TESForm**);
                        *ppForm = referencedObject->pObject;
                        if (!*ppForm)
                            return false;
                    }
                    break;
                case 15:
                    if (referencedObject->pObject->cFormType != 0x11)
                        return false;
                    {
                        TESForm** ppForm = va_arg(ap, TESForm**);
                        *ppForm = referencedObject->pObject;
                        if (!*ppForm)
                            return false;
                    }
                    break;
                case 50:
                    if (referencedObject->pObject->cFormType != 0x6a)
                        return false;
                    {
                        TESForm** ppForm = va_arg(ap, TESForm**);
                        *ppForm = referencedObject->pObject;
                        if (!*ppForm)
                            return false;
                    }
                    break;
                case 59:
                    if (referencedObject->pObject->cFormType != 4)
                        return false;
                    {
                        TESForm** ppForm = va_arg(ap, TESForm**);
                        *ppForm = referencedObject->pObject;
                        if (!*ppForm)
                            return false;
                    }
                    break;
                case 60:
                    if (referencedObject->pObject->cFormType != 5)
                        return false;
                    {
                        TESForm** ppForm = va_arg(ap, TESForm**);
                        *ppForm = referencedObject->pObject;
                        if (!*ppForm)
                            return false;
                    }
                    break;
                case 16:
                    if (referencedObject->pObject->cFormType != 0xd)
                        return false;
                    {
                        TESForm** ppForm = va_arg(ap, TESForm**);
                        *ppForm = referencedObject->pObject;
                        if (!*ppForm)
                            return false;
                    }
                    break;
                case 17:
                    if (referencedObject->pObject->cFormType != 0xe)
                        return false;
                    {
                        TESForm** ppForm = va_arg(ap, TESForm**);
                        *ppForm = referencedObject->pObject;
                        if (!*ppForm)
                            return false;
                    }
                    break;
                case 19:
                    if (referencedObject->pObject->cFormType != 0xb)
                        return false;
                    {
                        TESForm** ppForm = va_arg(ap, TESForm**);
                        *ppForm = referencedObject->pObject;
                        if (!*ppForm)
                            return false;
                    }
                    break;
                case 20:
                    if (referencedObject->pObject->cFormType != 0x2a && referencedObject->pObject->cFormType != 0x37 && referencedObject->pObject->cFormType != 0x5e)
                        return false;
                    {
                        TESForm** ppForm = va_arg(ap, TESForm**);
                        *ppForm = referencedObject->pObject;
                        if (!*ppForm)
                            return false;
                    }
                    break;
                case 25:
                    {
                        TESForm** ppForm = va_arg(ap, TESForm**);
                        *ppForm = 0;
                        if (!referencedObject->pObject)
                            return false;
                        if (referencedObject->pObject->cFormType != 0x2d)
                            return false;
                        *ppForm = referencedObject->pObject;
                        if (!*ppForm)
                            return false;
                    }
                    break;
                case 29:
                    if (referencedObject->pObject->cFormType != 0x52)
                        return false;
                    {
                        TESForm** ppForm = va_arg(ap, TESForm**);
                        *ppForm = referencedObject->pObject;
                        if (!*ppForm)
                            return false;
                    }
                    break;
                case 30:
                    if (referencedObject->pObject->cFormType != 0x53)
                        return false;
                    {
                        TESForm** ppForm = va_arg(ap, TESForm**);
                        *ppForm = referencedObject->pObject;
                        if (!*ppForm)
                            return false;
                    }
                    break;
                case 33:
                    if (referencedObject->pObject->cFormType != 0x39)
                        return false;
                    {
                        TESForm** ppForm = va_arg(ap, TESForm**);
                        *ppForm = referencedObject->pObject;
                        if (!*ppForm)
                            return false;
                    }
                    break;
                case 42:
                    if (referencedObject->pObject->cFormType != 0x5d)
                        return false;
                    {
                        TESForm** ppForm = va_arg(ap, TESForm**);
                        *ppForm = referencedObject->pObject;
                        if (!*ppForm)
                            return false;
                    }
                    break;
                case 43:
                    if (referencedObject->pObject->cFormType != 0x5c)
                        return false;
                    {
                        TESForm** ppForm = va_arg(ap, TESForm**);
                        *ppForm = referencedObject->pObject;
                        if (!*ppForm)
                            return false;
                    }
                    break;
                case 34:
                    if (referencedObject->pObject->cFormType != 0x2d)
                        return false;
                    {
                        TESForm** ppForm = va_arg(ap, TESForm**);
                        *ppForm = referencedObject->pObject;
                        if (!*ppForm)
                            return false;
                    }
                    break;
                case 35:
                    {
                        TESForm** ppForm = va_arg(ap, TESForm**);
                        *ppForm = 0;
                        if (!referencedObject->pObject)
                            return false;
                        ENUM_FORM_ID eFormType = static_cast<ENUM_FORM_ID>(referencedObject->pObject->cFormType);
                        if (eFormType == 0xe)
                            *ppForm = referencedObject->pObject;
                        else if (eFormType == 0x2d)
                            *ppForm = referencedObject->pObject;
                        else
                            return false;
                        if (!*ppForm)
                            return false;
                    }
                    break;
                case 36:
                    if (referencedObject->pObject->cFormType != 0x58)
                        return false;
                    {
                        TESForm** ppForm = va_arg(ap, TESForm**);
                        *ppForm = referencedObject->pObject;
                        if (!*ppForm)
                            return false;
                    }
                    break;
                case 37:
                    if (referencedObject->pObject->cFormType != 0x5e)
                        return false;
                    {
                        TESForm** ppForm = va_arg(ap, TESForm**);
                        *ppForm = referencedObject->pObject;
                        if (!*ppForm)
                            return false;
                    }
                    break;
                case 38:
                    if (referencedObject->pObject->cFormType != 0xa)
                        return false;
                    {
                        TESForm** ppForm = va_arg(ap, TESForm**);
                        *ppForm = referencedObject->pObject;
                        if (!*ppForm)
                            return false;
                    }
                    break;
                case 39:
                    if (referencedObject->pObject->cFormType != 0x5f)
                        return false;
                    {
                        TESForm** ppForm = va_arg(ap, TESForm**);
                        *ppForm = referencedObject->pObject;
                        if (!*ppForm)
                            return false;
                    }
                    break;
                case 40:
                    if (referencedObject->pObject->cFormType != 0x32)
                        return false;
                    {
                        TESForm** ppForm = va_arg(ap, TESForm**);
                        *ppForm = referencedObject->pObject;
                        if (!*ppForm)
                            return false;
                    }
                    break;
                case 52:
                    if (referencedObject->pObject->cFormType != 0x6c)
                        return false;
                    {
                        TESForm** ppForm = va_arg(ap, TESForm**);
                        *ppForm = referencedObject->pObject;
                        if (!*ppForm)
                            return false;
                    }
                    break;
                case 61:
                    if (referencedObject->pObject->cFormType != 0x6b)
                        return false;
                    {
                        TESForm** ppForm = va_arg(ap, TESForm**);
                        *ppForm = referencedObject->pObject;
                        if (!*ppForm)
                            return false;
                    }
                    break;
                case 62:
                case 78:
                    if (referencedObject->pObject->IsReference())
                        return false;
                    {
                        TESForm** ppForm = va_arg(ap, TESForm**);
                        *ppForm = referencedObject->pObject;
                        if (!*ppForm)
                            return false;
                    }
                    break;
                case 79:
                    if (referencedObject->pObject->cFormType != 0x3d)
                        return false;
                    {
                        TESForm** ppForm = va_arg(ap, TESForm**);
                        *ppForm = referencedObject->pObject;
                        if (!*ppForm)
                            return false;
                    }
                    break;
                case 84:
                    if (referencedObject->pObject->cFormType != 0xc)
                        return false;
                    {
                        TESForm** ppForm = va_arg(ap, TESForm**);
                        *ppForm = referencedObject->pObject;
                        if (!*ppForm)
                            return false;
                    }
                    break;
                case 67:
                    if (referencedObject->pObject->cFormType != 0x7e)
                        return false;
                    {
                        TESForm** ppForm = va_arg(ap, TESForm**);
                        *ppForm = referencedObject->pObject;
                        if (!*ppForm)
                            return false;
                    }
                    break;
                case 69:
                    if (referencedObject->pObject->cFormType != 0x7f)
                        return false;
                    {
                        TESForm** ppForm = va_arg(ap, TESForm**);
                        *ppForm = referencedObject->pObject;
                        if (!*ppForm)
                            return false;
                    }
                    break;
                case 49:
                    if (referencedObject->pObject->cFormType != 0x65 && referencedObject->pObject->cFormType != 0x5e)
                        return false;
                    {
                        TESForm** ppForm = va_arg(ap, TESForm**);
                        *ppForm = referencedObject->pObject;
                        if (!*ppForm)
                            return false;
                    }
                    break;
                case 75:
                    if (referencedObject->pObject->cFormType != 0x3c)
                        return false;
                    {
                        TESForm** ppForm = va_arg(ap, TESForm**);
                        *ppForm = referencedObject->pObject;
                        if (!*ppForm)
                            return false;
                    }
                    break;
                case 77:
                    if (referencedObject->pObject->cFormType != 0x86)
                        return false;
                    {
                        TESForm** ppForm = va_arg(ap, TESForm**);
                        *ppForm = referencedObject->pObject;
                        if (!*ppForm)
                            return false;
                    }
                    break;
                case 80:
                    if (referencedObject->pObject->cFormType != 6)
                        return false;
                    {
                        TESForm** ppForm = va_arg(ap, TESForm**);
                        *ppForm = referencedObject->pObject;
                        if (!*ppForm)
                            return false;
                    }
                    break;
                case 5:
                    if (referencedObject->pObject->cFormType != 0x62)
                        return false;
                    {
                        TESForm** ppForm = va_arg(ap, TESForm**);
                        *ppForm = referencedObject->pObject;
                        if (!*ppForm)
                            return false;
                    }
                    break;
                case 86:
                    if (referencedObject->pObject->cFormType != 4 && referencedObject->pObject->cFormType != 0x5e)
                        return false;
                    {
                        TESForm** ppForm = va_arg(ap, TESForm**);
                        *ppForm = referencedObject->pObject;
                        if (!*ppForm)
                            return false;
                    }
                    break;
                default:
                    DAT_1458e0ae0->PrintLine(DAT_142c97f60, apParameters[paramIndex].eParamType);
                    return false;
                }
            }
            else
            {
                if (referencedObject)
                    return false;
                if (!apParameters[paramIndex].bOptional)
                    return false;
                va_arg(ap, void*);
            }
        }
        else
        {
            switch (static_cast<int>(apParameters[paramIndex].eParamType))
            {
            case 0:
                {
                    short stringLength = *(short*)(apCompiledParams + auiOffset);
                    auiOffset += 2;
                    if (apScript->GetIsCompiled())
                    {
                        char* dest = va_arg(ap, char*);
                        memcpy(dest, apCompiledParams + auiOffset, stringLength);
                        dest[stringLength] = 0;
                    }
                    auiOffset += stringLength;
                }
                break;
            case 1:
            case 23:
                {
                    float dValue = 0.0f;
                    if (!GetValue(dValue, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, true))
                        return false;
                    if (apScript->GetIsCompiled())
                        *va_arg(ap, int*) = static_cast<int>(dValue);
                }
                break;
            case 2:
                {
                    float dValue = 0.0f;
                    if (!GetValue(dValue, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, true))
                        return false;
                    if (apScript->GetIsCompiled())
                        *va_arg(ap, float*) = dValue;
                }
                break;
            case 8:
                if (apScript->GetIsCompiled())
                    *va_arg(ap, unsigned char*) = apCompiledParams[auiOffset];
                ++auiOffset;
                break;
            case 10:
                {
                    short value = *(short*)(apCompiledParams + auiOffset);
                    auiOffset += 2;
                    if (apScript->GetIsCompiled())
                        *va_arg(ap, int*) = value;
                }
                break;
            case 18:
                {
                    short value = *(short*)(apCompiledParams + auiOffset);
                    auiOffset += 2;
                    if (apScript->GetIsCompiled())
                        *va_arg(ap, int*) = value;
                }
                break;
            case 28:
                {
                    short value = *(short*)(apCompiledParams + auiOffset);
                    auiOffset += 2;
                    if (apScript->GetIsCompiled())
                        *va_arg(ap, int*) = value;
                }
                break;
            case 54:
                {
                    short value = *(short*)(apCompiledParams + auiOffset);
                    auiOffset += 2;
                    if (apScript->GetIsCompiled())
                        *va_arg(ap, int*) = value;
                }
                break;
            case 55:
                {
                    short value = *(short*)(apCompiledParams + auiOffset);
                    auiOffset += 2;
                    if (apScript->GetIsCompiled())
                        *va_arg(ap, int*) = value;
                }
                break;
            case 58:
                {
                    short value = *(short*)(apCompiledParams + auiOffset);
                    auiOffset += 2;
                    if (apScript->GetIsCompiled())
                        *va_arg(ap, int*) = value;
                }
                break;
            case 63:
                {
                    short value = *(short*)(apCompiledParams + auiOffset);
                    auiOffset += 2;
                    if (apScript->GetIsCompiled())
                        *va_arg(ap, int*) = value;
                }
                break;
            case 66:
                {
                    short value = *(short*)(apCompiledParams + auiOffset);
                    auiOffset += 2;
                    if (apScript->GetIsCompiled())
                        *va_arg(ap, int*) = value;
                }
                break;
            case 68:
                {
                    short value = *(short*)(apCompiledParams + auiOffset);
                    auiOffset += 2;
                    if (apScript->GetIsCompiled())
                        *va_arg(ap, int*) = value;
                }
                break;
            case 70:
                {
                    short value = *(short*)(apCompiledParams + auiOffset);
                    auiOffset += 2;
                    if (apScript->GetIsCompiled())
                        *va_arg(ap, int*) = value;
                }
                break;
            case 41:
                {
                    int value = *(int*)(apCompiledParams + auiOffset);
                    auiOffset += 4;
                    if (apScript->GetIsCompiled())
                        *va_arg(ap, int*) = value;
                }
                break;
            case 32:
                {
                    uint16_t value = *(uint16_t*)(apCompiledParams + auiOffset);
                    auiOffset += 2;
                    if (apScript->GetIsCompiled())
                        *va_arg(ap, unsigned char*) = static_cast<unsigned char>(value);
                }
                break;
            case 81:
                {
                    const int* pSrc = reinterpret_cast<const int*>(apCompiledParams + auiOffset);
                    auiOffset += 8;
                    if (apScript->GetIsCompiled())
                    {
                        int* dest = va_arg(ap, int*);
                        dest[0] = pSrc[0];
                        dest[1] = pSrc[1];
                    }
                }
                break;
            case 82:
                {
                    const int* pSrc = reinterpret_cast<const int*>(apCompiledParams + auiOffset);
                    auiOffset += 8;
                    if (apScript->GetIsCompiled())
                    {
                        int* dest = va_arg(ap, int*);
                        dest[0] = pSrc[0];
                        dest[1] = pSrc[1];
                    }
                }
                break;
            case 87:
                {
                    uint16_t value = *(uint16_t*)(apCompiledParams + auiOffset);
                    auiOffset += 2;
                    if (apScript->GetIsCompiled())
                        *va_arg(ap, int*) = static_cast<int>(value) << 16;
                }
                break;
            default:
                return false;
            }
        }
    }

    return true;
}
}   // namespace f4m_1404e37d0
