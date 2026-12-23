// src/f4staging/f4blk_142140000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x142142040
namespace f4m_142142040 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    Object2* m10; // +0x10
};

struct Object2
{
    virtual void vf0(int);
};

extern unsigned char DAT_142ebb660[];
void FUN_14210ead0(void*);

void FUN_142142040(Object* apArg1)
{
    apArg1->m0 = DAT_142ebb660;
    if (apArg1->m10 != 0)
    {
        apArg1->m10->vf0(1);
    }
    FUN_14210ead0(apArg1);
}
}   // namespace f4m_142142040

// @f4 0x142142080
namespace f4m_142142080 {
struct Object;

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
    virtual void vf14(void*, void*, void*);
};

extern Object* DAT_146577eb0;

void FUN_142142080(void* apArg1, void* apArg2)
{
    int tmp;
    tmp = 0x41;
    DAT_146577eb0->vf14(apArg2, apArg1, &tmp);
}
}   // namespace f4m_142142080

// @f4 0x142142100
namespace f4m_142142100 {
struct Object;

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
    virtual void vf12(void*);
};

extern Object* DAT_146577eb0;
void FUN_14210ead0(void*, int);

void* FUN_142142100(void* apArg1, int apArg2)
{
    FUN_14210ead0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142142100

// @f4 0x142142140
namespace f4m_142142140 {
struct Object;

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
    virtual void vf12(void*);
};

extern Object* DAT_146577eb0;
void FUN_14210ead0(void*, int);

void* FUN_142142140(void* apArg1, int apArg2)
{
    FUN_14210ead0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142142140

// @f4 0x142142180
namespace f4m_142142180 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    Object2* m10; // +0x10
};

struct Object2
{
    virtual void vf0(int);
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
    virtual void vf12(void*);
};

extern Object3* DAT_146577eb0;
extern unsigned char DAT_142ebb660[];
void FUN_14210ead0(void*);

void* FUN_142142180(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142ebb660;
    if (apArg1->m10 != 0)
    {
        apArg1->m10->vf0(1);
    }
    FUN_14210ead0(apArg1);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142142180

// @f4 0x1421421e0
namespace f4m_1421421e0 {
struct Object;
struct Object2;

struct Object
{
    int m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

void FUN_1423246b0(void*, void*);

void FUN_1421421e0(Object2* apArg1, Object* apArg2)
{
    int tmp;
    void* value = apArg1->m10;
    tmp = apArg2->m0;
    FUN_1423246b0(value, &tmp);
}
}   // namespace f4m_1421421e0

// @f4 0x142142230
namespace f4m_142142230 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

void FUN_1423247d0(void*);

void FUN_142142230(Object* apArg1)
{
    FUN_1423247d0(apArg1->m10);
}
}   // namespace f4m_142142230

// @f4 0x142142240
namespace f4m_142142240 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

void FUN_142324b60(void*);

void FUN_142142240(Object* apArg1)
{
    FUN_142324b60(apArg1->m10);
}
}   // namespace f4m_142142240

// @f4 0x142142250
namespace f4m_142142250 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

void FUN_142324b90(void*);

void FUN_142142250(Object* apArg1)
{
    FUN_142324b90(apArg1->m10);
}
}   // namespace f4m_142142250

// @f4 0x142142260
namespace f4m_142142260 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x50];
    Object3* m50; // +0x50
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
};


void FUN_142142260(Object* apArg1)
{
    apArg1->m10->m50->vf10();
}
}   // namespace f4m_142142260

// @f4 0x142142270
namespace f4m_142142270 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x50];
    Object2* m50; // +0x50
};

struct Object2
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
};


void FUN_142142270(Object* apArg1)
{
    apArg1->m50->vf10();
}
}   // namespace f4m_142142270

// @f4 0x142142280
namespace f4m_142142280 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

void FUN_142324ee0(void*);

void FUN_142142280(Object* apArg1)
{
    FUN_142324ee0(apArg1->m10);
}
}   // namespace f4m_142142280

// @f4 0x142142290
namespace f4m_142142290 {
// FUN_142142290: returns the 64-bit value stored at offset 0x10 of its object.
struct FUN_14231e9c0_Object
{
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    uint64_t unk10;
};

uint64_t FUN_142142290(FUN_14231e9c0_Object *object)
{
    return object->unk10;
}
}   // namespace f4m_142142290

