// src/f4staging/f4blk_140dc0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESObjectREFR.h"

// @f4 0x140dce000
namespace f4m_140dce000 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void FUN_140011500(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int FUN_140dce000(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        FUN_140011500(*matcher->target, slot);
    return 1;
}
}   // namespace f4m_140dce000

// @f4 0x140dce040
namespace f4m_140dce040 {
void FUN_1400115b0(void* apArg1);

int FUN_140dce040(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    FUN_1400115b0(apArg1);
    return 1;
}
}   // namespace f4m_140dce040

// @f4 0x140dce0e0
namespace f4m_140dce0e0 {
struct StackObj40
{
    int m0; // +0x0
    int m4; // +0x4
};

struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    int m18; // +0x18
    int8_t pad1c[0x4];
    void* m20; // +0x20
};

struct Object2
{
    Object3* m0; // +0x0
    int FUN_140dce0e0(Object* apArg2);
};

struct Object3
{
    void* m0; // +0x0
    Object4* m8; // +0x8
};

struct Object4
{
    void* m0; // +0x0
};

extern void* DAT_145ac64f0;
void FUN_140d5b120(void*, void*, void*, int, unsigned char);
void FUN_140e6f680(void*, int) throw();
void FUN_140e79aa0(void*, void*);

int Object2::FUN_140dce0e0(Object* apArg2)
{
    StackObj40 tmp;
    Object3* __restrict value2 = this->m0;
    if (apArg2->m0)
    {
        void* value = this->m0;
        FUN_140d5b120(DAT_145ac64f0, this->m0->m0, apArg2->m0, apArg2->m18, 0);
        value2 = (Object3*)value;
    }
    int value3;
    value3 = apArg2->m18;
    Object4* value4;
    value4 = value2->m8;
    tmp.m0 = 2;
    tmp.m4 = value3;
    FUN_140e79aa0(value4->m0, &tmp);
    FUN_140e6f680(apArg2->m20, 0);
    return 1;
}
}   // namespace f4m_140dce0e0

// @f4 0x140dce170
namespace f4m_140dce170 {
// Visitor step: passes the captured byte value to the visited object's +0x20 member; always continues.
// src: reasoned name unknown; kept as the placeholder.

struct VisitedObject140dce170 {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
};

void FUN_140e6f680(void* target, uint8_t value);

struct Visitor140dce170 {
    uint8_t** value;

    uint32_t FUN_140dce170(VisitedObject140dce170* object);
};

uint32_t Visitor140dce170::FUN_140dce170(VisitedObject140dce170* object)
{
    FUN_140e6f680(object->unk20, **value);
    return 1;
}
}   // namespace f4m_140dce170

// @f4 0x140dce1b0
namespace f4m_140dce1b0 {
struct EventTarget;
void FUN_140e6f5d0(EventTarget* target);

struct EventData
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    EventTarget* target;
};

struct EventSink
{
    uint32_t FUN_140dce1b0(const EventData* event);
};

// Forwards the event's target and always reports 1 back to the caller.
uint32_t EventSink::FUN_140dce1b0(const EventData* event)
{
    FUN_140e6f5d0(event->target);
    return 1;
}
}   // namespace f4m_140dce1b0

// @f4 0x140dce1e0
namespace f4m_140dce1e0 {
struct Source
{
    uint8_t unknown000[0x20];
    void* unknown020;
};

void FUN_140e6f680(void* object, uint8_t flag);

int FUN_140dce1e0(void* object, Source* source)
{
    FUN_140e6f680(source->unknown020, 1);
    return 1;
}
}   // namespace f4m_140dce1e0

