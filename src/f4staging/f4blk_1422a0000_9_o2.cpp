// src/f4staging/f4blk_1422a0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1422a9010
namespace f4m_1422a9010 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ee3ed0[];
void FUN_14205f840(void*);

void* FUN_1422a9010(Object* apArg1)
{
    FUN_14205f840(apArg1);
    apArg1->m0 = DAT_142ee3ed0;
    return apArg1;
}
}   // namespace f4m_1422a9010

// @f4 0x1422a9040
namespace f4m_1422a9040 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ee3df0[];
void FUN_142166ee0(void*);

void* FUN_1422a9040(Object* apArg1)
{
    FUN_142166ee0(apArg1);
    apArg1->m0 = DAT_142ee3df0;
    return apArg1;
}
}   // namespace f4m_1422a9040

// @f4 0x1422a9070
namespace f4m_1422a9070 {
struct Object_1422a9070
{
    const void* vtable;          
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
    uint64_t unk30;
    uint64_t unk38;
    void* unk40;
};

struct Inner_1422a9070
{
    char unk00[0x80];
    void* unk80;
};

struct Result_1422a9070
{
    char unk00[0x20];
    uint32_t flags;
};

extern const char DAT_142ee3d50;

void FUN_142166f40(Object_1422a9070* self);
void* FUN_1420a6360(void* arg);

Object_1422a9070* FUN_1422a9070(Object_1422a9070* self)
{
    FUN_142166f40(self);

    const void* vtableValue = &DAT_142ee3d50;
    self->vtable = vtableValue;

    void* childSource = ((Inner_1422a9070*)self->unk28)->unk80;
    Result_1422a9070* result = (Result_1422a9070*)FUN_1420a6360(childSource);
    void* storedResult = result;
    self->unk40 = storedResult;

    if (result)
    {
        uint32_t* flagPtr = &result->flags;
        uint32_t newFlags = *flagPtr + 1;
        newFlags = newFlags & 0x8fbfffff;
        *flagPtr = newFlags;
    }

    return self;
}
}   // namespace f4m_1422a9070

// @f4 0x1422a90c0
namespace f4m_1422a90c0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ee3fa0[];
void FUN_142166e80(void*);

void* FUN_1422a90c0(Object* apArg1)
{
    FUN_142166e80(apArg1);
    apArg1->m0 = DAT_142ee3fa0;
    return apArg1;
}
}   // namespace f4m_1422a90c0

// @f4 0x1422a90f0
namespace f4m_1422a90f0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ee4000[];
void FUN_14205f840(void*);

void* FUN_1422a90f0(Object* apArg1)
{
    FUN_14205f840(apArg1);
    apArg1->m0 = DAT_142ee4000;
    return apArg1;
}
}   // namespace f4m_1422a90f0

// @f4 0x1422a9120
namespace f4m_1422a9120 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ee4600[];
void FUN_142216d90(void*);

void* FUN_1422a9120(Object* apArg1)
{
    FUN_142216d90(apArg1);
    apArg1->m0 = DAT_142ee4600;
    return apArg1;
}
}   // namespace f4m_1422a9120

// @f4 0x1422a9150
namespace f4m_1422a9150 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ee4660[];
void FUN_14205f840(void*);

void* FUN_1422a9150(Object* apArg1)
{
    FUN_14205f840(apArg1);
    apArg1->m0 = DAT_142ee4660;
    return apArg1;
}
}   // namespace f4m_1422a9150

// @f4 0x1422a9180
namespace f4m_1422a9180 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ee47c0[];
void FUN_142166e80(void*);

void* FUN_1422a9180(Object* apArg1)
{
    FUN_142166e80(apArg1);
    apArg1->m0 = DAT_142ee47c0;
    return apArg1;
}
}   // namespace f4m_1422a9180

// @f4 0x1422a91b0
namespace f4m_1422a91b0 {
extern uint8_t DAT_142ee4820[];
extern void FUN_14205f840(void);

uint64_t * FUN_1422a91b0(uint64_t *argument1)
{
  FUN_14205f840();
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ee4820);
  argument1[10] = (uint64_t)"ALPHANUMERIC_FULL";
  argument1[0xb] = (uint64_t)"ALPHANUMERIC_HALF";
  argument1[0xc] = (uint64_t)"CHINESE";
  argument1[0xd] = (uint64_t)"JAPANESE_HIRAGANA";
  argument1[0xe] = (uint64_t)"JAPANESE_KATAKANA_FULL";
  argument1[0xf] = (uint64_t)"JAPANESE_KATAKANA_HALF";
  argument1[0x10] = (uint64_t)"KOREAN";
  argument1[0x11] = (uint64_t)"UNKNOWN";
  return argument1;
}
}   // namespace f4m_1422a91b0

