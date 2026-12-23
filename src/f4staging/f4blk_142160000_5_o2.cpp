// src/f4staging/f4blk_142160000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdlib.h>
#include <stdio.h>
#include <wchar.h>
#include <math.h>

// @f4 0x142165000
namespace f4m_142165000 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ec05e0[];
void FUN_14205f840(void*);

void* FUN_142165000(Object* apArg1)
{
    FUN_14205f840(apArg1);
    apArg1->m0 = DAT_142ec05e0;
    return apArg1;
}
}   // namespace f4m_142165000

// @f4 0x142165030
namespace f4m_142165030 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x70];
    int m78; // +0x78
};

extern unsigned char DAT_142ec0500[];
void FUN_14205ef80(void*);

void* FUN_142165030(Object* apArg1)
{
    FUN_14205ef80(apArg1);
    apArg1->m0 = DAT_142ec0500;
    apArg1->m78 = 1;
    return apArg1;
}
}   // namespace f4m_142165030

// @f4 0x1421650a0
namespace f4m_1421650a0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x70];
    int m78; // +0x78
};

extern unsigned char DAT_142ebfc60[];
void FUN_142064560(void*);

void* FUN_1421650a0(Object* apArg1)
{
    FUN_142064560(apArg1);
    apArg1->m0 = DAT_142ebfc60;
    apArg1->m78 = 0x10;
    return apArg1;
}
}   // namespace f4m_1421650a0

// @f4 0x1421650d0
namespace f4m_1421650d0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ebfcc0[];
void FUN_14205f840(void*);

void* FUN_1421650d0(Object* apArg1)
{
    FUN_14205f840(apArg1);
    apArg1->m0 = DAT_142ebfcc0;
    return apArg1;
}
}   // namespace f4m_1421650d0

// @f4 0x142165100
namespace f4m_142165100 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x70];
    int m78; // +0x78
};

extern unsigned char DAT_142ebfbe0[];
void FUN_14205ef80(void*);

void* FUN_142165100(Object* apArg1)
{
    FUN_14205ef80(apArg1);
    apArg1->m0 = DAT_142ebfbe0;
    apArg1->m78 = 0x10;
    return apArg1;
}
}   // namespace f4m_142165100

// @f4 0x1421652a0
namespace f4m_1421652a0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ebfb40[];
void FUN_142060270(void*);

void* FUN_1421652a0(Object* apArg1)
{
    FUN_142060270(apArg1);
    apArg1->m0 = DAT_142ebfb40;
    return apArg1;
}
}   // namespace f4m_1421652a0

// @f4 0x1421652d0
namespace f4m_1421652d0 {
extern uint8_t DAT_142ebf030[];
extern void FUN_142166240(void);

uint64_t * FUN_1421652d0(uint64_t *argument1,uint64_t argument2,uint64_t argument3,uint64_t argument4)
{
  FUN_142166240();
  argument1[9] = argument3;
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ebf030);
  argument1[10] = argument4;
  return argument1;
}
}   // namespace f4m_1421652d0

// @f4 0x142165360
namespace f4m_142165360 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ebe990[];
void FUN_14205f840(void*);

void* FUN_142165360(Object* apArg1)
{
    FUN_14205f840(apArg1);
    apArg1->m0 = DAT_142ebe990;
    return apArg1;
}
}   // namespace f4m_142165360

// @f4 0x142165390
namespace f4m_142165390 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x80];
    unsigned char m88; // +0x88
};

struct Object2
{
    uint8_t pad0[0x30];
    Object3* m30; // +0x30
};

struct Object3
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
    virtual Object4* vf10(int, int);
};

struct Object4
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ebdd60[];
extern unsigned char DAT_142ebf6f0[];
extern unsigned char DAT_142ebf770[];
extern unsigned char DAT_142ebf840[];
void* FUN_14205ef80(Object4*, void*, void*);
void* FUN_14205f840(Object4*, void*);
void* FUN_1420644b0(void*, void*);
void* FUN_1420cfe40(void*, Object4*);
void* FUN_1420d17d0(void*, Object4*);

void* FUN_142165390(Object* apArg1, Object2* apArg2)
{
    FUN_1420644b0(apArg1, apArg2);
    apArg1->m0 = DAT_142ebf840;
    Object3* value2 = apArg2->m30;
    Object4* result2 = (Object4*)(apArg2->m30->vf10(0xf0, 0));
    Object4* value6;
    if (result2 != 0)
    {
        FUN_14205ef80(result2, apArg2, DAT_142ebdd60);
        result2->m0 = DAT_142ebf6f0;
        value6 = result2;
    }
    else
    {
        value6 = 0;
    }
    FUN_1420cfe40(apArg1, value6);
    Object4* result5 = (Object4*)(value2->vf10(0 + 0x50, 0));
    Object4* value11;
    if (result5 != 0)
    {
        FUN_14205f840(result5, apArg1);
        result5->m0 = DAT_142ebf770;
        value11 = result5;
    }
    else
    {
        value11 = 0;
    }
    FUN_1420d17d0(&apArg1->m88, value11);
    return apArg1;
}
}   // namespace f4m_142165390

