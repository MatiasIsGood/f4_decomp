// src/f4staging/f4blk_141320000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stddef.h>
#include <stdint.h>

// @f4 0x141320610
namespace f4m_141320610 {
struct DiagnosticText
{
    void* data;
};

struct ScriptDiagnosticRecord
{
    void* value;
    void* script;
    void* attachedObject;
};

struct ScriptDiagnosticContext
{
    ScriptDiagnosticRecord* record;
    const char** kind;
    void* memberName;
};

extern void FUN_141b41ca0(DiagnosticText* text);
extern const char* FUN_141b41fe0(const void* text);
extern void FUN_141b41e60(DiagnosticText* text);
extern void FUN_141b41e70(void* output, const char* text);
extern int FormatTextBuffer(char* buffer, size_t capacity, const char* format, ...);

// src: STRING "cannot be bound because an array could not be created".
void FormatScriptArrayCreationBindingError(ScriptDiagnosticContext* context, void* output)
{
    DiagnosticText attachedName;
    FUN_141b41ca0(&attachedName);
    typedef void* (*GetDescriptionService)(void*);
    void* object = context->record->attachedObject;
    void* service = ((GetDescriptionService)(*static_cast<void***>(object))[51])(object);
    typedef void (*DescribeValue)(void*, void*, DiagnosticText*);
    ((DescribeValue)(*static_cast<void***>(service))[15])(
        service, context->record->value, &attachedName);
    const char* attached = FUN_141b41fe0(&attachedName);
    const char* script = FUN_141b41fe0(
        static_cast<char*>(context->record->script) + 0x10);
    const char* member = FUN_141b41fe0(context->memberName);
    char buffer[512];
    FormatTextBuffer(buffer, 512,
        "%s %s on script %s attached to %s cannot be bound because an array could not be created",
        *context->kind, member, script, attached);
    FUN_141b41e70(output, buffer);
    FUN_141b41e60(&attachedName);
}
}   // namespace f4m_141320610

// @f4 0x141320710
namespace f4m_141320710 {
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...) throw();
extern const char DAT_142d8fa00[];

class BSFixedString
{
public:
    BSFixedString& operator=(const char* string) throw();
    const char* data;
};

struct Name_141320710
{
    const char* data;
};
typedef Name_141320710 Name_FUN_141b41e60;
Name_FUN_141b41e60* FUN_141b41ca0(Name_FUN_141b41e60* self) throw();
void FUN_141b41e60(Name_FUN_141b41e60* self) throw();
const char* FUN_141b41fe0(const void* name) throw();

struct Key_141320710;

class Resolver_141320710
{
public:
    virtual void r0() throw();
    virtual void r1() throw();
    virtual void r2() throw();
    virtual void r3() throw();
    virtual void r4() throw();
    virtual void r5() throw();
    virtual void r6() throw();
    virtual void r7() throw();
    virtual void r8() throw();
    virtual void r9() throw();
    virtual void r10() throw();
    virtual void r11() throw();
    virtual void r12() throw();
    virtual void r13() throw();
    virtual void r14() throw();
    virtual void Resolve(Key_141320710* key, Name_FUN_141b41e60* out) throw();
};

class Provider_141320710
{
public:
    virtual void p0() throw();
    virtual void p1() throw();
    virtual void p2() throw();
    virtual void p3() throw();
    virtual void p4() throw();
    virtual void p5() throw();
    virtual void p6() throw();
    virtual void p7() throw();
    virtual void p8() throw();
    virtual void p9() throw();
    virtual void p10() throw();
    virtual void p11() throw();
    virtual void p12() throw();
    virtual void p13() throw();
    virtual void p14() throw();
    virtual void p15() throw();
    virtual void p16() throw();
    virtual void p17() throw();
    virtual void p18() throw();
    virtual void p19() throw();
    virtual void p20() throw();
    virtual void p21() throw();
    virtual void p22() throw();
    virtual void p23() throw();
    virtual void p24() throw();
    virtual void p25() throw();
    virtual void p26() throw();
    virtual void p27() throw();
    virtual void p28() throw();
    virtual void p29() throw();
    virtual void p30() throw();
    virtual void p31() throw();
    virtual void p32() throw();
    virtual void p33() throw();
    virtual void p34() throw();
    virtual void p35() throw();
    virtual void p36() throw();
    virtual void p37() throw();
    virtual void p38() throw();
    virtual void p39() throw();
    virtual void p40() throw();
    virtual void p41() throw();
    virtual void p42() throw();
    virtual void p43() throw();
    virtual void p44() throw();
    virtual void p45() throw();
    virtual void p46() throw();
    virtual void p47() throw();
    virtual void p48() throw();
    virtual void p49() throw();
    virtual void p50() throw();
    virtual Resolver_141320710* GetResolver() throw();
};


