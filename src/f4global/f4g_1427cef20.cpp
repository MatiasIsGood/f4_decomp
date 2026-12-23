#include "f4_common.h"
#include "Setting.h"

// Files this thread's allocations under one memory context for the scope and restores it on exit.
struct MemoryContextScope
{
    uint32_t uiPrevious;
    MemoryContextScope(uint32_t auiContext)
    {
        uiPrevious = DAT_146a8c9c0;
        DAT_146a8c9c0 = auiContext;
    }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }
};

void operator delete[](void* pMemory);

extern void* DAT_146721d28; // shadow-pass gate global

class BSLight;
class BSShader;
class BSGeometry;
class BSRenderPass;
class BSShaderAccumulator;
class BSMergeInstancedTriShape;

// src: PC_PDB_2019 class BSShaderMaterial (graphics fade factor at 0x80)
class BSShaderMaterial
{
public:
    char pad_0000[0x80];
    float fLODFade; // 0x80
};

// src: PC_PDB_2019 class BSShaderPropertyLightData (shadow accumulator flags at 0x4)
class BSShaderPropertyLightData
{
public:
    char pad_0000[0x4];
    uint32_t uiShadowAccumFlags; // 0x4
    char pad_0008[0x20];
};

// src: PC_PDB_2019 class BSFadeNode (light data at 0x140, current fade at 0x1a0)
class BSFadeNode
{
public:
    char pad_0000[0x11e];
    uint8_t ucRTTIFadeType; // 0x11e
    char pad_011f[0x21];
    BSShaderPropertyLightData kLightData; // 0x140
    char pad_0168[0x38];
    float fCurrentFade; // 0x1a0
};

// src: PC_PDB_2019 class BSEffectShaderData (pointer read at 0x20)
class BSEffectShaderData
{
public:
    char pad_0000[0x20];
    void* pPaletteTexture; // 0x20
};

// src: PC_PDB_2019 class BSShaderProperty field offsets and virtual slots used here, with nested RenderPassArray
class BSShaderProperty
{
public:
    class RenderPassArray
    {
    public:
        BSRenderPass* pPassList; // 0x0

        // src: PC_PDB_2019 BSShaderProperty::RenderPassArray::Add params
        BSRenderPass* Add(BSShader* apShader, BSShaderProperty* apShaderProperty, BSGeometry* apGeometry, uint32_t auiPassEnum,
            unsigned char aucNumLights, BSLight* apSceneLight, BSLight* apSceneLight1, BSLight* apSceneLight2, BSLight* apSceneLight3);
    };

    virtual void Unk00(); virtual void Unk01(); virtual void Unk02(); virtual void Unk03(); virtual void Unk04();
    virtual void Unk05(); virtual void Unk06(); virtual void Unk07(); virtual void Unk08(); virtual void Unk09();
    virtual void Unk10(); virtual void Unk11(); virtual void Unk12(); virtual void Unk13(); virtual void Unk14();
    virtual void Unk15(); virtual void Unk16(); virtual void Unk17(); virtual void Unk18(); virtual void Unk19();
    virtual void Unk20(); virtual void Unk21(); virtual void Unk22(); virtual void Unk23(); virtual void Unk24();
    virtual void Unk25(); virtual void Unk26(); virtual void Unk27(); virtual void Unk28(); virtual void Unk29();
    virtual void Unk30(); virtual void Unk31(); virtual void Unk32(); virtual void Unk33(); virtual void Unk34();
    virtual void Unk35(); virtual void Unk36(); virtual void Unk37(); virtual void Unk38(); virtual void Unk39();
    virtual void Unk40(); virtual void Unk41(); virtual void Unk42(); virtual void Unk43();
    virtual RenderPassArray* GetRenderPasses_ShadowMapOrMask(BSGeometry* apGeom, uint32_t auiRenderMode, BSShaderAccumulator* apAccumulator); // slot 44 (+0x160)
    virtual void Unk45(); virtual void Unk46(); virtual void Unk47(); virtual void Unk48(); virtual void Unk49();
    virtual void Unk50(); virtual void Unk51(); virtual void Unk52(); virtual void Unk53(); virtual void Unk54();
    virtual void Unk55(); virtual void Unk56(); virtual void Unk57(); virtual void Unk58(); virtual void Unk59();
    virtual void Unk60();
    virtual uint32_t DetermineUtilityShaderDecl() const; // slot 61 (+0x1e8)

    char pad_0008[0x20];                    // NiShadeProperty body
    float fAlpha;                          // 0x28
    int iLastRenderPassState;              // 0x2c
    uint64_t ulFlags;                      // 0x30
    RenderPassArray kRenderPassList;       // 0x38
    RenderPassArray kDebugRenderPassList;  // 0x40
    BSFadeNode* pFadeNode;                 // 0x48
    BSEffectShaderData* pEffectData;       // 0x50
    BSShaderMaterial* pMaterial;           // 0x58
};

// src: PC_PDB_2019 class BSLightingShaderProperty field offsets used here
class BSLightingShaderProperty : public BSShaderProperty
{
public:
    virtual RenderPassArray* GetRenderPasses_ShadowMapOrMask(BSGeometry* apGeom, uint32_t auiRenderMode, BSShaderAccumulator* apAccumulator);