// @f4 0x142165460
namespace f4m_142165460 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ebf770[];
void FUN_14205f840(void*);

void* FUN_142165460(Object* apArg1)
{
    FUN_14205f840(apArg1);
    apArg1->m0 = DAT_142ebf770;
    return apArg1;
}
}   // namespace f4m_142165460

// @f4 0x142165490
namespace f4m_142165490 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ebf6f0[];
void FUN_14205ef80(void*);

void* FUN_142165490(Object* apArg1)
{
    FUN_14205ef80(apArg1);
    apArg1->m0 = DAT_142ebf6f0;
    return apArg1;
}
}   // namespace f4m_142165490

// @f4 0x142165520
namespace f4m_142165520 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x70];
    int m78; // +0x78
};

extern unsigned char DAT_142ec1300[];
void FUN_142064560(void*);

void* FUN_142165520(Object* apArg1)
{
    FUN_142064560(apArg1);
    apArg1->m0 = DAT_142ec1300;
    apArg1->m78 = 8;
    return apArg1;
}
}   // namespace f4m_142165520

// @f4 0x142165550
namespace f4m_142165550 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ec1360[];
void FUN_14205f840(void*);

void* FUN_142165550(Object* apArg1)
{
    FUN_14205f840(apArg1);
    apArg1->m0 = DAT_142ec1360;
    return apArg1;
}
}   // namespace f4m_142165550

// @f4 0x142165580
namespace f4m_142165580 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x70];
    int m78; // +0x78
};

extern unsigned char DAT_142ec1280[];
void FUN_14205ef80(void*);

void* FUN_142165580(Object* apArg1)
{
    FUN_14205ef80(apArg1);
    apArg1->m0 = DAT_142ec1280;
    apArg1->m78 = 8;
    return apArg1;
}
}   // namespace f4m_142165580

// @f4 0x1421655b0
namespace f4m_1421655b0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x38];
    int m40; // +0x40
    unsigned char m44; // +0x44
    uint8_t pad45[0x3];
    void* m48; // +0x48
};

extern unsigned char DAT_142ec11e0[];
void FUN_142060270(void*);

void* FUN_1421655b0(Object* apArg1)
{
    FUN_142060270(apArg1);
    apArg1->m0 = DAT_142ec11e0;
    apArg1->m40 = 0;
    apArg1->m44 = 0;
    apArg1->m48 = 0;
    return apArg1;
}
}   // namespace f4m_1421655b0

// @f4 0x1421655e0
namespace f4m_1421655e0 {
namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl {
class Date;
}
}
}
}
}
uint8_t * FUN_1421655e0(uint8_t *self,double a1,double a2);
namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl {
class Date {
public:
    static int DateFromTime(double);
    static int MonthFromYearDay(int, int);
    static double YearFromTime(double);
};
}
}
}
}
}

uint8_t * FUN_1421655e0(uint8_t *self,double a1,double a2)
{
    int v1;
    double v2;
    double v3;
    double v4;
    double v5;
    double v6;
    double v7;

    *(double *)(self + 0x20) = a2;
    v7 = a1 + a2;
    v2 = Scaleform::GFx::AS3::Instances::fl::Date::YearFromTime(v7);
    *(double *)self = v2;
    v3 = floor(v7 / 86400000.0);
    v4 = floor((v2 - 1969.0) * 0.25);
    v5 = floor((v2 - 1901.0) / 100.0);
    v6 = floor((v2 - 1601.0) / 400.0);
    v1 = Scaleform::GFx::AS3::Instances::fl::Date::MonthFromYearDay((int)v2, (int)(v3 - (((v4 + (v2 - 1970.0) * 365.0) - v5) + v6)));
    *(double *)(self + 8) = (double)v1;
    v1 = Scaleform::GFx::AS3::Instances::fl::Date::DateFromTime(v7);
    *(double *)(self + 0x10) = (double)v1;
    v7 = fmod(v7,86400000.0);
    if (0.0 > v7) {
        v7 = v7 + 86400000.0;
    }
    *(double *)(self + 0x18) = v7;
    return self;
}
}   // namespace f4m_1421655e0

// @f4 0x142165720
namespace f4m_142165720 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ec0dc0[];
void FUN_142064560(void*);

