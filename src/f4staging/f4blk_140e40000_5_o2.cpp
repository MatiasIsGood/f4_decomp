// src/f4staging/f4blk_140e40000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "Actor.h"

// @f4 0x140e450f0
namespace f4m_140e450f0 {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// The part's value at +0x224.  src: reasoned name
struct Part {
    char unknown000[0x224];
    float value;
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    float FUN_140e450f0() const;
};

// The part's value, or the default when there is no part.
float Owner::FUN_140e450f0() const
{
    return part ? part->value : 1.0f;
}
}   // namespace f4m_140e450f0

// @f4 0x140e45120
namespace f4m_140e45120 {
struct FUN_140e45120_Struct {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t* unk10;
};

extern "C" void FUN_140e45120(FUN_140e45120_Struct* self, void* obj)
{
    uint8_t* p = self->unk10;
    if (p == nullptr) {
        return;
    }
    uint32_t v = *reinterpret_cast<uint32_t*>(p + 0x220);
    v = v - 1;
    if ((v & 0xFFFFFFFD) != 0) {
        return;
    }
    *reinterpret_cast<uint32_t*>(p + 0x224) = 0x3F800000;
    uint8_t* q = self->unk10;
    *reinterpret_cast<uint32_t*>(q + 0x220) = 0;
    void** vtable = *reinterpret_cast<void***>(obj);
    typedef void (*Func)(void*);
    Func f = reinterpret_cast<Func>(vtable[0x7D8 / 8]);
    f(obj);
}
}   // namespace f4m_140e45120

