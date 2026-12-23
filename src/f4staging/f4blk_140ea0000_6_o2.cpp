// src/f4staging/f4blk_140ea0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <wchar.h>
#include <math.h>
#include <stdint.h>
#include <intrin.h>

// @f4 0x140ea6590
namespace f4m_140ea6590 {
void FUN_140ec4430();

void FUN_140ea6590(void)
{
    FUN_140ec4430();
    return;
}
}   // namespace f4m_140ea6590

// @f4 0x140ea65a0
namespace f4m_140ea65a0 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    int m10; // +0x10
    uint8_t pad14[0x4];
    unsigned char m18; // +0x18
};

struct StackObj30
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern unsigned char DAT_142c49db8[];
void* FUN_1400cb240(void*, void*);
unsigned char FUN_1408023d0(void*, void*);
unsigned char FUN_140d911d0(void*, void*, void*);
void* FUN_140f92990(void*);
void* FUN_141b10f40(void*, void*, int, int, int);
void* FUN_141b41ca0(void*);
void* FUN_141b41e60(void*);

int FUN_140ea65a0(void* apArg1, void* apArg2, Object* apArg3)
{
    StackObj30 tmp;
    int tmp2;
    tmp.m8 = apArg3;
    int value = apArg3->m10;
    tmp.m0 = DAT_142c49db8;
    FUN_141b10f40(&apArg3->m18, &tmp, value, 2, 0x118);
    unsigned char result2 = FUN_140d911d0(apArg1, apArg2, apArg3);
    FUN_141b41ca0(&tmp2);
    void* result4 = FUN_140f92990(apArg1);
    unsigned char result5 = FUN_1408023d0(result4, &tmp2);
    unsigned char value8 = result2;
    if (result5 != 0)
    {
        FUN_1400cb240(apArg3, &tmp2);
        value8 = 1;
    }
    FUN_141b41e60(&tmp2);
    return value8;
}
}   // namespace f4m_140ea65a0

