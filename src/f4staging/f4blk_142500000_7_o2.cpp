// src/f4staging/f4blk_142500000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142507150
namespace f4m_142507150 {
struct VObject {
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
};
struct VObject2 {
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02(__int64, __int64);
};
struct VObject3 {
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02(__int64, __int64);
};
struct VObject4 {
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02(__int64, __int64);
};
typedef void (*Callback)(__int64, int);
typedef void (*Callback2)(__int64, __int64);
typedef void (*Callback3)(__int64, float);
typedef void (*Callback4)(__int64, unsigned char);
typedef void (*Callback5)(__int64, __int64, __int64);
typedef int (*Callback6)(__int64);

extern unsigned char DAT_143030cb0[];
void FUN_141b10fc0(__int64);
void FUN_141b114b0(__int64);
void FUN_14250b3d0(__int64, __int64, __int64, __int64);
void FUN_142567940(__int64);
void FUN_142567a40(__int64, __int64);

void FUN_142507150(__int64 obj, __int64 obj2)
{
    struct Locals {
        __int64 first;
        __int64 second;
        __int64 third;
        __int64 unused1;
        int fourth;
        int unused2;
    } locals;
    ((Callback)*(__int64*)((char*)*(__int64*)obj2 + 0x20))(obj2, (int)(unsigned int)*(int*)((char*)obj + 0x1a8));
    ((Callback2)*(__int64*)((char*)*(__int64*)obj2 + 0x60))(obj2, obj + 432);
    ((Callback2)*(__int64*)((char*)*(__int64*)obj2 + 0x68))(obj2, obj + 440);
    ((Callback3)*(__int64*)((char*)*(__int64*)obj2 + 8))(obj2, *(float*)((char*)obj + 0x170));
    ((Callback3)*(__int64*)((char*)*(__int64*)obj2 + 8))(obj2, *(float*)((char*)obj + 0x174));
    ((Callback3)*(__int64*)((char*)*(__int64*)obj2 + 8))(obj2, *(float*)((char*)obj + 0x178));
    ((Callback3)*(__int64*)((char*)*(__int64*)obj2 + 8))(obj2, *(float*)((char*)obj + 0x180));
    ((Callback3)*(__int64*)((char*)*(__int64*)obj2 + 8))(obj2, *(float*)((char*)obj + 0x184));
    ((Callback3)*(__int64*)((char*)*(__int64*)obj2 + 8))(obj2, *(float*)((char*)obj + 0x188));
    ((Callback3)*(__int64*)((char*)*(__int64*)obj2 + 8))(obj2, *(float*)((char*)obj + 0x190));
    __int64 ptr = obj + 56;
    __int64 ptr2 = ptr;
    if (ptr != 0) {
        *(__int64*)ptr;
        ((VObject*)ptr)->Unk_02();
    }
    ((Callback2)*(__int64*)((char*)*(__int64*)obj2 + 0x70))(obj2, (__int64)&ptr2);
    ((Callback3)*(__int64*)((char*)*(__int64*)obj2 + 8))(obj2, *(float*)((char*)obj + 0x1e0));
    ((Callback3)*(__int64*)((char*)*(__int64*)obj2 + 8))(obj2, *(float*)((char*)obj + 0x1e4));
    ((Callback3)*(__int64*)((char*)*(__int64*)obj2 + 8))(obj2, *(float*)((char*)obj + 0x1e8));
    ((Callback)*(__int64*)((char*)*(__int64*)obj2 + 0x50))(obj2, (int)(unsigned int)*(unsigned char*)((char*)obj + 0x1f8));
    ((Callback)*(__int64*)((char*)*(__int64*)obj2 + 0x20))(obj2, (int)(unsigned int)*(int*)((char*)obj + 0x1ec));
    ((Callback)*(__int64*)((char*)*(__int64*)obj2 + 0x20))(obj2, (int)(unsigned int)*(int*)((char*)obj + 0x1f4));
    ((Callback3)*(__int64*)((char*)*(__int64*)obj2 + 8))(obj2, *(float*)((char*)obj + 0x150));
    ((Callback3)*(__int64*)((char*)*(__int64*)obj2 + 8))(obj2, *(float*)((char*)obj + 0x154));
    ((Callback3)*(__int64*)((char*)*(__int64*)obj2 + 8))(obj2, *(float*)((char*)obj + 0x158));
    ((Callback3)*(__int64*)((char*)*(__int64*)obj2 + 8))(obj2, *(float*)((char*)obj + 0x15c));
    ((Callback3)*(__int64*)((char*)*(__int64*)obj2 + 8))(obj2, *(float*)((char*)obj + 0x160));
    ((Callback3)*(__int64*)((char*)*(__int64*)obj2 + 8))(obj2, *(float*)((char*)obj + 0x164));
    ((Callback4)*(__int64*)((char*)*(__int64*)obj2 + 0x50))(obj2, (unsigned char)(*(__int64*)((char*)obj + 0x1c0) != 0));
    __int64 value = *(__int64*)((char*)obj + 0x1c0);
    if (value != 0) {
        FUN_142567a40(value, obj2);
    }
    ((Callback2)*(__int64*)((char*)*(__int64*)((char*)obj + 0x128) + 0x10))(obj + 296, obj2);
    ((Callback2)*(__int64*)((char*)*(__int64*)((char*)obj + 0x138) + 0x10))(obj + 312, obj2);
    ((Callback2)*(__int64*)((char*)*(__int64*)((char*)obj + 0x148) + 0x10))(obj + 328, obj2);
    FUN_14250b3d0((__int64)&locals, obj + 296, obj + 312, obj + 328);
    ((Callback5)*(__int64*)((char*)*(__int64*)((char*)obj + 0x50) + 0x10))(obj + 80, obj2, (__int64)&locals);
    __int64 ptr3 = obj + 144;
    __int64 value2 = (__int64)&locals;
    *(__int64*)ptr3;
    ((VObject2*)ptr3)->Unk_02(obj2, value2);
    ((Callback5)*(__int64*)((char*)*(__int64*)((char*)obj + 0x68) + 0x10))(obj + 104, obj2, (__int64)&locals);
    __int64 ptr4 = obj + 208;
    __int64 value3 = (__int64)&locals;
    *(__int64*)ptr4;
    ((VObject3*)ptr4)->Unk_02(obj2, value3);
    __int64 ptr5 = obj + 256;
    __int64 value4 = (__int64)&locals;
    *(__int64*)ptr5;
    ((VObject4*)ptr5)->Unk_02(obj2, value4);
    locals.first = (__int64)DAT_143030cb0;
    if (locals.third != 0) {
        FUN_141b114b0((__int64)&locals.second);
        locals.fourth = 0;
    }
    FUN_141b10fc0((__int64)&locals.fourth);
    FUN_142567940((__int64)&locals);
    __int64 ptr6 = ptr2;
    if (ptr6 != 0) {
        if ((unsigned int)((Callback6)*(__int64*)((char*)*(__int64*)ptr6 + 0x18))(ptr6) == 0) {
            ((Callback)*(__int64*)*(__int64*)ptr6)(ptr6, 1);
        }
    }
}
}   // namespace f4m_142507150

