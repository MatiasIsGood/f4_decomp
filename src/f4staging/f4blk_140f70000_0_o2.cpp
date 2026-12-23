// src/f4staging/f4blk_140f70000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x140f70050
namespace f4m_140f70050 {
extern "C" __declspec(dllimport) int atoi(const char* str);

extern "C" int DAT_1436e000c;

struct RefCounted_140f70050
{
    virtual void unk00(int flags) = 0;    
    long refCount;                          
};

struct Temporary_140f70050
{
    int unk00;                              
    int unk04;                              
    RefCounted_140f70050* object;           
};

struct Result_140f70050
{
    int value;                              
};

extern "C" int FUN_141b42170(const char* text);
extern "C" const char* FUN_141b41fe0(const char* text);
extern "C" int* FUN_140e00030(void* context, int* out);
extern "C" void FUN_1402f7b50(Temporary_140f70050* object, int first, int second);
extern "C" int* FUN_140dffdd0(void* context, int* out, Temporary_140f70050* object);

Result_140f70050* FUN_140f70050(Result_140f70050* result, void* context, const char* text)
{
    int flag = 0;
    int numeric = flag;
    int lookupOut;
    int parseOut;
    Temporary_140f70050 temp;
    int fallback;
    int* valuePtr;

    if (FUN_141b42170(text) == 0)
        valuePtr = FUN_140e00030(context, &lookupOut);
    else {
        numeric = atoi(FUN_141b41fe0(text));
        valuePtr = &numeric;
    }

    int current = *valuePtr;
    if (current != DAT_1436e000c) {
        fallback = current;
        valuePtr = &fallback;
    } else {
        FUN_1402f7b50(&temp, 0, 0);
        flag = 1;
        valuePtr = FUN_140dffdd0(context, &parseOut, &temp);
    }

    result->value = *valuePtr;

    if ((flag & 1) != 0 && temp.object != 0) {
        RefCounted_140f70050* object = temp.object;
        if (_InterlockedDecrement(&object->refCount) == 0)
            object->unk00(1);
    }

    return result;
}
}   // namespace f4m_140f70050

// @f4 0x140f70120
namespace f4m_140f70120 {
class Object;
struct Arg1;
struct Result0;

class Object
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41();
	virtual void V42();
	virtual void V43();
	virtual void V44();
	virtual void V45();
	virtual void V46();
	virtual void V47();
	virtual void V48();
	virtual void V49();
	virtual void V50();
	virtual void V51();
	virtual void V52();
	virtual void V53();
	virtual void V54();
	virtual void V55();
	virtual void V56();
	virtual void V57();
	virtual void V58();
	virtual void V59();
	virtual void V60();
	virtual void V61();
	virtual void V62();
	virtual void V63();
	virtual void V64();
	virtual void V65();
	virtual void V66();
	virtual void V67();
	virtual void V68();
	virtual void V69();
	virtual void V70();
	virtual void V71();
	virtual void V72();
	virtual void V73();
	virtual void V74();
	virtual void V75();
	virtual void V76();
	virtual void V77();
	virtual void V78();
	virtual void V79();
	virtual void V80();
	virtual void V81();
	virtual void V82();
	virtual void V83();
	virtual void V84();
	virtual void V85();
	virtual void V86();
	virtual void V87();
	virtual void V88();
	virtual void V89();
	virtual void V90();
	virtual void V91();
	virtual void V92();
	virtual void V93();
	virtual void V94();
	virtual void V95();
	virtual void V96();
	virtual void V97();
	virtual void V98();
	virtual void V99();
	virtual void V100();
	virtual void V101();
	virtual void V102();
	virtual void V103();
	virtual void V104();
	virtual void V105();
	virtual void V106();
	virtual void V107();
	virtual void V108();
	virtual void V109();
	virtual void V110();
	virtual void V111();
	virtual void V112();
	virtual void V113();
	virtual void V114();
	virtual void V115();
	virtual void V116();
	virtual void V117();
	virtual void V118();
	virtual void V119();
	virtual void V120();
	virtual void V121();
	virtual void V122();
	virtual void V123();
	virtual Result0* V124(unsigned int);
};

struct Arg1
{
	unsigned int u0;
};

struct Result0
{
	char pad00[0x28];
	unsigned __int64 u28;
};

unsigned char FUN_140c63700(Result0*, unsigned int, unsigned char);

