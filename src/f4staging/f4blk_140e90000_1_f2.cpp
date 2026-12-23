// src/f4staging/f4blk_140e90000_1_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <xmmintrin.h>
#include <math.h>

// @f4 0x140e91510
namespace f4m_140e91510 {
class NiRTTI;
class NiCamera;

class NiUpdateData
{
public:
    float fTime;
    NiCamera* pCamera;
    unsigned int Flags;
    unsigned int RenderObjects;
    unsigned int FadeNodeDepth;
};

class NiObject
{
public:
    virtual ~NiObject();

    static NiObject* DynamicCast(const NiRTTI* pkRTTI, const NiObject* pkObject);
};

class NiPoint3A
{
public:
    union
    {
        struct
        {
            float x;
            float y;
            float z;
        };
        __m128 m_quad;
    };
};

class NiAVObject : public NiObject
{
public:
    char unk08[0xa0 - 0x08];
    NiPoint3 worldTranslate;   // 0xa0
};

class PlayerCharacter
{
public:
    char unk00[0xd0];
    NiPoint3A location;   // 0xd0
};

class GameStateObject
{
public:
    char unk00[0xc5];
    bool bFlagC5;   // 0xc5
    bool bFlagC6;   // 0xc6
};

class NiTimeController : public NiObject
{
public:
    char unk08[0x38 - 0x08];
    NiObject* m_pTarget;   // 0x38
    char unk40[0x48 - 0x40];
};

typedef void (*PlayerDistanceCallback)(NiAVObject* pObject, unsigned int uiIndex, bool bInside);

class BSPlayerDistanceCheckController : public NiTimeController
{
public:
    virtual void Update(NiUpdateData& __formal);

    float fCheckDistance[2];             // 0x48
    float fLastDistance;                 // 0x50
    PlayerDistanceCallback pfnCallback;  // 0x58
};

extern PlayerCharacter* DAT_145aa4388;
extern GameStateObject* DAT_145aa4288;
extern const NiRTTI DAT_145c08f38;
extern const __m128 DAT_142c4a520;

// src: PC_PDB_2019 0x140e91510
void BSPlayerDistanceCheckController::Update(NiUpdateData& __formal)
{
    if (pfnCallback && DAT_145aa4388 && DAT_145aa4288 && !DAT_145aa4288->bFlagC5 && !DAT_145aa4288->bFlagC6)
    {
        NiAVObject* pObject = static_cast<NiAVObject*>(NiObject::DynamicCast(&DAT_145c08f38, m_pTarget));
        if (pObject)
        {
            NiPoint3A objectPos;
            objectPos.x = pObject->worldTranslate.x;
            objectPos.y = pObject->worldTranslate.y;
            objectPos.z = pObject->worldTranslate.z;

            __m128 delta = _mm_sub_ps(DAT_145aa4388->location.m_quad, objectPos.m_quad);
            delta = _mm_mul_ps(delta, delta);
            __m128 zy = _mm_shuffle_ps(delta, delta, _MM_SHUFFLE(1, 2, 1, 2));
            delta = _mm_add_ss(delta, zy);
            zy = _mm_shuffle_ps(zy, zy, _MM_SHUFFLE(1, 1, 1, 1));
            delta = _mm_add_ss(delta, zy);
            __m128 length = _mm_sqrt_ps(_mm_shuffle_ps(delta, delta, _MM_SHUFFLE(0, 0, 0, 0)));
            const float fDistance = _mm_cvtss_f32(_mm_and_ps(_mm_cmpneq_ps(DAT_142c4a520, length), length));

            if (fLastDistance > -1.0f)
            {
                for (int i = 0; i < 2; ++i)
                {
                    const float fCheck = fCheckDistance[(unsigned int)i > 1 ? 1u : (unsigned int)i];
                    if (fLastDistance > fCheck && fDistance < fCheck)
                    {
                        pfnCallback(pObject, i, true);
                    }
                    else if (fLastDistance <= fCheck && fDistance > fCheck)
                    {
                        pfnCallback(pObject, i, false);
                    }
                }
            }
            fLastDistance = fDistance;
        }
    }
}
}   // namespace f4m_140e91510

// @f4 0x140e91af0
namespace f4m_140e91af0 {
extern float DAT_1458d08b4;  // the current game time

// src: reasoned layout. The object whose scale is driven (the scale at +0x6C, NiAVObject's local scale).
struct ScaledObject {
    float unk00;
    float unk04;
    float unk08;
    float unk0C;
    float unk10;
    float unk14;
    float unk18;
    float unk1C;
    float unk20;
    float unk24;
    float unk28;
    float unk2C;
    float unk30;
    float unk34;
    float unk38;
    float unk3C;
    float unk40;
    float unk44;
    float unk48;
    float unk4C;
    float unk50;
    float unk54;
    float unk58;
    float unk5C;
    float unk60;
    float unk64;
    float unk68;
    float scale;  // 6C
};

// src: RTTI (.?AVBSSimpleScaleController@@); fields from this function
class BSSimpleScaleController {
public:
    virtual ~BSSimpleScaleController();

    void* unk08;
    void* unk10;
    void* unk18;
    float unk20;
    float startTime;       // 24
    float lastUpdate;      // 28
    float unk2C;
    void* unk30;
    ScaledObject* target;  // 38
    void* unk40;
    float startScale;      // 48
    float endScale;        // 4C
    float endTime;         // 50
};

// src: RTTI (slot 42 of BSSimpleScaleController's vtable) and a reasoned name. Until its end time, scales the target
// linearly from the start scale to the end scale.
void Update(BSSimpleScaleController* controller)
{
    ScaledObject* target = controller->target;
    controller->lastUpdate = DAT_1458d08b4;
    if (!target) {
        return;
    }
    float now = DAT_1458d08b4;
    if (now > controller->endTime) {
        return;
    }
    if (controller->endTime == controller->startTime) {
        target->scale = fabsf(controller->endScale);
    } else {
        float t = (now - controller->startTime) / (controller->endTime - controller->startTime);
        target->scale = fabsf(t * (controller->endScale - controller->startScale) + controller->startScale);
    }
}
}   // namespace f4m_140e91af0