void* FUN_142165720(Object* apArg1)
{
    FUN_142064560(apArg1);
    apArg1->m0 = DAT_142ec0dc0;
    return apArg1;
}
}   // namespace f4m_142165720

// @f4 0x142165750
namespace f4m_142165750 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ec2b90[];
void FUN_142064560(void*);

void* FUN_142165750(Object* apArg1)
{
    FUN_142064560(apArg1);
    apArg1->m0 = DAT_142ec2b90;
    return apArg1;
}
}   // namespace f4m_142165750

// @f4 0x142165780
namespace f4m_142165780 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ec2bf0[];
void FUN_14205f840(void*);

void* FUN_142165780(Object* apArg1)
{
    FUN_14205f840(apArg1);
    apArg1->m0 = DAT_142ec2bf0;
    return apArg1;
}
}   // namespace f4m_142165780

// @f4 0x1421657b0
namespace f4m_1421657b0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ec2b10[];
void FUN_14205ef80(void*);

void* FUN_1421657b0(Object* apArg1)
{
    FUN_14205ef80(apArg1);
    apArg1->m0 = DAT_142ec2b10;
    return apArg1;
}
}   // namespace f4m_1421657b0

// @f4 0x1421657e0
namespace f4m_1421657e0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x20];
    Object2* m28; // +0x28
    uint8_t pad30[0x10];
    void* m40; // +0x40
    unsigned char m48; // +0x48
    uint8_t pad49[0x7];
    void* m50; // +0x50
    void* m58; // +0x58
    void* m60; // +0x60
};

struct Object2
{
    uint8_t pad0[0x80];
    void* m80; // +0x80
};

struct Object3
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

extern unsigned char DAT_142ec2a70[];
void* FUN_142060270(void*);
Object3* FUN_1420a6360(void*);
void* FUN_142122ec0(void*);

void* FUN_1421657e0(Object* apArg1)
{
    FUN_142060270(apArg1);
    (&apArg1->m0)[0] = DAT_142ec2a70;
    auto t1 = apArg1->m28->m80;
    Object3* result2 = (Object3*)FUN_1420a6360(t1);
    apArg1->m40 = result2;
    if (result2)
    {
        result2->m20 = (result2->m20 + 1) & 0x8fbfffff;
    }
    FUN_142122ec0(&apArg1->m48);
    apArg1->m50 = 0;
    apArg1->m58 = 0;
    (&apArg1->m60)[0] = 0;
    return apArg1;
}
}   // namespace f4m_1421657e0

// @f4 0x142165860
namespace f4m_142165860 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ec0c90[];
void FUN_142064560(void*);

void* FUN_142165860(Object* apArg1)
{
    FUN_142064560(apArg1);
    apArg1->m0 = DAT_142ec0c90;
    return apArg1;
}
}   // namespace f4m_142165860

// @f4 0x142165890
namespace f4m_142165890 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ec0cf0[];
void FUN_14205f840(void*);

void* FUN_142165890(Object* apArg1)
{
    FUN_14205f840(apArg1);
    apArg1->m0 = DAT_142ec0cf0;
    return apArg1;
}
}   // namespace f4m_142165890

// @f4 0x1421658c0
namespace f4m_1421658c0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ec0c10[];
void FUN_14205ef80(void*);

void* FUN_1421658c0(Object* apArg1)
{
    FUN_14205ef80(apArg1);
    apArg1->m0 = DAT_142ec0c10;
    return apArg1;
}
}   // namespace f4m_1421658c0

// @f4 0x1421658f0
namespace f4m_1421658f0 {
extern const unsigned char DAT_142ec0b70[];

namespace Scaleform {
namespace GFx {

class ASStringNode {
public:
    unsigned char pad[0x18];
    int RefCount; // 0x18

    void ReleaseNode();
};

class ASString {
public:
    ASStringNode* pNode;
};

class StringManager {
public:
    unsigned char pad[0x40];
    ASStringNode EmptyStringNode; // 0x40
};

class MemoryContext { // src: reasoned
public:
    unsigned char pad[0x208];
    StringManager* pStringManager; // 0x208
};

class VM {
public:
    unsigned char pad[0x10];
    MemoryContext* StringManagerRef; // 0x10
};

namespace AS3 {

namespace InstanceTraits {

class Traits {
public:
    virtual void Vf0();
    virtual void Vf1();
    virtual void Vf2();
    virtual void Vf3();
    virtual ASString* GetName(ASString* pstr); // 0x20

    unsigned char pad[0x78];
    VM* pVM; // 0x80
};

}

class Instance {
public:
    void* pVftable;          // 0x00
    unsigned char pad[0x20]; // 0x08
    InstanceTraits::Traits* pTraits; // 0x28