// @f4 0x142507940
namespace f4m_142507940 {
extern unsigned char DAT_146594690[];

struct PathIdleData_142507940
{
    unsigned char gap00[0xa0];
    void* fieldA0;
    unsigned char gapA8[0xc8];
    void* field170;
    unsigned int field178;
};

struct IdleResult_142507940;

struct IdleResultVtbl_142507940
{
    void* unk00;
    void* unk08;
    bool (*invoke)(IdleResult_142507940*, unsigned int, void*, unsigned int*, void*);
};

struct IdleResult_142507940
{
    IdleResultVtbl_142507940* vtbl;
};

struct RegisterInterface_142507940
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual IdleResult_142507940* getInterface(void* type) = 0;
};

struct StoredIdle_142507940
{
    PathIdleData_142507940* ptr;
};

struct Follower_142507940
{
    unsigned char gap00[0x90];
    void* state90;
    unsigned char gap98[0x100];
    RegisterInterface_142507940* registerInterface;
    unsigned char gap1a0[8];
    unsigned int state;
    unsigned char gap1ac[0x14];
    StoredIdle_142507940 storedIdle;
};

void FUN_14250c270(PathIdleData_142507940* idle);
void FUN_142568a00(void* state, StoredIdle_142507940* idleSlot);

void FUN_142507940(Follower_142507940* owner)
{
    RegisterInterface_142507940* reg = owner->registerInterface;
    if (reg == nullptr)
        return;

    if (owner->storedIdle.ptr == nullptr)
        return;

    IdleResult_142507940* result = reg->getInterface(&DAT_146594690);
    if (result == nullptr)
        return;

    IdleResultVtbl_142507940* const vtbl = result->vtbl;
    StoredIdle_142507940& stored = owner->storedIdle;
    unsigned int flags = 2;
    if (owner->state == 1)
        flags = 0;

    bool accepted = vtbl->invoke(result, stored.ptr->field178, &stored.ptr->field170, &flags, &stored.ptr->fieldA0);
    if (!accepted)
    {
        PathIdleData_142507940* previous = stored.ptr;
        if (previous != nullptr)
        {
            stored.ptr = nullptr;
            FUN_14250c270(previous);
        }
    }

    if (owner->state == 13)
        FUN_142568a00(&owner->state90, &stored);
}
}   // namespace f4m_142507940

