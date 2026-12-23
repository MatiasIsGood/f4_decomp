// src/f4staging/f4blk_140260000_b_f4_mnipoint3copy-nipoint3ops-nipoint3-nipoint4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT4_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include "NiPoint4.h"
#include "NiPointer.h"
#include "NiRefObject.h"
#include <new>

// @f4 0x14026bb10
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT4_SPECIAL_MEMBERS")
namespace f4m_14026bb10 {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT4_SPECIAL_MEMBERS


class TESObjectCELL;
class NiAVObject : public NiRefObject {
};

class PlayerCharacter {
public:
    const NiPoint3& GetLastKnownGoodPosition() const {
        return LastKnownGoodPosition;
    }

protected:
    unsigned char pad_0000[0x700];
    NiPoint3A LastKnownGoodPosition;
};

extern NiPointer<PlayerCharacter> pPlayer;

class NiQuaternion {
public:
    NiQuaternion(float fW, float fX, float fY, float fZ);

    float m_fW;
    float m_fX;
    float m_fY;
    float m_fZ;
};

namespace BSRandom {
    float FloatNeg1To1();
}

struct FlexExtAsset {
    float* mParticles;
    int mNumParticles;
};

struct FlexParams {
    int mNumIterations;
    float mGravity[3];
    float mRadius;
    unsigned char pad_0014[0x134];
};

template <class T, class Allocator>
class BSTArray : protected Allocator, public BSTArrayBase {
public:
    uint32_t Add(const T& arItem) {
        BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
        uint32_t uiIndex = AddUninitialized(kFunctor, this->capacity, sizeof(T));
        if (uiIndex != 0xffffffffu) {
            T* pSlot = static_cast<T*>(this->data) + uiIndex;
            new (pSlot) T(arItem);
        }
        return uiIndex;
    }
};

namespace NVFlex {

struct Quaternion {
    Quaternion() {}
    Quaternion(const Quaternion& arOther)
        : x(arOther.x), y(arOther.y), z(arOther.z), w(arOther.w) {}
    Quaternion(float fX, float fY, float fZ, float fW)
        : x(fX), y(fY), z(fZ), w(fW) {}

    float x;
    float y;
    float z;
    float w;
};

struct DebrisTemplate {
    char* path;
    FlexExtAsset* asset;
    float scale;
    float frequency;
    float normalVelocity;
    float randomVelocity;
    float lifetime;
};

class DebrisRenderer : public NiRefObject {
public:
    NiPointer<NiAVObject> AddDebris(
        TESObjectCELL* apCell,
        const NiPoint3& arPosition,
        const NiQuaternion& arRotation,
        const DebrisTemplate& arTemplate);
};

Quaternion RandomQRotation();
NiPoint3 Rotate(const Quaternion& arQuat, const NiPoint3& arVec);
void expandPredictedAabb(
    NiPoint3& arLower,
    NiPoint3& arUpper,
    float afRadius,
    const NiPoint3& arPos,
    const NiPoint3& arVel,
    float afDt);

class Simulation {
public:
    struct Instance {
        Quaternion rotation;
        NiPoint3 translation;
        int group;
        int particleOffset;
        int sleepCounter;
        float lifetime;
        NiPointer<NiAVObject> node;
        DebrisTemplate* debris;
    };

    bool addRigid(
        TESObjectCELL* apCell,
        const NiPoint3& arPosition,
        const NiPoint3& arVelocity,
        const NiPoint3&,
        DebrisTemplate* apDebris);

private:
    void* solver;
    void* container;
    FlexParams parameters;
    unsigned char pad_0158[0x3c];
    float maxTimeStep;
    unsigned char pad_0198[0x188];
    BSTArray<Instance, BSTArrayHeapAllocator> instances;
    int groupCounter;
    NiPoint4* positions;
    int* phases;
    NiPoint3* velocities;
    int* activeIndices;
    int numActive;
    float killRadius;
    int maxNeighbors;
    int maxParticles;
    NiPointer<DebrisRenderer> renderer;
    unsigned char pad_0378[0x3c0];
public:
    NiPoint3* simLower;
    NiPoint3* simUpper;
};

// @f4-second-body 0x1402704e0
// src: PC_PDB_2019 0x1402704e0
// NVFlex::Rotate lives in the same object file (Simulation.obj) as addRigid. With its body in the unit the
// compiler knows the return slot does not escape, which is what the game's code for addRigid shows.
NiPoint3 Rotate(const Quaternion& arQuat, const NiPoint3& arVec)
{
    NiPoint3 kAxis(arQuat.x, arQuat.y, arQuat.z);
    return arVec * (2.0f * arQuat.w * arQuat.w - 1.0f)
        + kAxis.Cross(arVec) * arQuat.w * 2.0f
        + kAxis * kAxis.Dot(arVec) * 2.0f;
}


// src: PC_PDB_2019 0x14026bb10
bool Simulation::addRigid(
    TESObjectCELL* apCell,
    const NiPoint3& arPosition,
    const NiPoint3& arVelocity,
    const NiPoint3&,
    DebrisTemplate* apDebris)
{
    NiPoint3 kToPlayer = arPosition - pPlayer->GetLastKnownGoodPosition();
    if (kToPlayer.Dot(kToPlayer) > killRadius * killRadius) {
        return false;
    }

    if (numActive + apDebris->asset->mNumParticles < maxParticles) {
        Instance kInstance;
        kInstance.particleOffset = numActive;
        kInstance.group = groupCounter++;

        Quaternion kQuat = RandomQRotation();
        NiPoint3 kOmega = NiPoint3(
            BSRandom::FloatNeg1To1(),
            BSRandom::FloatNeg1To1(),
            BSRandom::FloatNeg1To1()) * 100.0f;

        for (int i = 0; i < apDebris->asset->mNumParticles; ++i) {
            float fX = apDebris->asset->mParticles[i * 4 + 0];
            float fY = apDebris->asset->mParticles[i * 4 + 1];
            float fZ = apDebris->asset->mParticles[i * 4 + 2];
            NiPoint3 kRotated = Rotate(kQuat, NiPoint3(fX, fY, fZ));
            NiPoint3 kVel = arVelocity + kOmega.Cross(kRotated);
            NiPoint3 kWorldPos = arPosition + kRotated;

            NiPoint4 kPos;
            kPos.Set(kWorldPos.x, kWorldPos.y, kWorldPos.z, 1.0f);
            positions[numActive + i] = kPos;
            velocities[numActive + i] = kVel;
            phases[numActive + i] = kInstance.group;

            expandPredictedAabb(
                *simLower,
                *simUpper,
                parameters.mRadius,
                kWorldPos,
                kVel,
                maxTimeStep);
        }

        kInstance.translation = arPosition;
        kInstance.lifetime = apDebris->lifetime;
        kInstance.rotation = kQuat;
        numActive += apDebris->asset->mNumParticles;
        kInstance.sleepCounter = 0;
        kInstance.debris = apDebris;

        NiQuaternion kNiQuat(kQuat.w, kQuat.x, kQuat.y, kQuat.z);
        kInstance.node = renderer->AddDebris(
            apCell,
            arPosition,
            kNiQuat,
            *apDebris);

        instances.Add(kInstance);
        return true;
    }

    return false;
}

}
}   // namespace f4m_14026bb10
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT4_SPECIAL_MEMBERS")
