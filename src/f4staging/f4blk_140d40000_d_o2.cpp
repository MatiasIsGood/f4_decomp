// src/f4staging/f4blk_140d40000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x140d4d110
namespace f4m_140d4d110 {
class RefCounted_140d4d110
{
public:
    virtual void Unk00();
    virtual void DeleteThis();          // 0x08

    void DecRef()
    {
        if (_InterlockedDecrement((long*)&refCount) == 0)
            DeleteThis();
    }

    uint32_t refCount;                  // 0x08
};

extern RefCounted_140d4d110* DAT_14609a030;

void FUN_141ba46d0(RefCounted_140d4d110* object, void* arg);

void FUN_140d4d110()
{
    FUN_141ba46d0(DAT_14609a030, 0);
    RefCounted_140d4d110* old = DAT_14609a030;
    if (old)
    {
        DAT_14609a030 = 0;
        old->DecRef();
    }
}
}   // namespace f4m_140d4d110

// @f4 0x140d4d170
namespace f4m_140d4d170 {
extern "C" void* DAT_145aa4358;
struct Obj {
    char m_pad_0[0x140];
    void* m_v;
};

void* FUN_140d4d170() { return ((Obj*)DAT_145aa4358)->m_v; }
}   // namespace f4m_140d4d170

// @f4 0x140d4d180
namespace f4m_140d4d180 {
extern void* DAT_1458def88;

void* FUN_140d4d180()
{
    return DAT_1458def88;
}
}   // namespace f4m_140d4d180

// @f4 0x140d4d190
namespace f4m_140d4d190 {
struct Obj { char m_pad[1]; };
Obj* FUN_140d4d190(Obj* self) { return (Obj*)((char*)self + 0xa0); }
}   // namespace f4m_140d4d190

// @f4 0x140d4d1a0
namespace f4m_140d4d1a0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint8_t unk40;
};

void* FUN_140d4d1a0(UnkObject* self) {
    return &self->unk40;
}
}   // namespace f4m_140d4d1a0

// @f4 0x140d4d1b0
namespace f4m_140d4d1b0 {
struct Obj {
    char m_pad_0x0[0x150];
    void* m_value;
};

void* FUN_140d4d1b0(Obj* self) { return self->m_value; }
}   // namespace f4m_140d4d1b0

// @f4 0x140d4d1c0
namespace f4m_140d4d1c0 {
extern uint8_t DAT_1436e95e8;

uint32_t FUN_140d4d1c0()
{
    return DAT_1436e95e8;
}
}   // namespace f4m_140d4d1c0

// @f4 0x140d4d1d0
namespace f4m_140d4d1d0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint16_t unk28;
    uint8_t unk2A;
    uint8_t unk2B;
};

unsigned int FUN_140d4d1d0(UnkObject* self) {
    return self->unk2B;
}
}   // namespace f4m_140d4d1d0

// @f4 0x140d4d1e0
namespace f4m_140d4d1e0 {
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
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
};


void FUN_140d4d1e0(Object* apArg1)
{
    apArg1->vf17();
}
}   // namespace f4m_140d4d1e0

// @f4 0x140d4d1f0
namespace f4m_140d4d1f0 {
// movzx eax, byte ptr [rcx + 0x1438]. // src: reasoned name

unsigned char FUN_140d4d1f0(void* self, void* a2)
{
    return *(unsigned char*)((char*)self + 0x1438);
}
}   // namespace f4m_140d4d1f0

// @f4 0x140d4d200
namespace f4m_140d4d200 {
// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_140d4d200(char* arg0)
{
    uint8_t value1 = *reinterpret_cast<uint8_t*>((arg0 + 0x54));
    *reinterpret_cast<uint8_t*>((arg0 + 0x54)) = 0x0;
    return value1;
}
}   // namespace f4m_140d4d200

// @f4 0x140d4d210
namespace f4m_140d4d210 {
// FUN_140d4d210: tests two status bits packed into the 16-bit word at offset 0x40.
// src: reasoned name (the word holds flag bits 8 and 11 of the object's status).
bool FUN_140d4d210(const void* object) {
    uint16_t flags = *reinterpret_cast<const uint16_t*>(
        static_cast<const char*>(object) + 0x40);

    uint8_t first = static_cast<uint8_t>(flags >> 8);
    uint8_t second = static_cast<uint8_t>(flags >> 11);
    return (first & 1) && (second & 1);
}
}   // namespace f4m_140d4d210

// @f4 0x140d4d230
namespace f4m_140d4d230 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint8_t unk28;
};

