// src/f4staging/f4blk_1413e0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"

// @f4 0x1413ea030
namespace f4m_1413ea030 {
struct Object_1413ea030
{
    uint64_t unk00;         
    uint64_t unk08;         
    uint8_t* writePtr;      
};

struct Target_1413ea030
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual int unk28(int arg, uint8_t* out) = 0;

    uint64_t unk08Data;                  
    Object_1413ea030* buffer;            
    uint8_t flag;                        
};

struct Source_1413ea030
{
    uint64_t unk00;         
    uint64_t unk08;         
    uint32_t id;            
    uint8_t byteValue;      
};

bool FUN_141359470(Target_1413ea030* target, uint32_t id);
int FUN_140466520(Target_1413ea030* target, int arg);

bool FUN_1413ea030(Source_1413ea030* source, Target_1413ea030* target)
{
    if (FUN_141359470(target, source->id))
    {
        uint8_t value = source->byteValue;
        if (target->flag && target->buffer)
        {
            if (FUN_140466520(target, 1) != 0)
                return false;
            Object_1413ea030* buffer = target->buffer;
            *buffer->writePtr = value;
            ++buffer->writePtr;
        }
        else
        {
            if (target->unk28(1, &value) != 0)
                return false;
        }
        return true;
    }
    return false;
}
}   // namespace f4m_1413ea030

// @f4 0x1413ea0d0
namespace f4m_1413ea0d0 {
uint64_t FUN_1413594c0(uint64_t, uint64_t, uint64_t, uint64_t);
class DispatchInterface1413ea0d0_30 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual uint64_t Invoke(uint32_t, uint64_t) = 0;
};

uint8_t FUN_1413ea0d0(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    uint8_t outputValue1;
    const uint64_t callResult1 = FUN_1413594c0(arg2, arg1 + 0x10, arg3, arg4);
    if (!(static_cast<uint8_t>(callResult1) == 0)) {
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg2);
        const uint64_t callResult2 = reinterpret_cast<DispatchInterface1413ea0d0_30*>(arg2)->Invoke(1, reinterpret_cast<uintptr_t>(&outputValue1));
        if (!(static_cast<uint32_t>(callResult2) != 0)) {
            const uint8_t value4 = outputValue1;
            *reinterpret_cast<uint8_t*>(arg1 + 0x14) = static_cast<uint8_t>(static_cast<uint32_t>(value4));
            return 1;
        }
        return 0;
    }
    return 0;
}
}   // namespace f4m_1413ea0d0

// @f4 0x1413ea130
namespace f4m_1413ea130 {
uint32_t FUN_1403fa8d0(char*);
extern char* DAT_145aa4388;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
bool FUN_1413ea130(char* arg0, char* arg1, char* arg2)
{
    char* value1 = DAT_145aa4388;
    char* value2 = *reinterpret_cast<char**>(value1);
    uint32_t result3 = (*reinterpret_cast<uint32_t (***)(char*, char*)>(value1))[217](value1, arg2);
    uint32_t result4 = FUN_1403fa8d0(value1);
    bool value5 = result4 >= result3;
    return value5;
}
}   // namespace f4m_1413ea130

// @f4 0x1413ea170
namespace f4m_1413ea170 {
struct Service_1413ea170;
struct Operations_1413ea170
{
    void* preceding[217];
    void (*invoke)(Service_1413ea170*, void*);
};
struct Service_1413ea170 { Operations_1413ea170* operations; };
extern void* DAT_145aa4388;

void FUN_1413ea170(void*, void*, void* value)
{
    Service_1413ea170* service = static_cast<Service_1413ea170*>(DAT_145aa4388);
    service->operations->invoke(service, value);
}
}   // namespace f4m_1413ea170