    Instance(InstanceTraits::Traits& t);
};

namespace Instances {
namespace fl {

class Error : public Instance {
public:
    unsigned char pad30[0x10]; // 0x30
    ASString message;          // 0x40
    ASString name;             // 0x48
    int ID;                    // 0x50

protected:
    Error(InstanceTraits::Traits& t);
};

// src: PC_PDB_2019 0x1421658f0
Error::Error(InstanceTraits::Traits& t)
    : Instance(t)
{
    pVftable = (void*)DAT_142ec0b70;

    ASString emptyName;

    ASStringNode* pEmptyMessage = &pTraits->pVM->StringManagerRef->pStringManager->EmptyStringNode;
    message.pNode = pEmptyMessage;
    ++pEmptyMessage->RefCount;

    ASStringNode* pEmptyName = &pTraits->pVM->StringManagerRef->pStringManager->EmptyStringNode;
    name.pNode = pEmptyName;
    ++pEmptyName->RefCount;

    ID = 0;

    ASStringNode* pClassName = t.GetName(&emptyName)->pNode;
    ++pClassName->RefCount;

    ASStringNode* pOldName = name.pNode;
    if (--pOldName->RefCount == 0)
        pOldName->ReleaseNode();

    name.pNode = pClassName;

    ASStringNode* pEmptyNameNode = emptyName.pNode;
    if (--pEmptyNameNode->RefCount == 0)
        pEmptyNameNode->ReleaseNode();
}

} // namespace fl
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1421658f0

// @f4 0x1421659a0
namespace f4m_1421659a0 {
extern uint8_t DAT_142ec0b70[];

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace InstanceTraits {
class Traits;
}
}
}
}

struct ASStringNode_1421659a0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t refCount;
};

struct ASStringManagerOwner_1421659a0 {
    uint8_t unk00[0x40];
    ASStringNode_1421659a0 node;
};

struct TraitsContext_1421659a0 {
    uint8_t unk00[0x208];
    ASStringManagerOwner_1421659a0* owner;
};

struct VMData_1421659a0 {
    uint8_t unk00[0x10];
    TraitsContext_1421659a0* context;
};

struct InstanceExtra_1421659a0 {
    uint8_t unk00[0x80];
    VMData_1421659a0* data;
};

struct ErrorBase_1421659a0 {
    void* vtable;
    uint8_t unk08[0x20];
    InstanceExtra_1421659a0* field28;
    uint8_t unk30[0x10];
    ASStringNode_1421659a0* message;
    ASStringNode_1421659a0* name;
    int ID;
};

extern "C" void FUN_142060270(ErrorBase_1421659a0* obj, Scaleform::GFx::AS3::InstanceTraits::Traits& t);
extern "C" ASStringNode_1421659a0* FUN_1421abe60(ASStringManagerOwner_1421659a0* owner, const char* name, uint64_t length, uint64_t flags);

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl {

class Error : public ErrorBase_1421659a0 {
public:
    // src: PC_PDB_2019 0x1421659a0
    Error(InstanceTraits::Traits& t, int id);
};

Error::Error(InstanceTraits::Traits& t, int id)
{
    FUN_142060270(this, t);
    this->vtable = DAT_142ec0b70;

    InstanceExtra_1421659a0* extra = this->field28;
    VMData_1421659a0* data = extra->data;
    TraitsContext_1421659a0* context = data->context;
    ASStringManagerOwner_1421659a0* owner = context->owner;

    ASStringNode_1421659a0* node = (ASStringNode_1421659a0*)((uint8_t*)owner + 0x40);
    this->message = node;
    ++node->refCount;

    extra = this->field28;
    data = extra->data;
    context = data->context;
    owner = context->owner;

    this->name = FUN_1421abe60(owner, "Error", 5, 0);
    ++this->name->refCount;
    this->ID = id;
}

}
}
}
}
}
}   // namespace f4m_1421659a0

// @f4 0x142165a30
namespace f4m_142165a30 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ec0e20[];
void FUN_142064560(void*);

void* FUN_142165a30(Object* apArg1)
{
    FUN_142064560(apArg1);
    apArg1->m0 = DAT_142ec0e20;
    return apArg1;
}
}   // namespace f4m_142165a30

// @f4 0x142165a60
namespace f4m_142165a60 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;
struct Object8;
struct Object9;
struct Object10;
struct Object11;
struct Object12;

struct Object
{
    void* m0;
    uint8_t pad8[0x70];
    int m78;
    uint8_t pad7c[0x54];
    Object5* md0;
    Object7* md8;
    Object9* me0;
    Object11* me8;
};

struct Object2
{
    bool pad0[0x30];
    Object3* m30;
};

