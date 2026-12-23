// src/f4staging/f4blk_140db0000_4_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140db4cf0
namespace f4m_140db4cf0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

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
    virtual unsigned char vf192(int, unsigned char);
    uint8_t pad8[0x128];
    int m130; // +0x130
    uint8_t pad134[0x1cc];
    Object2* m300; // +0x300
    uint8_t pad308[0x16c];
    float m474; // +0x474
};

struct Object2
{
    uint8_t pad0[0xdf];
    unsigned char mdf; // +0xdf
};

struct Object3
{
    uint8_t pad0[0x40];
    int m40; // +0x40
};

struct Object4
{
    uint8_t pad0[0x1e0];
    unsigned int m1e0; // +0x1e0
};

extern Object3* DAT_1458e2a30;
extern Object4* DAT_1458d0898;
extern float DAT_143727fe0;
extern float DAT_14372b718;
extern float DAT_14372b730;
extern float DAT_14372b748;
extern void* DAT_1459d6fd0;
extern void* DAT_145a5c978;
void* FUN_140396840(void*, float, int);
void* FUN_140516cc0();
void* FUN_140e485c0(void*, float, float);
float FUN_140e485e0(void*);
void* FUN_141022e80(void*, Object*, int, int, int, unsigned char, float);
void* FUN_141b26070(int, float, float);

void FUN_140db4cf0(Object* apArg1, unsigned char apArg2, unsigned char apArg3)
{
    unsigned char result = apArg1->vf192(0, apArg3);
    if (result == 0)
    {
        if ((((unsigned int)apArg1->m130 >> 0x15) & 0xf) == 0 || (((unsigned int)apArg1->m130 >> 0x15) & 0xf) == 7)
        {
            if (((apArg1->m130 & 0x1e0000) != 0x80000 && apArg1->m300 != 0) && apArg1->m300->mdf == 0)
            {
                float result2 = FUN_140e485e0(apArg1->m300);
                if (apArg1->m474 < result2)
                {
                    if (apArg1->m474 > (result2 - DAT_14372b718))
                    {
                        return;
                    }
                }
                FUN_140e485c0(apArg1->m300, apArg1->m474 + DAT_14372b718, DAT_14372b718);
                if ((void*)apArg1 == (void*)DAT_1459d6fd0)
                {
                    if (apArg3 != 0 && DAT_1458e2a30->m40 == 0)
                    {
                        void* result4 = FUN_140516cc0();
                        FUN_140396840(result4, DAT_143727fe0, 0);
                    }
                    if (DAT_1458d0898->m1e0 <= 0)
                    {
                        FUN_141b26070(1, DAT_14372b748, DAT_14372b730);
                    }
                }
                if (apArg2 != 0)
                {
                    FUN_141022e80(DAT_145a5c978, apArg1, 0, 3, 0x1c, 0, -1.0f);
                }
            }
        }
    }
}
}   // namespace f4m_140db4cf0