// @f4 0x140e45170
namespace f4m_140e45170 {
struct State
{
    uint8_t unknown000[0x220];
    uint32_t unknown220;
    uint32_t unknown224;
};

struct Target
{
    uint8_t unknown000[0x10];
    State* state;
};

struct Source
{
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
    virtual void unknown148();
    virtual void unknown150();
    virtual void unknown158();
    virtual void unknown160();
    virtual void unknown168();
    virtual void unknown170();
    virtual void unknown178();
    virtual void unknown180();
    virtual void unknown188();
    virtual void unknown190();
    virtual void unknown198();
    virtual void unknown1a0();
    virtual void unknown1a8();
    virtual void unknown1b0();
    virtual void unknown1b8();
    virtual void unknown1c0();
    virtual void unknown1c8();
    virtual void unknown1d0();
    virtual void unknown1d8();
    virtual void unknown1e0();
    virtual void unknown1e8();
    virtual void unknown1f0();
    virtual void unknown1f8();
    virtual void unknown200();
    virtual void unknown208();
    virtual void unknown210();
    virtual void unknown218();
    virtual void unknown220();
    virtual void unknown228();
    virtual void unknown230();
    virtual void unknown238();
    virtual void unknown240();
    virtual void unknown248();
    virtual void unknown250();
    virtual void unknown258();
    virtual void unknown260();
    virtual void unknown268();
    virtual void unknown270();
    virtual void unknown278();
    virtual void unknown280();
    virtual void unknown288();
    virtual void unknown290();
    virtual void unknown298();
    virtual void unknown2a0();
    virtual void unknown2a8();
    virtual void unknown2b0();
    virtual void unknown2b8();
    virtual void unknown2c0();
    virtual void unknown2c8();
    virtual void unknown2d0();
    virtual void unknown2d8();
    virtual void unknown2e0();
    virtual void unknown2e8();
    virtual void unknown2f0();
    virtual void unknown2f8();
    virtual void unknown300();
    virtual void unknown308();
    virtual void unknown310();
    virtual void unknown318();
    virtual void unknown320();
    virtual void unknown328();
    virtual void unknown330();
    virtual void unknown338();
    virtual void unknown340();
    virtual void unknown348();
    virtual void unknown350();
    virtual void unknown358();
    virtual void unknown360();
    virtual void unknown368();
    virtual void unknown370();
    virtual void unknown378();
    virtual void unknown380();
    virtual void unknown388();
    virtual void unknown390();
    virtual void unknown398();
    virtual void unknown3a0();
    virtual void unknown3a8();
    virtual void unknown3b0();
    virtual void unknown3b8();
    virtual void unknown3c0();
    virtual void unknown3c8();
    virtual void unknown3d0();
    virtual void unknown3d8();
    virtual void unknown3e0();
    virtual void unknown3e8();
    virtual void unknown3f0();
    virtual void unknown3f8();
    virtual void unknown400();
    virtual void unknown408();
    virtual void unknown410();
    virtual void unknown418();
    virtual void unknown420();
    virtual void unknown428();
    virtual void unknown430();
    virtual void unknown438();
    virtual void unknown440();
    virtual void unknown448();
    virtual void unknown450();
    virtual void unknown458();
    virtual void unknown460();
    virtual void unknown468();
    virtual void unknown470();
    virtual void unknown478();
    virtual void unknown480();
    virtual void unknown488();
    virtual void unknown490();
    virtual void unknown498();
    virtual void unknown4a0();
    virtual void unknown4a8();
    virtual void unknown4b0();
    virtual void unknown4b8();
    virtual void unknown4c0();
    virtual void unknown4c8();
    virtual void unknown4d0();
    virtual void unknown4d8();
    virtual void unknown4e0();
    virtual void unknown4e8();
    virtual void unknown4f0();
    virtual void unknown4f8();
    virtual void unknown500();
    virtual void unknown508();
    virtual void unknown510();
    virtual void unknown518();
    virtual void unknown520();
    virtual void unknown528();
    virtual void unknown530();
    virtual void unknown538();
    virtual void unknown540();
    virtual void unknown548();
    virtual void unknown550();
    virtual void unknown558();
    virtual void unknown560();
    virtual void unknown568();
    virtual void unknown570();
    virtual void unknown578();
    virtual void unknown580();
    virtual void unknown588();
    virtual void unknown590();
    virtual void unknown598();
    virtual void unknown5a0();
    virtual void unknown5a8();
    virtual void unknown5b0();
    virtual void unknown5b8();
    virtual void unknown5c0();
    virtual void unknown5c8();
    virtual void unknown5d0();
    virtual void unknown5d8();
    virtual void unknown5e0();
    virtual void unknown5e8();
    virtual void unknown5f0();
    virtual void unknown5f8();
    virtual void unknown600();
    virtual void unknown608();
    virtual void unknown610();
    virtual void unknown618();
    virtual void unknown620();
    virtual void unknown628();
    virtual void unknown630();
    virtual void unknown638();
    virtual void unknown640();
    virtual void unknown648();
    virtual void unknown650();
    virtual void unknown658();
    virtual void unknown660();
    virtual void unknown668();
    virtual void unknown670();
    virtual void unknown678();
    virtual void unknown680();
    virtual void unknown688();
    virtual void unknown690();
    virtual void unknown698();
    virtual void unknown6a0();
    virtual void unknown6a8();
    virtual void unknown6b0();
    virtual void unknown6b8();
    virtual void unknown6c0();
    virtual void unknown6c8();
    virtual void unknown6d0();
    virtual void unknown6d8();
    virtual void unknown6e0();
    virtual void unknown6e8();
    virtual void unknown6f0();
    virtual void unknown6f8();
    virtual void unknown700();
    virtual void unknown708();
    virtual void unknown710();
    virtual void unknown718();
    virtual void unknown720();
    virtual void unknown728();
    virtual void unknown730();
    virtual void unknown738();
    virtual void unknown740();
    virtual void unknown748();
    virtual void unknown750();
    virtual void unknown758();
    virtual void unknown760();
    virtual void unknown768();
    virtual void unknown770();
    virtual void unknown778();
    virtual void unknown780();
    virtual void unknown788();
    virtual void unknown790();
    virtual void unknown798();
    virtual void unknown7a0();
    virtual void unknown7a8();
    virtual void unknown7b0();
    virtual void unknown7b8();
    virtual void unknown7c0();
    virtual void unknown7c8();
    virtual void unknown7d0();
    virtual void unknown7d8();
};

void FUN_140e45170(Target* object, Source* source)
{
    if (object->state != NULL)
    {
        object->state->unknown224 = 0x3f800000;
        object->state->unknown220 = 0;
        source->unknown7d8();
    }
}
}   // namespace f4m_140e45170

// @f4 0x140e451b0
namespace f4m_140e451b0 {
// src: REASONED reads the pointed-to float field or returns zero when the pointer is null.
float ReadOptionalFloatAt10Offset230(const float* const* pointers) {
    const float* values = pointers[2];
    if (values) {
        return values[140];
    }
    return 0.0f;
}
}   // namespace f4m_140e451b0

// @f4 0x140e451d0
namespace f4m_140e451d0 {
// FUN_140e451d0: sets the float at +0x230 of the object held at +0x10, if there is one.
// src: reasoned (name unknown)
struct Inner_140e451d0 {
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
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    float    value;  // 230
};

struct Object_140e451d0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Inner_140e451d0* inner;  // 10

    void FUN_140e451d0(float a_value);
};

void Object_140e451d0::FUN_140e451d0(float a_value)
{
    if (inner) {
        inner->value = a_value;
    }
}
}   // namespace f4m_140e451d0

