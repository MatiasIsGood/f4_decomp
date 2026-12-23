// src/f4staging/f4blk_1428d0000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1428d8960
namespace f4m_1428d8960 {
extern char DAT_1438cc980[];          // MemoryManager cbuffer
extern unsigned int DAT_1438cce00;    // MemoryManager uiinitFence

// src: PC_PDB_2019 (member names)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void* Allocate(size_t size, unsigned int alignment, bool alignedBlock);

protected:
    static void UpdateInitState(char* buffer, unsigned int* initFence);
};

// Gamebryo's NiTArray (vtable, base, max, size, used count, grow-by).  src: PC_PDB_2019 (class name)
template <class T>
class NiTPrimitiveArray {
public:
    virtual ~NiTPrimitiveArray();

    T GetAt(unsigned int uiIndex) const { return m_pBase[uiIndex]; }
    void SetAt(unsigned int uiIndex, const T& element)
    {
        if (uiIndex >= m_usSize) {
            m_usSize = static_cast<unsigned short>(uiIndex + 1);
            if (element != T(0)) {
                m_usESize++;
            }
        } else {
            if (element != T(0)) {
                if (m_pBase[uiIndex] == T(0)) {
                    m_usESize++;
                }
            } else {
                if (m_pBase[uiIndex] != T(0)) {
                    m_usESize--;
                }
            }
        }
        m_pBase[uiIndex] = element;
    }

    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

// src: PC_PDB_2019 (class name)
class ImageSpaceTexture {
public:
    ImageSpaceTexture()
        : bIsRenderTarget(false), pTexture(nullptr), iRenderTarget(-1), iDepthTarget(-1), iStencilTarget(-1), iFilterMode(0),
          iClampMode(0), bCopied(false)
    {
    }
    static void* operator new(size_t size);

    bool bIsRenderTarget;
    void* pTexture;
    int iRenderTarget;
    int iDepthTarget;
    int iStencilTarget;
    int iFilterMode;
    int iClampMode;
    bool bCopied;
};

// ImageSpaceTexture::SetClampMode and another texture setter (bound in the shared symbol map)
void FUN_1428cdac0(ImageSpaceTexture* texture, int aiMode);
void FUN_1428cdab0(ImageSpaceTexture* texture, int aiMode);

namespace BSGraphics {
    enum TextureFilterMode {
    };
}

// src: PC_PDB_2019 (class name)
class ImageSpaceShaderParam {
public:
    ImageSpaceShaderParam();
    static void* operator new(size_t size) { return MemoryManager::GetSingleton().Allocate(size, 0, false); }

    void ResizeConstantGroup(int aiGroup, int aiCount);

    uint8_t unk00[0x90];
};

class ImageSpaceEffectParam;

// src: PC_PDB_2019 (class name)
class ImageSpaceEffect {
public:
    virtual ~ImageSpaceEffect();

    void SetEffectCount(unsigned int auiCount);
    void SetEffect(int aiIndex, ImageSpaceEffect* apEffect, ImageSpaceEffectParam* apParam, int aiTarget);
    void SetEffectInputs(int aiIndex, int aiInputs, BSGraphics::TextureFilterMode aeFilter);
    void SetTexture(int aiIndex, ImageSpaceTexture* apTexture, BSGraphics::TextureFilterMode aeFilter);

    uint8_t unk08[0x28 - 0x08];
    NiTPrimitiveArray<ImageSpaceShaderParam*> kEffectParams;
    uint8_t unk40[0x48 - 0x40];
    ImageSpaceTexture** pTextures;   // NiTArray data
};

// NiTArray<ImageSpaceTexture*>::SetSize (bound in the shared symbol map)
void FUN_142805d00(void* textures, unsigned int auiSize);

// src: RTTI (class name)
class BSShader {
public:
    virtual ~BSShader();