void* FUN_140d4d230(UnkObject* self) {
    return &self->unk28;
}
}   // namespace f4m_140d4d230

// @f4 0x140d4d270
namespace f4m_140d4d270 {
extern unsigned int DAT_1438c4e6c;
void FUN_140d4d270()
{
    ++DAT_1438c4e6c;
}
}   // namespace f4m_140d4d270

// @f4 0x140d4d280
namespace f4m_140d4d280 {
extern char DAT_141b672a0[];
extern char* DAT_145b673c0;

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void FUN_140d4d280()
{
    DAT_145b673c0 = DAT_141b672a0;
}
}   // namespace f4m_140d4d280

// @f4 0x140d4d290
namespace f4m_140d4d290 {
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void* FUN_141b0efd0(void* self, uint64_t size, bool a, bool b);
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980[];
extern "C" void* DAT_14609bdc0;
extern "C" uint8_t DAT_142d3ba98[];

struct RegSettingCollection_140d4d290 {
    void* vftable;
    uint8_t unk08;
    uint8_t unk09[0x107];
    void* unk110;
    void* unk118;
    void* unk120;
};

extern "C" void FUN_140d4d290()
{
    if (DAT_14609bdc0 != nullptr) {
        return;
    }
    if (DAT_1438cce00 != 2U) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    RegSettingCollection_140d4d290* obj = static_cast<RegSettingCollection_140d4d290*>(
        FUN_141b0efd0(DAT_1438cc980, 0x128, false, false));
    if (obj != nullptr) {
        obj->unk110 = nullptr;
        obj->unk08 = 0;
        obj->unk118 = nullptr;
        obj->unk120 = nullptr;
        obj->vftable = DAT_142d3ba98;
        DAT_14609bdc0 = obj;
    } else {
        DAT_14609bdc0 = nullptr;
    }
}
}   // namespace f4m_140d4d290

// @f4 0x140d4d320
namespace f4m_140d4d320 {
extern uint32_t DAT_1438cd020;
extern uint32_t DAT_1438cd024;
extern uint8_t DAT_1438cd030[];
void FUN_142936d38(uint64_t, uint64_t, uint64_t);

void FUN_140d4d320(void)

{
  uint32_t value1;
  uint32_t value2;
  uint32_t *destination3;
  
  DAT_1438cd020 = 0;
  FUN_142936d38((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cd030)),(uint64_t)(0),(uint64_t)(0x2000000));
  destination3 = (uint32_t *)reinterpret_cast<uintptr_t>(DAT_1438cd030);
  value2 = 0;
  do {
    value1 = value2 + 1;
    if (value1 < 0x200000) {
      value2 = value1;
    }
    *destination3 = *destination3 & 0xffe00000;
    *destination3 = *destination3 | value2 & 0x1fffff;
    destination3 = destination3 + 4;
    value2 = value1;
  } while (value1 < 0x200000);
  DAT_1438cd024 = 0x1fffff;
  return;
}
}   // namespace f4m_140d4d320

// @f4 0x140d4d390
namespace f4m_140d4d390 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145aa4728;
extern SingletonSource DAT_145ab3e50;
Singleton* FUN_140d45af0(SingletonSource* source);

// Creates the global object on first use.
void FUN_140d4d390()
{
    if (!DAT_145aa4728)
        DAT_145aa4728 = FUN_140d45af0(&DAT_145ab3e50);
}
}   // namespace f4m_140d4d390

// @f4 0x140d4d3c0
namespace f4m_140d4d3c0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1459d75c8;
extern SingletonSource DAT_145ab38d0;
Singleton* FUN_140d45140(SingletonSource* source);

// Creates the global object on first use.
void FUN_140d4d3c0()
{
    if (!DAT_1459d75c8)
        DAT_1459d75c8 = FUN_140d45140(&DAT_145ab38d0);
}
}   // namespace f4m_140d4d3c0

// @f4 0x140d4d3f0
namespace f4m_140d4d3f0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145aa4710;
extern SingletonSource DAT_145ab3930;
Singleton* FUN_140e20f40(SingletonSource* source);

// Creates the global object on first use.
void FUN_140d4d3f0()
{
    if (!DAT_145aa4710)
        DAT_145aa4710 = FUN_140e20f40(&DAT_145ab3930);
}
}   // namespace f4m_140d4d3f0

// @f4 0x140d4d420
namespace f4m_140d4d420 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1459d75c0;
extern SingletonSource DAT_145ab3950;
Singleton* FUN_140f8cc10(SingletonSource* source);