// @f4 0x1421422a0
namespace f4m_1421422a0 {
struct Object;

struct Object
{
    uint8_t pad0[0xdd8];
    void* mdd8; // +0xdd8
};


void* FUN_1421422a0(Object* apArg1)
{
    return apArg1->mdd8;
}
}   // namespace f4m_1421422a0

// @f4 0x1421422b0
namespace f4m_1421422b0 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace Scaleform { namespace Render {

class GlyphCacheConfig
{
};

struct GlyphCacheHolder
{
    uint8_t unknown000[0x18];
    GlyphCacheConfig glyphCacheConfig;
};

struct Renderer2DImpl
{
    uint8_t unknown000[0xdd8];
    GlyphCacheHolder* glyphCacheHolder;
};

class Renderer2D
{
    uint8_t unknown000[0x10];

public:
    Renderer2DImpl* pImpl;

    GlyphCacheConfig* FUN_1421422b0() const;
};

}}

Scaleform::Render::GlyphCacheConfig* Scaleform::Render::Renderer2D::FUN_1421422b0() const
{
    GlyphCacheHolder* holder = pImpl->glyphCacheHolder;
    if (holder != nullptr)
        return &holder->glyphCacheConfig;
    return nullptr;
}
}   // namespace f4m_1421422b0

// @f4 0x1421422d0
namespace f4m_1421422d0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x50];
    void* m50; // +0x50
};


void* FUN_1421422d0(Object* apArg1)
{
    return apArg1->m10->m50;
}
}   // namespace f4m_1421422d0

// @f4 0x1421422e0
namespace f4m_1421422e0 {
// src: PC_PDB_2019 0x1421422e0
namespace Scaleform {
namespace Render {

class HAL;

class Renderer2DImpl {
    unsigned char reserved[80];
public:
    HAL* pHal;
    HAL* GetHAL() const;
};

HAL* Renderer2DImpl::GetHAL() const { return pHal; }

} // namespace Render
} // namespace Scaleform
}   // namespace f4m_1421422e0

// @f4 0x1421422f0
namespace f4m_1421422f0 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

void FUN_1423250b0(void*);

void FUN_1421422f0(Object* apArg1)
{
    FUN_1423250b0(apArg1->m10);
}
}   // namespace f4m_1421422f0

// @f4 0x142142300
namespace f4m_142142300 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0xcd8];
    unsigned char mcd8; // +0xcd8
};


void* FUN_142142300(Object* apArg1)
{
    return &apArg1->m10->mcd8;
}
}   // namespace f4m_142142300

// @f4 0x142142310
namespace f4m_142142310 {
struct Object;

struct Object
{
    uint8_t pad0[0xcd8];
    unsigned char mcd8; // +0xcd8
};


void* FUN_142142310(Object* apArg1)
{
    return &apArg1->mcd8;
}
}   // namespace f4m_142142310

// @f4 0x142142320
namespace f4m_142142320 {
void FUN_142142320(int64_t argument1,uint32_t *argument2)
{
  int64_t value1;

  value1 = *(int64_t *)(argument1 + 0x10);
  *(uint32_t *)(value1 + 0xcd8) = *argument2;
  *(uint32_t *)(value1 + 0xcdc) = argument2[1];
  *(uint32_t *)(value1 + 0xce0) = argument2[2];
  *(uint32_t *)(value1 + 0xce4) = argument2[3];
  *(uint32_t *)(value1 + 0xce8) = argument2[4];
  *(uint32_t *)(value1 + 0xcec) = argument2[5];
  *(uint32_t *)(value1 + 0xcf0) = argument2[6];
  *(uint32_t *)(value1 + 0xcf4) = argument2[7];
  *(uint32_t *)(value1 + 0xcf8) = argument2[8];
  *(uint32_t *)(value1 + 0xcfc) = argument2[9];
  *(uint32_t *)(value1 + 0xd00) = argument2[10];
  *(uint32_t *)(value1 + 0xd04) = argument2[0xb];
  *(uint32_t *)(value1 + 0xd08) = argument2[0xc];
  *(uint32_t *)(value1 + 0xd0c) = argument2[0xd];
  *(uint32_t *)(value1 + 0xd10) = argument2[0xe];
  *(uint32_t *)(value1 + 0xd14) = argument2[0xf];
  *(uint32_t *)(value1 + 0xd18) = argument2[0x10];
  *(uint32_t *)(value1 + 0xd1c) = argument2[0x11];
  return;
}
}   // namespace f4m_142142320