// @f4 0x140dce250
namespace f4m_140dce250 {
void FUN_140dbb0d0(char*, uint32_t, uint8_t, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_140dce250(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    char* value2 = *reinterpret_cast<char**>(arg1);
    uint8_t value3 = *reinterpret_cast<uint8_t*>(value1);
    uint8_t value4 = *reinterpret_cast<uint8_t*>((value2 + 0x1A));
    if (value4 == value3) {
        char* value5 = *reinterpret_cast<char**>((arg0 + 0x8));
        uint32_t value6 = *reinterpret_cast<uint32_t*>((arg1 + 0x18));
        char* value7 = *reinterpret_cast<char**>(value5);
        FUN_140dbb0d0(value7, value6, value3, value2);
    }
    return 1;
}
}   // namespace f4m_140dce250

// @f4 0x140dce2b0
namespace f4m_140dce2b0 {
void FUN_140d5b220(char*, char*, char*, uint32_t);
extern char* DAT_145ac64f0;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_140dce2b0(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    char* value2 = *reinterpret_cast<char**>(arg1);
    uint8_t value3 = *reinterpret_cast<uint8_t*>(value1);
    uint8_t value4 = *reinterpret_cast<uint8_t*>((value2 + 0x1A));
    if (value4 == value3) {
        char* value5 = *reinterpret_cast<char**>((arg0 + 0x8));
        uint32_t value6 = *reinterpret_cast<uint32_t*>((arg1 + 0x18));
        char* value7 = DAT_145ac64f0;
        char* value8 = *reinterpret_cast<char**>(value5);
        FUN_140d5b220(value7, value8, value2, value6);
    }
    return 1;
}
}   // namespace f4m_140dce2b0

// @f4 0x140dce300
namespace f4m_140dce300 {
void FUN_1408422f0(char*, float);
extern float DAT_145b5b6d0;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_140dce300(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>((arg1 + 0x20));
    char* value2 = *reinterpret_cast<char**>((value1 + 0x20));
    if (value2 != 0) {
        float value3 = DAT_145b5b6d0;
        FUN_1408422f0(value2, value3);
    }
    return 1;
}
}   // namespace f4m_140dce300

// @f4 0x140dce350
namespace f4m_140dce350 {
class TESForm
{
public:
    char pad00[0x1A];
    uint8_t formType;           // 0x1A
};

// The actor's inventory-change listener interface (slot 6 takes the signed count).
class ItemCountSink_140dce350
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void OnItemCount(uint32_t type, TESForm* item, float count);    // 0x30
};

class Owner_140dce350
{
public:
    char pad00[0x58];
    ItemCountSink_140dce350 sink;       // 0x58
};

extern float DAT_142c48d60;     // 1.0
extern float DAT_142c4b1f0;     // -1.0

// Visitor over inventory items: reports each type-0x62 entry's count, negated when removing.
struct CountVisitor_140dce350
{
    int FUN_140dce350(TESForm* item, uint32_t count);

    Owner_140dce350* owner;     // 0x00
    bool* adding;               // 0x08
};

int CountVisitor_140dce350::FUN_140dce350(TESForm* item, uint32_t count)
{
    if (item && item->formType == 0x62 && count)
    {
        float sign = *adding ? DAT_142c48d60 : DAT_142c4b1f0;
        owner->sink.OnItemCount(1, item, (float)count * sign);
    }
    return 1;
}
}   // namespace f4m_140dce350

// @f4 0x140dce3e0
namespace f4m_140dce3e0 {
extern "C" {
    extern float DAT_142c48d60;
    extern float DAT_142c4b1f0;
}

struct FUN_140ca7ca0_Inner {
    uint8_t unk00[0x58];
};

struct FUN_140ca7ca0_Outer {
    FUN_140ca7ca0_Inner* inner;
    uint8_t* flag;
};

struct FUN_140ca7ca0_Target {
    uint8_t unk00[0x1a];
    uint8_t type;
};

typedef void (*FUN_140ca7ca0_VFunc)(void*, int, FUN_140ca7ca0_Target*, float);

extern "C" int32_t FUN_140dce3e0(FUN_140ca7ca0_Outer* self, FUN_140ca7ca0_Target* target, uint32_t count)
{
    if (target != nullptr && target->type == 0x62 && count != 0) {
        float scale;
        if (*self->flag != 0) {
            scale = DAT_142c48d60;
        } else {
            scale = DAT_142c4b1f0;
        }
        FUN_140ca7ca0_Inner* inner = self->inner;
        void** vtable = *reinterpret_cast<void***>(reinterpret_cast<uint8_t*>(inner) + 0x58);
        FUN_140ca7ca0_VFunc func = reinterpret_cast<FUN_140ca7ca0_VFunc>(vtable[6]);
        float value = static_cast<float>(static_cast<int64_t>(count)) * scale;
        func(reinterpret_cast<uint8_t*>(inner) + 0x58, 1, target, value);
    }
    return 1;
}
}   // namespace f4m_140dce3e0

