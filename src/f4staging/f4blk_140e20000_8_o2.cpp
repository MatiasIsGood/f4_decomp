// src/f4staging/f4blk_140e20000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140e28030
namespace f4m_140e28030 {
extern "C" {
void* FUN_14047fc20(void* a);
bool FUN_14047f770(void* a, void* b, bool c, bool d);
void* FUN_14047fee0(void* a);
void FUN_140480020(void* a);
void FUN_1400e0260(void* a, void* b, int c);
extern void* DAT_1458e3bb8;
}

struct A2 { void** vtbl; };

struct SubE0 { char pad[0x1a]; uint8_t flags; };

struct Sub50 { void** vtbl; };

struct A1 {
    char pad0[0x50];
    Sub50 sub50;
    char pad1[0xe0 - 0x50 - sizeof(Sub50)];
    SubE0* subE0;
};

typedef bool (*VFn0)(A2*, int);
typedef bool (*VFn1)(Sub50*, void*, int);

// Validates the object's current state before registering a deferred callback.  src: reasoned name
bool FUN_140e28030(A1* a1, A2* a2)
{
    if (!a2)
        return false;
    if (((VFn0)a2->vtbl[0x600 / sizeof(void*)])(a2, 0))
        return false;
    if (!a1)
        return false;
    if (a1->subE0->flags != 0x20)
        return false;

    bool flag = false;
    void* p = FUN_14047fc20(a1);
    if (p)
        flag = true;
    if (!FUN_14047f770(a1, a2, flag, true))
        return false;

    void* q = FUN_14047fee0(a1);
    void* d = DAT_1458e3bb8;
    if (!q)
        return false;

    if (d) {
        if (((VFn1)a1->sub50.vtbl[1])(&a1->sub50, d, 0))
            return false;
    }

    FUN_140480020(a1);
    void* r = FUN_14047fc20(a1);
    if (r)
        FUN_1400e0260(r, a1, 0);
    return false;
}
}   // namespace f4m_140e28030

// @f4 0x140e28120
namespace f4m_140e28120 {
// src: PC_PDB_2019 0x140e28120 (declaration types; members are read and written at byte offsets)

void FUN_140e21720(uint8_t*);
void FUN_140e218b0(uint8_t*);

uint64_t FUN_140e28120(uint64_t a0)
{
    *(uint64_t*)((uint8_t*)(uint8_t*)(a0 + (uint64_t)0x18) - 0x18) = (uint64_t)0;
    *(uint64_t*)((uint8_t*)(uint8_t*)(a0 + (uint64_t)0x18) - 0x10) = (uint64_t)0;
    *(uint64_t*)((uint8_t*)(uint8_t*)(a0 + (uint64_t)0x18) - 0x8) = (uint64_t)0;
    FUN_140e21720((uint8_t*)(a0 + (uint64_t)0x18));
    *(uint32_t*)((uint8_t*)(uint8_t*)a0 + 0x48) = 0xbf800000u;
    *(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x4c) = (uint64_t)0;
    *(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x58) = (uint64_t)0;
    *(uint32_t*)((uint8_t*)(uint8_t*)a0 + 0x60) = 0;
    *(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x68) = (uint64_t)0;
    *(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x70) = (uint64_t)0;
    *(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x78) = (uint64_t)0;
    *(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x80) = (uint64_t)0;
    *(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x88) = (uint64_t)0;
    *(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x90) = (uint64_t)0;
    *(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x98) = (uint64_t)0;
    *(uint32_t*)((uint8_t*)(uint8_t*)a0 + 0xa0) = 0;
    *(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0xa8) = (uint64_t)0;
    *(uint32_t*)((uint8_t*)(uint8_t*)a0 + 0xb0) = 0xff7fffffu;
    *(uint32_t*)((uint8_t*)(uint8_t*)a0 + 0xb4) = 0xff7fffffu;
    *(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0xb8) = (uint64_t)0;
    *(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0xc0) = (uint64_t)0;
    *(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0xc8) = (uint64_t)0;
    *(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0xd0) = (uint64_t)0;
    ((uint32_t*)((uint8_t*)(uint8_t*)a0 + 0xd8))[0] = 0;
    *(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0xde) = (uint64_t)0x300;
    *(uint8_t*)((uint8_t*)(uint8_t*)a0 + 0xe6) = (uint8_t)0x0;
    FUN_140e218b0((uint8_t*)(a0 + (uint64_t)0x18));
    return a0;
}
}   // namespace f4m_140e28120

// @f4 0x140e28200
namespace f4m_140e28200 {
extern "C" {
    extern void FUN_140e4bab0(void* rcx, void* rdx);
    extern void FUN_140e7d130(void* rcx, void* rdx);
    extern void FUN_140e2d800(void* rcx, void* rdx);
    extern void FUN_140e2e200(void* rcx, void* rdx);
}

extern "C" void FUN_140e28200(void* self, void* other)
{
    if (other != nullptr)
    {
        struct RCX_Struct {
            uint64_t field0;
            uint64_t field8;
            uint64_t field10;
        };

        RCX_Struct* rcx_ptr = (RCX_Struct*)self;

        if (rcx_ptr->field10 != 0)
        {
            FUN_140e4bab0(self, other);
        }
        else if (rcx_ptr->field8 != 0)
        {
            FUN_140e7d130(self, other);
        }
        else if (rcx_ptr->field0 != 0)
        {
            FUN_140e2d800(self, other);
        }
        else
        {
            FUN_140e2e200(self, other);
        }
    }
}
}   // namespace f4m_140e28200

