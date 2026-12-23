// src/f4staging/f4blk_141c60000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x141c630e0
namespace f4m_141c630e0 {
class FUN_141c630e0_Object
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual void unknown0f8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();
    virtual void unknown140();
    virtual uint16_t unknown148();
};

bool FUN_141c630e0(void* source, void* target, FUN_141c630e0_Object* object)
{
    return object->unknown148() != 0;
}
}   // namespace f4m_141c630e0

// @f4 0x141c63540
namespace f4m_141c63540 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad8[0x28];
    void* m0;
    int m30;
    float m34;
    float m38;
    float m3c;
    float m40;
    float m48;
    float m44;
    int m4c;
    int m50;
    int32_t m54;
    int m58;
    float m5c;
    float m60;
    float m64;
    float m68;
    int32_t m6c;
};

struct Object2
{
    unsigned int m0;
    int m4;
    unsigned int m8;
    int mc;
};

struct StackObj40
{
    char data[8];
};

extern "C" int8_t DAT_142e27348[];
extern "C" void* FUN_141b41d40(void*, const char*);
extern "C" void FUN_141b41e60(void* object);
extern "C" void* FUN_141c651d0(void* __restrict self, void* name, uint32_t order);

void* FUN_141c63540(Object* apArg1, const char* apArg2, uint32_t apArg3, float apArg4, float apArg5, float apArg6, float apArg7, float apArg8, float apArg9, Object2* apArg10, float apArg11, float apArg12, float apArg13, float apArg14)
{
    StackObj40 tmp;
    FUN_141c651d0(apArg1, (FUN_141b41d40(&tmp, apArg2)), apArg3);
    FUN_141b41e60(&tmp);
    (&apArg1->m34)[0] = apArg4;
    apArg1->m30 = 1056964608;
    apArg1->m38 = apArg5;
    apArg1->m3c = apArg6;
    ((void**)apArg1)[0] = DAT_142e27348;
    apArg1->m40 = apArg7;
    apArg1->m48 = apArg8;
    apArg1->m44 = apArg9;
    apArg1->m4c = apArg10->m0;
    apArg1->m50 = apArg10->m4;
    apArg1->m54 = apArg10->m8;
    int value4;
    value4 = apArg10->mc;
    apArg1->m6c = 0x3f800000;
    apArg1->m5c = apArg11;
    apArg1->m60 = apArg14;
    apArg1->m58 = value4;
    apArg1->m64 = apArg12;
    apArg1->m68 = apArg13;
    return apArg1;
}
}   // namespace f4m_141c63540

// @f4 0x141c63650
namespace f4m_141c63650 {
extern uint32_t DAT_143848ca0;
extern uint32_t DAT_143848ca4;
extern uint32_t DAT_143848ca8;
extern uint32_t DAT_143848cac;

class ModifierBase_FUN_141c65180
{
public:
    ModifierBase_FUN_141c65180() throw();
    virtual ~ModifierBase_FUN_141c65180();
    char pad08[0x30 - 0x8];
};

#pragma pack(push, 4)
class EmitterMid_141c63650 : public ModifierBase_FUN_141c65180
{
public:
    EmitterMid_141c63650() throw() : a(0.5f), b(0.0f), c(0), d(0), e(0) {}
    virtual ~EmitterMid_141c63650();

    float a;        // 0x30
    float b;        // 0x34
    uint64_t c;     // 0x38
    uint64_t d;     // 0x40
    uint32_t e;     // 0x48
};

class NiPSysEmitter : public EmitterMid_141c63650
{
public:
    NiPSysEmitter() throw();
    virtual ~NiPSysEmitter();

    uint32_t f0;    // 0x4c
    uint32_t f1;    // 0x50
    uint32_t f2;    // 0x54
    uint32_t f3;    // 0x58
    float g0;       // 0x5c
    float g1;       // 0x60
    uint32_t h0;    // 0x64
    uint32_t h1;    // 0x68
    float i;        // 0x6c
};

#pragma pack(pop)

// src: RTTI (vtable ??_7NiPSysEmitter@@6B@)
NiPSysEmitter::NiPSysEmitter() throw() :
    f0(DAT_143848ca0), f1(DAT_143848ca4), f2(DAT_143848ca8), f3(DAT_143848cac),
    g0(1.0f), g1(0.0f), h0(0), h1(0), i(1.0f)
{
}
}   // namespace f4m_141c63650

// @f4 0x141c636c0
namespace f4m_141c636c0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141c65250(void*, int);