// @f4 0x140dce500
namespace f4m_140dce500 {
void FUN_140dde860(void*, void*);

int FUN_140dce500(void* apArg1, void* apArg2)
{
    FUN_140dde860(apArg2, *(void**)apArg1);
    return 1;
}
}   // namespace f4m_140dce500

// @f4 0x140dce550
namespace f4m_140dce550 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual void s15();
    virtual void s16();
    virtual void s17();
    virtual void s18();
    virtual void s19();
    virtual void s20();
    virtual void s21();
    virtual void s22();
    virtual void s23();
    virtual void s24();
    virtual void s25();
    virtual void s26();
    virtual void s27();
    virtual void s28();
    virtual void s29();
    virtual void s30();
    virtual void s31();
    virtual void s32();
    virtual void s33();
    virtual void s34();
    virtual void s35();
    virtual void s36();
    virtual void s37();
    virtual void s38();
    virtual void s39();
    virtual void s40();
    virtual void s41();
    virtual void s42();
    virtual void s43();
    virtual void s44();
    virtual void s45();
    virtual void s46();
    virtual void s47();
    virtual unsigned char s48(__int64, __int64, int);
};
struct vc1 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual void s15();
    virtual void s16();
    virtual void s17();
    virtual void s18();
    virtual void s19();
    virtual void s20();
    virtual void s21();
    virtual void s22();
    virtual void s23();
    virtual void s24();
    virtual void s25();
    virtual void s26();
    virtual void s27();
    virtual void s28();
    virtual void s29();
    virtual void s30();
    virtual void s31();
    virtual void s32();
    virtual void s33();
    virtual void s34();
    virtual void s35();
    virtual void s36();
    virtual void s37();
    virtual void s38();
    virtual void s39();
    virtual void s40();
    virtual void s41();
    virtual void s42();
    virtual void s43();
    virtual void s44();
    virtual void s45();
    virtual void s46();
    virtual void s47();
    virtual void s48();
    virtual void s49();
    virtual void s50();
    virtual void s51();
    virtual void s52();
    virtual void s53();
    virtual void s54();
    virtual void s55();
    virtual void s56();
    virtual void s57();
    virtual void s58();
    virtual void s59();
    virtual void s60();
    virtual void s61();
    virtual void s62();
    virtual void s63();
    virtual void s64();
    virtual void s65();
    virtual void s66();
    virtual void s67();
    virtual void s68();
    virtual void s69();
    virtual void s70();
    virtual void s71();
    virtual void s72();
    virtual void s73();
    virtual void s74();
    virtual void s75();
    virtual void s76();
    virtual void s77();
    virtual void s78();
    virtual void s79();
    virtual void s80();
    virtual void s81();
    virtual void s82();
    virtual void s83();
    virtual void s84();
    virtual void s85();
    virtual void s86();
    virtual void s87();
    virtual void s88();
    virtual void s89();
    virtual void s90();
    virtual void s91();
    virtual void s92();
    virtual void s93();
    virtual void s94();
    virtual void s95();
    virtual void s96();
    virtual void s97();
    virtual void s98();
    virtual void s99();
    virtual void s100();
    virtual void s101();
    virtual void s102();
    virtual void s103();
    virtual void s104();
    virtual void s105();
    virtual void s106();
    virtual void s107();
    virtual void s108();
    virtual void s109();
    virtual void s110();
    virtual void s111();
    virtual void s112();
    virtual unsigned char s113();
};
static inline void Help_1()
{
    ;
}

static __forceinline void Help_2(unsigned int& v1044, unsigned int& v1004)
{
    Help_1();
    v1044 = (int)(v1004);
}

