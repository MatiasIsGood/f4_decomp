// src/f4staging/f4blk_140520000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include <intrin.h>
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <wchar.h>
#include <math.h>

// @f4 0x1405220c0
namespace f4m_1405220c0 {
// src: PC_PDB_2019 0x1405220c0

struct SCRIPT_PARAMETER {
    const char* pParamName;         // +0
    unsigned int eParamType;        // +8
    bool bOptional;                 // +0xc
};

class TESObjectREFR;
class ScriptLocals;

class Script : public TESForm {
public:
    static bool SetPapyrusQuestVariable(const SCRIPT_PARAMETER* apParameters,
                                        const char* apCompiledParams,
                                        TESObjectREFR* apRefObject,
                                        TESObjectREFR* apContainer,
                                        Script* apScript,
                                        ScriptLocals* apScriptLocals,
                                        float& afReturnValue,
                                        unsigned int& auiOffset) throw();

    static bool ParseParameters(const SCRIPT_PARAMETER* apParameters,
                                const char* apCompiledParams,
                                unsigned int& auiOffset,
                                TESObjectREFR* apRefObject,
                                TESObjectREFR* apContainer,
                                Script* apScript,
                                ScriptLocals* apScriptLocals, ...) throw();
};

class BSFixedString {
public:
    BSFixedString() throw();
    BSFixedString(const char* apText) throw();
    ~BSFixedString() throw();
    BSFixedString& operator=(BSFixedString&& aOther) throw();
    const char* pData;              // +0
};

struct ValueObject {
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void* GetHandleForObject(ENUM_FORM_ID aTypeID, const void* apObject) = 0;
};

struct VirtualMachine {
    virtual ~VirtualMachine();
    virtual void unk08(); virtual void unk10(); virtual void unk18();
    virtual void unk20(); virtual void unk28(); virtual void unk30(); virtual void unk38();
    virtual void unk40(); virtual void unk48(); virtual void unk50(); virtual void unk58();
    virtual void unk60(); virtual void unk68(); virtual void unk70(); virtual void unk78();
    virtual void unk80(); virtual void unk88(); virtual void unk90(); virtual void unk98();
    virtual void unka0(); virtual void unka8(); virtual void unkb0(); virtual void unkb8();
    virtual void unkc0(); virtual void unkc8(); virtual void unkd0(); virtual void unkd8();
    virtual void unke0(); virtual void unke8();
    virtual void ForEachObject(void* apObj, void* apFunctor); // +0xf0 (slot 30)
    virtual void unkf8();
    virtual void unk100(); virtual void unk108(); virtual void unk110(); virtual void unk118();
    virtual void unk120(); virtual void unk128(); virtual void unk130(); virtual void unk138();
    virtual void unk140(); virtual void unk148(); virtual void unk150(); virtual void unk158();
    virtual void unk160(); virtual void unk168(); virtual void unk170(); virtual void unk178();
    virtual void unk180(); virtual void unk188(); virtual void unk190();
    virtual ValueObject& GetValueObject(); // +0x198 (slot 51)

    void IncRef() { _InterlockedIncrement(&refCount); }
    unsigned int DecRef() { return _InterlockedDecrement(&refCount); }
    long refCount;                  // +8
};

template <class T>
struct BSTSmartPointer {
    T* ptr;

    BSTSmartPointer() : ptr(0) {}
    BSTSmartPointer(T* p) : ptr(p) {
        if (ptr)
            ptr->IncRef();
    }
    BSTSmartPointer(const BSTSmartPointer& other) : ptr(other.ptr) {
        if (ptr)
            ptr->IncRef();
    }
    ~BSTSmartPointer() {
        T* p = ptr;
        if (p && p->DecRef() == 0)
            delete p;
    }
    BSTSmartPointer& operator=(const BSTSmartPointer& other) {
        if (ptr != other.ptr) {
            if (ptr) {
                if (ptr->DecRef() == 0)
                    delete ptr;
            }
            ptr = other.ptr;
            if (ptr)
                ptr->IncRef();
        }
        return *this;
    }
    T* operator->() const { return ptr; }
    operator T*() const { return ptr; }
};

struct GameVM {
    void* unk00; void* unk08; void* unk10; void* unk18;
    void* unk20; void* unk28; void* unk30; void* unk38;
    void* unk40; void* unk48; void* unk50; void* unk58;
    void* unk60; void* unk68; void* unk70; void* unk78;
    void* unk80; void* unk88; void* unk90; void* unk98;
    void* unka0; void* unka8;
    BSTSmartPointer<VirtualMachine> spVM; // +0xb0
};

struct SetPapyrusVarFunctor {
    BSTSmartPointer<VirtualMachine> spVM; // +0x00
    BSFixedString varName;                // +0x08
    const char* pValue;                   // +0x10