// @f4 0x1413ea190
namespace f4m_1413ea190 {
struct Service_1413ea190;
struct Operations_1413ea190
{
    void* preceding[309];
    void (*invoke)(Service_1413ea190*, void*);
};
struct Service_1413ea190 { Operations_1413ea190* operations; };
extern void* DAT_145aa4388;

void FUN_1413ea190(void*, void*, void* value)
{
    Service_1413ea190* service = static_cast<Service_1413ea190*>(DAT_145aa4388);
    service->operations->invoke(service, value);
}
}   // namespace f4m_1413ea190

// @f4 0x1413ea1b0
namespace f4m_1413ea1b0 {
struct Service_1413ea1b0;
struct Operations_1413ea1b0
{
    void* preceding[308];
    void (*invoke)(Service_1413ea1b0*, void*);
};
struct Service_1413ea1b0 { Operations_1413ea1b0* operations; };
extern void* DAT_145aa4388;

void FUN_1413ea1b0(void*, void*, void* value)
{
    Service_1413ea1b0* service = static_cast<Service_1413ea1b0*>(DAT_145aa4388);
    service->operations->invoke(service, value);
}
}   // namespace f4m_1413ea1b0

// @f4 0x1413ea1d0
namespace f4m_1413ea1d0 {
// Same code as 0x1413b11e0 (matched). Original name unknown.

extern void* DAT_145aa4388;
void FUN_140eb44f0(void*, void*, void*);

void FUN_1413ea1d0(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_140eb44f0(DAT_145aa4388, apArg3, apArg3);
}
}   // namespace f4m_1413ea1d0

// @f4 0x1413ea1f0
namespace f4m_1413ea1f0 {
// Same code as 0x1413b11e0 (matched). Original name unknown.

extern void* DAT_145aa4388;
void FUN_140eb46c0(void*, void*, void*);

void FUN_1413ea1f0(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_140eb46c0(DAT_145aa4388, apArg3, apArg3);
}
}   // namespace f4m_1413ea1f0

// @f4 0x1413ea210
namespace f4m_1413ea210 {
// Same code as 0x1413b11e0 (matched). Original name unknown.

extern void* DAT_145aa4388;
void FUN_140eb45e0(void*, void*, void*);

void FUN_1413ea210(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_140eb45e0(DAT_145aa4388, apArg3, apArg3);
}
}   // namespace f4m_1413ea210

// @f4 0x1413ea230
namespace f4m_1413ea230 {
class Actor;
class TESFaction;

extern const void* DAT_142d8dce0[];  // CachedErrorMessageImpl<const char*> vtable
extern const char DAT_142d942b8[];

// Cached error message posted to the virtual machine.
struct CachedStringMessage {
    const void* const* vtable;
    const char* text;
    void* message;
};

class VirtualMachine {
public:
    void PostError(CachedStringMessage* error, uint32_t stackID, uint32_t severity) {
        PostErrorImpl(error, stackID, severity);
    }

private:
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
    virtual void Unk58();
    virtual void Unk59();
    virtual void PostErrorImpl(CachedStringMessage* error, uint32_t stackID, uint32_t severity);  // slot 60
};

void FUN_14270a120(CachedStringMessage* message);
void FUN_14270a140(CachedStringMessage* message);
void FUN_141b41ca0(void** text);
void FUN_141b41e60(void** text);
uint32_t FUN_140da3040(Actor* actor, TESFaction* faction);

uint32_t FUN_1413ea230(VirtualMachine* vm, uint32_t stackID, TESFaction* faction, Actor* actor)
{
    uint32_t result = 0;
    if (actor) {
        result = FUN_140da3040(actor, faction);
    } else {
        CachedStringMessage error;
        FUN_14270a120(&error);
        error.vtable = DAT_142d8dce0;
        error.text = DAT_142d942b8;
        FUN_141b41ca0(&error.message);
        vm->PostError(&error, stackID, 2);
        FUN_141b41e60(&error.message);
        FUN_14270a140(&error);
    }
    return result;
}
}   // namespace f4m_1413ea230