// @f4 0x140e451f0
namespace f4m_140e451f0 {
void FUN_140e62e30(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);
uint64_t FUN_140e703c0(uint64_t, uint64_t);

void FUN_140e451f0(int64_t arg1,uint64_t arg2,uint64_t arg3)
{
  uint64_t value1;
  
  if (*(int64_t *)(arg1 + 0x10) != 0) {
    value1 = FUN_140e703c0((uint64_t)(arg1), (uint64_t)(arg2));
    FUN_140e62e30((uint64_t)(*(uint64_t *)(arg1 + 0x10)), (uint64_t)(*(uint64_t *)(arg1 + 8)), (uint64_t)(arg2), (uint64_t)(0), (uint64_t)(arg3), (uint64_t)(value1));
  }
  return;
}
}   // namespace f4m_140e451f0

// @f4 0x140e45250
namespace f4m_140e45250 {
class Actor;
class TESObjectREFR;
class BSFaceGenAnimationData;
class HighProcessData;
class MiddleHighProcessData;

void FUN_140e62ec0(HighProcessData* apHigh, MiddleHighProcessData* apMiddleHigh, Actor* apActor, uint32_t auiFlag, TESObjectREFR* apRef, BSFaceGenAnimationData* apFaceData);

class AIProcess
{
public:
    BSFaceGenAnimationData* GetFaceAnimationData(Actor& akActor);
    void SetActionHeadTrackTarget(Actor* apForActor, TESObjectREFR* apRef);

    void* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
    HighProcessData* pHigh;
};

// src: PC_PDB_2019 0x140e45250
void AIProcess::SetActionHeadTrackTarget(Actor* apForActor, TESObjectREFR* apRef)
{
    if (pHigh)
    {
        BSFaceGenAnimationData* pFaceData = GetFaceAnimationData(*apForActor);
        FUN_140e62ec0(pHigh, pMiddleHigh, apForActor, 1, apRef, pFaceData);
    }
}
}   // namespace f4m_140e45250

// @f4 0x140e452b0
namespace f4m_140e452b0 {
uint64_t FUN_140e457c0();
uint64_t FUN_140e703c0(uint64_t, uint64_t);
uint64_t FUN_140e62e30(uint64_t, uint64_t, uint64_t, uint32_t, uint64_t, uint64_t);

void FUN_140e452b0(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    if (value1 == 0) {
        return;
    }
    if (arg2 == arg3) {
        return;
    }
    FUN_140e457c0();
    const uint64_t callResult2 = FUN_140e703c0(arg1, arg2);
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    FUN_140e62e30(value5, value4, arg2, 4, arg3, callResult2);
    return;
}
}   // namespace f4m_140e452b0

// @f4 0x140e45320
namespace f4m_140e45320 {
struct Target_140e45320;

struct Owner_140e45320
{
    void FUN_140e45320(void* a, void* b);

    char pad00[8];
    void* first;                // 0x08
    Target_140e45320* target;   // 0x10
};

void* FUN_140e703c0(Owner_140e45320* owner, void* a);
void FUN_140e62e30(Target_140e45320* target, void* first, void* a, uint32_t mode, void* b, void* extra);

void Owner_140e45320::FUN_140e45320(void* a, void* b)
{
    if (target)
    {
        void* extra = FUN_140e703c0(this, a);
        FUN_140e62e30(target, first, a, 2, b, extra);
    }
}
}   // namespace f4m_140e45320

// @f4 0x140e45380
namespace f4m_140e45380 {
struct AIProcess;

struct AIProcess
{
    void SetDialogHeadTrackTarget(void*, void*);

    uint8_t unknown000[0x8];
    uint64_t unknown008;
    int64_t unknown010;
};

void FUN_140e62e30(uint64_t, uint64_t, void*, int, void*, void*);
void* FUN_140e703c0(AIProcess*, void*);  // AIProcess::GetFaceAnimationData (src: PDB 1.10.155)

// src: PDB 1.10.155 (function name, parameter names, class names)
void AIProcess::SetDialogHeadTrackTarget(void* forActor, void* ref)
{
    void* object;

    if (this->unknown010 != 0)
    {
        object = FUN_140e703c0(this, forActor);
        FUN_140e62e30((uint64_t)this->unknown010, this->unknown008, forActor, 3, ref, object);
    }
}
}   // namespace f4m_140e45380

// @f4 0x140e453e0
namespace f4m_140e453e0 {
struct AIProcess;

struct AIProcess
{
    void SetProcedureHeadTrackTarget(void*, void*);

    uint8_t unknown000[0x8];
    uint64_t unknown008;
    int64_t unknown010;
};

void FUN_140e62e30(uint64_t, uint64_t, void*, int, void*, void*);
void* FUN_140e703c0(AIProcess*, void*);  // AIProcess::GetFaceAnimationData (src: PDB 1.10.155)

// src: PDB 1.10.155 (function name, parameter names, class names)
void AIProcess::SetProcedureHeadTrackTarget(void* forActor, void* ref)
{
    void* object;

    if (this->unknown010 != 0)
    {
        object = FUN_140e703c0(this, forActor);
        FUN_140e62e30((uint64_t)this->unknown010, this->unknown008, forActor, 5, ref, object);
    }
}
}   // namespace f4m_140e453e0

