// src/f4staging/f4blk_140d80000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x140d8bb70
namespace f4m_140d8bb70 {
class AIProcess;
class Actor;
enum COMMAND_TYPE {};
class TESPackage;
bool HasOptionalByteAt10Offset575(unsigned char const *const *);
class AIProcess {
public:
    bool CheckforNewPackage(Actor *, bool);
    void SetCurrentActionComplete(bool);
    void SetPCapLineFired(bool);
    float GetAwarePlayerTimer() const;
    void ModAwarePlayerTimer(float);
    void SetAwarePlayerTimer(float);
    TESPackage * GetCommandPackage() const;
    void SetCommandPackage(TESPackage *);
    COMMAND_TYPE QCommandType();
    void SetCommandType(COMMAND_TYPE);
    void SetProcedureEvalTimer(float);
    void ClearCurrentDataforProcess(Actor *);
};
class Actor {
public:
    void UpdateCommandState();
    bool IsFollowing(Actor *);
};

extern uint8_t * DAT_145aa4388;
extern float DAT_145b5b6d0;

// src: PC_PDB_2019 0x140d8bb70
void Actor::UpdateCommandState()
{
    uint8_t *self = (uint8_t *)this;
    bool v1;
    char v2;
    uint32_t CVar3;
    uint8_t *v4;
    uint64_t v5;
    float v6;

    if (((*(uint8_t ***)(self + 0x300) == (uint8_t **)0x0) || (v1 = HasOptionalByteAt10Offset575((unsigned char const *const *)(*(uint8_t ***)(self + 0x300))), !v1)) && (v4 = ((uint8_t *)(((AIProcess *)(*(uint8_t **)(self + 0x300)))->GetCommandPackage())), v4 == (uint8_t *)0x0)) {
        return;
    }
    v1 = ((Actor *)(self))->IsFollowing((Actor *)(DAT_145aa4388));
    if (v1) {
        *(float *)(DAT_145aa4388 + 0xcd8) = *(float *)(DAT_145aa4388 + 0xcd8) - DAT_145b5b6d0;
    }
    v6 = ((AIProcess *)(*(float ***)(self + 0x300)))->GetAwarePlayerTimer();
    if (v6 > 0.0f) {
        v2 = (*(char (**)(uint8_t *))(*(int64_t *)self + 0x7f0))(self);
        if (!((v2 == '\0') || (CVar3 = ((uint32_t)(((AIProcess *)(*(uint8_t **)(self + 0x300)))->QCommandType())), CVar3 == 0))) {
            ((AIProcess *)(*(uint8_t **)(self + 0x300)))->SetAwarePlayerTimer(0.0f);
        }
        else {
            ((AIProcess *)(*(uint8_t **)(self + 0x300)))->ModAwarePlayerTimer(DAT_145b5b6d0 * -1.0f);
        }
        v6 = ((AIProcess *)(*(float ***)(self + 0x300)))->GetAwarePlayerTimer();
        if (!(0.0f < v6)) {
            ((AIProcess *)(*(uint8_t **)(self + 0x300)))->SetCommandPackage((TESPackage *)((uint8_t *)0x0));
            ((AIProcess *)(*(uint8_t **)(self + 0x300)))->SetCommandType((COMMAND_TYPE)(0));
            ((AIProcess *)(*(uint8_t **)(self + 0x300)))->SetPCapLineFired(false);
            ((AIProcess *)(*(uint8_t **)(self + 0x300)))->ClearCurrentDataforProcess((Actor *)(self));
            ((AIProcess *)(*(uint8_t **)(self + 0x300)))->SetCurrentActionComplete(true);
            v1 = ((AIProcess *)(*(uint8_t **)(self + 0x300)))->CheckforNewPackage((Actor *)(self), true);
            if (!v1) {
                ((AIProcess *)(*(uint8_t **)(self + 0x300)))->SetProcedureEvalTimer(0.0f);
            }
        }
    }
    CVar3 = ((uint32_t)(((AIProcess *)(*(uint8_t **)(self + 0x300)))->QCommandType()));
    if (((CVar3 == 4) && (v5 = (*(uint64_t (**)(uint8_t *))(*(int64_t *)DAT_145aa4388 + 0x7f0))(DAT_145aa4388), (char)v5 == '\0')) && (v2 = (*(char (**)(uint8_t *))(*(int64_t *)self + 0x7f0))(self), v2 == '\0')) {
        ((AIProcess *)(*(uint8_t **)(self + 0x300)))->SetCommandType((COMMAND_TYPE)(0));
        return;
    }
    return;
}
}   // namespace f4m_140d8bb70

