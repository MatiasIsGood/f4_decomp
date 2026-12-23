// src/f4staging/f4blk_142850000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142857110
namespace f4m_142857110 {
enum MEM_CONTEXT { kImageSpaceMemoryContext = 0x1f };
extern __declspec(thread) MEM_CONTEXT DAT_146a8c9c0;

class AutoMemContext
{
public:
    explicit AutoMemContext(MEM_CONTEXT context) : previousContext(DAT_146a8c9c0)
    {
        DAT_146a8c9c0 = context;
    }
    ~AutoMemContext() { DAT_146a8c9c0 = previousContext; }

private:
    MEM_CONTEXT previousContext;
};

namespace BSGraphics {
enum SetRenderTargetMode { kRestoreTarget = 3 };

class RenderTargetManager
{
public:
    void SetCurrentDepthStencilTarget(int target, SetRenderTargetMode mode, int slice, bool readOnly);
    void SetUseDynamicResolutionViewportAsDefaultViewport(bool enabled);
};
}

template <class T>
class NiRect
{
public:
    T left, right, top, bottom;
};

class NiCamera
{
public:
    const NiRect<float>& GetViewPort() const { return m_kPort; }
    void SetViewPort(const NiRect<float>& port) { m_kPort = port; }

private:
    unsigned char stateBeforeViewPort[0x184];
    NiRect<float> m_kPort;
};

class NiAccumulator {};
class NiBackToFrontAccumulator : public NiAccumulator {};
class NiAlphaAccumulator : public NiBackToFrontAccumulator {};
class BSShaderAccumulator : public NiAlphaAccumulator {};
class NiAVObject;

class BSCullingProcess
{
public:
    enum CullMode { kNormal, kAllPass };

    void SetCamera(const NiCamera* camera) { m_pkCamera = camera; }
    void SetCullMode(CullMode mode) { m_cullMode = mode; }
    void SetAccumulator(NiAccumulator* accumulator);

private:
    unsigned char stateBeforeCamera[0x18];
    const NiCamera* m_pkCamera;
    unsigned char stateBeforeCullMode[0x138];
    CullMode m_cullMode;
};

class ImageSpaceManager
{
public:
    void RenderEffectRange(int first, int last, int sourceTarget, int destinationTarget);
    static void Gamma(int sourceTarget, int destinationTarget, bool useDynamicResolution);
};

class BSBloodSplatterShader
{
public:
    static void ComputeScreenSpaceLightLoc(NiCamera* camera);
};

class BSShaderUtil
{
public:
    static void AccumulateScene(NiCamera*, NiAVObject*, BSCullingProcess&, bool);
    static void RenderScene(NiCamera*, BSShaderAccumulator*, bool);
};

extern "C" {
extern BSGraphics::RenderTargetManager DAT_14384fd30;
extern bool DAT_1438c5200;
extern NiCamera* DAT_146723238;
extern const NiCamera* DAT_146721ae0;
extern ImageSpaceManager* DAT_1467220e8;
extern void (*DAT_1467232a8)();
extern void (*DAT_146723298)(int);
extern int DAT_146723268;
extern void (*DAT_1467232a0)(int);
extern bool DAT_14672327b;
extern BSCullingProcess* DAT_146723250;
extern NiCamera* DAT_146723248;
extern NiAVObject* DAT_146723230;
extern BSShaderAccumulator* DAT_146723378;
}

namespace DrawWorld {
// src: PC_PDB_2019 0x142857110
void Imagespace()
{
    AutoMemContext memoryContext(kImageSpaceMemoryContext);
    DAT_14384fd30.SetCurrentDepthStencilTarget(0, BSGraphics::kRestoreTarget, 0, false);
    DAT_146721ae0 = DAT_146723238;
    const NiRect<float> viewport = DAT_146723238->GetViewPort();

    if (DAT_1438c5200) {
        DAT_1467220e8->RenderEffectRange(0, 13, 1, 1);
        DAT_1467232a8();
        DAT_146723298(1);
        DAT_1467220e8->RenderEffectRange(15, 21, 1, DAT_146723268);
        DAT_14384fd30.SetUseDynamicResolutionViewportAsDefaultViewport(false);
        DAT_1467232a0(DAT_146723268);
    } else {
        DAT_146723298(1);
        ImageSpaceManager::Gamma(1, DAT_146723268, false);
    }
    DAT_146723238->SetViewPort(viewport);

    if (DAT_14672327b) {
        BSCullingProcess* culling = DAT_146723250;
        culling->SetCullMode(BSCullingProcess::kAllPass);
        BSBloodSplatterShader::ComputeScreenSpaceLightLoc(DAT_146723238);
        culling->SetCamera(DAT_146723248);
        culling->SetAccumulator(DAT_146723378);
        BSShaderUtil::AccumulateScene(DAT_146723248, DAT_146723230, *culling, false);
        BSShaderUtil::RenderScene(DAT_146723248, DAT_146723378, false);
        culling->SetAccumulator(nullptr);
        culling->SetCullMode(BSCullingProcess::kNormal);
    }
}
}
}   // namespace f4m_142857110