// @f4 0x1413ea2d0
namespace f4m_1413ea2d0 {
// Same code as 0x1413b11e0 (matched). Original name unknown.

extern void* DAT_145aa4388;
void FUN_140eb4830(void*, void*, void*);

void FUN_1413ea2d0(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_140eb4830(DAT_145aa4388, apArg3, apArg3);
}
}   // namespace f4m_1413ea2d0

// @f4 0x1413ea2f0
namespace f4m_1413ea2f0 {
// Same code as 0x1413b11e0 (matched). Original name unknown.

extern void* DAT_145aa4388;
void FUN_140eb4780(void*, void*, void*);

void FUN_1413ea2f0(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_140eb4780(DAT_145aa4388, apArg3, apArg3);
}
}   // namespace f4m_1413ea2f0

// @f4 0x1413ea310
namespace f4m_1413ea310 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

struct Object_1413ea310;

struct Object_1413ea310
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
    virtual void vf140();
    virtual void vf141();
    virtual void vf142();
    virtual void vf143();
    virtual void vf144();
    virtual void vf145();
    virtual void vf146();
    virtual void vf147();
    virtual void vf148();
    virtual void vf149();
    virtual void vf150();
    virtual void vf151();
    virtual void vf152();
    virtual void vf153();
    virtual void vf154();
    virtual void vf155();
    virtual void vf156();
    virtual void vf157();
    virtual void vf158();
    virtual void vf159();
    virtual void vf160();
    virtual void vf161();
    virtual void vf162();
    virtual void vf163();
    virtual void vf164();
    virtual void vf165();
    virtual void vf166();
    virtual void vf167();
    virtual void vf168();
    virtual void vf169();
    virtual void vf170();
    virtual void vf171();
    virtual void vf172();
    virtual void vf173();
    virtual void vf174();
    virtual void vf175();
    virtual void vf176();
    virtual void vf177();
    virtual void vf178();
    virtual void vf179();
    virtual void vf180();
    virtual void vf181();
    virtual void vf182();
    virtual void vf183();
    virtual void vf184();
    virtual void vf185();
    virtual void vf186();
    virtual void vf187();
    virtual void vf188();
    virtual void vf189();
    virtual void vf190();
    virtual void vf191();
    virtual void vf192();
    virtual void vf193();
    virtual void vf194();
    virtual void vf195();
    virtual void vf196();
    virtual void vf197();
    virtual void vf198();
    virtual void vf199();
    virtual void vf200();
    virtual void vf201();
    virtual void vf202();
    virtual void vf203();
    virtual void vf204();
    virtual void vf205();
    virtual void vf206();
    virtual void vf207();
    virtual void vf208();
    virtual void vf209();
    virtual void vf210();
    virtual void vf211();
    virtual void vf212();
    virtual void vf213();
    virtual void vf214();
    virtual void vf215(void*, int, void*);
};

extern Object_1413ea310* DAT_145aa4388;

void FUN_1413ea310(void* apArg1, void* apArg2, void* apArg3, void* apArg4, unsigned char apArg5)
{
    DAT_145aa4388->vf215(apArg3, apArg5, apArg4);
}
}   // namespace f4m_1413ea310

// @f4 0x1413ea330
namespace f4m_1413ea330 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

struct Object_1413ea330;

