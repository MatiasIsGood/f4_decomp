// src/f4staging/f4blk_142740000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <type_traits>

// @f4 0x14274b420
namespace f4m_14274b420 {
extern char DAT_14307db80[];
int __stdcall FormatTextBuffer(char* buffer, size_t bufferSize, const char* format, ...);
void FUN_141b41e70(void*, const char*);

void FUN_14274b420(void* apArg1, void* apArg2)
{
    void* v1 = *(void**)apArg1;
    void* v2 = *(void**)v1;
    char buffer[1024];
    FormatTextBuffer(buffer, sizeof(buffer), DAT_14307db80, v2);
    FUN_141b41e70(apArg2, buffer);
}
}   // namespace f4m_14274b420

// @f4 0x14274bcc0
namespace f4m_14274bcc0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_14276e9e0();

void FUN_14274bcc0(void)
{
    FUN_14276e9e0();
    return;
}
}   // namespace f4m_14274bcc0

// @f4 0x14274bd30
namespace f4m_14274bd30 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x18];
    Object3* m18; // +0x18
};

struct Object3
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

struct Object4
{
    Object5* m0; // +0x0
    void* m8; // +0x8
};

struct Object5
{
    void* m0; // +0x0
};

struct Object6
{
    virtual void* vf0(int);
    int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
};


void* FUN_140036a00(void*, void*, Object*);
void* FUN_141b41d70(void*, void*);

int FUN_14274bd30(Object4* apArg1, void* apArg2, Object* apArg3)
{
    if (apArg3->m0 != 0)
    {
        Object6* value2 = 0;
        if (apArg3->m0->m18 != 0)
        {
            void* value = apArg3->m0->m18;
            _InterlockedIncrement((long*)&apArg3->m0->m18->m8);
            value2 = (Object6*)value;
        }
        if ((void*)value2->m10 == (void*)apArg1->m0->m0)
        {
            void* result = FUN_140036a00(apArg1->m8, apArg2, apArg3);
            if (result != 0)
            {
                FUN_141b41d70(result, apArg2);
            }
        }
        if (_InterlockedDecrement((long*)&value2->m8) == 0)
        {
            value2->vf0(1);
        }
    }
    return 1;
}
}   // namespace f4m_14274bd30

// @f4 0x14274bdd0
namespace f4m_14274bdd0 {
class Target_14274bdd0 {
public:
    virtual void Unk00();
    virtual void Run();  // slot 1
};
struct Owner_14274bdd0 {
    char pad00[0x98];
    Target_14274bdd0* target;  // 98
};

// Calls slot 1 of the owner's target (+0x98) and answers 1.
uint32_t FUN_14274bdd0(Owner_14274bdd0** holder)
{
    (*holder)->target->Run();
    return 1;
}
}   // namespace f4m_14274bdd0

// @f4 0x14274be20
namespace f4m_14274be20 {
struct FixedString
{
    const void* entry;
};

struct HandlePolicy;
struct HandlePolicyOperations
{
    std::aligned_storage<0x78, 8>::type baseOperations;
    void (*describeHandle)(HandlePolicy* policy, uint64_t handle, FixedString* description);
};

struct HandlePolicy
{
    const HandlePolicyOperations* operations;
};

struct ScriptRuntime
{
    std::aligned_storage<0x90, 8>::type runtimeState;
    HandlePolicy* handlePolicy;
};

struct Substitution
{
    ScriptRuntime* runtime;
    const uint64_t* replacementHandle;
    const uint64_t* originalHandle;
    const FixedString* scriptName;
};

struct FormatBuffer
{
    char inlineText[1024];
    char* text;
    uint16_t size;
    uint16_t flags;

    FormatBuffer() : text(0), size(0), flags(0) {}
    void Unlink() { text = 0; }
};

extern const char DAT_14307e170[];
extern const char DAT_142c4bb83[];

void FUN_141b41ca0(FixedString* string);
void FUN_141b41e60(FixedString* string);
void FUN_141b41e70(FixedString* string, const char* text);
const char* FUN_141b41fe0(const FixedString* string);
void FUN_140550b00(FormatBuffer* output, const char* format, ...);

void FUN_14274be20(const Substitution* substitution, FixedString* message)
{
    FixedString replacementDescription;
    FUN_141b41ca0(&replacementDescription);

    HandlePolicy* policy = substitution->runtime->handlePolicy;
    policy->operations->describeHandle(policy, *substitution->replacementHandle, &replacementDescription);

    FormatBuffer buffer;
    const char* description = FUN_141b41fe0(&replacementDescription);
    const char* scriptName = FUN_141b41fe0(substitution->scriptName);
    FUN_140550b00(&buffer, DAT_14307e170,
                  *substitution->originalHandle, scriptName, description);

    const char* text = buffer.text;
    FUN_141b41e70(message, text ? text : DAT_142c4bb83);
    buffer.Unlink();
    FUN_141b41e60(&replacementDescription);
}
}   // namespace f4m_14274be20

// @f4 0x14274bf20
namespace f4m_14274bf20 {
class BSFixedString
{
public:
    BSFixedString& operator=(const char* a_string);
};

// Fixed 1 KB text buffer filled by a printf-style formatter.
struct FormatBuffer
{
    char        text[0x400];
    const char* result;
    int         length;

    FormatBuffer() : result(0), length(0) {}
};

void FUN_140550b00(FormatBuffer* a_buffer, const char* a_format, ...);

// Builds the "Animation Events:" header line, prefixed by the owner's indent string.
void FUN_14274bf20(const char** a_prefix, BSFixedString* a_out)
{
    FormatBuffer buffer;
    FUN_140550b00(&buffer, "%sObject Variables:", *a_prefix);
    *a_out = buffer.result ? buffer.result : "";
}
}   // namespace f4m_14274bf20

// @f4 0x14274bfa0
namespace f4m_14274bfa0 {
// src: PC_PDB_2019 0x14274bfa0
// Body of the attached-script visitor lambda: logs every script variable that points at the object.

class ErrorLogger;

class Object
{
public:
    void FUN_1426ed860(const char* apObjectName, uint64_t aHandle, ErrorLogger& arLog) const;
};

// Holds either one inline entry or a pointer to the entries; the low bit of an entry is a flag.
struct AttachedScriptList
{
    uint32_t uiSize;
    union
    {
        uintptr_t* pEntries;
        uintptr_t inlineEntry;
    };

    const uintptr_t* GetEntries() const { return uiSize > 1 ? pEntries : &inlineEntry; }
};

struct VirtualMachine
{
    char pad00[0x80];
    ErrorLogger* pErrorLogger;
};

struct ObjectName
{
    char pad00[0x40];
    const char* pName;

    const char* CStr() const { return pName ? pName : ""; }
};

struct DumpVarsVisitor
{
    uint64_t handle;
    VirtualMachine* pVM;
    ObjectName* pObjectName;

    uint32_t FUN_14274bfa0(uint64_t, AttachedScriptList& aScriptList) const;
};

uint32_t DumpVarsVisitor::FUN_14274bfa0(uint64_t, AttachedScriptList& aScriptList) const
{
    uint64_t objectHandle = handle;
    VirtualMachine* vm = pVM;
    ObjectName* objectName = pObjectName;
    const uintptr_t* entries = aScriptList.GetEntries();
    for (uint32_t i = 0; i < aScriptList.uiSize; ++i)
    {
        Object* script = (Object*)(entries[i] & ~(uintptr_t)1);
        if (script)
        {
            script->FUN_1426ed860(objectName->CStr(), objectHandle, *vm->pErrorLogger);
        }
    }
    return 1;
}
}   // namespace f4m_14274bfa0
