// src/f4staging/f4blk_140520000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include "TESForm.h"
#include "TESObjectREFR.h"
#include "NiPoint3.h"
#include <stdio.h>

// @f4 0x140527020
namespace f4m_140527020 {
// Always true (a trivial override).
bool FUN_140527020()
{
    return true;
}
}   // namespace f4m_140527020

// @f4 0x140527030
namespace f4m_140527030 {
class TESBoundObject { public: virtual ~TESBoundObject(); };
class TESObjectTREE:public TESBoundObject {};
struct ReferenceView {
void* field0;
void* field8;
void* field10;
void* field18;
void* field20;
void* field28;
void* field30;
void* field38;
void* field40;
void* field48;
void* field50;
void* field58;
void* field60;
void* field68;
void* field70;
void* field78;
void* field80;
void* field88;
void* field90;
void* field98;
void* fielda0;
void* fielda8;
void* fieldb0;
void* fieldb8;
void* fieldc0;
void* fieldc8;
void* fieldd0;
void* fieldd8;
TESBoundObject* base;};
extern void* DAT_1458d0890;
extern void FUN_1406961c0(void*,TESObjectTREE*,float,unsigned);
extern bool FUN_1404e37d0(void*,void*,unsigned*,ReferenceView*,void*,void*,void*,...);
// src: F03 command reference; target RTTI TESObjectTREE and TESBoundObject.
bool FUN_140527030(void* params,void* data,ReferenceView* object,void* containing,void* script,void* events,double* result,unsigned* offset){float value=0;if(!FUN_1404e37d0(params,data,offset,object,containing,script,events,&value))return false;if(object){TESObjectTREE* tree=dynamic_cast<TESObjectTREE*>(object->base);if(tree)FUN_1406961c0(DAT_1458d0890,tree,value,0);}return true;}
}   // namespace f4m_140527030

// @f4 0x1405270e0
namespace f4m_1405270e0 {
class TESBoundObject { public: virtual ~TESBoundObject(); };
class TESObjectTREE:public TESBoundObject {};
struct ReferenceView {
void* field0;
void* field8;
void* field10;
void* field18;
void* field20;
void* field28;
void* field30;
void* field38;
void* field40;
void* field48;
void* field50;
void* field58;
void* field60;
void* field68;
void* field70;
void* field78;
void* field80;
void* field88;
void* field90;
void* field98;
void* fielda0;
void* fielda8;
void* fieldb0;
void* fieldb8;
void* fieldc0;
void* fieldc8;
void* fieldd0;
void* fieldd8;
TESBoundObject* base;};
extern void* DAT_1458d0890;
extern void FUN_1406961c0(void*,TESObjectTREE*,float,unsigned);
extern bool FUN_1404e37d0(void*,void*,unsigned*,ReferenceView*,void*,void*,void*,...);
// src: F03 command reference; target RTTI TESObjectTREE and TESBoundObject.
bool FUN_1405270e0(void* params,void* data,ReferenceView* object,void* containing,void* script,void* events,double* result,unsigned* offset){float value=0;if(!FUN_1404e37d0(params,data,offset,object,containing,script,events,&value))return false;if(object){TESObjectTREE* tree=dynamic_cast<TESObjectTREE*>(object->base);if(tree)FUN_1406961c0(DAT_1458d0890,tree,value,1);}return true;}
}   // namespace f4m_1405270e0