// @f4 0x1422a9230
namespace f4m_1422a9230 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ee4c60[];
void FUN_142166e80(void*);

void* FUN_1422a9230(Object* apArg1)
{
    FUN_142166e80(apArg1);
    apArg1->m0 = DAT_142ee4c60;
    return apArg1;
}
}   // namespace f4m_1422a9230

// @f4 0x1422a9260
namespace f4m_1422a9260 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ee4be0[];
void FUN_142166ee0(void*);

void* FUN_1422a9260(Object* apArg1)
{
    FUN_142166ee0(apArg1);
    apArg1->m0 = DAT_142ee4be0;
    return apArg1;
}
}   // namespace f4m_1422a9260

// @f4 0x1422a9290
namespace f4m_1422a9290 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x38];
    unsigned char m40; // +0x40
    uint8_t pad41[0x7];
    void* m48; // +0x48
    unsigned char m50; // +0x50
    uint8_t pad51[0x7];
    void* m58; // +0x58
};

extern unsigned char DAT_142ee4b40[];
void FUN_142166f40(void*);

void* FUN_1422a9290(Object* apArg1)
{
    FUN_142166f40(apArg1);
    apArg1->m0 = DAT_142ee4b40;
    apArg1->m40 = 0;
    apArg1->m48 = 0;
    apArg1->m50 = 0;
    apArg1->m58 = 0;
    return apArg1;
}
}   // namespace f4m_1422a9290

// @f4 0x1422a92d0
namespace f4m_1422a92d0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ee4cc0[];
void FUN_142166e80(void*);

void* FUN_1422a92d0(Object* apArg1)
{
    FUN_142166e80(apArg1);
    apArg1->m0 = DAT_142ee4cc0;
    return apArg1;
}
}   // namespace f4m_1422a92d0

// @f4 0x1422a9300
namespace f4m_1422a9300 {
extern uint8_t DAT_142ee4d20[];
extern void FUN_14205f840(void);

uint64_t * FUN_1422a9300(uint64_t *argument1)
{
  FUN_14205f840();
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ee4d20);
  argument1[10] = (uint64_t)"application";
  argument1[0xb] = (uint64_t)"localTrusted";
  argument1[0xc] = (uint64_t)"localWithFile";
  argument1[0xd] = (uint64_t)"localWithNetwork";
  argument1[0xe] = (uint64_t)"remote";
  return argument1;
}
}   // namespace f4m_1422a9300

// @f4 0x1422a9360
namespace f4m_1422a9360 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ee4a10[];
void FUN_142166e80(void*);

void* FUN_1422a9360(Object* apArg1)
{
    FUN_142166e80(apArg1);
    apArg1->m0 = DAT_142ee4a10;
    return apArg1;
}
}   // namespace f4m_1422a9360

// @f4 0x1422a9390
namespace f4m_1422a9390 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ee4a70[];
void FUN_14205f840(void*);

void* FUN_1422a9390(Object* apArg1)
{
    FUN_14205f840(apArg1);
    apArg1->m0 = DAT_142ee4a70;
    return apArg1;
}
}   // namespace f4m_1422a9390

// @f4 0x1422a93c0
namespace f4m_1422a93c0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ee4990[];
void FUN_142166ee0(void*);

void* FUN_1422a93c0(Object* apArg1)
{
    FUN_142166ee0(apArg1);
    apArg1->m0 = DAT_142ee4990;
    return apArg1;
}
}   // namespace f4m_1422a93c0

// @f4 0x1422a93f0
namespace f4m_1422a93f0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ee48f0[];
void FUN_142166f40(void*);

void* FUN_1422a93f0(Object* apArg1)
{
    FUN_142166f40(apArg1);
    apArg1->m0 = DAT_142ee48f0;
    return apArg1;
}
}   // namespace f4m_1422a93f0

