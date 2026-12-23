// src/f4staging/f4blk_141c60000_3_f2_mnipoint3copy-nipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include "NiPoint3.h"
#include "NiRefObject.h"

// @f4 0x141c63110
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_141c63110 {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

class NiColorA
{
public:
    float r;
    float g;
    float b;
    float a;
};

namespace BSRandom
{
    float Float0To1();
    float Float(float fMin, float fMax);
    unsigned int UnsignedInt(unsigned int uiMax);
}

// the engine's 512-entry sine and cosine lookup tables and 2*pi
extern float DAT_145c09030[512];
extern float DAT_145c09830[512];
extern float DAT_14384bda8;
// global scale applied to every emitter's particle count
extern float DAT_143848f0c;
// the particle index AddParticle returns when the system is full
extern const unsigned short DAT_142e27500;

inline float NiFastSin(float fAngle)
{
    return DAT_145c09030[(int)(fAngle * (512.0f / DAT_14384bda8)) & 511];
}

inline float NiFastCos(float fAngle)
{
    return DAT_145c09830[(int)(fAngle * (512.0f / DAT_14384bda8)) & 511];
}

class NiObject : public NiRefObject
{
public:
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
};

// src: Gamebryo 2.6 NiParticle/_Deprecated/NiParticleInfo.h (NiParticleInfo field names)
struct NiParticleInfo
{
    NiPoint3 m_kVelocity;
    float m_fAge;
    float m_fLifeSpan;
    float m_fLastUpdate;
    unsigned short m_usGeneration;
    unsigned short m_usCode;
    short field_1c;
    unsigned short field_1e;
};

class NiParticlesData : public NiObject
{
public:
    unsigned char pad_0010[0x28];
    NiPoint3* m_pkVertex;
    NiColorA* m_pkColor;
    float* m_pfRadii;
    float* m_pfSizes;
    unsigned char pad_0058[0x18];
    unsigned char* m_pucTextureIndices;
    unsigned int m_uiSubTextureOffsetCount;
    unsigned char pad_007c[0x14];
};

class NiPSysData : public NiParticlesData
{
public:
    virtual unsigned short AddParticle();

    NiParticleInfo* m_pkParticleInfo;
};

class NiTransform
{
public:
    float m_Rotate[3][4];   // NiMatrix3: three rows padded to four floats
    NiPoint3 m_Translate;
    float m_fScale;
};

class NiParticleSystem
{
public:
    void InitializeNewParticle(unsigned short usNewParticle, NiPoint3* pkVerts);

    unsigned char pad_0000[0x70];
    NiTransform m_kWorld;
    unsigned char pad_00b0[0xb0];
    NiParticlesData* m_spModelData;
    unsigned char pad_0168[0x28];
    float fLODSizeScale;
};

class NiPSysModifier : public NiObject
{
public:
    virtual void Slot44();

    BSFixedString m_kName;
    unsigned int m_uiOrder;
    NiParticleSystem* m_pkTarget;
    bool m_bActive;
};

class NiPSysEmitter : public NiPSysModifier
{
public:
    virtual void EmitParticles(float fTime, unsigned int uiNumParticles, const float* pfAges);
    virtual void ComputeInitialPositionAndVelocity(NiPoint3& kPosition, NiPoint3& kVelocity);
    virtual float Slot47();
    virtual float Slot48();

    float fEmissionRemainder;
    float m_fSpeed;
    float m_fSpeedVar;
    float m_fDeclination;
    float m_fDeclinationVar;
    float m_fPlanarAngle;
    float m_fPlanarAngleVar;
    NiColorA m_kInitialColor;
    float m_fInitialRadius;
    float m_fRadiusVar;
    float m_fLifeSpan;
    float m_fLifeSpanVar;
    float m_fScale;
};

// src: PC_PDB_2019 0x141c63110; structure from the New Vegas twin NiPSysEmitter::EmitParticles;
// virtual name ComputeInitialPositionAndVelocity from Gamebryo 2.6 NiParticle/NiPSEmitter.cpp (NiPSEmitter::EmitParticles)
void NiPSysEmitter::EmitParticles(float fTime, unsigned int uiNumParticles, const float* pfAges)
{
    NiPSysData* pkData = static_cast<NiPSysData*>(m_pkTarget->m_spModelData);

    float* pfRadii = pkData->m_pfRadii;
    float* pfSizes = pkData->m_pfSizes;
    unsigned char* pucTextureIndex = pkData->m_pucTextureIndices;
    unsigned int uiSubTexCount = pkData->m_uiSubTextureOffsetCount;

    float fCountScale = Slot47();
    float fRadiusScale = Slot48();

    float fNumParticles = (float)uiNumParticles * DAT_143848f0c * fCountScale + fEmissionRemainder;
    unsigned int uiNewParticles = (unsigned int)fNumParticles;
    fEmissionRemainder = fNumParticles - (float)uiNewParticles;

    if (uiNewParticles == 0)
        return;

    NiPoint3* pkVertex = pkData->m_pkVertex;
    NiColorA* pkColor = pkData->m_pkColor;

    for (unsigned int ui = 0; ui < uiNewParticles; ui++)
    {
        float fAge = pfAges[ui];
        if (fAge <= 0.0f)
            fAge = 0.0f;

        float fLifeSpan = m_fLifeSpan + (BSRandom::Float0To1() - 0.5f) * m_fLifeSpanVar;
        if (fLifeSpan <= 0.0f)
            fLifeSpan = 1e-06f;
        if (fAge > fLifeSpan)
            continue;

        unsigned short usNewIndex = pkData->AddParticle();
        if (usNewIndex == DAT_142e27500)
            break;

        NiParticleInfo* pkNewParticle = &pkData->m_pkParticleInfo[usNewIndex];

        float fSpeed = m_fSpeed + (BSRandom::Float0To1() - 0.5f) * m_fSpeedVar;
        float fDec = m_fDeclination + BSRandom::Float(-1.0f, 1.0f) * m_fDeclinationVar;
        float fPlan = m_fPlanarAngle + BSRandom::Float(-1.0f, 1.0f) * m_fPlanarAngleVar;

        float fSinDec = NiFastSin(fDec);
        NiPoint3 kDir(fSinDec * NiFastCos(fPlan), fSinDec * NiFastSin(fPlan), NiFastCos(fDec));

        pkNewParticle->m_kVelocity = kDir * fSpeed;
        pkNewParticle->m_fAge = fAge;
        pkNewParticle->m_fLifeSpan = fLifeSpan;
        pkNewParticle->m_usGeneration = 0;
        pkNewParticle->field_1c = -1;

        pkVertex[usNewIndex] = m_pkTarget->m_kWorld.m_Translate;
        ComputeInitialPositionAndVelocity(pkVertex[usNewIndex], pkNewParticle->m_kVelocity);

        if (pkColor)
            pkColor[usNewIndex] = m_kInitialColor;

        if (pfRadii)
            pfRadii[usNewIndex] = (m_fInitialRadius + BSRandom::Float(-1.0f, 1.0f) * m_fRadiusVar) * m_fScale
                * m_pkTarget->fLODSizeScale * fRadiusScale;

        if (pfSizes)
            pfSizes[usNewIndex] = 1.0f;

        if (pucTextureIndex)
            pucTextureIndex[usNewIndex] = (unsigned char)BSRandom::UnsignedInt(uiSubTexCount);

        pkNewParticle->m_fLastUpdate = fTime - pkNewParticle->m_fAge;

        m_pkTarget->InitializeNewParticle(usNewIndex, pkVertex);
    }
}
}   // namespace f4m_141c63110
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