// @f4 0x140e28240
namespace f4m_140e28240 {
extern "C" void FUN_140e4ddd0(void* self, void* arg);
extern "C" void FUN_140e7dbd0(void* self, void* arg);
extern "C" void FUN_140e282a0(void* self, void* arg, bool flag);
extern "C" void FUN_140d7a6c0(void* self, float xmm1);
extern "C" int DAT_14371c398;

struct Cls_140e28240 {
    uint8_t unk00[8];
    void* field08;
    void* field10;
};

extern "C" void FUN_140e28240(Cls_140e28240* self, void* arg, float xmm2)
{
    if (arg == nullptr) {
        return;
    }
    if (self->field10 != nullptr) {
        FUN_140e4ddd0(self, arg);
        return;
    }
    if (self->field08 != nullptr) {
        FUN_140e7dbd0(self, arg);
        return;
    }
    float limit = static_cast<float>(DAT_14371c398);
    if (xmm2 > limit) {
        FUN_140e282a0(self, arg, true);
    }
    FUN_140d7a6c0(arg, 0.0f);
}
}   // namespace f4m_140e28240

// @f4 0x140e28f10
namespace f4m_140e28f10 {
extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;

struct Vector3_140e28f10
{
    float x;
    float y;
    float z;
};

struct Owner_140e28f10
{
    uint8_t unk00[0x20];
    void* target;
};

Vector3_140e28f10* FUN_14071a5e0(void* target, Vector3_140e28f10* out);

Vector3_140e28f10* FUN_140e28f10(Owner_140e28f10* owner, Vector3_140e28f10* out)
{
    Vector3_140e28f10* source;
    Vector3_140e28f10 fallback;

    if (owner->target != 0)
    {
        source = FUN_14071a5e0(owner->target, &fallback);
    }
    else
    {
        fallback.x = DAT_145c08da0;
        fallback.y = DAT_145c08da4;
        fallback.z = DAT_145c08da8;
        source = &fallback;
    }

    out->x = source->x;
    out->y = source->y;
    out->z = source->z;
    return out;
}
}   // namespace f4m_140e28f10

// @f4 0x140e28f80
namespace f4m_140e28f80 {
class ActorValueInfo;
class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& value) const;
};

class ActorValue {
public:
    const ActorValueInfo& GetWaitingForPlayer() const { return *waitingForPlayer; }

private:
    char beforeWaitingForPlayer[0x278];
    ActorValueInfo* waitingForPlayer;
};

template <class T> class BSTSingletonImplicit {
public:
    static T& QInstance();
};

class Actor {
public:
    bool CannotEvaluatePackages() const { return (actorFlags >> 4) & 1; }
    float GetWaitingForPlayerValue() const
    {
        return actorValueOwner.GetActorValue(BSTSingletonImplicit<ActorValue>::QInstance().GetWaitingForPlayer());
    }

private:
    char beforeActorValueOwner[0x58];
    ActorValueOwner actorValueOwner;
    char beforeActorFlags[0x440 - 0x60];
    unsigned int actorFlags;
};

class Calendar;
extern "C" Calendar* DAT_1458d0ac0;
extern "C" float FUN_140d1dae0(const Calendar* calendar); // src: reasoned Calendar game hour getter
extern "C" Actor* DAT_1459d6fd0;

struct MiddleLowProcessData {
    int lastPackageEvaluationHour;
};
class MiddleHighProcessData;
class HighProcessData;
class TESPackage;

class AIProcess {
public:
    bool CheckforNewPackage(Actor* actor, bool force);

private:
    bool CheckforNewPackage_High(Actor* actor, bool force);
    bool CheckforNewPackage_MiddleHigh(Actor* actor, bool force);
    bool CheckforNewPackage_Priv(Actor* actor, bool force);

    MiddleLowProcessData* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
    HighProcessData* pHigh;
    char beforeCurrentPackage[sizeof(void*)];
    TESPackage* currentPackage;
};

// src: PC_PDB_2019 0x140e28f80
bool AIProcess::CheckforNewPackage(Actor* actor, bool force)
{
    bool changed = false;
    if (actor && !actor->CannotEvaluatePackages() && actor != DAT_1459d6fd0) {
        if (pHigh) {
            if (!(actor->GetWaitingForPlayerValue() >= 1.0f))
                changed = CheckforNewPackage_High(actor, force);
        } else if (!(actor->GetWaitingForPlayerValue() >= 1.0f)) {
            if (pMiddleHigh) {
                changed = CheckforNewPackage_MiddleHigh(actor, force);
            } else {
                bool needsEvaluation = true;
                if (pMiddleLow) {
                    const float hour = FUN_140d1dae0(DAT_1458d0ac0);
                    needsEvaluation = force || !currentPackage || pMiddleLow->lastPackageEvaluationHour != static_cast<int>(hour);
                }
                changed = needsEvaluation && CheckforNewPackage_Priv(actor, force);
            }
        }
    }
    return changed;
}
}   // namespace f4m_140e28f80