// @f4 0x140527190
namespace f4m_140527190 {
// src: RTTI (type descriptors ??_R0?AVTESBoundObject@@@8 and ??_R0?AVTESObjectTREE@@@8)
class TESBoundObject
{
public:
    virtual ~TESBoundObject();
};

class TESObjectTREE : public TESBoundObject
{
};

struct Slots_140527190
{
    char pad[0x1e4];
    uint32_t start;     // 0x1e4
    uint32_t count;     // 0x1e8
    char pad2[0x218 - 0x1ec];
    uint32_t limit;     // 0x218
};

class Owner_140527190
{
public:
    virtual ~Owner_140527190();
    virtual void v001();
    virtual void v002();
    virtual void v003();
    virtual void v004();
    virtual void v005();
    virtual void v006();
    virtual void v007();
    virtual void v008();
    virtual void v009();
    virtual void v010();
    virtual void v011();
    virtual void v012();
    virtual void v013();
    virtual void v014();
    virtual void v015();
    virtual void v016();
    virtual void v017();
    virtual void v018();
    virtual void v019();
    virtual void v020();
    virtual void v021();
    virtual void v022();
    virtual void v023();
    virtual void v024();
    virtual void v025();
    virtual void v026();
    virtual void v027();
    virtual void v028();
    virtual void v029();
    virtual void v030();
    virtual void v031();
    virtual void v032();
    virtual void v033();
    virtual void v034();
    virtual void v035();
    virtual void v036();
    virtual void v037();
    virtual void v038();
    virtual void v039();
    virtual void v040();
    virtual void v041();
    virtual void v042();
    virtual void v043();
    virtual void v044();
    virtual void v045();
    virtual void v046();
    virtual void v047();
    virtual void v048();
    virtual void v049();
    virtual void v050();
    virtual void v051();
    virtual void v052();
    virtual void v053();
    virtual void v054();
    virtual void v055();
    virtual void v056();
    virtual void v057();
    virtual void v058();
    virtual void v059();
    virtual void v060();
    virtual void v061();
    virtual void v062();
    virtual void v063();
    virtual void v064();
    virtual void v065();
    virtual void v066();
    virtual void v067();
    virtual void v068();
    virtual void v069();
    virtual void v070();
    virtual void v071();
    virtual void v072();
    virtual void v073();
    virtual void v074();
    virtual void v075();
    virtual void v076();
    virtual void v077();
    virtual void v078();
    virtual void v079();
    virtual void v080();
    virtual void v081();
    virtual void v082();
    virtual void v083();
    virtual void v084();
    virtual void v085();
    virtual void v086();
    virtual void v087();
    virtual void v088();
    virtual void v089();
    virtual void v090();
    virtual void v091();
    virtual void v092();
    virtual void v093();
    virtual void v094();
    virtual void v095();
    virtual void v096();
    virtual void v097();
    virtual void v098();
    virtual void v099();
    virtual void v100();
    virtual void v101();
    virtual void v102();
    virtual void v103();
    virtual void v104();
    virtual void v105();
    virtual void v106();
    virtual void v107();
    virtual void v108();
    virtual void v109();
    virtual void v110();
    virtual void v111();
    virtual void v112();
    virtual void v113();
    virtual void v114();
    virtual void v115();
    virtual void v116();
    virtual void v117();
    virtual void v118();
    virtual void v119();
    virtual void v120();
    virtual void v121();
    virtual void v122();
    virtual void v123();
    virtual void v124();
    virtual void v125();
    virtual void v126();
    virtual void v127();
    virtual void v128();
    virtual void v129();
    virtual void v130();
    virtual void v131();
    virtual void v132();
    virtual void v133();
    virtual void v134();
    virtual void v135();
    virtual void v136();
    virtual void v137();
    virtual void v138();
    virtual void v139();
    virtual Slots_140527190* GetSlots();
    char pad[0xe0 - 8];
    TESBoundObject* bound;  // 0xe0
};

bool FUN_1404e37d0(void* a, void* b, void* c, void* d, void* e, void* f, void* g, uint32_t* x, uint32_t* y);

bool FUN_140527190(void* a, void* b, Owner_140527190* owner, void* d, void* e, void* f, void* g, void* h)
{
    uint32_t second = 0;
    uint32_t first = 0;
    if (!FUN_1404e37d0(a, b, h, owner, d, e, f, &second, &first))
        return false;
    if (owner)
    {
        TESObjectTREE* tree = dynamic_cast<TESObjectTREE*>(owner->bound);
        Slots_140527190* slots = owner->GetSlots();
        if (tree && slots)
        {
            if (second < slots->limit && first + second <= slots->limit)
            {
                slots->start = second;
                slots->count = first;
            }
            else
            {
                slots->start = 0;
                slots->count = slots->limit;
            }
        }
    }
    return true;
}
}   // namespace f4m_140527190

// @f4 0x140527290
namespace f4m_140527290 {
struct ScriptParameters;
struct Script;
struct ScriptLocals;
struct TreeManager;

class TESBoundObject
{
public:
    virtual ~TESBoundObject();
};

class TESObjectTREE : public TESBoundObject
{
public:
    uint8_t modelData[0xf8];
    float minimumValue;
    float maximumValue;
};

struct TreeInstance
{
    uint8_t instanceData[0x1c4];
    float minimumValue;
    float maximumValue;
};

struct ObjectReference;
struct ReferenceDispatch
{
    void (*referenceMethods[140])();
    TreeInstance* (*getTreeInstance)(ObjectReference* reference);
};

struct ObjectReference
{
    const ReferenceDispatch* dispatch;
    uint8_t referenceData[0xd8];
    TESBoundObject* baseObject;
};

extern TreeManager* DAT_1458d0890;
bool FUN_1404e37d0(const ScriptParameters* parameters, const uint8_t* bytecode, uint32_t* offset,
    ObjectReference* subject, ObjectReference* container, Script* script, ScriptLocals* locals, ...);
void FUN_1406961c0(TreeManager* manager, TESObjectTREE* tree, float value, uint32_t setting);

bool FUN_140527290(const ScriptParameters* parameters, const uint8_t* bytecode,
    ObjectReference* subject, ObjectReference* container, Script* script,
    ScriptLocals* locals, float*, uint32_t* offset)
{
    float value = 0.0f;
    const bool parsed = FUN_1404e37d0(parameters, bytecode, offset, subject, container, script, locals, &value);
    if (!parsed)
        return parsed;

    if (subject)
    {
        TESObjectTREE* tree = dynamic_cast<TESObjectTREE*>(subject->baseObject);
        TreeInstance* instance = subject->dispatch->getTreeInstance(subject);
        if (tree)
        {
            FUN_1406961c0(DAT_1458d0890, tree, value, 2);
            memcpy(&instance->minimumValue, &tree->minimumValue, sizeof(float));
            memcpy(&instance->maximumValue, &tree->maximumValue, sizeof(float));
        }
    }
    return true;
}
}   // namespace f4m_140527290