    char pad_0060[0x30];                            // 0x60..0x90
    RenderPassArray kDepthMapRenderPassListA[3];    // 0x90
    BSRenderPass* pDepthRenderPass;                 // 0xa8
    RenderPassArray kForwardPassList;               // 0xb0
};

// src: PC_PDB_2019 class BSRenderPass offsets used here
class BSRenderPass
{
public:
    char* pCommandBuffer;      // 0x00
    char pad_0008[0x40];        // 0x08..0x48
    uint32_t uiPassEnum;       // 0x48
    uint8_t ucPassType;        // 0x4c
    char pad_004d[1];
    uint8_t ucShadowLightIndex; // 0x4e
};

// src: PC_PDB_2019 class NiAlphaProperty (m_uFlags at 0x28: bit 0 alpha blend, bit 9 alpha test)
class NiAlphaProperty
{
public:
    char pad_0000[0x28];
    uint16_t usFlags; // 0x28
};

// src: PC_PDB_2019 class BSGeometry offsets and virtual slots used here
// (NiAVObject::m_uFlags at 0x108, spProperties[0] at 0x130, ucType at 0x158, IsBSMergeInstancedTriShape slot 63 at +0x1f8)
class BSGeometry
{
public:
    virtual void Unk00(); virtual void Unk01(); virtual void Unk02(); virtual void Unk03(); virtual void Unk04();
    virtual void Unk05(); virtual void Unk06(); virtual void Unk07(); virtual void Unk08(); virtual void Unk09();
    virtual void Unk10(); virtual void Unk11(); virtual void Unk12(); virtual void Unk13(); virtual void Unk14();
    virtual void Unk15(); virtual void Unk16(); virtual void Unk17(); virtual void Unk18(); virtual void Unk19();
    virtual void Unk20(); virtual void Unk21(); virtual void Unk22(); virtual void Unk23(); virtual void Unk24();
    virtual void Unk25(); virtual void Unk26(); virtual void Unk27(); virtual void Unk28(); virtual void Unk29();
    virtual void Unk30(); virtual void Unk31(); virtual void Unk32(); virtual void Unk33(); virtual void Unk34();
    virtual void Unk35(); virtual void Unk36(); virtual void Unk37(); virtual void Unk38(); virtual void Unk39();
    virtual void Unk40(); virtual void Unk41(); virtual void Unk42(); virtual void Unk43(); virtual void Unk44();
    virtual void Unk45(); virtual void Unk46(); virtual void Unk47(); virtual void Unk48(); virtual void Unk49();
    virtual void Unk50(); virtual void Unk51(); virtual void Unk52(); virtual void Unk53(); virtual void Unk54();
    virtual void Unk55(); virtual void Unk56(); virtual void Unk57(); virtual void Unk58(); virtual void Unk59();
    virtual void Unk60(); virtual void Unk61(); virtual void Unk62();
    virtual BSMergeInstancedTriShape* IsBSMergeInstancedTriShape(); // slot 63 (+0x1f8)

    char pad_0008[0x100];          // 0x08..0x108
    union
    {
        uint64_t ulGeomFlags;      // 0x108
        struct
        {
            uint64_t ulLowBits : 12;
            uint64_t bFixedBound : 1; // bit 12 (0x1000)
        } kFlagBits;
    };
    char pad_0110[0x20];           // 0x110..0x130
    NiAlphaProperty* pAlphaProp;   // 0x130 (spProperties[0])
    char pad_0138[0x20];           // 0x138..0x158
    uint8_t ucType;                // 0x158
};

// src: PC_PDB_2019 class BSShaderAccumulator offsets used here
class BSShaderAccumulator
{
public:
    char pad_0000[0xb0];
    bool b1stPerson;             // 0xb0
    char pad_00b1[0x4cf];         // 0xb1..0x580
    uint32_t uiDepthPassIndex;   // 0x580
};

namespace BSGraphics
{
    struct Renderer
    {
        void CleanupCommandBuffer(char* pCmd);
    };
}
extern BSGraphics::Renderer DAT_1461e0900; // ?gRenderer@BSGraphics@@3VRenderer@1@A

class BSShader
{
};

class BSUtilityShader : public BSShader
{
public:
    void* CreateCommandBuffer(BSRenderPass* pPass);
};
extern BSUtilityShader* DAT_1467331b0;

