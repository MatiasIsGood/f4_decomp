// src/f4staging/f4blk_142140000_4_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <d3d11.h>

// @f4 0x142144020
namespace f4m_142144020 {
bool FUN_1421442b0(DXGI_FORMAT format);   // true when the format can have generated mipmaps (guess)

namespace Scaleform {
namespace Render {

enum ImageFormat { ImageFormat_None = 0 };

template<class T> class Size
{
public:
    T Width;
    T Height;

    Size(const Size& sz) { SetSize(sz.Width, sz.Height); }

    void SetSize(T w, T h) { Width = w; Height = h; }
    const Size& operator=(const Size& sz) { SetSize(sz.Width, sz.Height); return *this; }
};
typedef Size<unsigned long> ImageSize;

class Image;
class TextureManagerLocks;

class TextureManager
{
public:
    virtual ~TextureManager();
    uint64_t uiUnknown08;                 // meaning unknown
    uint64_t uiUnknown10;                 // meaning unknown
    uint64_t uiUnknown18;                 // meaning unknown
    uint64_t uiUnknown20;                 // meaning unknown
    uint64_t uiUnknown28;                 // meaning unknown
    uint64_t uiUnknown30;                 // meaning unknown
    uint64_t uiUnknown38;                 // meaning unknown
    uint64_t uiUnknown40;                 // meaning unknown
    TextureManagerLocks* pLocks;          // inferred name
    uint64_t uiUnknown50;                 // meaning unknown
    uint64_t uiUnknown58;                 // meaning unknown
    uint64_t uiUnknown60;                 // meaning unknown
    uint64_t uiUnknown68;                 // meaning unknown
    uint64_t uiUnknown70;                 // meaning unknown
    uint64_t uiUnknown78;                 // meaning unknown
    uint64_t uiUnknown80;                 // meaning unknown
    uint64_t uiUnknown88;                 // meaning unknown
    uint64_t uiUnknown90;                 // meaning unknown
    uint64_t uiUnknown98;                 // meaning unknown
    uint64_t uiUnknownA0;                 // meaning unknown
    uint64_t uiUnknownA8;                 // meaning unknown
};

class TextureFormat
{
public:
    virtual ~TextureFormat();
};

unsigned ImageSize_MipLevelCount(Size<unsigned long> sz);

class ImageData
{
public:
    static Size<unsigned long> GetFormatPlaneSize(ImageFormat format, const Size<unsigned long>& sz, unsigned plane);
};

class TextureManagerLocks
{
public:
    virtual ~TextureManagerLocks();
    int RefCount;                 // inferred name
    TextureManager* pManager;     // inferred name
};

class Texture
{
public:
    enum TextureState                      // inferred names
    {
        TS_Pending,
        TS_Failed,
        TS_Valid,
        TS_Lost
    };

    virtual ~Texture();
    virtual bool Initialize();
    virtual bool IsValid() const;
    virtual Image* GetImage() const;
    virtual ImageFormat GetFormat() const;
    virtual ImageFormat GetImageFormat() const;
    virtual Size<unsigned long> GetTextureSize(unsigned plane) const;
    virtual void UnknownVirtual38();      // not used here
    virtual void ImageLost();
    virtual void LoseManager();
    virtual void LoseTextureData();
    virtual void ReleaseHWTextures(bool all);   // parameter meaning guessed
    virtual bool Update();

    int RefCount;                         // inferred name
    Texture* pPrev;                       // inferred name
    Texture* pNext;                       // inferred name
    TextureManagerLocks* pLocks;   // inferred name
    Image* pImage;                        // inferred name
    ImageSize SourceSize;                    // inferred name
    TextureState State;                    // inferred name
    unsigned char MipLevels;              // inferred name
    unsigned char TextureCount;           // inferred name
    unsigned short UseFlags;                   // usage bits, inferred name
    unsigned char Flags;           // inferred name
    uint8_t uiUnknown41;                  // meaning unknown
    uint16_t uiUnknown42;                 // meaning unknown
    uint32_t uiUnknown44;                 // meaning unknown
    uint64_t uiUnknown48;                 // meaning unknown
    const TextureFormat* pFormat;         // inferred name
};

namespace D3D1x {

class TextureManager;

struct TextureFormat : public Render::TextureFormat
{
    struct FormatEntry
    {
        ImageFormat Format;               // inferred name
        DXGI_FORMAT DxgiFormat;            // inferred name
    };