struct Entry_141320710
{
    Key_141320710* key;
    char* inner;
    Provider_141320710* provider;
};

struct Owner_141320710
{
    Entry_141320710* entry;     // 0x00
    void** extra;               // 0x08
    void* name;                 // 0x10

    void FUN_141320710(BSFixedString* out);
};

void Owner_141320710::FUN_141320710(BSFixedString* out)
{
    Name_FUN_141b41e60 temp;
    FUN_141b41ca0(&temp);
    Resolver_141320710* resolver = entry->provider->GetResolver();
    resolver->Resolve(entry->key, &temp);
    const char* a = FUN_141b41fe0(&temp);
    const char* b = FUN_141b41fe0(entry->inner + 0x10);
    const char* c = FUN_141b41fe0(name);
    char buffer[0x200];
    FormatTextBuffer(buffer, 0x200, DAT_142d8fa00, *extra, c, b, a);
    *out = buffer;
    FUN_141b41e60(&temp);
}
}   // namespace f4m_141320710

// @f4 0x141320820
namespace f4m_141320820 {
typedef void (*StoredCallback1)(uint64_t, uint64_t, uint64_t);
extern uint8_t DAT_142d8fa70[];
void FUN_141b41ca0(uint64_t);
uint64_t FUN_141b41fe0(uint64_t);
void FUN_1400431d0(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);
void FUN_141b41e70(uint64_t, uint64_t);
void FUN_141b41e60(uint64_t);

void FUN_141320820(uint64_t *argument1,uint64_t argument2)

{
  uint64_t value1;
  uint64_t value2;
  uint64_t value3;
  uint64_t value4;
  uint8_t auStackX_8 [8];
  uint8_t value5 [512];
  
  FUN_141b41ca0((uint64_t)(auStackX_8));
  (*reinterpret_cast<const StoredCallback1*>((*(int64_t *)*argument1 + 0x78)))((uint64_t)((int64_t *)*argument1), (uint64_t)(*(uint64_t *)argument1[1]), (uint64_t)(auStackX_8));
  value1 = FUN_141b41fe0((uint64_t)(argument1[4]));
  value2 = FUN_141b41fe0((uint64_t)(auStackX_8));
  value3 = FUN_141b41fe0((uint64_t)(*(int64_t *)(argument1[1] + 8) + 0x10));
  value4 = FUN_141b41fe0((uint64_t)(argument1[3]));
  FUN_1400431d0((uint64_t)(value5),(uint64_t)(0x200),(uint64_t)(DAT_142d8fa70),(uint64_t)(*(uint64_t *)argument1[2]),(uint64_t)(value4),(uint64_t)(value3),(uint64_t)(value2),(uint64_t)(value1));
  FUN_141b41e70((uint64_t)(argument2),(uint64_t)(value5));
  FUN_141b41e60((uint64_t)(auStackX_8));
  return;
}
}   // namespace f4m_141320820

