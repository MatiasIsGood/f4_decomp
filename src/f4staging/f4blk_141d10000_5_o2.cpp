// src/f4staging/f4blk_141d10000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <d3d11.h>

// @f4 0x141d15160
namespace f4m_141d15160 {
class BSD3DResourceCreator;
namespace BSTLocklessQueue
{
    template <class T, int Capacity, int Flags>
    class PtrMultiProdCons
    {
    public:
        T* Next();
        void Add(T*);
    };
}
extern BSTLocklessQueue::PtrMultiProdCons<unsigned int, 32, 0> DAT_1461df380, DAT_1461df680;
extern volatile long DAT_14384f884;
extern __declspec(thread) unsigned int DAT_146a8c9c0;
extern ID3D11Device* DAT_14609bf88;

class MemoryContextScope
{
public:
    explicit MemoryContextScope(unsigned int context) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = previous; }
private:
    unsigned int previous;
};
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
    struct DepthStencilTargetProperties
    {
        unsigned int uiWidth, uiHeight, uiArraySize, uiMultiSample;
        int iAlias;
        bool bSampleable, bHTILE, Stencil, Use16BitsDepth;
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


    class Renderer
    {
    public:
    protected:
        unsigned int CreateDepthStencilTarget(int aId, const wchar_t* apName, const DepthStencilTargetProperties& aProperties);
    public:
        bool bSkipNextPresent;
        void (*ResetRenderTargets)();
        RendererData Data;
    };
}

// src: PC_PDB_2019 0x141d15160
unsigned int BSGraphics::Renderer::CreateDepthStencilTarget(int aId, const wchar_t* apName,
                                                           const DepthStencilTargetProperties& aProperties)
{
    MemoryContextScope tempMemContext24(0x25);
    unsigned int index;
    unsigned int* entry = DAT_1461df380.Next();
    if (entry) {
        index = *entry;
        DAT_1461df680.Add(entry);
    } else {
        index = InterlockedExchangeAdd(&DAT_14384f884, 1);
    }

    DXGI_FORMAT textureFormat, viewFormat, sampleFormat;
    if (aProperties.Use16BitsDepth) {
        textureFormat = aProperties.Stencil ? DXGI_FORMAT_R24G8_TYPELESS : DXGI_FORMAT_R16_TYPELESS;
        viewFormat = aProperties.Stencil ? DXGI_FORMAT_D24_UNORM_S8_UINT : DXGI_FORMAT_D16_UNORM;
        sampleFormat = aProperties.Stencil ? DXGI_FORMAT_R24_UNORM_X8_TYPELESS : DXGI_FORMAT_R16_UNORM;
    } else {
        textureFormat = aProperties.Stencil ? DXGI_FORMAT_R24G8_TYPELESS : DXGI_FORMAT_R32_TYPELESS;
        viewFormat = aProperties.Stencil ? DXGI_FORMAT_D24_UNORM_S8_UINT : DXGI_FORMAT_D32_FLOAT;
        sampleFormat = aProperties.Stencil ? DXGI_FORMAT_R24_UNORM_X8_TYPELESS : DXGI_FORMAT_R32_FLOAT;
    }

    D3D11_TEXTURE2D_DESC desc;
    desc.Width = aProperties.uiWidth;
    desc.Height = aProperties.uiHeight;
    desc.MipLevels = 1;
    desc.ArraySize = aProperties.uiArraySize;
    desc.Format = textureFormat;
    desc.SampleDesc.Count = 1;
    desc.SampleDesc.Quality = 0;
    desc.Usage = D3D11_USAGE_DEFAULT;
    desc.BindFlags = D3D11_BIND_SHADER_RESOURCE | D3D11_BIND_DEPTH_STENCIL;
    desc.CPUAccessFlags = 0;
    desc.MiscFlags = 0;
    Data.device->CreateTexture2D(&desc, 0, &Data.depthStencilTargets[index].texture);

    D3D11_DEPTH_STENCIL_VIEW_DESC dsvd = {viewFormat, D3D11_DSV_DIMENSION_TEXTURE2D, 0};
    D3D11_DEPTH_STENCIL_VIEW_DESC dsvrod = {viewFormat, D3D11_DSV_DIMENSION_TEXTURE2D, D3D11_DSV_READ_ONLY_DEPTH};
    D3D11_DEPTH_STENCIL_VIEW_DESC dsvros = {viewFormat, D3D11_DSV_DIMENSION_TEXTURE2D, D3D11_DSV_READ_ONLY_STENCIL};
    D3D11_DEPTH_STENCIL_VIEW_DESC dsvrods = {viewFormat, D3D11_DSV_DIMENSION_TEXTURE2D, D3D11_DSV_READ_ONLY_DEPTH};
    if (aProperties.Stencil)
        dsvrods.Flags |= D3D11_DSV_READ_ONLY_STENCIL;

    for (unsigned int slice = 0; slice < aProperties.uiArraySize; ++slice) {
        if (aProperties.uiArraySize > 1) {
            dsvd.ViewDimension = D3D11_DSV_DIMENSION_TEXTURE2DARRAY;
            dsvd.Texture2DArray.MipSlice = 0;
            dsvd.Texture2DArray.ArraySize = 1;
            dsvd.Texture2DArray.FirstArraySlice = slice;
            dsvrod.ViewDimension = D3D11_DSV_DIMENSION_TEXTURE2DARRAY;
            dsvrod.Texture2DArray.MipSlice = 0;
            dsvrod.Texture2DArray.ArraySize = 1;
            dsvrod.Texture2DArray.FirstArraySlice = slice;
        }
        DAT_14609bf88->CreateDepthStencilView(Data.depthStencilTargets[index].texture, &dsvd, &Data.depthStencilTargets[index].dsView[slice]);
        DAT_14609bf88->CreateDepthStencilView(Data.depthStencilTargets[index].texture, &dsvrod, &Data.depthStencilTargets[index].dsViewReadOnlyDepth[slice]);
        if (aProperties.Stencil)
            DAT_14609bf88->CreateDepthStencilView(Data.depthStencilTargets[index].texture, &dsvros, &Data.depthStencilTargets[index].dsViewReadOnlyStencil[slice]);
        DAT_14609bf88->CreateDepthStencilView(Data.depthStencilTargets[index].texture, &dsvrods, &Data.depthStencilTargets[index].dsViewReadOnlyDepthStencil[slice]);
    }

    D3D11_SHADER_RESOURCE_VIEW_DESC dsrvd = {sampleFormat, D3D11_SRV_DIMENSION_TEXTURE2D, {0, 1}};
    if (aProperties.uiArraySize > 1) {
        dsrvd.ViewDimension = D3D11_SRV_DIMENSION_TEXTURE2DARRAY;
        dsrvd.Texture2DArray.MostDetailedMip = 0;
        dsrvd.Texture2DArray.MipLevels = 1;
        dsrvd.Texture2DArray.FirstArraySlice = 0;
        dsrvd.Texture2DArray.ArraySize = aProperties.uiArraySize;
    } else {
        dsrvd.Texture2D.MipLevels = 1;
    }
    DAT_14609bf88->CreateShaderResourceView(Data.depthStencilTargets[index].texture, &dsrvd, &Data.depthStencilTargets[index].srViewDepth);
    if (aProperties.Stencil) {
        dsrvd.Format = DXGI_FORMAT_X24_TYPELESS_G8_UINT;
        DAT_14609bf88->CreateShaderResourceView(Data.depthStencilTargets[index].texture, &dsrvd, &Data.depthStencilTargets[index].srViewStencil);
    }
    return index;
}



}   // namespace f4m_141d15160