// @f4 0x142507a20
namespace f4m_142507a20 {
// The record that holds this part at 0x40 (virtual 0x08).
class FUN_142507a20_Outer
{
public:
    virtual void Unk00();
    virtual void Run();
};

struct FUN_142507a20_Inner
{
    void FUN_142507a20();
};

void FUN_142507a20_Inner::FUN_142507a20()
{
    reinterpret_cast<FUN_142507a20_Outer*>(reinterpret_cast<char*>(this) - 0x40)->Run();
}
}   // namespace f4m_142507a20

// @f4 0x142507a40
namespace f4m_142507a40 {

// src: reasoned 0x142507a40 - the update delta for the small-delta path follower tick.
extern float DAT_142c4b1b8;

struct MovementHandlerUpdateDataSmallDelta;

struct MovementHandlerOutputDataSmallDelta
{
    unsigned int unk00;                             // +0x00
};

struct MovementHandlerAgentUpdateDataSmallDelta
{
    MovementHandlerUpdateDataSmallDelta& rUpdateData;       // +0x00
    MovementHandlerOutputDataSmallDelta& rOutputDataSoFar;  // +0x08
};

struct MovementHandlerUpdateDataSmallDelta
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    unsigned int unk0C;
    unsigned int unk10;
    unsigned int unk14;
    unsigned int unk18;
    unsigned int unk1C;
    unsigned int unk20;
    unsigned int unk24;
    unsigned int unk28;
    unsigned int unk2C;
    unsigned int unk30;
    unsigned int unk34;
    unsigned int unk38;
    unsigned int unk3C;
    unsigned int unk40;
    unsigned int unk44;
    unsigned int unk48;
    unsigned int unk4C;
    unsigned int unk50;
    unsigned int unk54;
    unsigned int unk58;
    unsigned int unk5C;
    unsigned int unk60;
    unsigned int unk64;
    unsigned int unk68;
    unsigned int unk6C;
    unsigned int unk70;
    unsigned int unk74;
    unsigned int unk78;
    unsigned int unk7C;
    unsigned int unk80;
    unsigned int unk84;
    unsigned int unk88;
    unsigned int unk8C;
    float fUnk90;                       // +0x90
    unsigned int unk94;
    unsigned int unk98;
    unsigned int unk9C;
    unsigned int unkA0;
    unsigned int unkA4;
    unsigned int unkA8;
    bool bUnkAC;                        // +0xac
    unsigned char unkAD[3];             // +0xad
    float fUnkB0;                       // +0xb0
    unsigned int unkB4;
    unsigned int unkB8;
    unsigned int unkBC;
    unsigned int unkC0;
    unsigned int unkC4;
    unsigned int unkC8;
    float fUnkCC;                       // +0xcc
    unsigned int unkD0;
    unsigned int unkD4;
    float fUnkD8;                       // +0xd8
    float fUnkDC;                       // +0xdc
};

