// src/f4staging/f4blk_140500000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "NiPoint3.h"
#include "Actor.h"

// @f4 0x140508090
namespace f4m_140508090 {
// Always true (a trivial override).
bool FUN_140508090()
{
    return true;
}
}   // namespace f4m_140508090

// @f4 0x1405080a0
namespace f4m_1405080a0 {
class ScriptLocals;
struct SCRIPT_PARAMETER;

// src: PC_PDB_2019 (TBO_InstanceData: reference counted, the count after the virtual table)
class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData() throw();

    unsigned int uiRefCount;     // 0x08
};

inline void DeletePointer(TBO_InstanceData* apData) { delete apData; }

// src: PC_PDB_2019 (BSTSmartPointer with the intrusive reference count)
template <class T>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pObject(0) {}
    ~BSTSmartPointer()
    {
        T* pOld = pObject;
        if (pOld && !_InterlockedDecrement(reinterpret_cast<long*>(&pOld->uiRefCount)))
            DeletePointer(pOld);
    }
    T* operator->() const { return pObject; }

    T* pObject;
};

// src: PC_PDB_2019 (TESForm: its form type at 0x1a)
class TESForm
{
public:
    char cFormData[0x1a];
    unsigned char cFormType;   // 0x1a
};

enum
{
    FORM_TYPE_WEAP = 0x2b,
    FORM_TYPE_AMMO = 0x2c,
    FORM_TYPE_ACHR = 0x41,
};

// src: PC_PDB_2019 (BGSObjectInstance: an object and its instance data)
class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData) throw();

    TESForm* pObject;                                    // 0x00
    BSTSmartPointer<TBO_InstanceData> spInstanceData;    // 0x08
};

class TESObjectWEAP;
class TESAmmo;

// src: PC_PDB_2019 (BGSObjectInstanceT<T>)
template <class T>
class BGSObjectInstanceT : public BGSObjectInstance
{
public:
    BGSObjectInstanceT(T* apObject, TBO_InstanceData* apInstanceData) : BGSObjectInstance(reinterpret_cast<TESForm*>(apObject), apInstanceData) {}
};

// src: PC_PDB_2019 (BGSEquipIndex)
class BGSEquipIndex
{
public:
    unsigned int uiIndex;
};

// src: PC_PDB_2019 (TESObjectREFR: its form type at 0x1a)
class TESObjectREFR : public TESForm
{
};

// src: PC_PDB_2019 (Actor::GetWeaponEquipIndex)
class Actor : public TESObjectREFR
{
public:
    BGSEquipIndex GetWeaponEquipIndex(const BGSObjectInstanceT<TESObjectWEAP>& arWeapon) const throw();
};

// src: PC_PDB_2019 (TaskQueueInterface::QueueWeaponFire)
class TaskQueueInterface
{
public:
    void QueueWeaponFire(TESObjectWEAP* apWeapon, TESObjectREFR* apShooter, BGSEquipIndex aEquipIndex, TESAmmo* apAmmo) throw();
};

// src: PC_PDB_2019 (Script)
class Script
{
public:
    static bool ParseParameters(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, unsigned int& auiOffset,
                                TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
                                ScriptLocals* apScriptLocals, ...) throw();
    static bool FireWeaponFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject,
                                   TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals,
                                   float& afReturnValue, unsigned int& auiOffset);
};

extern TaskQueueInterface* DAT_145ac64f0;   // the task queue
extern BGSEquipIndex DAT_1458e2998;         // the default equip index

// The FireWeapon script command: the reference fires the weapon (with the ammo, if given).
// src: PC_PDB_2019 0x1405080a0
bool Script::FireWeaponFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject,
                                TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals,
                                float& afReturnValue, unsigned int& auiOffset)
{
    TESForm* pWeapon = 0;
    TESForm* pAmmo = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pWeapon, &pAmmo))
        return false;
    if (apRefObject && pWeapon && pWeapon->cFormType == FORM_TYPE_WEAP && (!pAmmo || pAmmo->cFormType == FORM_TYPE_AMMO))
    {
        TESObjectWEAP* pWeaponForm = reinterpret_cast<TESObjectWEAP*>(pWeapon);
        TESAmmo* pAmmoForm = reinterpret_cast<TESAmmo*>(pAmmo);
        Actor* pActor = apRefObject->cFormType == FORM_TYPE_ACHR ? static_cast<Actor*>(apRefObject) : 0;
        DAT_145ac64f0->QueueWeaponFire(pWeaponForm, apRefObject,
                                       pActor ? pActor->GetWeaponEquipIndex(BGSObjectInstanceT<TESObjectWEAP>(pWeaponForm, 0)) : DAT_1458e2998,
                                       pAmmoForm);
    }
    return true;
}
}   // namespace f4m_1405080a0