// @f4 0x140ea6650
namespace f4m_140ea6650 {
class Actor;
class TESObjectREFR;
namespace BGSAnimationSystemUtils { char const * GetProjectForActor(Actor const &); }
bool FUN_140ea6650(uint8_t *self,uint8_t *a1);
class TESObjectREFR {
public:
    char const * GetModel() const;
};

extern uint8_t * DAT_14374b4a0;
bool FUN_14003b0a0(uint8_t *, char *, uint64_t);

uint8_t FUN_141b41ca0(uint8_t *);
uint64_t FUN_141b41d40(uint8_t *, char *);
void FUN_141b41e60(uint8_t *);
uint8_t * FUN_141b41fc0(uint8_t *, uint8_t *);
bool FUN_141b456b0(char *, char *, uint8_t *);
bool FUN_141b457e0(char *, uint8_t *, uint8_t *);
bool FUN_141b459d0(char *, uint8_t *, bool);

bool FUN_140ea6650(uint8_t *self,uint8_t *a1)
{
    bool v1;
    int v2;
    char *v3;
    uint64_t v4;
    uint8_t *v5;
    char *v6;
    bool v7;
    uint64_t home_18;
    uint64_t home_20;
    struct { uint8_t f0[264]; char *f1; uint32_t f2; } m_s4a8;
    struct { uint8_t f0[264]; char *f1; uint32_t f2; } m_s388;
    struct { uint8_t f0[264]; char *f1; uint32_t f2; } m_s268;
    struct { uint8_t f0[264]; char *f1; uint32_t f2; } m_s148;

    v7 = false;
    v3 = ((char *)(((TESObjectREFR *)((uint8_t *)self))->GetModel()));
    m_s388.f1 = (char *)0x0;
    m_s388.f2 = 0;
    FUN_14003b0a0(m_s388.f0,v3,0);
    m_s268.f1 = (char *)0x0;
    m_s268.f2 = 0;
    m_s148.f1 = (char *)0x0;
    m_s148.f2 = 0;
    if (m_s388.f1 != (char *)0x0) {
        _strlwr_s(m_s388.f1,(int64_t)(int)((m_s388.f2 & 0xffff) + 1));
    }
    FUN_141b41ca0((uint8_t *)(&home_20));
    if ((uint16_t)m_s388.f2 == 0xffff) {
        v4 = strlen((const char *)m_s388.f1);
    }
    else {
        v4 = (uint64_t)(uint16_t)m_s388.f2;
    }
    if ((int)v4 != 0) {
        v3 = ((char *)(BGSAnimationSystemUtils::GetProjectForActor(*(Actor const *)((uint8_t *)self))));
        v1 = FUN_141b457e0(v3,m_s268.f0,m_s148.f0);
        if (v1) {
            if (m_s268.f1 != (char *)0x0) {
                _strlwr_s(m_s268.f1,(int64_t)(int)((m_s268.f2 & 0xffff) + 1));
            }
            m_s4a8.f1 = (char *)0x0;
            m_s4a8.f2 = 0;
            v1 = true;
            do {
                v3 = "";
                if (m_s388.f1 != (char *)0x0) {
                    v3 = m_s388.f1;
                }
                v6 = "";
                if (m_s268.f1 != (char *)0x0) {
                    v6 = m_s268.f1;
                }
                if (v3 != (char *)0x0) {
                    v2 = _stricmp(v6,v3);
                    if (v2 == 0) {
LAB_140ea6873:
                        if (v1 != false) {
                            v3 = "";
                            if (m_s4a8.f1 != (char *)0x0) {
                                v3 = m_s4a8.f1;
                            }
                            FUN_141b456b0((char *)(DAT_14374b4a0),v3,(uint8_t *)m_s4a8.f0);
                            v3 = "";
                            if (m_s4a8.f1 != (char *)0x0) {
                                v3 = m_s4a8.f1;
                            }
                            v6 = "";
                            if (m_s268.f1 != (char *)0x0) {
                                v6 = m_s268.f1;
                            }
                            FUN_141b456b0(v6,v3,(uint8_t *)m_s4a8.f0);
                            v3 = "";
                            if (m_s4a8.f1 != (char *)0x0) {
                                v3 = m_s4a8.f1;
                            }
                            FUN_141b459d0(v3,(uint8_t *)m_s4a8.f0,true);
                            v3 = "";
                            if (m_s4a8.f1 != (char *)0x0) {
                                v3 = m_s4a8.f1;
                            }
                            v5 = (uint8_t *)FUN_141b41d40((uint8_t *)(&home_18),v3);
                            FUN_141b41fc0(a1,v5);
                            FUN_141b41e60((uint8_t *)(&home_18));
                            v7 = true;
                        }
                        break;
                    }
                }
                else {
                    if (m_s268.f1 == (char *)0x0) goto LAB_140ea6873;
                }
                if (v1 == false) break;
                v3 = "";
                if (m_s388.f1 != (char *)0x0) {
                    v3 = m_s388.f1;
                }
                v1 = FUN_141b457e0(v3,(uint8_t *)m_s388.f0,m_s148.f0);
                if (v1) {
                    if ((uint16_t)m_s4a8.f2 == 0xffff) {
                        v4 = strlen((const char *)m_s4a8.f1);
                    }
                    else {
                        v4 = (uint64_t)(uint16_t)m_s4a8.f2;
                    }
                    if ((int)v4 == 0) {
                        v3 = "";
                        if (m_s148.f1 != (char *)0x0) {
                            v3 = m_s148.f1;
                        }
                        FUN_14003b0a0(m_s4a8.f0,v3,0);
                    }
                    else {
                        v3 = "";
                        if (m_s4a8.f1 != (char *)0x0) {
                            v3 = m_s4a8.f1;
                        }
                        v6 = "";
                        if (m_s148.f1 != (char *)0x0) {
                            v6 = m_s148.f1;
                        }
                        FUN_141b456b0(v6,v3,(uint8_t *)m_s4a8.f0);
                    }
                }
            } while(true);
        }
    }
    FUN_141b41e60((uint8_t *)(&home_20));
    return v7;
}
}   // namespace f4m_140ea6650