// @f4 0x140d8bd20
namespace f4m_140d8bd20 {
extern "C" void* DAT_145aa4388;
extern "C" float DAT_14371ac28;
extern "C" float DAT_14371ac10;
extern "C" float FUN_14040f620(void* self, void* obj, int a3, int a4);
extern "C" void FUN_140096eb0(void* self, float a2, float a3);

struct Cls_140d8bd20 {
    void* vtable;
    uint8_t unk08[0xf8];
    void* ptr100;
};

extern "C" void FUN_140d8bd20(Cls_140d8bd20* self)
{
    float f = FUN_14040f620(DAT_145aa4388, self, 0, 0);
    FUN_140096eb0(self->ptr100, DAT_14371ac10 * f, DAT_14371ac28 * f);
    void** vt = *reinterpret_cast<void***>(self);
    typedef void (*Fn)(Cls_140d8bd20*, uint32_t);
    Fn fn = reinterpret_cast<Fn>(vt[0x68 / 8]);
    fn(self, 0x80000000U);
}
}   // namespace f4m_140d8bd20

// @f4 0x140d8bd80
namespace f4m_140d8bd80 {
extern "C" void* DAT_145aa4388;
extern "C" uint32_t FUN_1403fa8d0(void* self);
extern "C" uint32_t FUN_140d8bdc0(void* self);

extern "C" bool FUN_140d8bd80(void* self)
{
    uint32_t a = FUN_1403fa8d0(DAT_145aa4388);
    uint32_t b = FUN_140d8bdc0(self);
    return a >= b;
}
}   // namespace f4m_140d8bd80

// @f4 0x140d8bee0
namespace f4m_140d8bee0 {
extern "C" float powf(float base, float exponent);

struct SubObject_140d8bee0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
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
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
};

struct Context_140d8bee0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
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
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    SubObject_140d8bee0* subObject;
};

extern Context_140d8bee0* DAT_145aa4388;
extern float DAT_142c48d60;
extern float DAT_14371a5e0;
extern float DAT_14371a5f8;
extern float DAT_14371a610;
extern float DAT_14371a628;
extern float DAT_14371a640;
extern float DAT_14371a658;

struct SharedObject_140d8bee0
{
    virtual void Release(int flags) = 0;

    long refCount;
};

struct LocalResult_140d8bee0
{
    void* unk00;
    SharedObject_140d8bee0* object;
};

extern "C" uint16_t FUN_1401497f0(void* source);
extern "C" uint8_t FUN_14014cbf0(void* source);
extern "C" void FUN_1402f7b50(LocalResult_140d8bee0* result, Context_140d8bee0* context, bool flag);
extern "C" void FUN_140560d00(int code, void* global, LocalResult_140d8bee0* result, float* value);

// src: PC_PDB_2019 0x140d8bee0
bool FUN_140d8bee0(Context_140d8bee0* context)
{
    float famount = powf(DAT_142c48d60, DAT_14371a5e0);
    uint16_t level = FUN_1401497f0(&DAT_145aa4388->subObject->unk68);
    famount *= (float)level;

    LocalResult_140d8bee0 instance;
    FUN_1402f7b50(&instance, context, false);
    FUN_140560d00(0x2b, DAT_145aa4388, &instance, &famount);

    uint16_t secondLevel = FUN_1401497f0(&context->subObject->unk68);
    float threshold = (float)secondLevel;
    uint8_t confidence = FUN_14014cbf0(&context->subObject->unkF8);
    switch (confidence)
    {
    case 0: threshold *= DAT_14371a5f8; break;
    case 1: threshold *= DAT_14371a610; break;
    case 2: threshold *= DAT_14371a628; break;
    case 3: threshold *= DAT_14371a640; break;
    case 4: threshold *= DAT_14371a658; break;
    }

    bool result = famount >= threshold;

    SharedObject_140d8bee0* object = instance.object;
    if (object && _InterlockedDecrement(&object->refCount) == 0)
        object->Release(1);

    return result;
}
}   // namespace f4m_140d8bee0
