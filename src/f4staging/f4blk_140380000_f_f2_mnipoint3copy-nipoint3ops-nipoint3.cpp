// src/f4staging/f4blk_140380000_f_f2_mnipoint3copy-nipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiTransform.h"
#include <math.h>
#include <xmmintrin.h>

// @f4 0x14038f8c0
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_14038f8c0 {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

extern float FUN_142936c7a(float);
extern float FUN_142936c80(float);
extern float DAT_1436e90f8;
extern const float DAT_142c846d4;

class BSParticleShaderCubeEmitter {
public:
    unsigned char emitterState[0xed0];
    __m128 kOcclusionWorldViewProj[4];
    NiPoint3 kCameraOffsetVector;
    NiPoint3 kOffsetVector;
    NiPoint3 kCompositeOffsetVector;
    NiPoint3 kFrameVelocityVector;
    NiPoint3 kWindVelocity;
    NiPoint3 kGravityVelocity;
    float fRotation;
    float fRotationVelocity;
    float fDensity;
};

class BSShaderProperty {
public:
    unsigned char shaderState[0x70];
    void ClearRenderPasses();
};

class BSEffectShaderProperty : public BSShaderProperty {
public:
    BSParticleShaderCubeEmitter *pEnvCubeEmitter;
};

class BSGeometry {
public:
    unsigned char geometryState[0x130];
    BSShaderProperty *spProperties[2];
};

class NiCamera {
public:
    unsigned char objectState[0x70];
    NiTransform m_kWorld;
};

class BGSShaderParticleGeometryData {
public:
    static void UpdateShaderGeometry(BSGeometry *apGeometry, NiCamera *apCamera, float afTime,
                                     float afCubeSize, float afDensity, float afWindMagnitude,
                                     float afWindAngle);
};

// src: PC_PDB_2019 0x14038f8c0
void BGSShaderParticleGeometryData::UpdateShaderGeometry(BSGeometry *apGeometry, NiCamera *apCamera,
                                                        float afTime, float afCubeSize, float afDensity,
                                                        float afWindMagnitude, float afWindAngle) {
    if (!apGeometry || !apCamera)
        return;
    BSEffectShaderProperty *property = static_cast<BSEffectShaderProperty *>(apGeometry->spProperties[1]);
    BSParticleShaderCubeEmitter *emitter = property->pEnvCubeEmitter;
    NiPoint3 velocity = emitter->kGravityVelocity + emitter->kWindVelocity;
    emitter->kFrameVelocityVector = velocity * DAT_142c846d4;
    NiPoint3 position = emitter->kOffsetVector + velocity * afTime;
    float initialRotation = emitter->fRotation;
    float spin = emitter->fRotationVelocity;
    position.x = fmodf(position.x + afCubeSize, afCubeSize);
    position.y = fmodf(position.y + afCubeSize, afCubeSize);
    position.z = fmodf(position.z + afCubeSize, afCubeSize);
    float turnPeriod = DAT_1436e90f8 * 360.0f;
    emitter->kOffsetVector = position;
    emitter->fRotation = fmodf(initialRotation + spin * afTime, turnPeriod);
    if (afWindAngle != -1.0f && afWindMagnitude != -1.0f) {
        float z = NiPoint3::ZERO.z;
        float y = FUN_142936c80(afWindAngle);
        float x = FUN_142936c7a(afWindAngle);
        emitter->kWindVelocity = NiPoint3(x, y, z) * afWindMagnitude;
    }
    const NiPoint3 &origin = apCamera->m_kWorld.m_Translate;
    NiPoint3 relative;
    relative.x = fmodf(position.x - origin.x, afCubeSize);
    relative.y = fmodf(position.y - origin.y, afCubeSize);
    relative.z = fmodf(position.z - origin.z, afCubeSize);
    emitter->kCompositeOffsetVector = relative;
    const NiPoint4 &axis = apCamera->m_kWorld.m_Rotate.m_pEntry[0];
    emitter->kCameraOffsetVector = NiPoint3(axis.v.x, axis.v.y, axis.v.z) * afCubeSize * 0.5f;
    if (ceilf(afDensity) != ceilf(emitter->fDensity))
        property->ClearRenderPasses();
    emitter->fDensity = afDensity < 40.0f ? afDensity : 40.0f;
}
}   // namespace f4m_14038f8c0
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
