// src/f4staging/f4blk_140e80000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include <emmintrin.h>

// @f4 0x140e86090
namespace f4m_140e86090 {
// src: PC_PDB_2019 0x140e86090

class BGSLoadGameBuffer {
public:
    bool LoadFormID(uint32_t& arFormID);
    void LoadDataEndian(void* apData, uint32_t auiSize, uint32_t auiCount);
};

class BGSLoadFormBuffer : public BGSLoadGameBuffer {
};

class TESForm {
public:
    virtual ~TESForm();
    static TESForm* GetFormByNumericID(uint32_t auiFormID);
};

class TESBoundObject : public TESForm {
public:
    virtual ~TESBoundObject();
};

struct ObjectEquipParams {
    uint32_t m_field00;
    uint8_t m_reserved04[0x24];
    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);
};

class QueuedItem {
public:
    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    void* m_pReference;
    TESBoundObject* m_pObject;
    ObjectEquipParams m_equipParams;
    uint8_t m_byte38;
};

void QueuedItem::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    {
        uint32_t formID = 0;
        apLoadGameBuffer->LoadFormID(formID);
        this->m_pObject = dynamic_cast<TESBoundObject*>(TESForm::GetFormByNumericID(formID));
    }
    apLoadGameBuffer->LoadDataEndian(&this->m_equipParams.m_field00, 4, 4);
    apLoadGameBuffer->LoadDataEndian(&this->m_byte38, 1, 1);
    this->m_equipParams.LoadGame(apLoadGameBuffer);
}
}   // namespace f4m_140e86090

// @f4 0x140e86160
namespace f4m_140e86160 {
class NiObject {
public:
    bool FUN_140e86160(const NiObject* other);

    void* vtable;
};

bool NiObject::FUN_140e86160(const NiObject* other)
{
    return vtable == other->vtable;
}
}   // namespace f4m_140e86160

// @f4 0x140e86170
namespace f4m_140e86170 {
struct TargetStruct
{
    uint8_t unk00[0x10];
    uint8_t unk10;
    uint8_t unk11;
};

extern "C" bool FUN_140e86170(void* rcx, TargetStruct* rdx)
{
    if (rdx->unk10 != 0 && rdx->unk11 != 0)
    {
        return true;
    }

    return false;
}
}   // namespace f4m_140e86170

// @f4 0x140e86190
namespace f4m_140e86190 {
struct TargetStruct
{
    uint8_t unk00[0x10];
    uint8_t unk10;
    uint8_t unk11;
};

extern "C" bool FUN_140e86190(TargetStruct* self)
{
    if (self->unk10 != 0 && self->unk11 != 0)
    {
        return true;
    }

    return false;
}
}   // namespace f4m_140e86190

// @f4 0x140e861b0
namespace f4m_140e861b0 {
extern "C" void FUN_140e86190();

// src: reasoned - return the address bound at FUN_140e86190
void* FUN_140e861b0()
{
    return (void*)&FUN_140e86190;
}
}   // namespace f4m_140e861b0

// @f4 0x140e861c0
namespace f4m_140e861c0 {
struct UnkObject_140e861c0 {
    void* unk00;
};

// Stores a pointer in the object and returns the object.
UnkObject_140e861c0* FUN_140e861c0(UnkObject_140e861c0* obj, void* value)
{
    obj->unk00 = value;
    return obj;
}
}   // namespace f4m_140e861c0

// @f4 0x140e861d0
namespace f4m_140e861d0 {
extern "C" void* FUN_140e8e800(void* a);

extern "C" int FUN_140e861d0(void** a, void** b)
{
    void* result = FUN_140e8e800(*a);
    if (result)
        *(void**)result = *b;
    return 1;
}
}   // namespace f4m_140e861d0

// @f4 0x140e86210
namespace f4m_140e86210 {
uint64_t FUN_140e8e800(uint64_t);

uint32_t FUN_140e86210(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint64_t callResult1 = FUN_140e8e800(value1);
    if (!(callResult1 == 0)) {
        const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg2);
        *reinterpret_cast<uint64_t*>(callResult1) = value3;
        return 1;
    }
    return 1;
}
}   // namespace f4m_140e86210

// @f4 0x140e86250
namespace f4m_140e86250 {
struct A { void* p0; };
struct B { uint8_t unknown0[0x18]; uint32_t f18; void* f20; };
void FUN_140e6ee50(void* a, void* b, B* c, uint32_t d);
// Dispatches the pair through the resolver.
int FUN_140e86250(A* a, B* b)
{
    FUN_140e6ee50(b->f20, a->p0, b, b->f18);
    return 1;
}
}   // namespace f4m_140e86250

