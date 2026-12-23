// src/f4staging/f4blk_142870000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14287fc70
namespace f4m_14287fc70 {
// src: PC_PDB_2019 0x14287fc70

class NiAlphaProperty;
class BSShaderProperty;
class BSRenderPass;

class BSShader
{
public:
    virtual void v00() = 0;
    virtual void v01() = 0;
    virtual void v02() = 0;
    virtual void v03() = 0;
    virtual void v04() = 0;
    virtual void v05() = 0;
    virtual void v06() = 0;
    virtual void preDraw(BSRenderPass* pass) = 0;
    virtual void postDraw(BSRenderPass* pass) = 0;

    void SetupGeometryAlphaBlending(NiAlphaProperty const* alpha, BSShaderProperty* prop);
};

class BSRenderPass
{
public:
    void* pCommandBuffer;
    BSShader* pShader;
    BSShaderProperty* pShaderProperty;

    NiAlphaProperty* GetAlphaProperty() const;
};

class BSBatchRenderer
{
public:
    static void Draw(BSRenderPass* pass);
    static void RenderPassImmediately_Standard(BSRenderPass* pass, bool alphaPass);
};

extern "C" void* DAT_1467329c0;
extern "C" __declspec(thread) unsigned int DAT_146a8c9c0;


struct TlsGuard {
    unsigned int saved;
    TlsGuard() { saved = DAT_146a8c9c0; DAT_146a8c9c0 = 0x18; }
    ~TlsGuard() { DAT_146a8c9c0 = saved; }
};

void BSBatchRenderer::RenderPassImmediately_Standard(BSRenderPass* apRenderPass, bool abAlphaPass)
{
    TlsGuard guard;
    BSShader* pShader = apRenderPass->pShader;
    if (pShader != DAT_1467329c0 && abAlphaPass)
    {
        NiAlphaProperty* alpha = apRenderPass->GetAlphaProperty();
        pShader->SetupGeometryAlphaBlending(alpha, apRenderPass->pShaderProperty);
    }
    pShader->preDraw(apRenderPass);
    Draw(apRenderPass);
    pShader->postDraw(apRenderPass);
}
}   // namespace f4m_14287fc70
