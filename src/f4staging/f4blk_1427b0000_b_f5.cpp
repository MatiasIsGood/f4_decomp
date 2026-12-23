// src/f4staging/f4blk_1427b0000_b_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiRefObject.h"
#include "BSNonReentrantSpinLock.h"
#include <math.h>

// @f4 0x1427bbd90
namespace f4m_1427bbd90 {
class BSShader;
class BSGeometry;
class BSLight;
class BSRenderPass;
class BSShaderProperty;
class BSFadeNode;
class BSShaderMaterial;
class BSEffectShaderData;

// src: PC_PDB_2019 0x1427bbd90
// BSUtilityShader::pInstance (src: PDB 1.10.155): the utility shader singleton's instance pointer, used here as its BSShader base; the shared map does not name it
extern BSShader* DAT_1467331b0;

namespace BSGraphics
{
    // src: PDB 1.10.155 (class Texture, the byte at 0x3d used here, the rest a gap named by its offset; the size, 0x40)
    class Texture
    {
    public:
        uint8_t unknown000[0x3d];
        unsigned char unknown03d;   // 0x3d
    };

    // src: PDB 1.10.155 (class Renderer, GetTextureDimensions with its parameters)
    class Renderer
    {
    public:
        void GetTextureDimensions(Texture* apTexture, unsigned int& aruiWidth, unsigned int& aruiHeight);
    };
}

// BSGraphics::gRenderer (src: PDB 1.10.155): the renderer; the shared map does not name it, so it is read through its placeholder
extern BSGraphics::Renderer DAT_1461e0900;

// src: PDB 1.10.155 (class NiTexture, pRendererTexture at 0x38)
class NiTexture : public NiRefObject
{
public:
    uint8_t unknown010[0x28];
    BSGraphics::Texture* pRendererTexture;   // 0x38
};

// src: PDB 1.10.155 (class template NiPointer, the counted pointer over the base's IncRefCount and DecRefCount)
template <class T>
class NiPointer
{
public:
    NiPointer(T* pPointer) : m_pObject(pPointer) { if (pPointer) pPointer->IncRefCount(); }
    NiPointer& operator=(T* pPointer)
    {
        if (m_pObject != pPointer)
        {
            T* pOldObject = m_pObject;
            if (pPointer) pPointer->IncRefCount();
            m_pObject = pPointer;
            if (pOldObject) pOldObject->DecRefCount();
        }
        return *this;
    }
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

private:
    T* m_pObject;
};

// src: PDB 1.10.155 (class BSShaderPropertyLightData, the members and the two light-count methods used here; the size, 0x28)
class BSShaderPropertyLightData
{
public:
    unsigned int uiLightListFence;      // 0x0
    unsigned int uiShadowAccumFlags;    // 0x4
    unsigned int uiLightListChanged;    // 0x8
    uint8_t unknown00c[0x4];            // 0xc
    uint8_t unknown010[0x18];           // 0x10