// @f4 0x140527370
namespace f4m_140527370 {
struct Object3
{
    uint8_t pad0[0x1c4];
    float m1c4;
};

struct Object2
{
    uint8_t pad0[0x100];
    float m100;
};

struct Object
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
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void vf88();
    virtual void vf89();
    virtual void vf90();
    virtual void vf91();
    virtual void vf92();
    virtual void vf93();
    virtual void vf94();
    virtual void vf95();
    virtual void vf96();
    virtual void vf97();
    virtual void vf98();
    virtual void vf99();
    virtual void vf100();
    virtual void vf101();
    virtual void vf102();
    virtual void vf103();
    virtual void vf104();
    virtual void vf105();
    virtual void vf106();
    virtual void vf107();
    virtual void vf108();
    virtual void vf109();
    virtual void vf110();
    virtual void vf111();
    virtual void vf112();
    virtual void vf113();
    virtual void vf114();
    virtual void vf115();
    virtual void vf116();
    virtual void vf117();
    virtual void vf118();
    virtual void vf119();
    virtual void vf120();
    virtual void vf121();
    virtual void vf122();
    virtual void vf123();
    virtual void vf124();
    virtual void vf125();
    virtual void vf126();
    virtual void vf127();
    virtual void vf128();
    virtual void vf129();
    virtual void vf130();
    virtual void vf131();
    virtual void vf132();
    virtual void vf133();
    virtual void vf134();
    virtual void vf135();
    virtual void vf136();
    virtual void vf137();
    virtual void vf138();
    virtual void vf139();
    virtual Object3* vf140();
    uint8_t pad8[0xd8];
    void* me0;
};

extern char DAT_1436cecb8[];
extern char DAT_1436e5420[];
bool FUN_1404e37d0(const void*, const char*, uint32_t&, Object*, Object*, void*, void*, ...);
extern "C" void* __RTDynamicCast(void*, long, void*, void*, int);

bool FUN_140527370(const void* apParameters, const char* apCompiledParams, Object* apRefObject, Object* apContainer, void* apScript, void* apScriptLocals, float& afReturnValue, uint32_t& auiOffset)
{
    float fvalue = 0.0f;
    if (!FUN_1404e37d0(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &fvalue))
    {
        return false;
    }
    if (apRefObject != nullptr)
    {
        Object2* result2 = (Object2*)__RTDynamicCast(apRefObject->me0, 0, DAT_1436cecb8, DAT_1436e5420, 0);
        Object3* result3 = apRefObject->vf140();
        if (result2 != nullptr && result3 != nullptr)
        {
            result2->m100 = fvalue;
            result3->m1c4 = fvalue;
        }
    }
    return true;
}
}   // namespace f4m_140527370

// @f4 0x140527440
namespace f4m_140527440 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
class NiAVObject;

class TESBoundObject : public TESForm {};

class TESObjectTREE : public TESBoundObject {};