    uint8_t unk008[0x118 - 0x08];
};

// src: PC_PDB_2019 (class name): a BSShader that is also an ImageSpaceEffect (base at +0x118).
class ImageSpaceShader : public BSShader, public ImageSpaceEffect {
public:
    uint8_t unk158[0x1f0 - 0x118 - sizeof(ImageSpaceEffect)];
    int iConstantGroups;
    uint8_t unk1F4[0x208 - 0x1f4];
    int iConstantCount;
};

// src: PC_PDB_2019 (class name)
class ImageSpaceManager {
public:
    ImageSpaceEffect* GetEffect(int aiIndex) const { return pEffectList.GetAt(aiIndex); }

    uint8_t unk00[0x10];
    NiTPrimitiveArray<ImageSpaceEffect*> pEffectList;
};

extern int DAT_1438cacd8;   // index of the first optional image-space shader

inline void* ImageSpaceTexture::operator new(size_t size) { return MemoryManager::GetSingleton().Allocate(size, 0, false); }

// src: PC_PDB_2019 (class name)
class ImageSpaceEffectVLS : public ImageSpaceEffect {
public:
    virtual void Setup(ImageSpaceManager* apManager, ImageSpaceEffectParam* apParam);
};

// src: PC_PDB_2019 0x1428d8960
void ImageSpaceEffectVLS::Setup(ImageSpaceManager* apManager, ImageSpaceEffectParam* apParam)
{
    SetEffectCount(1);
    SetTexture(1, new ImageSpaceTexture(), static_cast<BSGraphics::TextureFilterMode>(0));
    ImageSpaceTexture* texture = pTextures[1];
    FUN_1428cdac0(texture, 0);
    FUN_1428cdab0(texture, 1);
    ImageSpaceShaderParam* param = new ImageSpaceShaderParam();
    ImageSpaceShader* shader = static_cast<ImageSpaceShader*>(apManager->GetEffect(169));
    param->ResizeConstantGroup(shader->iConstantGroups - 1, shader->iConstantCount);
    SetEffect(0, shader, reinterpret_cast<ImageSpaceEffectParam*>(param), 0);
    kEffectParams.SetAt(0, param);
    SetEffectInputs(0, 1, static_cast<BSGraphics::TextureFilterMode>(1));
}
}   // namespace f4m_1428d8960

// @f4 0x1428d8b20
namespace f4m_1428d8b20 {
// Gamebryo's NiTArray (vtable, base, max, size, used count, grow-by).  src: PC_PDB_2019 (class name)
template <class T>
class NiTPrimitiveArray {
public:
    virtual ~NiTPrimitiveArray();

    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

namespace BSGraphics {
    enum TextureFilterMode {
        TEXTURE_FILTER_MODE_NEAREST = 0
    };

    // The renderer's cached pipeline state.  Reasoned layout.
    struct RendererShadowState {
        uint32_t uiStateUpdateFlags;
        uint8_t unk004[0xc8 - 0x04];
        uint32_t uiDepthStencilDepthMode;
    };

    // The per-thread render context.  Reasoned layout.
    struct RenderContext {
        uint8_t unk0000[0x1b70];
        RendererShadowState kShadowState;
    };
}

extern __declspec(thread) BSGraphics::RenderContext* DAT_146a8cb20;   // this thread's render context
extern BSGraphics::RenderContext* DAT_1461ddc68;                      // the default render context

namespace BSGraphics {
    inline RendererShadowState& GetShadowState()
    {
        RenderContext* context = DAT_146a8cb20;
        if (context) {
            return context->kShadowState;
        }
        return DAT_1461ddc68->kShadowState;
    }

    inline void SetDepthStencilDepthMode(uint32_t auiMode)
    {
        RendererShadowState& state = GetShadowState();
        if (state.uiDepthStencilDepthMode != auiMode) {
            state.uiStateUpdateFlags |= 0x10;
            state.uiDepthStencilDepthMode = auiMode;
        }
    }
}

// src: PC_PDB_2019 (class name)
class ImageSpaceTexture {
public:
    ImageSpaceTexture()
        : bIsRenderTarget(false), pTexture(nullptr), iRenderTarget(-1), iDepthTarget(-1), iStencilTarget(-1), iFilterMode(0),
          iClampMode(0), bCopied(false)
    {
    }
    ~ImageSpaceTexture();

