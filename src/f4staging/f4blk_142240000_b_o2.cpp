// src/f4staging/f4blk_142240000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14224b040
namespace f4m_14224b040 {
extern "C" void __fastcall FUN_1420c6790(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub_14224b040 : public Traits {
    virtual ~TraitsSub_14224b040();
};

TraitsSub_14224b040::~TraitsSub_14224b040() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                FUN_1420c6790(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace f4m_14224b040

// @f4 0x14224b0a0
namespace f4m_14224b0a0 {
extern "C" void __fastcall FUN_1420c6790(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub_14224b0a0 : public Traits {
    virtual ~TraitsSub_14224b0a0();
};

TraitsSub_14224b0a0::~TraitsSub_14224b0a0() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                FUN_1420c6790(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace f4m_14224b0a0

// @f4 0x14224b100
namespace f4m_14224b100 {
extern "C" void __fastcall FUN_1420c6790(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub_14224b100 : public Traits {
    virtual ~TraitsSub_14224b100();
};

TraitsSub_14224b100::~TraitsSub_14224b100() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                FUN_1420c6790(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace f4m_14224b100

// @f4 0x14224b170
namespace f4m_14224b170 {
extern void* DAT_142edb760;

void FUN_14224aa70(void* object);
void FUN_1420c6790(void* object);

struct RefCounted_14224b170
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t flags;     
    uint32_t unk24;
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
};

void FUN_14224b170(RefCounted_14224b170* object)
{
    *(void**)object = &DAT_142edb760;

    uint64_t handle = object->unk70;
    if (handle != 0)
    {
        if ((handle & 1) != 0)
        {
            object->unk70 = handle - 1;
            FUN_14224aa70(object);
            return;
        }

        RefCounted_14224b170* inner = (RefCounted_14224b170*)handle;
        uint32_t count = inner->flags;
        if ((count & 0x3fffff) != 0)
        {
            inner->flags = count - 1;
            FUN_1420c6790(inner);
        }
    }

    FUN_14224aa70(object);
}
}   // namespace f4m_14224b170

// @f4 0x14224b1d0
namespace f4m_14224b1d0 {
extern "C" void __fastcall FUN_1420c6790(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub_14224b1d0 : public Traits {
    virtual ~TraitsSub_14224b1d0();
};

TraitsSub_14224b1d0::~TraitsSub_14224b1d0() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                FUN_1420c6790(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace f4m_14224b1d0

// @f4 0x14224b240
namespace f4m_14224b240 {
extern "C" void __fastcall FUN_1420c6790(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub_14224b240 : public Traits {
    virtual ~TraitsSub_14224b240();
};

TraitsSub_14224b240::~TraitsSub_14224b240() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                FUN_1420c6790(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace f4m_14224b240

// @f4 0x14224b2b0
namespace f4m_14224b2b0 {
extern "C" void __fastcall FUN_1420c6790(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub_14224b2b0 : public Traits {
    virtual ~TraitsSub_14224b2b0();
};

TraitsSub_14224b2b0::~TraitsSub_14224b2b0() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                FUN_1420c6790(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace f4m_14224b2b0

// @f4 0x14224b320
namespace f4m_14224b320 {
extern "C" void __fastcall FUN_1420c6790(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub_14224b320 : public Traits {
    virtual ~TraitsSub_14224b320();
};

TraitsSub_14224b320::~TraitsSub_14224b320() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                FUN_1420c6790(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace f4m_14224b320

// @f4 0x14224b390
namespace f4m_14224b390 {
struct Object;
struct Object2;
struct Object3;
struct ObjectV;

struct Object
{
    void* volatile m0;
    uint8_t pad8[0x68];
    Object3* m70;
    Object2* m78;
};

struct ObjectV
{
    uint8_t pad0[0x70];
    void* volatile m70;
};

struct Object2
{
    uint8_t pad0[0x20];
    int m20;
};

struct Object3
{
    uint8_t pad0[0x20];
    int m20;
};

extern unsigned char DAT_142edb760[];
extern unsigned char DAT_142edbff0[];
void FUN_1420c6790(void*);
void FUN_14224aa70(void*);

void FUN_14224b390(Object* apArg1)
{
    apArg1->m0 = DAT_142edbff0;
    if (apArg1->m78 != 0)
    {
        if ((((unsigned __int64)apArg1->m78) & 1) != 0)
        {
            apArg1->m78 = (Object2*)((uint8_t*)apArg1->m78 - 1);
        }
        else
        {
            if ((apArg1->m78->m20 & 0x3fffff) != 0)
            {
                void* value2 = apArg1->m78;
                apArg1->m78->m20 = apArg1->m78->m20 - 1;
                FUN_1420c6790(value2);
            }
        }
    }
    apArg1->m0 = DAT_142edb760;
    Object3* value3 = (Object3*)((ObjectV*)apArg1)->m70;
    if (value3 != 0)
    {
        if ((((unsigned __int64)value3) & 1) != 0)
        {
            apArg1->m70 = (Object3*)((uint8_t*)value3 - 1);
            FUN_14224aa70(apArg1);
            return;
        }
        if ((value3->m20 & 0x3fffff) != 0)
        {
            void* value4 = value3;
            value3->m20 = value3->m20 - 1;
            FUN_1420c6790(value4);
        }
    }
    FUN_14224aa70(apArg1);
}
}   // namespace f4m_14224b390

// @f4 0x14224b420
namespace f4m_14224b420 {
extern "C" void __fastcall FUN_1420c6790(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub_14224b420 : public Traits {
    virtual ~TraitsSub_14224b420();
};

TraitsSub_14224b420::~TraitsSub_14224b420() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                FUN_1420c6790(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace f4m_14224b420

// @f4 0x14224b4a0
namespace f4m_14224b4a0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x60];
    Object4* m60; // +0x60
    Object3* m68; // +0x68
    Object2* m70; // +0x70
};

struct Object2
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

struct Object3
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

struct Object4
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

void FUN_1420c6790(void*);
void FUN_142219160(void*);

void FUN_14224b4a0(Object* apArg1)
{
    if (apArg1->m70 != 0)
    {
        if ((((unsigned __int64)apArg1->m70) & 1) != 0)
        {
            apArg1->m70 = (Object2*)((uint8_t*)apArg1->m70 - 1);
        }
        else
        {
            if ((apArg1->m70->m20 & 0x3fffff) != 0)
            {
                void* value2 = apArg1->m70;
                apArg1->m70->m20 = apArg1->m70->m20 - 1;
                FUN_1420c6790(value2);
            }
        }
    }
    if (apArg1->m68 != 0)
    {
        if ((((unsigned __int64)apArg1->m68) & 1) != 0)
        {
            apArg1->m68 = (Object3*)((uint8_t*)apArg1->m68 - 1);
        }
        else
        {
            if ((apArg1->m68->m20 & 0x3fffff) != 0)
            {
                void* value5 = apArg1->m68;
                apArg1->m68->m20 = apArg1->m68->m20 - 1;
                FUN_1420c6790(value5);
            }
        }
    }
    if (apArg1->m60 != 0)
    {
        if ((((unsigned __int64)apArg1->m60) & 1) != 0)
        {
            apArg1->m60 = (Object4*)((uint8_t*)apArg1->m60 - 1);
            FUN_142219160(apArg1);
            return;
        }
        if ((apArg1->m60->m20 & 0x3fffff) != 0)
        {
            void* value7 = apArg1->m60;
            apArg1->m60->m20 = apArg1->m60->m20 - 1;
            FUN_1420c6790(value7);
        }
    }
    FUN_142219160(apArg1);
}
}   // namespace f4m_14224b4a0

// @f4 0x14224b550
namespace f4m_14224b550 {
extern "C" void __fastcall FUN_1420c6790(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub_14224b550 : public Traits {
    virtual ~TraitsSub_14224b550();
};

TraitsSub_14224b550::~TraitsSub_14224b550() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                FUN_1420c6790(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace f4m_14224b550

// @f4 0x14224b5d0
namespace f4m_14224b5d0 {
extern "C" void __fastcall FUN_1420c6790(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub_14224b5d0 : public Traits {
    virtual ~TraitsSub_14224b5d0();
};

TraitsSub_14224b5d0::~TraitsSub_14224b5d0() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                FUN_1420c6790(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace f4m_14224b5d0

// @f4 0x14224b640
namespace f4m_14224b640 {
extern void FUN_14224bbe0(uint64_t);
extern void FUN_14224f530(uint64_t);

void FUN_14224b640(int64_t argument1)
{
  FUN_14224f530((uint64_t)(argument1 + 0x80));
  FUN_14224bbe0((uint64_t)(argument1));
  return;
}
}   // namespace f4m_14224b640

// @f4 0x14224b660
namespace f4m_14224b660 {
extern "C" void __fastcall FUN_1420c6790(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub_14224b660 : public Traits {
    virtual ~TraitsSub_14224b660();
};

TraitsSub_14224b660::~TraitsSub_14224b660() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                FUN_1420c6790(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace f4m_14224b660

// @f4 0x14224b740
namespace f4m_14224b740 {
extern "C" void __fastcall FUN_1420c6790(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub_14224b740 : public Traits {
    virtual ~TraitsSub_14224b740();
};

TraitsSub_14224b740::~TraitsSub_14224b740() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                FUN_1420c6790(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace f4m_14224b740

// @f4 0x14224b7b0
namespace f4m_14224b7b0 {
struct Object;

struct Object
{
    uint8_t pad0[0x48];
    void* m48; // +0x48
};

void FUN_14206c290(void*);
void FUN_14210ecb0(void*);

void FUN_14224b7b0(Object* apArg1)
{
    if (apArg1->m48 != 0)
    {
        FUN_14210ecb0(apArg1->m48);
    }
    FUN_14206c290(apArg1);
}
}   // namespace f4m_14224b7b0

// @f4 0x14224b7e0
namespace f4m_14224b7e0 {
extern "C" void __fastcall FUN_1420c6790(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub_14224b7e0 : public Traits {
    virtual ~TraitsSub_14224b7e0();
};

TraitsSub_14224b7e0::~TraitsSub_14224b7e0() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                FUN_1420c6790(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace f4m_14224b7e0

// @f4 0x14224b840
namespace f4m_14224b840 {
extern "C" void __fastcall FUN_1420c6790(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub_14224b840 : public Traits {
    virtual ~TraitsSub_14224b840();
};

TraitsSub_14224b840::~TraitsSub_14224b840() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                FUN_1420c6790(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace f4m_14224b840

// @f4 0x14224b8a0
namespace f4m_14224b8a0 {
extern "C" void __fastcall FUN_1420c6790(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub_14224b8a0 : public Traits {
    virtual ~TraitsSub_14224b8a0();
};

TraitsSub_14224b8a0::~TraitsSub_14224b8a0() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                FUN_1420c6790(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace f4m_14224b8a0

// @f4 0x14224b910
namespace f4m_14224b910 {
extern void* DAT_142ede1f0;

void FUN_14224aa70(void* object);
void FUN_1420c6790(void* object);

struct RefCounted_14224b910
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t flags;     
    uint32_t unk24;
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
};

void FUN_14224b910(RefCounted_14224b910* object)
{
    *(void**)object = &DAT_142ede1f0;

    uint64_t handle = object->unk70;
    if (handle != 0)
    {
        if ((handle & 1) != 0)
        {
            object->unk70 = handle - 1;
            FUN_14224aa70(object);
            return;
        }

        RefCounted_14224b910* inner = (RefCounted_14224b910*)handle;
        uint32_t count = inner->flags;
        if ((count & 0x3fffff) != 0)
        {
            inner->flags = count - 1;
            FUN_1420c6790(inner);
        }
    }

    FUN_14224aa70(object);
}
}   // namespace f4m_14224b910

// @f4 0x14224b970
namespace f4m_14224b970 {
extern "C" void __fastcall FUN_1420c6790(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub_14224b970 : public Traits {
    virtual ~TraitsSub_14224b970();
};

TraitsSub_14224b970::~TraitsSub_14224b970() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                FUN_1420c6790(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace f4m_14224b970

// @f4 0x14224b9e0
namespace f4m_14224b9e0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    uint8_t pad0[0x70];
    Object6* m70;
    Object5* m78;
    Object4* m80;
    Object3* m88;
    Object2* m90;
};

struct Object2
{
    uint8_t pad0[0x20];
    int m20;
};

struct Object3
{
    uint8_t pad0[0x20];
    int m20;
};

struct Object4
{
    uint8_t pad0[0x20];
    int m20;
};

struct Object5
{
    uint8_t pad0[0x20];
    int m20;
};

struct Object6
{
    uint8_t pad0[0x20];
    int m20;
};

extern unsigned char DAT_142edb760[];
void FUN_1420c6790(void*);
void FUN_14224aa70(void*);

void FUN_14224b9e0(Object* apArg1)
{
    if (apArg1->m90 != 0)
    {
        if ((((unsigned __int64)apArg1->m90) & 1) != 0)
        {
            apArg1->m90 = (Object2*)((uint8_t*)apArg1->m90 - 1);
        }
        else
        {
            if ((apArg1->m90->m20 & 0x3fffff) != 0)
            {
                void* value2 = apArg1->m90;
                apArg1->m90->m20 = apArg1->m90->m20 - 1;
                FUN_1420c6790(value2);
            }
        }
    }
    if (apArg1->m88 != 0)
    {
        if ((((unsigned __int64)apArg1->m88) & 1) != 0)
        {
            apArg1->m88 = (Object3*)((uint8_t*)apArg1->m88 - 1);
        }
        else
        {
            if ((apArg1->m88->m20 & 0x3fffff) != 0)
            {
                void* value5 = apArg1->m88;
                apArg1->m88->m20 = apArg1->m88->m20 - 1;
                FUN_1420c6790(value5);
            }
        }
    }
    if (apArg1->m80 != 0)
    {
        if ((((unsigned __int64)apArg1->m80) & 1) != 0)
        {
            apArg1->m80 = (Object4*)((uint8_t*)apArg1->m80 - 1);
        }
        else
        {
            if ((apArg1->m80->m20 & 0x3fffff) != 0)
            {
                void* value8 = apArg1->m80;
                apArg1->m80->m20 = apArg1->m80->m20 - 1;
                FUN_1420c6790(value8);
            }
        }
    }
    if (apArg1->m78 != 0)
    {
        if ((((unsigned __int64)apArg1->m78) & 1) != 0)
        {
            apArg1->m78 = (Object5*)((uint8_t*)apArg1->m78 - 1);
        }
        else
        {
            if ((apArg1->m78->m20 & 0x3fffff) != 0)
            {
                void* value11 = apArg1->m78;
                apArg1->m78->m20 = apArg1->m78->m20 - 1;
                FUN_1420c6790(value11);
            }
        }
    }
    ((void**)apArg1)[0] = DAT_142edb760;
    if (apArg1->m70 != 0)
    {
        if ((((unsigned __int64)apArg1->m70) & 1) != 0)
        {
            apArg1->m70 = (Object6*)((uint8_t*)apArg1->m70 - 1);
            FUN_14224aa70(apArg1);
            return;
        }
        if ((apArg1->m70->m20 & 0x3fffff) != 0)
        {
            void* value13 = apArg1->m70;
            apArg1->m70->m20 = apArg1->m70->m20 - 1;
            FUN_1420c6790(value13);
        }
    }
    FUN_14224aa70(apArg1);
}
}   // namespace f4m_14224b9e0

// @f4 0x14224bb00
namespace f4m_14224bb00 {
extern "C" void __fastcall FUN_1420c6790(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub_14224bb00 : public Traits {
    virtual ~TraitsSub_14224bb00();
};

TraitsSub_14224bb00::~TraitsSub_14224bb00() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                FUN_1420c6790(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace f4m_14224bb00

// @f4 0x14224bbe0
namespace f4m_14224bbe0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x68];
    Object3* m70; // +0x70
    Object2* m78; // +0x78
};

struct Object2
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

struct Object3
{
    uint8_t pad0[0x20];
    uint32_t m20; // +0x20
};

extern uint8_t DAT_142edb760[];
extern unsigned char DAT_142eddbc0[];
void* FUN_1420c6790(void*) throw();
void FUN_14224aa70(void*);

void FUN_14224bbe0(Object* __restrict apArg1)
{
    apArg1->m0 = DAT_142eddbc0;
    if (apArg1->m78 != 0)
    {
        if (0 != (((unsigned __int64)apArg1->m78) & 1))
        {
            apArg1->m78 = (Object2*)((uint8_t*)apArg1->m78 - 1);
        }
        else
        {
            if ((0x3fffff & apArg1->m78->m20) != 0)
            {
                apArg1->m78->m20 = (apArg1->m78->m20) - 1;
                void* value2;
                value2 = apArg1->m78;
                FUN_1420c6790(value2);
            }
        }
    }
    apArg1->m0 = DAT_142edb760;
    if ((&apArg1->m70)[0] != 0)
    {
        if ((((unsigned __int64)apArg1->m70) & 1) != 0)
        {
            auto t1 = (uint8_t*)apArg1->m70;
            apArg1->m70 = (Object3*)(t1 - 1);
            FUN_14224aa70(apArg1);
            return;
        }
        if ((apArg1->m70->m20 & 0x3fffff) != 0)
        {
            apArg1->m70->m20 = apArg1->m70->m20 - 1;
            void* value4;
            value4 = apArg1->m70;
            FUN_1420c6790(value4);
        }
    }
    FUN_14224aa70(apArg1);
}
}   // namespace f4m_14224bbe0

// @f4 0x14224bc70
namespace f4m_14224bc70 {
extern "C" void __fastcall FUN_1420c6790(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub_14224bc70 : public Traits {
    virtual ~TraitsSub_14224bc70();
};

TraitsSub_14224bc70::~TraitsSub_14224bc70() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                FUN_1420c6790(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace f4m_14224bc70

// @f4 0x14224bcf0
namespace f4m_14224bcf0 {
extern void* DAT_142edb760;

void FUN_14224aa70(void* object);
void FUN_1420c6790(void* object);

struct RefCounted_14224bcf0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t flags;     
    uint32_t unk24;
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
};

void FUN_14224bcf0(RefCounted_14224bcf0* object)
{
    *(void**)object = &DAT_142edb760;

    uint64_t handle = object->unk70;
    if (handle != 0)
    {
        if ((handle & 1) != 0)
        {
            object->unk70 = handle - 1;
            FUN_14224aa70(object);
            return;
        }

        RefCounted_14224bcf0* inner = (RefCounted_14224bcf0*)handle;
        uint32_t count = inner->flags;
        if ((count & 0x3fffff) != 0)
        {
            inner->flags = count - 1;
            FUN_1420c6790(inner);
        }
    }

    FUN_14224aa70(object);
}
}   // namespace f4m_14224bcf0

// @f4 0x14224bd50
namespace f4m_14224bd50 {
extern "C" void __fastcall FUN_1420c6790(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub_14224bd50 : public Traits {
    virtual ~TraitsSub_14224bd50();
};

TraitsSub_14224bd50::~TraitsSub_14224bd50() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                FUN_1420c6790(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace f4m_14224bd50

// @f4 0x14224bdc0
namespace f4m_14224bdc0 {
extern "C" void __fastcall FUN_1420c6790(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub_14224bdc0 : public Traits {
    virtual ~TraitsSub_14224bdc0();
};

TraitsSub_14224bdc0::~TraitsSub_14224bdc0() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                FUN_1420c6790(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace f4m_14224bdc0

// @f4 0x14224be30
namespace f4m_14224be30 {
extern "C" void __fastcall FUN_1420c6790(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub_14224be30 : public Traits {
    virtual ~TraitsSub_14224be30();
};

TraitsSub_14224be30::~TraitsSub_14224be30() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                FUN_1420c6790(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace f4m_14224be30

// @f4 0x14224bea0
namespace f4m_14224bea0 {
extern "C" void __fastcall FUN_1420c6790(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub_14224bea0 : public Traits {
    virtual ~TraitsSub_14224bea0();
};

TraitsSub_14224bea0::~TraitsSub_14224bea0() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                FUN_1420c6790(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace f4m_14224bea0

// @f4 0x14224bf30
namespace f4m_14224bf30 {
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

void FUN_14224bf30(void* apArg1, void* apArg2)
{
    int tmp;
    tmp = 0x148;
    DAT_146577eb0->vf14(apArg2, apArg1, &tmp);
}
}   // namespace f4m_14224bf30