unsigned char FUN_140f70120(Object* apThis, Arg1* apArg1)
{
	Result0* r0 = apThis->V124(apArg1->u0);
	Result0* v0 = r0;
	if (v0)
	{
	if (v0->u28)
	{
	unsigned char r1 = FUN_140c63700(v0, 0, 1);
	unsigned __int64 v1 = r1;
	if ((unsigned char)v1)
	{
	return 1;
	}
	}
	}
	return 0;
}
}   // namespace f4m_140f70120

// @f4 0x140f70160
namespace f4m_140f70160 {
struct Obj_140f70160 {
    char pad00[0x28];
    void* field28;          // 0x28
    uint32_t type;          // 0x30
};

void FUN_140c66b90(Obj_140f70160* obj);

class Owner_140f70160 {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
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
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual void v73();
    virtual void v74();
    virtual void v75();
    virtual void v76();
    virtual void v77();
    virtual void v78();
    virtual void v79();
    virtual void v80();
    virtual void v81();
    virtual void v82();
    virtual void v83();
    virtual void v84();
    virtual void v85();
    virtual void v86();
    virtual void v87();
    virtual void v88();
    virtual void v89();
    virtual void v90();
    virtual void v91();
    virtual void v92();
    virtual void v93();
    virtual void v94();
    virtual void v95();
    virtual void v96();
    virtual void v97();
    virtual void v98();
    virtual void v99();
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
    virtual Obj_140f70160* Lookup(uint32_t id);
    bool FUN_140f70160(const uint32_t* id);
};

bool Owner_140f70160::FUN_140f70160(const uint32_t* id)
{
    Obj_140f70160* obj = Lookup(*id);
    if (obj && obj->type == 1) {
        FUN_140c66b90(obj);
        return obj->field28 != 0 ? true : false;
    }
    return false;
}
}   // namespace f4m_140f70160

// @f4 0x140f701c0
namespace f4m_140f701c0 {
struct Sub {
    uint64_t unk00;
};

struct Owner {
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
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void Slot0C();
    virtual void Slot0D();
    virtual void Slot0E();
    virtual void Slot0F();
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
    virtual void Slot1A();
    virtual void Slot1B();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void Slot1E();
    virtual void Slot1F();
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
    virtual void Slot2A();
    virtual void Slot2B();
    virtual void Slot2C();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void Slot2F();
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
    virtual void Slot3A();
    virtual void Slot3B();
    virtual void Slot3C();
    virtual void Slot3D();
    virtual void Slot3E();
    virtual void Slot3F();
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
    virtual void Slot4A();
    virtual void Slot4B();
    virtual void Slot4C();
    virtual void Slot4D();
    virtual void Slot4E();
    virtual void Slot4F();
    virtual void Slot50();
    virtual void Slot51();
    virtual void Slot52();
    virtual void Slot53();
    virtual void Slot54();
    virtual void Slot55();
    virtual void Slot56();
    virtual void Slot57();
    virtual void Slot58();
    virtual void Slot59();
    virtual void Slot5A();
    virtual void Slot5B();
    virtual void Slot5C();
    virtual void Slot5D();
    virtual void Slot5E();
    virtual void Slot5F();
    virtual void Slot60();
    virtual void Slot61();
    virtual void Slot62();
    virtual void Slot63();
    virtual void Slot64();
    virtual void Slot65();
    virtual void Slot66();
    virtual void Slot67();
    virtual void Slot68();
    virtual void Slot69();
    virtual void Slot6A();
    virtual void Slot6B();
    virtual void Slot6C();
    virtual void Slot6D();
    virtual void Slot6E();
    virtual void Slot6F();
    virtual void Slot70();
    virtual void Slot71();
    virtual void Slot72();
    virtual void Slot73();
    virtual void Slot74();
    virtual void Slot75();
    virtual void Slot76();
    virtual void Slot77();
    virtual void Slot78();
    virtual void Slot79();
    virtual void Slot7A();
    virtual void Slot7B();
    virtual void Slot7C();
    virtual void Slot7D();
    virtual void Slot7E();
    virtual void Slot7F();
    virtual void Slot80();
    virtual void Slot81();
    virtual void Slot82();
    virtual void Slot83();
    virtual void Slot84();
    virtual void Slot85();
    virtual void Slot86();
    virtual void Slot87();
    virtual void Slot88();
    virtual void Slot89();
    virtual void Slot8A();
    virtual void Slot8B();
    virtual void* GetContext();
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
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    Sub sub;
};

struct Holder {
    Owner* owner;
};

struct Target {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    void* handle;
};

struct Actor {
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
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    void* handle;
};

struct Pair {
    Actor* actor;
    Target* target;
};

void FUN_14082f530(void* handle, uint32_t a, Sub* sub, void* context);

static inline void* GetHandle(Pair* pair)
{
    if (pair->target)
        return pair->target->handle;
    return pair->actor->handle;
}

int32_t FUN_140f701c0(Holder* self, Pair* pair)
{
    if (pair->actor) {
        if (GetHandle(pair)) {
            Owner* owner = self->owner;
            Sub* sub = &owner->sub;
            FUN_14082f530(GetHandle(pair), 0, sub, owner->GetContext());
        }
    }
    return 1;
}
}   // namespace f4m_140f701c0

