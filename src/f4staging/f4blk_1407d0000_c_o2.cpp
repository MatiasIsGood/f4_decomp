// src/f4staging/f4blk_1407d0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1407dc230
namespace f4m_1407dc230 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    Object5* m10; // +0x10
    uint8_t pad18[0x18];
    Object4* m30; // +0x30
};

struct Object2
{
    uint8_t pad0[0x88];
    Object3* m88; // +0x88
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
    virtual void vf61(void*);
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};

struct Object5
{
    virtual void vf0(int);
    int m8; // +0x8
};


extern Object2* DAT_1458d0ab0;
extern int DAT_145c08e70;
extern unsigned char DAT_142c4cc38[];
extern unsigned char DAT_142d02ab8[];

void* FUN_1407dc230(Object* apArg1)
{
    apArg1->m0 = DAT_142d02ab8;
    if (DAT_1458d0ab0 != 0)
    {
        DAT_1458d0ab0->m88->vf61(apArg1->m30);
    }
    if (apArg1->m30 != 0)
    {
        Object4* value2 = apArg1->m30;
        apArg1->m30 = 0;
        long count0 = _InterlockedDecrement((long*)&value2->m8);
        if (count0 == 0)
        {
            value2->vf1();
        }
    }
    if (apArg1->m30 != 0)
    {
        Object4* value4 = apArg1->m30;
        if (_InterlockedDecrement((long*)&apArg1->m30->m8) == 0)
        {
            value4->vf1();
        }
    }
    if (apArg1->m10 != 0)
    {
        Object5* value6 = apArg1->m10;
        if (_InterlockedDecrement((long*)&apArg1->m10->m8) == 0)
        {
            value6->vf0(1);
        }
    }
    apArg1->m0 = DAT_142c4cc38;
    _InterlockedDecrement((long*)&DAT_145c08e70);
    return DAT_142c4cc38;
}
}   // namespace f4m_1407dc230

// @f4 0x1407dc2e0
namespace f4m_1407dc2e0 {
// addr: 0x1407dc2e0
// src: public symbol name, PC_PDB_2019 0x1407dc2e0

struct NiPoint3_1407dc2e0
{
    float x;
    float y;
    float z;
};

struct NiRTTI_1407dc2e0;
extern NiRTTI_1407dc2e0 DAT_146723080;

struct BSShaderProperty_1407dc2e0
{
    virtual void unk00();
    virtual void unk08();
    virtual const NiRTTI_1407dc2e0* GetRTTI() const;
    uint8_t pad08[0x7c];
    float fWaterHeight;
};

struct BSGeometry_1407dc2e0
{
    uint8_t pad00[0x138];
    BSShaderProperty_1407dc2e0* spShaderProperty;
};

struct NiAVObject_1407dc2e0
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual BSGeometry_1407dc2e0* IsGeometry();
    uint8_t pad08[0x58];
    NiPoint3_1407dc2e0 kLocalTranslate;
};

// function-local static update data and its init flag
extern float DAT_145a57b10;
extern void* DAT_145a57b18;
extern void* DAT_145a57b20;
extern unsigned int DAT_145a57b28;
extern unsigned int DAT_145a57b30;

void ProcessForwardableRequest(void* a, void* b);

struct TESWaterDisplacement_1407dc2e0
{
    uint8_t pad00[0x20];
    float fHeight;
    unsigned int uiStencilBit;
    unsigned char ucFlags;
    NiAVObject_1407dc2e0* spDisplacement;
};

void FUN_1407dc2e0(TESWaterDisplacement_1407dc2e0* self, const NiPoint3_1407dc2e0& arPos)
{
    self->fHeight = arPos.z;
    if (self->spDisplacement)
    {
        NiAVObject_1407dc2e0* obj = self->spDisplacement;
        NiPoint3_1407dc2e0 pos;
        pos.x = obj->kLocalTranslate.x;
        pos.y = obj->kLocalTranslate.y;
        pos.z = arPos.z;
        obj->kLocalTranslate = pos;
        BSGeometry_1407dc2e0* geom = self->spDisplacement->IsGeometry();
        if (geom)
        {
            BSShaderProperty_1407dc2e0* prop = geom->spShaderProperty;
            if (prop && prop->GetRTTI() == &DAT_146723080)
                prop->fWaterHeight = arPos.z;
        }
        if (!(DAT_145a57b30 & 1))
        {
            DAT_145a57b30 |= 1;
            DAT_145a57b18 = 0;
            DAT_145a57b20 = 0;
            DAT_145a57b28 = 0;
            DAT_145a57b10 = 0.0f;
        }
        ProcessForwardableRequest(self->spDisplacement, &DAT_145a57b10);
    }
}
}   // namespace f4m_1407dc2e0

// @f4 0x1407dc3c0
namespace f4m_1407dc3c0 {
extern "C" uint32_t DAT_145a57a94;

struct Cls_1407dc3c0 {
    uint8_t unk00[0x24];
    int field24;
    uint8_t unk28[0x8];
    void* field30;
};

struct Vtbl_1407dc3c0 {
    uint8_t unk00[0x40];
    void* (__fastcall* fn40)(void*);
};

struct Obj_1407dc3c0 {
    uint8_t unk00[0x138];
    void* field138;
};

extern "C" int FUN_1407dc3c0(Cls_1407dc3c0* self)
{
    if (self->field24 == 0) {
        uint32_t eax = DAT_145a57a94;
        if (eax < 7U) {
            eax = eax + 1;
            DAT_145a57a94 = eax;
            self->field24 = eax;
            void* p = self->field30;
            if (p != nullptr) {
                Vtbl_1407dc3c0* vtbl = *reinterpret_cast<Vtbl_1407dc3c0**>(p);
                void* r = vtbl->fn40(p);
                if (r != nullptr) {
                    uint32_t ecx = self->field24;
                    Obj_1407dc3c0* o = *reinterpret_cast<Obj_1407dc3c0**>(static_cast<uint8_t*>(r) + 0x138);
                    int edx = 1;
                    edx = edx << ecx;
                    *reinterpret_cast<int*>(reinterpret_cast<uint8_t*>(o) + 0x74) = edx;
                }
            }
        }
    }
    return self->field24;
}
}   // namespace f4m_1407dc3c0