    unsigned int GetNumberofLights() const;
    unsigned int GetNumberofShadowLights(BSShaderProperty* apProperty);
};

// src: PDB 1.10.155 (class BSFadeNode, kLightData at 0x140 and fCurrentFade at 0x1a0; the size, 0x1c0)
class BSFadeNode
{
public:
    uint8_t unknown000[0x140];
    BSShaderPropertyLightData kLightData;   // 0x140
    uint8_t unknown168[0x38];
    float fCurrentFade;                     // 0x1a0
};

// Private stand-in for the lighting shader material until include/ has it.
// src: PDB 1.10.155 (class BSLightingShaderMaterialBase, the four texture pointers at 0x48 to 0x60)
class BSLightingShaderMaterialBase
{
public:
    uint8_t unknown000[0x48];
    NiTexture* spDiffuseTexture;             // 0x48
    NiTexture* spNormalTexture;              // 0x50
    NiTexture* spRimSoftLightingTexture;     // 0x58
    NiTexture* spSmoothnessSpecMaskTexture;  // 0x60
};

// src: PDB 1.10.155 (class BSRenderPass, the members at their offsets)
class BSRenderPass
{
public:
    char* pCommandBuffer;               // 0x0
    BSShader* pShader;                  // 0x8
    BSShaderProperty* pShaderProperty;  // 0x10
    BSGeometry* pGeometry;              // 0x18
    void* pInstanceGroupPass;           // 0x20
    uint8_t unknown028[0x8];            // 0x28
    BSLight** ppSceneLights;            // 0x30
    BSRenderPass* pNext;                // 0x38
    BSRenderPass* pPassGroupNext;       // 0x40
    unsigned int uiPassEnum;            // 0x48
    unsigned char eAccumulationHint;    // 0x4c
    unsigned char ucExtraParam;         // 0x4d
    unsigned char ucLODMode;            // 0x4e
    bool bFirstPerson;                  // 0x4f
    unsigned char ucNumLights;          // 0x50
};

// src: PDB 1.10.155 (class BSShaderProperty, the virtual slots; slots the function does not call are named by their offset)
class BSShaderProperty
{
public:
    virtual ~BSShaderProperty();                    // slot 0 (0x0)
    virtual void DeleteThis();                      // slot 1 (0x8)
    virtual void unknown010();                      // slot 2
    virtual void unknown018();                      // slot 3
    virtual void unknown020();                      // slot 4
    virtual void unknown028();                      // slot 5
    virtual void unknown030();                      // slot 6
    virtual void unknown038();                      // slot 7
    virtual void unknown040();                      // slot 8
    virtual void unknown048();                      // slot 9
    virtual void unknown050();                      // slot 10
    virtual void unknown058();                      // slot 11
    virtual void unknown060();                      // slot 12
    virtual void unknown068();                      // slot 13
    virtual void unknown070();                      // slot 14
    virtual void unknown078();                      // slot 15
    virtual void unknown080();                      // slot 16
    virtual void unknown088();                      // slot 17
    virtual void unknown090();                      // slot 18
    virtual void unknown098();                      // slot 19
    virtual void unknown0a0();                      // slot 20
    virtual void unknown0a8();                      // slot 21
    virtual void unknown0b0();                      // slot 22
    virtual void unknown0b8();                      // slot 23
    virtual void unknown0c0();                      // slot 24
    virtual void unknown0c8();                      // slot 25
    virtual void unknown0d0();                      // slot 26
    virtual void unknown0d8();                      // slot 27
    virtual void unknown0e0();                      // slot 28
    virtual void unknown0e8();                      // slot 29
    virtual void unknown0f0();                      // slot 30
    virtual void unknown0f8();                      // slot 31
    virtual void unknown100();                      // slot 32
    virtual void unknown108();                      // slot 33
    virtual void unknown110();                      // slot 34
    virtual void unknown118();                      // slot 35
    virtual void unknown120();                      // slot 36
    virtual void unknown128();                      // slot 37
    virtual void unknown130();                      // slot 38
    virtual void unknown138();                      // slot 39
    virtual void unknown140();                      // slot 40
    virtual void unknown148();                      // slot 41
    virtual void unknown150();                      // slot 42
    virtual void unknown158();                      // slot 43
    virtual void unknown160();                      // slot 44
    virtual void unknown168();                      // slot 45
    virtual void unknown170();                      // slot 46
    virtual void unknown178();                      // slot 47
    virtual void unknown180();                      // slot 48
    virtual void unknown188();                      // slot 49
    virtual void unknown190();                      // slot 50
    virtual void unknown198();                      // slot 51
    virtual void unknown1a0();                      // slot 52
    virtual void unknown1a8();                      // slot 53
    virtual void unknown1b0();                      // slot 54
    virtual void unknown1b8();                      // slot 55
    virtual void unknown1c0();                      // slot 56
    virtual NiTexture* GetBaseTexture() const;                    // src: PDB 1.10.155, slot 57 (0x1c8)
    virtual void unknown1d0();                      // slot 58
    virtual void unknown1d8();                      // slot 59
    virtual void unknown1e0();                      // slot 60
    virtual unsigned int DetermineUtilityShaderDecl() const;      // slot 61 (0x1e8)
    virtual unsigned int GetMaterialType() const;                 // slot 62 (0x1f0)
    virtual void unknown1f8();                      // slot 63

    class RenderPassArray
    {
    public:
        BSRenderPass* pPassList;    // 0x0
        BSRenderPass* Add(BSShader* apShader, BSShaderProperty* apShaderProperty, BSGeometry* apGeometry, unsigned int auiPassEnum, unsigned char aucNumLights, BSLight* apSceneLight, BSLight* apSceneLight1, BSLight* apSceneLight2, BSLight* apSceneLight3);
    };

    uint8_t unknown008[0x20];                  // 0x8
    float fAlpha;                              // 0x28
    int iLastRenderPassState;                  // 0x2c
    unsigned __int64 ulFlags;                  // 0x30
    RenderPassArray kRenderPassList;           // 0x38
    RenderPassArray kDebugRenderPassList;      // 0x40
    BSFadeNode* pFadeNode;                     // 0x48
    BSEffectShaderData* pEffectData;           // 0x50
    BSShaderMaterial* pMaterial;               // 0x58
    unsigned int uiLastAccumTime;              // 0x60
    float fLODFade;                            // 0x64
    BSNonReentrantSpinLock ClearRenderPassesLock;   // 0x68
    uint8_t unknown06c[0x4];                   // 0x6c

    BSShaderPropertyLightData* QLightData() { return pFadeNode ? &pFadeNode->kLightData : 0; }
    const BSShaderPropertyLightData* QLightData() const { return pFadeNode ? &pFadeNode->kLightData : 0; }