// @f4 0x1421423e0
namespace f4m_1421423e0 {
void FUN_1421423e0(int64_t argument1,uint32_t *argument2)
{
  *(uint32_t *)(argument1 + 0xcd8) = *argument2;
  *(uint32_t *)(argument1 + 0xcdc) = argument2[1];
  *(uint32_t *)(argument1 + 0xce0) = argument2[2];
  *(uint32_t *)(argument1 + 0xce4) = argument2[3];
  *(uint32_t *)(argument1 + 0xce8) = argument2[4];
  *(uint32_t *)(argument1 + 0xcec) = argument2[5];
  *(uint32_t *)(argument1 + 0xcf0) = argument2[6];
  *(uint32_t *)(argument1 + 0xcf4) = argument2[7];
  *(uint32_t *)(argument1 + 0xcf8) = argument2[8];
  *(uint32_t *)(argument1 + 0xcfc) = argument2[9];
  *(uint32_t *)(argument1 + 0xd00) = argument2[10];
  *(uint32_t *)(argument1 + 0xd04) = argument2[0xb];
  *(uint32_t *)(argument1 + 0xd08) = argument2[0xc];
  *(uint32_t *)(argument1 + 0xd0c) = argument2[0xd];
  *(uint32_t *)(argument1 + 0xd10) = argument2[0xe];
  *(uint32_t *)(argument1 + 0xd14) = argument2[0xf];
  *(uint32_t *)(argument1 + 0xd18) = argument2[0x10];
  *(uint32_t *)(argument1 + 0xd1c) = argument2[0x11];
  return;
}
}   // namespace f4m_1421423e0

// @f4 0x142142490
namespace f4m_142142490 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
};


Object* FUN_142142490(Object* apArg1)
{
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    apArg1->m10 = 0;
    return apArg1;
}
}   // namespace f4m_142142490

// @f4 0x1421424b0
namespace f4m_1421424b0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
};


Object* FUN_1421424b0(Object* apArg1)
{
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    apArg1->m10 = 0;
    return apArg1;
}
}   // namespace f4m_1421424b0

// @f4 0x1421424d0
namespace f4m_1421424d0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};


Object* FUN_1421424d0(Object* apArg1)
{
    apArg1->m0 = 0;
    return apArg1;
}
}   // namespace f4m_1421424d0

// @f4 0x1421424e0
namespace f4m_1421424e0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
};


Object* FUN_1421424e0(Object* apArg1)
{
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    apArg1->m10 = 0;
    return apArg1;
}
}   // namespace f4m_1421424e0

// @f4 0x142142500
namespace f4m_142142500 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
};


Object* FUN_142142500(Object* apArg1)
{
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    apArg1->m10 = 0;
    return apArg1;
}
}   // namespace f4m_142142500

// @f4 0x142142520
namespace f4m_142142520 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
};


Object* FUN_142142520(Object* apArg1)
{
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    apArg1->m10 = 0;
    return apArg1;
}
}   // namespace f4m_142142520

// @f4 0x142142540
namespace f4m_142142540 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
};


Object* FUN_142142540(Object* apArg1)
{
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    apArg1->m10 = 0;
    return apArg1;
}
}   // namespace f4m_142142540

// @f4 0x142142560
namespace f4m_142142560 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
};


Object* FUN_142142560(Object* apArg1)
{
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    apArg1->m10 = 0;
    return apArg1;
}
}   // namespace f4m_142142560

// @f4 0x142142580
namespace f4m_142142580 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
};


Object* FUN_142142580(Object* apArg1)
{
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    apArg1->m10 = 0;
    return apArg1;
}
}   // namespace f4m_142142580

