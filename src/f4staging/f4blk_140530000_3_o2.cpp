// src/f4staging/f4blk_140530000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <functional>
#include <intrin.h>
#include <stdlib.h>
#include "BSFixedString.h"
#include "MemoryManager.h"

// @f4 0x1405330d0
namespace f4m_1405330d0 {
struct NameHandle;
struct LogSink;

struct FormattedText
{
    char inlineBuffer[0x200];
    char* heapBuffer;
    uint32_t length;
};

struct AliasInfo
{
    uint64_t unk00;
    NameHandle* name;
};

struct StageOwner
{
    uint64_t unk00;
    std::function<void()> onFirstUse;
};

extern LogSink* DAT_1458e0ae0;
extern const char DAT_142c4bb83[];

const char* FUN_141b41fe0(NameHandle* const* handle);
void FUN_140550ad0(FormattedText* text, const char* format, ...);
void FUN_141262e90(LogSink* sink, const char* message);

// Captured state of the alias-logging closure.
struct AliasLogClosure
{
    bool* done;
    StageOwner* owner;
    AliasInfo* alias;
    NameHandle** questName;
    uint32_t* formId;

    void FUN_1405330d0();
};

void AliasLogClosure::FUN_1405330d0()
{
    if (!*done)
    {
        *done = true;
        if (owner->onFirstUse)
        {
            owner->onFirstUse();
        }
    }
    FormattedText text;
    text.heapBuffer = 0;
    text.length = 0;
    const char* questText = FUN_141b41fe0(questName);
    const char* aliasText = FUN_141b41fe0(&alias->name);
    FUN_140550ad0(&text, "--- Papyrus - Alias %s on Quest %s (%08X)", aliasText, questText, *formId);
    FUN_141262e90(DAT_1458e0ae0, text.heapBuffer ? text.heapBuffer : DAT_142c4bb83);
}
}   // namespace f4m_1405330d0

// @f4 0x1405331a0
namespace f4m_1405331a0 {
struct Object_1405331a0;
struct Object2_1405331a0;
struct Object3_1405331a0;
struct Object4_1405331a0;
struct Object5_1405331a0;

struct Object_1405331a0
{
    Object2_1405331a0* m0; // +0x0
};

struct Object2_1405331a0
{
    uint8_t pad0[0x8c];
    unsigned short m8c; // +0x8c
};

struct Object3_1405331a0
{
    Object4_1405331a0* m0; // +0x0
    void* m8; // +0x8
};

struct Object4_1405331a0
{
    virtual void unk0();
    virtual void unk8();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual void unkd0();
    virtual void unkd8();
    virtual void unke0();
    virtual void unke8();
    virtual void unkf0();
    virtual void unkf8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void unk168();
    virtual void unk170();
    virtual void unk178();
    virtual void unk180();
    virtual void unk188();
    virtual void unk190();
    virtual Object5_1405331a0* unk198(Object_1405331a0*);
};

struct Object5_1405331a0
{
    virtual void unk0();
    virtual void unk8();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void* unk38(int, void*);
};

void* FUN_140544eb0(void*, void*, void*, void*);

int FUN_1405331a0(Object3_1405331a0* apArg1, Object_1405331a0* apArg2)
{
    void* tmp;
    if (apArg2->m0 != 0 && apArg2->m0->m8c != 0)
    {
        Object4_1405331a0* value2 = apArg1->m0;
        tmp = apArg2;
        Object5_1405331a0* result = (Object5_1405331a0*)value2->unk198(apArg2);
        void* result2 = result->unk38(0xa3, apArg2->m0);
        FUN_140544eb0(result2, apArg1, apArg1->m8, &tmp);
    }
    return 1;
}
}   // namespace f4m_1405331a0

// @f4 0x140533220
namespace f4m_140533220 {
struct Effect_140533220
{
    char pad00[0x8c];
    uint16_t id;            // 0x8c
};

struct Holder_140533220
{
    Effect_140533220* effect;
};

struct TextBuffer_140533220
{
    char buffer[0x200];
    char* text;             // 0x200
    uint32_t length;        // 0x208
    char pad[4];
};

extern void* DAT_1458e0ae0;
extern const char DAT_142c4bb83[];

void FUN_140550ad0(TextBuffer_140533220* out, const char* format, ...);
void FUN_141262e90(void* log, const char* format, ...);

void FUN_140533220(Holder_140533220** self)
{
    TextBuffer_140533220 text;
    text.text = 0;
    text.length = 0;
    FUN_140550ad0(&text, "--- Papyrus - Active magic effect %hu", (*self)->effect->id);
    FUN_141262e90(DAT_1458e0ae0, text.text ? text.text : DAT_142c4bb83);
}
}   // namespace f4m_140533220