void* FUN_141c636c0(void* apArg1, int apArg2)
{
    FUN_141c65250(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141c636c0

// @f4 0x141c63730
namespace f4m_141c63730 {
struct NiRTTI;
extern const NiRTTI DAT_145c0be60;

class NiPSysEmitter {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiPSysEmitter::GetRTTI() const
{
    return &DAT_145c0be60;
}
}   // namespace f4m_141c63730

// @f4 0x141c63740
namespace f4m_141c63740 {
struct C {
    long long unk00;
    long long unk08;
    long long unk10;
    long long unk18;
    long long unk20;
    long long unk28;
    long long unk30;
    long long unk38;
    long long unk40;
    void* unk48;
};

void* FUN_141c63740(C* self)
{
    return self->unk48;
}
}   // namespace f4m_141c63740

// @f4 0x141c63750
namespace f4m_141c63750 {
struct C {
    long long unk00;
    long long unk08;
    long long unk10;
    long long unk18;
    long long unk20;
    long long unk28;
    long long unk30;
    long long unk38;
    long long unk40;
    long long unk48;
    void* unk50;
};

void* FUN_141c63750(C* self)
{
    return self->unk50;
}
}   // namespace f4m_141c63750

// @f4 0x141c63760
namespace f4m_141c63760 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
    int unk38;
    int unk3c;
    int unk40;
    int unk44;
    int unk48;
    int unk4c;
    int unk50;
    int unk54;
    int unk58;
    int unk5c;
    int unk60;
    int unk64;
    int unk68;
    int unk6c;
    int unk70;
    int unk74;
    int unk78;
};
int FUN_141c63760(const UnknownRecord* record)
{
    return record->unk78;
}
}   // namespace f4m_141c63760

// @f4 0x141c63770
namespace f4m_141c63770 {
struct C {
    long long unk00;
    long long unk08;
    long long unk10;
    long long unk18;
    long long unk20;
    long long unk28;
    long long unk30;
    long long unk38;
    long long unk40;
    long long unk48;
    long long unk50;
    long long unk58;
    long long unk60;
    long long unk68;
    void* unk70;
};

void* FUN_141c63770(C* self)
{
    return self->unk70;
}
}   // namespace f4m_141c63770

// @f4 0x141c63780
namespace f4m_141c63780 {
// FUN_141c63780: returns the float at +0x190.
// src: reasoned (name unknown)
struct Object_141c63780 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    float    value;  // 190

    float FUN_141c63780();
};

float Object_141c63780::FUN_141c63780()
{
    return value;
}
}   // namespace f4m_141c63780

// @f4 0x141c63790
namespace f4m_141c63790 {
struct Obj {
    char m_pad_0x0[0x160];
    void* m_value;
};

void* FUN_141c63790(Obj* self) { return self->m_value; }
}   // namespace f4m_141c63790

// @f4 0x141c637a0
namespace f4m_141c637a0 {
void* FUN_141c637a0(void* value)
{
    return value;
}
}   // namespace f4m_141c637a0

// @f4 0x141c637b0
namespace f4m_141c637b0 {
struct Self141c637b0 {
    void* f000; int f008;
    float value;
};

// src: reasoned - float accessor at offset 0xc
void FUN_141c637b0(Self141c637b0* self, float value)
{
    self->value = value;
}
}   // namespace f4m_141c637b0

// @f4 0x141c637c0
namespace f4m_141c637c0 {
struct Self141c637c0 {
    void* f000; void* f008;
    float value;
};

// src: reasoned - float accessor at offset 0x10
void FUN_141c637c0(Self141c637c0* self, float value)
{
    self->value = value;
}
}   // namespace f4m_141c637c0

// @f4 0x141c637d0
namespace f4m_141c637d0 {
// NiPSysData::CreateClone (vtable slot 26): makes a new particle-system data
// object on the game heap (memory context 0x3E) and copies the members into it.

extern __declspec(thread) uint32_t DAT_146a8c9c0;

struct NiObject;
struct NiCloningProcess;

struct NiPSysData
{
	void* vtbl;
	char pad08[0x88];
	void* particleInfo;     // +0x90
	void* rotationSpeeds;   // +0x98
	uint32_t addedCount;    // +0xA0
	char padA4[0xC];
};

extern void* DAT_142e27528;  // NiPSysData vtable

void FUN_141b0f450(void* heap, void* initState);
void* FUN_141b0efd0(void* heap, unsigned int size, unsigned int alignment, bool aligned);
void FUN_141bd3000(void* memory);
void FUN_141c638b0(void* self, void* clone, void* cloning);

extern int DAT_1438cce00;
extern char DAT_1438cc980;

struct ContextSave_FUN_141c637d0
{
	explicit ContextSave_FUN_141c637d0(uint32_t a_context) : old(DAT_146a8c9c0) { DAT_146a8c9c0 = a_context; }
	void Restore() { DAT_146a8c9c0 = old; }
	uint32_t old;
};

NiObject* FUN_141c637d0(NiPSysData* self, NiCloningProcess* cloning)
{
	ContextSave_FUN_141c637d0 save(0x3E);
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	void* memory = FUN_141b0efd0(&DAT_1438cc980, sizeof(NiPSysData), 0, false);
	NiPSysData* clone;
	if (memory) {
		FUN_141bd3000(memory);
		clone = (NiPSysData*)memory;
		clone->vtbl = &DAT_142e27528;
		clone->particleInfo = 0;
		clone->rotationSpeeds = 0;
		clone->addedCount = 0;
	} else
		clone = 0;
	FUN_141c638b0(self, clone, cloning);
	save.Restore();
	return (NiObject*)clone;
}
}   // namespace f4m_141c637d0

// @f4 0x141c63f40
namespace f4m_141c63f40 {
void FUN_141bd2b30();

void FUN_141c63f40(void)
{
    FUN_141bd2b30();
    return;
}
}   // namespace f4m_141c63f40

// @f4 0x141c63f50
namespace f4m_141c63f50 {
void FUN_141bd2b40();

void FUN_141c63f50(void)
{
    FUN_141bd2b40();
    return;
}
}   // namespace f4m_141c63f50

// @f4 0x141c63f60
namespace f4m_141c63f60 {
typedef uint64_t (*StoredCallback1)(uint64_t, uint64_t, uint64_t);
void FUN_141bd2b50();

void FUN_141c63f60(int64_t argument1,int64_t argument2)



{

  int64_t *value1;

  int64_t value2;

  uint8_t auStackX_8 [8];

  

  FUN_141bd2b50();

  auStackX_8[0] = *(int64_t *)(argument1 + 0x98) != 0;

  value1 = *(int64_t **)(argument2 + 0x3a0);

  value2 = (*reinterpret_cast<const StoredCallback1*>((*value1 + 0x30)))((uint64_t)(value1), (uint64_t)(auStackX_8), (uint64_t)(1));

  value1[1] = value1[1] + value2;

  return;

}
}   // namespace f4m_141c63f60