// Creates the global object on first use.
void FUN_140d4d420()
{
    if (!DAT_1459d75c0)
        DAT_1459d75c0 = FUN_140f8cc10(&DAT_145ab3950);
}
}   // namespace f4m_140d4d420

// @f4 0x140d4d450
namespace f4m_140d4d450 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145a59110;
extern SingletonSource DAT_145ab3980;
Singleton* FUN_140834ec0(SingletonSource* source);

// Creates the global object on first use.
void FUN_140d4d450()
{
    if (!DAT_145a59110)
        DAT_145a59110 = FUN_140834ec0(&DAT_145ab3980);
}
}   // namespace f4m_140d4d450

// @f4 0x140d4d480
namespace f4m_140d4d480 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145a01710;
extern SingletonSource DAT_145aa5280;
Singleton* FUN_1406a2d10(SingletonSource* source);

// Creates the global object on first use.
void FUN_140d4d480()
{
    if (!DAT_145a01710)
        DAT_145a01710 = FUN_1406a2d10(&DAT_145aa5280);
}
}   // namespace f4m_140d4d480

// @f4 0x140d4d4b0
namespace f4m_140d4d4b0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458d0788;
extern SingletonSource DAT_145abc280;
Singleton* FUN_140d139b0(SingletonSource* source);

// Creates the global object on first use.
void FUN_140d4d4b0()
{
    if (!DAT_1458d0788)
        DAT_1458d0788 = FUN_140d139b0(&DAT_145abc280);
}
}   // namespace f4m_140d4d4b0

// @f4 0x140d4d4e0
namespace f4m_140d4d4e0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458d4660;
extern SingletonSource DAT_145aa8960;
Singleton* FUN_140180690(SingletonSource* source);

// Creates the global object on first use.
void FUN_140d4d4e0()
{
    if (!DAT_1458d4660)
        DAT_1458d4660 = FUN_140180690(&DAT_145aa8960);
}
}   // namespace f4m_140d4d4e0

// @f4 0x140d4d510
namespace f4m_140d4d510 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458d4bd0;
extern SingletonSource DAT_145aaac60;
Singleton* FUN_1402ada70(SingletonSource* source);

// Creates the global object on first use.
void FUN_140d4d510()
{
    if (!DAT_1458d4bd0)
        DAT_1458d4bd0 = FUN_1402ada70(&DAT_145aaac60);
}
}   // namespace f4m_140d4d510

// @f4 0x140d4d540
namespace f4m_140d4d540 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145aa4718;
extern SingletonSource DAT_145ab39e0;
Singleton* FUN_140e8f250(SingletonSource* source);

// Creates the global object on first use.
void FUN_140d4d540()
{
    if (!DAT_145aa4718)
        DAT_145aa4718 = FUN_140e8f250(&DAT_145ab39e0);
}
}   // namespace f4m_140d4d540

// @f4 0x140d4d570
namespace f4m_140d4d570 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458d0a98;
extern SingletonSource DAT_145ab30e0;
Singleton* FUN_14018faf0(SingletonSource* source);

// Creates the global object on first use.
void FUN_140d4d570()
{
    if (!DAT_1458d0a98)
        DAT_1458d0a98 = FUN_14018faf0(&DAT_145ab30e0);
}
}   // namespace f4m_140d4d570

// @f4 0x140d4d5a0
namespace f4m_140d4d5a0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1459da120;
extern SingletonSource DAT_145ac60a0;
Singleton* FUN_140d451c0(SingletonSource* source);

// Creates the global object on first use.
void FUN_140d4d5a0()
{
    if (!DAT_1459da120)
        DAT_1459da120 = FUN_140d451c0(&DAT_145ac60a0);
}
}   // namespace f4m_140d4d5a0

// @f4 0x140d4d5d0
namespace f4m_140d4d5d0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458d4980;
extern SingletonSource DAT_145aa8860;
Singleton* FUN_140d45280(SingletonSource* source);

// Creates the global object on first use.
void FUN_140d4d5d0()
{
    if (!DAT_1458d4980)
        DAT_1458d4980 = FUN_140d45280(&DAT_145aa8860);
}
}   // namespace f4m_140d4d5d0

// @f4 0x140d4d600
namespace f4m_140d4d600 {
extern void* DAT_1458ceb20;
void* FUN_140d4bfb0();

void FUN_140d4d600()
{
    if (DAT_1458ceb20 == 0)
    {
        DAT_1458ceb20 = FUN_140d4bfb0();
    }
}
}   // namespace f4m_140d4d600