    SetPapyrusVarFunctor(const BSTSmartPointer<VirtualMachine>& vm, const char* val)
        : spVM(vm), varName(), pValue(val) {}
};

struct FunctorForwarder {
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void DeleteThis(bool abHeap) throw() = 0;
};

struct FunctorHolder {
    void* pad0;                     // +0
    void* pad8;                     // +8
    void* pad10;                    // +0x10
    FunctorForwarder* forwarder;    // +0x18
};

extern "C" GameVM* DAT_1458d3308;
extern "C" void FUN_14053d280(void* apHolder, void* apFunctor) throw();

bool Script::SetPapyrusQuestVariable(const SCRIPT_PARAMETER* apParameters,
                                     const char* apCompiledParams,
                                     TESObjectREFR* apRefObject,
                                     TESObjectREFR* apContainer,
                                     Script* apScript,
                                     ScriptLocals* apScriptLocals,
                                     float& afReturnValue,
                                     unsigned int& auiOffset) throw()
{
    TESForm* pquest = 0;
    char pvarnameA[0x200] = "";
    char pvarvalueA[0x200] = "";

    bool bResult = ParseParameters(apParameters, apCompiledParams, auiOffset,
                                   apRefObject, apContainer, apScript, apScriptLocals,
                                   &pquest, pvarnameA, pvarvalueA);
    if (bResult && pquest && pvarnameA[0] && pvarvalueA[0])
    {
        BSTSmartPointer<VirtualMachine> spVM;
        spVM = DAT_1458d3308->spVM;
        void* pSelected = spVM->GetValueObject().GetHandleForObject(static_cast<ENUM_FORM_ID>(pquest->cFormType), pquest);

        SetPapyrusVarFunctor kfunctor(spVM, pvarvalueA);
        char* pVar = strstr(pvarnameA, "_var");
        if (pVar)
            *pVar = 0;
        kfunctor.varName = BSFixedString(pvarnameA);

        FunctorHolder holder;
        FUN_14053d280(&holder, &kfunctor);
        spVM->ForEachObject(pSelected, &holder);
        if (holder.forwarder)
            holder.forwarder->DeleteThis(holder.forwarder != reinterpret_cast<FunctorForwarder*>(&holder));
    }
    return bResult;
}
}   // namespace f4m_1405220c0

// @f4 0x1405222e0
namespace f4m_1405222e0 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

class TESQuest {
public:
    void FUN_1405dca50();  // shows its aliases on the console
};

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool FUN_1404e37d0(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "ShowQuestAliases" (help "Show quest aliases. [ShowQuestAliases QuestID]"), opcode 0x105; this is the command's execute function, named the way
// the modding community names command handlers (Cmd_<command>_Execute).
// Reads its quest argument and, when one is given, shows its aliases on the console.
bool Cmd_ShowQuestAliases_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                  TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                  ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    TESQuest* quest = NULL;
    if (!FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &quest)) {
        return false;
    }
    if (quest) {
        quest->FUN_1405dca50();
    }
    return true;
}
}   // namespace f4m_1405222e0

// @f4 0x140522350
namespace f4m_140522350 {
struct SCRIPT_PARAMETER;
class TESObjectREFR;
class ScriptLocals;
class BGSStoryEvent;
class PeriodicUpdateTimer;

class ConsoleLog
{
public:
    void PrintLine(const char* format, ...);

};

extern ConsoleLog* DAT_1458e0ae0;
extern const char DAT_142c9c630[];     // "succeeded"
extern const char DAT_142c9c63c[];     // "failed"
extern const char DAT_142c9c648[];     // "SetQuestAliases '%s' %s"

class TESQuest
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0a();
    virtual void Unk0b();
    virtual void Unk0c();
    virtual void Unk0d();
    virtual void Unk0e();
    virtual void Unk0f();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1a();
    virtual void Unk1b();
    virtual void Unk1c();
    virtual void Unk1d();
    virtual void Unk1e();
    virtual void Unk1f();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk2a();
    virtual void Unk2b();
    virtual void Unk2c();
    virtual void Unk2d();
    virtual void Unk2e();
    virtual void Unk2f();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual const char* GetEditorID();

    bool FillAliases(const BGSStoryEvent* event, PeriodicUpdateTimer* timer, bool* out);
};