__forceinline void Help_3(__int64& v1005, __int64& a0, __int64& v1006, __int64& a1)
{
    v1005 = (__int64)(*(__int64*)((char*)((__int64)(a0))));
    v1006 = (__int64)(*(__int64*)((char*)((__int64)(a1)) + 8));
}

static __forceinline bool Cond_1(__int64 v1008)
{
    return v1008 == (__int64)0;
}


int FUN_140dce550(__int64 a0, __int64 a1)
{
    unsigned int v1004;
    __int64 v1005;
    __int64 v1006;
    
    __int64 v1008;
    __int64 v1009;
    __int64 v1010;
    __int64 v1011;
    unsigned char v1017;
    __int64 v1026;
    unsigned char v1032;
    __int64 v1041;
    unsigned int v1044;
    v1004 = (unsigned int)((int)1);
    if ((__int64)(a1) == (__int64)0) goto L140dce5c9;
    Help_3(v1005, a0, v1006, a1);
    unsigned int v1007;
    v1007 = (unsigned int)(*(int*)((char*)((__int64)(a1))));
    *(__int64*)((char*)(v1005)) = (__int64)(v1006);
    v1008 = (__int64)(*(__int64*)((char*)(v1005) + 8));
    if (v1008 == (__int64)0) goto L140dce58b;
    v1007 = (unsigned int)((v1007 < v1004) ? v1004 : v1007);
    *(int*)((char*)(v1008) + 32) = (int)(v1007);
    L140dce58b:;
    v1009 = (__int64)(*(__int64*)((char*)((__int64)(a0))));
    v1010 = (__int64)((*(__int64*)((char*)((__int64)(a0)) + 8)));
    v1011 = (__int64)(*(__int64*)((char*)(v1009)));
    if (v1011 == (__int64)0) goto L140dce5bf;
    (*(__int64*)((char*)(v1011)));
    v1017 = (unsigned char)((vc0*)(v1011))->s48((__int64)((__int64)(a1)), (__int64)(v1005), (int)((int)(v1007)));
    if (v1017 == (unsigned char)0) goto L140dce5bf;
    v1026 = (__int64)(*(__int64*)((char*)(v1009)));
    (*(__int64*)((char*)(v1026)));
    v1032 = (unsigned char)((vc1*)(v1026))->s113();
    if (v1032 == (unsigned char)0) goto L140dce5bf;
    v1041 = (__int64)(*(__int64*)((char*)(v1009)));
    *(__int64*)((char*)(v1010)) = (__int64)(v1041);
    v1004 = (unsigned int)((unsigned int)0);
    
    L140dce5bf:;
    L140dce5c9:;
    v1044 = (unsigned int)(v1004);
    return (int)((int)(v1044));
}
}   // namespace f4m_140dce550

