// src/f4staging/f4blk_140530000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>

// @f4 0x140532570
namespace f4m_140532570 {
// Always false (a trivial override).
bool FUN_140532570()
{
    return false;
}
}   // namespace f4m_140532570

// @f4 0x140532580
namespace f4m_140532580 {
struct WorkshopRef {
    void** vtable;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t formID;
};

extern "C" const char DAT_142ca1ca0[];
extern "C" const char DAT_142ca1ce8[];
extern "C" const char DAT_142ca1d58[];
extern "C" const char DAT_142ca1d10[];
extern void* DAT_1458e0ae0;
WorkshopRef* FUN_1401ee6f0(int8_t* state);
void FUN_141262e90(void* console, const char* format, ...);

static inline const char* GetName(WorkshopRef* ref)
{
    return ((const char* (*)(WorkshopRef*))ref->vtable[0x1d0 / 8])(ref);
}

bool FUN_140532580(void* a1, void* a2, void* a3, void* a4)
{
    int8_t state = 1;
    WorkshopRef* ref = FUN_1401ee6f0(&state);
    switch (state) {
    case 0:
        {
        uint32_t id = ref->formID;
        void* console = DAT_1458e0ae0;
        const char* name = GetName(ref);
        FUN_141262e90(console, DAT_142ca1d58, name, id);
    }
        break;
    case 1:
        FUN_141262e90(DAT_1458e0ae0, DAT_142ca1d10);
        break;
    case 2:
        FUN_141262e90(DAT_1458e0ae0, DAT_142ca1ce8);
        break;
    case 3:
        {
        uint32_t id = ref->formID;
        void* console = DAT_1458e0ae0;
        const char* name = GetName(ref);
        FUN_141262e90(console, DAT_142ca1ca0, name, id);
    }
        break;
    }
    return true;
}
}   // namespace f4m_140532580

// @f4 0x140532660
namespace f4m_140532660 {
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

extern uint32_t DAT_14654202c;  // presentation flags; 8 enables the vertical-blank optimisation

// src: STRING "ToggleVBlankOptim" (short name "tvbo", help "Toggles VBlank optim"), opcode 0x2f4; this is the command's execute function, named the way
// the modding community names command handlers (Cmd_<command>_Execute).
// Flips the vertical-blank optimisation flag and reports the new state on the console.
bool Cmd_ToggleVBlankOptim_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                   ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    if (DAT_14654202c & 8) {
        DAT_14654202c &= ~8u;
        DAT_1458e0ae0->FUN_141262e90("VBlank optimization is now disabled");
    } else {
        DAT_14654202c |= 8;
        DAT_1458e0ae0->FUN_141262e90("VBlank optimization is now enabled");
    }
    return true;
}
}   // namespace f4m_140532660

// @f4 0x1405326c0
namespace f4m_1405326c0 {
extern void FUN_140299630(void *actor, bool enabled);
// src: reasoned — enables a state on an optional actor and acknowledges the
// request.
bool EnableOptionalActorState(void *context, void *argument, void *reference) {
  (void)context;
  (void)argument;
  if (reference) {
    void *actor =
        *(static_cast<const uint8_t *>(reference) + 0x1A) == 65 ? reference : 0;
    if (actor)
      FUN_140299630(reference, true);
  }
  return true;
}
}   // namespace f4m_1405326c0

// @f4 0x1405326f0
namespace f4m_1405326f0 {
struct ScriptParameter;
struct Script;
struct ScriptEventList;
struct SceneNode;
struct ObjectReference;

struct ReferenceDispatch
{
    void* priorMethods[139];
    SceneNode* (*getSceneNode)(ObjectReference* reference, bool firstPerson);
};

struct ObjectReference
{
    const ReferenceDispatch* dispatch;
    void* sourceFile;
    uint32_t flags;
    uint32_t formId;
    uint16_t loadState;
    uint8_t formType;