// @f4 0x141320940
namespace f4m_141320940 {
typedef void (*StoredCallback1)(uint64_t, uint64_t, uint64_t);
typedef void (*StoredCallback2)(uint64_t, uint64_t, uint64_t);
extern uint8_t DAT_142d8fae0[];
void FUN_141b41ca0(uint64_t);
uint64_t FUN_141b41fe0(uint64_t);
void FUN_1400431d0(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);
void FUN_141b41e70(uint64_t, uint64_t);
void FUN_141b41e60(uint64_t);

void FUN_141320940(uint64_t *argument1,uint64_t argument2)

{
  uint64_t value1;
  uint64_t value2;
  uint64_t value3;
  uint64_t value4;
  uint8_t auStackX_8 [8];
  uint8_t auStackX_18 [8];
  uint8_t value5 [512];
  
  FUN_141b41ca0((uint64_t)(auStackX_18));
  (*reinterpret_cast<const StoredCallback1*>((*(int64_t *)*argument1 + 0x78)))((uint64_t)((int64_t *)*argument1), (uint64_t)(*(uint64_t *)argument1[1]), (uint64_t)(auStackX_18));
  FUN_141b41ca0((uint64_t)(auStackX_8));
  (*reinterpret_cast<const StoredCallback2*>((*(int64_t *)*argument1 + 0x78)))((uint64_t)((int64_t *)*argument1), (uint64_t)(*(uint64_t *)argument1[2]), (uint64_t)(auStackX_8));
  value1 = FUN_141b41fe0((uint64_t)(auStackX_18));
  value2 = FUN_141b41fe0((uint64_t)(auStackX_8));
  value3 = FUN_141b41fe0((uint64_t)(*(int64_t *)(argument1[2] + 8) + 0x10));
  value4 = FUN_141b41fe0((uint64_t)(argument1[4]));
  FUN_1400431d0((uint64_t)(value5),(uint64_t)(0x200),(uint64_t)(DAT_142d8fae0),(uint64_t)(*(uint64_t *)argument1[3]),(uint64_t)(value4),(uint64_t)(value3),(uint64_t)(value2),(uint64_t)(value1));
  FUN_141b41e70((uint64_t)(argument2),(uint64_t)(value5));
  FUN_141b41e60((uint64_t)(auStackX_8));
  FUN_141b41e60((uint64_t)(auStackX_18));
  return;
}
}   // namespace f4m_141320940

