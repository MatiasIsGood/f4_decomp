// src/f4staging/f4blk_141d10000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <d3d11.h>

// @f4 0x141d17be0
namespace f4m_141d17be0 {
class BSD3DResourceCreator;
namespace BSGraphics
{
    struct RendererShadowState;
    struct RenderTarget
    {
        ID3D11Texture2D* texture;
        ID3D11Texture2D* copyTexture;
        ID3D11RenderTargetView* rtView;
        ID3D11ShaderResourceView* srView;
        ID3D11ShaderResourceView* copySRView;
        ID3D11UnorderedAccessView* uaView;
    };

    struct RendererWindow
    {
        HWND window;
        int x, y, width, height;
        IDXGISwapChain* swapChain;
        RenderTarget swapChainRenderTarget;
    };

    struct DepthStencilTarget
    {
        ID3D11Texture2D* texture;
        ID3D11DepthStencilView* dsView[4];
        ID3D11DepthStencilView* dsViewReadOnlyDepth[4];
        ID3D11DepthStencilView* dsViewReadOnlyStencil[4];
        ID3D11DepthStencilView* dsViewReadOnlyDepthStencil[4];
        ID3D11ShaderResourceView* srViewDepth;
        ID3D11ShaderResourceView* srViewStencil;
    };


    struct CubeMapRenderTarget
    {
        ID3D11Texture2D* texture;
        ID3D11RenderTargetView* rtView[6];
        ID3D11ShaderResourceView* srView;
    };
    enum Format : int { RGBA8 = DXGI_FORMAT_R8G8B8A8_UNORM };
    struct RenderTargetProperties
    {
        unsigned int uiWidth, uiHeight;
        Format eFormat;
        unsigned int uiMultiSample;
        bool bCopyable, bSupportUnorderedAccess, bAllowMipGeneration, bForceLinear;
        int iMipLevel;
        unsigned int uiTextureTarget;
        bool bEnableFastClear;
    };

    struct RendererData
    {
        RendererShadowState* shadowState;
        BSD3DResourceCreator* resourceCreator;
        unsigned int adapter;
        DXGI_RATIONAL desiredRefreshRate, actualRefreshRate;
        DXGI_MODE_SCALING scaleMode;
        DXGI_MODE_SCANLINE_ORDER scanlineMode;
        int fullScreen;
        bool appFullScreen, borderlessWindow, vsync, initialized, requestWindowSizeChange;
        unsigned int newWidth, newHeight, presentInterval;
        ID3D11Device* device;
        ID3D11DeviceContext* context;
        RendererWindow renderWindow[32];
        RenderTarget renderTargets[101];
        DepthStencilTarget depthStencilTargets[13];
        CubeMapRenderTarget cubeMapRenderTargets[2];
    };



    class RenderTargetManager
    {
    public:
        void SetFrameBufferProperties(const RenderTargetProperties&);
    };
    void CreateSwapChainRenderTarget(unsigned int auiIndex);
}
extern BSGraphics::RenderTargetManager DAT_14384fd30;
extern BSGraphics::RendererData* DAT_14609bf80;
extern ID3D11Device* DAT_14609bf88;
extern const IID DAT_142e352e8; // IID_ID3D11Texture2D
extern unsigned int DAT_146541f68, DAT_146541f6c, DAT_146541f70, DAT_146541f74;

// src: PC_PDB_2019 0x141d17be0
void BSGraphics::CreateSwapChainRenderTarget(unsigned int auiIndex)
{
    ID3D11Texture2D* ptex;
    DAT_14609bf80->renderWindow[auiIndex].swapChain->GetBuffer(0, DAT_142e352e8, reinterpret_cast<void**>(&ptex));
    DAT_14609bf88->CreateRenderTargetView(ptex, 0, &DAT_14609bf80->renderWindow[auiIndex].swapChainRenderTarget.rtView);
    DAT_14609bf88->CreateShaderResourceView(ptex, 0, &DAT_14609bf80->renderWindow[auiIndex].swapChainRenderTarget.srView);
    DAT_14609bf88->CreateUnorderedAccessView(ptex, 0, &DAT_14609bf80->renderWindow[auiIndex].swapChainRenderTarget.uaView);
    D3D11_TEXTURE2D_DESC desc;
    ptex->GetDesc(&desc);
    if (auiIndex < 2) {
        DAT_146541f68 = desc.Width;
        DAT_146541f6c = desc.Height;
        DAT_146541f70 = desc.Width;
        DAT_146541f74 = desc.Height;
    } else {
        DAT_146541f68 = desc.Width > DAT_146541f68 ? desc.Width : DAT_146541f68;
        DAT_146541f6c = desc.Height > DAT_146541f6c ? desc.Height : DAT_146541f6c;
    }
    RenderTargetProperties props;
    props.uiHeight = desc.Height;
    props.uiWidth = desc.Width;
    props.bCopyable = false;
    props.bSupportUnorderedAccess = true;
    props.eFormat = RGBA8;
    props.uiMultiSample = 0;
    DAT_14384fd30.SetFrameBufferProperties(props);
    DAT_14609bf80->renderWindow[auiIndex].swapChainRenderTarget.copyTexture = 0;
    ptex->Release();
}
}   // namespace f4m_141d17be0
