// src/f4staging/f4blk_140650000_d_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x14065d550
namespace f4m_14065d550 {
// Maps an integer level to a 0..60 factor: scales and offsets it with three runtime settings, measures its
// distance from 100 in hundredths, and returns 60 - 40 * distance (0 when the distance is zero or the result is
// negative). Real name unknown.

extern float DAT_14371ac88;   // scale
extern float DAT_14371ac70;   // offset
extern float DAT_14371acd0;   // extra offset

float FUN_14065d550(int level)
{
    float value = (float)level * DAT_14371ac88 + DAT_14371ac70 + DAT_14371acd0;
    float distance = fabsf((100.0f - value) * 0.01f);
    if (distance > 0.0f) {
        float result = 60.0f - distance * 40.0f;
        if (result >= 0.0f)
            return result;
    }
    return 0.0f;
}
}   // namespace f4m_14065d550

// @f4 0x14065d800
namespace f4m_14065d800 {
struct Source_14065d800 {
    uint8_t unk00[0x70];
    uint32_t flags;             
    uint8_t unk74[0xc];
    int16_t value;              
};

struct Override_14065d800 {
    uint8_t unk00[0x6c];
    float scale;                
};

struct Object_14065d800 {
    virtual void unk00();
    virtual float unk08();
    virtual float unk10(void* arg);
};

extern float DAT_14371c9a0;

void* FUN_14006b1f0(Object_14065d800* object);

float FUN_14065d800(Object_14065d800* object, Source_14065d800* source, Override_14065d800* override)
{
    if (source != 0 && (uint8_t)(source->flags >> 0x12) & 1)
        return (float)source->value;

    float scale = DAT_14371c9a0;
    if (override != 0 && override->scale != 0.0f)
        scale = override->scale;

    void* data = FUN_14006b1f0(object);
    float value = object->unk10(*(void**)((uint8_t*)data + 0xd8));
    return value * scale;
}
}   // namespace f4m_14065d800

// @f4 0x14065d970
namespace f4m_14065d970 {
struct ActorValueInfo;

struct ActorValue
{
    uint8_t pad0[0xd8];
    ActorValueInfo* pHEALTH;
};

struct AVStore
{
    uint8_t pad0[0x438];
    void* data;
    uint8_t pad440[0x8];
    uint32_t size;

    ActorValueInfo** begin()
    {
        return size == 0 ? 0 : (ActorValueInfo**)data;
    }

    ActorValueInfo** end()
    {
        return size == 0 ? 0 : (ActorValueInfo**)data + size;
    }
};
float FUN_140d7a100(...);

struct Functor
{
    void* actor;
    float* flow;
    ActorValueInfo** result;

    void operator()(ActorValueInfo* info) const
    {
        float value = FUN_140d7a100(actor, info);
        if (value < *flow)
        {
            *flow = value;
            *result = info;
        }
    }
};

extern void* DAT_1458cf080;
void* FUN_14006b1f0();
extern "C" float FUN_140d7a100(void*, ActorValueInfo*);
extern "C" float FUN_140d7a290(void*);
extern "C" void FUN_14065e740(void*, int, void*);

static inline void ForEachActorValue(Functor const& functor, int aeType)
{
    if (aeType == 5)
    {
        AVStore* av = (AVStore*)FUN_14006b1f0();
        for (ActorValueInfo* info : *av)
        {
            if (info != 0)
                functor(info);
        }
    }
    else
    {
        void* tmp[2];
        tmp[0] = &aeType;
        tmp[1] = (void*)&functor;
        FUN_14065e740(DAT_1458cf080, 0x62, tmp);
    }
}

ActorValueInfo* FUN_14065d970(void* arTarget)
{
    ActorValueInfo* presult = ((ActorValue*)FUN_14006b1f0())->pHEALTH;
    float flowpct = FUN_140d7a290(arTarget);
    Functor functor = { arTarget, &flowpct, &presult };
    ForEachActorValue(functor, 5);
    return presult;
}
}   // namespace f4m_14065d970

// @f4 0x14065dcc0
namespace f4m_14065dcc0 {
extern "C" void* FUN_14006b1f0();
extern "C" void FUN_140560d00(int a, void* b, void* c);
extern "C" float FUN_142936d92(float base, float exp);
extern "C" float DAT_14372c510;
extern "C" float DAT_14371cad8;
extern "C" float DAT_14371caf0;

extern "C" float FUN_14065dcc0(void* self)
{
    void* mgr = FUN_14006b1f0();
    void** vtbl = *reinterpret_cast<void***>(self);
    float v7 = reinterpret_cast<float(*)(void*, void*)>(vtbl[2])(self, *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(mgr) + 0xd8));

    mgr = FUN_14006b1f0();
    vtbl = *reinterpret_cast<void***>(self);
    float v = reinterpret_cast<float(*)(void*, void*)>(vtbl[1])(self, *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(mgr) + 0x1d0));

    float local = v;
    FUN_140560d00(0x6a, reinterpret_cast<uint8_t*>(self) - 0x58, &local);

    float hundred = DAT_14372c510;
    float t = (hundred - local) / hundred;
    float scaled = DAT_14371cad8 * v7;
    float p = FUN_142936d92(t, DAT_14371caf0);
    float result = p * (v7 - scaled) + scaled;
    if (result < 0.0f) {
        result = 0.0f;
    }
    return result;
}
}   // namespace f4m_14065dcc0