    ObjectReference* AsActor()
    {
        return formType == 0x41 ? this : 0;
    }
};

struct TintUpdate
{
    uint32_t* color;
    uint32_t* intensity;
};

bool FUN_1404e37d0(const ScriptParameter* parameters, const uint8_t* bytecode,
    uint32_t* opcodeOffset, ObjectReference* subject, ObjectReference* owner,
    Script* script, ScriptEventList* events, ...);
void FUN_140546150(SceneNode* node, const TintUpdate* update);

bool FUN_1405326f0(const ScriptParameter* parameters, const uint8_t* bytecode,
    ObjectReference* subject, ObjectReference* owner, Script* script,
    ScriptEventList* events, double* result, uint32_t* opcodeOffset)
{
    uint32_t color = 0x00ffff00;
    uint32_t intensity = 0xff;
    if (subject && subject->AsActor() &&
        FUN_1404e37d0(parameters, bytecode, opcodeOffset, subject, owner,
            script, events, &color, &intensity))
    {
        const TintUpdate update = { &color, &intensity };
        SceneNode* node = subject->dispatch->getSceneNode(subject, false);
        FUN_140546150(node, &update);
    }
    return true;
}
}   // namespace f4m_1405326f0

// @f4 0x1405327b0
namespace f4m_1405327b0 {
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

extern bool DAT_143718bd0;  // whether ambient particles are drawn

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool FUN_1404e37d0(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "SetAmbientParticlesEnabled" (short name "sape"), opcode 0x2f8; this is the command's execute
// function, named the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Turns ambient particles on (nonzero) or off (zero) and reports the new state on the console.
bool Cmd_SetAmbientParticlesEnabled_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                            TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                            ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    int32_t enable = 0;
    if (FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &enable)) {
        DAT_143718bd0 = enable != 0;
        DAT_1458e0ae0->FUN_141262e90("Ambient Particles %s", enable ? "Enabled" : "Disabled");
    }
    return true;
}
}   // namespace f4m_1405327b0

// @f4 0x140532840
namespace f4m_140532840 {
extern void* DAT_1458e0ae0;
extern const char DAT_142ca1e70[];
void FUN_141262e90(void*, const char*);

bool FUN_140532840()
{
    FUN_141262e90(DAT_1458e0ae0, DAT_142ca1e70);
    return true;
}
}   // namespace f4m_140532840

// @f4 0x140532870
namespace f4m_140532870 {
extern void* DAT_1458e0ae0;
extern const char DAT_142ca1e70[];
void FUN_141262e90(void*, const char*);

bool FUN_140532870()
{
    FUN_141262e90(DAT_1458e0ae0, DAT_142ca1e70);
    return true;
}
}   // namespace f4m_140532870

// @f4 0x1405328a0
namespace f4m_1405328a0 {
// FUN_1405328a0: console command: parses one optional numeric parameter; with no value it
// prints the current stack trace depth, otherwise it sets the depth.

struct ConsoleLog;

extern ConsoleLog* DAT_1458e0ae0;
extern unsigned int DAT_143845970;

bool FUN_1404e37d0(void* a_paramInfo, void* a_scriptData, void* a_offset, void* a_thisObj, void* a_containingObj,
                   void* a_script, void* a_locals, unsigned int* a_value);
void FUN_141262e90(ConsoleLog* a_log, const char* a_format, ...);
void FUN_141b16930(unsigned int a_depth);

bool FUN_1405328a0(void* a_paramInfo, void* a_scriptData, void* a_thisObj, void* a_containingObj, void* a_script,
                   void* a_locals, double* a_result, void* a_offset)
{
    unsigned int depth = 0;
    if (!FUN_1404e37d0(a_paramInfo, a_scriptData, a_offset, a_thisObj, a_containingObj, a_script, a_locals,
                       &depth)) {
        return false;
    }
    if (depth == 0) {
        FUN_141262e90(DAT_1458e0ae0, "Stack trace depth: %u", DAT_143845970);
    } else {
        FUN_141b16930(depth);
    }
    return true;
}
}   // namespace f4m_1405328a0

// @f4 0x140532930
namespace f4m_140532930 {
// Always true (a trivial override).
bool FUN_140532930()
{
    return true;
}
}   // namespace f4m_140532930

// @f4 0x140532940
namespace f4m_140532940 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable21e {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the given object when present; the owning cell is untouched.
int FUN_140532940(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}
}   // namespace f4m_140532940