// @f4 0x140533290
namespace f4m_140533290 {
struct SmartPtr
{
    void** vtable;
    long refCount;
};

struct SmartPtrHolder
{
    SmartPtr* value;
};

struct TypeInfo
{
    uint8_t pad0[0x18];
    SmartPtr* __restrict parent;
};

struct String
{
    uint8_t data[8];
};

extern uint8_t DAT_1459da168[];
uint8_t FUN_1426f4010(void*, const String&, const String&, SmartPtrHolder&, bool);

static inline void ReleaseSmartPointer(SmartPtr* ptr)
{
    if (ptr)
    {
        if ((_InterlockedDecrement(&ptr->refCount)) == 0)
        {
            ((void(*)(SmartPtr*, int))ptr->vtable[0])(ptr, 1);
        }
    }
}

uint8_t FUN_140533290(SmartPtrHolder* apObjType, const String& asFunction, SmartPtrHolder& arpFunction)
{
    int decrement = -1;
    SmartPtr* __restrict function;
    function = arpFunction.value;

    if (function != 0)
    {
        arpFunction.value = 0;
        if ((_InterlockedExchangeAdd(&function->refCount, decrement)) - 1 == 0)
        {
            ((void(*)(SmartPtr*, uint32_t))function->vtable[0])(function, 1);
        }
    }

    SmartPtr* __restrict objType;
    objType = (&apObjType->value)[0];
    if (objType)
    {
        _InterlockedIncrement(&objType->refCount);
    }

    SmartPtr* __restrict current;
    current = objType;
    while (current != 0)
    {
        if ((&arpFunction.value)[0] != 0)
            break;

        FUN_1426f4010(current, *(const String*)&DAT_1459da168, asFunction, arpFunction, true);

        SmartPtr* parent;
        auto t1 = (TypeInfo*)current;
        parent = ((t1))->parent;
        if (parent != current)
        {
            SmartPtr* previous = current;
            current = parent;

            if (0 != parent)
            {
                _InterlockedIncrement(&parent->refCount);
            }

            if (0 != previous)
            {
                if ((_InterlockedExchangeAdd(&previous->refCount, decrement)) - 1 == 0)
                {
                    ((void(*)(SmartPtr*, uint32_t))previous->vtable[0])(previous, 1);
                }
            }
        }
    }

    char result = (&arpFunction.value)[0] != 0;
    ReleaseSmartPointer(current);
    return result;
}
}   // namespace f4m_140533290

// @f4 0x140533380
namespace f4m_140533380 {
// addr: 0x140533380
// src: public symbol PC_PDB_2019 0x140533380
// GetOldVariableValue(asName, abWantRef, apScript, apScriptLocals, arValue)

struct Script140533380;
struct ScriptLocals140533380;

// Script::FindVariable(asName, apIndex)
extern "C" char FUN_1404e3000(const Script140533380* apScript, const char* asName, unsigned int* apIndex);
// ScriptLocals::IsReferenceVariable(auiIndex)
extern "C" bool FUN_1404e10a0(const ScriptLocals140533380* apLocals, unsigned int auiIndex);
// ScriptLocals::GetVariable(auiIndex, apScript)
extern "C" float FUN_1404e0fd0(const ScriptLocals140533380* apLocals, unsigned int auiIndex, const Script140533380* apScript);

bool FUN_140533380(const char* asName, bool abWantRef, Script140533380* apScript, ScriptLocals140533380* apScriptLocals, float& arValue)
{
    bool bResult = false;
    if (apScript && apScriptLocals)
    {
        unsigned int uivarIndex = 0;
        if (FUN_1404e3000(apScript, asName, &uivarIndex))
        {
            if (FUN_1404e10a0(apScriptLocals, uivarIndex) == abWantRef)
            {
                bResult = true;
                arValue = FUN_1404e0fd0(apScriptLocals, uivarIndex, apScript);
            }
        }
    }
    return bResult;
}
}   // namespace f4m_140533380

// @f4 0x140533420
namespace f4m_140533420 {
// src: PC_PDB_2019 0x140533420
// `anonymous namespace'::CalculateFormFromString: resolves a form named by a console
// script string, falling back through the editor id, a hexadecimal numeric id and a
// reference variable of the script.

class TESForm {
public:
    static TESForm* GetFormByNumericID(unsigned int id);
};
extern "C" TESForm* FUN_140152eb0(const char* name);

class Script;

class ScriptLocals {
public:
    bool IsReferenceVariable(unsigned int index) const;
    float GetVariable(unsigned int index, const Script* script) const;
};

class Script {
public:
    char FindVariable(const char* name, unsigned int* index) const;
};

extern "C" void FUN_1404e4410(unsigned int* formID, float* value);

extern TESForm* DAT_145aa4388;
extern __declspec(thread) TESForm* DAT_146a8c878;

bool CalculateFormFromString(const char* const apString, Script const* const apScript,
                             ScriptLocals const* const apScriptLocals, TESForm*& arpOutForm)
{
    bool found = false;
    arpOutForm = 0;
    if (apString && apString[0] && _stricmp(apString, "none")) {
        if (_stricmp(apString, "Player") == 0) {
            arpOutForm = DAT_145aa4388;
            found = true;
        } else if (_stricmp(apString, "selected") == 0) {
            arpOutForm = DAT_146a8c878;
            found = true;
        } else {
            arpOutForm = FUN_140152eb0(apString);
            if (arpOutForm) {
                found = true;
            } else {
                char* end = 0;
                unsigned int formID = strtoul(apString, &end, 16);
                arpOutForm = TESForm::GetFormByNumericID(formID);
                if (arpOutForm) {
                    found = true;
                } else {
                    float oldScriptValue = 0.0f;
                    if (apScript && apScriptLocals) {
                        unsigned int pendPos = 0;
                        if (apScript->FindVariable(apString, &pendPos) &&
                            apScriptLocals->IsReferenceVariable(pendPos) == 1) {
                            oldScriptValue = apScriptLocals->GetVariable(pendPos, apScript);
                            FUN_1404e4410(&formID, &oldScriptValue);
                            arpOutForm = TESForm::GetFormByNumericID(formID);
                            found = (arpOutForm != 0);
                        }
                    }
                }
            }
        }
    } else {
        found = true;
    }
    return found;
}
}   // namespace f4m_140533420

