// src/f4staging/f4blk_140c70000_d_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <intrin.h>
#include <math.h>

// @f4 0x140c7ded0
namespace f4m_140c7ded0 {
class BGSEquipSlot;
class TESObjectWEAP;
class NiUpdateData;

namespace MagicSystem
{
    enum CastingSource { LEFT_HAND, RIGHT_HAND, OTHER, INSTANT };
}

class BGSEquipIndex
{
public:
    uint32_t uiIndex;
};

class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();
    uint32_t uiRefCount;
};

template <class T>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer()
    {
        T* p = pPtr; if (p && _InterlockedDecrement((long*)&p->uiRefCount) == 0) delete p;
    }
    T* pPtr;
};

template <class T>
class BGSObjectInstanceT
{
public:
    T* pObject;
    BSTSmartPointer<TBO_InstanceData> spInstanceData;
};

class NiUpdateData
{
public:
    NiUpdateData() : fTime(0.0f), pCamera(0), uiFlags(0), uiRenderObjects(0) {}
    float fTime;
    void* pCamera;
    uint64_t uiFlags;
    uint32_t uiRenderObjects;
};

class NiTransform
{
public:
    float m_Rotate[12];
    NiPoint3 m_Translate;
    float m_fScale;
};

class NiBound
{
public:
    NiPoint3 m_kCenter;
    float m_fRadius;
};

class NiAVObject
{
public:
    void Update(NiUpdateData& arData);
    uint8_t pad000[0x70];
    NiTransform m_kWorld;
    NiBound m_kWorldBound;
};

class ActorMagicCaster
{
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04(); virtual void v05();
    virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21();
    virtual MagicSystem::CastingSource GetCastingSource() const;
};

class TESObjectREFR
{
public:
    BGSEquipIndex GetEquipIndex(const BGSEquipSlot* apSlot) const;
};

class Actor : public TESObjectREFR
{
public:
    const BGSEquipSlot* GetMagicEquipSlot(MagicSystem::CastingSource aeSource) const;
    BGSObjectInstanceT<TESObjectWEAP> GetCurrentWeapon(BGSEquipIndex aEquipIndex) const;
};

extern const float DAT_142c48d68;

static inline float GetDistance(const NiPoint3& arA, const NiPoint3& arB)
{
    float fX = arA.x - arB.x; float fY = arA.y - arB.y; float fZ = arA.z - arB.z;
    return sqrtf(fX * fX + fY * fY + fZ * fZ);
}

class ReferenceEffectController
{
public:
    virtual ~ReferenceEffectController();
};

class WeaponEnchantmentController : public ReferenceEffectController
{
public:
    virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04(); virtual void v05();
    virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14();
    virtual NiAVObject* GetAttachRoot();
    virtual float GetParticleAttachExtent();

    ActorMagicCaster* pCaster;
    Actor* pTarget;
};

// Built with /fp:fast (one of the pack's accepted flag sets): plain sqrtf of the scalar sum then emits sqrtps.
// src: PC_PDB_2019 0x140c7ded0
float WeaponEnchantmentController::GetParticleAttachExtent()
{
    MagicSystem::CastingSource eSource = pCaster->GetCastingSource();
    Actor* pActor = pTarget;
    if (pActor->GetCurrentWeapon(pActor->GetEquipIndex(pActor->GetMagicEquipSlot(eSource))).pObject)
    {
        NiAVObject* pRoot = GetAttachRoot();
        if (pRoot)
        {
            if (pRoot->m_kWorldBound.m_fRadius <= 0.0f)
            {
                NiUpdateData data;
                pRoot->Update(data);
            }
            return GetDistance(pRoot->m_kWorldBound.m_kCenter, pRoot->m_kWorld.m_Translate) + pRoot->m_kWorldBound.m_fRadius;
        }
    }
    return DAT_142c48d68;
}
}   // namespace f4m_140c7ded0