struct Object_1413ea330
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
    virtual void vf140();
    virtual void vf141();
    virtual void vf142();
    virtual void vf143();
    virtual void vf144();
    virtual void vf145();
    virtual void vf146();
    virtual void vf147();
    virtual void vf148();
    virtual void vf149();
    virtual void vf150();
    virtual void vf151();
    virtual void vf152();
    virtual void vf153();
    virtual void vf154();
    virtual void vf155();
    virtual void vf156();
    virtual void vf157();
    virtual void vf158();
    virtual void vf159();
    virtual void vf160();
    virtual void vf161();
    virtual void vf162();
    virtual void vf163();
    virtual void vf164();
    virtual void vf165();
    virtual void vf166();
    virtual void vf167();
    virtual void vf168();
    virtual void vf169();
    virtual void vf170();
    virtual void vf171();
    virtual void vf172();
    virtual void vf173();
    virtual void vf174();
    virtual void vf175();
    virtual void vf176();
    virtual void vf177();
    virtual void vf178();
    virtual void vf179();
    virtual void vf180();
    virtual void vf181();
    virtual void vf182();
    virtual void vf183();
    virtual void vf184();
    virtual void vf185();
    virtual void vf186();
    virtual void vf187();
    virtual void vf188();
    virtual void vf189();
    virtual void vf190();
    virtual void vf191();
    virtual void vf192();
    virtual void vf193();
    virtual void vf194();
    virtual void vf195();
    virtual void vf196();
    virtual void vf197();
    virtual void vf198();
    virtual void vf199();
    virtual void vf200();
    virtual void vf201();
    virtual void vf202();
    virtual void vf203();
    virtual void vf204();
    virtual void vf205();
    virtual void vf206();
    virtual void vf207();
    virtual void vf208();
    virtual void vf209();
    virtual void vf210();
    virtual void vf211();
    virtual void vf212();
    virtual void vf213();
    virtual void vf214();
    virtual void vf215();
    virtual void vf216();
    virtual void vf217();
    virtual void vf218();
    virtual void vf219();
    virtual void vf220(void*, int, void*);
};

extern Object_1413ea330* DAT_145aa4388;

void FUN_1413ea330(void* apArg1, void* apArg2, void* apArg3, void* apArg4, unsigned char apArg5)
{
    DAT_145aa4388->vf220(apArg3, apArg5, apArg4);
}
}   // namespace f4m_1413ea330

// @f4 0x1413ea660
namespace f4m_1413ea660 {
struct Service_1413ea660;
struct Operations_1413ea660 { void* preceding[214]; void (*set)(Service_1413ea660*, void*, bool); };
struct Service_1413ea660 { Operations_1413ea660* operations; };
extern void* DAT_145aa4388;

void FUN_1413ea660(void*, void*, void* value)
{
    Service_1413ea660* service = static_cast<Service_1413ea660*>(DAT_145aa4388);
    service->operations->set(service, value, false);
}
}   // namespace f4m_1413ea660

// @f4 0x1413ea680
namespace f4m_1413ea680 {
struct Service_1413ea680;
struct Operations_1413ea680 { void* preceding[214]; void (*set)(Service_1413ea680*, void*, bool); };
struct Service_1413ea680 { Operations_1413ea680* operations; };
extern void* DAT_145aa4388;

void FUN_1413ea680(void*, void*, void* value)
{
    Service_1413ea680* service = static_cast<Service_1413ea680*>(DAT_145aa4388);
    service->operations->set(service, value, true);
}
}   // namespace f4m_1413ea680

