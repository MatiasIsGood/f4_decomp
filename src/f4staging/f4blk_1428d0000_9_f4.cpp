// src/f4staging/f4blk_1428d0000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1428d9040
namespace f4m_1428d9040 {
// ImageSpaceEffectUpsampleDynamicResolution::Render  // src: RTTI vtable slot 1; slot names src: PDB 1.10.155

extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context

struct ScopedMemoryContext_1428d9040
{
    explicit ScopedMemoryContext_1428d9040(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext_1428d9040() throw() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

struct BSTriShape;
struct ImageSpaceEffectParam;

struct ImageSpaceEffect
{
    virtual ~ImageSpaceEffect();                                                    // slot 0
    virtual void Render(BSTriShape* apGeometry, ImageSpaceEffectParam* apParam);    // slot 1
    virtual void Dispatch();                                                        // slot 2
    virtual void Setup();                                                           // slot 3
    virtual void Shutdown();                                                        // slot 4
    virtual void BorrowTextures(ImageSpaceEffectParam* apParam);                    // slot 5
    virtual void ReturnTextures();                                                  // slot 6
    virtual void UpdateComputeShaderParam();                                        // slot 7
    virtual bool IsActive();                                                        // slot 8
    virtual bool UpdateParams(ImageSpaceEffectParam* apParam);                      // slot 9
    virtual bool SetRenderStates(ImageSpaceEffectParam* apParam);                   // slot 10
    virtual bool RestoreRenderStates(ImageSpaceEffectParam* apParam);               // slot 11

    bool bIsActive;                                       // 0x08
    bool bParamsChanged;                                  // 0x09
    char pad_000A[6];                                     // 0x0A
    void* pEffectList_vtbl;                               // 0x10
    ImageSpaceEffect** pEffectList_base;                  // 0x18
    char pad_0020[0x10];                                  // 0x20
    ImageSpaceEffectParam** pEffectParamList_base;        // 0x30
    char pad_0038[0x78];                                  // 0x38
};

// ImageSpaceEffect::ApplyEffectTextures
void FUN_1428ce670(ImageSpaceEffect* apEffect, unsigned int auiStage) throw();

struct ImageSpaceEffectUpsampleDynamicResolution : ImageSpaceEffect
{
    void Render(BSTriShape* apGeometry, ImageSpaceEffectParam* apParam);
};

void ImageSpaceEffectUpsampleDynamicResolution::Render(BSTriShape* apGeometry, ImageSpaceEffectParam* apParam)
{
    ScopedMemoryContext_1428d9040 context(0x1f);
    BorrowTextures(apParam);
    FUN_1428ce670(this, 0);
    UpdateParams(apParam);
    ImageSpaceEffectParam* param = pEffectParamList_base[0];
    SetRenderStates(param);
    pEffectList_base[0]->Render(apGeometry, param);
    RestoreRenderStates(param);
    ReturnTextures();
}
}   // namespace f4m_1428d9040
