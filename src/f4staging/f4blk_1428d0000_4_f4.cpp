// src/f4staging/f4blk_1428d0000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1428d4ea0
namespace f4m_1428d4ea0 {
extern char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void* Allocate(size_t size, uint32_t alignment, bool aligned);

protected:
    static void UpdateInitState(char* buffer, uint32_t* fence);
};

template <class T>
class NiTMallocInterface
{
};

template <class T, class Alloc>
class NiTArray
{
public:
    virtual ~NiTArray();

    void SetSize(uint32_t uiMaxSize);

    void SetAt(uint32_t uiIndex, const T& element)
    {
        if (uiIndex >= m_usSize)
        {
            m_usSize = (uint16_t)(uiIndex + 1);
            if (element)
                m_usESize++;
        }
        else
        {
            if (element)
            {
                if (!m_pBase[uiIndex])
                    m_usESize++;
            }
            else
            {
                if (m_pBase[uiIndex])
                    m_usESize--;
            }
        }
        m_pBase[uiIndex] = element;
    }

    T GetAt(uint32_t uiIndex) const { return m_pBase[uiIndex]; }

    T* m_pBase;          // +0x08
    uint16_t m_usMaxSize; // +0x10
    uint16_t m_usSize;    // +0x12
    uint16_t m_usESize;   // +0x14
    uint16_t m_usGrowBy;  // +0x16
};

template <class T>
class NiTPrimitiveArray : public NiTArray<T, NiTMallocInterface<T> >
{
};

class ImageSpaceManager;
class ImageSpaceTexture;

class ImageSpaceEffectParam
{
public:
    virtual ~ImageSpaceEffectParam();
};

class ImageSpaceShaderParam : public ImageSpaceEffectParam
{
public:
    void* operator new(size_t size) { return MemoryManager::GetSingleton().Allocate(size, 0, false); }

    ImageSpaceShaderParam();
    void ResizeConstantGroup(int32_t aiVertexCount, int32_t aiPixelCount);

    uint64_t unk8;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
};

namespace BSGraphics
{
    enum TextureFilterMode
    {
        TEXTURE_FILTER_MODE_NEAREST = 0,
        TEXTURE_FILTER_MODE_BILERP = 1,
    };
}

class ImageSpaceEffect
{
public:
    virtual ~ImageSpaceEffect();
    virtual void Render(void* apGeometry, ImageSpaceEffectParam* apParam);
    virtual void Dispose();
    virtual void Setup(ImageSpaceManager* apManager, ImageSpaceEffectParam* apParam);

    void SetEffectCount(uint32_t auiCount);
    void SetEffectInputs(int32_t aiEffect, int32_t aiInput, BSGraphics::TextureFilterMode aeFilter);
    void SetEffect(int32_t aiIndex, ImageSpaceEffect* apEffect, ImageSpaceEffectParam* apParam, int32_t aiTarget);

    uint64_t unk8;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    NiTPrimitiveArray<ImageSpaceEffectParam*> EffectParamList;              // +0x28
    NiTArray<ImageSpaceTexture*, NiTMallocInterface<ImageSpaceTexture*> > Textures; // +0x40
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
};

class ImageSpaceManager
{
public:
    int32_t ScissorRect[4];                          // +0x00
    NiTPrimitiveArray<ImageSpaceEffect*> pEffectList; // +0x10
};

class BSShader
{
public:
    virtual ~BSShader();
    uint64_t unk8;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
};

class BSImagespaceShader : public BSShader, public ImageSpaceEffect
{
public:
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    int32_t iVertexConstantCount; // +0x1f0
    uint32_t unk1f4;
    uint64_t unk1f8;
    uint64_t unk200;
    int32_t iPixelConstantCount;  // +0x208
};

class ImageSpaceEffectMap : public ImageSpaceEffect
{
public:
    virtual void Setup(ImageSpaceManager* apManager, ImageSpaceEffectParam* apParam);
};

// src: PC_PDB_2019 0x1428d4ea0
void ImageSpaceEffectMap::Setup(ImageSpaceManager* apManager, ImageSpaceEffectParam*)
{
    SetEffectCount(1);
    Textures.SetSize(2);
    ImageSpaceShaderParam* pParam = new ImageSpaceShaderParam();
    BSImagespaceShader* pShader = static_cast<BSImagespaceShader*>(apManager->pEffectList.GetAt(83));
    pParam->ResizeConstantGroup(pShader->iVertexConstantCount - 1, pShader->iPixelConstantCount);
    EffectParamList.SetAt(0, pParam);
    SetEffectInputs(0, 1, BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
    SetEffect(0, pShader, pParam, 0);
}
}   // namespace f4m_1428d4ea0