// @f4 0x1413ea6a0
namespace f4m_1413ea6a0 {
// Papyrus Faction.SetEnemy: records the relation from this faction to the other one, and from the
// other one back, then tells the process lists. A None other faction posts a Papyrus error.

struct FUN_1413ea6a0_Faction;
struct FUN_1413ea6a0_VM;
struct FUN_1413ea6a0_ProcessLists;

struct FUN_1413ea6a0_ErrorMessage {
    const void* vtable;
    const char* message;
};

struct FUN_1413ea6a0_String {
    const char* text;
};

struct FUN_1413ea6a0_ErrorState {
    FUN_1413ea6a0_ErrorMessage message;
    FUN_1413ea6a0_String text;
};

void FUN_1405a59b0(FUN_1413ea6a0_Faction* faction, FUN_1413ea6a0_Faction* other, uint32_t neutral);
void FUN_140f0f410(FUN_1413ea6a0_ProcessLists* lists);
void FUN_14270a120(FUN_1413ea6a0_ErrorMessage* message);
void FUN_14270a140(FUN_1413ea6a0_ErrorMessage* message);
void FUN_141b41ca0(FUN_1413ea6a0_String* text);
void FUN_141b41e60(FUN_1413ea6a0_String* text);

extern const char DAT_142d8dce0[];
extern FUN_1413ea6a0_ProcessLists* DAT_1458cee98;

typedef void (*FUN_1413ea6a0_PostError)(FUN_1413ea6a0_VM* vm, FUN_1413ea6a0_ErrorMessage* message, uint32_t stackId, int severity);

void FUN_1413ea6a0(FUN_1413ea6a0_VM* vm, uint32_t stackId, FUN_1413ea6a0_Faction* self, FUN_1413ea6a0_Faction* akOther, bool abSelfIsNeutralToOther, bool abOtherIsNeutralToSelf)
{
    if (akOther != 0) {
        if (!abSelfIsNeutralToOther) {
            FUN_1405a59b0(self, akOther, true);
        } else {
            FUN_1405a59b0(self, akOther, false);
        }
        if (!abOtherIsNeutralToSelf) {
            FUN_1405a59b0(akOther, self, true);
        } else {
            FUN_1405a59b0(akOther, self, false);
        }
        FUN_140f0f410(DAT_1458cee98);
    } else {
        FUN_1413ea6a0_ErrorState error;
        FUN_14270a120(&error.message);
        error.message.vtable = DAT_142d8dce0;
        error.message.message = "Cannot be an ally of a None faction";
        FUN_141b41ca0(&error.text);
        FUN_1413ea6a0_PostError post = *reinterpret_cast<FUN_1413ea6a0_PostError*>(
            reinterpret_cast<uint8_t*>(*reinterpret_cast<void**>(vm)) + 0x1e0);
        post(vm, &error.message, stackId, 2);
        FUN_141b41e60(&error.text);
        FUN_14270a140(&error.message);
    }
}
}   // namespace f4m_1413ea6a0

// @f4 0x1413ea790
namespace f4m_1413ea790 {
// Receives named entries by id.  src: reasoned name
struct Sink {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Report(uint32_t id, const char* name) = 0;  // vtable +0x38
};

struct Holder {
    Sink* sink;
};

// Reports entry 14 as "Faction".  src: STRING "Faction"
void FUN_1413ea790(Holder* holder)
{
    holder->sink->Report(14, "Faction");
}
}   // namespace f4m_1413ea790

// @f4 0x1413ea7b0
namespace f4m_1413ea7b0 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00; // 2 once the memory manager is initialised
extern __declspec(thread) int32_t DAT_146a8c9c0; // allocation context of the current thread

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

inline void* AllocateScriptMemory(size_t size)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
}

// Saves the thread's allocation context on entry and puts it back on exit.
struct AllocationContext
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = DAT_146a8c9c0;
        DAT_146a8c9c0 = context;
    }
    void Leave() { DAT_146a8c9c0 = previous; }
};

// Type descriptor of a script value: a primitive kind, or a pointer to a complex type.
struct ScriptType
{
    enum Kind
    {
        kNone = 0,
        kString = 2,
        kInteger = 3,
        kFloat = 4,
        kBoolean = 5
    };

    struct Primitive
    {
        uint32_t kind;
        uint32_t detail;
    };

    union
    {
        uint64_t encoding;
        Primitive primitive;
    };

    explicit ScriptType(Kind kind) : encoding(0) { primitive.kind = kind; }
    ScriptType& operator=(const ScriptType& other)
    {
        encoding = other.encoding;
        return *this;
    }
};

struct ScriptParameter
{
    const char* name;
    ScriptType type;
};

typedef void (*NativeCallback)();