struct Object3
{
    virtual void vf1();
    virtual void vf0();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf9();
    virtual void vf8();
    virtual Object4* vf10(int, int);
};

struct Object4
{
    void* m0;
    uint8_t pad8[0x18];
    int m20;
    uint8_t pad24[0x54];
    int m78;
    uint8_t pad7c[0x74];
    int mf0;
    uint8_t padf4[0x4];
    void* mf8;
    void* m100;
};

struct Object5
{
    uint8_t pad0[0x20];
    int m20;
    uint8_t pad24[0x64];
    Object6* m88;
};

struct Object6
{
    uint8_t pad0[0x20];
    int m20;
};

struct Object7
{
    uint8_t pad0[0x20];
    int m20;
    uint8_t pad24[0x64];
    Object8* m88;
};

struct Object8
{
    uint8_t pad0[0x20];
    int m20;
};

struct Object9
{
    uint8_t pad0[0x20];
    int m20;
    uint8_t pad24[0x64];
    Object10* m88;
};

struct Object10
{
    uint8_t pad0[0x20];
    int m20;
};

struct Object11
{
    uint8_t pad0[0x20];
    int m20;
    uint8_t pad24[0x64];
    Object12* m88;
};

struct Object12
{
    uint8_t pad0[0x20];
    int m20;
};

extern unsigned char DAT_142ebc7d0[];
extern unsigned char DAT_142ebde80[];
extern unsigned char DAT_142ebdee0[];
extern unsigned char DAT_142ebf270[];
extern unsigned char DAT_142ebf2f0[];
extern unsigned char DAT_142ebf370[];
extern unsigned char DAT_142ebf3d0[];
void* FUN_14205ef80(Object4*, void*, void*);
void* FUN_14205f840(Object4*, void*);
void* FUN_142064560(void*, void*, void*);
void* FUN_1420797a0(Object4*, void*, void*);
void* FUN_1420c6790(void*);
void* FUN_1420cfe40(void*, Object4*);
void* FUN_142166a90(Object4*, void*);
void* FUN_1421678f0(Object4*, void*);
void* FUN_142167e00(Object4*, void*);
void* FUN_14219afa0(Object4*);