// @f4 0x141320a90
namespace f4m_141320a90 {
extern unsigned char DAT_142d8fe10[];
unsigned char FUN_14131f870(__int64, __int64, __int64, __int64, __int64, __int64);
int FUN_141325950(__int64);
void FUN_141b41ca0(__int64);
void FUN_141b41e60(__int64);
void FUN_1426f0960(__int64);
void FUN_1426f0fb0(__int64, __int64);
void FUN_14270a120(__int64);
void FUN_14270a140(__int64);
void FUN_142719d10(__int64, __int64, __int64, unsigned char);

static __forceinline void postError(void* obj, void* err)
{
    void** vt = *(void***)obj;
    ((void(*)(void*, void*, int))vt[0x1e8 / 8])(obj, err, 1);
}

int FUN_141320a90(__int64 a0, __int64 a1, __int64 a2)
{
    struct { __int64 q[8]; } lframe;
    __int64 v1006;
    __int64 v1007;
    __int64 v1008;
    __int64 v1009;
    __int64 v1010;
    unsigned int v1015;
    __int64 v1024;
    __int64 v1025;
    __int64 v1026;
    __int64 v1027;
    unsigned char v1028;
    __int64 v1029;
    __int64 v1030;
    __int64 v1044;
    __int64 v1045;
    __int64 v1046;
    __int64 v1047;
    __int64 v1048;
    __int64 v1049;
    unsigned char v1054;
    __int64 v1063;
    __int64 v1064;
    __int64 v1065;
    __int64 v1066;
    __int64 v1067;
    __int64 v1068;
    __int64 v1069;
    __int64 v1083;
    __int64 v1097;
    __int64 v1098;
    __int64 v1099;
    __int64 v1100;
    __int64 v1101;
    __int64 v1102;
    __int64 v1103;
    __int64 v1117;
    __int64 v1118;
    __int64 v1119;
    __int64 v1150;
    __int64 v1164;
    __int64 v1178;
    __int64 v1179;
    __int64 v1180;
    __int64 v1181;
    unsigned int v1182;
    unsigned int v1183;
    __int64 v_lh0;
    __int64 v_l24;
    __int64 v_w_rsp;
    v1006 = (__int64)(*(__int64*)((char*)((__int64)(a0))));
    v1007 = (__int64)((__int64)(a0));
    v1008 = (__int64)((__int64)(a2));
    v1009 = (__int64)(*(__int64*)((char*)(v1006)));
    v1010 = (__int64)((__int64)(a1));
    v1015 = (int)FUN_141325950((__int64)(v1009));
    v1024 = (unsigned int)((unsigned int)0);
    v1025 = (unsigned int)(v1015);
    if (v1015 != (unsigned int)(-1)) {
        v1026 = (__int64)(*(__int64*)((char*)(v1007)));
        v1027 = (__int64)((__int64)&v_lh0);
        v1028 = (unsigned char)((unsigned char)1);
        v1029 = (__int64)(*(__int64*)((char*)(v1026)));
        v1030 = (__int64)(v1010);
        FUN_142719d10((__int64)(v1029), (__int64)(v1027), (__int64)(v1030), (unsigned char)(v1028));
        v1044 = (__int64)(*(__int64*)((char*)(v1007) + 24));
        v1045 = (__int64)(*(__int64*)((char*)(v1007) + 16));
        v1046 = (__int64)((__int64)&lframe);
        *(__int64*)((char*)((__int64)&lframe)) = (__int64)(v1024);
        v1047 = (__int64)((__int64)&v_lh0);
        v1048 = (__int64)"Struct variable of property";
        v1049 = (__int64)(v1008);
        *(int*)((char*)((__int64)&lframe)) = (int)((unsigned int)(v1024));
        *(__int64*)((char*)((__int64)&lframe) + 8) = (__int64)(v1024);
        v1054 = (unsigned char)FUN_14131f870((__int64)(v1045), (__int64)(v1049), (__int64)(v1047), (__int64)(v1044), (__int64)(v1048), (__int64)(v1046));
        v1063 = (__int64)(*(__int64*)((char*)(v1007) + 8));
        *(unsigned char*)((char*)(v1063)) = (unsigned char)(v1054);
        v1064 = (__int64)(*(__int64*)((char*)(v1007) + 8));
        if ((unsigned char)*(unsigned char*)((char*)(v1064)) != (unsigned char)(v1024)) {
            v1065 = (__int64)(*(__int64*)((char*)(v1007) + 32));
            v1066 = (__int64)(v1025 + (__int64)2);
            v1067 = (__int64)((__int64)&lframe);
            v1068 = (__int64)(v1066 << (unsigned char)4);
            v1069 = (__int64)(v1068 + (__int64)*(__int64*)((char*)(v1065)));
            FUN_1426f0fb0((__int64)(v1069), (__int64)&lframe);
        }
        v1083 = (__int64)((__int64)&lframe);
        FUN_1426f0960((__int64)(v1083));
    } else {
        v1097 = (__int64)(*(__int64*)((char*)(v1007) + 40));
        v1098 = (__int64)(v1007 + (__int64)16);
        *(__int64*)((char*)((__int64)&lframe) + 48) = (__int64)(v1010);
        *(__int64*)((char*)((__int64)&lframe) + 32) = (__int64)(v1097);
        v1099 = (__int64)(*(__int64*)((char*)(v1007) + 24));
        *(__int64*)((char*)((__int64)&lframe) + 24) = (__int64)(v1098);
        *(__int64*)((char*)((__int64)&lframe) + 40) = (__int64)(v1099);
        v1100 = (__int64)(*(__int64*)((char*)(v1007)));
        *(__int64*)((char*)((__int64)&lframe) + 56) = (__int64)(v1100);
        v1101 = (__int64)(*(__int64*)((char*)(v1098)));
        v1102 = (__int64)((__int64)&lframe);
        v1103 = (__int64)(*(__int64*)((char*)(v1101) + 16));
        FUN_14270a120((__int64)(v1102));
        v1117 = (__int64)((__int64)DAT_142d8fe10);
        *(__int64*)((char*)((__int64)&lframe)) = (__int64)(v1117);
        v1118 = (__int64)((__int64)&lframe + (__int64)24);
        v1119 = (__int64)((__int64)&lframe + (__int64)16);
        *(__int64*)((char*)((__int64)&lframe) + 8) = (__int64)(v1118);
        FUN_141b41ca0((__int64)(v1119));
        postError((void*)v1103, (void*)&lframe);
        v1150 = (__int64)((__int64)&lframe + (__int64)16);
        FUN_141b41e60((__int64)(v1150));
        v1164 = (__int64)((__int64)&lframe);
        FUN_14270a140((__int64)(v1164));
    }
    v1178 = (__int64)(*(__int64*)((char*)(v1007) + 8));
    v1179 = (__int64)((__int64)&v_l24);
    v1180 = (__int64)(*(__int64*)((char*)(v1179) + 40));
    v1181 = (__int64)(*(__int64*)((char*)(v1179) + 48));
    v1182 = (unsigned char)((unsigned char)*(unsigned char*)((char*)(v1178)) != (unsigned char)(v1024));
    v1183 = (unsigned int)(v1182);
    v_w_rsp = (__int64)(v1179);
    return (int)((int)(v1183));
}
}   // namespace f4m_141320a90