// @f4 0x141d154c0
namespace f4m_141d154c0 {
class BSD3DResourceCreator;
namespace BSTLocklessQueue
{
    template <class T, int Capacity, int Flags>
    class PtrMultiProdCons
    {
    public:
        T* Next();
        void Add(T*);
    };
}
extern BSTLocklessQueue::PtrMultiProdCons<unsigned int, 4, 0> DAT_1461dfa00, DAT_1461dfc80;
extern volatile long DAT_1461ddc98;
extern __declspec(thread) unsigned int DAT_146a8c9c0;
extern ID3D11Device* DAT_14609bf88;

class MemoryContextScope
{
public:
    explicit MemoryContextScope(unsigned int context) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = previous; }
private:
    unsigned int previous;
};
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
    enum Format : int;
    struct CubeMapRenderTargetProperties
    {
        unsigned int uiWidth, uiHeight;
        Format eFormat;
        unsigned int uiMultiSample;
        bool bSampleable;
        int iAlias, i360Alias, i360Group, i360TileHeight;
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


    class Renderer
    {
    public:
    protected:
        unsigned int CreateCubeMapRenderTarget(int aId, const wchar_t* apName, const CubeMapRenderTargetProperties& aProperties);
    public:
        bool bSkipNextPresent;
        void (*ResetRenderTargets)();
        RendererData Data;
    };
}

// src: PC_PDB_2019 0x141d154c0
unsigned int BSGraphics::Renderer::CreateCubeMapRenderTarget(int aId, const wchar_t* apName,
                                                           const CubeMapRenderTargetProperties& aProperties)
{
    MemoryContextScope tempMemContext25(0x25);
    unsigned int index;
    unsigned int* entry = DAT_1461dfa00.Next();
    if (entry) {
        index = *entry;
        DAT_1461dfc80.Add(entry);
    } else {
        index = InterlockedExchangeAdd(&DAT_1461ddc98, 1);
    }
    D3D11_TEXTURE2D_DESC desc;
    desc.Width = aProperties.uiWidth;
    desc.Height = aProperties.uiHeight;
    desc.MipLevels = 1;
    desc.ArraySize = 6;
    desc.Format = static_cast<DXGI_FORMAT>(aProperties.eFormat);
    desc.SampleDesc.Count = 1;
    desc.SampleDesc.Quality = 0;
    desc.Usage = D3D11_USAGE_DEFAULT;
    desc.BindFlags = D3D11_BIND_RENDER_TARGET | D3D11_BIND_SHADER_RESOURCE;
    desc.CPUAccessFlags = 0;
    desc.MiscFlags = D3D11_RESOURCE_MISC_TEXTURECUBE;
    Data.device->CreateTexture2D(&desc, 0, &Data.cubeMapRenderTargets[index].texture);

    D3D11_RENDER_TARGET_VIEW_DESC descRT;
    descRT.Format = desc.Format;
    descRT.ViewDimension = D3D11_RTV_DIMENSION_TEXTURE2DARRAY;
    descRT.Texture2DArray.MipSlice = 0;
    descRT.Texture2DArray.ArraySize = 1;
    for (int face = 0; face < 6; ++face) {
        descRT.Texture2DArray.FirstArraySlice = face;
        DAT_14609bf88->CreateRenderTargetView(Data.cubeMapRenderTargets[index].texture, &descRT,
                                              &Data.cubeMapRenderTargets[index].rtView[face]);
    }

    D3D11_SHADER_RESOURCE_VIEW_DESC dsrvd = {};
    dsrvd.Format = desc.Format;
    dsrvd.ViewDimension = D3D11_SRV_DIMENSION_TEXTURECUBE;
    dsrvd.TextureCube.MostDetailedMip = 0;
    dsrvd.TextureCube.MipLevels = 1;
    DAT_14609bf88->CreateShaderResourceView(Data.cubeMapRenderTargets[index].texture, &dsrvd,
                                            &Data.cubeMapRenderTargets[index].srView);
    return index;
}
}   // namespace f4m_141d154c0

