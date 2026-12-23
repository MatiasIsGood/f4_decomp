// src/f4staging/f4blk_140730000_7_o2_mbstarrayheap.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray_inst.h"
#include "Setting.h"
#include "TESForm.h"

// @f4 0x140737300
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace f4m_140737300 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

class BSGeometry;
class NiCamera;

class Sky
{
public:
    static Sky* GetInstance();
    unsigned char pad000[0x31c];
    float fWindSpeed;
    float fWindAngle;
    unsigned char pad324[0x70];
    unsigned int uiFlags;
};

extern SettingT<GameSettingCollection> fPrecipWindMult;

// Partial layout of the camera source used by the effect.
struct CameraState
{
    unsigned char pad000[0x140];
    NiCamera* pCamera;
};
extern "C" CameraState* DAT_145aa4358;

class BGSShaderParticleGeometryData : public TESForm
{
public:
    static void UpdateShaderGeometry(BSGeometry* geometry, NiCamera* camera, float timeDelta,
        float particleCount, float alpha, float windSpeed, float windAngle);

    enum ValueIndex { kParticleCount = 10, kAlpha = 11 };
    const SETTING_VALUE& GetValue(ValueIndex index) const
    {
        return static_cast<const SETTING_VALUE*>(values.QBuffer())[index];
    }
    BSTArray<SETTING_VALUE, BSTArrayHeapAllocator> values;
};

template<class T> class NiPointer
{
public:
    operator T*() const { return m_pObject; }
    T* m_pObject;
};

class BSTempEffect
{
public:
    virtual ~BSTempEffect();
    unsigned char pad008[0x28];
};

class BSTempEffectSPG : public BSTempEffect
{
public:
    virtual bool Update(float afTimeDelta);
protected:
    void KeepVisible();
    BGSShaderParticleGeometryData* pSPGData;
    NiPointer<BSGeometry> spGeometry;
    float fTotalFadeTime;
    float fFadeTime;
    bool bFadeIn;
};

// src: PC_PDB_2019 0x140737300
bool BSTempEffectSPG::Update(float afTimeDelta)
{
    // Q14: Carry the update result across the geometry call.
    bool visible = true;
    float alpha = 1.0f;
    if (!(fFadeTime >= fTotalFadeTime))
    {
        fFadeTime += afTimeDelta;
        alpha = fFadeTime / fTotalFadeTime;
        if (!bFadeIn)
            alpha = 1.0f - alpha;
    }

    alpha *= pSPGData->GetValue(BGSShaderParticleGeometryData::kAlpha).f;
    if (alpha > 0.0f)
    {
        KeepVisible();
        float windSpeed = -1.0f;
        float windAngle = -1.0f;
        if ((Sky::GetInstance()->uiFlags & 0x100000) > 0)
        {
            windSpeed = fPrecipWindMult.uValue.f * Sky::GetInstance()->fWindSpeed;
            windAngle = Sky::GetInstance()->fWindAngle;
        }

        BGSShaderParticleGeometryData::UpdateShaderGeometry(spGeometry, DAT_145aa4358->pCamera,
            afTimeDelta, static_cast<float>(pSPGData->GetValue(BGSShaderParticleGeometryData::kParticleCount).u),
            alpha, windSpeed, windAngle);
    }
    else
        visible = false;
    return visible;
}
}   // namespace f4m_140737300
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