// @f4 0x141320d40
namespace f4m_141320d40 {
struct DiagnosticText
{
    void* data;
};

struct ScriptDiagnosticRecord
{
    void* value;
    void* script;
    void* attachedObject;
};

struct ScriptDiagnosticContext
{
    ScriptDiagnosticRecord* record;
    const char** kind;
    void* memberName;
};

extern void FUN_141b41ca0(DiagnosticText* text);
extern const char* FUN_141b41fe0(const void* text);
extern void FUN_141b41e60(DiagnosticText* text);
extern void FUN_141b41e70(void* output, const char* text);
extern int FormatTextBuffer(char* buffer, size_t capacity, const char* format, ...);

// src: STRING "cannot be initialized because the value is the incorrect type".
void FormatScriptInitializationTypeError(ScriptDiagnosticContext* context, void* output)
{
    DiagnosticText attachedName;
    FUN_141b41ca0(&attachedName);
    typedef void* (*GetDescriptionService)(void*);
    void* object = context->record->attachedObject;
    void* service = ((GetDescriptionService)(*static_cast<void***>(object))[51])(object);
    typedef void (*DescribeValue)(void*, void*, DiagnosticText*);
    ((DescribeValue)(*static_cast<void***>(service))[15])(
        service, context->record->value, &attachedName);
    const char* attached = FUN_141b41fe0(&attachedName);
    const char* script = FUN_141b41fe0(
        static_cast<char*>(context->record->script) + 0x10);
    const char* member = FUN_141b41fe0(context->memberName);
    char buffer[512];
    FormatTextBuffer(buffer, 512,
        "%s %s on script %s attached to %s cannot be initialized because the value is the incorrect type",
        *context->kind, member, script, attached);
    FUN_141b41e70(output, buffer);
    FUN_141b41e60(&attachedName);
}
}   // namespace f4m_141320d40

// @f4 0x141320f70
namespace f4m_141320f70 {
struct TESForm;

// A form component that holds other forms by slot.
struct SlotComponent {
    bool FUN_140148850(uint32_t slot);
    TESForm* FUN_140148890(uint32_t slot);
};

struct TESForm {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
    uint8_t unk1B;
    uint32_t unk1C;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    SlotComponent slots;
};

// Follows slot 9 from form to form for as long as it leads to another form of type 0x2D; returns the last one.
TESForm* FUN_141320f70(TESForm* form)
{
    TESForm* result = form;
    for (TESForm* current = form; current;) {
        SlotComponent* slots = &current->slots;
        current = slots->FUN_140148850(9) ? slots->FUN_140148890(9) : 0;
        if (current && current->formType == 0x2D) {
            result = current;
        } else {
            current = 0;
        }
    }
    return result;
}
}   // namespace f4m_141320f70