class TESObjectREFR {
public:
    virtual ~TESObjectREFR();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0A();
    virtual void Unk_0B();
    virtual void Unk_0C();
    virtual void Unk_0D();
    virtual void Unk_0E();
    virtual void Unk_0F();
    virtual void Unk_10();
    virtual void Unk_11();
    virtual void Unk_12();
    virtual void Unk_13();
    virtual void Unk_14();
    virtual void Unk_15();
    virtual void Unk_16();
    virtual void Unk_17();
    virtual void Unk_18();
    virtual void Unk_19();
    virtual void Unk_1A();
    virtual void Unk_1B();
    virtual void Unk_1C();
    virtual void Unk_1D();
    virtual void Unk_1E();
    virtual void Unk_1F();
    virtual void Unk_20();
    virtual void Unk_21();
    virtual void Unk_22();
    virtual void Unk_23();
    virtual void Unk_24();
    virtual void Unk_25();
    virtual void Unk_26();
    virtual void Unk_27();
    virtual void Unk_28();
    virtual void Unk_29();
    virtual void Unk_2A();
    virtual void Unk_2B();
    virtual void Unk_2C();
    virtual void Unk_2D();
    virtual void Unk_2E();
    virtual void Unk_2F();
    virtual void Unk_30();
    virtual void Unk_31();
    virtual void Unk_32();
    virtual void Unk_33();
    virtual void Unk_34();
    virtual void Unk_35();
    virtual void Unk_36();
    virtual void Unk_37();
    virtual void Unk_38();
    virtual void Unk_39();
    virtual void Unk_3A();
    virtual void Unk_3B();
    virtual void Unk_3C();
    virtual void Unk_3D();
    virtual void Unk_3E();
    virtual void Unk_3F();
    virtual void Unk_40();
    virtual void Unk_41();
    virtual void Unk_42();
    virtual void Unk_43();
    virtual void Unk_44();
    virtual void Unk_45();
    virtual void Unk_46();
    virtual void Unk_47();
    virtual void Unk_48();
    virtual void Unk_49();
    virtual void Unk_4A();
    virtual void Unk_4B();
    virtual void Unk_4C();
    virtual void Unk_4D();
    virtual void Unk_4E();
    virtual void Unk_4F();
    virtual void Unk_50();
    virtual void Unk_51();
    virtual void Unk_52();
    virtual void Unk_53();
    virtual void Unk_54();
    virtual void Unk_55();
    virtual void Unk_56();
    virtual void Unk_57();
    virtual void Unk_58();
    virtual void Unk_59();
    virtual void Unk_5A();
    virtual void Unk_5B();
    virtual void Unk_5C();
    virtual void Unk_5D();
    virtual void Unk_5E();
    virtual void Unk_5F();
    virtual void Unk_60();
    virtual void Unk_61();
    virtual void Unk_62();
    virtual void Unk_63();
    virtual void Unk_64();
    virtual void Unk_65();
    virtual void Unk_66();
    virtual void Unk_67();
    virtual void Unk_68();
    virtual void Unk_69();
    virtual void Unk_6A();
    virtual void Unk_6B();
    virtual void Unk_6C();
    virtual void Unk_6D();
    virtual void Unk_6E();
    virtual void Unk_6F();
    virtual void Unk_70();
    virtual void Unk_71();
    virtual void Unk_72();
    virtual void Unk_73();
    virtual void Unk_74();
    virtual void Unk_75();
    virtual void Unk_76();
    virtual void Unk_77();
    virtual void Unk_78();
    virtual void Unk_79();
    virtual void Unk_7A();
    virtual void Unk_7B();
    virtual void Unk_7C();
    virtual void Unk_7D();
    virtual void Unk_7E();
    virtual void Unk_7F();
    virtual void Unk_80();
    virtual void Unk_81();
    virtual void Unk_82();
    virtual void Unk_83();
    virtual void Unk_84();
    virtual void Unk_85();
    virtual void Unk_86();
    virtual void Unk_87();
    virtual void Unk_88();
    virtual void Unk_89();
    virtual void Unk_8A();
    virtual void Unk_8B();
    virtual NiAVObject* Unk_8C();

    TESBoundObject* GetBaseObject() const { return *reinterpret_cast<TESBoundObject* const*>(reinterpret_cast<const uint8_t*>(this) + 0xe0); }
};

bool FUN_1404e37d0(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t* opcodeOffsetPtr, TESObjectREFR* thisObj,
                   TESObjectREFR* containingObj, Script* script, ScriptLocals* locals, ...);

// Sets the leaf frequency of the reference's tree form and of its loaded 3D.
bool Cmd_SetTreeLeafFrequency_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
                                      TESObjectREFR* containingObj, Script* script, ScriptLocals* locals, float& result,
                                      uint32_t& opcodeOffsetPtr)  // src: STRING "SetTreeLeafFrequency"
{
    float frequency = 0.0f;
    if (!FUN_1404e37d0(paramInfo, scriptData, &opcodeOffsetPtr, thisObj, containingObj, script, locals, &frequency))
        return false;
    if (thisObj) {
        TESObjectTREE* tree = dynamic_cast<TESObjectTREE*>(thisObj->GetBaseObject());
        NiAVObject* node = thisObj->Unk_8C();
        if (tree && node) {
            *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(tree) + 0x104) = frequency;
            *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(node) + 0x1c8) = frequency;
        }
    }
    return true;
}
}   // namespace f4m_140527440