// @f4 0x140508220
namespace f4m_140508220 {
// A link record reached through an actor's 0xe0 pointer.
struct LinkTarget {
    uint64_t unk000; // 0x0
    uint64_t unk008; // 0x8
    uint64_t unk010; // 0x10
    uint64_t unk018; // 0x18
    uint64_t unk020; // 0x20
    uint64_t unk028; // 0x28
    uint64_t unk030; // 0x30
    uint64_t unk038; // 0x38
    uint64_t unk040; // 0x40
    uint64_t unk048; // 0x48
    uint64_t unk050; // 0x50
    uint64_t unk058; // 0x58
    uint64_t unk060; // 0x60
    uint64_t unk068; // 0x68
    uint64_t unk070; // 0x70
    uint64_t unk078; // 0x78
    uint64_t unk080; // 0x80
    uint64_t unk088; // 0x88
    uint64_t unk090; // 0x90
    uint64_t unk098; // 0x98
    uint64_t unk0A0; // 0xA0
    uint64_t unk0A8; // 0xA8
    uint64_t unk0B0; // 0xB0
    uint64_t unk0B8; // 0xB8
    uint64_t unk0C0; // 0xC0
    uint64_t unk0C8; // 0xC8
    uint64_t unk0D0; // 0xD0
    uint64_t unk0D8; // 0xD8
    uint64_t unk0E0; // 0xE0
    uint64_t unk0E8; // 0xE8
    uint64_t unk0F0; // 0xF0
    uint64_t unk0F8; // 0xF8
    uint64_t unk100; // 0x100
    uint64_t unk108; // 0x108
    uint64_t unk110; // 0x110
    uint64_t unk118; // 0x118
    uint64_t unk120; // 0x120
    uint64_t unk128; // 0x128
    uint64_t unk130; // 0x130
    uint64_t unk138; // 0x138
    uint64_t unk140; // 0x140
    uint64_t unk148; // 0x148
    uint64_t unk150; // 0x150
    uint64_t unk158; // 0x158
    uint64_t unk160; // 0x160
    uint64_t unk168; // 0x168
    uint64_t unk170; // 0x170
    uint64_t unk178; // 0x178
    uint64_t unk180; // 0x180
    uint64_t unk188; // 0x188
    uint64_t unk190; // 0x190
    uint64_t unk198; // 0x198
    uint64_t unk1A0; // 0x1A0
    uint64_t unk1A8; // 0x1A8
    uint64_t unk1B0; // 0x1B0
    void* location;
};

// The object whose 0x1a byte and 0xe0 link the script inspects.
struct ActorRecord {
    uint64_t unk000; // 0x0
    uint64_t unk008; // 0x8
    uint64_t unk010; // 0x10
    uint16_t unk018; // 0x18
    uint8_t  marker;  // 0x1a, 'A' marks the expected actor kind
    uint8_t  unk01B; // 0x1b
    uint32_t unk01C; // 0x1c
    uint64_t unk020; // 0x20
    uint64_t unk028; // 0x28
    uint64_t unk030; // 0x30
    uint64_t unk038; // 0x38
    uint64_t unk040; // 0x40
    uint64_t unk048; // 0x48
    uint64_t unk050; // 0x50
    uint64_t unk058; // 0x58
    uint64_t unk060; // 0x60
    uint64_t unk068; // 0x68
    uint64_t unk070; // 0x70
    uint64_t unk078; // 0x78
    uint64_t unk080; // 0x80
    uint64_t unk088; // 0x88
    uint64_t unk090; // 0x90
    uint64_t unk098; // 0x98
    uint64_t unk0A0; // 0xA0
    uint64_t unk0A8; // 0xA8
    uint64_t unk0B0; // 0xB0
    uint64_t unk0B8; // 0xB8
    uint64_t unk0C0; // 0xC0
    uint64_t unk0C8; // 0xC8
    uint64_t unk0D0; // 0xD0
    uint64_t unk0D8; // 0xD8
    LinkTarget* link; // 0xe0
};

bool FUN_1404e37d0(void* context, void* script, void* extra, ActorRecord* actor,
                   void* arg4, void* arg5, void* arg6, ActorRecord** result);
void FUN_140db6ba0(ActorRecord* actor, void* target, bool clear, bool notify);
void FUN_140d8a1f0(ActorRecord* actor, bool a, bool b, bool c, int d);

// FUN_140508220: relocate an actor to another link target when a script asks for it.
bool FUN_140508220(void* context, void* script, ActorRecord* actor, void* arg4,
                   void* arg5, void* arg6, int arg7, void* arg8)
{
    ActorRecord* target = nullptr;
    if (!FUN_1404e37d0(context, script, arg8, actor, arg4, arg5, arg6, &target))
        return false;
    if (!target || !actor)
        return true;
    ActorRecord* checked = (actor->marker == 0x41) ? actor : nullptr;
    if (!checked)
        return true;
    void* oldTarget = target->link->location;
    if (oldTarget == actor->link->location)
        return true;
    FUN_140db6ba0(target, oldTarget, false, true);
    target = actor;
    FUN_140d8a1f0(actor, false, false, true, 0);
    return true;
}
}   // namespace f4m_140508220

// @f4 0x1405082f0
namespace f4m_1405082f0 {
struct CallFrame1405082f0 { uintptr_t storage[14]; };
void FUN_14072a7d0(CallFrame1405082f0* control, const void* input);
uintptr_t FUN_1404d0a90(CallFrame1405082f0* control, uint32_t flags, uint32_t mode, void* extra);

uintptr_t FUN_1405082f0(void*, void*, const void* input, void*, void*, void*, void* extra)
{
    CallFrame1405082f0 control;
    FUN_14072a7d0(&control, input);
    return FUN_1404d0a90(&control, 0, 0, extra);
}
}   // namespace f4m_1405082f0

// @f4 0x140508330
namespace f4m_140508330 {
struct RequestBlock
{
    void*    source;
    uint64_t state08;
    uint64_t state10;
    uint64_t state18;
    uint64_t state20;
    uint64_t state28;
    uint64_t state30;
    uint64_t state38;
    uint64_t state40;
    uint64_t state48;
    uint64_t state50;
    uint64_t state58;
    uint32_t state60;
    bool     state64;

    RequestBlock* FUN_14072a7d0(void* source);
    bool FUN_1404d0b40(void* found, void* extra, void* context);
};

bool FUN_1404e37d0(void* owner, void* key, void* filter, void* source, void* arg4, void* arg5, void* arg6, void** found);

bool FUN_140508330(void* owner, void* key, void* source, void* arg4, void* arg5, void* arg6, void* context, void* filter)
{
    void* found = 0;
    if (!FUN_1404e37d0(owner, key, filter, source, arg4, arg5, arg6, &found))
        return false;
    RequestBlock request;
    request.FUN_14072a7d0(source);
    return request.FUN_1404d0b40(found, 0, context);
}
}   // namespace f4m_140508330