class Script
{
public:
    static bool ParseParameters(const SCRIPT_PARAMETER* params, const char* compiled, unsigned int& offset,
                                TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                ScriptLocals* locals, ...);

    // src: PC_PDB_2019 0x140522350
    static bool SetQuestAliasesFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
                                        TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
                                        ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset);
};

bool Script::SetQuestAliasesFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
                                     TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
                                     ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset)
{
    TESQuest* pquest = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript,
                         apScriptLocals, &pquest))
        return false;
    if (pquest)
    {
        bool ok = pquest->FillAliases(0, 0, 0);
        ConsoleLog* console = DAT_1458e0ae0;
        console->PrintLine(DAT_142c9c648, pquest->GetEditorID(), ok ? DAT_142c9c630 : DAT_142c9c63c);
    }
    return true;
}
}   // namespace f4m_140522350

// @f4 0x140522420
namespace f4m_140522420 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

class TESQuest {
public:
    void FUN_1405daa60();  // clears its aliases
};

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool FUN_1404e37d0(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "ClearQuestAliases" (help "Clears quest aliases. [ClearQuestAliases QuestID]"), opcode 0x109; this is the command's execute function, named the way
// the modding community names command handlers (Cmd_<command>_Execute).
// Reads its quest argument and, when one is given, clears its aliases.
bool Cmd_ClearQuestAliases_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                   ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    TESQuest* quest = NULL;
    if (!FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &quest)) {
        return false;
    }
    if (quest) {
        quest->FUN_1405daa60();
    }
    return true;
}
}   // namespace f4m_140522420

// @f4 0x140522490
namespace f4m_140522490 {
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
extern __declspec(thread) bool DAT_146a8c830;  // whether this thread echoes condition results to the console

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool FUN_1404e37d0(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

class NiAVObject;

// The reference class's virtual functions up to slot 140 (vtable offset 0x460); the earlier slots are not used here.
class TESObjectREFRVirtuals140 {
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();
    virtual void Unk010();
    virtual void Unk011();
    virtual void Unk012();
    virtual void Unk013();
    virtual void Unk014();
    virtual void Unk015();
    virtual void Unk016();
    virtual void Unk017();
    virtual void Unk018();
    virtual void Unk019();
    virtual void Unk020();
    virtual void Unk021();
    virtual void Unk022();
    virtual void Unk023();
    virtual void Unk024();
    virtual void Unk025();
    virtual void Unk026();
    virtual void Unk027();
    virtual void Unk028();
    virtual void Unk029();
    virtual void Unk030();
    virtual void Unk031();
    virtual void Unk032();
    virtual void Unk033();
    virtual void Unk034();
    virtual void Unk035();
    virtual void Unk036();
    virtual void Unk037();
    virtual void Unk038();
    virtual void Unk039();
    virtual void Unk040();
    virtual void Unk041();
    virtual void Unk042();
    virtual void Unk043();
    virtual void Unk044();
    virtual void Unk045();
    virtual void Unk046();
    virtual void Unk047();
    virtual void Unk048();
    virtual void Unk049();
    virtual void Unk050();
    virtual void Unk051();
    virtual void Unk052();
    virtual void Unk053();
    virtual void Unk054();
    virtual void Unk055();
    virtual void Unk056();
    virtual void Unk057();
    virtual void Unk058();
    virtual void Unk059();
    virtual void Unk060();
    virtual void Unk061();
    virtual void Unk062();
    virtual void Unk063();
    virtual void Unk064();
    virtual void Unk065();
    virtual void Unk066();
    virtual void Unk067();
    virtual void Unk068();
    virtual void Unk069();
    virtual void Unk070();
    virtual void Unk071();
    virtual void Unk072();
    virtual void Unk073();
    virtual void Unk074();
    virtual void Unk075();
    virtual void Unk076();
    virtual void Unk077();
    virtual void Unk078();
    virtual void Unk079();
    virtual void Unk080();
    virtual void Unk081();
    virtual void Unk082();
    virtual void Unk083();
    virtual void Unk084();
    virtual void Unk085();
    virtual void Unk086();
    virtual void Unk087();
    virtual void Unk088();
    virtual void Unk089();
    virtual void Unk090();
    virtual void Unk091();
    virtual void Unk092();
    virtual void Unk093();
    virtual void Unk094();
    virtual void Unk095();
    virtual void Unk096();
    virtual void Unk097();
    virtual void Unk098();
    virtual void Unk099();
    virtual void Unk100();
    virtual void Unk101();
    virtual void Unk102();
    virtual void Unk103();
    virtual void Unk104();
    virtual void Unk105();
    virtual void Unk106();
    virtual void Unk107();
    virtual void Unk108();
    virtual void Unk109();
    virtual void Unk110();
    virtual void Unk111();
    virtual void Unk112();
    virtual void Unk113();
    virtual void Unk114();
    virtual void Unk115();
    virtual void Unk116();
    virtual void Unk117();
    virtual void Unk118();
    virtual void Unk119();
    virtual void Unk120();
    virtual void Unk121();
    virtual void Unk122();
    virtual void Unk123();
    virtual void Unk124();
    virtual void Unk125();
    virtual void Unk126();
    virtual void Unk127();
    virtual void Unk128();
    virtual void Unk129();
    virtual void Unk130();
    virtual void Unk131();
    virtual void Unk132();
    virtual void Unk133();
    virtual void Unk134();
    virtual void Unk135();
    virtual void Unk136();
    virtual void Unk137();
    virtual void Unk138();
    virtual void Unk139();
    virtual NiAVObject* Get3D();  // 140
};

// The reference class's virtual functions up to slot 41 (vtable offset 0x148); the earlier slots are not used here.
class TESObjectREFRVirtuals41 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Unk40();
    virtual void Update3D(bool unk);  // 41
};

// A scene graph object's virtual functions up to slot 4 (vtable offset 0x20); the earlier slots are not used here.
class NiObjectVirtuals4 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void* AsNode();  // 4
};