// @f4 0x140527510
namespace f4m_140527510 {
struct ScriptParameter;
struct ObjectReference;
struct Script;
struct ScriptEventList;

struct TreeTuningRange
{
    float minimum;
    float maximum;
};

struct TreeManager
{
    TreeTuningRange& TuningRange()
    {
        return *reinterpret_cast<TreeTuningRange*>(
            reinterpret_cast<unsigned char*>(this) + 0x70);
    }
};

extern TreeManager* DAT_1458d0890;

bool FUN_1404e37d0(const ScriptParameter* parameters, const uint8_t* bytecode,
    uint32_t* opcodeOffset, ObjectReference* subject, ObjectReference* owner,
    Script* script, ScriptEventList* events, ...);

bool FUN_140527510(const ScriptParameter* parameters, const uint8_t* bytecode,
    ObjectReference* subject, ObjectReference* owner, Script* script,
    ScriptEventList* events, double*, uint32_t* opcodeOffset)
{
    float maximum;
    float minimum;
    minimum = 0.0f;
    maximum = 0.0f;

    const bool parsed = FUN_1404e37d0(parameters, bytecode, opcodeOffset, subject,
        owner, script, events, &minimum, &maximum);
    if (!parsed)
        return parsed;

    TreeTuningRange range = {minimum, maximum};
    DAT_1458d0890->TuningRange() = range;
    return true;
}
}   // namespace f4m_140527510

// @f4 0x1405275b0
namespace f4m_1405275b0 {
struct ScriptParameter;
struct ObjectReference;
struct Script;
struct ScriptEventList;
struct TreeManager;

extern TreeManager* DAT_1458d0890;

bool FUN_1404e37d0(const ScriptParameter* parameters, const uint8_t* bytecode,
    uint32_t* opcodeOffset, ObjectReference* subject, ObjectReference* owner,
    Script* script, ScriptEventList* events, ...);
void FUN_140696160(TreeManager* manager, float value);

bool FUN_1405275b0(const ScriptParameter* parameters, const uint8_t* bytecode,
    ObjectReference* subject, ObjectReference* owner, Script* script,
    ScriptEventList* events, double* result, uint32_t* opcodeOffset)
{
    float value = 0.0f;
    const bool parsed = FUN_1404e37d0(parameters, bytecode, opcodeOffset, subject,
        owner, script, events, &value);
    if (!parsed)
        return parsed;

    FUN_140696160(DAT_1458d0890, value);
    return true;
}
}   // namespace f4m_1405275b0

// @f4 0x140527620
namespace f4m_140527620 {
extern char DAT_142c5bef8[];

bool FUN_1404e37d0(void* context, void* source, void* data, void* tag,
                   void* arg5, void* arg6, void* arg7, char* output);
void FUN_141b7da70(char* destination, const char* suffix, uint32_t flags);

bool FUN_140527620(void* context, void* source, void* data, void* tag,
                   void* arg5, void* arg6, void* unused, void* data8)
{
    char path[0x200] = {0};

    bool succeeded = FUN_1404e37d0(context, source, data8, data, tag, arg5, arg6, path);
    if (succeeded == true) {
        size_t length = strlen(path);
        if (length != 0 && length < 260) {
            if (path[length - 1] != '\\') {
                path[length] = '\\';
                path[length + 1] = '\0';
            }
            FUN_141b7da70(path, DAT_142c5bef8, 0);
        }
    }
    return succeeded;
}
}   // namespace f4m_140527620

// @f4 0x1405278d0
namespace f4m_1405278d0 {
// Always false (a trivial override).
bool FUN_1405278d0()
{
    return false;
}
}   // namespace f4m_1405278d0

// @f4 0x1405278e0
namespace f4m_1405278e0 {
// Always true (a trivial override).
bool FUN_1405278e0()
{
    return true;
}
}   // namespace f4m_1405278e0

// @f4 0x1405278f0
namespace f4m_1405278f0 {
// Always true (a trivial override).
bool FUN_1405278f0()
{
    return true;
}
}   // namespace f4m_1405278f0

// @f4 0x140527900
namespace f4m_140527900 {
// Always true (a trivial override).
bool FUN_140527900()
{
    return true;
}
}   // namespace f4m_140527900

// @f4 0x140527910
namespace f4m_140527910 {
// Always true (a trivial override).
bool FUN_140527910()
{
    return true;
}
}   // namespace f4m_140527910

// @f4 0x140527920
namespace f4m_140527920 {
// Always true (a trivial override).
bool FUN_140527920()
{
    return true;
}
}   // namespace f4m_140527920

// @f4 0x140527930
namespace f4m_140527930 {
// Always true (a trivial override).
bool FUN_140527930()
{
    return true;
}
}   // namespace f4m_140527930

// @f4 0x140527940
namespace f4m_140527940 {
// Always true (a trivial override).
bool FUN_140527940()
{
    return true;
}
}   // namespace f4m_140527940