// @f4 0x140ea6940
namespace f4m_140ea6940 {
void FUN_1408023d0(void*, void*);
void* FUN_140f92990(void*, void*);

void FUN_140ea6940(void* apArg1, void* apArg2)
{
    void* result = FUN_140f92990(apArg1, apArg2);
    FUN_1408023d0(result, apArg2);
}
}   // namespace f4m_140ea6940

// @f4 0x140ea6970
namespace f4m_140ea6970 {
struct Object;

struct Object
{
	char pad00[0xb94];
	unsigned int ub94;
	char padb98[0x265];
	unsigned char udfd;
};



void FUN_140ea6970(Object* apThis)
{
	apThis->udfd = apThis->udfd & 0xef;
	apThis->ub94 = 0;
}
}   // namespace f4m_140ea6970

// @f4 0x140ea6990
namespace f4m_140ea6990 {
extern float DAT_142c4b1b8;

void FUN_140ea6990(uint64_t arg1)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arg1 + 0xdfd);
    if ((static_cast<uint8_t>(static_cast<uint32_t>(value1)) & 16) == 0) {
        return;
    }
    const float value2 = DAT_142c4b1b8;
    const float value3 = *reinterpret_cast<const float*>(arg1 + 0xb94);
    if (value2 >= value3) {
        return;
    }
    *reinterpret_cast<uint32_t*>(arg1 + 0xb94) = 0;
    *reinterpret_cast<uint8_t*>(arg1 + 0xdfd) = (static_cast<uint8_t>(static_cast<uint32_t>(value1)) & 0xef);
    return;
}
}   // namespace f4m_140ea6990

// @f4 0x140ea69d0
namespace f4m_140ea69d0 {
extern float DAT_145b5b6d0;

void FUN_140ea69d0(uint64_t arg1)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arg1 + 0xdfd);
    if (!((value1 & 16) == 0)) {
        const float value2 = DAT_145b5b6d0;
        const float value3 = *reinterpret_cast<const float*>(arg1 + 0xb94);
        *reinterpret_cast<float*>(arg1 + 0xb94) = (value2 + value3);
    }
}
}   // namespace f4m_140ea69d0