// @f4 0x1405083d0
namespace f4m_1405083d0 {
// The parser this wrapper forwards to.
extern "C" bool FUN_1404e37d0(void* table, void* text, uint32_t* cursor,
                              void* arg4, void* arg5, void* arg6, void* arg7,
                              void** outObject, int* outFlag);

namespace {

struct TargetObject {
    char pad[0x32];
    uint8_t flags;
};

struct TargetVTable {
    char pad[0x68];
    void (*method)(void*, int);
};

} // namespace

bool FUN_1405083d0(void* p0, void* p1, void* p2, void* p3, void* p4,
                   void* p5, void* p6, uint32_t* p7)
{
    void* outObject = nullptr;
    int outFlag = 0;

    bool ok = FUN_1404e37d0(p0, p1, p7, p2, p3, p4, p5, &outObject, &outFlag);
    if (!ok)
        return false;

    if (outObject != nullptr) {
        TargetObject* obj = static_cast<TargetObject*>(outObject);
        if (outFlag == 0)
            obj->flags |= 1;
        else
            obj->flags &= 0xfe;

        TargetVTable* vtable = *reinterpret_cast<TargetVTable**>(outObject);
        vtable->method(outObject, 2);
    }
    return true;
}
}   // namespace f4m_1405083d0

// @f4 0x140508460
namespace f4m_140508460 {
// Data block whose byte at 0x05 carries the active bit.
struct StateData
{
    uint8_t header[5];
    uint8_t flags;  // 0x05
};

// Entry looked up by key; its state data sits at 0x08.
struct StateEntry
{
    void* key;
    StateData* data;  // 0x08
};

// The object being updated: a flag byte at 0x13 and the lookup key at 0xe0.
struct TrackedObject
{
    uint8_t header[0x13];
    uint8_t flags13;  // 0x13
    uint8_t pad14[0xcc];
    void* stateKey;   // 0xe0
};

bool FUN_1404e37d0(void* context, void* source, void* extra, TrackedObject* object, void* arg4, void* arg5, void* arg6, int* result);
StateEntry* FUN_14013a360(void* key);
void FUN_140154180(TrackedObject* object, bool changed);

// Runs the update; when it succeeds and the object tracks its state, reports whether the active state
// differs from the update's result.
bool FUN_140508460(void* context, void* source, TrackedObject* object, void* arg4, void* arg5, void* arg6, void* unused,
                   void* extra)
{
    int result = 0;
    if (!FUN_1404e37d0(context, source, extra, object, arg4, arg5, arg6, &result))
        return false;
    if (object->flags13 & 1)
    {
        bool wanted = result != 0;
        bool active = false;
        StateEntry* entry = FUN_14013a360(object->stateKey);
        if (entry)
        {
            StateData* data = entry->data;
            active = data && (data->flags & 1) > 0;
        }
        if (active == wanted)
            FUN_140154180(object, false);
        else
            FUN_140154180(object, true);
    }
    return true;
}
}   // namespace f4m_140508460

// @f4 0x140508530
namespace f4m_140508530 {
struct CallFrame140508530 { uintptr_t storage[14]; };
void FUN_14072a7d0(CallFrame140508530* control, const void* input);
uintptr_t FUN_1404c6ff0(CallFrame140508530* control, uint32_t flags, uint32_t mode, void* extra);

uintptr_t FUN_140508530(void*, void*, const void* input, void*, void*, void*, void* extra)
{
    CallFrame140508530 control;
    FUN_14072a7d0(&control, input);
    return FUN_1404c6ff0(&control, 0, 0, extra);
}
}   // namespace f4m_140508530