// @f4 0x140527950
namespace f4m_140527950 {
// Always true (a trivial override).
bool FUN_140527950()
{
    return true;
}
}   // namespace f4m_140527950

// @f4 0x140527960
namespace f4m_140527960 {
// Always true (a trivial override).
bool FUN_140527960()
{
    return true;
}
}   // namespace f4m_140527960

// @f4 0x140527970
namespace f4m_140527970 {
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

// Reads the file streamer's cache counters: hits, misses, pinned hits and pinned misses.
void FUN_141b485a0(uint64_t* hits, uint64_t* misses, uint64_t* pinnedHits, uint64_t* pinnedMisses);

// src: STRING "FileStreamerStats" (short name "fsstats", help "File streamer stats"), opcode 0x22c; this is the
// command's execute function, named the way the modding community names command handlers (Cmd_<command>_Execute).
// Prints the file streamer's cache hit and miss counts.
bool Cmd_FileStreamerStats_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                   ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    uint64_t hits = 0;
    uint64_t misses = 0;
    uint64_t pinnedHits = 0;
    uint64_t pinnedMisses = 0;
    FUN_141b485a0(&hits, &misses, &pinnedHits, &pinnedMisses);
    DAT_1458e0ae0->FUN_141262e90("Hit/Miss: %I64u/ %I64u", hits, misses);
    DAT_1458e0ae0->FUN_141262e90("Pin Hit/Miss: %I64u/ %I64u", pinnedHits, pinnedMisses);
    return true;
}
}   // namespace f4m_140527970

// @f4 0x1405279f0
namespace f4m_1405279f0 {
extern void* DAT_1458e0ae0;
extern const char DAT_142c9f3f8[];
void FUN_141262e90(void*, const char*);

bool FUN_1405279f0()
{
    FUN_141262e90(DAT_1458e0ae0, DAT_142c9f3f8);
    return true;
}
}   // namespace f4m_1405279f0

// @f4 0x140527a20
namespace f4m_140527a20 {
extern void* DAT_1458e0ae0;
extern const char DAT_142c9f3f8[];
void FUN_141262e90(void*, const char*);

bool FUN_140527a20()
{
    FUN_141262e90(DAT_1458e0ae0, DAT_142c9f3f8);
    return true;
}
}   // namespace f4m_140527a20

// @f4 0x140527a50
namespace f4m_140527a50 {
// Always true (a trivial override).
bool FUN_140527a50()
{
    return true;
}
}   // namespace f4m_140527a50

// @f4 0x140527a60
namespace f4m_140527a60 {
// Always true (a trivial override).
bool FUN_140527a60()
{
    return true;
}
}   // namespace f4m_140527a60

// @f4 0x140527a70
namespace f4m_140527a70 {
// Always true (a trivial override).
bool FUN_140527a70()
{
    return true;
}
}   // namespace f4m_140527a70

// @f4 0x140527a80
namespace f4m_140527a80 {
// Always true (a trivial override).
bool FUN_140527a80()
{
    return true;
}
}   // namespace f4m_140527a80

// @f4 0x140527a90
namespace f4m_140527a90 {
// Always true (a trivial override).
bool FUN_140527a90()
{
    return true;
}
}   // namespace f4m_140527a90

// @f4 0x140527aa0
namespace f4m_140527aa0 {
// Always true (a trivial override).
bool FUN_140527aa0()
{
    return true;
}
}   // namespace f4m_140527aa0

// @f4 0x140527ab0
namespace f4m_140527ab0 {
// Always true (a trivial override).
bool FUN_140527ab0()
{
    return true;
}
}   // namespace f4m_140527ab0

// @f4 0x140527ac0
namespace f4m_140527ac0 {
struct SCRIPT_PARAMETER;
class TESObjectREFR;
class ScriptLocals;
class TESQuest : public TESForm {};

extern __declspec(thread) bool DAT_146a8c830;   // the calling thread's "console output enabled" flag

class ConsoleLog
{
public:
    void PrintLine(const char* apFormat, ...);
};
extern ConsoleLog* DAT_1458e0ae0;   // ConsoleLog::pinstanceS

class Console
{
public:
    static void SetScopeQuest(TESQuest* apQuest);
};

class Script : public TESForm
{
public:
    static bool ParseParameters(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, unsigned int& auiOffset, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, ...);
    static bool SetConsoleScopeQuestConsoleFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset);
};