// @f4 0x141d15680
namespace f4m_141d15680 {
class BSD3DResourceCreator;
namespace BSTLocklessQueue
{
    template <class T, int Capacity, int Flags>
    class PtrMultiProdCons
    {
    public:
        T* Next();
        void Add(T*);
    };
}
extern BSTLocklessQueue::PtrMultiProdCons<unsigned int, 256, 0> DAT_1461de900, DAT_1461ddf00;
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
    };


    class Renderer
    {
    public:
    protected:
        void DestroyRenderTarget(unsigned int aTarget);
    public:
        bool bSkipNextPresent;
        void (*ResetRenderTargets)();
        RendererData Data;
    };
}

template <class T>
static void ReleaseView(T*& view)
{
    if (view) {
        view->Release();
        view = 0;
    }
}

// src: PC_PDB_2019 0x141d15680
void BSGraphics::Renderer::DestroyRenderTarget(unsigned int aTarget)
{
    ReleaseView(Data.renderTargets[aTarget].rtView);
    ReleaseView(Data.renderTargets[aTarget].srView);
    ReleaseView(Data.renderTargets[aTarget].uaView);
    ReleaseView(Data.renderTargets[aTarget].copySRView);
    ReleaseView(Data.renderTargets[aTarget].copyTexture);
    ReleaseView(Data.renderTargets[aTarget].texture);
    unsigned int* index = DAT_1461de900.Next();
    if (index) {
        *index = aTarget;
        DAT_1461ddf00.Add(index);
    }
}
}   // namespace f4m_141d15680

// @f4 0x141d157a0
namespace f4m_141d157a0 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct Object_141d157a0;
struct Object2_141d157a0;
struct Object3_141d157a0;
struct Object4_141d157a0;
struct Object5_141d157a0;
struct Object6_141d157a0;
struct Object7_141d157a0;
struct Object8_141d157a0;
struct Object9_141d157a0;
struct Object10_141d157a0;

struct Object_141d157a0
{
    uint8_t pad0[0x1d58];
    Object9_141d157a0* m1d58; // +0x1d58
    uint8_t pad1d60[0x20];
    unsigned char m1d80; // +0x1d80
    uint8_t pad1d81[0x5f];
    Object7_141d157a0* m1de0; // +0x1de0
    Object8_141d157a0* m1de8; // +0x1de8
};

struct Object2_141d157a0
{
    Object3_141d157a0* m0; // +0x0
    uint8_t pad8[0x18];
    Object4_141d157a0* m20; // +0x20
    uint8_t pad28[0x18];
    Object5_141d157a0* m40; // +0x40
    uint8_t pad48[0x18];
    Object6_141d157a0* m60; // +0x60
};

struct Object3_141d157a0
{
    virtual void vf0();
    virtual void vf1();
    virtual void* vf2();
};

struct Object4_141d157a0
{
    virtual void vf0();
    virtual void vf1();
    virtual void* vf2();
};

struct Object5_141d157a0
{
    virtual void vf0();
    virtual void vf1();
    virtual void* vf2();
};

struct Object6_141d157a0
{
    virtual void vf0();
    virtual void vf1();
    virtual void* vf2();
};

struct Object7_141d157a0
{
    virtual void vf0();
    virtual void vf1();
    virtual void* vf2();
};

struct Object8_141d157a0
{
    virtual void vf0();
    virtual void vf1();
    virtual void* vf2();
};

struct Object9_141d157a0
{
    virtual void vf0();
    virtual void vf1();
    virtual void* vf2();
};

struct Object10_141d157a0
{
    int m0; // +0x0
};

extern unsigned char DAT_1461df380[];
extern unsigned char DAT_1461df680[];
void* FUN_141d1e210(void*, Object10_141d157a0*);
Object10_141d157a0* FUN_141d20260(void*);

struct Renderer
{
    void DestroyDepthStencilTarget(int aTarget);
};