// @f4 0x140e45440
namespace f4m_140e45440 {
extern "C" void* FUN_140e703c0(void* self);
extern "C" void FUN_140e62b60(void* a, void* b, void* c, void* d);
extern "C" uint32_t DAT_1438cce04;

struct Cls_140e45440 {
    uint8_t unk00[8];
    void* unk08;
    void* unk10;
};

extern "C" void FUN_140e45440(Cls_140e45440* self, void* arg)
{
    if (self->unk10 != nullptr) {
        void* rax = FUN_140e703c0(self);
        uint32_t r8d = DAT_1438cce04;
        uint8_t* rcx = static_cast<uint8_t*>(self->unk10);
        void* rdx = self->unk08;
        *reinterpret_cast<uint32_t*>(rcx + 0x234) = r8d;
        rcx[0x24c] = 0;
        FUN_140e62b60(rcx, rdx, arg, rax);
    }
}
}   // namespace f4m_140e45440

// @f4 0x140e454a0
namespace f4m_140e454a0 {
struct AIProcess;

struct AIProcess
{
    void ClearActionHeadTrackTarget(void*, bool);

    uint8_t unknown000[0x8];
    uint64_t unknown008;
    int64_t unknown010;
};

void FUN_140e62f90(uint64_t, uint64_t, void*, int, bool, void*);
void* FUN_140e703c0(AIProcess*, void*);  // AIProcess::GetFaceAnimationData (src: PDB 1.10.155)

// src: PDB 1.10.155 (function name, parameter names, class names)
void AIProcess::ClearActionHeadTrackTarget(void* forActor, bool holdDefault)
{
    void* object;

    if (this->unknown010 != 0)
    {
        object = FUN_140e703c0(this, forActor);
        FUN_140e62f90((uint64_t)this->unknown010, this->unknown008, forActor, 1, holdDefault, object);
    }
}
}   // namespace f4m_140e454a0

// @f4 0x140e45500
namespace f4m_140e45500 {
uint64_t FUN_140e703c0();
uint64_t FUN_140e62b60(uint64_t, uint64_t, uint64_t, uint64_t);

extern uint32_t DAT_1438cce04;

void FUN_140e45500(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    if (value1 == 0) {
        return;
    }
    const uint64_t callResult1 = FUN_140e703c0();
    const uint32_t value3 = DAT_1438cce04;
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    *reinterpret_cast<uint32_t*>(value4 + 0x244) = value3;
    *reinterpret_cast<uint8_t*>(value4 + 0x250) = 0;
    FUN_140e62b60(value4, value5, arg2, callResult1);
    const uint64_t value9 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    *reinterpret_cast<uint32_t*>(value9 + 0x254) = 0;
    if (arg2 == 0) {
        return;
    }
    *reinterpret_cast<uint32_t*>(arg2 + 0x2d4) = 0;
    return;
}
}   // namespace f4m_140e45500

// @f4 0x140e45570
namespace f4m_140e45570 {
uint64_t FUN_140e703c0();
uint64_t FUN_140e62b60(uint64_t, uint64_t, uint64_t, uint64_t);

extern uint32_t DAT_1438cce04;

void FUN_140e45570(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    if (value1 == 0) {
        return;
    }
    const uint64_t callResult1 = FUN_140e703c0();
    const uint32_t value3 = DAT_1438cce04;
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    *reinterpret_cast<uint32_t*>(value4 + 0x23c) = value3;
    *reinterpret_cast<uint8_t*>(value4 + 0x24e) = 0;
    FUN_140e62b60(value4, value5, arg2, callResult1);
    return;
}
}   // namespace f4m_140e45570

// @f4 0x140e455d0
namespace f4m_140e455d0 {
 // src: PDB 1.10.155

struct HighProcessData { // src: PDB 1.10.155
    char pad[0x254];
    float fHeadTrackTargetTimer; // src: PDB 1.10.155
};

struct MiddleHighProcessData {}; // src: PDB 1.10.155

struct AIProcess { // src: PDB 1.10.155
    char pad[8];
    MiddleHighProcessData *pMiddleHigh; // src: PDB 1.10.155
    HighProcessData *pHigh; // src: PDB 1.10.155
};

struct BSFaceGenAnimationData {}; // src: PDB 1.10.155

// Declarations
extern BSFaceGenAnimationData *FUN_140e703c0(AIProcess *thisptr, Actor *apForActor); // src: PDB 1.10.155
extern void FUN_140e62f90(HighProcessData *pHigh, MiddleHighProcessData *pMiddleHigh, Actor *apForActor, unsigned int type, bool abHoldDefault, BSFaceGenAnimationData *apFaceAnimData); // src: PDB 1.10.155
extern float DAT_14371b1f8;

void FUN_140e455d0(AIProcess *thisptr, Actor *apForActor, bool abHoldDefault) // AIProcess::ClearDialogHeadTrackTarget // src: PDB 1.10.155
{
    if (thisptr->pHigh != nullptr) {
        BSFaceGenAnimationData *apFaceAnimData = FUN_140e703c0(thisptr, apForActor);
        FUN_140e62f90(thisptr->pHigh, thisptr->pMiddleHigh, apForActor, 3, abHoldDefault, apFaceAnimData);
        if (abHoldDefault) {
            HighProcessData *pHigh = thisptr->pHigh;
            if (pHigh != nullptr) {
                pHigh->fHeadTrackTargetTimer = DAT_14371b1f8;
            }
        }
    }
}
}   // namespace f4m_140e455d0