// Console command: makes the given quest (or none) the console's scope quest and reports it.
// src: PC_PDB_2019 0x140527ac0
bool Script::SetConsoleScopeQuestConsoleFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset)
{
    bool bResult = false;
    TESQuest* pquest = 0;
    if (ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pquest))
    {
        Console::SetScopeQuest(pquest);
        bResult = true;
        if (DAT_146a8c830)
        {
            if (pquest)
            {
                ConsoleLog* pLog = DAT_1458e0ae0;
                uint32_t uiFormID = pquest->iFormID;
                pLog->PrintLine("Console Scope Quest >> %s (%08X)", pquest->GetFormEditorID(), uiFormID);
            }
            else
            {
                DAT_1458e0ae0->PrintLine("Console Scope Quest >> EMPTY");
            }
        }
    }
    return bResult;
}
}   // namespace f4m_140527ac0

// @f4 0x140527bb0
namespace f4m_140527bb0 {
struct SCRIPT_PARAMETER;
class ScriptLocals;
class Actor;

class BSPathingLocation
{
public:
    BSPathingLocation();
    ~BSPathingLocation() throw();
    char pad00[0x38];
};

// The closest approach of a point to an actor's current path.
struct DistanceFromPointToPathInfo
{
    NiPoint3 kClosestPoint;
    float fDistance;
    float fPathLength;
    float fDistanceFromStart;
    float fDistanceToGoal;
};

class Actor : public TESObjectREFR
{
public:
    bool ComputeDistanceFromPathAndGoal(const BSPathingLocation& arLocation, DistanceFromPointToPathInfo& arInfo) const throw();
};

class Pathing
{
public:
    BSPathingLocation MakePathingLocation(const TESObjectREFR* apRef) throw();
};

class ConsoleLog
{
public:
    void PrintLine(const char* apFormat, ...);
};

extern const NiPoint3 DAT_1438487e0;   // NiPoint3::ZERO
extern Pathing* DAT_1458cd038;         // Pathing::pinstanceS
extern ConsoleLog* DAT_1458e0ae0;      // ConsoleLog::pinstanceS
extern const char DAT_142c9f460[];     // "... %s (%08X) ... %s (%08X)" header line
extern const char DAT_142c9f4e8[];     // distance from start line
extern const char DAT_142c9f520[];     // distance to goal line
extern const char DAT_142c9f560[];     // "no path" line
extern const char DAT_142c9f5a8[];     // "not an actor" line
extern const char DAT_142c9f498[];     // DAT_142c9f498
extern const char DAT_142c9f4c0[];     // DAT_142c9f4c0
extern const char DAT_142c9f5e8[];     // DAT_142c9f5e8

class Script : public TESForm
{
public:
    static bool ParseParameters(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, unsigned int& auiOffset, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, ...);
    static bool GetDistanceFromActorsPath(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset);
};

// Console command: prints how far the reference is from the target actor's current path, and where on the path.
// src: PC_PDB_2019 0x140527bb0
bool Script::GetDistanceFromActorsPath(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset)
{
    TESObjectREFR* ptargetRef = 0;
    bool bResult = false;
    if (ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &ptargetRef))
    {
        TESObjectREFR* pTarget = ptargetRef;
        Actor* pActor = 0;
        if (pTarget)
            pActor = pTarget->cFormType == 0x41 ? static_cast<Actor*>(pTarget) : 0;
        if (!pActor)
        {
            DAT_1458e0ae0->PrintLine(DAT_142c9f5a8);
        }
        else
        {
            DistanceFromPointToPathInfo info;
            info.kClosestPoint.x = DAT_1438487e0.x;
            info.kClosestPoint.y = DAT_1438487e0.y;
            info.kClosestPoint.z = DAT_1438487e0.z;
            info.fDistance = 3.4028234663852886e+38f;
            info.fPathLength = 3.4028234663852886e+38f;
            info.fDistanceFromStart = 3.4028234663852886e+38f;
            info.fDistanceToGoal = 3.4028234663852886e+38f;
            bool bFound = static_cast<Actor*>(pTarget)->ComputeDistanceFromPathAndGoal(DAT_1458cd038->MakePathingLocation(apRefObject), info);
            if (bFound)
            {
                ConsoleLog* pLog = DAT_1458e0ae0;
                unsigned int uiRefID = apRefObject->iFormID;
                unsigned int uiActorID = pTarget->iFormID;
                const char* pActorName = pTarget->GetFormEditorID();
                pLog->PrintLine(DAT_142c9f460, apRefObject->GetFormEditorID(), uiRefID, pActorName, uiActorID);
                DAT_1458e0ae0->PrintLine(DAT_142c9f498, (double)info.fDistance);
                DAT_1458e0ae0->PrintLine(DAT_142c9f4c0, (double)info.kClosestPoint.x, (double)info.kClosestPoint.y, (double)info.kClosestPoint.z);
                DAT_1458e0ae0->PrintLine(DAT_142c9f4e8, (double)info.fDistanceFromStart);
                DAT_1458e0ae0->PrintLine(DAT_142c9f520, (double)info.fDistanceToGoal);
                bResult = true;
            }
            else
            {
                ConsoleLog* pLog = DAT_1458e0ae0;
                pLog->PrintLine(DAT_142c9f560, pTarget->GetFormEditorID());
            }
        }
    }
    else
    {
        DAT_1458e0ae0->PrintLine(DAT_142c9f5e8);
    }
    return bResult;
}
}   // namespace f4m_140527bb0