// @f4 0x140532970
namespace f4m_140532970 {
// An object with an update hook at slot 6.
class Updatable
{
public:
    virtual ~Updatable();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Update();
};

// Updates the object when there is one; always reports success.
int FUN_140532970(Updatable* object)
{
    if (object)
        object->Update();
    return 1;
}
}   // namespace f4m_140532970

// @f4 0x1405329e0
namespace f4m_1405329e0 {
struct Target;
void FUN_140011500(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_1405329e0(Target** slot)
{
    FUN_140011500(*slot);
    return 1;
}
}   // namespace f4m_1405329e0

// @f4 0x140532a10
namespace f4m_140532a10 {
struct Target;
void FUN_1400115b0(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_140532a10(Target** slot)
{
    FUN_1400115b0(*slot);
    return 1;
}
}   // namespace f4m_140532a10

// @f4 0x140532a60
namespace f4m_140532a60 {
extern "C" int FUN_142936d38(void* dst, int value, size_t count);
extern "C" int FUN_1400431d0(char* buffer, size_t size, const char* format, ...);
extern "C" void FUN_14053e500(void* self, void* args);
extern "C" void FUN_141262e90(void* self, const char* text);
extern "C" void* DAT_1458e0ae0;
extern "C" void* DAT_142c17918;

struct Cls_140532a60 {
    uint8_t unk00[0x38];
    uint32_t unk38;
};

struct Arg_140532a60 {
    uint8_t flag;
};

extern "C" void FUN_140532a60(const char* format, const char* text, void* a3, Cls_140532a60* a4)
{
    char buffer[0x100];
    Arg_140532a60 arg;
    buffer[0] = 0;
    FUN_142936d38(buffer + 1, 0, 0xff);
    FUN_1400431d0(buffer, 0x100, format);
    if (a4->unk38 > 0) {
        void* args[3];
        args[0] = &arg;
        args[1] = buffer;
        args[2] = &a3;
        arg.flag = 1;
        FUN_14053e500(a4, args);
    } else {
        reinterpret_cast<int(__cdecl*)(char*, size_t, const char*)>(DAT_142c17918)(buffer, 0x100, text);
    }
    FUN_141262e90(DAT_1458e0ae0, buffer);
}
}   // namespace f4m_140532a60

// @f4 0x140532b50
namespace f4m_140532b50 {
const char* FUN_141b41fe0(void* str);

struct Appender_140532b50
{
    char* first;            // 0x00
    char* buffer;           // 0x08
    const char** separator; // 0x10

    int FUN_140532b50(void* name);
};

int Appender_140532b50::FUN_140532b50(void* name)
{
    if (*first == 0)
        strcat_s(buffer, 0x100, *separator);
    strcat_s(buffer, 0x100, FUN_141b41fe0(name));
    *first = 0;
    return 1;
}
}   // namespace f4m_140532b50

// @f4 0x140532bc0
namespace f4m_140532bc0 {
const char* FUN_141b41fe0(void*);

int FUN_140532bc0(void* object, void* object2)
{
    return _stricmp(FUN_141b41fe0(object), FUN_141b41fe0(object2));
}
}   // namespace f4m_140532bc0

// @f4 0x140532c00
namespace f4m_140532c00 {
struct FixedString
{
    const void* entry;
};

struct ScratchBuffer
{
    char* data;
};

extern FixedString DAT_1458d4170;
extern uint32_t DAT_1458d4178;

void DAT_142b57d10();
int FUN_142936bcc(void (*cleanup)());
void FUN_141b41d40(FixedString* string, const char* text);
void FUN_141b41e70(FixedString* string, const char* text);
void FUN_141b41ed0(FixedString* string, const FixedString* source);
void FUN_141b0ecc0(ScratchBuffer* buffer, size_t bytes, size_t alignment);
void FUN_141b0ed40(ScratchBuffer* buffer);

inline const FixedString* EmptyString()
{
    if (!(DAT_1458d4178 & 1))
    {
        DAT_1458d4178 |= 1;
        FUN_141b41d40(&DAT_1458d4170, "");
        FUN_142936bcc(DAT_142b57d10);
    }
    return &DAT_1458d4170;
}

void FUN_140532c00(const char* text, char delimiter, FixedString* prefix, FixedString* suffix, bool keepUnsplitPrefix)
{
    if (keepUnsplitPrefix)
    {
        FUN_141b41e70(prefix, text);
        FUN_141b41ed0(suffix, EmptyString());
    }
    else
    {
        FUN_141b41ed0(prefix, EmptyString());
        FUN_141b41e70(suffix, text);
    }

    const char* separator = strchr(text, delimiter);
    if (separator)
    {
        const uint32_t bytes = static_cast<uint32_t>(strlen(text)) + 1;
        ScratchBuffer buffer;
        FUN_141b0ecc0(&buffer, bytes, 8);
        char* copy = buffer.data;
        strcpy_s(copy, bytes, text);
        copy[separator - text] = '\0';
        FUN_141b41e70(prefix, copy);
        FUN_141b41e70(suffix, separator + 1);
        FUN_141b0ed40(&buffer);
    }
}
}   // namespace f4m_140532c00

// @f4 0x140532d60
namespace f4m_140532d60 {
// src: PC_PDB_2019 0x140532d60

extern const char DAT_142c9c160[];
extern const char DAT_142c4be78[];
extern const char DAT_142c4bb83[];

class BSFixedString
{
public:
    uint32_t QLength() const;
    const char* QString() const;
    BSFixedString& operator=(const char* apString);

private:
    void* pData;                            // 0x00
};

class FixedLengthMemoryManagementPol
{
};

template <class T, unsigned int Size, class Policy>
class BSStringT : public Policy
{
public:
    BSStringT() : m_pData(0), m_uiLength(0) {}