// @f4 0x140e86280
namespace f4m_140e86280 {
struct Object_140e86280;
struct Object2_140e86280;
struct Object3_140e86280;

struct Object_140e86280
{
    uint8_t pad0[0x20];
    Object2_140e86280* m20; // +0x20
};

struct Object2_140e86280
{
    uint8_t pad0[0x40];
    Object3_140e86280* m40; // +0x40
    uint8_t pad48[0x8];
    int m50; // +0x50
};

struct Object3_140e86280
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_1416afe80(void*);
void FUN_141b111f0(void*);

int FUN_140e86280(void* apArg1, Object_140e86280* apArg2)
{
    void* value8 = apArg2->m20;
    void* value9 = apArg2->m20->m40;
    if (apArg2->m20->m40 != 0)
    {
        Object2_140e86280* value6 = apArg2->m20;
        void* value7 = apArg2->m20->m40;
        if (apArg2->m20->m50 != 0)
        {
            void* value = apArg2->m20;
            void* value2 = &apArg2->m20->m40->m8;
            int value3 = apArg2->m20->m50;
            void* cur = value2;
            unsigned __int64 cur2 = (unsigned int)value3;
            do
            {
                FUN_1416afe80(cur);
                cur = (uint8_t*)cur + 0x30;
                cur2 = cur2 - 1;
            } while ((cur2) != 0);
            value6 = (Object2_140e86280*)value;
            value7 = cur;
        }
        FUN_141b111f0(&value6->m40);
        value6->m50 = 0;
        value8 = value6;
        value9 = value7;
    }
    return 1;
}
}   // namespace f4m_140e86280

// @f4 0x140e862f0
namespace f4m_140e862f0 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x20];
    Object2* m20; // +0x20
};

struct Object2
{
    uint8_t pad0[0x40];
    Object3* m40; // +0x40
    uint8_t pad48[0x8];
    int m50; // +0x50
};

struct Object3
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_1416afe80(void*);
void FUN_141b111f0(void*);

// src: PC_PDB_2019 names this the helper_func_cdecl of a lambda in AIProcess_MiddleHigh.cpp (parameter
// arEquippedWeapon), which has no name a source can spell, so the placeholder stays
int FUN_140e862f0(Object* apArg1)
{
    void* value8 = apArg1->m20;
    void* value9 = apArg1->m20->m40;
    if (apArg1->m20->m40 != 0)
    {
        Object2* value6 = apArg1->m20;
        void* value7 = apArg1->m20->m40;
        if (apArg1->m20->m50 != 0)
        {
            void* value = apArg1->m20;
            void* value2 = &apArg1->m20->m40->m8;
            int value3 = apArg1->m20->m50;
            void* cur = value2;
            unsigned __int64 cur2 = (unsigned int)value3;
            do
            {
                FUN_1416afe80(cur);
                cur = (uint8_t*)cur + 0x30;
                cur2 = cur2 - 1;
            } while ((cur2) != 0);
            value6 = (Object2*)value;
            value7 = cur;
        }
        FUN_141b111f0(&value6->m40);
        value6->m50 = 0;
        value8 = value6;
        value9 = value7;
    }
    return 1;
}
}   // namespace f4m_140e862f0

// @f4 0x140e86510
namespace f4m_140e86510 {
uint64_t FUN_140e3b430(uint64_t, uint64_t, uint64_t, uint64_t);

uint32_t FUN_140e86510(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1 + 0x300);
    if (value2 == 0) {
        return 1;
    }
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(value4);
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(value3);
    FUN_140e3b430(value2, value1, value5, value6);
    return 1;
}
}   // namespace f4m_140e86510

// @f4 0x140e86550
namespace f4m_140e86550 {
extern void* DAT_1459d6fd0;
extern void* DAT_1458ceb28;
extern void* DAT_142c4a2a8[];
extern void* DAT_142c4a270[];

struct GameState_140e86550 {
    uint8_t unk00[0x358];
    void* field358;
};

union FloatBits_140e86550 {
    float f;
    uint32_t u;
};

struct ActionData_140e86550 {
    void* vtable;
    uint8_t unk08[0x20];
    void* string28;
    void* string30;
    uint32_t unk38;
    uint32_t unk3c;
    __m128i unk40;
    uint32_t unk50;
    uint32_t unk54;
    uint32_t unk58;
};

extern "C" void FUN_14124bad0(void* obj);
extern "C" GameState_140e86550* FUN_14006b2a0();
extern "C" void FUN_14016a990(void* action, uint32_t type, void* arg, void* field, uint64_t zero, uint32_t floatBits);
extern "C" void FUN_141b41ca0(void* str);
extern "C" void FUN_140f1e880(void* action);
extern "C" void FUN_14016a880(void* action);
extern "C" void FUN_141b41e60(void* str);

// src: PC_PDB_2019 0x140e86550
void FUN_140e86550(void* arg)
{
    if (arg == DAT_1459d6fd0)
        FUN_14124bad0(DAT_1458ceb28);

    GameState_140e86550* state = FUN_14006b2a0();

    ActionData_140e86550 action;
    FloatBits_140e86550 zeroBits;
    zeroBits.f = 0.0f;

    FUN_14016a990(&action, 2, arg, state->field358, 0, zeroBits.u);

    FUN_141b41ca0(&action.string28);
    FUN_141b41ca0(&action.string30);

    void* tesVtable = DAT_142c4a2a8;
    action.unk40 = _mm_castps_si128(_mm_setzero_ps());
    action.vtable = tesVtable;
    action.unk38 = 0;
    action.unk50 = 0;
    action.unk58 = 0;

    FUN_140f1e880(&action);

    action.vtable = DAT_142c4a270;

    FUN_141b41e60(&action.string30);
    FUN_141b41e60(&action.string28);

    FUN_14016a880(&action);
}
}   // namespace f4m_140e86550