// An animation sequence (only its state is used: nonzero while it plays).
struct NiControllerSequenceState {
    uint8_t pad00[0x68];  // 00
    int32_t state;        // 68
};

// The controller manager's sequence list (+0x50) and its count (+0x5A).
struct NiControllerManagerSequences {
    uint8_t pad00[0x50];                     // 00
    NiControllerSequenceState** sequences;   // 50
    uint16_t pad58;                          // 58
    uint16_t count;                          // 5A
};

// An animation sequence's virtual functions up to slot 40 (vtable offset 0x140); the earlier slots are not used here.
class NiControllerSequenceVirtuals40 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Deactivate(float easeOut, bool transition);  // 40
};

extern void* DAT_1458d4e60;            // the "explosion" sequence name string
extern const char* DAT_1436e04c0[];    // the animation group names, indexed by group

NiControllerManagerSequences* FUN_141c0f840(void* node);                            // the node's controller manager
NiControllerSequenceState* FUN_14013ec10(NiControllerManagerSequences* manager, void* name);  // a sequence by name
const char* FUN_141b41fe0(void* string);                                           // a string's text
// Activates a sequence.
void FUN_141c15670(NiControllerSequenceState* sequence, uint32_t unk1, bool unk2, float weight, float easeIn,
                   void* unk3, bool unk4);

// src: STRING "PlayExplosion" in the console command table (its execute slot points here); named the way the modding
// community names command handlers (Cmd_<command>_Execute).
// Plays the explosion sequence of the calling reference's 3D: every other sequence whose name is not the first
// animation group's is deactivated, the explosion sequence is activated from the start, and the reference's 3D is
// updated.
bool Cmd_PlayExplosion_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                               TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                               ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    if (refObject) {
        NiAVObject* root = reinterpret_cast<TESObjectREFRVirtuals140*>(refObject)->Get3D();
        if (root) {
            void* node = reinterpret_cast<NiObjectVirtuals4*>(root)->AsNode();
            if (node && *reinterpret_cast<void**>(static_cast<char*>(node) + 0x18)) {
                NiControllerManagerSequences* manager = FUN_141c0f840(node);
                if (manager) {
                    NiControllerSequenceState* explosion = FUN_14013ec10(manager, &DAT_1458d4e60);
                    if (explosion) {
                        for (uint32_t i = 0; i < manager->count; ++i) {
                            NiControllerSequenceState* sequence = manager->sequences[i];
                            if (_stricmp(FUN_141b41fe0(reinterpret_cast<char*>(sequence) + 0x10), DAT_1436e04c0[0])) {
                                reinterpret_cast<NiControllerSequenceVirtuals40*>(sequence)->Deactivate(0.0f, false);
                            }
                        }
                        FUN_141c15670(explosion, 0, false, 1.0f, 0.0f, NULL, false);
                        *reinterpret_cast<uint32_t*>(reinterpret_cast<char*>(explosion) + 0x6C) = 0xFF7FFFFF;  // -FLT_MAX
                        *reinterpret_cast<uint16_t*>(reinterpret_cast<char*>(manager) + 0x10) |= 8;
                    }
                }
            }
        }
        reinterpret_cast<TESObjectREFRVirtuals41*>(refObject)->Update3D(true);
    }
    return true;
}
}   // namespace f4m_140522490