// @f4 0x140d4d620
namespace f4m_140d4d620 {
extern unsigned char DAT_145aa5340[];
extern unsigned char DAT_145aa5348[];
extern unsigned char DAT_145aa5358[];
extern void* DAT_145a057e0;
void FUN_141b10d00(void*);
void FUN_141b10fd0(void*);

void FUN_140d4d620()
{
    if (DAT_145a057e0 == 0)
    {
        DAT_145a057e0 = DAT_145aa5340;
        FUN_141b10fd0(DAT_145aa5348);
        FUN_141b10d00(DAT_145aa5358);
        DAT_145a057e0 = DAT_145aa5340;
    }
}
}   // namespace f4m_140d4d620

// @f4 0x140d4d670
namespace f4m_140d4d670 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458d32f8;
extern SingletonSource DAT_145ab35e0;
Singleton* FUN_1407ee5b0(SingletonSource* source);

// Creates the global object on first use.
void FUN_140d4d670()
{
    if (!DAT_1458d32f8)
        DAT_1458d32f8 = FUN_1407ee5b0(&DAT_145ab35e0);
}
}   // namespace f4m_140d4d670

// @f4 0x140d4d6a0
namespace f4m_140d4d6a0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458d0778;
extern SingletonSource DAT_145ab3640;
Singleton* FUN_1407f8980(SingletonSource* source);

// Creates the global object on first use.
void FUN_140d4d6a0()
{
    if (!DAT_1458d0778)
        DAT_1458d0778 = FUN_1407f8980(&DAT_145ab3640);
}
}   // namespace f4m_140d4d6a0

// @f4 0x140d4d6d0
namespace f4m_140d4d6d0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458d0880;
extern SingletonSource DAT_145aa5360;
Singleton* FUN_140678580(SingletonSource* source);

// Creates the global object on first use.
void FUN_140d4d6d0()
{
    if (!DAT_1458d0880)
        DAT_1458d0880 = FUN_140678580(&DAT_145aa5360);
}
}   // namespace f4m_140d4d6d0

// @f4 0x140d4d700
namespace f4m_140d4d700 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145aa46f8;
extern SingletonSource DAT_145aa48d0;
Singleton* FUN_140d45490(SingletonSource* source);

// Creates the global object on first use.
void FUN_140d4d700()
{
    if (!DAT_145aa46f8)
        DAT_145aa46f8 = FUN_140d45490(&DAT_145aa48d0);
}
}   // namespace f4m_140d4d700

// @f4 0x140d4d730
namespace f4m_140d4d730 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145a59238;
extern SingletonSource DAT_145abc080;
Singleton* FUN_1409e5f40(SingletonSource* source);

// Creates the global object on first use.
void FUN_140d4d730()
{
    if (!DAT_145a59238)
        DAT_145a59238 = FUN_1409e5f40(&DAT_145abc080);
}
}   // namespace f4m_140d4d730

// @f4 0x140d4d760
namespace f4m_140d4d760 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145a5f668;
extern SingletonSource DAT_145aa4740;
Singleton* FUN_141b2bd10(SingletonSource* source);

// Creates the global object on first use.
void FUN_140d4d760()
{
    if (!DAT_145a5f668)
        DAT_145a5f668 = FUN_141b2bd10(&DAT_145aa4740);
}
}   // namespace f4m_140d4d760

// @f4 0x140d4d790
namespace f4m_140d4d790 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145aa4700;
extern SingletonSource DAT_145aa5150;
Singleton* FUN_1425329c0(SingletonSource* source);

// Creates the global object on first use.
void FUN_140d4d790()
{
    if (!DAT_145aa4700)
        DAT_145aa4700 = FUN_1425329c0(&DAT_145aa5150);
}
}   // namespace f4m_140d4d790

// @f4 0x140d4d7c0
namespace f4m_140d4d7c0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145aa4708;
extern SingletonSource DAT_145aa5250;
Singleton* FUN_14289a860(SingletonSource* source);

// Creates the global object on first use.
void FUN_140d4d7c0()
{
    if (!DAT_145aa4708)
        DAT_145aa4708 = FUN_14289a860(&DAT_145aa5250);
}
}   // namespace f4m_140d4d7c0

// @f4 0x140d4d7f0
namespace f4m_140d4d7f0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458de410;
extern SingletonSource DAT_145aa5010;
Singleton* FUN_142110430(SingletonSource* source);

// Creates the global object on first use.
void FUN_140d4d7f0()
{
    if (!DAT_1458de410)
        DAT_1458de410 = FUN_142110430(&DAT_145aa5010);
}
}   // namespace f4m_140d4d7f0

// @f4 0x140d4d820
namespace f4m_140d4d820 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458d0890;
extern SingletonSource DAT_145ab3750;
Singleton* FUN_140694e90(SingletonSource* source);