// @f4 0x1421425a0
namespace f4m_1421425a0 {
struct Object
{
    virtual void unknown000();
    virtual void unknown008();
};

struct ObjectSlot
{
    Object* object;
};

ObjectSlot* FUN_1421425a0(ObjectSlot* slot, Object* object)
{
    if (object)
        object->unknown008();
    slot->object = object;
    return slot;
}
}   // namespace f4m_1421425a0

// @f4 0x1421425e0
namespace f4m_1421425e0 {
struct IUnknown {
    virtual long __stdcall QueryInterface(const void* riid, void** ppv) = 0;
    virtual unsigned long __stdcall AddRef() = 0;
    virtual unsigned long __stdcall Release() = 0;
};
struct ID3D11DeviceChild : IUnknown {};
struct ID3D11DeviceContext : ID3D11DeviceChild {};
namespace Scaleform {
template <class C>
class Ptr {
public:
    Ptr(C* pobj);
    C* pObject;
};
}

// src: PC_PDB_2019 0x1421425e0
template <>
Scaleform::Ptr<ID3D11DeviceContext>::Ptr(ID3D11DeviceContext* pobj) {
    if (pobj)
        pobj->AddRef();
    pObject = pobj;
}
}   // namespace f4m_1421425e0

// @f4 0x142142670
namespace f4m_142142670 {
struct Object;
struct Object2;

struct Object
{
    void* volatile m0; // +0x0
    int m8; // +0x8
    uint8_t padc[0x14]; // +0xc
    void* m20; // +0x20
    int m28; // +0x28
    int m2c; // +0x2c
    int m30; // +0x30
    uint8_t pad34[0x4]; // +0x34
    void* m38; // +0x38
    void* m40; // +0x40
};

struct Object2
{
    int m0; // +0x0
    int m4; // +0x4
};

extern "C" unsigned char DAT_142d274a0[];
extern "C" unsigned char DAT_142ebb728[];
extern "C" unsigned char DAT_142ebb840[];
extern "C" void FUN_14210ebf0(void*, void*);

Object* FUN_142142670(Object* apArg1, void* apArg2, Object2* apArg3)
{
    apArg1->m0 = DAT_142d274a0;
    apArg1->m0 = DAT_142ebb728;
    apArg1->m8 = 1;
    if (apArg2 != 0)
    {
        FUN_14210ebf0(apArg2, apArg2);
    }
    apArg1->m20 = apArg2;
    apArg1->m28 = 0;
    int value = apArg3->m4;
    apArg1->m2c = apArg3->m0;
    (&apArg1->m30)[0] = value;
    apArg1->m38 = 0;
    apArg1->m40 = 0;
    apArg1->m0 = DAT_142ebb840;
    return apArg1;
}
}   // namespace f4m_142142670

// @f4 0x1421427a0
namespace f4m_1421427a0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    void* m0;
    uint8_t pad8[0x38];
    unsigned char m40;
    uint8_t pad41[0x17];
    Object4* m58;
    uint8_t m60;
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
};

struct Object3
{
    uint8_t pad0[0x8];
    void* m8;
};

struct Object4
{
    int m0;
    int m4;
    uint8_t pad8[0x8];
    void* m10;
    void* m18;
};

struct Object5
{
    int m0;
    int m4;
};

extern "C" unsigned char DAT_142ebb790[];
extern "C" char DAT_142ebb970[];
extern "C" void FUN_142138e20(void*, const char*);
extern "C" void FUN_142142900(void*, void*, void*, uint32_t, unsigned short, void*, __int64);

void* FUN_1421427a0(Object* apArg1, void* __restrict apArg2, Object2* apArg3, Object5* apArg4, void* apArg5)
{
    FUN_142142900(apArg1, apArg2, apArg4, 0, 0, apArg5, 0);
    apArg1->m0 = DAT_142ebb790;
    FUN_142138e20(apArg1, DAT_142ebb970);
    apArg1->m40 |= 4;
    apArg3->vf1();
    unsigned char* hoist0;
    hoist0 = &apArg1->m60;
    apArg1->m58 = (Object4*)hoist0;
    Object3* sub;
    sub = (Object3*)hoist0;
    (&sub->m8)[0] = apArg3;
    apArg1->m58->m10 = 0;
    auto t1 = apArg1->m58;
    int value3 = apArg4->m4;
    apArg1->m58->m0 = apArg4->m0;
    (t1)->m4 = value3;
    (&apArg1->m58->m18)[0] = 0;
    return apArg1;
}
}   // namespace f4m_1421427a0