// @f4 0x140e45650
namespace f4m_140e45650 {
extern "C" void* FUN_140e703c0(void* self);
extern "C" void FUN_140e62f90(void* a, void* b, void* c, uint32_t d, uint8_t e, void* f);
extern "C" uint32_t DAT_1438cce04;
extern "C" float DAT_14371b1f8;

struct Cls_140e45650 {
    uint8_t unk00[8];
    void* unk08;
    void* unk10;
};

extern "C" void FUN_140e45650(Cls_140e45650* self, void* arg2, uint8_t arg3)
{
    if (self->unk10 != nullptr) {
        void* rax = FUN_140e703c0(self);
        FUN_140e62f90(self->unk10, self->unk08, arg2, 5, arg3, rax);
        if (arg3 != 0) {
            void* p = self->unk10;
            uint32_t* rcx;
            if (p != nullptr) {
                rcx = reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(p) + 0x234);
            } else {
                rcx = &DAT_1438cce04;
            }
            if (*rcx != 0 && p != nullptr) {
                *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(p) + 0x254) = DAT_14371b1f8;
            }
        }
    }
}
}   // namespace f4m_140e45650

// @f4 0x140e456f0
namespace f4m_140e456f0 {
extern uint32_t DAT_142d1076c;

struct Target_140e456f0
{
	char pad[0x26c];
	uint32_t id;    // 0x26c
};

struct Owner_140e456f0
{
	char pad[0x10];
	Target_140e456f0* target;   // 0x10
	void FUN_140e456f0(void* arg);
};

void FUN_1409c01e0(uint32_t* id, uint32_t value);
void* FUN_140e703c0(Owner_140e456f0* self, void* arg);
void FUN_140e62960(Target_140e456f0* target, void* arg, void* b, void* c);

void Owner_140e456f0::FUN_140e456f0(void* arg)
{
	if (target) {
		uint32_t* id = &target->id;
		if (*id != DAT_142d1076c)
			FUN_1409c01e0(id, 0);
		void* result = FUN_140e703c0(this, arg);
		FUN_140e62960(target, arg, 0, result);
	}
}
}   // namespace f4m_140e456f0

// @f4 0x140e45750
namespace f4m_140e45750 {
// FUN_140e45750: sets the float at +0x268 of the object held at +0x10, if there is one.
// src: reasoned (name unknown)
struct Inner_140e45750 {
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
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    float    value;  // 268
};

struct Object_140e45750 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Inner_140e45750* inner;  // 10

    void FUN_140e45750(float a_value);
};

void Object_140e45750::FUN_140e45750(float a_value)
{
    if (inner) {
        inner->value = a_value;
    }
}
}   // namespace f4m_140e45750

// @f4 0x140e45770
namespace f4m_140e45770 {
extern float DAT_145b5b6d0;

void FUN_140e45770(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    if (!(value1 == 0)) {
        const float value2 = *reinterpret_cast<const float*>(value1 + 0x48c);
        const float value3 = DAT_145b5b6d0;
        *reinterpret_cast<float*>(value1 + 0x48c) = (value2 - value3);
    }
}
}   // namespace f4m_140e45770

// @f4 0x140e457a0
namespace f4m_140e457a0 {
struct HighProcessData
{
    char pad0[0x48c];
    float fDetectionModifierTimer; // 0x48c  // src: PDB 1.10.155
};

struct AIProcess
{
    void* pMiddleLow;       // 0x0   // src: PDB 1.10.155
    void* pMiddleHigh;      // 0x8   // src: PDB 1.10.155
    HighProcessData* pHigh; // 0x10  // src: PDB 1.10.155

    float GetDetectionModifierTimer(); // src: PDB 1.10.155
};

float AIProcess::GetDetectionModifierTimer() // src: PDB 1.10.155
{
    HighProcessData* pHigh = this->pHigh;
    if (pHigh != nullptr)
        return pHigh->fDetectionModifierTimer;
    return 0.0f;
}
}   // namespace f4m_140e457a0