// src: PC_PDB_2019 0x141d157a0
void Renderer::DestroyDepthStencilTarget(int aTarget)
{
    Object_141d157a0* sub = (Object_141d157a0*)((uint8_t*)this + (((unsigned __int64)(unsigned int)aTarget) * 0x98));
    Object2_141d157a0* cur = (Object2_141d157a0*)&sub->m1d80;
    __int64 cur2 = 4;
    do
    {
        if ((((Object2_141d157a0*)((uint8_t*)cur - 0x20))->m0) != 0)
        {
            (((Object2_141d157a0*)((uint8_t*)cur - 0x20))->m0)->vf2();
            ((Object2_141d157a0*)((uint8_t*)cur - 0x20))->m0 = 0;
        }
        if ((((Object2_141d157a0*)((uint8_t*)cur - 0x20))->m20) != 0)
        {
            (((Object2_141d157a0*)((uint8_t*)cur - 0x20))->m20)->vf2();
            ((Object2_141d157a0*)((uint8_t*)cur - 0x20))->m20 = 0;
        }
        if ((((Object2_141d157a0*)((uint8_t*)cur - 0x20))->m40) != 0)
        {
            (((Object2_141d157a0*)((uint8_t*)cur - 0x20))->m40)->vf2();
            ((Object2_141d157a0*)((uint8_t*)cur - 0x20))->m40 = 0;
        }
        if ((((Object2_141d157a0*)((uint8_t*)cur - 0x20))->m60) != 0)
        {
            (((Object2_141d157a0*)((uint8_t*)cur - 0x20))->m60)->vf2();
            ((Object2_141d157a0*)((uint8_t*)cur - 0x20))->m60 = 0;
        }
        cur = (Object2_141d157a0*)((uint8_t*)cur + 0x8);
        cur2 = cur2 - 1;
    } while ((cur2) != 0);
    if (sub->m1de0 != 0)
    {
        sub->m1de0->vf2();
        sub->m1de0 = 0;
    }
    if (sub->m1de8 != 0)
    {
        sub->m1de8->vf2();
        sub->m1de8 = 0;
    }
    if (sub->m1d58 != 0)
    {
        sub->m1d58->vf2();
        sub->m1d58 = 0;
    }
    Object10_141d157a0* result8 = (Object10_141d157a0*)FUN_141d20260(DAT_1461df680);
    if (result8 != 0)
    {
        result8->m0 = aTarget;
        FUN_141d1e210(DAT_1461df380, result8);
    }
}
}   // namespace f4m_141d157a0

// @f4 0x141d158c0
namespace f4m_141d158c0 {
extern "C" void* FUN_141d20100(void* self);
extern "C" void FUN_141d1e0a0(void* self, void* ptr);
extern "C" uint8_t DAT_1461dfc80[];
extern "C" uint8_t DAT_1461dfa00[];

struct Cls_141d158c0 {
    uint8_t unk00[0x2510];
    void* unk2510;
    uint8_t unk2518[0x30];
};

extern "C" void FUN_141d158c0(Cls_141d158c0* self, uint32_t index)
{
    uint8_t* base = reinterpret_cast<uint8_t*>(self) + (static_cast<uint64_t>(index) << 6);
    void* p2548 = *reinterpret_cast<void**>(base + 0x2548);
    void** vtbl = *reinterpret_cast<void***>(p2548);
    reinterpret_cast<void(*)(void*)>(vtbl[2])(p2548);

    uint8_t* slot = base + 0x2518;
    uint64_t i = 6;
    do {
        void* p = *reinterpret_cast<void**>(slot);
        void** vt = *reinterpret_cast<void***>(p);
        reinterpret_cast<void(*)(void*)>(vt[2])(p);
        *reinterpret_cast<void**>(slot) = nullptr;
        slot += 8;
        --i;
    } while (i != 0);

    void* p2510 = *reinterpret_cast<void**>(base + 0x2510);
    if (p2510 != nullptr) {
        void** vt = *reinterpret_cast<void***>(p2510);
        reinterpret_cast<void(*)(void*)>(vt[2])(p2510);
        *reinterpret_cast<void**>(base + 0x2510) = nullptr;
    }

    void* r = FUN_141d20100(DAT_1461dfc80);
    if (r != nullptr) {
        *reinterpret_cast<uint32_t*>(r) = index;
        FUN_141d1e0a0(DAT_1461dfa00, r);
    }
}
}   // namespace f4m_141d158c0

// @f4 0x141d15980
namespace f4m_141d15980 {
// Windows CRITICAL_SECTION (winnt.h layout; the SDK headers are not part of this build).
struct _RTL_CRITICAL_SECTION
{
    void* DebugInfo;
    long LockCount;
    long RecursionCount;
    void* OwningThread;
    void* LockSemaphore;
    uint64_t SpinCount;
};
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(_RTL_CRITICAL_SECTION* section);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(_RTL_CRITICAL_SECTION* section);

struct Channel;

// One channel slot: the channel and its bookkeeping.
struct ChannelSlot
{
    Channel* channel;
    uint8_t slotData[0x28];
};

// Owner of the channel slots, guarded by one critical section.
struct ChannelSet
{
    uint8_t headerData[0xa68];
    ChannelSlot slots[0x2a];      // 0xa68
    uint8_t pad1288[0x2590 - 0xa68 - 0x2a * 0x30];
    _RTL_CRITICAL_SECTION lock;   // 0x2590
};

void FUN_141d19050(Channel* channel, void* data, uint32_t size, bool flag, bool immediate);

// Forwards the data to the indexed channel while holding the set's lock.
void FUN_141d15980(ChannelSet* set, uint32_t index, void* data, uint32_t size, bool flag)
{
    Channel* channel = set->slots[index].channel;
    EnterCriticalSection(&set->lock);
    FUN_141d19050(channel, data, size, flag, false);
    LeaveCriticalSection(&set->lock);
}
}   // namespace f4m_141d15980

// @f4 0x141d15a00
namespace f4m_141d15a00 {
class BSEventFlag;
class BSD3DResourceCreator;
namespace BSGraphics
{
    struct TextureHeader
    {
        unsigned short height, width;
        unsigned char mipCount, format, flags, tileMode;
    };