// @f4 0x140522600
namespace f4m_140522600 {
// Always true (a trivial override).
bool FUN_140522600()
{
    return true;
}
}   // namespace f4m_140522600

// @f4 0x140522610
namespace f4m_140522610 {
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
extern __declspec(thread) bool DAT_146a8c830;  // whether this thread echoes condition results to the console

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool FUN_1404e37d0(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

class PlayerCharacter;
class PlayerCamera;

extern PlayerCharacter* DAT_145aa4388;  // the player
extern PlayerCamera* DAT_1458ceb28;   // the player camera

// A scene object's virtual functions up to slot 45 (vtable offset 0x168); its flags word is at +0x108 (bit 0: culled).
class NiAVObjectVirtuals45 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Unk40();
    virtual void Unk41();
    virtual void Unk42();
    virtual void Unk43();
    virtual void Unk44();
    virtual void SetAppCulled(bool culled);  // 45
};

// The player's virtual functions up to slot 142 (vtable offset 0x470); the earlier slots are not used here.
class PlayerCharacterVirtuals142 {
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();
    virtual void Unk010();
    virtual void Unk011();
    virtual void Unk012();
    virtual void Unk013();
    virtual void Unk014();
    virtual void Unk015();
    virtual void Unk016();
    virtual void Unk017();
    virtual void Unk018();
    virtual void Unk019();
    virtual void Unk020();
    virtual void Unk021();
    virtual void Unk022();
    virtual void Unk023();
    virtual void Unk024();
    virtual void Unk025();
    virtual void Unk026();
    virtual void Unk027();
    virtual void Unk028();
    virtual void Unk029();
    virtual void Unk030();
    virtual void Unk031();
    virtual void Unk032();
    virtual void Unk033();
    virtual void Unk034();
    virtual void Unk035();
    virtual void Unk036();
    virtual void Unk037();
    virtual void Unk038();
    virtual void Unk039();
    virtual void Unk040();
    virtual void Unk041();
    virtual void Unk042();
    virtual void Unk043();
    virtual void Unk044();
    virtual void Unk045();
    virtual void Unk046();
    virtual void Unk047();
    virtual void Unk048();
    virtual void Unk049();
    virtual void Unk050();
    virtual void Unk051();
    virtual void Unk052();
    virtual void Unk053();
    virtual void Unk054();
    virtual void Unk055();
    virtual void Unk056();
    virtual void Unk057();
    virtual void Unk058();
    virtual void Unk059();
    virtual void Unk060();
    virtual void Unk061();
    virtual void Unk062();
    virtual void Unk063();
    virtual void Unk064();
    virtual void Unk065();
    virtual void Unk066();
    virtual void Unk067();
    virtual void Unk068();
    virtual void Unk069();
    virtual void Unk070();
    virtual void Unk071();
    virtual void Unk072();
    virtual void Unk073();
    virtual void Unk074();
    virtual void Unk075();
    virtual void Unk076();
    virtual void Unk077();
    virtual void Unk078();
    virtual void Unk079();
    virtual void Unk080();
    virtual void Unk081();
    virtual void Unk082();
    virtual void Unk083();
    virtual void Unk084();
    virtual void Unk085();
    virtual void Unk086();
    virtual void Unk087();
    virtual void Unk088();
    virtual void Unk089();
    virtual void Unk090();
    virtual void Unk091();
    virtual void Unk092();
    virtual void Unk093();
    virtual void Unk094();
    virtual void Unk095();
    virtual void Unk096();
    virtual void Unk097();
    virtual void Unk098();
    virtual void Unk099();
    virtual void Unk100();
    virtual void Unk101();
    virtual void Unk102();
    virtual void Unk103();
    virtual void Unk104();
    virtual void Unk105();
    virtual void Unk106();
    virtual void Unk107();
    virtual void Unk108();
    virtual void Unk109();
    virtual void Unk110();
    virtual void Unk111();
    virtual void Unk112();
    virtual void Unk113();
    virtual void Unk114();
    virtual void Unk115();
    virtual void Unk116();
    virtual void Unk117();
    virtual void Unk118();
    virtual void Unk119();
    virtual void Unk120();
    virtual void Unk121();
    virtual void Unk122();
    virtual void Unk123();
    virtual void Unk124();
    virtual void Unk125();
    virtual void Unk126();
    virtual void Unk127();
    virtual void Unk128();
    virtual void Unk129();
    virtual void Unk130();
    virtual void Unk131();
    virtual void Unk132();
    virtual void Unk133();
    virtual void Unk134();
    virtual void Unk135();
    virtual void Unk136();
    virtual void Unk137();
    virtual void Unk138();
    virtual NiAVObjectVirtuals45* Get3D(bool firstPerson);  // 139
    virtual void Unk140();
    virtual void Unk141();
    virtual bool IsInFirstPerson();                          // 142
};

void FUN_14124a230(PlayerCamera* camera);  // returns the camera to normal first person
void FUN_14124a520(PlayerCamera* camera);  // shows the first person model in the third person camera

// Whether a scene object is culled (bit 0 of its flags at +0x108).
inline bool IsCulled(const NiAVObjectVirtuals45* object)
{
    return (*reinterpret_cast<const uint8_t*>(reinterpret_cast<const char*>(object) + 0x108) & 1) != 0;
}

// The player as its virtuals class.
inline PlayerCharacterVirtuals142* Player()
{
    return reinterpret_cast<PlayerCharacterVirtuals142*>(DAT_145aa4388);
}

// src: STRING "Show1stPerson" in the console command table (its execute slot points here); named the way the modding
// community names command handlers (Cmd_<command>_Execute).
// Cycles how the player is shown: in the third person camera it shows the first person model; in first person it
// goes from normal first person to showing both models to normal third person.
bool Cmd_Show1stPerson_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                               TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                               ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    if (Player()->IsInFirstPerson()) {
        if (IsCulled(Player()->Get3D(false))) {
            FUN_14124a230(DAT_1458ceb28);
            if (DAT_146a8c830) {
                DAT_1458e0ae0->FUN_141262e90("Normal 1st person mode.");
            }
            return true;
        }
        if (!IsCulled(Player()->Get3D(true))) {
            Player()->Get3D(true)->SetAppCulled(true);
            if (DAT_146a8c830) {
                DAT_1458e0ae0->FUN_141262e90("Normal 3rd person mode.");
            }
        } else {
            Player()->Get3D(true)->SetAppCulled(false);
            if (DAT_146a8c830) {
                DAT_1458e0ae0->FUN_141262e90("Showing 1st and 3rd person models.");
            }
        }
        return true;
    }
    FUN_14124a520(DAT_1458ceb28);
    if (DAT_146a8c830) {
        DAT_1458e0ae0->FUN_141262e90("Showing 1st person model in 3rd person camera.");
    }
    return true;
}
}   // namespace f4m_140522610

