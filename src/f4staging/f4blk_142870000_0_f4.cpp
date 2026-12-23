// src/f4staging/f4blk_142870000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>

// @f4 0x142870f10
namespace f4m_142870f10 {
class MemoryManager;
extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern void FUN_141b0f450(char*, unsigned*);
extern void* FUN_141b0efd0(MemoryManager*, size_t, unsigned, bool);

class ImageSpaceTexture {
public:
    bool bForceAniso;
    void* pTexture;
    int iRenderTarget, iDepthBuffer, iStencilBuffer;
    unsigned iFilterMode, iClampMode;
    bool AcquiredTarget;
    ImageSpaceTexture() : bForceAniso(false), pTexture(0), iRenderTarget(-1), iDepthBuffer(-1), iStencilBuffer(-1), iFilterMode(0), iClampMode(0), AcquiredTarget(false) {}
    static void* operator new(size_t size) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b0efd0(reinterpret_cast<MemoryManager*>(DAT_1438cc980), size, 0, false);
    }
};

class ImageSpaceEffectParam {};
class ImageSpaceShaderParam : public ImageSpaceEffectParam {
    char constantsAndTextures[0x90];
public:
    ImageSpaceShaderParam();
    void ResizeConstantGroup(int aiVSize, int aiPSize);
    static void* operator new(size_t size) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b0efd0(reinterpret_cast<MemoryManager*>(DAT_1438cc980), size, 0, false);
    }
};

template<class T> struct NiTPrimitiveArray {
    virtual ~NiTPrimitiveArray();
    T* data;
    unsigned short capacity, end, count, growBy;
    void SetAt(unsigned short index, T value) {
        if (index >= end) {
            end = index + 1;
            if (value) ++count;
        } else if (value) {
            if (!data[index]) ++count;
        } else if (data[index]) {
            --count;
        }
        data[index] = value;
    }
};

class ImageSpaceEffect {
public:
    virtual ~ImageSpaceEffect();
    bool bIsActive, bParamsChanged;
    NiTPrimitiveArray<ImageSpaceEffect*> pEffectList;
    NiTPrimitiveArray<ImageSpaceEffectParam*> pEffectParamList;
    NiTPrimitiveArray<ImageSpaceTexture*> pTextures;
    char textureAndOutputState[0x58];
};
class BSShader { public: virtual ~BSShader(); char shaderState[0x110]; };
struct ConstantNames : BSTArrayHeapAllocator, BSTArrayBase {};
class BSImagespaceShader : public BSShader, public ImageSpaceEffect {
public:
    char technique[0x18];
    ConstantNames VertexConstantNamesA, PixelConstantNamesA;
};
class ImageSpaceManager {
public:
    int ScissorRect[4];
    NiTPrimitiveArray<ImageSpaceEffect*> pEffectList;
};

extern void FUN_1428ce7e0(ImageSpaceEffect *self, int aiCount);
extern void FUN_142805d00(void *self, unsigned int uiMaxSize);
extern void FUN_1428cf2d0(ImageSpaceEffect *self, int aiIndex, class ImageSpaceTexture * apTex, int aiFilterMode);
extern void FUN_1428cd940(ImageSpaceTexture *self, int aiDepthBuffer);
extern void FUN_1428cdac0(ImageSpaceTexture *self, int aiMode);
extern void FUN_1428cd920(ImageSpaceTexture *self, int aiRenderTarget);
extern void FUN_1428cedd0(ImageSpaceEffect *self, int aiEffectIndex, int aiInput1, int aiFilterMode1);
extern void FUN_1428ce830(ImageSpaceEffect *self, int aiEffectIndex, class ImageSpaceEffect * apEffect, class ImageSpaceEffectParam * apParam, int aiOutput);
extern void FUN_1428cee80(ImageSpaceEffect *self, int aiEffectIndex, int aiInput1, int aiInput2, int aiFilterMode1, int aiFilterMode2);
class ImageSpaceEffectSunbeams : public ImageSpaceEffect {
public:
    virtual void Setup(ImageSpaceManager*, ImageSpaceEffectParam*);
};

// src: PC_PDB_2019 0x142870f10
void ImageSpaceEffectSunbeams::Setup(ImageSpaceManager* apManager, ImageSpaceEffectParam*) {
    FUN_1428ce7e0(this, 2);
    FUN_142805d00(&pTextures, 4);
    FUN_1428cf2d0(this, 2, new ImageSpaceTexture, 0);
    ImageSpaceTexture* depth = pTextures.data[2];
    FUN_1428cd940(depth, 1);
    FUN_1428cdac0(depth, 0);
    FUN_1428cf2d0(this, 3, new ImageSpaceTexture, 0);
    ImageSpaceTexture* renderTarget = pTextures.data[3];
    FUN_1428cd920(renderTarget, 19);
    FUN_1428cdac0(renderTarget, 0);

    ImageSpaceShaderParam* param = new ImageSpaceShaderParam;
    BSImagespaceShader* shader = static_cast<BSImagespaceShader*>(apManager->pEffectList.data[72]);
    shader->bIsActive = true;
    param->ResizeConstantGroup(shader->VertexConstantNamesA.size - 1, shader->PixelConstantNamesA.size);
    pEffectParamList.SetAt(0, param);
    FUN_1428cedd0(this, 0, 2, 0);
    FUN_1428ce830(this, 0, shader, param, 3);

    param = new ImageSpaceShaderParam;
    shader = static_cast<BSImagespaceShader*>(apManager->pEffectList.data[194]);
    shader->bIsActive = true;
    param->ResizeConstantGroup(shader->VertexConstantNamesA.size - 1, shader->PixelConstantNamesA.size);
    pEffectParamList.SetAt(1, param);
    FUN_1428cee80(this, 1, 1, 3, 0, 0);
    FUN_1428ce830(this, 1, shader, param, 0);
}
}   // namespace f4m_142870f10