// @f4 0x140508570
namespace f4m_140508570 {
extern "C" {
bool FUN_1400f73a0(void* a, void* b, int c);
void FUN_1400e3d80(void* a, void* b, int c, void* d);
extern void* DAT_145aa4288;
extern void* DAT_1458cee90;
}

struct TargetVTable {
    void* slot000;
    void* slot001;
    void* slot002;
    void* slot003;
    void* slot004;
    void* slot005;
    void* slot006;
    void* slot007;
    void* slot008;
    void* slot009;
    void* slot010;
    void* slot011;
    void* slot012;
    void* slot013;
    void* slot014;
    void* slot015;
    void* slot016;
    void* slot017;
    void* slot018;
    void* slot019;
    void* slot020;
    void* slot021;
    void* slot022;
    void* slot023;
    void* slot024;
    void* slot025;
    void* slot026;
    void* slot027;
    void* slot028;
    void* slot029;
    void* slot030;
    void* slot031;
    void* slot032;
    void* slot033;
    void* slot034;
    void* slot035;
    void* slot036;
    void* slot037;
    void* slot038;
    void* slot039;
    void* slot040;
    void* slot041;
    void* slot042;
    void* slot043;
    void* slot044;
    void* slot045;
    void* slot046;
    void* slot047;
    void* slot048;
    void* slot049;
    void* slot050;
    void* slot051;
    void* slot052;
    void* slot053;
    void* slot054;
    void* slot055;
    void* slot056;
    void* slot057;
    void* slot058;
    void* slot059;
    void* slot060;
    void* slot061;
    void* slot062;
    void* slot063;
    void* slot064;
    void* slot065;
    void* slot066;
    void* slot067;
    void* slot068;
    void* slot069;
    void* slot070;
    void* slot071;
    void* slot072;
    void* slot073;
    void* slot074;
    void* slot075;
    void* slot076;
    void* slot077;
    void* slot078;
    void* slot079;
    void* slot080;
    void* slot081;
    void* slot082;
    void* slot083;
    void* slot084;
    void* slot085;
    void* slot086;
    void* slot087;
    void* slot088;
    void* slot089;
    void* slot090;
    void* slot091;
    void* slot092;
    void* slot093;
    void* slot094;
    void* slot095;
    void* slot096;
    void* slot097;
    void* slot098;
    void* slot099;
    void* slot100;
    void* slot101;
    void* slot102;
    void* slot103;
    void* slot104;
    void* slot105;
    void* slot106;
    void* slot107;
    void* slot108;
    void* slot109;
    void* slot110;
    void* slot111;
    void* slot112;
    void* slot113;
    void* slot114;
    void* slot115;
    void* slot116;
    void* slot117;
    void* slot118;
    void* slot119;
    void* slot120;
    void* slot121;
    void* slot122;
    void* slot123;
    void* slot124;
    void* slot125;
    void* slot126;
    void* slot127;
    void* slot128;
    void* slot129;
    void* slot130;
    void* slot131;
    void* slot132;
    void* slot133;
    void* slot134;
    void* slot135;
    void* slot136;
    void* slot137;
    void* slot138;
    void* slot139;
    void* slot140;
    void* slot141;
    void* slot142;
    void* slot143;
    void* slot144;
    void* slot145;
    void* slot146;
    void* slot147;
    void* slot148;
    void* slot149;
    void* slot150;
    void* slot151;
    void* slot152;
    void* slot153;
    void* slot154;
    void* slot155;
    void* slot156;
    void* slot157;
    void* slot158;
    void* slot159;
    void* slot160;
    void* slot161;
    void* slot162;
    void* slot163;
    void* slot164;
    void* slot165;
    void* slot166;
    void* slot167;
    void* slot168;
    void* slot169;
    void* slot170;
    void* slot171;
    void* slot172;
    void* slot173;
    void* slot174;
    void* slot175;
    void* slot176;
    void (*invoke)(void* self, int arg);
};

struct Target {
    TargetVTable* vtbl;
    unsigned char unk08;
    unsigned char unk09;
    unsigned char unk0a;
    unsigned char unk0b;
    unsigned char unk0c;
    unsigned char unk0d;
    unsigned char unk0e;
    unsigned char unk0f;
    unsigned char unk10;
    unsigned char unk11;
    unsigned char unk12;
    unsigned char unk13;
    unsigned char unk14;
    unsigned char unk15;
    unsigned char unk16;
    unsigned char unk17;
    unsigned char unk18;
    unsigned char unk19;
    unsigned char formType;
    unsigned char unk1b;
    unsigned char unk1c;
    unsigned char unk1d;
    unsigned char unk1e;
    unsigned char unk1f;
    unsigned char unk20;
    unsigned char unk21;
    unsigned char unk22;
    unsigned char unk23;
    unsigned char unk24;
    unsigned char unk25;
    unsigned char unk26;
    unsigned char unk27;
    unsigned char unk28;
    unsigned char unk29;
    unsigned char unk2a;
    unsigned char unk2b;
    unsigned char unk2c;
    unsigned char unk2d;
    unsigned char unk2e;
    unsigned char unk2f;
    unsigned char unk30;
    unsigned char unk31;
    unsigned char unk32;
    unsigned char unk33;
    unsigned char unk34;
    unsigned char unk35;
    unsigned char unk36;
    unsigned char unk37;
    unsigned char unk38;
    unsigned char unk39;
    unsigned char unk3a;
    unsigned char unk3b;
    unsigned char unk3c;
    unsigned char unk3d;
    unsigned char unk3e;
    unsigned char unk3f;
    unsigned char unk40;
    unsigned char unk41;
    unsigned char unk42;
    unsigned char unk43;
    unsigned char unk44;
    unsigned char unk45;
    unsigned char unk46;
    unsigned char unk47;
    unsigned char unk48;
    unsigned char unk49;
    unsigned char unk4a;
    unsigned char unk4b;
    unsigned char unk4c;
    unsigned char unk4d;
    unsigned char unk4e;
    unsigned char unk4f;
    unsigned char unk50;
    unsigned char unk51;
    unsigned char unk52;
    unsigned char unk53;
    unsigned char unk54;
    unsigned char unk55;
    unsigned char unk56;
    unsigned char unk57;
    unsigned char unk58;
    unsigned char unk59;
    unsigned char unk5a;
    unsigned char unk5b;
    unsigned char unk5c;
    unsigned char unk5d;
    unsigned char unk5e;
    unsigned char unk5f;
    unsigned char unk60;
    unsigned char unk61;
    unsigned char unk62;
    unsigned char unk63;
    unsigned char unk64;
    unsigned char unk65;
    unsigned char unk66;
    unsigned char unk67;
    unsigned char unk68;
    unsigned char unk69;
    unsigned char unk6a;
    unsigned char unk6b;
    unsigned char unk6c;
    unsigned char unk6d;
    unsigned char unk6e;
    unsigned char unk6f;
    unsigned char unk70;
    unsigned char unk71;
    unsigned char unk72;
    unsigned char unk73;
    unsigned char unk74;
    unsigned char unk75;
    unsigned char unk76;
    unsigned char unk77;
    unsigned char unk78;
    unsigned char unk79;
    unsigned char unk7a;
    unsigned char unk7b;
    unsigned char unk7c;
    unsigned char unk7d;
    unsigned char unk7e;
    unsigned char unk7f;
    unsigned char unk80;
    unsigned char unk81;
    unsigned char unk82;
    unsigned char unk83;
    unsigned char unk84;
    unsigned char unk85;
    unsigned char unk86;
    unsigned char unk87;
    unsigned char unk88;
    unsigned char unk89;
    unsigned char unk8a;
    unsigned char unk8b;
    unsigned char unk8c;
    unsigned char unk8d;
    unsigned char unk8e;
    unsigned char unk8f;
    unsigned char unk90;
    unsigned char unk91;
    unsigned char unk92;
    unsigned char unk93;
    unsigned char unk94;
    unsigned char unk95;
    unsigned char unk96;
    unsigned char unk97;
    unsigned char unk98;
    unsigned char unk99;
    unsigned char unk9a;
    unsigned char unk9b;
    unsigned char unk9c;
    unsigned char unk9d;
    unsigned char unk9e;
    unsigned char unk9f;
    unsigned char unka0;
    unsigned char unka1;
    unsigned char unka2;
    unsigned char unka3;
    unsigned char unka4;
    unsigned char unka5;
    unsigned char unka6;
    unsigned char unka7;
    unsigned char unka8;
    unsigned char unka9;
    unsigned char unkaa;
    unsigned char unkab;
    unsigned char unkac;
    unsigned char unkad;
    unsigned char unkae;
    unsigned char unkaf;
    unsigned char unkb0;
    unsigned char unkb1;
    unsigned char unkb2;
    unsigned char unkb3;
    unsigned char unkb4;
    unsigned char unkb5;
    unsigned char unkb6;
    unsigned char unkb7;
    void* link;
};

bool FUN_140508570(void* a, void* b, Target* obj, void* d) {
    if (!obj) return true;
    obj->vtbl->invoke(obj, 0);
    void* matched = (obj->formType == 0x41) ? obj : nullptr;
    if (!matched) return true;
    if (!FUN_1400f73a0(DAT_145aa4288, obj->link, 0)) return true;
    FUN_1400e3d80(DAT_1458cee90, obj, 2, nullptr);
    return true;
}
}   // namespace f4m_140508570