// @f4 0x140e45b70
namespace f4m_140e45b70 {
class Actor;
class BSFaceGenAnimationData;
class HandleManager;
class TESObjectREFR;
struct MiddleLowProcessData;

class BSHandleRefObject {
public:
    void* vtable;
    uint32_t refCount;
};

template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle {
public:
    uint32_t value;
};

template <class T, class Handle>
class BSPointerHandle {
public:
    BSPointerHandle(const BSPointerHandle& rhs) : handle(rhs.handle) {}
    Handle handle;
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> ObjectRefHandle;

extern "C" ObjectRefHandle DAT_1438cce04;

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static ObjectRefHandle CreateHandle(T* object);
};

class TESObjectREFR {
public:
    ObjectRefHandle GetHandle()
    {
        if (this && !(handleRefObject.refCount & 0x3ff))
            return DAT_1438cce04;
        return BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::CreateHandle(this);
    }

    unsigned char baseData[0x20];
    BSHandleRefObject handleRefObject;
};

struct MiddleHighProcessData {
    unsigned char processData[0x234];
    ObjectRefHandle headTrackTargets[6];
    bool headTrackTargetSet[6];
};

extern "C" void FUN_140e62b60(MiddleHighProcessData* middleHigh, MiddleLowProcessData* middleLow, Actor* actor,
                             BSFaceGenAnimationData* faceAnimationData);

class AIProcess {
public:
    void RemoveHeadTrackTarget(Actor* actor, TESObjectREFR* target);
    BSFaceGenAnimationData* GetFaceAnimationData(Actor& actor);

private:
    void* processData;
    MiddleLowProcessData* middleLow;
    MiddleHighProcessData* middleHigh;
};

// src: symbol map
void AIProcess::RemoveHeadTrackTarget(Actor* actor, TESObjectREFR* target)
{
    if (middleHigh) {
        const uint32_t targetHandle = target->GetHandle().handle.value;
        for (int i = 0; i < 6; ++i) {
            if (middleHigh->headTrackTargets[i].handle.value == targetHandle) {
                middleHigh->headTrackTargets[i] = DAT_1438cce04;
                middleHigh->headTrackTargetSet[i] = false;
            }
        }
        FUN_140e62b60(middleHigh, middleLow, actor, GetFaceAnimationData(*actor));
    }
}
}   // namespace f4m_140e45b70

// @f4 0x140e45cc0
namespace f4m_140e45cc0 {
// State block: per-slot flags (slot 0 unused) and a signed level.
struct SlotState
{
    char pad00[0x24c];
    bool slotFlags[8];
    float level;
};

struct SlotOwner
{
    char pad00[0x10];
    SlotState* state;
};

// True when no slot from 1 to 5 is flagged and the level is negative.
bool FUN_140e45cc0(SlotOwner* owner)
{
    SlotState* state = owner->state;
    if (state == NULL)
        return false;
    bool flagged = false;
    for (uint32_t slot = 5; slot != 0 && !flagged; --slot)
        flagged = state->slotFlags[slot];
    if (!flagged && state->level < 0.0f)
        return true;
    return false;
}
}   // namespace f4m_140e45cc0

// @f4 0x140e45d00
namespace f4m_140e45d00 {
template <class T>
inline const T& FieldAt(const void* object, size_t offset)
{
    return *reinterpret_cast<const T*>(static_cast<const char*>(object) + offset);
}

struct MiddleLowProcessData;
struct MiddleHighProcessData;

struct HighProcessData
{
    typedef bool TargetFlags[6];
    const TargetFlags& HeadTrackTargetsActive() const { return FieldAt<TargetFlags>(this, 0x24c); }
    bool HasHeadTrackTarget(int type) const { return HeadTrackTargetsActive()[type]; }
};

class AIProcess
{
public:
    enum HEAD_TRACK_TYPE { kDefault, kAction, kCombat, kDialog, kScript, kProcedure };
    bool CanSetActionHeadTrackTarget() const;
private:
    MiddleLowProcessData* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
    HighProcessData* pHigh;
};

// src: PC_PDB_2019 0x140e45d00
bool AIProcess::CanSetActionHeadTrackTarget() const
{
    bool canSet = false;
    if (pHigh) {
        bool active = false;
        for (int type = kProcedure; type >= kAction && !active; --type)
            active = pHigh->HasHeadTrackTarget(type);
        canSet = !active;
    }
    return canSet;
}
}   // namespace f4m_140e45d00

// @f4 0x140e45d40
namespace f4m_140e45d40 {
struct TargetStruct
{
    uint8_t unk00[0x10];
    void* ptr;
};

struct DataStruct
{
    uint8_t unk00[0x24f];
    uint8_t flag;
};

extern "C" bool FUN_140e45d40(TargetStruct* self)
{
    DataStruct* data = (DataStruct*)self->ptr;
    if (data != nullptr)
    {
        if (data->flag == 0)
        {
            return true;
        }
    }

    return false;
}
}   // namespace f4m_140e45d40