    void SetTextureDepthBuffer(int aiTarget);

    bool bIsRenderTarget;
    void* pTexture;
    int iRenderTarget;
    int iDepthTarget;
    int iStencilTarget;
    int iFilterMode;
    int iClampMode;
    bool bCopied;
};

// An ImageSpaceTexture target setter (bound in the shared symbol map)
void FUN_1428cd920(ImageSpaceTexture* texture, int aiTarget);

class BSTriShape;

// src: PC_PDB_2019 (class name)
class ImageSpaceEffectParam {
public:
    virtual ~ImageSpaceEffectParam();
};

// src: PC_PDB_2019 (class name)
class ImageSpaceShaderParam : public ImageSpaceEffectParam {
};

// src: PC_PDB_2019 (class name)
class ImageSpaceEffect {
public:
    virtual ~ImageSpaceEffect();
    virtual void Render(BSTriShape* apGeometry, ImageSpaceEffectParam* apParam);

    void SetTexture(int aiIndex, ImageSpaceTexture* apTexture, BSGraphics::TextureFilterMode aeFilter);

    uint8_t unk08[0x10 - 0x08];
    NiTPrimitiveArray<ImageSpaceEffect*> kEffects;
    NiTPrimitiveArray<ImageSpaceShaderParam*> kEffectParams;
    uint8_t unk40[0xb0 - 0x40];
};

// src: PC_PDB_2019 (class layout)
class ImageSpaceEffectVLS : public ImageSpaceEffect {
public:
    virtual void Render(BSTriShape* apGeometry, ImageSpaceEffectParam* apParam);
};

// src: PC_PDB_2019 0x1428d8b20
void ImageSpaceEffectVLS::Render(BSTriShape* apGeometry, ImageSpaceEffectParam* apParam)
{
    BSGraphics::SetDepthStencilDepthMode(5);

    ImageSpaceEffect* shader = kEffects.m_pBase[0];
    ImageSpaceTexture source;
    ImageSpaceTexture destination;
    ImageSpaceTexture depth;
    depth.SetTextureDepthBuffer(1);
    FUN_1428cd920(&destination, 1);
    shader->SetTexture(0, &destination, BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
    shader->SetTexture(1, &source, BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
    shader->SetTexture(2, &depth, BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
    shader->Render(apGeometry, kEffectParams.m_pBase[0]);

    BSGraphics::SetDepthStencilDepthMode(0);
}
}   // namespace f4m_1428d8b20

// @f4 0x1428d8e50
namespace f4m_1428d8e50 {
extern char DAT_1438cc980[];          // MemoryManager cbuffer
extern unsigned int DAT_1438cce00;    // MemoryManager uiinitFence

// src: PC_PDB_2019 (member names)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void* Allocate(size_t size, unsigned int alignment, bool alignedBlock);

protected:
    static void UpdateInitState(char* buffer, unsigned int* initFence);
};

// Gamebryo's NiTArray (vtable, base, max, size, used count, grow-by).  src: PC_PDB_2019 (class name)
template <class T>
class NiTPrimitiveArray {
public:
    virtual ~NiTPrimitiveArray();

    T GetAt(unsigned int uiIndex) const { return m_pBase[uiIndex]; }
    void SetAt(unsigned int uiIndex, const T& element)
    {
        if (uiIndex >= m_usSize) {
            m_usSize = static_cast<unsigned short>(uiIndex + 1);
            if (element != T(0)) {
                m_usESize++;
            }
        } else {
            if (element != T(0)) {
                if (m_pBase[uiIndex] == T(0)) {
                    m_usESize++;
                }
            } else {
                if (m_pBase[uiIndex] != T(0)) {
                    m_usESize--;
                }
            }
        }
        m_pBase[uiIndex] = element;
    }

    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

namespace BSGraphics {
    enum TextureFilterMode {
    };
}

// src: PC_PDB_2019 (class name)
class ImageSpaceShaderParam {
public:
    ImageSpaceShaderParam();
    static void* operator new(size_t size) { return MemoryManager::GetSingleton().Allocate(size, 0, false); }

    void ResizeConstantGroup(int aiGroup, int aiCount);

    uint8_t unk00[0x90];
};

class ImageSpaceEffectParam;

// src: PC_PDB_2019 (class name)
class ImageSpaceEffect {
public:
    virtual ~ImageSpaceEffect();

    void SetEffectCount(unsigned int auiCount);
    void SetEffect(int aiIndex, ImageSpaceEffect* apEffect, ImageSpaceEffectParam* apParam, int aiTarget);
    void SetEffectInputs(int aiIndex, int aiInputs, BSGraphics::TextureFilterMode aeFilter);

    uint8_t unk08[0x28 - 0x08];
    NiTPrimitiveArray<ImageSpaceShaderParam*> kEffectParams;
    NiTPrimitiveArray<void*> kTextures;
};

// NiTArray<ImageSpaceTexture*>::SetSize (bound in the shared symbol map)
void FUN_142805d00(void* textures, unsigned int auiSize);

// src: PC_PDB_2019 (class name). Its ImageSpaceEffect base sits at +0x118, after the shader base.
class ImageSpaceShader {
public:
    ImageSpaceEffect* AsEffect() { return reinterpret_cast<ImageSpaceEffect*>(reinterpret_cast<char*>(this) + 0x118); }

    uint8_t unk000[0x120];
    bool bEnabled;
    uint8_t unk121[0x1c0 - 0x121];
    bool bUpdated;
    uint8_t unk1C1[0x1f0 - 0x1c1];
    int iConstantGroups;
    uint8_t unk1F4[0x208 - 0x1f4];
    int iConstantCount;

    static ImageSpaceShader* FromEffect(ImageSpaceEffect* apEffect)
    {
        return apEffect ? reinterpret_cast<ImageSpaceShader*>(reinterpret_cast<char*>(apEffect) - 0x118) : nullptr;
    }
};

// src: PC_PDB_2019 (class name)
class ImageSpaceManager {
public:
    ImageSpaceEffect* GetEffect(int aiIndex) const { return pEffectList.GetAt(aiIndex); }

    uint8_t unk00[0x10];
    NiTPrimitiveArray<ImageSpaceEffect*> pEffectList;
};

extern int DAT_1438cacd8;   // index of the first optional image-space shader

// src: PC_PDB_2019 (class name)
class ImageSpaceEffectUpsampleDynamicResolution : public ImageSpaceEffect {
public:
    virtual void Setup(ImageSpaceManager* apManager, ImageSpaceEffectParam* apParam);
};

// src: PC_PDB_2019 0x1428d8e50
void ImageSpaceEffectUpsampleDynamicResolution::Setup(ImageSpaceManager* apManager, ImageSpaceEffectParam* apParam)
{
    SetEffectCount(1);
    FUN_142805d00(&kTextures, 2);
    ImageSpaceShaderParam* param = new ImageSpaceShaderParam();
    ImageSpaceShader* shader = ImageSpaceShader::FromEffect(apManager->GetEffect(204));
    shader->bEnabled = true;
    param->ResizeConstantGroup(shader->iConstantGroups - 1, shader->iConstantCount);
    kEffectParams.SetAt(0, param);
    SetEffectInputs(0, 1, static_cast<BSGraphics::TextureFilterMode>(1));
    SetEffect(0, shader->AsEffect(), reinterpret_cast<ImageSpaceEffectParam*>(param), 0);
    shader->bUpdated = false;
}
}   // namespace f4m_1428d8e50
