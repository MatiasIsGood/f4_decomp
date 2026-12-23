// src/f4staging/f4blk_141320000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141320500
namespace f4m_141320500 {

namespace BSScript
{
struct TypeInfo
{
    union {
        uint64_t type;
        uint32_t rawType;
    };

    void SetScalar()
    {
        const uint32_t code = rawType;
        const uint32_t primitiveArrayIndex = code - 11;
        if (primitiveArrayIndex <= 6 || (code >= 18 && (code & 1) != 0)) {
            if (code >= 18) {
                type &= ~uint64_t(1);
            } else {
                uint32_t scalar = code;
                if (primitiveArrayIndex <= 6)
                    scalar -= 10;
                rawType = scalar;
            }
        }
    }
};

class Variable
{
public:
    Variable()
    {
        typeInfo.type = 0;
        typeInfo.rawType = 0;
        value = 0;
    }

    ~Variable()
    {
        Cleanup();
    }

    Variable& operator=(const Variable& other)
    {
        Assign(other);
        return *this;
    }

private:
    void Cleanup();
    void Assign(const Variable& other);
    TypeInfo typeInfo;
    uint64_t value;
};

struct Array
{
    uint64_t unknown00, unknown08, unknown10;
    Variable* data;
};
}

bool FUN_14131f870(void* context, void* element, BSScript::TypeInfo& elementType,
                   void* property, const char* description, BSScript::Variable& result);

struct PropertyArrayBinding
{
    const BSScript::TypeInfo* arrayType;
    bool* success;
    void* context;
    void* property;
    BSScript::Array** array;
    uint32_t* index;
};

// src: reasoned name; converts and stores an element of a Papyrus property array
int BindPropertyArrayElement(PropertyArrayBinding* binding, void* aElementValue)
{
    const BSScript::TypeInfo* arrayType = binding->arrayType;
    BSScript::Variable newVar;
    BSScript::TypeInfo elementTypeInfo = *arrayType;
    elementTypeInfo.SetScalar();
    *binding->success = FUN_14131f870(binding->context, aElementValue, elementTypeInfo, binding->property,
                                      "Element of array in property", newVar);
    if (*binding->success)
        (*binding->array)->data[*binding->index] = newVar;
    ++*binding->index;
    return *binding->success ? 1 : 0;
}
}   // namespace f4m_141320500

// @f4 0x141320c20
namespace f4m_141320c20 {
class BSFixedString
{
public:
    BSFixedString() { FUN_141b41ca0(); }
    ~BSFixedString();
    BSFixedString& operator=(const char* text);

    void FUN_141b41ca0();
    const char* FUN_141b41fe0() const;

    void* data;
};

int FormatTextBuffer(char* buffer, unsigned __int64 size, const char* format, ...);

struct NamedObject
{
    uint8_t unk00[0x10];
    BSFixedString name;  // 10
};

class TypeNameSource
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void GetTypeName(void* type, BSFixedString& name);  // slot 15
};

class TypeNameProvider
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual void Slot47();
    virtual void Slot48();
    virtual void Slot49();
    virtual void Slot50();
    virtual TypeNameSource* GetTypeNameSource();  // slot 51
};

struct BindTarget
{
    void* type;                    // 00
    NamedObject* script;           // 08
    TypeNameProvider* provider;    // 10
};

struct StructBindError
{
    BindTarget* target;            // 00
    const char** kind;             // 08
    BSFixedString* propertyName;   // 10
    NamedObject** structType;      // 18

    void FUN_141320c20(BSFixedString& message) const;
};

// Builds the error text for a struct property that could not be bound.
void StructBindError::FUN_141320c20(BSFixedString& message) const
{
    BSFixedString attachedTo;
    target->provider->GetTypeNameSource()->GetTypeName(target->type, attachedTo);
    char text[512];
    FormatTextBuffer(text, sizeof(text), "%s %s on script %s attached to %s cannot be bound because a struct of type %s could not be created",
        *kind, propertyName->FUN_141b41fe0(), target->script->name.FUN_141b41fe0(), attachedTo.FUN_141b41fe0(),
        (*structType)->name.FUN_141b41fe0());
    message = text;
}
}   // namespace f4m_141320c20

// @f4 0x141320e50
namespace f4m_141320e50 {
// src: PC_PDB_2019 0x141320e50
// <lambda_2a3a9b346400c5bd9a020d8e08352b72>::operator()
// in Game/Script/BGSGameScriptObjectBindPolicy.cpp
// Builds the "script object attached to" message and stores it in the result string.

// The engine's fixed string (one data pointer).
class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();
    const char* QString() const;
    BSFixedString& operator=(const char* str);

private:
    void* m_data;
};

// The engine's printf-style message builder.
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);

// The localised message format of the bind policy.
extern const char DAT_142d8fc30;

// An object with a BSFixedString name at +0x10.
struct NamedObject {
    void* unk00;
    void* unk08;
    BSFixedString name;
};

struct VForm;

// The object whose virtual function 51 hands back the form the object is attached to.
struct VAttachedTo {
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual VForm* v51();
};

// The form the script object is attached to.
struct VForm {
    virtual void f00();
    virtual void f01();
    virtual void f02();
    virtual void f03();
    virtual void f04();
    virtual void f05();
    virtual void f06();
    virtual void f07();
    virtual void f08();
    virtual void f09();
    virtual void f10();
    virtual void f11();
    virtual void f12();
    virtual void f13();
    virtual void f14();
    virtual void f15(void* target, BSFixedString* name);
};

// The script object the lambda walks.
struct ScriptObject {
    void* attachedTo;        // +0x00  what the form is attached to
    NamedObject* name;       // +0x08  its name
    VAttachedTo* owner;      // +0x10  the object that knows the attached form
};

// The lambda's captured state.
struct BindState {
    ScriptObject** script;         // +0x00
    const char** messageArg;       // +0x08
    BSFixedString* subjectName;    // +0x10
    BSFixedString* targetName;     // +0x18
    NamedObject** objectName;      // +0x20
};

void FUN_141320e50(BindState* state, BSFixedString* result)
{
    BSFixedString sobjAttachedToString;
    char smsg[0x200];

    VForm* form = (*state->script)->owner->v51();
    form->f15((*state->script)->attachedTo, &sobjAttachedToString);

    FormatTextBuffer(smsg, sizeof(smsg), &DAT_142d8fc30,
                     *state->messageArg,
                     state->subjectName->QString(),
                     (*state->script)->name->name.QString(),
                     sobjAttachedToString.QString(),
                     state->targetName->QString(),
                     (*state->objectName)->name.QString());

    *result = smsg;
}
}   // namespace f4m_141320e50