// Layout of BSScript::NF_util::NativeFunctionBase followed by the callback of the NativeFunction classes.
struct NativeFunction
{
    const void* dispatch;
    uint32_t references;
    const char* name;
    const char* scriptClass;
    const char* stateName;
    ScriptType returnType;
    ScriptParameter* parameters;
    uint16_t parameterCount;
    uint16_t parameterCapacity;
    uint32_t parameterFlags;
    bool isStatic;
    bool isCallableFromTasklets;
    bool isLatent;
    uint32_t userFlags;
    const char* documentation;
    NativeCallback callback;
};

struct VirtualMachine
{
    virtual void Method00();
    virtual void Method01();
    virtual void Method02();
    virtual void Method03();
    virtual void Method04();
    virtual void Method05();
    virtual void Method06();
    virtual void Method07();
    virtual void Method08();
    virtual void Method09();
    virtual void Method10();
    virtual void Method11();
    virtual void Method12();
    virtual void Method13();
    virtual void Method14();
    virtual void Method15();
    virtual void Method16();
    virtual void Method17();
    virtual void Method18();
    virtual void Method19();
    virtual void Method20();
    virtual void Method21();
    virtual void Method22();
    virtual void Method23();
    virtual void Method24();
    virtual void Method25();
    virtual void Method26();
    virtual void BindNativeMethod(NativeFunction* function);
    virtual void Method28();
    virtual void SetCallableFromTasklets(const char* scriptClass, const char* name, bool callable);
};

NativeFunction* FUN_14270da50(NativeFunction* function, const char* name, const char* scriptClass, bool isStatic,
                              uint32_t parameterCount);
extern const void* const DAT_142da3ec8[];
void FUN_1413ea130();
extern const void* const DAT_142da3f88[];
void DAT_1413ea170();
void DAT_1413ea190();
void DAT_1413ea1b0();
void DAT_1413ea1d0();
void DAT_1413ea1f0();
void DAT_1413ea210();
NativeFunction* FUN_1413ebb70(NativeFunction*, const char* name, const char* scriptClass, NativeCallback callback, VirtualMachine*& machine);
void FUN_1413ea230();
void DAT_1413ea2d0();
void DAT_1413ea2f0();
NativeFunction* FUN_1413ebdb0(NativeFunction*, const char* name, const char* scriptClass, NativeCallback callback, VirtualMachine*& machine);
void DAT_1413eb5f0();
void DAT_1413eb610();
void DAT_1413eb620();
extern const void* const DAT_142da4248[];
void DAT_1413ea310();
extern const void* const DAT_142da4308[];
void DAT_1413ea330();
extern const void* const DAT_142da43e8[];
void FUN_1413ea350();
extern const void* const DAT_142da44a8[];
extern const void* const DAT_142da4568[];
void FUN_1413ea470();
NativeFunction* FUN_1413ec0d0(NativeFunction*, const char* name, const char* scriptClass, NativeCallback callback, VirtualMachine*& machine);
void FUN_1413ea570();
extern const void* const DAT_142da4708[];
void DAT_1413ea660();
void DAT_1413ea680();
void FUN_1413ea6a0();
extern const void* const DAT_142da47e8[];
void DAT_1413eb630();
void DAT_1413eb650();

inline NativeFunction* ConstructFunction0(NativeFunction* function, const char* name, const char* scriptClass,
                                          bool isStatic, NativeCallback callback, const void* dispatch, ScriptType::Kind result)
{
    FUN_14270da50(function, name, scriptClass, isStatic, 0);
    function->dispatch = dispatch;
    function->callback = callback;
    AllocationContext context;
    context.Enter(0x12);
    function->returnType = ScriptType(result);
    context.Leave();
    return function;
}

inline NativeFunction* NewFunction0(const char* name, const char* scriptClass, bool isStatic, NativeCallback callback,
                                    const void* dispatch, ScriptType::Kind result)
{
    NativeFunction* function = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
    return function ? ConstructFunction0(function, name, scriptClass, isStatic, callback, dispatch, result) : 0;
}

typedef NativeFunction* (*ObjectFunctionConstructor)(NativeFunction* function, const char* name,
                                                     const char* scriptClass, NativeCallback callback,
                                                     VirtualMachine*& machine);