// @f4 0x1422a9420
namespace f4m_1422a9420 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ee4e90[];
void FUN_142166e80(void*);

void* FUN_1422a9420(Object* apArg1)
{
    FUN_142166e80(apArg1);
    apArg1->m0 = DAT_142ee4e90;
    return apArg1;
}
}   // namespace f4m_1422a9420

// @f4 0x1422a9450
namespace f4m_1422a9450 {
extern uint8_t DAT_142ee4ef0[];
extern void FUN_14205f840(void);

uint64_t * FUN_1422a9450(uint64_t *argument1)
{
  FUN_14205f840();
  *argument1 = reinterpret_cast<uint64_t>(DAT_142ee4ef0);
  argument1[10] = (uint64_t)"camera";
  argument1[0xb] = (uint64_t)"default";
  argument1[0xc] = (uint64_t)"display";
  argument1[0xd] = (uint64_t)"localStorage";
  argument1[0xe] = (uint64_t)"microphone";
  argument1[0xf] = (uint64_t)"privacy";
  argument1[0x10] = (uint64_t)"settingsManager";
  return argument1;
}
}   // namespace f4m_1422a9450

// @f4 0x1422a94d0
namespace f4m_1422a94d0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ee5000[];
void FUN_142166e80(void*);

void* FUN_1422a94d0(Object* apArg1)
{
    FUN_142166e80(apArg1);
    apArg1->m0 = DAT_142ee5000;
    return apArg1;
}
}   // namespace f4m_1422a94d0

// @f4 0x1422a9500
namespace f4m_1422a9500 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x48];
    unsigned char m50; // +0x50
};

extern unsigned char DAT_142ee5060[];
void FUN_14205f840(void*);

void* FUN_1422a9500(Object* apArg1)
{
    FUN_14205f840(apArg1);
    apArg1->m0 = DAT_142ee5060;
    apArg1->m50 = 0;
    return apArg1;
}
}   // namespace f4m_1422a9500

// @f4 0x1422a9560
namespace f4m_1422a9560 {
struct VM {
    uint8_t unk00[0xa8];
    uint8_t flagA8;
};

struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

struct UnboxArgV0 {
    VM* vm00;
    void* dest08;
    RCntPtr* ptr10;
};

extern "C" void FUN_142081560(void* dest, RCntPtr* p);
extern "C" void FUN_1420c6790(RCntPtr* p);

void target_1422a9560(UnboxArgV0* self) {
    if (self->vm00->flagA8 == 0) {
        void* dest = self->dest08;
        RCntPtr* p = self->ptr10;
        if (p) {
            p->refCount20 = (p->refCount20 + 1) & 0x8fbfffff;
        }
        FUN_142081560(dest, p);
        if (p && !(reinterpret_cast<uintptr_t>(p) & 1) && (p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            FUN_1420c6790(p);
        }
    }
    RCntPtr* q = self->ptr10;
    if (q) {
        if (reinterpret_cast<uintptr_t>(q) & 1) {
            self->ptr10 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(q) - 1);
        } else if ((q->refCount20 & 0x3fffff) != 0) {
            --q->refCount20;
            FUN_1420c6790(q);
        }
    }
}
}   // namespace f4m_1422a9560

// @f4 0x1422a9600
namespace f4m_1422a9600 {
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

struct __declspec(novtable) TraitsSub_1422a9600 : public Traits {
    virtual ~TraitsSub_1422a9600();
};

TraitsSub_1422a9600::~TraitsSub_1422a9600() {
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
}   // namespace f4m_1422a9600

// @f4 0x1422a9680
namespace f4m_1422a9680 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x40];
    Object2* m40; // +0x40
};

struct Object2
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

void FUN_14206c290(void*);
void* FUN_1420c6790(void*);

void FUN_1422a9680(Object* apArg1)
{
    if (apArg1->m40 != 0)
    {
        if ((((unsigned __int64)apArg1->m40) & 1) != 0)
        {
            apArg1->m40 = (Object2*)((uint8_t*)apArg1->m40 - 1);
            FUN_14206c290(apArg1);
            return;
        }
        if ((apArg1->m40->m20 & 0x3fffff) != 0)
        {
            void* value = apArg1->m40;
            apArg1->m40->m20 = apArg1->m40->m20 - 1;
            FUN_1420c6790(value);
        }
    }
    FUN_14206c290(apArg1);
}
}   // namespace f4m_1422a9680