// @f4 0x140522ad0
namespace f4m_140522ad0 {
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

// The platform save-data service; it knows whether a profile and storage device are selected.
class SaveDataService {
public:
    bool FUN_1412bc200(void* unk1, void* unk2);  // whether saving is possible right now
};

// src: public modding-community class name. Writes and reads save games.
class BGSSaveLoadManager {
public:
    void FUN_140cf1130();                                                                // prepares a save
    void FUN_140ced1d0(const char* fileName, int32_t unk, uint32_t flags, bool unk2);  // queues the save
};

extern SaveDataService* DAT_1459da208;       // the save-data service
extern BGSSaveLoadManager* DAT_145a735c8;    // the save/load manager

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool FUN_1404e37d0(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "SaveGame" (short name "save", help "SaveGame <filename>"), opcode 0x174; this is the command's execute
// function, named the way the modding community names command handlers (Cmd_<command>_Execute).
// Saves the game under the given name; the four optional integers become bits 0-3 of the save flags.
bool Cmd_SaveGame_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* refObject,
                          TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals, float& result,
                          uint32_t& offset)
{
    char fileName[512];
    uint32_t bit0 = 0;
    uint32_t bit1 = 0;
    uint32_t bit2 = 0;
    uint32_t bit3 = 0;
    if (!FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, fileName, &bit0,
                       &bit1, &bit2, &bit3)) {
        return false;
    }
    if (DAT_1459da208->FUN_1412bc200(NULL, NULL)) {
        DAT_145a735c8->FUN_140cf1130();
        DAT_145a735c8->FUN_140ced1d0(fileName, -1, ((bit3 * 2 | bit2) * 2 | bit1) * 2 | bit0, true);
        return true;
    }
    DAT_1458e0ae0->FUN_141262e90("Save profile / device not selected.  Sign in / select device and try again.");
    return true;
}
}   // namespace f4m_140522ad0