    RenderPassArray* GetDebugRenderPasses(BSGeometry* apGeom, unsigned int auiRenderMode);
};

// src: PC_PDB_2019 0x1427bbd90
BSShaderProperty::RenderPassArray* BSShaderProperty::GetDebugRenderPasses(BSGeometry* apGeom, unsigned int auiRenderMode)
{
    unsigned int technique = DetermineUtilityShaderDecl();
    if (technique)
    {
        if (!kDebugRenderPassList.pPassList)
            kDebugRenderPassList.Add(0, 0, 0, 0, 0, 0, 0, 0, 0);

        BSRenderPass* pass = kDebugRenderPassList.pPassList;
        if (pass->pShader != DAT_1467331b0)
        {
            pass->pShader = DAT_1467331b0;
            pass->pShaderProperty = this;
            pass->pGeometry = apGeom;
        }

        if (auiRenderMode == 9)
            technique |= 1u << 18;
        else
            technique |= 1u << 17;
        pass->uiPassEnum = technique;

        unsigned int state = auiRenderMode << 8;
        if (iLastRenderPassState != (int)state ||
            (QLightData() && QLightData()->uiLightListChanged >= uiLastAccumTime) ||
            (auiRenderMode >= 7 && auiRenderMode <= 9))
        {
            unsigned int value = 0, limit = 1;
            switch (auiRenderMode)
            {
            case 1:
            {
                BSShaderPropertyLightData* lights = QLightData();
                if (lights)
                {
                    value = lights->GetNumberofLights() +
                            lights->GetNumberofShadowLights(this);
                    limit = 7;
                }
                break;
            }
            case 2:
            {
                BSShaderPropertyLightData* lights = QLightData();
                if (lights)
                {
                    value = lights->GetNumberofLights();
                    limit = 7;
                }
                break;
            }
            case 3:
            {
                BSShaderPropertyLightData* lights = QLightData();
                if (lights)
                {
                    value = lights->GetNumberofShadowLights(this);
                    limit = 4;
                }
                break;
            }
            case 7:
            {
                NiPointer<NiTexture> texture = GetBaseTexture();
                if (texture)
                {
                    value = texture->pRendererTexture->unknown03d;
                    limit = 2;
                }
            } break;
            case 8:
                if (QLightData())
                {
                    value =
                        (unsigned int)((1.0f - pFadeNode->fCurrentFade) * 255.0f);
                    limit = 255;
                }
                break;
            case 4:
            {
                unsigned int count = 0;
                for (BSRenderPass* p = kRenderPassList.pPassList; p; p = p->pNext)
                    ++count;
                value = count;
                limit = 5;
                break;
            }
            case 10:
            {
                if (GetMaterialType() == 2)
                {
                    BSLightingShaderMaterialBase* material = (BSLightingShaderMaterialBase*)pMaterial;
                    int area = 0;

                    NiPointer<NiTexture> texture = material->spDiffuseTexture;
                    if (texture)
                    {
                        unsigned int uiw, uih;
                        DAT_1461e0900.GetTextureDimensions(texture->pRendererTexture, uiw, uih);
                        area = uiw * uih;
                    }

                    texture = material->spNormalTexture;
                    if (texture)
                    {
                        unsigned int uiw, uih;
                        DAT_1461e0900.GetTextureDimensions(texture->pRendererTexture, uiw, uih);
                        area = uiw * uih;
                    }

                    texture = material->spRimSoftLightingTexture;
                    if (texture)
                    {
                        unsigned int uiw, uih;
                        DAT_1461e0900.GetTextureDimensions(texture->pRendererTexture, uiw, uih);
                        area = uiw * uih;
                    }

                    texture = material->spRimSoftLightingTexture;
                    if (texture)
                    {
                        unsigned int uiw, uih;
                        DAT_1461e0900.GetTextureDimensions(texture->pRendererTexture, uiw, uih);
                        area = uiw * uih;
                    }

                    texture = material->spSmoothnessSpecMaskTexture;
                    if (texture)
                    {
                        unsigned int uiw, uih;
                        DAT_1461e0900.GetTextureDimensions(texture->pRendererTexture, uiw, uih);
                        area = uiw * uih;
                    }

                    value = (int)sqrtf((float)area);
                }
                else
                {
                    NiPointer<NiTexture> texture = GetBaseTexture();
                    if (texture)
                    {
                        unsigned int uiw, uih;
                        DAT_1461e0900.GetTextureDimensions(texture->pRendererTexture, uiw, uih);
                        value = (int)sqrtf((float)(uiw * uih));
                    }
                }
                limit = 2048;
                break;
            }
            }
            value = value < limit ? value : limit;
            value = value > 0 ? value : 0;
            pass->ucExtraParam = (unsigned char)(int)(
                (float)value / limit * 255.0f);
            iLastRenderPassState = (int)state;
        }
    }
    return &kDebugRenderPassList;
}
}   // namespace f4m_1427bbd90