// Creates the global object on first use.
void FUN_140d4d820()
{
    if (!DAT_1458d0890)
        DAT_1458d0890 = FUN_140694e90(&DAT_145ab3750);
}
}   // namespace f4m_140d4d820

// @f4 0x140d4d850
namespace f4m_140d4d850 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145a5f890;
extern SingletonSource DAT_145abc110;
Singleton* FUN_1409e5950(SingletonSource* source);

// Creates the global object on first use.
void FUN_140d4d850()
{
    if (!DAT_145a5f890)
        DAT_145a5f890 = FUN_1409e5950(&DAT_145abc110);
}
}   // namespace f4m_140d4d850

// @f4 0x140d4d880
namespace f4m_140d4d880 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145aa4720;
extern SingletonSource DAT_145ab3e10;
Singleton* FUN_140f244f0(SingletonSource* source);

// Creates the global object on first use.
void FUN_140d4d880()
{
    if (!DAT_145aa4720)
        DAT_145aa4720 = FUN_140f244f0(&DAT_145ab3e10);
}
}   // namespace f4m_140d4d880

// @f4 0x140d4d8b0
namespace f4m_140d4d8b0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1459d9dc8;
extern SingletonSource DAT_145ab3a50;
Singleton* FUN_1410840e0(SingletonSource* source);

// Creates the global object on first use.
void FUN_140d4d8b0()
{
    if (!DAT_1459d9dc8)
        DAT_1459d9dc8 = FUN_1410840e0(&DAT_145ab3a50);
}
}   // namespace f4m_140d4d8b0

// @f4 0x140d4d910
namespace f4m_140d4d910 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1459da210;
extern SingletonSource DAT_145aa4780;
Singleton* FUN_141b27830(SingletonSource* source);

// Creates the global object on first use.
void FUN_140d4d910()
{
    if (!DAT_1459da210)
        DAT_1459da210 = FUN_141b27830(&DAT_145aa4780);
}
}   // namespace f4m_140d4d910

// @f4 0x140d4d940
namespace f4m_140d4d940 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458e0ae8;
extern SingletonSource DAT_145aa50b0;
Singleton* FUN_1424d6990(SingletonSource* source);

// Creates the global object on first use.
void FUN_140d4d940()
{
    if (!DAT_1458e0ae8)
        DAT_1458e0ae8 = FUN_1424d6990(&DAT_145aa50b0);
}
}   // namespace f4m_140d4d940

// @f4 0x140d4d970
namespace f4m_140d4d970 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458d0ad0;
extern SingletonSource DAT_145aa8930;
Singleton* FUN_140630bd0(SingletonSource* source);

// Creates the global object on first use.
void FUN_140d4d970()
{
    if (!DAT_1458d0ad0)
        DAT_1458d0ad0 = FUN_140630bd0(&DAT_145aa8930);
}
}   // namespace f4m_140d4d970

// @f4 0x140d4d9a0
namespace f4m_140d4d9a0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145a5fc90;
extern SingletonSource DAT_145abc3e0;
Singleton* FUN_14126f2c0(SingletonSource* source);

// Creates the global object on first use.
void FUN_140d4d9a0()
{
    if (!DAT_145a5fc90)
        DAT_145a5fc90 = FUN_14126f2c0(&DAT_145abc3e0);
}
}   // namespace f4m_140d4d9a0

// @f4 0x140d4d9d0
namespace f4m_140d4d9d0 {
extern unsigned char DAT_145abc140[];
extern void* DAT_145a600f0;
void* FUN_140a01d00(void*);

void FUN_140d4d9d0()
{
    if (DAT_145a600f0 == 0)
    {
        DAT_145a600f0 = FUN_140a01d00(DAT_145abc140);
    }
}
}   // namespace f4m_140d4d9d0

// @f4 0x140d4da00
namespace f4m_140d4da00 {
struct GameUIModel;

extern GameUIModel* DAT_145a62f40;
extern GameUIModel DAT_145abc1b0;
GameUIModel* FUN_140a50d30(GameUIModel* storage);

void FUN_140d4da00()
{
    if (DAT_145a62f40 == 0)
    {
        DAT_145a62f40 = FUN_140a50d30(&DAT_145abc1b0);
    }
}
}   // namespace f4m_140d4da00

// @f4 0x140d4da30
namespace f4m_140d4da30 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458d3308;
extern SingletonSource DAT_145abd8f0;
Singleton* FUN_141370d60(SingletonSource* source);