// @f4 0x140522be0
namespace f4m_140522be0 {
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

// The platform save-data service; it knows whether a profile and storage device are selected.
class SaveDataService {
public:
    bool FUN_1412bc200(void* unk1, void* unk2);  // whether saving is possible right now
};

// src: public modding-community class name. Writes and reads save games.
class BGSSaveLoadManager {
public:
    void FUN_140cf1130();                                                                // prepares a save
    void FUN_140ced1d0(const char* fileName, int32_t unk, uint32_t flags, bool unk2);  // queues the save
    void FUN_140ced6d0(const char* fileName, int32_t unk, uint32_t flags, bool unk2,
                       bool unk3);  // queues the load
};

extern SaveDataService* DAT_1459da208;       // the save-data service
extern BGSSaveLoadManager* DAT_145a735c8;    // the save/load manager
extern bool DAT_145aa425c;                   // set while a console-requested load is pending

void FUN_140d3c220();  // prepares the game for loading

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool FUN_1404e37d0(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "LoadGame" (short name "load", help "LoadGame <filename>"), opcode 0x175; this is the command's execute
// function, named the way the modding community names command handlers (Cmd_<command>_Execute).
// Loads the named save; the four optional integers become bits 0-3 of the load flags.
bool Cmd_LoadGame_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* refObject,
                          TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals, float& result,
                          uint32_t& offset)
{
    char fileName[512];
    uint32_t bit0 = 0;
    uint32_t bit1 = 0;
    uint32_t bit2 = 0;
    uint32_t bit3 = 0;
    if (!FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, fileName, &bit0,
                       &bit1, &bit2, &bit3)) {
        return false;
    }
    if (DAT_1459da208->FUN_1412bc200(NULL, NULL)) {
        FUN_140d3c220();
        DAT_145aa425c = true;
        DAT_145a735c8->FUN_140ced6d0(fileName, -1, ((bit3 * 2 | bit2) * 2 | bit1) * 2 | bit0, true, false);
        return true;
    }
    DAT_1458e0ae0->FUN_141262e90("Save profile / device not selected.  Sign in / select device and try again.");
    return true;
}
}   // namespace f4m_140522be0

// @f4 0x140522cf0
namespace f4m_140522cf0 {
extern void* DAT_1458e0ae0; // the console
extern uint8_t* DAT_145a735c8;

void FUN_141262e90(void* console, const char* text);
void FUN_140cf18c0(void* manager);

// Receives the listing.
struct Listing_140522cf0
{
    void* unk00;
    void* unk08;
};

void FUN_14053faf0(void* players, Listing_140522cf0* listing);

// Console command: prints all player ids and names.
bool FUN_140522cf0()
{
    FUN_141262e90(DAT_1458e0ae0, "All Player IDs / Names:");
    FUN_140cf18c0(DAT_145a735c8);
    Listing_140522cf0 listing;
    FUN_14053faf0(DAT_145a735c8 + 0x78, &listing);
    return true;
}
}   // namespace f4m_140522cf0

// @f4 0x140522d40
namespace f4m_140522d40 {
class BGSSaveLoadManager;
class BSFixedString;
class ConsoleLog;
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
class TESObjectREFR;
bool FUN_140522d40(uint8_t *a1,char *a2,uint8_t *a3, uint8_t *a4,uint8_t *a5,uint8_t *a6,float *a7, uint32_t *a8);
class BGSSaveLoadManager {
public:
    void GetDisplayPlayerName(unsigned __int64, BSFixedString &) const;
    void ChangeDisplayPlayerID(unsigned __int64);
};
class BSFixedString {
public:
    char const * QString() const;
};
class ConsoleLog {
public:
    void PrintLine(char const *, ...);
};
class Script {
public:
    static bool ParseParameters(SCRIPT_PARAMETER const *, char const *, unsigned int &, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *, ...);
};

extern uint8_t * DAT_1458e0ae0;
extern uint8_t * DAT_145a735c8;

uint8_t FUN_141b41ca0(uint8_t *);
void FUN_141b41e60(uint8_t *);

bool FUN_140522d40(uint8_t *a1,char *a2,uint8_t *a3, uint8_t *a4,uint8_t *a5,uint8_t *a6,float *a7, uint32_t *a8)
{
    bool v1;
    uint32_t v2;
    char *v3;
    uint64_t home_8;
    char *s218 [2];
    char s208 [512];

    s208[0] = '\0';
    if (a1 != (uint8_t *)0x0) {
        v1 = Script::ParseParameters((SCRIPT_PARAMETER const *)(a1), (char const *)(a2), *(unsigned int *)(a8), (TESObjectREFR *)(a3), (TESObjectREFR *)(a4), (Script *)(a5), (ScriptLocals *)(a6), s208);
        if (!v1) {
            return false;
        }
    }
    s218[0] = (char *)0x0;
    v2 = (uint32_t)(_strtoui64(s208,s218,0x10));
    ((BGSSaveLoadManager *)(DAT_145a735c8))->ChangeDisplayPlayerID(v2 & 0xffffffff);
    if ((int)v2 != 0) {
        FUN_141b41ca0((uint8_t *)(&home_8));
        ((BGSSaveLoadManager *)(DAT_145a735c8))->GetDisplayPlayerName(v2 & 0xffffffff, *(BSFixedString *)((uint8_t *)(&home_8)));
        v3 = ((char *)(((BSFixedString *)((uint8_t *)(&home_8)))->QString()));
        ((ConsoleLog *)(DAT_1458e0ae0))->PrintLine((char const *)("SaveGame list filtered for player ID %08X ('%s')"), v2 & 0xffffffff, v3);
        FUN_141b41e60((uint8_t *)(&home_8));
    }
    else {
        ((ConsoleLog *)(DAT_1458e0ae0))->PrintLine((char const *)("SaveGame list displaying ALL."));
    }
    return true;
}
}   // namespace f4m_140522d40