// @f4 0x1405085e0
namespace f4m_1405085e0 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;
class TESForm;


// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* FUN_14072a7d0(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool FUN_1404e37d0(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// The PlayerKnows condition, evaluated into result with the parsed arguments as its parameters.
bool FUN_1404d7140(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "PlayerKnows", opcode 0x11ed; this is the command's execute function, named the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Reads its arguments (Knowable Form) and evaluates PlayerKnows on the calling reference with them.
bool Cmd_PlayerKnows_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* refObject,
                             TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals, float& result,
                             uint32_t& offset)
{
    TESForm* first = NULL;
    if (FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &first)) {
        ConditionCheckParams params;
        params.FUN_14072a7d0(refObject);
        return FUN_1404d7140(params, first, NULL, result);
    }
    return false;
}
}   // namespace f4m_1405085e0

// @f4 0x140508680
namespace f4m_140508680 {
// FUN_140508680: Script::GetLastCrippledActorValueFunction  // src: PDB 1.10.155

struct TESObjectREFR;
struct Script;
struct ScriptLocals;
struct ActorValueInfo;

struct ConditionCheckParams
{
    TESObjectREFR* pActionRef;
    TESObjectREFR* pTargetRef;
    const void* pScopeQuest;
    const void* pScopeEvent;
    void* pScopeActor;
    const void* pRunningPackageData;
    void* pObjectTemplateItem;
    const void* pExtraForms[5];
    uint32_t uiExtraFormCount;
    bool bOutDispFailure;
};

bool __fastcall FUN_1404e37d0(const void* apParameters, const char* apCompiledParams,
    uint32_t* auiOffset, TESObjectREFR* apRefObject, TESObjectREFR* apContainer,
    Script* apScript, ScriptLocals* apScriptLocals, ActorValueInfo** appInfo);

ConditionCheckParams* __fastcall FUN_14072a7d0(ConditionCheckParams* apParams,
    TESObjectREFR* apRefObject);

char __fastcall FUN_1404d86c0(ConditionCheckParams* apParams, ActorValueInfo* apInfo,
    void* apUnk, float* afReturnValue);

char __fastcall FUN_140508680(const void* apParameters, const char* apCompiledParams,
    TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
    ScriptLocals* apScriptLocals, float* afReturnValue, uint32_t* auiOffset)
{
    ActorValueInfo* pinfo = nullptr;
    if (FUN_1404e37d0(apParameters, apCompiledParams, auiOffset, apRefObject,
                      apContainer, apScript, apScriptLocals, &pinfo))
    {
        ConditionCheckParams kdata;
        FUN_14072a7d0(&kdata, apRefObject);
        return FUN_1404d86c0(&kdata, pinfo, nullptr, afReturnValue);
    }
    return 1;
}
}   // namespace f4m_140508680

// @f4 0x140508720
namespace f4m_140508720 {
struct SCRIPT_PARAMETER;  // src: PDB 1.10.155
struct Script;  // src: PDB 1.10.155
struct ScriptLocals;  // src: PDB 1.10.155
struct AIProcess;  // src: PDB 1.10.155

struct TESObjectREFR  // src: PDB 1.10.155
{
    unsigned char pad[0x1a];
    unsigned char cFormType;  // src: PDB 1.10.155
};

struct Actor : TESObjectREFR  // src: PDB 1.10.155
{
    unsigned char pad2[0x300 - 0x1b];
    AIProcess *pCurrentProcess;  // src: PDB 1.10.155
};

bool __fastcall FUN_1404e37d0(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
    unsigned int *auiOffset, TESObjectREFR *apRefObject, TESObjectREFR *apContainer,
    Script *apScript, ScriptLocals *apScriptLocals, TESObjectREFR **apFoundRef, int *barc);
NiPoint3 *__fastcall FUN_140408bd0(TESObjectREFR *apRefObject, NiPoint3 *apCenter);
void __fastcall FUN_140e37ec0(AIProcess *apProcess, Actor *apActor, NiPoint3 *apCenter,
    int aiSoundLevel, TESObjectREFR *apRefObject);

// Script::CreateDetectionEventFunction  // src: PDB 1.10.155
bool __fastcall FUN_140508720(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
    TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
    ScriptLocals *apScriptLocals, float *afReturnValue, unsigned int *auiOffset)
{
    if (apRefObject != nullptr)
    {
        Actor *actor;
        TESObjectREFR *pref;
        int isound;

        actor = nullptr;
        pref = nullptr;
        isound = 0;

        if (!FUN_1404e37d0(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer,
                           apScript, apScriptLocals, &pref, &isound))
            return false;

        if (pref != nullptr)
        {
            actor = (pref->cFormType == 65) ? reinterpret_cast<Actor *>(pref) : nullptr;
            if (actor != nullptr)
            {
                AIProcess *process = actor->pCurrentProcess;
                if (process != nullptr)
                {
                    NiPoint3 center;
                    NiPoint3 *objectCenter = FUN_140408bd0(apRefObject, &center);
                    FUN_140e37ec0(process, actor, objectCenter, isound, apRefObject);
                }
            }
        }
    }
    return true;
}
}   // namespace f4m_140508720

// @f4 0x140508810
namespace f4m_140508810 {
struct CallFrame140508810 { uintptr_t storage[14]; };
void FUN_14072a7d0(CallFrame140508810* control, const void* input);
uintptr_t FUN_1404d0b50(CallFrame140508810* control, uint32_t flags, uint32_t mode, void* extra);

uintptr_t FUN_140508810(void*, void*, const void* input, void*, void*, void*, void* extra)
{
    CallFrame140508810 control;
    FUN_14072a7d0(&control, input);
    return FUN_1404d0b50(&control, 0, 0, extra);
}
}   // namespace f4m_140508810