inline NativeFunction* NewObjectFunction(ObjectFunctionConstructor construct, const char* name,
                                         const char* scriptClass, NativeCallback callback, VirtualMachine*& machine)
{
    NativeFunction* function = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
    return function ? construct(function, name, scriptClass, callback, machine) : 0;
}

inline NativeFunction* ConstructFunction2(NativeFunction* function, const char* name, const char* scriptClass,
                                          bool isStatic, NativeCallback callback, const void* dispatch, ScriptType::Kind result,
                                          ScriptType::Kind first, ScriptType::Kind second)
{
    FUN_14270da50(function, name, scriptClass, isStatic, 2);
    function->dispatch = dispatch;
    function->callback = callback;
    AllocationContext context;
    context.Enter(0x12);
    function->returnType = ScriptType(result);
    function->parameters[0].type = ScriptType(first);
    function->parameters[1].type = ScriptType(second);
    context.Leave();
    return function;
}

inline NativeFunction* NewFunction2(const char* name, const char* scriptClass, bool isStatic, NativeCallback callback,
                                    const void* dispatch, ScriptType::Kind result, ScriptType::Kind first,
                                    ScriptType::Kind second)
{
    NativeFunction* function = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
    return function ? ConstructFunction2(function, name, scriptClass, isStatic, callback, dispatch, result, first, second) : 0;
}

inline NativeFunction* ConstructLatentFunction2(NativeFunction* function, const char* name, const char* scriptClass, bool isStatic,
                                           NativeCallback callback, const void* base, const void* dispatch,
                                           ScriptType::Kind result, ScriptType::Kind first, ScriptType::Kind second)
{
    ConstructFunction2(function, name, scriptClass, isStatic, callback, base, ScriptType::kBoolean, first, second);
    function->dispatch = dispatch;
    function->returnType = ScriptType(result);
    function->isLatent = true;
    return function;
}

inline NativeFunction* NewLatentFunction2(const char* name, const char* scriptClass, bool isStatic,
                                           NativeCallback callback, const void* base, const void* dispatch,
                                           ScriptType::Kind result, ScriptType::Kind first, ScriptType::Kind second)
{
    NativeFunction* function = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
    return function ? ConstructLatentFunction2(function, name, scriptClass, isStatic, callback, base, dispatch, result, first, second) : 0;
}

inline NativeFunction* ConstructFunction1(NativeFunction* function, const char* name, const char* scriptClass,
                                          bool isStatic, NativeCallback callback, const void* dispatch, ScriptType::Kind result,
                                          ScriptType::Kind first)
{
    FUN_14270da50(function, name, scriptClass, isStatic, 1);
    function->dispatch = dispatch;
    function->callback = callback;
    AllocationContext context;
    context.Enter(0x12);
    function->returnType = ScriptType(result);
    function->parameters[0].type = ScriptType(first);
    context.Leave();
    return function;
}

inline NativeFunction* NewFunction1(const char* name, const char* scriptClass, bool isStatic, NativeCallback callback,
                                    const void* dispatch, ScriptType::Kind result, ScriptType::Kind first)
{
    NativeFunction* function = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
    return function ? ConstructFunction1(function, name, scriptClass, isStatic, callback, dispatch, result, first) : 0;
}