struct RotationQueryResult
{
    unsigned int unk00;     // +0x00
    unsigned int unk04;     // +0x04
    float fRotation;        // +0x08
    unsigned int unk0C;     // +0x0c
};

struct MovementController
{
    virtual void fn00();
    virtual void fn08();
    virtual void fn10();
    virtual void fn18();
    virtual void fn20();
    virtual void fn28();
    virtual void fn30();
    virtual void fn38();
    virtual void QueryRotation(RotationQueryResult* apResult);
};

struct MovementPathUpdater
{
    virtual void fn00();
    virtual void fn08();
    virtual void fn10();
    virtual void fn18();
    virtual void fn20();
    virtual void fn28();
    virtual void fn30();
    virtual void fn38();
    virtual void fn40();
    virtual void fn48();
    virtual void fn50();
    virtual void fn58();
    virtual void fn60();
    virtual bool ComputeRotationSpeed(float afSpeed, float afRotation, float afDC, float afCC, float afD8, float afB0, float* apResult);
};

struct MovementAgentUpdateContext
{
    MovementController* pController;        // +0x00
    unsigned int unk08;                     // +0x08
    unsigned int unk10;                     // +0x10
    MovementPathUpdater Updater;            // +0x18
};

class MovementAgent
{
public:
    virtual ~MovementAgent();
    virtual void fn08();
    virtual void UpdateSmallDelta(MovementHandlerAgentUpdateDataSmallDelta& arUpdateData);
};

class MovementAgentPathFollowerStandard : public MovementAgent
{
public:
    virtual void UpdateSmallDelta(MovementHandlerAgentUpdateDataSmallDelta& arUpdateData);
};

// src: PC_PDB_2019 0x142507a40
void MovementAgentPathFollowerStandard::UpdateSmallDelta(MovementHandlerAgentUpdateDataSmallDelta& arUpdateData)
{
    float result = 0.0f;
    RotationQueryResult queryResult;

    MovementAgentUpdateContext* context = (MovementAgentUpdateContext*)((char*)this - 0x30);
    context->pController->QueryRotation(&queryResult);

    if (arUpdateData.rUpdateData.bUnkAC && arUpdateData.rUpdateData.fUnk90 >= DAT_142c4b1b8)
    {
        MovementPathUpdater* updater = (MovementPathUpdater*)((char*)this - 0x18);
        if (updater->ComputeRotationSpeed(arUpdateData.rUpdateData.fUnk90, queryResult.fRotation,
                                          arUpdateData.rUpdateData.fUnkDC, arUpdateData.rUpdateData.fUnkCC,
                                          arUpdateData.rUpdateData.fUnkD8, arUpdateData.rUpdateData.fUnkB0,
                                          &result))
        {
            if (!(result >= arUpdateData.rUpdateData.fUnk90))
            {
                arUpdateData.rUpdateData.fUnk90 = result > DAT_142c4b1b8 ? result : DAT_142c4b1b8;
            }
        }
    }
}
}   // namespace f4m_142507a40

// @f4 0x142507b20
namespace f4m_142507b20 {
class MovementAgentPathFollowerStandard;

void FUN_142507b20(MovementAgentPathFollowerStandard*)
{
}
}   // namespace f4m_142507b20