// @f4 0x1422a96d0
namespace f4m_1422a96d0 {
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

struct __declspec(novtable) TraitsSub_1422a96d0 : public Traits {
    virtual ~TraitsSub_1422a96d0();
};

TraitsSub_1422a96d0::~TraitsSub_1422a96d0() {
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
}   // namespace f4m_1422a96d0

// @f4 0x1422a9740
namespace f4m_1422a9740 {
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

struct __declspec(novtable) TraitsSub_1422a9740 : public Traits {
    virtual ~TraitsSub_1422a9740();
};

TraitsSub_1422a9740::~TraitsSub_1422a9740() {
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
}   // namespace f4m_1422a9740

// @f4 0x1422a97b0
namespace f4m_1422a97b0 {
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

struct __declspec(novtable) TraitsSub_1422a97b0 : public Traits {
    virtual ~TraitsSub_1422a97b0();
};

TraitsSub_1422a97b0::~TraitsSub_1422a97b0() {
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
}   // namespace f4m_1422a97b0

// @f4 0x1422a9820
namespace f4m_1422a9820 {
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

struct __declspec(novtable) TraitsSub_1422a9820 : public Traits {
    virtual ~TraitsSub_1422a9820();
};

TraitsSub_1422a9820::~TraitsSub_1422a9820() {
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
}   // namespace f4m_1422a9820

// @f4 0x1422a9890
namespace f4m_1422a9890 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x48];
    Object3* m48; // +0x48
    uint8_t pad50[0x8];
    Object2* m58; // +0x58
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

void FUN_14206c290(void*);
void* FUN_1420c6790(void*);

void FUN_1422a9890(Object* apArg1)
{
    if (apArg1->m58 != 0)
    {
        if ((((unsigned __int64)apArg1->m58) & 1) != 0)
        {
            apArg1->m58 = (Object2*)((uint8_t*)apArg1->m58 - 1);
        }
        else
        {
            if ((apArg1->m58->m20 & 0x3fffff) != 0)
            {
                void* value2 = apArg1->m58;
                apArg1->m58->m20 = apArg1->m58->m20 - 1;
                FUN_1420c6790(value2);
            }
        }
    }
    if (apArg1->m48 != 0)
    {
        if ((((unsigned __int64)apArg1->m48) & 1) != 0)
        {
            apArg1->m48 = (Object3*)((uint8_t*)apArg1->m48 - 1);
            FUN_14206c290(apArg1);
            return;
        }
        if ((apArg1->m48->m20 & 0x3fffff) != 0)
        {
            void* value4 = apArg1->m48;
            apArg1->m48->m20 = apArg1->m48->m20 - 1;
            FUN_1420c6790(value4);
        }
    }
    FUN_14206c290(apArg1);
}
}   // namespace f4m_1422a9890

// @f4 0x1422a9910
namespace f4m_1422a9910 {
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

struct __declspec(novtable) TraitsSub_1422a9910 : public Traits {
    virtual ~TraitsSub_1422a9910();
};

TraitsSub_1422a9910::~TraitsSub_1422a9910() {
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
}   // namespace f4m_1422a9910

// @f4 0x1422a9980
namespace f4m_1422a9980 {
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

struct __declspec(novtable) TraitsSub_1422a9980 : public Traits {
    virtual ~TraitsSub_1422a9980();
};

TraitsSub_1422a9980::~TraitsSub_1422a9980() {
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
}   // namespace f4m_1422a9980

// @f4 0x1422a9a10
namespace f4m_1422a9a10 {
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

struct __declspec(novtable) TraitsSub_1422a9a10 : public Traits {
    virtual ~TraitsSub_1422a9a10();
};

TraitsSub_1422a9a10::~TraitsSub_1422a9a10() {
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
}   // namespace f4m_1422a9a10

// @f4 0x1422a9a80
namespace f4m_1422a9a80 {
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

struct __declspec(novtable) TraitsSub_1422a9a80 : public Traits {
    virtual ~TraitsSub_1422a9a80();
};

TraitsSub_1422a9a80::~TraitsSub_1422a9a80() {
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
}   // namespace f4m_1422a9a80

// @f4 0x1422a9af0
namespace f4m_1422a9af0 {
struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

extern "C" void FUN_1420c6790(RCntPtr* p);

RCntPtr** target_1422a9af0(RCntPtr** self, RCntPtr** other) {
    if (other != self) {
        RCntPtr* p = *other;
        if (p) {
            p->refCount20 = (p->refCount20 + 1) & 0x8fbfffff;
        }
        RCntPtr* old = *self;
        if (old) {
            if (reinterpret_cast<uintptr_t>(old) & 1) {
                *self = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(old) - 1);
            } else if ((old->refCount20 & 0x3fffff) != 0) {
                --old->refCount20;
                FUN_1420c6790(old);
            }
        }
        *self = *other;
    }
    return self;
}
}   // namespace f4m_1422a9af0

// @f4 0x1422a9b70
namespace f4m_1422a9b70 {
struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

struct ScaleformHeap {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Free(void* p);
};

extern "C" ScaleformHeap* DAT_146577eb0;
extern "C" void FUN_1420c6790(RCntPtr* p);
extern "C" void FUN_14206e3c0(void* self);

struct Traits {
    uint8_t unk00[0xc8];
    RCntPtr* ptrC8;
};

Traits* target_1422a9b70(Traits* self, uint32_t flags) {
    RCntPtr* p = self->ptrC8;
    if (p) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptrC8 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else if ((p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            FUN_1420c6790(p);
        }
    }
    FUN_14206e3c0(self);
    if (flags & 1) {
        DAT_146577eb0->Free(self);
    }
    return self;
}
}   // namespace f4m_1422a9b70

// @f4 0x1422a9be0
namespace f4m_1422a9be0 {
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
void FUN_14206bcd0(void*, int);

void* FUN_1422a9be0(void* apArg1, int apArg2)
{
    FUN_14206bcd0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422a9be0

// @f4 0x1422a9c20
namespace f4m_1422a9c20 {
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
void FUN_14206ba40(void*, int);

void* FUN_1422a9c20(void* apArg1, int apArg2)
{
    FUN_14206ba40(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422a9c20

// @f4 0x1422a9c60
namespace f4m_1422a9c60 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x40];
    Object2* m40; // +0x40
};

struct Object2
{
    uint8_t pad0[0x20];
    int m20; // +0x20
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
void FUN_14206c290(void*);
void FUN_1420c6790(void*, int);

void* FUN_1422a9c60(Object* apArg1, int apArg2)
{
    if (apArg1->m40 != 0)
    {
        if ((((unsigned __int64)apArg1->m40) & 1) != 0)
        {
            apArg1->m40 = (Object2*)((uint8_t*)apArg1->m40 - 1);
        }
        else
        {
            if ((apArg1->m40->m20 & 0x3fffff) != 0)
            {
                void* value2 = apArg1->m40;
                apArg1->m40->m20 = apArg1->m40->m20 - 1;
                FUN_1420c6790(value2, apArg2);
            }
        }
    }
    FUN_14206c290(apArg1);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422a9c60

// @f4 0x1422a9cd0
namespace f4m_1422a9cd0 {
struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

struct ScaleformHeap {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Free(void* p);
};

extern "C" ScaleformHeap* DAT_146577eb0;
extern "C" void FUN_1420c6790(RCntPtr* p);
extern "C" void FUN_14206e3c0(void* self);

struct Traits {
    uint8_t unk00[0xc8];
    RCntPtr* ptrC8;
};

Traits* target_1422a9cd0(Traits* self, uint32_t flags) {
    RCntPtr* p = self->ptrC8;
    if (p) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptrC8 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else if ((p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            FUN_1420c6790(p);
        }
    }
    FUN_14206e3c0(self);
    if (flags & 1) {
        DAT_146577eb0->Free(self);
    }
    return self;
}
}   // namespace f4m_1422a9cd0

// @f4 0x1422a9d40
namespace f4m_1422a9d40 {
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
void FUN_14206bcd0(void*, int);

void* FUN_1422a9d40(void* apArg1, int apArg2)
{
    FUN_14206bcd0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422a9d40

// @f4 0x1422a9d80
namespace f4m_1422a9d80 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0xc8];
    Object2* mc8; // +0xc8
};

struct Object2
{
    uint8_t pad0[0x20];
    int m20; // +0x20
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
    virtual void* vf12(void*);
};

extern Object3* DAT_146577eb0;
void* FUN_14206e3c0(void*);
void* FUN_1420c6790(void*, int);

void* FUN_1422a9d80(Object* apArg1, int apArg2)
{
    if (apArg1->mc8 != 0)
    {
        if ((((unsigned __int64)apArg1->mc8) & 1) != 0)
        {
            apArg1->mc8 = (Object2*)((uint8_t*)apArg1->mc8 - 1);
        }
        else
        {
            if ((apArg1->mc8->m20 & 0x3fffff) != 0)
            {
                void* value2 = apArg1->mc8;
                apArg1->mc8->m20 = apArg1->mc8->m20 - 1;
                FUN_1420c6790(value2, apArg2);
            }
        }
    }
    FUN_14206e3c0(apArg1);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422a9d80

// @f4 0x1422a9df0
namespace f4m_1422a9df0 {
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
void FUN_14206bcd0(void*, int);

void* FUN_1422a9df0(void* apArg1, int apArg2)
{
    FUN_14206bcd0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422a9df0

// @f4 0x1422a9e30
namespace f4m_1422a9e30 {
struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

struct ScaleformHeap {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Free(void* p);
};

extern "C" ScaleformHeap* DAT_146577eb0;
extern "C" void FUN_1420c6790(RCntPtr* p);
extern "C" void FUN_14206e3c0(void* self);

struct Traits {
    uint8_t unk00[0xc8];
    RCntPtr* ptrC8;
};

Traits* target_1422a9e30(Traits* self, uint32_t flags) {
    RCntPtr* p = self->ptrC8;
    if (p) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptrC8 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else if ((p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            FUN_1420c6790(p);
        }
    }
    FUN_14206e3c0(self);
    if (flags & 1) {
        DAT_146577eb0->Free(self);
    }
    return self;
}
}   // namespace f4m_1422a9e30

// @f4 0x1422a9ea0
namespace f4m_1422a9ea0 {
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
void FUN_14206bcd0(void*, int);

void* FUN_1422a9ea0(void* apArg1, int apArg2)
{
    FUN_14206bcd0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422a9ea0

// @f4 0x1422a9ee0
namespace f4m_1422a9ee0 {
struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

struct ScaleformHeap {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Free(void* p);
};

extern "C" ScaleformHeap* DAT_146577eb0;
extern "C" void FUN_1420c6790(RCntPtr* p);
extern "C" void FUN_14206e3c0(void* self);

struct Traits {
    uint8_t unk00[0xc8];
    RCntPtr* ptrC8;
};

Traits* target_1422a9ee0(Traits* self, uint32_t flags) {
    RCntPtr* p = self->ptrC8;
    if (p) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptrC8 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else if ((p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            FUN_1420c6790(p);
        }
    }
    FUN_14206e3c0(self);
    if (flags & 1) {
        DAT_146577eb0->Free(self);
    }
    return self;
}
}   // namespace f4m_1422a9ee0

// @f4 0x1422a9f50
namespace f4m_1422a9f50 {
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
void FUN_14206ba40(void*, int);

void* FUN_1422a9f50(void* apArg1, int apArg2)
{
    FUN_14206ba40(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422a9f50

// @f4 0x1422a9f90
namespace f4m_1422a9f90 {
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
void FUN_1422a9890(void*, int);

void* FUN_1422a9f90(void* apArg1, int apArg2)
{
    FUN_1422a9890(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422a9f90

// @f4 0x1422a9fd0
namespace f4m_1422a9fd0 {
struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

struct ScaleformHeap {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Free(void* p);
};

extern "C" ScaleformHeap* DAT_146577eb0;
extern "C" void FUN_1420c6790(RCntPtr* p);
extern "C" void FUN_14206e3c0(void* self);

struct Traits {
    uint8_t unk00[0xc8];
    RCntPtr* ptrC8;
};

Traits* target_1422a9fd0(Traits* self, uint32_t flags) {
    RCntPtr* p = self->ptrC8;
    if (p) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptrC8 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else if ((p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            FUN_1420c6790(p);
        }
    }
    FUN_14206e3c0(self);
    if (flags & 1) {
        DAT_146577eb0->Free(self);
    }
    return self;
}
}   // namespace f4m_1422a9fd0