    struct TextureStreamData;
    class Texture
    {
    public:
        ID3D11ShaderResourceView* pSRView;
        ID3D11Texture2D* pTexture2D;
        ID3D11UnorderedAccessView* pUAView;
        TextureStreamData* pStreamData;
        BSEventFlag* pRequestEventToWait;
        TextureHeader Header;
        unsigned int PendingRequests, uiRefCount, uiCreationFrame;
        unsigned char uiMinLOD, uiDegradeLevel, usDesiredDegradeLevel, usFlags;
    };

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
    enum Format : int;
    enum Usage : int { Staging = 3 };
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
        CRITICAL_SECTION rendererLock;
    };


    class Renderer
    {
    public:
        Texture* CreateTextureFromBuffer(unsigned int, unsigned int, char*, bool, bool, Usage, Format, bool);

        bool bSkipNextPresent;
        void (*ResetRenderTargets)();
        RendererData Data;

    protected:
        Texture* SaveRenderTargetToTexture(unsigned int auiTarget, bool abForceSRGB, bool abMipMaps, Usage aeUsage);
    };
}

extern BSGraphics::Renderer DAT_1461e0900;
extern __declspec(thread) ID3D11DeviceContext* DAT_146a8cb18;

// src: PC_PDB_2019 0x141d15a00
BSGraphics::Texture* BSGraphics::Renderer::SaveRenderTargetToTexture(unsigned int auiTarget, bool abForceSRGB,
                                                                     bool abMipMaps, Usage aeUsage)
{
    if (!Data.renderTargets[auiTarget].texture)
        return 0;

    D3D11_TEXTURE2D_DESC desc;
    Data.renderTargets[auiTarget].texture->GetDesc(&desc);
    Texture* texture = DAT_1461e0900.CreateTextureFromBuffer(desc.Width, desc.Height, 0, abForceSRGB, false,
                                                            aeUsage, static_cast<Format>(desc.Format), abMipMaps);
    if (aeUsage != Staging) {
        ID3D11Resource* presource;
        texture->pSRView->GetResource(&presource);
        EnterCriticalSection(&Data.rendererLock);
        DAT_146a8cb18->CopyResource(presource, Data.renderTargets[auiTarget].texture);
        LeaveCriticalSection(&Data.rendererLock);
        presource->Release();
    } else {
        EnterCriticalSection(&Data.rendererLock);
        DAT_146a8cb18->CopyResource(texture->pTexture2D, Data.renderTargets[auiTarget].texture);
        LeaveCriticalSection(&Data.rendererLock);
    }
    return texture;
}
}   // namespace f4m_141d15a00

// @f4 0x141d15b70
namespace f4m_141d15b70 {
// Thread-local slot holding the active graphics device context.
extern __declspec(thread) struct DeviceContext* DAT_146a8cb18; // src: reasoned

struct ID3D11Resource;
struct ID3D11Texture2D;

struct ShaderResourceView
{
    void* vtable;
    // virtual slot 7: GetResource
};

struct RenderTarget
{
    ID3D11Texture2D* pTexture;   // +0x00
    char pad08[0x10];
    ShaderResourceView* pSRView; // +0x18
    char pad20[0x10];
};

struct DeviceContext
{
    void* vtable;
    // virtual slot 47: CopyResource
};

struct Renderer
{
    char pad0[0xa68];
    RenderTarget pRenderTargetsA[1]; // src: PDB 1.10.155
};

// GetResource is virtual slot 7 on the shader-resource view.
typedef void (*GetResourceFn)(ShaderResourceView*, ID3D11Resource**);
// CopyResource is virtual slot 47 on the device context.
typedef void (*CopyResourceFn)(DeviceContext*, ID3D11Resource*, ID3D11Texture2D*);

void FUN_141d15b70(Renderer* pRenderer, unsigned int auiTarget, unsigned int auiTargetCopy) // src: PDB 1.10.155
{
    ID3D11Resource* presource;
    ShaderResourceView* pSRView = pRenderer->pRenderTargetsA[auiTargetCopy].pSRView;
    ((GetResourceFn)((void**)pSRView->vtable)[7])(pSRView, &presource);

    DeviceContext* pContext = DAT_146a8cb18;
    ((CopyResourceFn)((void**)pContext->vtable)[47])(pContext, presource,
                                                     pRenderer->pRenderTargetsA[auiTarget].pTexture);
}
}   // namespace f4m_141d15b70

// @f4 0x141d15bf0
namespace f4m_141d15bf0 {
// Does nothing (an empty override or callback).
void FUN_141d15bf0()
{
}
}   // namespace f4m_141d15bf0

// @f4 0x141d15c00
namespace f4m_141d15c00 {
struct RenderResource;
struct RenderView;
struct RenderContext;
struct ResourceProvider;

struct ResourceProviderMethods
{
    void (*precedingMethods[7])(ResourceProvider*);
    void (*GetResource)(ResourceProvider*, RenderResource**);
};

struct ResourceProvider
{
    ResourceProviderMethods* methods;
};

struct RenderContextMethods
{
    void (*precedingMethods[46])(RenderContext*);
    void (*SetResourceRange)(RenderContext*, RenderResource*, uint32_t, uint32_t,
                             uint32_t, uint32_t, RenderView*, uint32_t, void*);
    void (*SetResource)(RenderContext*, RenderResource*, RenderView*);
};

struct RenderContext
{
    RenderContextMethods* methods;
};

struct RenderSlot
{
    RenderView* view;
    void* resource;
    void* state;
    uint32_t width;
    uint32_t height;
    uint32_t format;
    uint32_t flags;
    void* owner;
};

struct RenderBindings
{
    uint8_t bindingState[0xa68];
    RenderSlot slots[1];
};

extern __declspec(thread) RenderContext* DAT_146a8cb18;

void FUN_141d15c00(RenderBindings* bindings, uint32_t slot, ResourceProvider* const* provider, bool immediate)
{
    RenderResource* resource;
    ResourceProvider* source = *provider;
    source->methods->GetResource(source, &resource);
    if (immediate)
    {
        RenderContext* context = DAT_146a8cb18;
        context->methods->SetResource(context, resource, bindings->slots[slot].view);
    }
    else
    {
        RenderContext* context = DAT_146a8cb18;
        context->methods->SetResourceRange(context, resource, 0, 0, 0, 0, bindings->slots[slot].view, 0, 0);
    }
}
}   // namespace f4m_141d15c00