// @f4 0x140ea6a00
namespace f4m_140ea6a00 {
class BSFixedString;

namespace InterfaceStrings
{
    const BSFixedString& QVATSMenu() throw();
}

class UI
{
public:
    bool GetMenuOpen(const BSFixedString& name) throw();
};

class MenuTopicManager
{
public:
    bool IsCraftingMenuOpen() throw();
    char pad00[0x4c];
    bool flag4c;            // 0x4c
};

extern UI* DAT_1458d0898;
extern MenuTopicManager* DAT_1458ceb30;

struct HandleRefObject_140ea6a00
{
    virtual void v0();
    virtual void DeleteThis();
    volatile long count;
};

struct Reference_140ea6a00
{
    char pad00[0x20];
    HandleRefObject_140ea6a00 handleRefObject;
};

struct SmartPtr_14000ac90
{
    Reference_140ea6a00* ptr;
};

bool ResolveHandle_14000ac90(const uint32_t* handle, SmartPtr_14000ac90& out);
uint32_t* AIProcess_GetCurrentFurnitureHandle(void* process, uint32_t* out);

class Actor
{
public:
    virtual void Slot000();
    virtual void Slot001();
    virtual void Slot002();
    virtual void Slot003();
    virtual void Slot004();
    virtual void Slot005();
    virtual void Slot006();
    virtual void Slot007();
    virtual void Slot008();
    virtual void Slot009();
    virtual void Slot010();
    virtual void Slot011();
    virtual void Slot012();
    virtual void Slot013();
    virtual void Slot014();
    virtual void Slot015();
    virtual void Slot016();
    virtual void Slot017();
    virtual void Slot018();
    virtual void Slot019();
    virtual void Slot020();
    virtual void Slot021();
    virtual void Slot022();
    virtual void Slot023();
    virtual void Slot024();
    virtual void Slot025();
    virtual void Slot026();
    virtual void Slot027();
    virtual void Slot028();
    virtual void Slot029();
    virtual void Slot030();
    virtual void Slot031();
    virtual void Slot032();
    virtual void Slot033();
    virtual void Slot034();
    virtual void Slot035();
    virtual void Slot036();
    virtual void Slot037();
    virtual void Slot038();
    virtual void Slot039();
    virtual void Slot040();
    virtual void Slot041();
    virtual void Slot042();
    virtual void Slot043();
    virtual void Slot044();
    virtual void Slot045();
    virtual void Slot046();
    virtual void Slot047();
    virtual void Slot048();
    virtual void Slot049();
    virtual void Slot050();
    virtual void Slot051();
    virtual void Slot052();
    virtual void Slot053();
    virtual void Slot054();
    virtual void Slot055();
    virtual void Slot056();
    virtual void Slot057();
    virtual void Slot058();
    virtual void Slot059();
    virtual void Slot060();
    virtual void Slot061();
    virtual void Slot062();
    virtual void Slot063();
    virtual void Slot064();
    virtual void Slot065();
    virtual void Slot066();
    virtual void Slot067();
    virtual void Slot068();
    virtual void Slot069();
    virtual void Slot070();
    virtual void Slot071();
    virtual void Slot072();
    virtual void Slot073();
    virtual void Slot074();
    virtual void Slot075();
    virtual void Slot076();
    virtual void Slot077();
    virtual void Slot078();
    virtual void Slot079();
    virtual void Slot080();
    virtual void Slot081();
    virtual void Slot082();
    virtual void Slot083();
    virtual void Slot084();
    virtual void Slot085();
    virtual void Slot086();
    virtual void Slot087();
    virtual void Slot088();
    virtual void Slot089();
    virtual void Slot090();
    virtual void Slot091();
    virtual void Slot092();
    virtual void Slot093();
    virtual void Slot094();
    virtual void Slot095();
    virtual void Slot096();
    virtual void Slot097();
    virtual void Slot098();
    virtual void Slot099();
    virtual void Slot100();
    virtual void Slot101();
    virtual void Slot102();
    virtual void Slot103();
    virtual void Slot104();
    virtual void Slot105();
    virtual void Slot106();
    virtual void Slot107();
    virtual void Slot108();
    virtual void Slot109();
    virtual void Slot110();
    virtual void Slot111();
    virtual void Slot112();
    virtual void Slot113();
    virtual void Slot114();
    virtual void Slot115();
    virtual void Slot116();
    virtual void Slot117();
    virtual void Slot118();
    virtual void Slot119();
    virtual void Slot120();
    virtual void Slot121();
    virtual void Slot122();
    virtual void Slot123();
    virtual void Slot124();
    virtual void Slot125();
    virtual void Slot126();
    virtual void Slot127();
    virtual void Slot128();
    virtual void Slot129();
    virtual void Slot130();
    virtual void Slot131();
    virtual void Slot132();
    virtual void Slot133();
    virtual void Slot134();
    virtual void Slot135();
    virtual void Slot136();
    virtual void Slot137();
    virtual void Slot138();
    virtual void Slot139();
    virtual void Slot140();
    virtual void Slot141();
    virtual void Slot142();
    virtual void Slot143();
    virtual void Slot144();
    virtual void Slot145();
    virtual void Slot146();
    virtual void Slot147();
    virtual void Slot148();
    virtual void Slot149();
    virtual void Slot150();
    virtual void Slot151();
    virtual void Slot152();
    virtual void Slot153();
    virtual void Slot154();
    virtual void Slot155();
    virtual void Slot156();
    virtual void Slot157();
    virtual void Slot158();
    virtual void Slot159();
    virtual void Slot160();
    virtual void Slot161();
    virtual void Slot162();
    virtual void Slot163();
    virtual void Slot164();
    virtual void Slot165();
    virtual void Slot166();
    virtual void Slot167();
    virtual void Slot168();
    virtual void Slot169();
    virtual void Slot170();
    virtual void Slot171();
    virtual void Slot172();
    virtual void Slot173();
    virtual void Slot174();
    virtual void Slot175();
    virtual void Slot176();
    virtual void Slot177();
    virtual void Slot178();
    virtual void Slot179();
    virtual void Slot180();
    virtual void Slot181();
    virtual void Slot182();
    virtual void Slot183();
    virtual void Slot184();
    virtual void Slot185();
    virtual void Slot186();
    virtual void Slot187();
    virtual void Slot188();
    virtual void Slot189();
    virtual void Slot190();
    virtual void Slot191();
    virtual void Slot192();
    virtual void Slot193();
    virtual void Slot194();
    virtual void Slot195();
    virtual void Slot196();
    virtual void Slot197();
    virtual void Slot198();
    virtual void Slot199();
    virtual void Slot200();
    virtual void Slot201();
    virtual void Slot202();
    virtual void Slot203();
    virtual void Slot204();
    virtual void Slot205();
    virtual void Slot206();
    virtual void Slot207();
    virtual void Slot208();
    virtual void Slot209();
    virtual void Slot210();
    virtual void Slot211();
    virtual void Slot212();
    virtual void Slot213();
    virtual void Slot214();
    virtual void Slot215();
    virtual void Slot216();
    virtual void Slot217();
    virtual void Slot218();
    virtual void Slot219();
    virtual void Slot220();
    virtual void Slot221();
    virtual void Slot222();
    virtual bool Slot223();
    virtual void Slot224();
    virtual bool Slot225();
    bool IsAlarmed();