// @f4 0x140522e70
namespace f4m_140522e70 {
// Always true (a trivial override).
bool FUN_140522e70()
{
    return true;
}
}   // namespace f4m_140522e70

// @f4 0x140522e80
namespace f4m_140522e80 {
// Always true (a trivial override).
bool FUN_140522e80()
{
    return true;
}
}   // namespace f4m_140522e80

// @f4 0x140522e90
namespace f4m_140522e90 {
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

// src: reasoned name (public modding-community class name). The water system; only its enabled flag is
// needed here.
class TESWaterSystem {
public:
    bool FUN_1407e01e0();                              // turns the water system on
    bool FUN_1407e0260(bool unk1, bool unk2);  // turns the water system off
    void FUN_1407df680(bool displayed, bool unk1, bool unk2);  // shows or culls the water nodes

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
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    bool enabled;  // A8
};

extern TESWaterSystem* DAT_1458d0ab0;  // the water system

// src: reasoned name (public name of the game's world manager singleton).
class TES {
public:
    void FUN_1400f9930(int32_t node, bool displayed, void* unk);  // shows or culls one kind of cell child node
    void FUN_140540040(bool* displayed, void* unk);               // applies the actor node switch
};

extern TES* DAT_145aa4288;      // the world manager
extern uint32_t DAT_1459d6be0;  // one bit per cell child node kind: set while that kind is displayed

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool FUN_1404e37d0(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "ToggleCellNode" (short name "TCN", help "Toggle 3D for a Cell child node: 0-Actor, 1-Marker, 2-Land,
// 3-Water, 4-Static, 5-Active"), opcode 0x15a; this is the command's execute function, named the way the modding
// community names command handlers (Cmd_<command>_Execute).
// Shows or culls one kind of cell child node (0-6) and reports the new state.
bool Cmd_ToggleCellNode_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* refObject,
                                TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals, float& result,
                                uint32_t& offset)
{
    int32_t node = -1;
    if (!FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &node)) {
        return false;
    }
    if (node == -1) {
        return true;
    }
    const char* name;
    switch (node) {
    case 0:
        name = "Actor";
        break;
    case 1:
        name = "Marker";
        break;
    case 2:
        name = "Land";
        break;
    case 3:
        name = "Static";
        break;
    case 4:
        name = "Dynamic";
        break;
    case 5:
        name = "MultiBound";
        break;
    case 6:
        name = "Water";
        break;
    default:
        DAT_1458e0ae0->FUN_141262e90("Invalid node index. (0-6).");
        return true;
    }
    bool displayed = (DAT_1459d6be0 & (1u << node)) != 0;
    DAT_145aa4288->FUN_1400f9930(node, displayed, NULL);
    if (node != 0) {
        if (node == 6) {
            DAT_1458d0ab0->FUN_1407df680(displayed, false, false);
        }
    } else {
        bool actorsDisplayed = displayed;
        DAT_145aa4288->FUN_140540040(&actorsDisplayed, NULL);
    }
    DAT_1458e0ae0->FUN_141262e90("Cell %s nodes now %s.", name, displayed ? "DISPLAYED" : "CULLED");
    return true;
}
}   // namespace f4m_140522e90