// @f4 0x140508850
namespace f4m_140508850 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;
class Actor;


// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool FUN_1404e37d0(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "StartMisterSandMan", opcode 0x107c; this is the command's execute function, named the way
// the modding community names command handlers (Cmd_<command>_Execute).
// Reads its actor argument; this build does nothing further with it.
bool Cmd_StartMisterSandMan_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                    TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                    ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    Actor* actor = NULL;
    if (!FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &actor)) {
        return false;
    }
    return true;
}
}   // namespace f4m_140508850

// @f4 0x1405088b0
namespace f4m_1405088b0 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;

// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    virtual void vf000();
    virtual void vf008();
    virtual void vf010();
    virtual void vf018();
    virtual void vf020();
    virtual void vf028();
    virtual void vf030();
    virtual void vf038();
    virtual void vf040();
    virtual void vf048();
    virtual void vf050();
    virtual void vf058();
    virtual void vf060();
    virtual void vf068();
    virtual void vf070();
    virtual void vf078();
    virtual void vf080();
    virtual void vf088();
    virtual void vf090();
    virtual void vf098();
    virtual void vf0a0();
    virtual void vf0a8();
    virtual void vf0b0();
    virtual void vf0b8();
    virtual void vf0c0();
    virtual void vf0c8();
    virtual void vf0d0();
    virtual void vf0d8();
    virtual void vf0e0();
    virtual void vf0e8();
    virtual void vf0f0();
    virtual void vf0f8();
    virtual void vf100();
    virtual void vf108();
    virtual void vf110();
    virtual void vf118();
    virtual void vf120();
    virtual void vf128();
    virtual void vf130();
    virtual void vf138();
    virtual void vf140();
    virtual void vf148();
    virtual void vf150();
    virtual void vf158();
    virtual void vf160();
    virtual void vf168();
    virtual void vf170();
    virtual void vf178();
    virtual void vf180();
    virtual void vf188();
    virtual void vf190();
    virtual void vf198();
    virtual void vf1a0();
    virtual void vf1a8();
    virtual void vf1b0();
    virtual void vf1b8();
    virtual void vf1c0();
    virtual void vf1c8();
    virtual void vf1d0();
    virtual void vf1d8();
    virtual void vf1e0();
    virtual void vf1e8();
    virtual void vf1f0();
    virtual void vf1f8();
    virtual void vf200();
    virtual void vf208();
    virtual void vf210();
    virtual void vf218();
    virtual void vf220();
    virtual void vf228();
    virtual void vf230();
    virtual void vf238();
    virtual void vf240();
    virtual void vf248();
    virtual void vf250();
    virtual void vf258();
    virtual void vf260();
    virtual void vf268();
    virtual void vf270();
    virtual void vf278();
    virtual void vf280();
    virtual void vf288();
    virtual void vf290();
    virtual void vf298();
    virtual void vf2a0();
    virtual void vf2a8();
    virtual void vf2b0();
    virtual void vf2b8();
    virtual void vf2c0();
    virtual void vf2c8();
    virtual void vf2d0();
    virtual void vf2d8();
    virtual void vf2e0();
    virtual void vf2e8();
    virtual void vf2f0();
    virtual void vf2f8();
    virtual void vf300();
    virtual void vf308();
    virtual void vf310();
    virtual void vf318();
    virtual void vf320();
    virtual void vf328();
    virtual void vf330();
    virtual void vf338();
    virtual void vf340();
    virtual void vf348();
    virtual void vf350();
    virtual void vf358();
    virtual void vf360();
    virtual void vf368();
    virtual void vf370();
    virtual void vf378();
    virtual void vf380();
    virtual void vf388();
    virtual void vf390();
    virtual void vf398();
    virtual void vf3a0();
    virtual void vf3a8();
    virtual void vf3b0();
    virtual void vf3b8();
    virtual void vf3c0();
    virtual void vf3c8();
    virtual void vf3d0();
    virtual void vf3d8();
    virtual void vf3e0();
    virtual void vf3e8();
    virtual void vf3f0();
    virtual void vf3f8();
    virtual void vf400();
    virtual void vf408();
    virtual void vf410();
    virtual void vf418();
    virtual void vf420();
    virtual void vf428();
    virtual void vf430();
    virtual void vf438();
    virtual void vf440();
    virtual void vf448();
    virtual void vf450();
    virtual void vf458();
    virtual void vf460();
    virtual void vf468();
    virtual void vf470();
    virtual void vf478();
    virtual void vf480();
    virtual void vf488();
    virtual void vf490();
    virtual void vf498();
    virtual void vf4a0();
    virtual void vf4a8();
    virtual void vf4b0();
    virtual void vf4b8();
    virtual void vf4c0();
    virtual void vf4c8();
    virtual void vf4d0();
    virtual void vf4d8();
    virtual void vf4e0();
    virtual void vf4e8();
    virtual void vf4f0();
    virtual void vf4f8();
    virtual void vf500();
    virtual void vf508();
    virtual void vf510();
    virtual void vf518();
    virtual void vf520();
    virtual void vf528();
    virtual void vf530();
    virtual void vf538();
    virtual void vf540();
    virtual void vf548();
    virtual void vf550();
    virtual void vf558();
    virtual void vf560();
    virtual void vf568();
    virtual void vf570();
    virtual void vf578();
    virtual void vf580();
    virtual void vf588();
    virtual void vf590();
    virtual void vf598();
    virtual void vf5a0();
    virtual void vf5a8();
    virtual void vf5b0();
    virtual void vf5b8();
    virtual void vf5c0();
    virtual void vf5c8();
    virtual void vf5d0();
    virtual void vf5d8();
    virtual void vf5e0();
    virtual void vf5e8();
    virtual void vf5f0();
    virtual void vf5f8();
    virtual void vf600();
    virtual void vf608();
    virtual void vf610();
    virtual void vf618();
    virtual void vf620();
    virtual void vf628();
    virtual void vf630();
    virtual void vf638();
    virtual void vf640();
    virtual void vf648();
    virtual void vf650();
    virtual void vf658();
    virtual void vf660();
    virtual void vf668();
    virtual void vf670();
    virtual void vf678();
    virtual void vf680();
    virtual void vf688();
    virtual void vf690();
    virtual void vf698();
    virtual void vf6a0();
    virtual void vf6a8();
    virtual void vf6b0();
    virtual void vf6b8();
    virtual void vf6c0();
    virtual void vf6c8();
    virtual void vf6d0();
    virtual void vf6d8();
    virtual void vf6e0();
    virtual void vf6e8();
    virtual void vf6f0();
    virtual void vf6f8();
    virtual void vf700();
    virtual void vf708();
    virtual void vf710();
    virtual void vf718();
    virtual void vf720(Actor* cannibal);    // 720 starts a cannibal action on the reference

    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad08[0x1a - 0x08];
    uint8_t m_formType;                 // 1a
};