// Creates the global object on first use.
void FUN_140d4da30()
{
    if (!DAT_1458d3308)
        DAT_1458d3308 = FUN_141370d60(&DAT_145abd8f0);
}
}   // namespace f4m_140d4da30

// @f4 0x140d4da60
namespace f4m_140d4da60 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145a60168;
extern SingletonSource DAT_145abc260;
Singleton* FUN_140a02df0(SingletonSource* source);

// Creates the global object on first use.
void FUN_140d4da60()
{
    if (!DAT_145a60168)
        DAT_145a60168 = FUN_140a02df0(&DAT_145abc260);
}
}   // namespace f4m_140d4da60

// @f4 0x140d4da90
namespace f4m_140d4da90 {
// FUN_140d4da90: lazily creates the cached singleton the first time it is needed.

struct SingletonStorage
{
    unsigned char pad00[0x8];
};

extern SingletonStorage DAT_145abc160;
extern void* DAT_1459da118;

void* FUN_140d45750(SingletonStorage* a_storage);

void FUN_140d4da90()
{
    if (!DAT_1459da118) {
        DAT_1459da118 = FUN_140d45750(&DAT_145abc160);
    }
}
}   // namespace f4m_140d4da90

// @f4 0x140d4dac0
namespace f4m_140d4dac0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145a67e60;
extern SingletonSource DAT_145abc6b0;
Singleton* FUN_140b81da0(SingletonSource* source);

// Creates the global object on first use.
void FUN_140d4dac0()
{
    if (!DAT_145a67e60)
        DAT_145a67e60 = FUN_140b81da0(&DAT_145abc6b0);
}
}   // namespace f4m_140d4dac0

// @f4 0x140d4daf0
namespace f4m_140d4daf0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145a675a0;
extern SingletonSource DAT_145abc6e0;
Singleton* FUN_140d45920(SingletonSource* source);

// Creates the global object on first use.
void FUN_140d4daf0()
{
    if (!DAT_145a675a0)
        DAT_145a675a0 = FUN_140d45920(&DAT_145abc6e0);
}
}   // namespace f4m_140d4daf0

// @f4 0x140d4db50
namespace f4m_140d4db50 {
extern void* DAT_145a6ad70;
void* FUN_140d4c240();

void FUN_140d4db50()
{
    if (DAT_145a6ad70 == 0)
    {
        DAT_145a6ad70 = FUN_140d4c240();
    }
}
}   // namespace f4m_140d4db50

// @f4 0x140d4db70
namespace f4m_140d4db70 {
extern unsigned char DAT_145ab3af0[];
extern unsigned char DAT_145ab3af8[];
extern unsigned char DAT_145ab3b08[];
extern void* DAT_145a6bd90;
void FUN_141b10d00(void*);
void FUN_141b10fd0(void*);

void FUN_140d4db70()
{
    if (DAT_145a6bd90 == 0)
    {
        DAT_145a6bd90 = DAT_145ab3af0;
        FUN_141b10fd0(DAT_145ab3af8);
        FUN_141b10d00(DAT_145ab3b08);
        DAT_145a6bd90 = DAT_145ab3af0;
    }
}
}   // namespace f4m_140d4db70

// @f4 0x140d4dbc0
namespace f4m_140d4dbc0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145a6ab60;
extern SingletonSource DAT_145abd8d0;
Singleton* FUN_140c776f0(SingletonSource* source);

// Creates the global object on first use.
void FUN_140d4dbc0()
{
    if (!DAT_145a6ab60)
        DAT_145a6ab60 = FUN_140c776f0(&DAT_145abd8d0);
}
}   // namespace f4m_140d4dbc0

// @f4 0x140d4dbf0
namespace f4m_140d4dbf0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458d32f0;
extern SingletonSource DAT_145ab3170;
Singleton* FUN_140fc8fa0(SingletonSource* source);

// Creates the global object on first use.
void FUN_140d4dbf0()
{
    if (!DAT_1458d32f0)
        DAT_1458d32f0 = FUN_140fc8fa0(&DAT_145ab3170);
}
}   // namespace f4m_140d4dbf0

// @f4 0x140d4dc20
namespace f4m_140d4dc20 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458d0ad8;
extern SingletonSource DAT_145abc350;
Singleton* FUN_1412a7af0(SingletonSource* source);

// Creates the global object on first use.
void FUN_140d4dc20()
{
    if (!DAT_1458d0ad8)
        DAT_1458d0ad8 = FUN_1412a7af0(&DAT_145abc350);
}
}   // namespace f4m_140d4dc20