// @f4 0x141d15ce0
namespace f4m_141d15ce0 {
struct Object;

struct Object
{
    uint8_t pad0[0x2590];
    unsigned char m2590; // +0x2590
};

extern "C" __declspec(dllimport) void* __stdcall CloseHandle(void*);
extern "C" __declspec(dllimport) void* __stdcall CreateFileA(const char*, unsigned int, int, int, int, int, __int64);
extern "C" __declspec(dllimport) void* __stdcall DeleteFileA(const char*);
extern "C" __declspec(dllimport) void* __stdcall EnterCriticalSection(void*);
void* FUN_141d19050(void*, const char*, int, unsigned char, unsigned char);
void* FUN_141d192a0();
unsigned char FUN_141d19330(void*, int);
extern "C" __declspec(dllimport) int __stdcall GetFileSize(void*, int);
extern "C" __declspec(dllimport) void* __stdcall GetProcessHeap();
extern "C" __declspec(dllimport) void* __stdcall HeapAlloc(void*, int, int);
extern "C" __declspec(dllimport) void* __stdcall HeapFree(void*, int, void*);
extern "C" __declspec(dllimport) void* __stdcall LeaveCriticalSection(void*);
extern "C" __declspec(dllimport) int __stdcall ReadFile(void*, void*, int, void*, __int64);

void FUN_141d15ce0(Object* apArg1, int apArg2)
{
    int tmp;
    void* value = ((void**)apArg1)[(((unsigned __int64)(unsigned int)apArg2) * 3) + (((unsigned __int64)(unsigned int)apArg2) * 3) + 333];
    EnterCriticalSection(&apArg1->m2590);
    FUN_141d19050(value, "clip.bmp", 0, 1, 0);
    LeaveCriticalSection(&apArg1->m2590);
    void* result4 = CreateFileA("clip.bmp", 0x80000000, 0, 0, 3, 0x80, 0);
    int result5 = GetFileSize(result4, 0);
    void* result6 = GetProcessHeap();
    void* result7 = HeapAlloc(result6, 0, result5);
    int result8 = ReadFile(result4, result7, result5, &tmp, 0);
    if (result8 != 0)
    {
        CloseHandle(result4);
    }
    unsigned char result10 = FUN_141d19330(result7, result5);
    if (result10 == 0)
    {
        FUN_141d192a0();
    }
    void* result12 = GetProcessHeap();
    HeapFree(result12, 0, result7);
    DeleteFileA("clip.bmp");
}
}   // namespace f4m_141d15ce0

// @f4 0x141d15e00
namespace f4m_141d15e00 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern __declspec(thread) uint32_t DAT_146a8cb18;

void FUN_141d15e00(int64_t argument1,uint64_t argument2)
{
  int64_t *value1;

  value1 = *(int64_t **)
            &DAT_146a8cb18;
                     ((Callback2V)(*(uint64_t *)(*value1 + 0x1b0)))((uint64_t)(value1), (uint64_t)(*(uint64_t *)(argument1 + ((argument2 & 0xffffffff) + 0x38) * 0x30)));
  return;
}
}   // namespace f4m_141d15e00

// @f4 0x141d15e50
namespace f4m_141d15e50 {
extern "C" uint8_t DAT_1461e3090[];

extern "C" void FUN_141d15e50()
{
    uint8_t* entry = DAT_1461e3090;
    uint64_t count = 0x100;
    do {
        void* obj = *reinterpret_cast<void**>(entry);
        if (obj != nullptr) {
            void** vtable = *reinterpret_cast<void***>(obj);
            reinterpret_cast<void(*)(void*)>(vtable[2])(obj);
        }
        entry += 0x10;
    } while (--count);
}
}   // namespace f4m_141d15e50