    int SPrintF(const char* apFormat, ...);
    bool Set(const char* apString, unsigned __int64 auiLength);
    BSStringT& operator+=(const char* apString);

    const T* c_str() const { return m_pData ? m_pData : DAT_142c4bb83; }

private:
    T m_data[Size];                         // 0x000
    T* m_pData;                             // 0x400
    uint32_t m_uiLength;                    // 0x408
};

typedef BSStringT<char, 1024, FixedLengthMemoryManagementPol> FixedLengthString;

void FUN_140532d60(BSFixedString& arsMatchString)
{
    if (arsMatchString.QLength() == 0)
        return;

    const char cFirst = arsMatchString.QString()[0];
    const char* pLast = arsMatchString.QString();
    const char cLast = pLast[arsMatchString.QLength() - 1];

    FixedLengthString str;

    if (cFirst == '*' || cFirst == '?')
        str.Set(arsMatchString.QString(), 0);
    else
        str.SPrintF(DAT_142c9c160, arsMatchString.QString());

    if (cLast != '*' && cLast != '?')
        str += DAT_142c4be78;

    arsMatchString = str.c_str();
}
}   // namespace f4m_140532d60

// @f4 0x140532e60
namespace f4m_140532e60 {
struct ObjectSmartPtr
{
    void* pPtr;
};

struct ObjectTypeInfoSmartPtr
{
    void* pPtr;
};

struct IVirtualMachine
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual bool GetVariableValue(const ObjectSmartPtr& apObj, unsigned int auiVarIndex, void* akVar);
};

struct IVirtualMachineSmartPtr
{
    IVirtualMachine* pPtr;
};

struct TypeInfo
{
    uint64_t uData;
    TypeInfo() : uData(0) {}
    bool IsArray() const
    {
        uint32_t t = (uint32_t)uData;
        return (t >= 11 && t <= 17) || (t >= 18 && (uData & 1) != 0);
    }
};

struct Variable
{
    TypeInfo VarType;
    uint64_t uiValue;
    Variable() : uiValue(0) { *(uint32_t*)&VarType.uData = 0; }
};

extern unsigned char DAT_142c4bb83[];
extern void* DAT_1458e0ae0;

bool FUN_1426f36a0(void*, unsigned int, bool);
void FUN_1426f03e0(const Variable*, char*, uint32_t, bool, bool);
void* FUN_141b41fe0(void*);
void FUN_141262e90(void*, const char*, ...);
void FUN_1426f0960(void*);

bool FUN_140532e60(const ObjectSmartPtr& apObj, const ObjectTypeInfoSmartPtr& apType, unsigned int auiVarIndex, void* asName, const IVirtualMachineSmartPtr& apVM)
{
    int bIsArray = 0;
    bool bSuccess = false;
    Variable kvar;
    char sbuffer[256];

    if (auiVarIndex != -1)
    {
        if (apVM.pPtr->GetVariableValue(apObj, auiVarIndex, &kvar))
        {
            bool bIsConst = FUN_1426f36a0(apType.pPtr, auiVarIndex, true);
            TypeInfo varType = kvar.VarType;
            FUN_1426f03e0(&kvar, sbuffer, 256, true, true);
            if (varType.IsArray())
            {
                bIsArray = 1;
            }
            void* pName = FUN_141b41fe0(asName);
            const char* pEmpty = (const char*)DAT_142c4bb83;
            const char* pConst = bIsConst ? " const" : pEmpty;
            const char* pArray = (uint8_t)bIsArray ? "[]" : pEmpty;
            FUN_141262e90(DAT_1458e0ae0, "\t\t%s%s%s = %s", pName, pArray, pConst, sbuffer);
            bSuccess = true;
        }
    }
    FUN_1426f0960(&kvar);
    return bSuccess;
}
}   // namespace f4m_140532e60

// @f4 0x140532fa0
namespace f4m_140532fa0 {
extern const char DAT_142c9c198[];

struct Object_140532fa0
{
    const char* text;                 
};

struct Holder_140532fa0;

struct Quest_140532fa0
{
    virtual void unk00();
    virtual void unk08();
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
    virtual void unk198();
    virtual void unk1a0();
    virtual void unk1a8();
    virtual void unk1b0();
    virtual void unk1b8();
    virtual void unk1c0();
    virtual void unk1c8();
    virtual const char* unk1d0();
    uint8_t unk08Data[8];             
    uint8_t unk10Data[4];             
    int value;                        
};

struct Holder_140532fa0
{
    uint8_t unk00[0x10];              
    Quest_140532fa0* quest;           
};

struct NextResult_140532fa0;

struct Result_140532fa0
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual NextResult_140532fa0* unk38(int code, Holder_140532fa0* holder);
};

struct NextResult_140532fa0
{
    uint8_t unk00;                    
};

struct Inner_140532fa0
{
    virtual void unk00();
    virtual void unk08();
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
    virtual Result_140532fa0* unk198();
};

struct Context_140532fa0
{
    uint8_t unk00[0x28];              
    Inner_140532fa0* inner;           
    void* unk30;                      
};

struct CallArgs_140532fa0
{
    bool* flag;                       
    Context_140532fa0* context;       
    Holder_140532fa0* holder;         
    Object_140532fa0* name;      
    int* value;                       
};

extern "C" Object_140532fa0* FUN_141b41d40(Object_140532fa0* self, const char* text);
extern "C" void FUN_141b41e60(Object_140532fa0* self);
extern "C" void FUN_141b41fc0(Object_140532fa0* destination, Object_140532fa0* source);
extern "C" void FUN_1405449d0(NextResult_140532fa0* result, Inner_140532fa0** inner, void* unk30, CallArgs_140532fa0* args);

int FUN_140532fa0(Context_140532fa0* context, Holder_140532fa0* holder)
{
    Quest_140532fa0* quest = holder->quest;
    Object_140532fa0 name;
    FUN_141b41d40(&name, DAT_142c9c198);
    int value = 0;

    if (quest != 0)
    {
        Object_140532fa0 temp;
        Object_140532fa0* constructed = FUN_141b41d40(&temp, quest->unk1d0());
        FUN_141b41fc0(&name, constructed);
        FUN_141b41e60(&temp);
        value = quest->value;
    }

    Inner_140532fa0* inner = context->inner;
    bool flag = false;
    CallArgs_140532fa0 args;
    args.flag = &flag;
    args.context = context;
    args.name = &name;
    args.holder = holder;
    args.value = &value;

    Result_140532fa0* result = inner->unk198();
    NextResult_140532fa0* next = result->unk38(0xa1, holder);
    FUN_1405449d0(next, &context->inner, context->unk30, &args);

    FUN_141b41e60(&name);
    return 1;
}
}   // namespace f4m_140532fa0
