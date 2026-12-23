// src/f4staging/f4blk_142140000_3_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <d3d11.h>
#include <string.h>

// @f4 0x142143db0
namespace f4m_142143db0 {
namespace Scaleform {
namespace Render {
namespace D3D1x {
class TextureManager {
    uint64_t managerState[0xb0 / sizeof(uint64_t)];

public:
    ID3D11Device* pDevice;
};

class DepthStencilSurface {
public:
    virtual ~DepthStencilSurface();
    virtual TextureManager* GetTextureManager() const;
    virtual bool Initialize();

private:
    enum SurfaceState { kUninitialized, kInitFailed, kValid };
    uint64_t surfaceState[4];
    SurfaceState State;
    struct {
        unsigned long Width;
        unsigned long Height;
    } Size;
    ID3D11Texture2D* pTexture;
    ID3D11DepthStencilView* pView;
};
static_assert(sizeof(DepthStencilSurface) == 0x48, "depth stencil surface allocation size");

// src: PC_PDB_2019 0x142143db0
bool DepthStencilSurface::Initialize() {
    TextureManager* manager = GetTextureManager();
    D3D11_TEXTURE2D_DESC desc;
    memset(&desc, 0, sizeof(desc));
    desc.Width = Size.Width;
    desc.Height = Size.Height;
    desc.MipLevels = 1;
    desc.ArraySize = 1;
    desc.Format = DXGI_FORMAT_D24_UNORM_S8_UINT;
    desc.BindFlags = D3D11_BIND_DEPTH_STENCIL;
    desc.CPUAccessFlags = 0;
    desc.SampleDesc.Count = 1;
    desc.Usage = D3D11_USAGE_DEFAULT;

    // The surface owns any texture returned by the device, even if view creation fails.
    if (SUCCEEDED(manager->pDevice->CreateTexture2D(&desc, nullptr, &pTexture)) &&
        SUCCEEDED(manager->pDevice->CreateDepthStencilView(pTexture, nullptr, &pView))) {
        State = kValid;
    } else {
        State = kInitFailed;
    }
    return State == kValid;
}
}
}
}
}   // namespace f4m_142143db0

// @f4 0x142143eb0
namespace f4m_142143eb0 {
struct ID3D11Texture2D;

namespace Scaleform { namespace Render {

class Texture
{
public:
    virtual ~Texture();
    virtual bool Initialize();
};

namespace D3D1x {

struct HWTextureDesc
{
    uint32_t Width;
    uint32_t Height;
    ID3D11Texture2D* pTexture;
    char surface[0x10];
};

struct TextureDesc
{
    uint32_t Width;
    uint32_t Height;
    uint8_t Format;
    char pad09[7];
    uint32_t field10;
    char pad14[0x1c];
};

struct Texture2DVTable
{
    char pad00[8];
    void (*Release)(ID3D11Texture2D*);
    char pad10[0x40];
    void (*GetDesc)(ID3D11Texture2D*, TextureDesc*);
};

struct Texture2DLayout
{
    Texture2DVTable* vtable;
};

struct ThisVTable
{
    char pad00[0x58];
    void (*ReleaseHWTexture)(void*, bool);
};

struct ThisLayout
{
    ThisVTable* vtable;
};

struct RenderTargetImpl;

struct RenderTargetVTable
{
    char pad00[0x90];
    HWTextureDesc* (*GetTexture)(void*, uint32_t);
};

struct RenderTargetImpl
{
    RenderTargetVTable* vtable;
    char pad08[0xa8];
    void* pManager;
};

struct RendererData
{
    char pad00[0x10];
    RenderTargetImpl* pTarget;
};

struct ManagerVTable
{
    char pad00[0x38];
    int (*CreateTexture)(void*, ID3D11Texture2D*, void*, void*);
};

struct TextureManagerLayout
{
    ManagerVTable* vtable;
};

struct FormatSourceVTable
{
    char pad00[0x20];
    uint32_t (*GetFormat)(void*);
};

struct FormatSource
{
    FormatSourceVTable* vtable;
};

struct FormatEntry
{
    uint32_t field0;
    uint32_t field4;
    char pad08[0x18];
};

extern FormatEntry DAT_143868060;

class Texture : public Scaleform::Render::Texture
{
public:
    char pad08[0x18];
    RendererData* pRendererData;
    FormatSource* pFormatSource;
    uint32_t field30;
    uint32_t field34;
    uint32_t state;
    uint8_t Format;
    char pad3d[0x13];
    HWTextureDesc* pHWTexture;
    HWTextureDesc* pTextures;
    char pad60[0x20];

    bool Initialize(ID3D11Texture2D* ptexture);
};

} // namespace D3D1x
} // namespace Render
} // namespace Scaleform

// src: PC_PDB_2019 0x142143eb0
bool Scaleform::Render::D3D1x::Texture::Initialize(ID3D11Texture2D* ptexture)
{
    if (!ptexture)
        return false;

    if (pTextures->pTexture != ptexture)
    {
        ((ThisLayout*)this)->vtable->ReleaseHWTexture(this, true);
        pTextures->pTexture = ptexture;
        ID3D11Texture2D* stored = pTextures->pTexture;
        ((Texture2DLayout*)stored)->vtable->Release(stored);
    }

    TextureDesc texDesc;
    ((Texture2DLayout*)ptexture)->vtable->GetDesc(ptexture, &texDesc);
    Format = texDesc.Format;
    pHWTexture = 0;

    RenderTargetImpl* target = pRendererData->pTarget;
    if (pFormatSource)
    {
        uint32_t fmt = ((FormatSource*)pFormatSource)->vtable->GetFormat(pFormatSource);
        fmt &= 0xffefffff;
        pHWTexture = ((RenderTargetImpl*)target)->vtable->GetTexture(target, fmt);
    }

    if (!pHWTexture)
    {
        FormatEntry* entry = &DAT_143868060;
        if (entry->field0)
        {
            for (; entry->field0; ++entry)
            {
                if (entry->field4 == texDesc.field10)
                {
                    pHWTexture = ((RenderTargetImpl*)target)->vtable->GetTexture(target, entry->field0);
                    break;
                }
            }
        }
    }

    if (!pHWTexture)
    {
        state = 1;
        return false;
    }

    uint32_t w = texDesc.Width;
    uint32_t h = texDesc.Height;
    HWTextureDesc* tex = pTextures;
    tex->Width = w;
    tex->Height = h;
    if (!field30 && !field34)
    {
        uint32_t w2 = pTextures->Width;
        uint32_t h2 = pTextures->Height;
        field30 = w2;
        field34 = h2;
    }

    void* manager = pRendererData->pTarget->pManager;
    int err = ((TextureManagerLayout*)manager)->vtable->CreateTexture(manager, pTextures->pTexture, 0, pTextures->surface);
    if (err < 0)
    {
        state = 1;
        return false;
    }
    state = 2;
    return ((Scaleform::Render::Texture*)this)->Scaleform::Render::Texture::Initialize();
}
}   // namespace f4m_142143eb0
