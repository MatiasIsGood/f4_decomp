// src/f4staging/f4blk_1403e0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1403ef150
namespace f4m_1403ef150 {
struct SceneRef
{
    void* dispatch;
    uint64_t formState;
    uint64_t formIdentity;
    uint64_t referenceState;
    void* referenceDispatch;
    uint32_t handleState;
};

struct ReferenceHandle { uint32_t id; ReferenceHandle() {} ReferenceHandle(uint32_t value) : id(value) {} };

struct CameraTarget
{
    void* dispatch;
    uint64_t formState;
    uint64_t formIdentity;
    uint64_t targetState;
    const void* baseForm;
};

struct Camera
{
    unsigned char state[0x37c];
    ReferenceHandle targetHandle;
};

struct CameraTransition
{
    int32_t mode;
    bool immediate; bool queued;
};

extern Camera* DAT_145aa4388;
extern uint32_t DAT_1438cce04;

ReferenceHandle* FUN_14000a8a0(ReferenceHandle* handle, SceneRef* reference);
CameraTarget* FUN_1403ee9f0(SceneRef* reference);
void* FUN_140622bf0(CameraTarget* target);
void FUN_1403ee470(SceneRef* reference, const CameraTransition* transition,
    const void* baseForm, uint32_t flags, void* targetData, void* context);
float FUN_140ea2340(Camera* camera);
void FUN_140ea2320(Camera* camera, float value);

inline ReferenceHandle GetTargetHandle(SceneRef* reference)
{
    if (reference && !(reference->handleState & 0x3ff))
    {
        return DAT_1438cce04;
    }
    ReferenceHandle handle;
    FUN_14000a8a0(&handle, reference);
    return handle;
}

bool FUN_1403ef150(SceneRef* reference, bool setTarget, uint32_t, CameraTarget* target)
{
    if (setTarget)
    {
        DAT_145aa4388->targetHandle = GetTargetHandle(reference);
        if (!target)
        {
            target = FUN_1403ee9f0(reference);
        }
        if (target)
        {
            const void* baseForm = target->baseForm;
            void* targetData = FUN_140622bf0(target);
            CameraTransition transition = { -1, false, false };
            FUN_1403ee470(reference, &transition, baseForm, 0, targetData, 0);
            return false;
        }
    }
    else
    {
        Camera* camera = DAT_145aa4388;
        FUN_140ea2320(camera, FUN_140ea2340(camera) * -1.0f);
    }
    return false;
}
}   // namespace f4m_1403ef150

// @f4 0x1403ef240
namespace f4m_1403ef240 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

class TESObjectREFR;
class TESTopic;
class BGSSoundOutput;

struct SpeakData {
    int32_t unknown000;
    uint8_t unknown004;
    uint8_t unknown005;

    SpeakData() : unknown000(-1), unknown004(0), unknown005(0) {}
};

void FUN_1403ee470(TESObjectREFR* object, const SpeakData& data, TESTopic* topic, uint32_t flags, BGSSoundOutput* soundOutput, void* context);

void FUN_1403ef240(TESObjectREFR* object, TESTopic* topic, BGSSoundOutput* soundOutput)
{
    FUN_1403ee470(object, SpeakData(), topic, 0, soundOutput, 0);
}
}   // namespace f4m_1403ef240

// @f4 0x1403ef280
namespace f4m_1403ef280 {
struct ContextOwner_1403ef280;

struct ContextData_1403ef280 {
    uint8_t unk00[0xa8];
    void* unkA8;
};

ContextData_1403ef280* FUN_14006b1f0(void* owner);
void FUN_1403ef2e0(void* self, void* context, float value, uint8_t flag);

void FUN_1403ef280(void* self, float value, uint8_t flag)
{
    ContextData_1403ef280* context = FUN_14006b1f0(self);
    FUN_1403ef2e0(self, context->unkA8, value, flag);
}
}   // namespace f4m_1403ef280

// @f4 0x1403ef2d0
namespace f4m_1403ef2d0 {
struct Record_1403ef2d0
{
    unsigned __int64 field00, field08, field10, field18;
    void* object;
};

extern void FUN_1403ef2e0(void* context, void* object, float amount, bool enabled);

void FUN_1403ef2d0(void* context, const Record_1403ef2d0* record, float amount, bool enabled)
{
    FUN_1403ef2e0(context, record->object, amount, enabled);
}
}   // namespace f4m_1403ef2d0

// @f4 0x1403ef2e0
namespace f4m_1403ef2e0 {
struct Object_1403ef2e0 {
    uint8_t unk00[0x10];
    uint32_t flags;          
    uint8_t unk14[0xcc];
    void* unkE0;             
};

void* FUN_14013a360(void* handle);
void FUN_14013b870(void* object, Object_1403ef2e0* self, void* arg, float xmm3, uint8_t flag);

void FUN_1403ef2e0(Object_1403ef2e0* self, void* arg, float value, uint8_t flag)
{
    uint32_t flags = self->flags;
    uint32_t high = flags;
    uint8_t bit24 = (uint8_t)(high >> 24);
    if (bit24 & 1)
    {
        uint8_t bit23 = (uint8_t)(flags >> 23);
        if (!(bit23 & 1) || flag)
        {
            void* object = FUN_14013a360(self->unkE0);
            if (object)
                FUN_14013b870(object, self, arg, value, flag);
        }
    }
}
}   // namespace f4m_1403ef2e0