    const FormatEntry* pEntry;              // inferred name
};

class Texture : public Render::Texture
{
public:
    struct HWTextureDesc
    {
        ImageSize Size;                   // inferred name
        ID3D11Texture2D* pTexture;        // inferred name
        ID3D11ShaderResourceView* pView;  // inferred name
        uint64_t uiUnknown18;             // meaning unknown
    };

    virtual bool Initialize();
    bool Initialize(ID3D11Texture2D* ptexture);

    TextureManager* GetManager() const;
    const TextureFormat* GetTextureFormat() const { return static_cast<const TextureFormat*>(pFormat); }

    HWTextureDesc* pTextures;
    HWTextureDesc Texture0;
};

class TextureManager : public Render::TextureManager
{
public:
    ID3D11Device* pDevice;                // inferred name
};

inline TextureManager* Texture::GetManager() const
{
    return static_cast<TextureManager*>(pLocks->pManager);
}

// src: PC_PDB_2019 0x142144020
bool Texture::Initialize()
{
    if (Flags & 4)
        return Initialize(pTextures[0].pTexture);

    ImageFormat format = GetImageFormat();
    TextureManager* pmanager = GetManager();

    if (State != TS_Lost)
    {
        for (unsigned itex = 0; itex < TextureCount; itex++)
        {
            HWTextureDesc& tdesc = pTextures[itex];
            tdesc.Size = ImageData::GetFormatPlaneSize(format, SourceSize, itex);
        }
    }

    if ((UseFlags & 2) && FUN_1421442b0(GetTextureFormat()->pEntry->DxgiFormat))
    {
        Flags |= 2;
        unsigned mipLevels = 31;
        for (unsigned itex = 0; itex < TextureCount; itex++)
        {
            unsigned levels = ImageSize_MipLevelCount(pTextures[itex].Size);
            mipLevels = (mipLevels < levels) ? mipLevels : levels;
        }
        MipLevels = (unsigned char)mipLevels;
    }

    bool dynamic = (UseFlags & 0x100) && (UseFlags & 0xe0);
    bool renderTarget = (UseFlags & 0x400) != 0;
    D3D11_USAGE usage = D3D11_USAGE_DEFAULT;
    unsigned cpuAccess = 0;
    unsigned bindFlags = D3D11_BIND_SHADER_RESOURCE;
    if (dynamic)
    {
        usage = D3D11_USAGE_DYNAMIC;
        cpuAccess = D3D11_CPU_ACCESS_WRITE;
    }
    if (renderTarget)
        bindFlags = D3D11_BIND_SHADER_RESOURCE | D3D11_BIND_RENDER_TARGET;

    for (unsigned itex = 0; itex < TextureCount; itex++)
    {
        HWTextureDesc& tdesc = pTextures[itex];
        D3D11_TEXTURE2D_DESC desc;
        memset(&desc, 0, sizeof desc);
        desc.Width = tdesc.Size.Width;
        desc.Height = tdesc.Size.Height;
        desc.MipLevels = MipLevels;
        desc.ArraySize = 1;
        desc.Format = GetTextureFormat()->pEntry->DxgiFormat;
        desc.Usage = usage;
        desc.BindFlags = bindFlags;
        desc.CPUAccessFlags = cpuAccess;
        desc.SampleDesc.Count = 1;

        if (FAILED(pmanager->pDevice->CreateTexture2D(&desc, 0, &tdesc.pTexture)) ||
            FAILED(pmanager->pDevice->CreateShaderResourceView(tdesc.pTexture, 0, &tdesc.pView)))
            goto failed;
    }

    if (pImage && !Render::Texture::Update())
        goto failed;

    State = TS_Valid;
    return Render::Texture::Initialize();

failed:
    ReleaseHWTextures(true);
    if (State != TS_Lost)
        State = TS_Failed;
    return false;
}

}
}
}
}   // namespace f4m_142144020