// @f4 0x140e86740
namespace f4m_140e86740 {
extern "C" void* FUN_140d73a00();
extern "C" void FUN_141d9a640(void* self);
extern "C" uint32_t FUN_1416a60d0(void* self);
extern "C" void* FUN_141721160(void* self, uint32_t index);
extern "C" __m128 DAT_142d42640;
extern "C" float DAT_1437950ac;

struct Cls_140e86740 {
    uint8_t unk00[0x2a0];
    uint8_t unk2a0[0x18];
    void* unk2b8;
    uint8_t unk2c0[0x40];
    uint32_t unk300;
    uint32_t unk304;
    uint8_t unk308[0x20];
    float unk328;
    uint32_t unk32c;
};

extern "C" void FUN_140e86740()
{
    void* obj = FUN_140d73a00();
    if (obj == nullptr) {
        return;
    }
    Cls_140e86740* self = static_cast<Cls_140e86740*>(obj);
    self->unk304 = 2;
    FUN_141d9a640(self);
    void** vtbl = *reinterpret_cast<void***>(self);
    self->unk300 &= 0xfffffeffU;
    __m128 tmp;
    self->unk32c = 0;
    reinterpret_cast<void(*)(void*, __m128*, uint8_t)>(vtbl[0x33])(self, &tmp, 1);
    void* rbx = self->unk2b8;
    __m128 v = _mm_and_ps(DAT_142d42640, tmp);
    __m128 s1 = _mm_shuffle_ps(v, v, 0x4e);
    __m128 o1 = _mm_or_ps(s1, v);
    __m128 s2 = _mm_shuffle_ps(o1, o1, 0xb1);
    __m128 o2 = _mm_or_ps(s2, o1);
    float scale = _mm_cvtss_f32(o2) * DAT_1437950ac;
    self->unk328 = scale;
    uint32_t idx = FUN_1416a60d0(&self->unk2a0);
    void* res = FUN_141721160(rbx, idx);
    void** vtbl2 = *reinterpret_cast<void***>(res);
    reinterpret_cast<void(*)(void*, void*)>(vtbl2[9])(res, self);
}
}   // namespace f4m_140e86740

// @f4 0x140e86f60
namespace f4m_140e86f60 {
struct Local10;
class Arg1;

struct Local10
{
	unsigned int u0;
	char pad04[0x4];
};

class Arg1
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41();
	virtual void V42();
	virtual void V43();
	virtual void V44();
	virtual void V45();
	virtual void V46();
	virtual void V47();
	virtual void V48(unsigned int);
};

void FUN_141d80640(Arg1*, void*);
void FUN_141d7ebe0(Arg1*, unsigned int);

unsigned int FUN_140e86f60(void*, Arg1* apArg1)
{
	Local10 kLocal10;
	FUN_141d80640(apArg1, &kLocal10);
	unsigned int v0 = (kLocal10.u0 & 0xffffff88) | 8;
	kLocal10.u0 = v0;
	apArg1->V48(v0);
	FUN_141d7ebe0(apArg1, 2);
	return 0;
}
}   // namespace f4m_140e86f60

// @f4 0x140e86fb0
namespace f4m_140e86fb0 {
extern "C" void FUN_141d80640(void* self, uint32_t* out);
extern "C" void FUN_141d7ebe0(void* self, uint32_t value);

extern "C" int32_t FUN_140e86fb0(void* self)
{
    uint32_t flags;
    FUN_141d80640(self, &flags);
    flags = (flags & 0xFFFFFF88U) | 8U;
    void** vtable = *reinterpret_cast<void***>(self);
    typedef void (*VFunc)(void*, uint32_t);
    VFunc func = reinterpret_cast<VFunc>(reinterpret_cast<uint8_t*>(vtable[0x180 / 8]));
    func(self, flags);
    FUN_141d7ebe0(self, 2);
    return 0;
}
}   // namespace f4m_140e86fb0