// @f4 0x140f70250
namespace f4m_140f70250 {
extern "C" void FUN_14082f530(void* a, int b, void* c, void* d);

struct Cls_140f70250_outer {
    void* unk00;
};

struct Cls_140f70250_inner {
    uint8_t unk00[0x40];
    void* unk40;
};

struct Cls_140f70250_arg {
    Cls_140f70250_inner* unk00;
    Cls_140f70250_inner* unk08;
};

struct Cls_140f70250_vtbl {
    uint8_t unk00[0x460];
    void* (*unk460)(void*);
};

struct Cls_140f70250_obj {
    Cls_140f70250_vtbl* vtable;
};

extern "C" int FUN_140f70250(Cls_140f70250_outer* self, Cls_140f70250_arg* arg)
{
    Cls_140f70250_inner* r8 = arg->unk00;
    if (r8 != nullptr) {
        Cls_140f70250_inner* rax = arg->unk08;
        void* rdx;
        if (rax != nullptr) {
            rdx = rax->unk40;
        } else {
            rdx = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(r8) + 0x1d8);
        }
        if (rdx != nullptr) {
            Cls_140f70250_obj* rcx = static_cast<Cls_140f70250_obj*>(self->unk00);
            void* rdi = reinterpret_cast<uint8_t*>(rcx) + 0xd0;
            void* rbx;
            if (rax != nullptr) {
                rbx = rax->unk40;
            } else {
                rbx = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(r8) + 0x1d8);
            }
            void* rax2 = rcx->vtable->unk460(rcx);
            FUN_14082f530(rbx, 0, rdi, rax2);
        }
    }
    return 1;
}
}   // namespace f4m_140f70250

// @f4 0x140f702d0
namespace f4m_140f702d0 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

class Actor;

enum SIT_SLEEP_STATE : uint32_t
{
};

class AIProcess
{
public:
    void SetSitSleepState(Actor* actor, SIT_SLEEP_STATE state);
};

class ActorPart
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual void unknown0f8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual bool unknown118(SIT_SLEEP_STATE state);
};

class Actor
{
public:
    uint8_t unknown000[0x128];
    ActorPart unknown128;
    uint8_t unknown130[0x1d0];
    AIProcess* process;
};

int FUN_140db8920();

bool FUN_140f702d0(Actor& arActor, const SIT_SLEEP_STATE& areSitSleepState)
{
    AIProcess* process = arActor.process;
    if (process != NULL && FUN_140db8920() <= 1)
    {
        process->SetSitSleepState(&arActor, areSitSleepState);
        return true;
    }
    return arActor.unknown128.unknown118(areSitSleepState);
}
}   // namespace f4m_140f702d0