// @f4 0x140e45d60
namespace f4m_140e45d60 {
extern unsigned int DAT_1438cce04;

class TESObjectREFR;

template <unsigned int FreeListBits, unsigned int AgeShift>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : handle(DAT_1438cce04) {}
    bool operator==(const BSUntypedPointerHandle& other) const { return handle == other.handle; }

private:
    unsigned int handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5>>
class BSPointerHandle {
public:
    bool operator==(const BSPointerHandle& other) const { return handle == other.handle; }

private:
    Handle handle;
};

typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;
class MiddleLowProcessData;
class MiddleHighProcessData;

class HighProcessData {
public:
    struct HeadTrackingData {
        ObjectRefHandle headTrackingTargets[6];
        bool headTrackingTargetFlags[6];
    };

    const HeadTrackingData& GetHeadTrackingData() const
    {
        return *reinterpret_cast<const HeadTrackingData*>(reinterpret_cast<const char*>(this) + 0x234);
    }
};

class AIProcess {
public:
    ObjectRefHandle GetCurrentHeadTrackTarget() const;

private:
    MiddleLowProcessData* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
    HighProcessData* pHigh;
};

// src: PC_PDB_2019 0x140e45d60
ObjectRefHandle AIProcess::GetCurrentHeadTrackTarget() const
{
    const HighProcessData* high = pHigh;
    const ObjectRefHandle nullHandle;
    ObjectRefHandle target = nullHandle;
    if (high) {
        const HighProcessData::HeadTrackingData& tracking = high->GetHeadTrackingData();
        const ObjectRefHandle* entry = tracking.headTrackingTargets + 6;
        for (int i = 5; i >= 0 && target == nullHandle; --i, --entry) {
            if (tracking.headTrackingTargetFlags[i])
                target = entry[-1];
        }
    }
    return target;
}
}   // namespace f4m_140e45d60

// @f4 0x140e45db0
namespace f4m_140e45db0 {
class TESObjectREFR;
template<int IndexBits, int AgeBits> class BSUntypedPointerHandle {
public:
    unsigned int value;
};
template<class T, class Handle> class BSPointerHandle : public Handle {
public:
    BSPointerHandle(const BSPointerHandle& other) { this->value = other.value; }
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectHandle;
class MiddleLowProcessData;
class MiddleHighProcessData;
class HighProcessData;
extern ObjectHandle DAT_1438cce04;
class AIProcess {
public:
    enum HEAD_TRACK_TYPE { HEAD_TRACK_DEFAULT };
    MiddleLowProcessData* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
    HighProcessData* pHigh;
    ObjectHandle GetCurrentHeadTrackTarget(HEAD_TRACK_TYPE aType) const;
};
// src: PC_PDB_2019 0x140e45db0
ObjectHandle AIProcess::GetCurrentHeadTrackTarget(HEAD_TRACK_TYPE aType) const
{
    const ObjectHandle& selected = pHigh ? reinterpret_cast<ObjectHandle*>(pHigh)[static_cast<long long>(aType) + 141] : DAT_1438cce04;
    return selected;
}
}   // namespace f4m_140e45db0

// @f4 0x140e45df0
namespace f4m_140e45df0 {
struct Data_140e45df0 {
	char pad[0x24d];
	uint8_t flags[5];
};

struct Owner_140e45df0 {
	char pad[0x10];
	Data_140e45df0* data;

	int FUN_140e45df0();
};

int Owner_140e45df0::FUN_140e45df0()
{
	int result = 0;
	if (data) {
		for (int i = 5; i > 0; --i) {
			if (data->flags[i - 1]) {
				result = i;
				break;
			}
		}
	}
	return result;
}
}   // namespace f4m_140e45df0

// @f4 0x140e45e30
namespace f4m_140e45e30 {
struct ProcessData {
    uint8_t unk000[0x24c];
    uint8_t priorities[6];
};

struct ProcessHolder {
    const char* FUN_140e45e30() const;

