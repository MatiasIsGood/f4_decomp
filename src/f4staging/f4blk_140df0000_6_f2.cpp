// src/f4staging/f4blk_140df0000_6_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140df6270
namespace f4m_140df6270 {
extern float DAT_14372bac0;
__int64 FUN_14006b1f0(__int64);
__int64 FUN_14006b1f0(int);
float FUN_140df66c0(__int64, __int64);
unsigned char FUN_140df6b20(__int64, __int64, float);
float FUN_140e2a1d0(__int64);
void FUN_140e2a1e0(__int64, float);

struct Sink {
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3();
    virtual void s4(); virtual void s5(); virtual void s6(); virtual void s7();
    virtual void apply(__int64 target, float amount);
};

void FUN_140df6270(__int64 obj, float x)
{
    unsigned char flag = FUN_140df6b20(obj, *(__int64*)((char*)FUN_14006b1f0(obj) + 0xd8), x);
    __int64 ptr = *(__int64*)((char*)obj + 0x300);
    if (ptr != 0) {
        __int64 ptr2 = *(__int64*)((char*)ptr + 0x58);
        if (ptr2 != 0) {
            unsigned int value = ((unsigned int)*(int*)((char*)ptr2 + 0x2c) >> 21) & 1;
            if ((unsigned char)value != 0) {
                if (flag == 0) {
                    __int64 value2 = *(__int64*)((char*)FUN_14006b1f0((int)value) + 0xd8);
                    float f = FUN_140df66c0(obj, value2);
                    if (!(f <= (float)0))
                        ((Sink*)((char*)obj + 0x58))->apply(value2, f * x);
                }
            }
        }
    }
    if (((unsigned int)*(int*)((char*)obj + 0x130) & 1966080) == 917504) {
        if (((unsigned char)((unsigned int)*(int*)((char*)obj + 0x43c) >> 5) & 1) == 0) {
            if (((unsigned char)((unsigned int)*(int*)((char*)obj + 0x2d0) >> 26) & 1) != 0) {
                if (!(FUN_140e2a1d0(*(__int64*)((char*)obj + 0x300)) > (float)0)) {
                    FUN_140e2a1e0(*(__int64*)((char*)obj + 0x300), DAT_14372bac0);
                }
            }
        }
    }
}
}   // namespace f4m_140df6270