void* FUN_142165a60(Object* apArg1, Object2* apArg2, void* apArg3)
{
    FUN_142064560(apArg1, apArg2, apArg3);
    apArg1->m0 = DAT_142ebf370;
    (&apArg1->md0)[0] = 0;
    apArg1->md8 = 0;
    apArg1->me0 = 0;
    apArg1->me8 = 0;
    Object3* value2;
    apArg1->m78 = 9;
    value2 = apArg2->m30;
    Object4* result2 = (Object4*)(apArg2->m30->vf10(0x108, 0));
    Object4* value7;
    if (result2 != 0)
    {
        FUN_14205ef80(result2, apArg2, apArg3);
        result2->m0 = DAT_142ebf2f0;
        (&result2->mf0)[0] = 0;
        result2->mf8 = 0;
        result2->m100 = 0;
        result2->m78 = 9;
        FUN_14219afa0(result2);
        value7 = result2;
    }
    else
    {
        value7 = 0;
    }
    FUN_1420cfe40(apArg1, value7);
    Object4* result6 = (Object4*)(value2->vf10(0 + 0x50, 0));
    Object4* value12;
    if (result6)
    {
        FUN_14205f840(result6, apArg1);
        result6->m0 = DAT_142ebf3d0;
        value12 = result6;
    }
    else
    {
        value12 = 0;
    }
    Object4* result8 = (Object4*)(apArg2->m30->vf10(0xf0, 0));
    void* value16;
    if (result8 != 0)
    {
        void* result9 = FUN_1421678f0(result8, apArg2);
        value16 = result9;
    }
    else
    {
        value16 = 0;
    }
    if ((void*)value16 != (void*)apArg1->md0)
    {
        if (apArg1->md0 != 0)
        {
            if ((((unsigned __int64)apArg1->md0) & 1) != 0)
            {
                apArg1->md0 = (Object5*)((uint8_t*)apArg1->md0 - 1);
            }
            else
            {
                if ((apArg1->md0->m20 & 0x3fffff) != 0)
                {
                    void* value18 = apArg1->md0;
                    apArg1->md0->m20 = apArg1->md0->m20 - 1;
                    FUN_1420c6790(value18);
                }
            }
        }
        apArg1->md0 = (Object5*)value16;
    }
    if (value12 != 0)
    {
        value12->m20 = (value12->m20 + 1) & 0x8fbfffff;
    }
    void* value28 = apArg1->md0;
    if ((void*)value12 != (void*)apArg1->md0->m88)
    {
        Object5* value27 = apArg1->md0;
        if (apArg1->md0->m88 != 0)
        {
            void* value26;
            if (0 != (((unsigned __int64)apArg1->md0->m88) & 1))
            {
                void* value20 = apArg1->md0;
                apArg1->md0->m88 = (Object6*)((uint8_t*)apArg1->md0->m88 - 1);
                value26 = value20;
            }
            else
            {
                void* value25 = apArg1->md0;
                if ((0x3fffff & apArg1->md0->m88->m20) != 0)
                {
                    void* value22 = apArg1->md0;
                    void* value23 = apArg1->md0->m88;
                    apArg1->md0->m88->m20 = apArg1->md0->m88->m20 - 1;
                    FUN_1420c6790(value23);
                    value25 = value22;
                }
                value26 = value25;
            }
            value27 = (Object5*)value26;
        }
        value27->m88 = (Object6*)value12;
        value28 = value27;
    }
    Object4* result12 = (Object4*)(apArg2->m30->vf10(0xf0, 0));
    Object4* value33;
    if (result12 != 0)
    {
        FUN_14205ef80(result12, apArg2, DAT_142ebdee0);
        result12->m0 = DAT_142ebf270;
        result12->m78 = 9;
        FUN_1420797a0(result12, DAT_142ebde80, DAT_142ebc7d0);
        value33 = result12;
    }
    else
    {
        value33 = 0;
    }
    if ((void*)value33 != (void*)apArg1->md8)
    {
        if (apArg1->md8 != 0)
        {
            if ((((unsigned __int64)apArg1->md8) & 1) != 0)
            {
                apArg1->md8 = (Object7*)((uint8_t*)apArg1->md8 - 1);
            }
            else
            {
                if ((apArg1->md8->m20 & 0x3fffff) != 0)
                {
                    void* value35 = apArg1->md8;
                    auto t1 = apArg1->md8->m20;
                    apArg1->md8->m20 = t1 - 1;
                    FUN_1420c6790(value35);
                }
            }
        }
        apArg1->md8 = (Object7*)value33;
    }
    if (value12 != 0)
    {
        value12->m20 = (value12->m20 + 1) & 0x8fbfffff;
    }
    void* value45 = apArg1->md8;
    if ((void*)value12 != (void*)apArg1->md8->m88)
    {
        Object7* value44 = apArg1->md8;
        if (apArg1->md8->m88 != 0)
        {
            void* value43;
            if ((((unsigned __int64)apArg1->md8->m88) & 1) != 0)
            {
                void* value37 = apArg1->md8;
                apArg1->md8->m88 = (Object8*)((uint8_t*)apArg1->md8->m88 - 1);
                value43 = value37;
            }
            else
            {
                void* value42 = apArg1->md8;
                if ((apArg1->md8->m88->m20 & 0x3fffff) != 0)
                {
                    void* value40 = apArg1->md8->m88;
                    void* value39 = apArg1->md8;
                    apArg1->md8->m88->m20 = apArg1->md8->m88->m20 - 1;
                    FUN_1420c6790(value40);
                    value42 = value39;
                }
                value43 = value42;
            }
            value44 = (Object7*)value43;
        }
        value44->m88 = (Object8*)value12;
        value45 = value44;
    }
    Object4* __restrict result17 = (Object4*)(apArg2->m30->vf10(0xf0, 0));
    void* value49;
    if (result17 != 0)
    {
        value49 = (FUN_142166a90(result17, apArg2));
    }
    else
    {
        value49 = 0;
    }
    if ((void*)value49 != (void*)apArg1->me0)
    {
        if (apArg1->me0 != 0)
        {
            if ((((unsigned __int64)apArg1->me0) & 1) != 0)
            {
                apArg1->me0 = (Object9*)((uint8_t*)apArg1->me0 - 1);
            }
            else
            {
                if ((apArg1->me0->m20 & 0x3fffff) != 0)
                {
                    void* value51 = apArg1->me0;
                    apArg1->me0->m20 = apArg1->me0->m20 - 1;
                    FUN_1420c6790(value51);
                }
            }
        }
        apArg1->me0 = (Object9*)value49;
    }
    if (value12 != 0)
    {
        value12->m20 = (value12->m20 + 1) & 0x8fbfffff;
    }
    void* value61 = apArg1->me0;
    if ((void*)value12 != (void*)apArg1->me0->m88)
    {
        Object9* __restrict value60 = apArg1->me0;
        if (apArg1->me0->m88 != 0)
        {
            void* value59;
            if ((((unsigned __int64)apArg1->me0->m88) & 1) != 0)
            {
                void* value53 = apArg1->me0;
                apArg1->me0->m88 = (Object10*)((uint8_t*)apArg1->me0->m88 - 1);
                value59 = value53;
            }
            else
            {
                void* value58 = apArg1->me0;
                if ((apArg1->me0->m88->m20 & 0x3fffff) != 0)
                {
                    void* value55 = apArg1->me0;
                    void* value56 = apArg1->me0->m88;
                    apArg1->me0->m88->m20 = apArg1->me0->m88->m20 - 1;
                    FUN_1420c6790(value56);
                    value58 = value55;
                }
                value59 = value58;
            }
            value60 = (Object9*)value59;
        }
        value60->m88 = (Object10*)value12;
        value61 = value60;
    }
    Object4* result21 = (Object4*)(apArg2->m30->vf10(0xf0, 0));
    void* value64;
    if (result21 != 0)
    {
        value64 = FUN_142167e00(result21, apArg2);
    }
    else
    {
        value64 = 0;
    }
    if ((void*)value64 != (void*)apArg1->me8)
    {
        if (apArg1->me8 != 0)
        {
            if ((((unsigned __int64)apArg1->me8) & 1) != 0)
            {
                apArg1->me8 = (Object11*)((uint8_t*)apArg1->me8 - 1);
            }
            else
            {
                if ((apArg1->me8->m20 & 0x3fffff) != 0)
                {
                    void* value66 = apArg1->me8;
                    apArg1->me8->m20 = apArg1->me8->m20 - 1;
                    FUN_1420c6790(value66);
                }
            }
        }
        apArg1->me8 = (Object11*)value64;
    }
    if (value12 != 0)
    {
        value12->m20 = (value12->m20 + 1) & 0x8fbfffff;
    }
    void* value76 = apArg1->me8;
    if ((void*)value12 != (void*)apArg1->me8->m88)
    {
        Object11* value75 = apArg1->me8;
        if (apArg1->me8->m88 != 0)
        {
            void* value74;
            if ((((unsigned __int64)apArg1->me8->m88) & 1) != 0)
            {
                void* value68 = apArg1->me8;
                apArg1->me8->m88 = (Object12*)((uint8_t*)apArg1->me8->m88 - 1);
                value74 = value68;
            }
            else
            {
                void* value73 = apArg1->me8;
                if ((apArg1->me8->m88->m20 & 0x3fffff) != 0)
                {
                    void* value70 = apArg1->me8;
                    void* value71 = apArg1->me8->m88;
                    apArg1->me8->m88->m20 = apArg1->me8->m88->m20 - 1;
                    FUN_1420c6790(value71);
                    value73 = value70;
                }
                value74 = value73;
            }
            value75 = (Object11*)value74;
        }
        value75->m88 = (Object12*)value12;
        value76 = value75;
    }
    return apArg1;
}
}   // namespace f4m_142165a60