bool FUN_1404e37d0(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// src: string in the executable (console command table: StartCannibal)
bool Cmd_StartCannibal_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    TESObjectREFR* target = 0;
    if (!FUN_1404e37d0(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &target))
        return false;
    if (thisObj) {
        Actor* actor = thisObj->AsActor();
        if (actor && target) {
            if (target->AsActor())
                target->vf720(actor);
        }
    }
    return true;
}
}   // namespace f4m_1405088b0

// @f4 0x140508950
namespace f4m_140508950 {
struct CallFrame140508950 { uintptr_t storage[14]; };
void FUN_14072a7d0(CallFrame140508950* control, const void* input);
uintptr_t FUN_1404c6e70(CallFrame140508950* control, uint32_t flags, uint32_t mode, void* extra);

uintptr_t FUN_140508950(void*, void*, const void* input, void*, void*, void*, void* extra)
{
    CallFrame140508950 control;
    FUN_14072a7d0(&control, input);
    return FUN_1404c6e70(&control, 0, 0, extra);
}
}   // namespace f4m_140508950

// @f4 0x140508990
namespace f4m_140508990 {
struct CallFrame140508990 { uintptr_t storage[14]; };
void FUN_14072a7d0(CallFrame140508990* control, const void* input);
uintptr_t FUN_1404c6f10(CallFrame140508990* control, uint32_t flags, uint32_t mode, void* extra);

uintptr_t FUN_140508990(void*, void*, const void* input, void*, void*, void*, void* extra)
{
    CallFrame140508990 control;
    FUN_14072a7d0(&control, input);
    return FUN_1404c6f10(&control, 0, 0, extra);
}
}   // namespace f4m_140508990

// @f4 0x1405089d0
namespace f4m_1405089d0 {
// Always true (a trivial override).
bool FUN_1405089d0()
{
    return true;
}
}   // namespace f4m_1405089d0

// @f4 0x1405089e0
namespace f4m_1405089e0 {
struct CallFrame1405089e0 { uintptr_t storage[14]; };
void FUN_14072a7d0(CallFrame1405089e0* control, const void* input);
uintptr_t FUN_1404d1560(CallFrame1405089e0* control, uint32_t flags, uint32_t mode, void* extra);

uintptr_t FUN_1405089e0(void*, void*, const void* input, void*, void*, void*, void* extra)
{
    CallFrame1405089e0 control;
    FUN_14072a7d0(&control, input);
    return FUN_1404d1560(&control, 0, 0, extra);
}
}   // namespace f4m_1405089e0

// @f4 0x140508a20
namespace f4m_140508a20 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* FUN_14072a7d0(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// The in-game console's message log.
class ConsoleLog {
public:
    void FUN_141262e90(const char* format, ...);  // prints one formatted line to the console
};

extern ConsoleLog* DAT_1458e0ae0;  // the console log singleton
extern __declspec(thread) bool DAT_146a8c830;  // whether this thread echoes condition results to the console

// The GetLastHitCritical condition, evaluated into result.
bool FUN_1404d0c90(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "GetLastHitCritical", opcode 0x11fc; this is the command's execute function, named the way the modding
// community
// names command handlers (Cmd_<command>_Execute).
// Evaluates GetLastHitCritical on the calling reference and, when console echo is on, prints the result.
bool Cmd_GetLastHitCritical_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                    TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                    ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    ConditionCheckParams params;
    params.FUN_14072a7d0(refObject);
    FUN_1404d0c90(params, NULL, NULL, result);
    if (DAT_146a8c830) {
        DAT_1458e0ae0->FUN_141262e90("GetLastHitCritical >> %0.2f", result);
    }
    return true;
}
}   // namespace f4m_140508a20

// @f4 0x140508aa0
namespace f4m_140508aa0 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;
class Actor;


// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* FUN_14072a7d0(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool FUN_1404e37d0(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// The IsCombatTarget condition, evaluated into result with the parsed arguments as its parameters.
bool FUN_1404d0d10(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "IsCombatTarget" (reference function), opcode 0x1201; this is the command's execute function, named
// the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Reads its arguments (Actor) and evaluates IsCombatTarget on the calling reference with them.
bool Cmd_IsCombatTarget_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    Actor* first = NULL;
    if (!FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &first)) {
        return false;
    }
    ConditionCheckParams params;
    params.FUN_14072a7d0(refObject);
    return FUN_1404d0d10(params, first, NULL, result);
}
}   // namespace f4m_140508aa0

// @f4 0x140508b40
namespace f4m_140508b40 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* FUN_14072a7d0(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool FUN_1404e37d0(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// The GetVATSRightAreaFree condition, evaluated into result with the parsed arguments as its parameters.
bool FUN_1404d0db0(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "GetVATSRightAreaFree" (reference function), opcode 0x1203; this is the command's execute function,
// named the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Reads its arguments (optional TESObjectREFR) and evaluates GetVATSRightAreaFree on the calling reference with them.
bool Cmd_GetVATSRightAreaFree_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                      TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                      ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    TESObjectREFR* first = NULL;
    if (!FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &first)) {
        return false;
    }
    ConditionCheckParams params;
    params.FUN_14072a7d0(refObject);
    return FUN_1404d0db0(params, first, NULL, result);
}
}   // namespace f4m_140508b40