    char pad08[0x2d0 - 8];
    uint32_t flags2d0;      // 0x2d0
    char pad2d4[0x300 - 0x2d4];
    void* process;          // 0x300
};

class PlayerCharacter : public Actor
{
public:
    bool GetCanForceGreet();
};

// src: PC_PDB_2019 0x140ea6a00
bool PlayerCharacter::GetCanForceGreet()
{
    bool result = false;
    uint32_t tmp;
    const uint32_t* handle = AIProcess_GetCurrentFurnitureHandle(process, &tmp);
    SmartPtr_14000ac90 spfur;
    spfur.ptr = 0;
    ResolveHandle_14000ac90(handle, spfur);
    UI* ui = DAT_1458d0898;
    if ((!ui->GetMenuOpen(InterfaceStrings::QVATSMenu())
         && !DAT_1458ceb30->IsCraftingMenuOpen()
         && !Slot225()
         && !Slot223()
         && DAT_1458ceb30->flag4c == false)
        || ((bool)((flags2d0 >> 30) & 1) && IsAlarmed()))
    {
        result = true;
    }
    if (spfur.ptr)
    {
        HandleRefObject_140ea6a00* o = &spfur.ptr->handleRefObject;
        if (((_InterlockedExchangeAdd(&o->count, -1) - 1) & 0x3ff) == 0)
            o->DeleteThis();
    }
    return result;
}
}   // namespace f4m_140ea6a00

// @f4 0x140ea6b30
namespace f4m_140ea6b30 {
// Answers whether the flag at offset 0xcf0 is set.
bool FUN_140ea6b30(const char* object)
{
    return object[0xcf0] != 0;
}
}   // namespace f4m_140ea6b30

// @f4 0x140ea6b50
namespace f4m_140ea6b50 {
// The object whose counter and flag are updated.
struct Self
{
    unsigned char pad[0xbf0];
    volatile uint32_t count;  // 0xbf0
    unsigned char pad2[0xfc];
    volatile uint8_t flag;    // 0xcf0
};

// Marks the flag and counts one more.
extern "C" void FUN_140ea6b50(Self* self)
{
    self->flag = 1;
    ++self->count;
}
}   // namespace f4m_140ea6b50

// @f4 0x140ea6b70
namespace f4m_140ea6b70 {
struct Flags
{
	char pad00[0xdfd];
	unsigned char ucLow : 5;
	unsigned char ucField : 1;
};

bool FUN_140ea6b70(const Flags* apThis)
{
	return apThis->ucField;
}
}   // namespace f4m_140ea6b70

// @f4 0x140ea6b90
namespace f4m_140ea6b90 {
extern "C" void FUN_140ea6b90(void* rcx, uint32_t edx)
{
    uint8_t* target = (uint8_t*)rcx + 0xdfd;

    uint32_t check = edx;
    uint8_t bit = static_cast<uint8_t>(check & 1);
    uint8_t shifted = static_cast<uint8_t>(bit << 5);

    *target = (*target & 0xdf) | shifted;
}
}   // namespace f4m_140ea6b90
