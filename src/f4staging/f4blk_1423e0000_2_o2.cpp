// src/f4staging/f4blk_1423e0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1423e2e80
namespace f4m_1423e2e80 {
extern "C" void FUN_14226e800(void* self, void* src, uint32_t zero);
extern "C" void FUN_14226f650(void* self, void* src);

struct Cls_1423e2e80 {
    uint8_t unk00[0x20];
    uint8_t unk20[0x50];
    uint8_t unk70[0x18];
    uint16_t unk88;
    uint16_t unk8a;
    uint16_t unk8c;
    uint16_t unk8e;
    uint16_t unk90;
    uint16_t unk92;
};

struct Src_1423e2e80 {
    uint8_t unk00[0x80];
    void* unk80;
    uint16_t unk88;
    uint16_t unk8a;
    uint16_t unk8c;
    uint16_t unk8e;
    uint16_t unk90;
    uint16_t unk92;
};

extern "C" Cls_1423e2e80* FUN_1423e2e80(Cls_1423e2e80* self, Src_1423e2e80* src)
{
    *reinterpret_cast<uint64_t*>(self->unk00) = *reinterpret_cast<uint64_t*>(src->unk00);
    *reinterpret_cast<uint64_t*>(self->unk00 + 8) = *reinterpret_cast<uint64_t*>(src->unk00 + 8);
    *reinterpret_cast<uint64_t*>(self->unk00 + 0x10) = *reinterpret_cast<uint64_t*>(src->unk00 + 0x10);
    *reinterpret_cast<uint64_t*>(self->unk00 + 0x18) = *reinterpret_cast<uint64_t*>(src->unk00 + 0x18);
    FUN_14226e800(self->unk20, src->unk00 + 0x20, 0);
    uint8_t* p = self->unk70;
    *reinterpret_cast<uint32_t*>(p + 8) = 1;
    *reinterpret_cast<uint64_t*>(p) = 0;
    *reinterpret_cast<uint64_t*>(p + 0x10) = 0;
    *reinterpret_cast<uint16_t*>(p + 0x18) = src->unk88;
    *reinterpret_cast<uint16_t*>(p + 0x1a) = src->unk8a;
    *reinterpret_cast<uint16_t*>(p + 0x1c) = src->unk8c;
    *reinterpret_cast<uint16_t*>(p + 0x1e) = src->unk8e;
    *reinterpret_cast<uint16_t*>(p + 0x20) = src->unk90;
    *reinterpret_cast<uint16_t*>(p + 0x22) = src->unk92;
    FUN_14226f650(self->unk70, src->unk80);
    return self;
}
}   // namespace f4m_1423e2e80

// @f4 0x1423e2f30
namespace f4m_1423e2f30 {
struct Object;

struct Member20_Object
{
	char data[0x50];
};

struct Object
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned __int64 u18;
	Member20_Object k20;
	unsigned __int64 u70;
	unsigned int u78;
	char pad7c[0x4];
	unsigned __int64 u80;
	unsigned __int64 u88;
	unsigned int u90;
};

void FUN_14226e920(void*);

Object* FUN_1423e2f30(Object* apThis, void*, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned __int64 auiArg4, unsigned __int64 auiArg5)
{
	apThis->u0 = auiArg2;
	apThis->u10 = auiArg4;
	apThis->u8 = auiArg3;
	apThis->u18 = auiArg5;
	FUN_14226e920(&apThis->k20);
	apThis->u78 = 1;
	apThis->u70 = 0;
	apThis->u80 = 0;
	apThis->u88 = 0;
	apThis->u90 = 0;
	return apThis;
}
}   // namespace f4m_1423e2f30

// @f4 0x1423e2f90
namespace f4m_1423e2f90 {
struct Source_1423e2f90
{
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v0a();
    virtual void v0b();
    virtual void v0c();
    virtual void v0d();
    virtual void v0e();
    virtual void* FUN_slot15(void* arg);
};

extern Source_1423e2f90* DAT_146577eb0;

struct Inner_1423e2f90
{
    void FUN_14226e920(void* value);
};

struct Obj_1423e2f90
{
    void* f00;
    void* f08;
    void* f10;
    uint64_t pad18;
    Inner_1423e2f90 inner;
    char pad21[0x70 - 0x21];
    void* f70;
    uint32_t f78;
    uint32_t pad7c;
    void* f80;
    void* f88;
    uint32_t f90;
};

Obj_1423e2f90* FUN_1423e2f90(Obj_1423e2f90* self)
{
    self->f00 = 0;
    self->f08 = 0;
    self->f10 = 0;
    self->inner.FUN_14226e920(DAT_146577eb0->FUN_slot15(self));
    self->f70 = 0;
    self->f78 = 1;
    self->f80 = 0;
    self->f88 = 0;
    self->f90 = 0;
    return self;
}
}   // namespace f4m_1423e2f90