// @f4 0x142142da0
namespace f4m_142142da0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x18];
    void* m20; // +0x20
    uint8_t pad28[0x10];
    Object2* m38; // +0x38
    Object3* m40; // +0x40
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
};

extern unsigned char DAT_142ebb840[];
void FUN_14210ead0(void*);
void FUN_14210ec90(void*);

void FUN_142142da0(Object* apArg1)
{
    apArg1->m0 = DAT_142ebb840;
    if (apArg1->m38 != 0)
    {
        apArg1->m38->vf2();
    }
    if (apArg1->m40 != 0)
    {
        apArg1->m40->vf2();
    }
    if (apArg1->m20 != 0)
    {
        FUN_14210ec90(apArg1->m20);
    }
    FUN_14210ead0(apArg1);
}
}   // namespace f4m_142142da0

// @f4 0x142142df0
namespace f4m_142142df0 {
struct Object;

struct Object
{
    uint8_t pad0[0x20];
    void* m20; // +0x20
};

void FUN_14210ead0(void*);
void FUN_14210ec90(void*);

void FUN_142142df0(Object* apArg1)
{
    if (apArg1->m20 != 0)
    {
        FUN_14210ec90(apArg1->m20);
    }
    FUN_14210ead0(apArg1);
}
}   // namespace f4m_142142df0

// @f4 0x142142e20
namespace f4m_142142e20 {
extern const void* const DAT_142ebb790[];   // Scaleform::Render::D3D1x::Texture vtable
extern const void* const DAT_142ebb670[];   // Scaleform::Render::Texture vtable

namespace Scaleform
{
    // src: Scaleform SDK (MemoryHeap, reduced to Free)
    class MemoryHeap
    {
    public:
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
        virtual void Free(void* ptr);   // slot 12
    };
}

extern Scaleform::MemoryHeap* DAT_146577eb0;   // Scaleform::Memory::pGlobalHeap

void FUN_14210ead0(void* apObject) throw();    // Scaleform::RefCountImplCore::~RefCountImplCore (src: Scaleform SDK)
void FUN_14210ec90(void* apObject) throw();    // Scaleform::RefCountImpl::Release (src: Scaleform SDK)

namespace Scaleform
{
    // src: Scaleform SDK (Mutex)
    class Mutex
    {
    public:
        void DoLock() throw();
        void Unlock() throw();

        class Locker
        {
        public:
            Locker(Mutex* pmutex) : pMutex(pmutex) { pMutex->DoLock(); }
            ~Locker() { pMutex->Unlock(); }

            Mutex* pMutex;
        };
    };

    // src: Scaleform SDK (RefCountImplCore, reduced; its destructor is called by address)
    class __declspec(novtable) RefCountImplCore
    {
    public:
        virtual ~RefCountImplCore() throw() { FUN_14210ead0(this); }

        int RefCount;           // 08
    };

    // src: Scaleform SDK (ListNode)
    template <class T>
    struct ListNode
    {
        union
        {
            T* pPrev;
            void* pVoidPrev;
        };
        union
        {
            T* pNext;
            void* pVoidNext;
        };

        void RemoveNode()
        {
            pPrev->pNext = pNext;
            pNext->pPrev = pPrev;
            pPrev = (T*)(size_t)-1;
            pNext = (T*)(size_t)-1;
        }
    };

namespace Render
{
    // src: Scaleform SDK (TextureManagerLocks, reduced)
    class TextureManagerLocks
    {
    public:
        char unk00[0x40];
        Mutex TextureMutex;     // 40
    };

    // src: Scaleform SDK (Ptr<TextureManagerLocks>)
    class TextureManagerLocksPtr
    {
    public:
        ~TextureManagerLocksPtr()
        {
            if (pObject)
                FUN_14210ec90(pObject);
        }

        TextureManagerLocks* operator->() const { return pObject; }

        TextureManagerLocks* pObject;
    };

    // src: Scaleform SDK (Render::Texture, reduced)
    class __declspec(novtable) Texture : public RefCountImplCore, public ListNode<Texture>
    {
    public:
        enum CreateState
        {
            State_InitPending = 0,
            State_InitFailed = 1,
            State_Valid = 2,
            State_Lost = 3,
            State_Dead = 4
        };