void FUN_1413ea7b0(VirtualMachine*& machine)
{
    AllocationContext context;
    context.Enter(0x17);

    machine->BindNativeMethod(NewFunction0("CanPayCrimeGold", "Faction", false, FUN_1413ea130, DAT_142da3ec8, ScriptType::kBoolean));
    machine->BindNativeMethod(NewFunction0("GetCrimeGold", "Faction", false, DAT_1413ea170, DAT_142da3f88, ScriptType::kInteger));
    machine->BindNativeMethod(NewFunction0("GetCrimeGoldNonViolent", "Faction", false, DAT_1413ea190, DAT_142da3f88, ScriptType::kInteger));
    machine->BindNativeMethod(NewFunction0("GetCrimeGoldViolent", "Faction", false, DAT_1413ea1b0, DAT_142da3f88, ScriptType::kInteger));
    machine->BindNativeMethod(NewFunction0("GetInfamy", "Faction", false, DAT_1413ea1d0, DAT_142da3f88, ScriptType::kInteger));
    machine->BindNativeMethod(NewFunction0("GetInfamyNonViolent", "Faction", false, DAT_1413ea1f0, DAT_142da3f88, ScriptType::kInteger));
    machine->BindNativeMethod(NewFunction0("GetInfamyViolent", "Faction", false, DAT_1413ea210, DAT_142da3f88, ScriptType::kInteger));
    machine->BindNativeMethod(NewObjectFunction(FUN_1413ebb70, "GetFactionReaction", "Faction", FUN_1413ea230, machine));
    machine->BindNativeMethod(NewFunction0("GetStolenItemValueCrime", "Faction", false, DAT_1413ea2d0, DAT_142da3f88, ScriptType::kInteger));
    machine->BindNativeMethod(NewFunction0("GetStolenItemValueNoCrime", "Faction", false, DAT_1413ea2f0, DAT_142da3f88, ScriptType::kInteger));
    machine->BindNativeMethod(NewObjectFunction(FUN_1413ebdb0, "IsFactionInCrimeGroup", "Faction", DAT_1413eb5f0, machine));
    machine->BindNativeMethod(NewFunction0("IsPlayerEnemy", "Faction", false, DAT_1413eb610, DAT_142da3ec8, ScriptType::kBoolean));
    machine->BindNativeMethod(NewFunction0("IsPlayerExpelled", "Faction", false, DAT_1413eb620, DAT_142da3ec8, ScriptType::kBoolean));
    machine->BindNativeMethod(NewFunction2("ModCrimeGold", "Faction", false, DAT_1413ea310, DAT_142da4248, ScriptType::kNone, ScriptType::kInteger, ScriptType::kBoolean));
    machine->BindNativeMethod(NewFunction2("PlayerPayCrimeGold", "Faction", false, DAT_1413ea330, DAT_142da4308, ScriptType::kNone, ScriptType::kBoolean, ScriptType::kBoolean));
    machine->BindNativeMethod(NewFunction0("SendAssaultAlarm", "Faction", false, FUN_1413ea350, DAT_142da43e8, ScriptType::kNone));
    machine->BindNativeMethod(NewLatentFunction2("SendPlayerToJail", "Faction", false, FUN_1413ea470, DAT_142da44a8, DAT_142da4568, ScriptType::kNone, ScriptType::kBoolean, ScriptType::kBoolean));
    machine->BindNativeMethod(NewObjectFunction(FUN_1413ec0d0, "SetAlly", "Faction", FUN_1413ea570, machine));
    machine->BindNativeMethod(NewFunction1("SetCrimeGold", "Faction", false, DAT_1413ea660, DAT_142da4708, ScriptType::kNone, ScriptType::kInteger));
    machine->BindNativeMethod(NewFunction1("SetCrimeGoldViolent", "Faction", false, DAT_1413ea680, DAT_142da4708, ScriptType::kNone, ScriptType::kInteger));
    machine->BindNativeMethod(NewObjectFunction(FUN_1413ec0d0, "SetEnemy", "Faction", FUN_1413ea6a0, machine));
    machine->BindNativeMethod(NewFunction1("SetPlayerEnemy", "Faction", false, DAT_1413eb630, DAT_142da47e8, ScriptType::kNone, ScriptType::kBoolean));
    machine->BindNativeMethod(NewFunction1("SetPlayerExpelled", "Faction", false, DAT_1413eb650, DAT_142da47e8, ScriptType::kNone, ScriptType::kBoolean));

    context.Leave();
}
}   // namespace f4m_1413ea7b0