// @f4 0x142165e90
namespace f4m_142165e90 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ebf3d0[];
void FUN_14205f840(void*);

void* FUN_142165e90(Object* apArg1)
{
    FUN_14205f840(apArg1);
    apArg1->m0 = DAT_142ebf3d0;
    return apArg1;
}
}   // namespace f4m_142165e90

// @f4 0x142165ec0
namespace f4m_142165ec0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x70];
    int m78; // +0x78
    uint8_t pad7c[0x74];
    int mf0; // +0xf0
    uint8_t padf4[0x4];
    void* mf8; // +0xf8
    void* m100; // +0x100
};

extern unsigned char DAT_142ebf2f0[];
void FUN_14205ef80(void*);
void FUN_14219afa0(void*);

void* FUN_142165ec0(Object* apArg1)
{
    FUN_14205ef80(apArg1);
    apArg1->m0 = DAT_142ebf2f0;
    apArg1->mf0 = 0;
    apArg1->mf8 = 0;
    apArg1->m100 = 0;
    apArg1->m78 = 9;
    FUN_14219afa0(apArg1);
    return apArg1;
}
}   // namespace f4m_142165ec0

// @f4 0x142165f10
namespace f4m_142165f10 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x20];
    int m20; // +0x20
    uint8_t pad24[0x4];
    Object4* m28; // +0x28
};

struct Object2
{
    void* m0; // +0x0
    uint8_t pad8[0x70];
    int m78; // +0x78
    uint8_t pad7c[0xc];
    unsigned char m88; // +0x88
    uint8_t pad89[0x67];
    int mf0; // +0xf0
    uint8_t padf4[0x4];
    void* mf8; // +0xf8
    void* m100; // +0x100
};

struct Object3
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

struct Object4
{
    uint8_t pad0[0x1e8];
    Object5* m1e8; // +0x1e8
};

struct Object5
{
    uint8_t pad0[0xc8];
    void* mc8; // +0xc8
};

