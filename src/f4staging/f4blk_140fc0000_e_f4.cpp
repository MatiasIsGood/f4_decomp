// src/f4staging/f4blk_140fc0000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include <float.h>

// @f4 0x140fce030
namespace f4m_140fce030 {
extern "C" __declspec(thread) int DAT_146a8c9c0;
extern const NiPoint3 DAT_145c08da0;

inline NiPoint3& Assign(NiPoint3& arDst, const NiPoint3& arSrc)
{
    arDst.x = arSrc.x;
    arDst.y = arSrc.y;
    arDst.z = arSrc.z;
    return arDst;
}

class MemoryContextScope
{
public:
    explicit MemoryContextScope(int context) : previous(DAT_146a8c9c0)
    {
        DAT_146a8c9c0 = context;
    }

    ~MemoryContextScope()
    {
        DAT_146a8c9c0 = previous;
    }

private:
    int previous;
};

class BSHandleRefObject : public NiRefObject
{
public:
    void DecRefCount()
    {
        if (((_InterlockedExchangeAdd(reinterpret_cast<long*>(&m_uiRefCount), -1) - 1) & 0x3ff) == 0)
            DeleteThis();
    }
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    virtual void Revert(BGSLoadFormBuffer* apLoadGameBuffer);

private:
    char referenceData[0xe0];
};

template <class T>
class NiPointer
{
public:
    void Reset()
    {
        T* object = m_pObject;
        if (object)
        {
            m_pObject = nullptr;
            object->DecRefCount();
        }
    }

private:
    T* m_pObject;
};

class NiLight : public NiRefObject {};

class ActorCause
{
public:
    void DecRefCount();
};

class NiTransform
{
public:
    void MakeIdentity();

private:
    float rotation[3][3];
    NiPoint3 translation;
    float scale;
};

class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();
    long refCount;
};

class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);
    BGSObjectInstance& operator=(const BGSObjectInstance& source);
    ~BGSObjectInstance()
    {
        TBO_InstanceData* instance = pInstanceData;
        if (instance && _InterlockedDecrement(&instance->refCount) == 0)
            delete instance;
    }

private:
    TESForm* pObject;
    TBO_InstanceData* pInstanceData;
};

class TESObjectWEAP;
template <class T>
class BGSObjectInstanceT : public BGSObjectInstance
{
public:
    BGSObjectInstanceT(TESForm* apObject, TBO_InstanceData* apInstanceData)
        : BGSObjectInstance(apObject, apInstanceData) {}
};

template <class T>
struct BSPointerHandle
{
    uint32_t handle;
};

extern "C" const BSPointerHandle<TESObjectREFR> DAT_1438cce04;

class BSMagicShaderParticles
{
public:
    ~BSMagicShaderParticles();

    static void operator delete(void* memory)
    {
        MemoryManager::Instance().Deallocate(memory, false);
    }
};

class BGSExplosion;
class MagicItem;
class EffectSetting;
class NiAVObject;
class TESAmmo;

namespace MagicSystem
{
    enum CastingSource { kOther = 4 };
}

class Projectile : public TESObjectREFR
{
public:
    virtual void Revert(BGSLoadFormBuffer* apLoadGameBuffer);
    void RemoveImpacts();

private:
    char impactData[0x20];
    NiTransform kFollowOffset;
    char followData[0x14];
    NiPointer<TESObjectREFR> spDroppedRefr;
    NiPoint3 MovementDirection;
    NiPoint3 Velocity;
    NiPointer<NiLight> spLight;
    NiPointer<ActorCause> spActorCause;
    BSPointerHandle<TESObjectREFR> hShooter;
    BSPointerHandle<TESObjectREFR> hDesiredTarget;
    char soundHandles[0x10];
    BGSExplosion* pExplosion;
    MagicItem* pSpell;
    MagicSystem::CastingSource eCastingSource;
    EffectSetting* pAVEffect;
    char projectileArt[0x18];
    BSMagicShaderParticles* pParticles;
    char targetLimb[0x10];
    NiAVObject* pClonePoolKey;
    float fPower;
    float fSpeedMult;
    float fRange;
    float fAge;
    float fDamage;
    float fAlpha;
    float fExplosionTimer;
    float fBlinkTimer;
    BGSObjectInstanceT<TESObjectWEAP> WeaponSource;
    TESAmmo* pAmmoSource;
    char equipIndex[4];
    float fDistanceMoved;
    float fMovementDelta;
    float fScale;
    uint64_t uiFlags;
};

// src: PC_PDB_2019 0x140fce030
void Projectile::Revert(BGSLoadFormBuffer* apLoadGameBuffer)
{
    MemoryContextScope context(0x6a);

    TESObjectREFR::Revert(apLoadGameBuffer);
    RemoveImpacts();

    fPower = 1.0f;
    fSpeedMult = 1.0f;
    fRange = 0.0f;
    fAlpha = 1.0f;
    uiFlags = 0;
    fAge = 0.0f;
    fDamage = 0.0f;
    fDistanceMoved = 0.0f;
    Velocity.x = DAT_145c08da0.x;
    Velocity.y = DAT_145c08da0.y;
    Velocity.z = DAT_145c08da0.z;
    Assign(MovementDirection, Velocity);

    WeaponSource = BGSObjectInstanceT<TESObjectWEAP>(nullptr, nullptr);
    pAmmoSource = nullptr;
    hShooter = DAT_1438cce04;
    hDesiredTarget = DAT_1438cce04;
    spLight.Reset();
    spActorCause.Reset();

    fExplosionTimer = FLT_MAX;
    fBlinkTimer = 0.0f;
    kFollowOffset.MakeIdentity();

    pSpell = nullptr;
    eCastingSource = MagicSystem::kOther;
    pExplosion = nullptr;
    pAVEffect = nullptr;
    if (pParticles)
    {
        delete pParticles;
        pParticles = nullptr;
    }

    fScale = 1.0f;
    spDroppedRefr.Reset();
    pClonePoolKey = nullptr;
}
}   // namespace f4m_140fce030