// @f4 0x140527e60
namespace f4m_140527e60 {
// Always true (a trivial override).
bool FUN_140527e60()
{
    return true;
}
}   // namespace f4m_140527e60

// @f4 0x140527e70
namespace f4m_140527e70 {
// Always true (a trivial override).
bool FUN_140527e70()
{
    return true;
}
}   // namespace f4m_140527e70

// @f4 0x140527e80
namespace f4m_140527e80 {
// Always true (a trivial override).
bool FUN_140527e80()
{
    return true;
}
}   // namespace f4m_140527e80

// @f4 0x140527e90
namespace f4m_140527e90 {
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

class MemoryManager;
class ProcessLists;

void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed
extern ProcessLists* DAT_1458cee98;  // the process lists, which play effect shaders and art on references

// A terrain effect as used here: slot 0 is its scalar deleting destructor, slot 58 (vtable offset 0x1D0) sets it up
// from a model name at a target.
class BSTerrainEffectVirtuals58 {
public:
    virtual void DeleteThis(uint32_t flags);  // 0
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
    virtual void Unk45();
    virtual void Unk46();
    virtual void Unk47();
    virtual void Unk48();
    virtual void Unk49();
    virtual void Unk50();
    virtual void Unk51();
    virtual void Unk52();
    virtual void Unk53();
    virtual void Unk54();
    virtual void Unk55();
    virtual void Unk56();
    virtual void Unk57();
    virtual bool Initialize(const char* modelName, void* target, void* unk);  // 58
};

void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // allocates from the heap
BSTerrainEffectVirtuals58* FUN_14073acb0(void* memory);                                    // constructs a terrain effect
void* FUN_140411410(TESObjectREFR* ref, void* out);                                        // the reference's target data
void FUN_140f0d920(ProcessLists* processLists, BSTerrainEffectVirtuals58* effect);         // starts a temporary effect

// src: STRING "PlayTerrainEffect" in the console command table (its execute slot points here); named the way the
// modding community names command handlers (Cmd_<command>_Execute).
// Creates a terrain effect from the given model at the calling reference and starts it; returns whether the argument
// parsed.
bool Cmd_PlayTerrainEffect_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                   ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    char modelName[512];
    const bool parsed = FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals,
                                      modelName);
    if (parsed) {
        if (refObject) {
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            void* memory = FUN_141b0efd0(&DAT_1438cc980, 0xB8, 0, false);
            BSTerrainEffectVirtuals58* effect = memory ? FUN_14073acb0(memory) : NULL;
            void* target;
            if (effect->Initialize(modelName, FUN_140411410(refObject, &target), NULL)) {
                FUN_140f0d920(DAT_1458cee98, effect);
            } else {
                effect->DeleteThis(1);
                DAT_1458e0ae0->FUN_141262e90("Failed to initialize terrain effect (Incorrect model name? Use <model>.nif)");
            }
        } else {
            DAT_1458e0ae0->FUN_141262e90("No reference selected to play terrain effect at.");
        }
    }
    return parsed;
}
}   // namespace f4m_140527e90

// @f4 0x140527fe0
namespace f4m_140527fe0 {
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

class TESForm;

TESForm* FUN_140152c90(uint32_t formID);        // looks a form up by its id
TESForm* FUN_140152eb0(const char* editorID);   // looks a form up by its editor id
void FUN_140153e00(TESForm* form, bool known);  // sets the form's known flag

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool FUN_1404e37d0(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "SetFormKnown" (help "Sets the known flag on a form"), opcode 0x253; this is the command's execute
// function, named the way the modding community names command handlers (Cmd_<command>_Execute).
// Marks the form, given by numeric id or editor id, as known or not known and reports it.
bool Cmd_SetFormKnown_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* refObject,
                              TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals, float& result,
                              uint32_t& offset)
{
    char name[512] = "";
    int32_t known = 0;
    if (FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, name, &known)) {
        uint32_t formID = 0;
        sscanf_s(name, "%u", &formID);
        TESForm* form = formID ? FUN_140152c90(formID) : FUN_140152eb0(name);
        if (form) {
            FUN_140153e00(form, known != 0);
            DAT_1458e0ae0->FUN_141262e90("Form %s set to %s", name, !known ? "not known" : "known");
        } else {
            DAT_1458e0ae0->FUN_141262e90("Form %s not found", name);
        }
    }
    return true;
}
}   // namespace f4m_140527fe0