    uint8_t unk00[0x10];
    ProcessData* process;
};

// The name of the highest active priority level.
const char* ProcessHolder::FUN_140e45e30() const {
    int32_t level = 0;
    if (process) {
        for (int32_t i = 5; i > 0; --i) {
            if (process->priorities[i]) {
                level = i;
                break;
            }
        }
    }
    switch (level) {
    case 0:
        return "DEFAULT";
    case 1:
        return "ACTION";
    case 2:
        return "COMBAT";
    case 3:
        return "DIALOG";
    case 4:
        return "SCRIPT";
    default:
        return "NONE";
    }
}
}   // namespace f4m_140e45e30

// @f4 0x140e45ec0
namespace f4m_140e45ec0 {
// src: REASONED checks for a nonzero member only if the outer pointer is present.
bool HasOptionalByteAt10Offset589(const uint8_t* const* fields) {
    const uint8_t* values = fields[2];
    if (values && values[1417]) {
        return true;
    }
    return false;
}
}   // namespace f4m_140e45ec0

// @f4 0x140e45ee0
namespace f4m_140e45ee0 {
// name: ref handle with null-handle default

extern uint32_t DAT_1438cce04;

// src: reasoned name (reads a 32-bit value from a member at +0x270 of the object at +0x10, or a global default, into an out-parameter)
uint32_t* AIProcess_GetHighRefHandle_140e45ee0(void* self, uint32_t* out)
{
    void* owner = *(void**)((char*)self + 0x10);
    uint32_t* source;
    if (owner) {
        source = (uint32_t*)((char*)owner + 0x270);
    } else {
        source = &DAT_1438cce04;
    }
    *out = *source;
    return out;
}
}   // namespace f4m_140e45ee0

// @f4 0x140e45f10
namespace f4m_140e45f10 {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// The part's value at +0x354.  src: reasoned name
struct Part {
    char unknown000[0x354];
    float value;
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    float FUN_140e45f10() const;
};

// The part's value, or the default when there is no part.
float Owner::FUN_140e45f10() const
{
    return part ? part->value : 1.0f;
}
}   // namespace f4m_140e45f10

// @f4 0x140e45f40
namespace f4m_140e45f40 {
// FUN_140e45f40: sets the float at +0x354 of the object held at +0x10, if there is one.
// src: reasoned (name unknown)
struct Inner_140e45f40 {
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
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    uint64_t unk300;  // 300
    uint64_t unk308;  // 308
    uint64_t unk310;  // 310
    uint64_t unk318;  // 318
    uint64_t unk320;  // 320
    uint64_t unk328;  // 328
    uint64_t unk330;  // 330
    uint64_t unk338;  // 338
    uint64_t unk340;  // 340
    uint64_t unk348;  // 348
    uint32_t unk350;  // 350
    float    value;  // 354
};

struct Object_140e45f40 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Inner_140e45f40* inner;  // 10

    void FUN_140e45f40(float a_value);
};

void Object_140e45f40::FUN_140e45f40(float a_value)
{
    if (inner) {
        inner->value = a_value;
    }
}
}   // namespace f4m_140e45f40

// @f4 0x140e45f60
namespace f4m_140e45f60 {
extern "C" {
    extern float DAT_143794d80;
}

struct FUN_140e45f60_Object {
    uint8_t unk00[0x10];
    void* ptr;
};

extern "C" void FUN_140e45f60(FUN_140e45f60_Object* self) {
    void* target = self->ptr;

    if (target != nullptr) {
        float val = DAT_143794d80;
        *reinterpret_cast<float*>(static_cast<uint8_t*>(target) + 0x354) = val;
    }
}
}   // namespace f4m_140e45f60

// @f4 0x140e45f90
namespace f4m_140e45f90 {
// src: reasoned name
struct Member {
    char unknown000[1];
};
extern Member DAT_145c08da0;

// The part's member at +0x348.  src: reasoned name
struct Part {
    char unknown000[0x348];
    Member member;
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    Member* FUN_140e45f90() const;
};

// The part's member, or the default when there is no part.
Member* Owner::FUN_140e45f90() const
{
    return part ? &part->member : &DAT_145c08da0;
}
}   // namespace f4m_140e45f90

// @f4 0x140e45fb0
namespace f4m_140e45fb0 {
extern "C" void FUN_1400269b0(void* self);

struct Vec3_140e45fb0 {
    uint32_t x;
    uint32_t y;
    uint32_t z;
};

struct Obj_140e45fb0 {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t* unk10;
};

extern "C" void FUN_140e45fb0(Obj_140e45fb0* self, Vec3_140e45fb0* value)
{
    uint8_t* target = self->unk10;
    if (target != nullptr) {
        *reinterpret_cast<uint32_t*>(target + 0x348) = value->x;
        *reinterpret_cast<uint32_t*>(target + 0x34C) = value->y;
        *reinterpret_cast<uint32_t*>(target + 0x350) = value->z;
        FUN_1400269b0(self->unk10 + 0x348);
    }
}
}   // namespace f4m_140e45fb0

// @f4 0x140e45ff0
namespace f4m_140e45ff0 {
struct ContainerStruct
{
    uint8_t unk00[0x10];
    void* unk10;
};

struct DataStruct
{
    uint8_t unk00[0x580];
    uint8_t unk580;
};

extern "C" uint8_t FUN_140e45ff0(ContainerStruct* self)
{
    void* data_ptr = self->unk10;

    if (data_ptr != nullptr)
    {
        DataStruct* data = (DataStruct*)data_ptr;
        return data->unk580;
    }

    return 1;
}
}   // namespace f4m_140e45ff0