// @f4 0x140f70ad0
namespace f4m_140f70ad0 {
// src: PC_PDB_2019 0x140f70ad0 (declaration types; members are read and written at byte offsets)

extern __declspec(thread) uint32_t DAT_146a8c8bc;
extern uint64_t DAT_145ac64f0;
extern uint8_t DAT_1458d5248[];
uint8_t* FUN_140d6fd00(uint8_t*);
uint8_t* FUN_140d73a00(uint8_t*);
void FUN_140d599c0(uint64_t, uint64_t, uint8_t);
void FUN_140d5a190(uint64_t, uint8_t*);
void FUN_140d5a260(uint64_t, uint8_t*, uint32_t, uint32_t);
void FUN_140d5a350(uint64_t, uint8_t*, uint32_t);
void FUN_140e15620(uint8_t*);
void FUN_140f70850(uint64_t);
void FUN_141d98640(uint8_t*, uint8_t*);

bool FUN_140f70ad0(uint64_t a0)
{
    uint32_t h10;
    uint64_t t0;
    uint64_t r1;
    uint8_t* r2;
    uint8_t* r3;
    if (((uint8_t)((uint8_t)(DAT_146a8c8bc >> (uint8_t)0x3) & (uint8_t)0x1) == (uint8_t)0x0)) {
        if (((*(uint32_t*)((uint8_t*)(uint8_t*)a0 + 0x130) & 0x1e00000) != 0xc00000)) {
            if (((uint8_t)(*(uint8_t*)((uint8_t*)(uint8_t*)a0 + 0x134) & (uint8_t)0x1) == (uint8_t)0x0)) {
                FUN_140f70850(a0);
            }
        }
        ((void (*)(uint64_t, uint8_t*, uint8_t*))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x48) + 0xa0))((a0 + (uint64_t)0x48), DAT_1458d5248, (uint8_t*)&h10);
        t0 = *(uint64_t*)((uint8_t*)(uint8_t*)a0);
        r1 = ((uint64_t (*)(uint64_t))*(uint8_t**)((uint8_t*)(uint8_t*)t0 + 0x2d0))(a0);
        if (((uint8_t)r1 != (uint8_t)0x0)) {
            r2 = FUN_140d73a00((uint8_t*)a0);
            if (((uint64_t)r2 != (uint64_t)0)) {
                FUN_141d98640(r2, (uint8_t*)(a0 + (uint64_t)0xd0));
            }
        }
        r3 = FUN_140d6fd00((uint8_t*)a0);
        FUN_140d5a190(DAT_145ac64f0, r3);
        if ((h10 != 0)) {
            if (((h10 - 1) <= 1)) {
                FUN_140d599c0(DAT_145ac64f0, a0, (uint8_t)0x1);
                return true;
            } else {
                return true;
            }
        } else {
            FUN_140e15620((uint8_t*)a0);
            FUN_140d5a350(DAT_145ac64f0, r3, 8);
            FUN_140d5a260(DAT_145ac64f0, r3, 2, 0);
            return true;
        }
    } else {
        return true;
    }
}
}   // namespace f4m_140f70ad0

