// src/f4staging/f4blk_142700000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include <intrin.h>

// @f4 0x142706c40
namespace f4m_142706c40 {
extern const char DAT_142c4bb84[];  // "."
extern const char DAT_142c4bde0[];  // "%u"
extern const char DAT_142c9e97c[];  // "?"
extern const char DAT_142db94f8[];  // "\""
extern const char DAT_142ee7e88[];  // "\" "
extern const char DAT_14307b370[];  // "<unknown object>."
extern const char DAT_14307b52c[];  // "[%s]."
extern const char DAT_14307b538[];  // "<unknown self>."
extern const char DAT_14307b548[];  // "() - "
extern const char DAT_14307b550[];  // "Line "
extern const char DAT_14307b558[];  // "<unknown function>() - \"unknown source\" Line ?"
extern const char DAT_14307b588[];  // "<unknown function>() - Line ?"

extern BSFixedString DAT_14671e6a8;  // sEmptyStateNameC

namespace BSScript {

struct Object;
struct ObjectTypeInfo;
struct IFunction;

// A reference to a script object: one pointer wide.  src: PDB 1.10.155
struct ObjectPtr {
    Object* pPtr;
};

// The value part of a variable: a raw type, or the complex type it points at.
union TypeInfoData {
    unsigned int eRawType;
    void* pComplexTypeInfo;
};

// src: PDB 1.10.155
struct TypeInfo {
    TypeInfoData uData;
};

// src: PDB 1.10.155
struct Variable {
    TypeInfo VarType;
    unsigned __int64 uiValue;
};

// One call frame of a paused script.  src: PDB 1.10.155
struct StackFrame {
    void* rkParent;
    void* pPreviousFrame;
    ObjectPtr pOwningFunction;
    ObjectPtr pOwningObjectType;
    unsigned int uiIP;
    unsigned int uiUnused;
    Variable kSelf;
    unsigned int uiSize;
    bool bInstructionsValid;
};

// The script function of a frame; only its reference count and the slots read here.  src: PDB 1.10.155
struct IFunction {
    volatile long refCount;
    virtual void dtr(unsigned int flags) = 0;
    virtual const BSFixedString* GetName() = 0;
    virtual void* GetObjectTypeName() = 0;
    virtual const BSFixedString* GetStateName() = 0;
    virtual void* GetReturnType() = 0;
    virtual unsigned int GetParamCount() = 0;
    virtual void* GetParam() = 0;
    virtual unsigned int GetStackFrameSize() = 0;
    virtual bool GetIsNative() = 0;
    virtual bool GetIsStatic() = 0;
    virtual bool GetIsEmpty() = 0;
    virtual void* GetFunctionType() = 0;
    virtual unsigned int GetUserFlags() = 0;
    virtual const BSFixedString* GetDocString() = 0;
    virtual void* InsertLocals() = 0;
    virtual void* Call() = 0;
    virtual const BSFixedString* GetSourceFilename() = 0;
    virtual bool TranslateIPToLineNumber(unsigned int uiIP, unsigned int* puiLineNumber) = 0;
};

// The type of a script object; sName is the type's name.  src: PDB 1.10.155
struct ObjectTypeInfo {
    volatile long refCount;
    BSFixedString sName;
    virtual void dtr(unsigned int flags) = 0;
};

// The handle policy's vtable; only the slot that spells a handle out is used.
struct HandlePolicyVtbl {
    void* unusedSlots[15];
    void (*ConvertHandleToString)(void* self, unsigned __int64 handle, BSFixedString* name);
};

struct HandlePolicy {
    HandlePolicyVtbl* __vftable;
};

class Stack {
    void TranslateStackFrame(const StackFrame& akFrame, BSFixedString& arsTrace, bool abIncludeFilename) const;
};

}  // namespace BSScript

extern BSScript::HandlePolicy* DAT_14671e578;  // Object::pHandlePolicy

extern "C" {
int FUN_1400431d0(char* dst, size_t dstSize, const char* format, ...);        // BSsprintf
int FUN_1404de1a0(const BSScript::TypeInfo* type);                           // TypeInfo::GetRawType
void FUN_141b41ca0(BSFixedString* str);                                      // BSFixedString::BSFixedString
void FUN_141b41e60(BSFixedString* str);                                      // BSFixedString::~BSFixedString
void FUN_141b41e70(BSFixedString* str, const char* text);                    // BSFixedString::operator<<
const char* FUN_141b41fe0(const BSFixedString* str);                         // BSFixedString::QString
void FUN_1426ebfa0(BSScript::Object* object);                                // Object::~Object
unsigned __int64 FUN_1426ec110(const BSScript::Object* object);              // Object::GetHandle
void FUN_1426ed160(BSScript::Object* object);                                // Object::IncRef
unsigned int FUN_1426ed210(BSScript::Object* object);                        // Object::DecRef
BSScript::ObjectPtr* FUN_1426ef0f0(const BSScript::Variable* variable);      // Variable::AsObjectReference
void FUN_1426f0960(BSScript::Variable* variable);                            // Variable::Cleanup
void FUN_1426f0fb0(BSScript::Variable* dst, const BSScript::Variable* src);  // Variable::Assign
}

// Builds one line of a script stack trace.  src: PC_PDB_2019 0x142706c40
void BSScript::Stack::TranslateStackFrame(const BSScript::StackFrame& akFrame,
                                          BSFixedString& arsTrace,
                                          bool abIncludeFilename) const
{
    BSFixedString sselfObj;
    BSScript::Variable kself;
    char slineNumber[24];
    char scurrentLine[0x400];

    kself.VarType.uData.pComplexTypeInfo = nullptr;
    kself.uiValue = 0;
    kself.VarType.uData.eRawType = 0;
    FUN_1426f0fb0(&kself, &akFrame.kSelf);

    if (FUN_1404de1a0(&kself.VarType) == 1) {
        BSScript::Object* pSelf = FUN_1426ef0f0(&kself)->pPtr;
        if (pSelf != nullptr)
            FUN_1426ed160(pSelf);
        FUN_141b41ca0(&sselfObj);
        BSScript::HandlePolicyVtbl* pPolicyVtbl = DAT_14671e578->__vftable;
        unsigned __int64 handle = FUN_1426ec110(pSelf);
        pPolicyVtbl->ConvertHandleToString(DAT_14671e578, handle, &sselfObj);
        FUN_1400431d0(scurrentLine, 0x400, DAT_14307b52c, FUN_141b41fe0(&sselfObj));
        FUN_141b41e60(&sselfObj);
        if (pSelf != nullptr && FUN_1426ed210(pSelf) == 0) {
            FUN_1426ebfa0(pSelf);
            MemoryManager::Instance().Deallocate(pSelf, false);
        }
    } else {
        strcpy_s(scurrentLine, 0x400, DAT_14307b538);
    }

    BSScript::ObjectTypeInfo* pOwningType = nullptr;
    const char* pTypeSeparator;
    if (akFrame.pOwningObjectType.pPtr != nullptr) {
        pOwningType = (BSScript::ObjectTypeInfo*)akFrame.pOwningObjectType.pPtr;
        _InterlockedIncrement(&pOwningType->refCount);
        strcat_s(scurrentLine, 0x400, FUN_141b41fe0(&pOwningType->sName));
        pTypeSeparator = DAT_142c4bb84;
    } else {
        pTypeSeparator = DAT_14307b370;
    }
    strcat_s(scurrentLine, 0x400, pTypeSeparator);

    BSScript::IFunction* pFunction = nullptr;
    if (akFrame.pOwningFunction.pPtr != nullptr) {
        pFunction = (BSScript::IFunction*)akFrame.pOwningFunction.pPtr;
        _InterlockedIncrement(&pFunction->refCount);
        if (pFunction->GetStateName()->pData != DAT_14671e6a8.pData) {
            strcat_s(scurrentLine, 0x400, FUN_141b41fe0(pFunction->GetStateName()));
            strcat_s(scurrentLine, 0x400, DAT_142c4bb84);
        }
        strcat_s(scurrentLine, 0x400, FUN_141b41fe0(pFunction->GetName()));
        strcat_s(scurrentLine, 0x400, DAT_14307b548);
        if (abIncludeFilename) {
            strcat_s(scurrentLine, 0x400, DAT_142db94f8);
            strcat_s(scurrentLine, 0x400, FUN_141b41fe0(pFunction->GetSourceFilename()));
            strcat_s(scurrentLine, 0x400, DAT_142ee7e88);
        }
        strcat_s(scurrentLine, 0x400, DAT_14307b550);
        {
            // Q14: the scope keeps the zero of uiLineNumber next to the call that fills it in.
            unsigned int uiLineNumber = 0;
            if (pFunction->TranslateIPToLineNumber(akFrame.uiIP, &uiLineNumber)) {
                FUN_1400431d0(slineNumber, 0x10, DAT_142c4bde0, uiLineNumber);
                strcat_s(scurrentLine, 0x400, slineNumber);
            } else {
                strcat_s(scurrentLine, 0x400, DAT_142c9e97c);
            }
        }
    } else if (abIncludeFilename) {
        strcat_s(scurrentLine, 0x400, DAT_14307b558);
    } else {
        strcat_s(scurrentLine, 0x400, DAT_14307b588);
    }

    FUN_141b41e70(&arsTrace, scurrentLine);
    if (pFunction != nullptr && _InterlockedDecrement(&pFunction->refCount) == 0)
        pFunction->dtr(1);
    if (pOwningType != nullptr && _InterlockedDecrement(&pOwningType->refCount) == 0)
        pOwningType->dtr(1);
    FUN_1426f0960(&kself);
}
}   // namespace f4m_142706c40

// @f4 0x142706ff0
namespace f4m_142706ff0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// Frees the held block on the engine heap.
void FUN_142706ff0(void** holder)
{
    void* block = *holder;
    if (block) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(block, false);
    }
}
}   // namespace f4m_142706ff0