// @f4 0x140dce660
namespace f4m_140dce660 {
void FUN_140dfd140(char*, char*, uint32_t, uint32_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_140dce660(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    char* value2 = *reinterpret_cast<char**>((arg1 + 0x20));
    char* value3 = *reinterpret_cast<char**>(value1);
    char* value4 = *reinterpret_cast<char**>(value3);
    char* value5 = *reinterpret_cast<char**>((value4 + 0xE0));
    char* value6 = *reinterpret_cast<char**>((value2 + 0x10));
    if (value6 == value5) {
        char* value7 = *reinterpret_cast<char**>((value1 + 0x8));
        uint32_t value8 = *reinterpret_cast<uint32_t*>((arg1 + 0x18));
        char* value9 = *reinterpret_cast<char**>(value7);
        char* result10 = (*reinterpret_cast<char* (***)(char*)>(value7))[162](value7);
        char* value11 = *reinterpret_cast<char**>((value1 + 0x8));
        FUN_140dfd140(value11, result10, value8, 0);
    }
    return 1;
}
}   // namespace f4m_140dce660

// @f4 0x140dce780
namespace f4m_140dce780 {
extern "C" bool FUN_1401a6c20(void*, int);
extern "C" int FUN_1404010b0(void*, void*);
int FUN_140dce780(void** self, void* arg2) {
    if (FUN_1401a6c20(arg2, 0)) {
        return FUN_1404010b0(*self, arg2);
    }
    return 1;
}
}   // namespace f4m_140dce780

// @f4 0x140dce7e0
namespace f4m_140dce7e0 {
struct Object;
struct Type1_0;
struct Arg1;
struct Type3_20;
struct Type4_0;
struct Type5_8;
class Type6_10;

struct Object
{
	Type1_0* p0;
};

struct Type1_0
{
	Type4_0* p0;
	Type5_8* p8;
	Type6_10* p10;
};

struct Arg1
{
	char pad00[0x18];
	unsigned int u18;
	char pad1c[0x4];
	Type3_20* p20;
};

struct Type3_20
{
	char pad00[0x10];
	unsigned __int64 u10;
	unsigned int u18;
};

struct Type4_0
{
	unsigned __int64 u0;
};

struct Type5_8
{
	unsigned int u0;
};

class Type6_10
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
	virtual void V124();
	virtual void V125();
	virtual void V126();
	virtual void V127();
	virtual void V128();
	virtual void V129();
	virtual void V130();
	virtual void V131();
	virtual void V132();
	virtual void V133();
	virtual void V134();
	virtual void V135();
	virtual void V136();
	virtual void V137();
	virtual void V138();
	virtual void V139();
	virtual void V140();
	virtual void V141();
	virtual void V142();
	virtual void V143();
	virtual void V144();
	virtual void V145();
	virtual void V146();
	virtual void V147();
	virtual void V148();
	virtual void V149();
	virtual void V150();
	virtual void V151();
	virtual void V152();
	virtual void V153();
	virtual void V154();
	virtual void V155();
	virtual void V156();
	virtual void V157();
	virtual void V158();
	virtual void V159();
	virtual void V160();
	virtual void V161();
	virtual unsigned __int64 V162(Arg1*, unsigned int, Type3_20*);
};

void FUN_140dfd140(Type6_10*, unsigned __int64, unsigned int, unsigned int);

unsigned int FUN_140dce7e0(Object* apThis, Arg1* apArg1)
{
	Type3_20* v0 = apArg1->p20;
	Type1_0* v1 = apThis->p0;
	if (v0->u10 == v1->p0->u0)
	{
	unsigned int v2 = v0->u18 < v1->p8->u0 ? v0->u18 : v1->p8->u0;
	v0->u18 = v2;
	v1->p8->u0 = v1->p8->u0 - v2;
	unsigned int v3 = apArg1->u18;
	unsigned __int64 r0 = v1->p10->V162(apArg1, v2, v0);
	FUN_140dfd140(v1->p10, r0, v3, 0);
	}
	return 1;
}
}   // namespace f4m_140dce7e0

// @f4 0x140dce8e0
namespace f4m_140dce8e0 {
extern "C" {
    void FUN_140e6f680(void* param_rcx, uint32_t param_edx);
}

int32_t FUN_140dce8e0(void* param_rcx, void* param_rdx)
{
    void* param_rcx_ptr = *(void**)((uint8_t*)param_rdx + 0x20);
    FUN_140e6f680(param_rcx_ptr, 0);
    return 1;
}
}   // namespace f4m_140dce8e0

// @f4 0x140dce970
namespace f4m_140dce970 {
extern "C" bool FUN_1401a6c20(void*, int);
extern "C" int FUN_140de5c60(void*, void*);
int FUN_140dce970(void** self, void* arg2) {
    if (FUN_1401a6c20(arg2, 0)) {
        return FUN_140de5c60(*self, arg2);
    }
    return 1;
}
}   // namespace f4m_140dce970

// @f4 0x140dcea50
namespace f4m_140dcea50 {
namespace BSContainer {
    enum ForEachResult {
        kStop = 0,
        kContinue = 1
    };
}

class BGSInventoryItem;

class FindObjRefIDFunctor {
public:
    void* pTargetObject;
    uint32_t uiRefID;
    bool bFound;

    BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem);
};