// @f4 0x140f70d90
namespace f4m_140f70d90 {
struct Id_140f70d90
{
    uint64_t value;
};

Id_140f70d90* FUN_14161b6b0();
Id_140f70d90* FUN_14161b710();

class Object_140f70d90
{
public:
    virtual void v000();
    virtual void v001();
    virtual void v002();
    virtual void v003();
    virtual void v004();
    virtual void v005();
    virtual void v006();
    virtual void v007();
    virtual void v008();
    virtual void v009();
    virtual void v00a();
    virtual void v00b();
    virtual void v00c();
    virtual void v00d();
    virtual void v00e();
    virtual void v00f();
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
    virtual void v01a();
    virtual void v01b();
    virtual void v01c();
    virtual void v01d();
    virtual void v01e();
    virtual void v01f();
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
    virtual void v02a();
    virtual void v02b();
    virtual void v02c();
    virtual void v02d();
    virtual void v02e();
    virtual void v02f();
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
    virtual void v03a();
    virtual void v03b();
    virtual void v03c();
    virtual void v03d();
    virtual void v03e();
    virtual void v03f();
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
    virtual void v04a();
    virtual void v04b();
    virtual void v04c();
    virtual void v04d();
    virtual void v04e();
    virtual void v04f();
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
    virtual void v05a();
    virtual void v05b();
    virtual void v05c();
    virtual void v05d();
    virtual void v05e();
    virtual void v05f();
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
    virtual void v06a();
    virtual void v06b();
    virtual void v06c();
    virtual void v06d();
    virtual void v06e();
    virtual void v06f();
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
    virtual void v07a();
    virtual void v07b();
    virtual void v07c();
    virtual void v07d();
    virtual void v07e();
    virtual void v07f();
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
    virtual void v08a();
    virtual void v08b();
    virtual void v08c();
    virtual void v08d();
    virtual void v08e();
    virtual void v08f();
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
    virtual void v09a();
    virtual void v09b();
    virtual void v09c();
    virtual void v09d();
    virtual void v09e();
    virtual void v09f();
    virtual void v0a0();
    virtual void v0a1();
    virtual void v0a2();
    virtual void v0a3();
    virtual void v0a4();
    virtual void v0a5();
    virtual void v0a6();
    virtual void v0a7();
    virtual void v0a8();
    virtual void v0a9();
    virtual void v0aa();
    virtual void v0ab();
    virtual void v0ac();
    virtual void v0ad();
    virtual void v0ae();
    virtual void v0af();
    virtual void v0b0();
    virtual void v0b1();
    virtual void v0b2();
    virtual void v0b3();
    virtual void v0b4();
    virtual void v0b5();
    virtual void v0b6();
    virtual void v0b7();
    virtual void v0b8();
    virtual void v0b9();
    virtual void v0ba();
    virtual void v0bb();
    virtual void v0bc();
    virtual void v0bd();
    virtual void v0be();
    virtual void v0bf();
    virtual void v0c0();
    virtual void v0c1();
    virtual void v0c2();
    virtual void v0c3();
    virtual void v0c4();
    virtual void v0c5();
    virtual void v0c6();
    virtual void v0c7();
    virtual void v0c8();
    virtual void v0c9();
    virtual void v0ca();
    virtual void v0cb();
    virtual void v0cc();
    virtual void v0cd();
    virtual void v0ce();
    virtual void v0cf();
    virtual void v0d0();
    virtual void v0d1();
    virtual void v0d2();
    virtual void v0d3();
    virtual void v0d4();
    virtual void v0d5();
    virtual void v0d6();
    virtual void v0d7();
    virtual void v0d8();
    virtual void v0d9();
    virtual void v0da();
    virtual void v0db();
    virtual void v0dc();
    virtual void v0dd();
    virtual void v0de();
    virtual void v0df();
    virtual void v0e0();
    virtual void v0e1();
    virtual void v0e2();
    virtual void v0e3();
    virtual void v0e4();
    virtual void v0e5();
    virtual void v0e6();
    virtual void v0e7();
    virtual void v0e8();
    virtual void v0e9();
    virtual void v0ea();
    virtual void v0eb();
    virtual void v0ec();
    virtual void v0ed();
    virtual void v0ee();
    virtual void v0ef();
    virtual void v0f0();
    virtual void v0f1();
    virtual void v0f2();
    virtual void v0f3();
    virtual void v0f4();
    virtual void v0f5();
    virtual void v0f6();
    virtual void v0f7();
    virtual void v0f8();
    virtual void v0f9();
    virtual void v0fa();
    virtual void v0fb();
    virtual void v0fc();
    virtual void v0fd();
    virtual void v0fe();
    virtual void v0ff();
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
    virtual void v10a();
    virtual void v10b();
    virtual void v10c();
    virtual void v10d();
    virtual void v10e();
    virtual void v10f();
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
    virtual void v11a();
    virtual void v11b();
    virtual void v11c();
    virtual void v11d();
    virtual void v11e();
    virtual void v11f();
    virtual void SetFlag(bool value);   // 0x900

    void FUN_140f70d90(Id_140f70d90* id);
};

void Object_140f70d90::FUN_140f70d90(Id_140f70d90* id)
{
    if (id->value == FUN_14161b6b0()->value)
        SetFlag(true);
    else if (id->value == FUN_14161b710()->value)
        SetFlag(false);
}
}   // namespace f4m_140f70d90

// @f4 0x140f70df0
namespace f4m_140f70df0 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1438ccfd8;

void FUN_140006840(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool FUN_140f70df0(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        FUN_140006840((char*)DAT_1438ccfd8 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_140f70df0

// @f4 0x140f70e70
namespace f4m_140f70e70 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140f70e70(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140f70e70

// @f4 0x140f70ef0
namespace f4m_140f70ef0 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140f70ef0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140f70ef0

// @f4 0x140f70f70
namespace f4m_140f70f70 {
extern unsigned char* DAT_1458d0800;
void FUN_14010d0b0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140f70f70(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14010d0b0(DAT_1458d0800 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140f70f70

// @f4 0x140f70ff0
namespace f4m_140f70ff0 {
extern unsigned char* DAT_1458cf070;
void FUN_14010ced0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140f70ff0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14010ced0(DAT_1458cf070 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140f70ff0