// @f4 0x141d15e90
namespace f4m_141d15e90 {
struct ID3D11InputLayout;
struct ID3D11Device;

enum DXGI_FORMAT {
    DXGI_FORMAT_R32G32B32A32_FLOAT = 2,
    DXGI_FORMAT_R16G16B16A16_FLOAT = 10,
    DXGI_FORMAT_R8G8B8A8_UNORM = 28,
    DXGI_FORMAT_R16G16_FLOAT = 34,
    DXGI_FORMAT_R32_FLOAT = 41
};

enum D3D11_INPUT_CLASSIFICATION {
    D3D11_INPUT_PER_VERTEX_DATA,
    D3D11_INPUT_PER_INSTANCE_DATA
};

struct D3D11_INPUT_ELEMENT_DESC {
    const char* SemanticName;
    unsigned int SemanticIndex;
    DXGI_FORMAT Format;
    unsigned int InputSlot;
    unsigned int AlignedByteOffset;
    D3D11_INPUT_CLASSIFICATION InputSlotClass;
    unsigned int InstanceDataStepRate;
};

struct DeviceMethods {
    void* earlierMethods[11];
    long (*CreateInputLayout)(ID3D11Device*, const D3D11_INPUT_ELEMENT_DESC*, unsigned int,
        const void*, unsigned __int64, ID3D11InputLayout**);
};

struct ID3D11Device {
    const DeviceMethods* methods;
};

typedef unsigned __int64 VertexDescriptor;

struct VertexShaderRecord {
    unsigned char header[0x10];
    unsigned int bytecodeLength;
    unsigned char shaderData[0x74];
    unsigned char bytecode[1];
};

struct PipelineState {
    unsigned char state[0x688];
    VertexShaderRecord* vertexShader;
};

struct RenderContext {
    unsigned char contextData[0x1b70];
    PipelineState pipeline;
};

extern __declspec(thread) RenderContext* DAT_146a8cb20;
extern RenderContext* DAT_1461ddc68;
extern ID3D11Device* DAT_14609bf88;

ID3D11InputLayout* FUN_141d15e90(VertexDescriptor descriptor)
{
    D3D11_INPUT_ELEMENT_DESC elements[16];

    const VertexDescriptor positionMask = (1ULL << 44) | (1ULL << 54);
    D3D11_INPUT_ELEMENT_DESC& position = elements[0];
    position.SemanticName = "POSITION";
    position.SemanticIndex = 0;
    const VertexDescriptor positionFlags = descriptor & positionMask;
    const unsigned int fullPosition = positionFlags == positionMask || positionFlags == 0;
    position.Format = fullPosition ? DXGI_FORMAT_R32G32B32A32_FLOAT : DXGI_FORMAT_R16G16B16A16_FLOAT;
    position.InputSlot = (descriptor & (1ULL << 44)) ? 0 : 1;
    position.AlignedByteOffset = 0;
    position.InputSlotClass = D3D11_INPUT_PER_VERTEX_DATA;
    position.InstanceDataStepRate = 0;
    unsigned int count = 1;

    do {
        unsigned int slot;
        if (descriptor & (1ULL << 45))
            slot = 0;
        else if (descriptor & (1ULL << 55))
            slot = 1;
        else
            break;
        const unsigned int offset = static_cast<unsigned int>(descriptor >> 6) & 0x3c;
        elements[count].SemanticName = "TEXCOORD";
        elements[count].SemanticIndex = 0;
        elements[count].Format = DXGI_FORMAT_R16G16_FLOAT;
        elements[count].InputSlot = slot;
        elements[count].AlignedByteOffset = offset;
        elements[count].InputSlotClass = D3D11_INPUT_PER_VERTEX_DATA;
        elements[count].InstanceDataStepRate = 0;
        ++count;
    } while (false);

    do {
        unsigned int slot;
        if (descriptor & (1ULL << 46))
            slot = 0;
        else if (descriptor & (1ULL << 56))
            slot = 1;
        else
            break;
        const unsigned int offset = static_cast<unsigned int>(descriptor >> 10) & 0x3c;
        elements[count].SemanticName = "TEXCOORD";
        elements[count].SemanticIndex = 1;
        elements[count].Format = DXGI_FORMAT_R16G16B16A16_FLOAT;
        elements[count].InputSlot = slot;
        elements[count].AlignedByteOffset = offset;
        elements[count].InputSlotClass = D3D11_INPUT_PER_VERTEX_DATA;
        elements[count].InstanceDataStepRate = 0;
        ++count;
    } while (false);

    do {
        unsigned int slot;
        if (descriptor & (1ULL << 47))
            slot = 0;
        else if (descriptor & (1ULL << 57))
            slot = 1;
        else
            break;
        const unsigned int offset = static_cast<unsigned int>(descriptor >> 14) & 0x3c;
        elements[count].SemanticName = "NORMAL";
        elements[count].SemanticIndex = 0;
        elements[count].Format = DXGI_FORMAT_R8G8B8A8_UNORM;
        elements[count].InputSlot = slot;
        elements[count].AlignedByteOffset = offset;
        elements[count].InputSlotClass = D3D11_INPUT_PER_VERTEX_DATA;
        elements[count].InstanceDataStepRate = 0;
        ++count;
    } while (false);

    do {
        unsigned int slot;
        if (descriptor & (1ULL << 48))
            slot = 0;
        else if (descriptor & (1ULL << 58))
            slot = 1;
        else
            break;
        const unsigned int offset = static_cast<unsigned int>(descriptor >> 18) & 0x3c;
        elements[count].SemanticName = "BINORMAL";
        elements[count].SemanticIndex = 0;
        elements[count].Format = DXGI_FORMAT_R8G8B8A8_UNORM;
        elements[count].InputSlot = slot;
        elements[count].AlignedByteOffset = offset;
        elements[count].InputSlotClass = D3D11_INPUT_PER_VERTEX_DATA;
        elements[count].InstanceDataStepRate = 0;
        ++count;
    } while (false);

    do {
        unsigned int slot;
        if (descriptor & (1ULL << 49))
            slot = 0;
        else if (descriptor & (1ULL << 59))
            slot = 1;
        else
            break;
        const unsigned int offset = static_cast<unsigned int>(descriptor >> 22) & 0x3c;
        elements[count].SemanticName = "COLOR";
        elements[count].SemanticIndex = 0;
        elements[count].Format = DXGI_FORMAT_R8G8B8A8_UNORM;
        elements[count].InputSlot = slot;
        elements[count].AlignedByteOffset = offset;
        elements[count].InputSlotClass = D3D11_INPUT_PER_VERTEX_DATA;
        elements[count].InstanceDataStepRate = 0;
        ++count;
    } while (false);

    do {
        unsigned int slot;
        if (descriptor & (1ULL << 50))
            slot = 0;
        else if (descriptor & (1ULL << 60))
            slot = 1;
        else
            break;
        const unsigned int offset = static_cast<unsigned int>(descriptor >> 26) & 0x3c;
        elements[count].SemanticName = "BLENDWEIGHT";
        elements[count].SemanticIndex = 0;
        elements[count].Format = DXGI_FORMAT_R16G16B16A16_FLOAT;
        elements[count].InputSlot = slot;
        elements[count].AlignedByteOffset = offset;
        elements[count].InputSlotClass = D3D11_INPUT_PER_VERTEX_DATA;
        elements[count].InstanceDataStepRate = 0;
        ++count;
        elements[count].SemanticName = "BLENDINDICES";
        elements[count].SemanticIndex = 0;
        elements[count].Format = DXGI_FORMAT_R8G8B8A8_UNORM;
        elements[count].InputSlot = slot;
        elements[count].AlignedByteOffset = offset + 8;
        elements[count].InputSlotClass = D3D11_INPUT_PER_VERTEX_DATA;
        elements[count].InstanceDataStepRate = 0;
        ++count;
    } while (false);

    do {
        unsigned int slot;
        if (descriptor & (1ULL << 51))
            slot = 0;
        else if (descriptor & (1ULL << 61))
            slot = 1;
        else
            break;
        const unsigned int offset = static_cast<unsigned int>(descriptor >> 30) & 0x3c;
        elements[count].SemanticName = "TEXCOORD";
        elements[count].SemanticIndex = 3;
        elements[count].Format = DXGI_FORMAT_R8G8B8A8_UNORM;
        elements[count].InputSlot = slot;
        elements[count].AlignedByteOffset = offset;
        elements[count].InputSlotClass = D3D11_INPUT_PER_VERTEX_DATA;
        elements[count].InstanceDataStepRate = 0;
        ++count;
    } while (false);

    do {
        unsigned int slot;
        if (descriptor & (1ULL << 52))
            slot = 0;
        else if (descriptor & (1ULL << 62))
            slot = 1;
        else
            break;
        const unsigned int offset = static_cast<unsigned int>(descriptor >> 34) & 0x3c;
        elements[count].SemanticName = "TEXCOORD";
        elements[count].SemanticIndex = 2;
        elements[count].Format = DXGI_FORMAT_R32_FLOAT;
        elements[count].InputSlot = slot;
        elements[count].AlignedByteOffset = offset;
        elements[count].InputSlotClass = D3D11_INPUT_PER_VERTEX_DATA;
        elements[count].InstanceDataStepRate = 0;
        ++count;
    } while (false);

    do {
        unsigned int slot;
        if (descriptor & (1ULL << 53))
            slot = 0;
        else if (descriptor & (1ULL << 63))
            slot = 1;
        else
            break;
        const unsigned int offset = static_cast<unsigned int>(descriptor >> 38) & 0x3c;
        elements[count].SemanticName = "TEXCOORD";
        elements[count].SemanticIndex = 4;
        elements[count].Format = DXGI_FORMAT_R16G16B16A16_FLOAT;
        elements[count].InputSlot = slot;
        elements[count].AlignedByteOffset = offset;
        elements[count].InputSlotClass = D3D11_INPUT_PER_INSTANCE_DATA;
        elements[count].InstanceDataStepRate = 1;
        ++count;
        elements[count].SemanticName = "TEXCOORD";
        elements[count].SemanticIndex = 5;
        elements[count].Format = DXGI_FORMAT_R16G16B16A16_FLOAT;
        elements[count].InputSlot = slot;
        elements[count].AlignedByteOffset = offset + 8;
        elements[count].InputSlotClass = D3D11_INPUT_PER_INSTANCE_DATA;
        elements[count].InstanceDataStepRate = 1;
        ++count;
        elements[count].SemanticName = "TEXCOORD";
        elements[count].SemanticIndex = 6;
        elements[count].Format = DXGI_FORMAT_R16G16B16A16_FLOAT;
        elements[count].InputSlot = slot;
        elements[count].AlignedByteOffset = offset + 16;
        elements[count].InputSlotClass = D3D11_INPUT_PER_INSTANCE_DATA;
        elements[count].InstanceDataStepRate = 1;
        ++count;
        elements[count].SemanticName = "TEXCOORD";
        elements[count].SemanticIndex = 7;
        elements[count].Format = DXGI_FORMAT_R16G16B16A16_FLOAT;
        elements[count].InputSlot = slot;
        elements[count].AlignedByteOffset = offset + 24;
        elements[count].InputSlotClass = D3D11_INPUT_PER_INSTANCE_DATA;
        elements[count].InstanceDataStepRate = 1;
        ++count;
    } while (false);

    PipelineState* pipeline = DAT_146a8cb20 ? &DAT_146a8cb20->pipeline : &DAT_1461ddc68->pipeline;
    VertexShaderRecord* shader = pipeline->vertexShader;
    ID3D11InputLayout* layout;
    DAT_14609bf88->methods->CreateInputLayout(DAT_14609bf88, elements, count, shader->bytecode, shader->bytecodeLength, &layout);
    return layout;
}
}   // namespace f4m_141d15e90