struct ContainerObject {
    int32_t iCount;
    void* pObj;
};

struct InventoryStack {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t uiCount;
};

class BGSInventoryItem {
public:
    void* pObject;
    InventoryStack* spStackData;

    void Set(uint32_t auiCount, void* apObj) {
        pObject = apObj;
        if (spStackData) {
            if (auiCount < 1) {
                auiCount = 1;
            }
            spStackData->uiCount = auiCount;
        }
    }

    template <class T>
    BSContainer::ForEachResult ForEachExtraList(T& arFunctor) const;
};

inline BSContainer::ForEachResult FindObjRefIDFunctor::operator()(const BGSInventoryItem& arItem)
{
    if (arItem.pObject == pTargetObject) {
        if (uiRefID != 0) {
            arItem.ForEachExtraList(*this);
        } else {
            bFound = true;
        }
    }
    return bFound ? BSContainer::kStop : BSContainer::kContinue;
}

struct FindObjRefIDLambda {
    BGSInventoryItem* pItem;
    FindObjRefIDFunctor* pFunctor;

    BSContainer::ForEachResult FUN_140dcea50(ContainerObject* apContObj) const;
};

BSContainer::ForEachResult FindObjRefIDLambda::FUN_140dcea50(ContainerObject* apContObj) const
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    if (apContObj) {
        pItem->Set(static_cast<uint32_t>(apContObj->iCount), apContObj->pObj);
        eResult = (*pFunctor)(*pItem);
    }

    return eResult;
}
}   // namespace f4m_140dcea50

// @f4 0x140dceb10
namespace f4m_140dceb10 {
void FUN_140d5b120(char*, char*, char*, uint32_t, uint8_t);
extern char* DAT_145ac64f0;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_140dceb10(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>(arg1);
    char* value2 = *reinterpret_cast<char**>(arg0);
    if (value1 != 0) {
        char* value3 = *reinterpret_cast<char**>((value2 + 0x8));
        uint32_t value4 = *reinterpret_cast<uint32_t*>((arg1 + 0x18));
        char* value5 = *reinterpret_cast<char**>(value2);
        uint8_t value6 = *reinterpret_cast<uint8_t*>(value3);
        char* value7 = DAT_145ac64f0;
        FUN_140d5b120(value7, value5, value1, value4, value6);
    }
    return 1;
}
}   // namespace f4m_140dceb10

// @f4 0x140dceb90
namespace f4m_140dceb90 {
// src: reasoned names based on the equipped weapon and actor operations.
struct WeaponClassification
{
    uintptr_t unknown00;
    uintptr_t unknown08;
    uintptr_t unknown10;
    uintptr_t unknown18;
    uintptr_t unknown20;
    uintptr_t unknown28;
    uintptr_t unknown30;
    unsigned weaponType;
};

struct BGSEquipIndex
{
    unsigned index;
};

struct EquippedWeapon
{
    const void* object;
    const void* instanceData;
    const void* equippedData;
    BGSEquipIndex equipIndex;
    unsigned stackID;
    const WeaponClassification* classification;
};

class Actor;
class BipedAnimPointer;

struct ActorDispatch
{
    enum Slot
    {
        GetCurrentBiped = 162,
        DetachArrow = 237
    };

    typedef void (*Entry)();
    typedef const BipedAnimPointer& (*GetCurrentBipedFn)(const Actor*);
    typedef void (*DetachArrowFn)(Actor*, const BipedAnimPointer&, BGSEquipIndex);

    Entry entries[DetachArrow + 1];
};

class Actor
{
public:
    const ActorDispatch* dispatch;
};

struct VisitEquippedWeapon
{
    bool& hasMeleeWeapon;
    Actor*& actor;