// @f4 0x140533bb0
namespace f4m_140533bb0 {
// src: PC_PDB_2019
template <class T>
struct BSTSmartPointerIntrusiveRefCount;

template <class T, template <class> class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(nullptr) {}

    static void Release(T* object)
    {
        if (object && object->DecRef() == 0)
            delete object;
    }

    BSTSmartPointer& operator=(const BSTSmartPointer& other)
    {
        T* incoming = other.pPtr;
        T* outgoing = pPtr;
        if (incoming != outgoing)
        {
            if (incoming)
                incoming->IncRef();
            pPtr = incoming;
            if (outgoing && outgoing->DecRef() == 0)
                delete outgoing;
        }
        return *this;
    }

    T* pPtr;
};

namespace BSScript
{
    // src: PC_PDB_2019 for the types and out-of-line members. The reference count is inferred.
    class IFunction
    {
    public:
        virtual ~IFunction();

        void IncRef() { _InterlockedIncrement(&refCount); }
        long DecRef() { return _InterlockedDecrement(&refCount); }

        long refCount;
    };

    class ObjectTypeInfo
    {
    public:
        void IncRef() { _InterlockedIncrement(&refCount); }
        long DecRef() { return _InterlockedDecrement(&refCount); }

        void DestroyAndFree()
        {
            ScalarDeletingDestructor(FreeStorage);
        }

    private:
        enum DeleteFlags
        {
            FreeStorage = 1
        };

        // src: reasoned names for the deleting destructor entry and its storage flag.
        // Q14: This partial type exposes the virtual deleting destructor as an ABI entry.
        virtual void* ScalarDeletingDestructor(unsigned int flags);

        long refCount;
    };

    class Object
    {
    public:
        ~Object();
        void IncRef();
        unsigned int DecRef();

        static void operator delete(void* memory)
        {
            MemoryManager::Instance().Deallocate(memory, false);
        }

        unsigned int flags;
        BSTSmartPointer<ObjectTypeInfo> type;
    };
}

// src: PC_PDB_2019 0x140533290 (GetFunctionFromPapyrusObject)
bool FUN_140533290(const BSTSmartPointer<BSScript::ObjectTypeInfo>& type, const BSFixedString& name,
    BSTSmartPointer<BSScript::IFunction>& function);

// src: PC_PDB_2019 0x140533bb0. Capture names describe their roles in the lookup.
struct FindPapyrusFunction
{
    const BSFixedString& name;
    BSTSmartPointer<BSScript::IFunction>& function;
    bool& ambiguous;
    BSTSmartPointer<BSScript::Object>& owner;

    int FUN_140533bb0(BSScript::Object* apObj) const;
};

int FindPapyrusFunction::FUN_140533bb0(BSScript::Object* apObj) const
{
    if (apObj)
    {
        BSTSmartPointer<BSScript::ObjectTypeInfo> sptype;
        BSTSmartPointer<BSScript::IFunction> spfoundFunction;
        sptype = apObj->type;
        const bool found = FUN_140533290(sptype, name, spfoundFunction);
        BSScript::IFunction* foundFunction = spfoundFunction.pPtr;
        // Q14: Keep the initial pointer for a failed lookup and reread it after updating the captures.
        if (!found)
            spfoundFunction.Release(foundFunction);
        else if (foundFunction)
        {
            if (function.pPtr)
                ambiguous = true;
            else
            {
                apObj->IncRef();
                BSScript::Object* previousOwner = owner.pPtr;
                if (previousOwner != apObj)
                {
                    owner.pPtr = apObj;
                    apObj = previousOwner;
                }
                if (apObj && apObj->DecRef() == 0)
                    delete apObj;
                function = spfoundFunction;
            }
            spfoundFunction.Release(spfoundFunction.pPtr);
        }

        if (sptype.pPtr && sptype.pPtr->DecRef() == 0)
            sptype.pPtr->DestroyAndFree();
    }
    return !ambiguous;
}
}   // namespace f4m_140533bb0
