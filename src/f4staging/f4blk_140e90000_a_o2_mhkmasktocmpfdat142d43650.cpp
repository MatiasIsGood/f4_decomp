// src/f4staging/f4blk_140e90000_a_o2_mhkmasktocmpfdat142d43650.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_MASKTOCMP_F DAT_142d43650
#include "f4_common.h"
#include "hkPlanarPrelude.h"
extern "C" __declspec(align(16)) const int DAT_142d43650[16 * 4];

// @f4 0x140e9a370
#pragma push_macro("HK_MASKTOCMP_F")
namespace f4m_140e9a370 {

#define HK_MASKTOCMP_F DAT_142d43650

struct hknpBodyIdBaseDiscriminant;
struct hknpBodyId : hkHandle<hkUint32, 0x7fffffff, hknpBodyIdBaseDiscriminant> {};

class hknpBody {
public:
    hkTransformf m_transform;
    hkUint32 m_flags;
    hkUint32 m_collisionFilterInfo;
    unsigned char m_remainingBodyState[0x48];
};

class hknpWorld;
class hknpMotionManager;
class hknpBodyManager {
public:
    hknpWorld* m_world;
    hknpMotionManager* m_motionManager;
    hkArray<hknpBody> m_bodies;
};

class hknpThreadSafetyCheck {
public:
    void acquireReadAccess();
    void releaseReadAccess();
};

class hknpWorld : public hkReferencedObject {
public:
    const hknpBody& getBody(const hknpBodyId& bodyId) const
    {
        const ReadAccess access(m_threadSafetyCheck);
        return m_bodyManager.m_bodies[bodyId.value()];
    }

private:
    class ReadAccess {
    public:
        explicit ReadAccess(hknpThreadSafetyCheck& check) : m_check(check) { m_check.acquireReadAccess(); }
        ~ReadAccess() { m_check.releaseReadAccess(); }

    private:
        hknpThreadSafetyCheck& m_check;
    };

    hknpBodyManager m_bodyManager;
    hkUint8 m_simulationState[0x660];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;
};

class hknpBSWorld : public hknpWorld {};

class bhkWorld {
public:
    char beforeWorldNP[0x60];
    hkRefPtr<hknpBSWorld> spWorldNP;
};

class TESObjectCELL {
public:
    bhkWorld* GetHavokWorld();
};

class TESObjectREFR {
protected:
    virtual bool ProcessInWater(hknpBodyId bodyId, float waterHeight, float deltaTime);

    char beforeParentCell[0xb8 - sizeof(void*)];
    TESObjectCELL* pParentCell;
};

class Actor : public TESObjectREFR {
public:
    virtual bool ProcessInWater(hknpBodyId bodyId, float waterHeight, float deltaTime);
};

class PlayerCamera {
public:
    char beforeCameraBodyId[0x148];
    hknpBodyId CameraBodyId;
};

class TESWaterSystem {
public:
    void SetUnderwaterVariables(bool underwater, float waterHeight);
};

extern "C" PlayerCamera* DAT_1458ceb28;
extern "C" TESWaterSystem* DAT_1458d0ab0;
extern "C" const float DAT_143795a40;
extern "C" const float DAT_142c48d68;

class PlayerCharacter : public Actor {
public:
    virtual bool ProcessInWater(hknpBodyId bodyId, float waterHeight, float deltaTime);
};

// src: PC_PDB_2019 0x140e9a370
bool PlayerCharacter::ProcessInWater(hknpBodyId bodyId, float waterHeight, float deltaTime)
{
    enum { kLayerMask = 0x7f, kCameraWaterLayer = 0x24 };
    const hknpWorld* world = pParentCell->GetHavokWorld()->spWorldNP.operator->();
    if ((world->getBody(bodyId).m_collisionFilterInfo & kLayerMask) == kCameraWaterLayer) {
        const hknpBodyId cameraBodyId = DAT_1458ceb28->CameraBodyId;
        if (cameraBodyId.isValid()) {
            const hknpBody& cameraBody = world->getBody(cameraBodyId);
            TESWaterSystem* waterSystem = DAT_1458d0ab0;
            const float cameraHeight = cameraBody.m_transform.getTranslation().getComponent(2).getReal();
            const bool underwater = waterHeight > cameraHeight;
            if (underwater) {
                waterSystem->SetUnderwaterVariables(true, DAT_143795a40 * waterHeight);
            } else {
                waterSystem->SetUnderwaterVariables(false, DAT_142c48d68);
            }
            return underwater;
        }
        return false;
    }
    return Actor::ProcessInWater(bodyId, waterHeight, deltaTime);
}
}   // namespace f4m_140e9a370
#pragma pop_macro("HK_MASKTOCMP_F")