// @f4 0x140508be0
namespace f4m_140508be0 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* FUN_14072a7d0(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool FUN_1404e37d0(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// The GetVATSLeftAreaFree condition, evaluated into result with the parsed arguments as its parameters.
bool FUN_1404d0e30(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "GetVATSLeftAreaFree" (reference function), opcode 0x1204; this is the command's execute function,
// named the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Reads its arguments (optional TESObjectREFR) and evaluates GetVATSLeftAreaFree on the calling reference with them.
bool Cmd_GetVATSLeftAreaFree_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                     TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                     ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    TESObjectREFR* first = NULL;
    if (!FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &first)) {
        return false;
    }
    ConditionCheckParams params;
    params.FUN_14072a7d0(refObject);
    return FUN_1404d0e30(params, first, NULL, result);
}
}   // namespace f4m_140508be0

// @f4 0x140508c80
namespace f4m_140508c80 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* FUN_14072a7d0(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool FUN_1404e37d0(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// The GetVATSFrontAreaFree condition, evaluated into result with the parsed arguments as its parameters.
bool FUN_1404d1050(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "GetVATSFrontAreaFree" (reference function), opcode 0x1206; this is the command's execute function,
// named the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Reads its arguments (optional TESObjectREFR) and evaluates GetVATSFrontAreaFree on the calling reference with them.
bool Cmd_GetVATSFrontAreaFree_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                      TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                      ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    TESObjectREFR* first = NULL;
    if (!FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &first)) {
        return false;
    }
    ConditionCheckParams params;
    params.FUN_14072a7d0(refObject);
    return FUN_1404d1050(params, first, NULL, result);
}
}   // namespace f4m_140508c80

// @f4 0x140508d20
namespace f4m_140508d20 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* FUN_14072a7d0(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool FUN_1404e37d0(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// The GetVATSBackAreaFree condition, evaluated into result with the parsed arguments as its parameters.
bool FUN_1404d0fd0(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "GetVATSBackAreaFree" (reference function), opcode 0x1205; this is the command's execute function,
// named the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Reads its arguments (optional TESObjectREFR) and evaluates GetVATSBackAreaFree on the calling reference with them.
bool Cmd_GetVATSBackAreaFree_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                     TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                     ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    TESObjectREFR* first = NULL;
    if (!FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &first)) {
        return false;
    }
    ConditionCheckParams params;
    params.FUN_14072a7d0(refObject);
    return FUN_1404d0fd0(params, first, NULL, result);
}
}   // namespace f4m_140508d20

// @f4 0x140508dc0
namespace f4m_140508dc0 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* FUN_14072a7d0(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool FUN_1404e37d0(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// The GetVATSBackRightAreaFree condition, evaluated into result with the parsed arguments as its parameters.
bool FUN_1404d0eb0(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "GetVATSBackRightAreaFree" (reference function), opcode 0x1326; this is the command's execute
// function, named the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Reads its arguments (optional TESObjectREFR) and evaluates GetVATSBackRightAreaFree on the calling reference with
// them.
bool Cmd_GetVATSBackRightAreaFree_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                          TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                          ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    TESObjectREFR* first = NULL;
    if (!FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &first)) {
        return false;
    }
    ConditionCheckParams params;
    params.FUN_14072a7d0(refObject);
    return FUN_1404d0eb0(params, first, NULL, result);
}
}   // namespace f4m_140508dc0

// @f4 0x140508e60
namespace f4m_140508e60 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* FUN_14072a7d0(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool FUN_1404e37d0(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// The GetVATSBackLeftAreaFree condition, evaluated into result with the parsed arguments as its parameters.
bool FUN_1404d0f40(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "GetVATSBackLeftAreaFree" (reference function), opcode 0x1327; this is the command's execute function,
// named the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Reads its arguments (optional TESObjectREFR) and evaluates GetVATSBackLeftAreaFree on the calling reference with
// them.
bool Cmd_GetVATSBackLeftAreaFree_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                         TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                         ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    TESObjectREFR* first = NULL;
    if (!FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &first)) {
        return false;
    }
    ConditionCheckParams params;
    params.FUN_14072a7d0(refObject);
    return FUN_1404d0f40(params, first, NULL, result);
}
}   // namespace f4m_140508e60

// @f4 0x140508f00
namespace f4m_140508f00 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* FUN_14072a7d0(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool FUN_1404e37d0(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// The GetVATSRightMinusLeftAreaFree condition, evaluated into result with the parsed arguments as its parameters.
bool FUN_1404d10d0(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "GetVATSRightMinusLeftAreaFree" (reference function), opcode 0x1304; this is the command's execute
// function, named the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Reads its arguments (optional TESObjectREFR) and evaluates GetVATSRightMinusLeftAreaFree on the calling reference
// with them.
bool Cmd_GetVATSRightMinusLeftAreaFree_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                               TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                               ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    TESObjectREFR* first = NULL;
    if (FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &first)) {
        ConditionCheckParams params;
        params.FUN_14072a7d0(refObject);
        return FUN_1404d10d0(params, first, NULL, result);
    }
    return false;
}
}   // namespace f4m_140508f00

// @f4 0x140508fa0
namespace f4m_140508fa0 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* FUN_14072a7d0(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool FUN_1404e37d0(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// The GetVATSRightTargetVisible condition, evaluated into result with the parsed arguments as its parameters.
bool FUN_1404d1190(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "GetVATSRightTargetVisible" (reference function), opcode 0x120a; this is the command's execute
// function, named the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Reads its arguments (TESObjectREFR) and evaluates GetVATSRightTargetVisible on the calling reference with them.
bool Cmd_GetVATSRightTargetVisible_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                           TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                           ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    TESObjectREFR* first = NULL;
    if (!FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &first)) {
        return false;
    }
    ConditionCheckParams params;
    params.FUN_14072a7d0(refObject);
    return FUN_1404d1190(params, first, NULL, result);
}
}   // namespace f4m_140508fa0