// @f4 0x140df66c0
namespace f4m_140df66c0 {
struct ValueInfo { int Kind() const { return *reinterpret_cast<const int*>(reinterpret_cast<const char*>(this) + 0x170); } };
struct Values {
    virtual ~Values();
    virtual float Current(ValueInfo*) = 0;
    virtual float Maximum(ValueInfo*) = 0;
};
struct Actor {
    template<class T> T& Field(size_t offset) { return *reinterpret_cast<T*>(reinterpret_cast<char*>(this) + offset); }
    Values& Statistics() { return Field<Values>(0x58); }
    bool InCombat() {
        typedef bool (*Query)(Actor*);
        return Field<Query*>(0)[0x7f0 / sizeof(Query)](this);
    }
    struct Process {
        unsigned Flags() const { return *reinterpret_cast<const unsigned*>(reinterpret_cast<const char*>(this) + 0x1a0); }
    };
};
struct Registry { ValueInfo* entries[92]; };
extern Registry* FUN_14006b1f0();
extern Actor* DAT_1459d6fd0;
extern void* DAT_145aa4388;
extern float DAT_14371c500, DAT_14371c958, DAT_14371c9b8, DAT_14371c910, DAT_14371c940, DAT_14371c928, DAT_14371c8f8;
bool FUN_140d71fa0(Actor*, bool);
bool FUN_140dff960(Actor*, void*);
float FUN_140e07910(Actor*);
void FUN_140e078f0(Actor*, float);
void* FUN_140d888a0(Actor*);
void* FUN_140d702a0(Actor*);
float FUN_14065d800(Values*, void*, void*);
float FUN_14065d770(Values*, ValueInfo*);
void FUN_140560d00(int, Actor*, float*);


float FUN_140df66c0(Actor* actor, ValueInfo* requested)
{
    float amount = 0.0f;
    ValueInfo* rate = 0;
    ValueInfo* multiplier = 0;
    ValueInfo* base = requested;
    float combatScale = 1.0f;
    float bonus = 0.0f;
    int entryPoint = 0x9e;
    if (requested == FUN_14006b1f0()->entries[27]) {
        ValueInfo* combatAttribute = FUN_14006b1f0()->entries[18];
        combatScale = actor->Statistics().Current(combatAttribute);
        if ((FUN_140d71fa0(actor, true) && !actor->InCombat() && actor != DAT_1459d6fd0) && !(static_cast<unsigned char>(actor->Field<unsigned>(0x440) >> 8) & 1))
            bonus = DAT_14371c500;
        unsigned state = (actor->Field<unsigned>(0x130) >> 17) & 15;
        if (state - 7 > 1) rate = FUN_14006b1f0()->entries[84]; else {
            if (combatScale == 0.0f) combatScale = DAT_14371c958;
            if ((static_cast<unsigned char>(actor->Field<unsigned>(0x43c) >> 5) & 1) ||
                ((static_cast<unsigned char>(actor->Field<unsigned>(0x2d0) >> 26) & 1) && actor->InCombat() && !FUN_140dff960(actor, DAT_145aa4388))) {
                bonus = 0.0f;
            } else {
                amount = FUN_140e07910(actor);
                if (amount == 0.0f) {
                    float divisor = DAT_14371c9b8;
                    amount = FUN_14065d800(&actor->Statistics(), FUN_140d702a0(actor), FUN_140d888a0(actor)) / divisor;
                    FUN_140e078f0(actor, amount);
                }
            }
        }
        entryPoint = 6;
        multiplier = FUN_14006b1f0()->entries[28];
    } else if (requested == FUN_14006b1f0()->entries[1]) {
        rate = FUN_14006b1f0()->entries[85];
        multiplier = FUN_14006b1f0()->entries[86];
        combatScale = DAT_14371c910;
    } else if (requested == FUN_14006b1f0()->entries[60]) {
        if ((FUN_140d71fa0(actor, true) && !actor->InCombat() && actor != DAT_1459d6fd0)) amount = DAT_14371c940;
        else {
            rate = FUN_14006b1f0()->entries[89];
            multiplier = FUN_14006b1f0()->entries[90];
            base = FUN_14006b1f0()->entries[59];
        }
    } else if (requested == FUN_14006b1f0()->entries[58]) {
        if ((FUN_140d71fa0(actor, true) && !actor->InCombat() && actor != DAT_1459d6fd0)) amount = DAT_14371c928;
        else {
            rate = FUN_14006b1f0()->entries[87];
            multiplier = FUN_14006b1f0()->entries[88];
            base = FUN_14006b1f0()->entries[57];
        }
    } else if (requested->Kind() == 5) {
        amount = FUN_14065d770(actor ? &actor->Statistics() : 0, FUN_14006b1f0()->entries[62]);
        rate = FUN_14006b1f0()->entries[62];
        multiplier = FUN_14006b1f0()->entries[91];
        combatScale = DAT_14371c8f8;
    }
    if (rate) {
        float percent = actor->Statistics().Current(rate) * 0.01f;
        if (percent > 0.0f && base) amount = actor->Statistics().Maximum(base) * percent;
    }
    if (amount > 0.0f) {
        if (actor->InCombat() && (requested != FUN_14006b1f0()->entries[27] || !(static_cast<unsigned char>(actor->Field<Actor::Process*>(0x418)->Flags() >> 19) & 1)))
            amount *= combatScale;
        if (entryPoint != 0x9e) FUN_140560d00(entryPoint, actor, &amount);
        if (multiplier) amount *= actor->Statistics().Current(multiplier) * 0.01f;
    }
    return bonus + amount;
}
}   // namespace f4m_140df66c0