// src: PC_PDB_2019 BSLightingShaderProperty::GetRenderPasses_ShadowMapOrMask
BSShaderProperty::RenderPassArray* BSLightingShaderProperty::GetRenderPasses_ShadowMapOrMask(BSGeometry* apGeom, uint32_t auiRenderMode,
    BSShaderAccumulator* apAccumulator)
{
    MemoryContextScope kMemoryContextScope(0x1c);

    bool bFixedBound = apGeom->kFlagBits.bFixedBound;
    uint8_t ucShadowLight = 3;
    if (bFixedBound)
        ucShadowLight = this->pFadeNode->ucRTTIFadeType;
    BSShaderMaterial* pMaterial = this->pMaterial;
    BSFadeNode* pFadeNode = this->pFadeNode;
    NiAlphaProperty* pAlphaProp = apGeom->pAlphaProp;
    if (!(pMaterial->fLODFade * pFadeNode->fCurrentFade >= 1.0f))
    {
        return nullptr;
    }
    uint64_t ulFlags = this->ulFlags;
    if (ulFlags & 0xc008004ULL)
    {
        return nullptr;
    }
    if (pAlphaProp && (pAlphaProp->usFlags & 1))
    {
        return nullptr;
    }
    if (((ulFlags >> 9) & 1ULL) == 0 && ((ulFlags & 0x400000000ULL) == 0 || auiRenderMode != 0x10))
    {
        if (auiRenderMode != 0xd)
        {
            return nullptr;
        }
    }
    if (auiRenderMode == 0xd)
    {
        BSShaderPropertyLightData* pLightData = this->pFadeNode ? &this->pFadeNode->kLightData : nullptr;
        if (!((pLightData && pLightData->uiShadowAccumFlags > 0) || apAccumulator->b1stPerson))
        {
            return nullptr;
        }
    }

    uint32_t uiLightIndex = apAccumulator->uiDepthPassIndex;
    BSRenderPass* pPass = kDepthMapRenderPassListA[uiLightIndex].pPassList;
    if (pPass)
    {
        uint32_t uiPassEnum = pPass->uiPassEnum;
        pPass->ucShadowLightIndex = ucShadowLight;
        uiPassEnum &= 0xfffe1fff;
        if (auiRenderMode == 0xd)
        {
            uiPassEnum |= 0x2000;
        }
        else
        {
            uiPassEnum |= 0x4000;
            if (auiRenderMode == 0xe || auiRenderMode == 0x10)
                uiPassEnum |= 0x8000;
            else if (auiRenderMode == 0x11)
                uiPassEnum |= 0x10000;
            if ((this->ulFlags & 0x400000000ULL) && DAT_146721d28)
                uiPassEnum |= 0x100;
            if (this->pEffectData && this->pEffectData->pPaletteTexture)
            {
                uiPassEnum |= 0x10000000;
                if (pPass->pCommandBuffer)
                {
                    DAT_1461e0900.CleanupCommandBuffer(pPass->pCommandBuffer);
                    delete[] pPass->pCommandBuffer;
                }
                pPass->pCommandBuffer = nullptr;
            }
        }
        if (this->ulFlags & 0x10000000000000ULL)
            pPass->ucPassType = 0x15;
        pPass->uiPassEnum = uiPassEnum;
    }
    else
    {
        uint32_t uiPassEnum;
        if (uiLightIndex != 0 && kDepthMapRenderPassListA[0].pPassList)
        {
            uiPassEnum = kDepthMapRenderPassListA[0].pPassList->uiPassEnum & 0xfffe7fff;
        }
        else
        {
            uiPassEnum = DetermineUtilityShaderDecl();
            if (apGeom->ucType == 0xf)
            {
                uiPassEnum |= 0x200040;
                if ((this->ulFlags & 0x200000000000000ULL) > 0)
                    uiPassEnum |= 0x80;
            }
            else if (apGeom->IsBSMergeInstancedTriShape())
            {
                uiPassEnum |= 0xa00000;
            }
            uiPassEnum |= (auiRenderMode == 0xd) ? 0x2000 : 0x4000;
            NiAlphaProperty* pGeomAlphaProp = apGeom->pAlphaProp;
            if (pGeomAlphaProp)
            {
                uint16_t usAlphaFlags = pGeomAlphaProp->usFlags;
                unsigned char ucShifted = (unsigned char)(usAlphaFlags >> 9);
                if (ucShifted & 1)
                    uiPassEnum |= 0x80;
            }
        }
        if (uiPassEnum != 0)
        {
            if (auiRenderMode == 0x10)
                uiPassEnum |= 0x8000;
            else if (auiRenderMode == 0x11)
                uiPassEnum |= 0x10000;
            if (this->pEffectData && this->pEffectData->pPaletteTexture)
                uiPassEnum |= 0x10000000;
            BSRenderPass* pNewPass = kDepthMapRenderPassListA[uiLightIndex].Add(DAT_1467331b0, this, apGeom, uiPassEnum, 0, nullptr,
                nullptr, nullptr, nullptr);
            if (pNewPass->pCommandBuffer)
            {
                DAT_1461e0900.CleanupCommandBuffer(pNewPass->pCommandBuffer);
                delete[] pNewPass->pCommandBuffer;
            }
            pNewPass->pCommandBuffer = (char*)DAT_1467331b0->CreateCommandBuffer(pNewPass);
            pNewPass->ucShadowLightIndex = ucShadowLight;
            if (this->ulFlags & 0x2000000000000000ULL)
                pNewPass->ucPassType = 0xb;
            else if (this->ulFlags & 0x10000000000000ULL)
                pNewPass->ucPassType = 0x15;
        }
    }
    return &kDepthMapRenderPassListA[uiLightIndex];
}