extern unsigned char DAT_142ebf2f0[];
void FUN_14205ef80(void*, void*, void*, int);
void* FUN_1420a3b70(void*);
void FUN_1420d17d0(void*, void*);
void FUN_14219afa0(void*);

void* FUN_142165f10(Object2* apArg1, Object* apArg2, void* apArg3, int apArg4, Object3* apArg5)
{
    FUN_14205ef80(apArg1, apArg2->m28, apArg3, apArg4);
    apArg1->m0 = DAT_142ebf2f0;
    (&apArg1->mf0)[0] = apArg4;
    apArg1->mf8 = apArg2;
    apArg2->m20 = (apArg2->m20 + 1) & 0x8fbfffff;
    apArg1->m100 = apArg5;
    if (apArg5 != 0)
    {
        apArg5->m20 = (apArg5->m20 + 1) & 0x8fbfffff;
    }
    void* result2 = FUN_1420a3b70(apArg2->m28->m1e8->mc8);
    FUN_1420d17d0(&apArg1->m88, result2);
    apArg1->m78 = 9;
    FUN_14219afa0(apArg1);
    return apArg1;
}
}   // namespace f4m_142165f10

// @f4 0x142165fc0
namespace f4m_142165fc0 {
struct Value
{
    uint32_t Flags;
    uint8_t pad4[0x4];
    uint64_t Bonus;
    uint64_t Val1;
    uint64_t Val2;
    __forceinline Value& operator=(const Value& rhs_)
    {
        Flags = rhs_.Flags;
        Bonus = rhs_.Bonus;
        Val1 = rhs_.Val1;
        Val2 = rhs_.Val2;
        memcpy(pad4, rhs_.pad4, sizeof(pad4));
        return *this;
    }
};

struct PageEntry
{
    uint64_t pad0;
    uint64_t m8;
    bool pad10[0x78];
};

struct ArrayPaged
{
    uint64_t NumPages;
    uint64_t Size;
    uint64_t MaxPages;
    void* m18;
    PageEntry** Pages;

    uint64_t GetSize() const { return Size; }
    const PageEntry& Back() const { return Pages[(Size - 1) >> 6][(Size - 1) & 0x3f]; }
};

struct VMAbcFile
{
    uint8_t pad0[0x88];
    Value* m88;
    uint64_t m90;
    uint8_t pad98[0x50];
    ArrayPaged Methods;
};

struct Traits
{
    uint8_t pad0[0x80];
    VMAbcFile* vm;
};

struct ValueArrayDH
{
    Value* Data;
    uint64_t Size;
    uint64_t Capacity;
    void* Heap;
};

struct Function
{
    void* vtable;
    char pad8[0x20];
    Traits* traits;
    uint8_t pad30[0x18];
    ValueArrayDH StoredScopeStack;

    Function* FUN_142165fc0(Traits& tr, const ValueArrayDH& ss);
};

extern char DAT_142ebeeb0[];
void* FUN_142166240(void*, void*);
void FUN_14205a1e0(void*, const void*);
void FUN_1420cbf50(int64_t*, uint64_t, uint64_t);
extern "C" void FUN_14207db50(void*);
extern "C" void FUN_14207dae0(void*);

static inline void PushBack(ValueArrayDH& arr, Value* src)
{
    FUN_1420cbf50((int64_t*)&arr, (uint64_t)arr.Heap, arr.Size + 1);
    Value* dst = (&arr.Data)[0] + arr.Size - 0x1;
    if (dst != nullptr)
    {
        (&dst->Flags)[0] = src->Flags;
        dst->Bonus = src->Bonus;
        (&dst->Val1)[0] = (&src->Val1)[0];
        dst->Val2 = src->Val2;
        uint32_t flags = src->Flags;
        if ((int)(flags & 0x1f) > 9)
        {
            if (((uint8_t)(flags >> 9) & 1) != 0)
            {
                FUN_14207db50(src);
            }
            else
            {
                FUN_14207dae0(src);
            }
        }
    }
}

template<class T> inline T QLoad(const T& v) { return v; }

Function* Function::FUN_142165fc0(Traits& tr, const ValueArrayDH& ss)
{
    FUN_142166240(this, &tr);
    ((void**)this)[0] = (void*)&DAT_142ebeeb0;
    FUN_14205a1e0(&this->StoredScopeStack, &ss);

    union { VMAbcFile* file; unsigned char pad_1[12]; };
    file = QLoad(this->traits->vm);
    uint64_t n = (&file->m90)[0];
    for (uint64_t i = (file->Methods.GetSize() == 0) ? 0 : file->Methods.Back().m8; i < n; ++i)
    {
        PushBack(this->StoredScopeStack, &file->m88[i]);
    }
    return (Function*)(this);
}
}   // namespace f4m_142165fc0