// @f4 0x140d4dc50
namespace f4m_140d4dc50 {
// One-time initializer for the MenuCursor singleton: constructs it into the
// static buffer on first use.  // src: PDB 1.10.155
// MenuCursor::MenuCursor(buffer)  // src: PDB 1.10.155

extern unsigned __int64 DAT_145a67210;
extern unsigned char DAT_145aa5050[];
extern unsigned char* FUN_142113b00(unsigned char* buffer);

void FUN_140d4dc50()
{
	if (DAT_145a67210 == 0)
		DAT_145a67210 = (unsigned __int64)FUN_142113b00(DAT_145aa5050);
}
}   // namespace f4m_140d4dc50

// @f4 0x140d4dc80
namespace f4m_140d4dc80 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458ceb30;
extern SingletonSource DAT_145abc020;
Singleton* FUN_140ca2560(SingletonSource* source);

// Creates the global object on first use.
void FUN_140d4dc80()
{
    if (!DAT_1458ceb30)
        DAT_1458ceb30 = FUN_140ca2560(&DAT_145abc020);
}
}   // namespace f4m_140d4dc80

// @f4 0x140d4dcb0
namespace f4m_140d4dcb0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458d0ae8;
extern SingletonSource DAT_145abc740;
Singleton* FUN_1412ad040(SingletonSource* source);

// Creates the global object on first use.
void FUN_140d4dcb0()
{
    if (!DAT_1458d0ae8)
        DAT_1458d0ae8 = FUN_1412ad040(&DAT_145abc740);
}
}   // namespace f4m_140d4dcb0

// @f4 0x140d4dce0
namespace f4m_140d4dce0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145a6bda8;
extern SingletonSource DAT_145aa51f0;
Singleton* FUN_1425309f0(SingletonSource* source);

// Creates the global object on first use.
void FUN_140d4dce0()
{
    if (!DAT_145a6bda8)
        DAT_145a6bda8 = FUN_1425309f0(&DAT_145aa51f0);
}
}   // namespace f4m_140d4dce0

// @f4 0x140d4dd10
namespace f4m_140d4dd10 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145a6bd98;
extern SingletonSource DAT_145ab3e20;
Singleton* FUN_140f24d10(SingletonSource* source);

// Creates the global object on first use.
void FUN_140d4dd10()
{
    if (!DAT_145a6bd98)
        DAT_145a6bd98 = FUN_140f24d10(&DAT_145ab3e20);
}
}   // namespace f4m_140d4dd10

// @f4 0x140d4dd40
namespace f4m_140d4dd40 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145a6bdb0;
extern SingletonSource DAT_145aa5220;
Singleton* FUN_142531d60(SingletonSource* source);

// Creates the global object on first use.
void FUN_140d4dd40()
{
    if (!DAT_145a6bdb0)
        DAT_145a6bdb0 = FUN_142531d60(&DAT_145aa5220);
}
}   // namespace f4m_140d4dd40

// @f4 0x140d4dd70
namespace f4m_140d4dd70 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145a65b00;
extern SingletonSource DAT_145ab37e0;
Singleton* FUN_140b7a8a0(SingletonSource* source);

// Creates the global object on first use.
void FUN_140d4dd70()
{
    if (!DAT_145a65b00)
        DAT_145a65b00 = FUN_140b7a8a0(&DAT_145ab37e0);
}
}   // namespace f4m_140d4dd70

// @f4 0x140d4dda0
namespace f4m_140d4dda0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458d0af8;
extern SingletonSource DAT_145ab3240;
Singleton* FUN_140756860(SingletonSource* source);

// Creates the global object on first use.
void FUN_140d4dda0()
{
    if (!DAT_1458d0af8)
        DAT_1458d0af8 = FUN_140756860(&DAT_145ab3240);
}
}   // namespace f4m_140d4dda0

// @f4 0x140d4ddd0
namespace f4m_140d4ddd0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458cd038;
extern SingletonSource DAT_145ab3500;
Singleton* FUN_140767f70(SingletonSource* source);

// Creates the global object on first use.
void FUN_140d4ddd0()
{
    if (!DAT_1458cd038)
        DAT_1458cd038 = FUN_140767f70(&DAT_145ab3500);
}
}   // namespace f4m_140d4ddd0

// @f4 0x140d4de00
namespace f4m_140d4de00 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458d0af0;
extern SingletonSource DAT_145abc790;
Singleton* FUN_140c05b80(SingletonSource* source);

// Creates the global object on first use.
void FUN_140d4de00()
{
    if (!DAT_1458d0af0)
        DAT_1458d0af0 = FUN_140c05b80(&DAT_145abc790);
}
}   // namespace f4m_140d4de00