        // The class's vtable is not named in the symbol map: it is stored by address.
        virtual ~Texture() throw() { *reinterpret_cast<const void* const**>(this) = DAT_142ebb670; }

        TextureManagerLocksPtr pManagerLocks;   // 20
        char unk28[0x10];
        CreateState State;                      // 38
        char unk3c[0x58 - 0x3c];
    };

namespace D3D1x
{
    // src: Scaleform SDK (D3D1x::Texture, reduced)
    class __declspec(novtable) Texture : public Render::Texture
    {
    public:
        struct HWTextureDesc
        {
            char data[0x20];
        };

        virtual ~Texture() throw();
        virtual void ReleaseHWTextures(bool staging = true);

        HWTextureDesc* pTextures;   // 58
        HWTextureDesc Texture0;     // 60
    };
}
}
}

void FUN_142138e30(Scaleform::Render::D3D1x::Texture* apTexture) throw();   // empty

// src: PC_PDB_2019 0x142142e20 (Scaleform SDK)
Scaleform::Render::D3D1x::Texture::~Texture() throw()
{
    *reinterpret_cast<const void* const**>(this) = DAT_142ebb790;
    FUN_142138e30(this);
    Mutex::Locker lock(&pManagerLocks->TextureMutex);

    if (State == State_Valid || State == State_Lost)
    {
        // Texture still in a list, remove it.
        RemoveNode();
        pPrev = 0;
        pNext = 0;
        ReleaseHWTextures();
    }

    if (pTextures != &Texture0 && pTextures)
        DAT_146577eb0->Free(pTextures);
}
}   // namespace f4m_142142e20

// @f4 0x142142ee0
namespace f4m_142142ee0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x18];
    void* m20; // +0x20
};

extern unsigned char DAT_142ebb670[];
void FUN_14210ead0(void*);
void FUN_14210ec90(void*);

void FUN_142142ee0(Object* apArg1)
{
    apArg1->m0 = DAT_142ebb670;
    if (apArg1->m20 != 0)
    {
        FUN_14210ec90(apArg1->m20);
    }
    FUN_14210ead0(apArg1);
}
}   // namespace f4m_142142ee0

// @f4 0x142142f30
namespace f4m_142142f30 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    void* m0;
    uint8_t pad8[0x8];
    void* m10;
    uint8_t pad18[0x30];
    Object2* m48;
    uint8_t pad50[0x70];
    void* mc0;
    uint8_t padc8[0x10];
    unsigned char md8;
    uint8_t padd9[0x17];
    Object4* mf0;
    uint8_t padf8[0xa0];
    void* m198;
    uint8_t pad1a0[0x10];
    void* m1b0;

    void FUN_142142f30();
};

struct Object2
{
    uint8_t pad0[0x10];
    void* m10;
    uint8_t pad18[0x28];
    unsigned char m40;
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
    virtual void vf12(void*);
};

struct Object4
{
    int m0;
};

extern Object3* DAT_146577eb0;
extern unsigned char DAT_142eaed10[];
extern unsigned char DAT_142ebb860[];
extern unsigned char DAT_142ebb938[];
void FUN_14203f5b0(void*);
void FUN_142040300(void*);
void FUN_1421380b0(Object*);
void FUN_14213d880(void*);
void FUN_142144d50(Object*);

void Object::FUN_142142f30()
{
    m0 = DAT_142ebb860;
    m10 = DAT_142ebb938;
    Object2* value = m48;
    FUN_14203f5b0(&value->m40);
    FUN_142144d50(this);
    m48->m10 = 0;
    FUN_142040300(&value->m40);
    DAT_146577eb0->vf12(m1b0);
    DAT_146577eb0->vf12(m198);
    mc0 = DAT_142eaed10;
    FUN_14213d880(&md8);
    if (mf0 != 0)
    {
        void* value8 = mf0;
        if (_InterlockedDecrement((long*)&mf0->m0) == 0)
        {
            DAT_146577eb0->vf12(value8);
        }
    }
    FUN_1421380b0(this);
}
}   // namespace f4m_142142f30