    int operator()(const EquippedWeapon& arEquippedWeapon) const;
};

// src: PC_PDB_2019 0x140dceb90
int VisitEquippedWeapon::operator()(const EquippedWeapon& arEquippedWeapon) const
{
    bool& hasMeleeWeapon = this->hasMeleeWeapon;
    const unsigned weaponType = arEquippedWeapon.classification->weaponType;
    hasMeleeWeapon = hasMeleeWeapon || weaponType - 1 <= 5;

    if (weaponType != 0)
    {
        const BGSEquipIndex equipIndex = arEquippedWeapon.equipIndex;
        Actor*& equippedActor = actor;
        if (weaponType - 9 <= 2)
        {
            const ActorDispatch& dispatch = *equippedActor->dispatch;
            reinterpret_cast<ActorDispatch::DetachArrowFn>(
                dispatch.entries[ActorDispatch::DetachArrow])(
                    equippedActor,
                    reinterpret_cast<ActorDispatch::GetCurrentBipedFn>(
                        dispatch.entries[ActorDispatch::GetCurrentBiped])(equippedActor),
                    equipIndex);
        }
    }
    return 1;
}
}   // namespace f4m_140dceb90

// @f4 0x140dcec50
namespace f4m_140dcec50 {
class Actor;
class EquippedItemData;
class TESObjectWEAP;
class TBO_InstanceData;

// src: PC_PDB_2019 0x140d5b120
class BGSEquipIndex
{
public:
    uint32_t value;
};

// src: reasoned layout of an equipped weapon and its instance data
class EquippedItem
{
public:
    const TESObjectWEAP* weapon;
    TBO_InstanceData* instanceData;
    EquippedItemData* equippedData;
    BGSEquipIndex equipIndex;
};

// src: PC_PDB_2019 0x140d5b120
class TaskQueueInterface
{
public:
    void QueueReparentWeapon(Actor* actor, const TESObjectWEAP* weapon, BGSEquipIndex equipIndex,
                             bool firstPerson);
};

extern TaskQueueInterface* DAT_145ac64f0;

// src: reasoned result of visiting one equipped item
namespace BSContainer
{
enum ForEachResult
{
    kStop,
    kContinue
};
}

class lambda_b991f485a86890ff344c9059e3e9c16e
{
public:
    BSContainer::ForEachResult operator()(const EquippedItem& arEquippedItem) const;

private:
    Actor* const* actor;
};

// src: PC_PDB_2019 0x140dcec50
BSContainer::ForEachResult
lambda_b991f485a86890ff344c9059e3e9c16e::operator()(const EquippedItem& arEquippedItem) const
{
    const TESObjectWEAP* weapon = arEquippedItem.weapon;
    if (weapon)
    {
        struct ReparentRequest
        {
            Actor* actor;
            const TESObjectWEAP* weapon;
            BGSEquipIndex index;
        };
        const ReparentRequest request = { *actor, weapon, arEquippedItem.equipIndex };
        DAT_145ac64f0->QueueReparentWeapon(request.actor, request.weapon, request.index, false);
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_140dcec50

// @f4 0x140dcecf0
namespace f4m_140dcecf0 {
struct Owner;

// src: reasoned name
struct Item {
    char unknown000[0x18];
    uint32_t id;
};

void FUN_140d979b0(Owner* owner, uint32_t id);

// Hands each item's id to the captured owner; always continues.
int FUN_140dcecf0(Owner*** capture, const Item* item)
{
    FUN_140d979b0(**capture, item->id);
    return 1;
}
}   // namespace f4m_140dcecf0

// @f4 0x140dced40
namespace f4m_140dced40 {
struct Sub_140dced40
{
    virtual void Slot0();
    virtual void Slot1();
};

struct Inner_140dced40
{
    char pad[0x58];
    Sub_140dced40 sub;
};

struct Kind_140dced40
{
    int type;
};

struct Target_140dced40
{
    char pad[0x16c];
    uint32_t flags;
    int type;
    inline bool IsBit1() const { return (flags >> 1) & 1; }
};

struct Owner_140dced40
{
    Kind_140dced40* kind;
    Inner_140dced40** target;

    int FUN_140dced40(Target_140dced40* obj);
};

int Owner_140dced40::FUN_140dced40(Target_140dced40* obj)
{
    if (obj)
    {
        int t = kind->type;
        if (t == 10 || obj->type == t)
        {
            if (!obj->IsBit1())
                (*target)->sub.Slot1();
        }
    }
    return 1;
}
}   // namespace f4m_140dced40

// @f4 0x140dceda0
namespace f4m_140dceda0 {
struct Context;

// src: reasoned name
struct Object {
    char unknown000[0x18];
    uint32_t kind;
};

struct Pair {
    void* unknown000;
    Object* object;
};

void FUN_140f5de90(Object* object);

// Handles objects of kind 4; always continues.
int FUN_140dceda0(Context* context, const Pair* pair)
{
    Object* object = pair->object;
    if (object->kind == 4)
        FUN_140f5de90(object);
    return 1;
}
}   // namespace f4m_140dceda0

// @f4 0x140dcede0
namespace f4m_140dcede0 {
uint8_t FUN_140fc91c0(char*);
uint32_t FUN_140dcc830(char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_140dcede0(char* arg0, char* arg1)
{
    uint8_t result1 = FUN_140fc91c0(arg1);
    if (result1 != 0) {
        char* value2 = *reinterpret_cast<char**>(arg0);
        return FUN_140dcc830(value2, arg1);
    }
    return 1;
}
}   // namespace f4m_140dcede0

// @f4 0x140dcee40
namespace f4m_140dcee40 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct ReferenceHolder
{
    TESObjectREFR* reference;
};

struct Source
{
    ReferenceHolder* referenceHolder;
};

struct MuzzleFlash
{
    void Update(float delta, TESObjectREFR* reference);
};

struct FlashHolder
{
    uint8_t unknown000[0x28];
    MuzzleFlash* flash;
};

struct Actor
{
    uint8_t unknown000[0x20];
    FlashHolder* holder;
};

class VATS
{
public:
    uint8_t unknown000[0x40];
    uint32_t unknown040;
    uint8_t unknown044[0x4c];
    TESObjectREFR* target;

    float GetUpdateMult(const TESObjectREFR* reference) const;
};

extern VATS* DAT_1458e2a30;
extern const float DAT_145b5b6d0;

int FUN_140dcee40(Source* source, Actor* actor)
{
    FlashHolder* holder = actor->holder;
    MuzzleFlash* flash = holder->flash;
    if (flash != NULL)
    {
        ReferenceHolder* referenceHolder = source->referenceHolder;
        VATS* vats = DAT_1458e2a30;
        float delta = DAT_145b5b6d0;
        if (vats->unknown040 == 1 && referenceHolder->reference == vats->target)
            delta = delta * vats->GetUpdateMult(referenceHolder->reference);
        flash->Update(delta, referenceHolder->reference);
    }
    return 1;
}
}   // namespace f4m_140dcee40

// @f4 0x140dcef30
namespace f4m_140dcef30 {
uint8_t FUN_1401a6c20(char*, uint32_t);
uint32_t FUN_140ca7130(char*, char*, uint32_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_140dcef30(char* arg0, char* arg1, uint32_t arg2)
{
    uint8_t result1 = FUN_1401a6c20(arg1, 0);
    if (result1 != 0) {
        char* value2 = *reinterpret_cast<char**>(arg0);
        uint32_t value3 = arg2 | 0xffffffff;
        return FUN_140ca7130(value2, arg1, value3);
    }
    return 1;
}
}   // namespace f4m_140dcef30

// @f4 0x140dcef90
namespace f4m_140dcef90 {
extern "C" bool FUN_1401a6c20(void*, int);
extern "C" int FUN_140de6400(void*, void*);
int FUN_140dcef90(void** self, void* arg2) {
    if (FUN_1401a6c20(arg2, 0)) {
        return FUN_140de6400(*self, arg2);
    }
    return 1;
}
}   // namespace f4m_140dcef90

// @f4 0x140dceff0
namespace f4m_140dceff0 {
extern "C" bool FUN_1401a6c20(void*, int);
extern "C" int FUN_140dcd5c0(void*, void*);
int FUN_140dceff0(void** self, void* arg2) {
    if (FUN_1401a6c20(arg2, 0)) {
        return FUN_140dcd5c0(*self, arg2);
    }
    return 1;
}
}   // namespace f4m_140dceff0