// @f4 0x140d4de30
namespace f4m_140d4de30 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1459d9dd0;
extern SingletonSource DAT_145abd4e0;
Singleton* FUN_140c1ed60(SingletonSource* source);

// Creates the global object on first use.
void FUN_140d4de30()
{
    if (!DAT_1459d9dd0)
        DAT_1459d9dd0 = FUN_140c1ed60(&DAT_145abd4e0);
}
}   // namespace f4m_140d4de30

// @f4 0x140d4de60
namespace f4m_140d4de60 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1459da218;
extern SingletonSource DAT_145abbd70;
Singleton* FUN_140f42370(SingletonSource* source);

// Creates the global object on first use.
void FUN_140d4de60()
{
    if (!DAT_1459da218)
        DAT_1459da218 = FUN_140f42370(&DAT_145abbd70);
}
}   // namespace f4m_140d4de60

// @f4 0x140d4de90
namespace f4m_140d4de90 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458cee98;
extern SingletonSource DAT_145ab3bf0;
Singleton* FUN_140f02e70(SingletonSource* source);

// Creates the global object on first use.
void FUN_140d4de90()
{
    if (!DAT_1458cee98)
        DAT_1458cee98 = FUN_140f02e70(&DAT_145ab3bf0);
}
}   // namespace f4m_140d4de90

// @f4 0x140d4dec0
namespace f4m_140d4dec0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145a5cd60;
extern SingletonSource DAT_145abbfd0;
Singleton* FUN_140f4d2e0(SingletonSource* source);

// Creates the global object on first use.
void FUN_140d4dec0()
{
    if (!DAT_145a5cd60)
        DAT_145a5cd60 = FUN_140f4d2e0(&DAT_145abbfd0);
}
}   // namespace f4m_140d4dec0

// @f4 0x140d4def0
namespace f4m_140d4def0 {
extern int DAT_1438cce04;
extern int DAT_145abd6f0;
extern unsigned char DAT_145abd6d0[];
extern unsigned char DAT_145abd6d8[];
extern unsigned char DAT_145abd6e8[];
extern unsigned char DAT_145abd6f8[];
extern void* DAT_1458d0ae0;
void FUN_140d44f70(void*);
void FUN_141b10d00(void*);
void FUN_141b10fd0(void*);

void FUN_140d4def0()
{
    if (DAT_1458d0ae0 == 0)
    {
        DAT_1458d0ae0 = DAT_145abd6d0;
        FUN_141b10fd0(DAT_145abd6d8);
        FUN_141b10d00(DAT_145abd6e8);
        DAT_145abd6f0 = DAT_1438cce04;
        FUN_140d44f70(DAT_145abd6f8);
        DAT_1458d0ae0 = DAT_145abd6d0;
    }
}
}   // namespace f4m_140d4def0

// @f4 0x140d4df60
namespace f4m_140d4df60 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145aa4730;
extern SingletonSource DAT_145abd720;
Singleton* FUN_1412b5fd0(SingletonSource* source);

// Creates the global object on first use.
void FUN_140d4df60()
{
    if (!DAT_145aa4730)
        DAT_145aa4730 = FUN_1412b5fd0(&DAT_145abd720);
}
}   // namespace f4m_140d4df60

// @f4 0x140d4df90
namespace f4m_140d4df90 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145a73648;
extern SingletonSource DAT_145abd840;
Singleton* FUN_1412b8240(SingletonSource* source);

// Creates the global object on first use.
void FUN_140d4df90()
{
    if (!DAT_145a73648)
        DAT_145a73648 = FUN_1412b8240(&DAT_145abd840);
}
}   // namespace f4m_140d4df90

// @f4 0x140d4dfc0
namespace f4m_140d4dfc0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1459da208;
extern SingletonSource DAT_145abd870;
Singleton* FUN_140d45ed0(SingletonSource* source);

// Creates the global object on first use.
void FUN_140d4dfc0()
{
    if (!DAT_1459da208)
        DAT_1459da208 = FUN_140d45ed0(&DAT_145abd870);
}
}   // namespace f4m_140d4dfc0

// @f4 0x140d4dff0
namespace f4m_140d4dff0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458e2a30;
extern SingletonSource DAT_145ab3b10;
Singleton* FUN_140fdfb40(SingletonSource* source);

// Creates the global object on first use.
void FUN_140d4dff0()
{
    if (!DAT_1458e2a30)
        DAT_1458e2a30 = FUN_140fdfb40(&DAT_145ab3b10);
}
}   // namespace f4m_140d4dff0