// @f4 0x142507b30
namespace f4m_142507b30 {
class MovementAgentPathFollowerStandard;

// src: reasoned layout from this function: the followed path (its node count at +0xA0)
struct StandardFollowedPath {
    uint8_t unk00[0xa0];
    uint32_t nodeCount;  // A0
};

// src: reasoned layout: the path's speed source (slot 1 gives the current speed)
class StandardPathSpeed {
public:
    virtual void Slot00();
    virtual float GetSpeed();  // slot 1
};

// src: reasoned layout: the follower's path data (its speed source at +0x100)
struct StandardPathData {
    uint8_t unk000[0x100];
    StandardPathSpeed* speed;  // 100
};

float FUN_14250a6e0(MovementAgentPathFollowerStandard* follower);  // the speed at the end of the path
void FUN_14250acf0(MovementAgentPathFollowerStandard* follower);   // moves the follower to its current node

// src: RTTI (MovementAgentPathFollowerStandard, its base at +0x28); fields from this function
struct PathFollowerStandardPartView {
    uint8_t unk000[0x188];
    StandardPathData* pathData;    // 188
    StandardFollowedPath* path;    // 190
    uint8_t unk198[0x1c0 - 0x198];
    float speed;                   // 1C0
    uint32_t currentNode;          // 1C4
    uint8_t unk1C8[8];
    bool speedValid;               // 1D0
};

// src: RTTI (slot 28 of MovementAgentPathFollowerStandard's vtable for its base at +0x28); the function's name is not
// known. Jumps to the node for the given position, then takes the speed from the path (or the end speed on the last
// node).
void FUN_142507b30(PathFollowerStandardPartView* part, float position)
{
    if (part->path->nodeCount == 0) {
        return;
    }
    MovementAgentPathFollowerStandard* follower = reinterpret_cast<MovementAgentPathFollowerStandard*>(reinterpret_cast<char*>(part) - 0x28);
    part->currentNode = static_cast<uint32_t>(position);
    FUN_14250acf0(follower);
    float speed;
    if (part->path && part->currentNode < part->path->nodeCount - 1) {
        speed = part->pathData->speed->GetSpeed();
    } else {
        speed = FUN_14250a6e0(follower);
    }
    part->speed = speed;
    part->speedValid = true;
}
}   // namespace f4m_142507b30

// @f4 0x142507bc0
namespace f4m_142507bc0 {
struct Vec3 { float x, y, z; };
extern Vec3 DAT_1438487e0;
struct Params { unsigned int state; Vec3 dir; float offset; float minA; float minB; };
struct Sub { void FUN_142569fd0(Params*); };
struct Obj {
    char pad[0x68]; Sub sub; char pad2[0x1a8 - 0x69]; unsigned int mode; char pad3[0x2c]; Sub* active;
    void FUN_14250ab50(Params*);
    void FUN_142507bc0();
};
void Obj::FUN_142507bc0() {
    Params p;
    p.state = 0;
    p.dir.x = DAT_1438487e0.x;
    p.dir.y = DAT_1438487e0.y;
    p.dir.z = DAT_1438487e0.z;
    p.offset = 0.0f;
    p.minA = 3.402823466e+38f;
    p.minB = 3.402823466e+38f;
    FUN_14250ab50(&p);
    sub.FUN_142569fd0(&p);
    active = &sub;
    mode = 7;
}
}   // namespace f4m_142507bc0

// @f4 0x142507da0
namespace f4m_142507da0 {
struct Block_142507da0 {
    uint8_t unk00[0x40];
};

struct Object_142507da0 {
    uint8_t unk00[0x90];
    uint8_t embedded90[0x38];
    uint8_t unkC8[0x60];
    uint8_t unk128[8];
    float unk130;
    uint8_t unk134[0x74];
    uint32_t unk1a8;
    uint8_t unk1ac[0x2c];
    void* unk1d8;
    uint8_t unk1e0[4];
    float unk1e4;
    float unk1e8;
    uint8_t unk1ec[0xc];
    uint8_t unk1f8;
};

void FUN_142568230(void* target, void* arg, void* source, float scale, uint8_t flag, float value, void* output, uint8_t extra);

void FUN_142507da0(Object_142507da0* self, void* arg, uint8_t extra)
{
    self->unk130 = self->unk1e4;
    FUN_142568230(self->embedded90, arg, (uint8_t*)self + 0x1c0, self->unk1e8, self->unk1f8, self->unk1e4, self->unk128, extra);
    self->unk1d8 = self->embedded90;
    self->unk1a8 = 0xd;
}
}   // namespace f4m_142507da0
